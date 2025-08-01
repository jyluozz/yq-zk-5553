#ifndef __SYS_WORK_H__
#define __SYS_WORK_H__

#include "base/bt_common.h"

#include "utils/slist.h"
#include "utils/sys_timeout.h"

/**
 * @cond INTERNAL_HIDDEN
 */

struct sys_work;
struct sys_work_delayable;


/** @brief The signature for a work item handler function.
 *
 * The function will be invoked by the thread animating a work queue.
 *
 * @param work the work item that provided the handler.
 */
typedef void (*sys_work_handler_t)(struct sys_work *work);

/** @brief A structure used to submit work after a delay. */
struct sys_work
{
    /* The work item. */
    struct _timeout timeout;

    /* The function to be invoked by the work queue thread. */
    sys_work_handler_t handler;
};

void sys_work_expiration_handler(struct _timeout *t);

/** @brief Initialize a (non-delayable) work structure.
 *
 * This must be invoked before submitting a work structure for the first time.
 * It need not be invoked again on the same work structure.  It can be
 * re-invoked to change the associated handler, but this must be done when the
 * work item is idle.
 *
 * @funcprops \isr_ok
 *
 * @param work the work structure to be initialized.
 *
 * @param handler the handler to be invoked by the work item.
 */
static inline void sys_work_init(struct sys_work *work, sys_work_handler_t handler)
{
    work->handler = handler;
    sys_timeout_node_init(&work->timeout);
}

/** @brief Submit a work item to the system queue.
 *
 * @funcprops \isr_ok
 *
 * @param work pointer to the work item.
 *
 * @return as with sys_work_submit_to_queue().
 */
// static inline int sys_work_submit(struct sys_work *work)
// {
//     (void)sys_timeout_abort(&work->timeout);
//     sys_timeout_add(&work->timeout, sys_work_expiration_handler, K_NO_WAIT);
//     return 0;
// }

/** @brief Cancel a work item.
 *
 * This attempts to prevent a pending (non-delayable) work item from being
 * processed by removing it from the work queue.  If the item is being
 * processed, the work item will continue to be processed, but resubmissions
 * are rejected until cancellation completes.
 *
 * If this returns zero cancellation is complete, otherwise something
 * (probably a work queue thread) is still referencing the item.
 *
 * See also sys_work_cancel_sync().
 *
 * @funcprops \isr_ok
 *
 * @param work pointer to the work item.
 *
 * @return the sys_work_busy_get() status indicating the state of the item after all
 * cancellation steps performed by this call are completed.
 */
static inline int sys_work_cancel(struct sys_work *work)
{
    return sys_timeout_abort(&work->timeout);
}

/** @brief A structure used to submit work after a delay. */
struct sys_work_delayable
{
    /* The work item. */
    struct sys_work work;
};

/** @brief Cancel delayable work.
 *
 * Similar to sys_work_cancel() but for delayable work.  If the work is
 * scheduled or submitted it is canceled.  This function does not wait for the
 * cancellation to complete.
 *
 * @note The work may still be running when this returns.  Use
 * sys_work_flush_delayable() or sys_work_cancel_delayable_sync() to ensure it is
 * not running.
 *
 * @note Canceling delayable work does not prevent rescheduling it.  It does
 * prevent submitting it until the cancellation completes.
 *
 * @funcprops \isr_ok
 *
 * @param dwork pointer to the delayable work item.
 *
 * @return the sys_work_delayable_busy_get() status indicating the state of the
 * item after all cancellation steps performed by this call are completed.
 */
static inline int sys_work_cancel_delayable(struct sys_work_delayable *dwork)
{
    return sys_timeout_abort(&dwork->work.timeout);
}

/** @brief Reschedule a work item to the system work queue after a
 * delay.
 *
 * This is a thin wrapper around sys_work_reschedule_for_queue(), with all the
 * API characteristics of that function.
 *
 * @param dwork pointer to the delayable work item.
 *
 * @param delay the time to wait before submitting the work item.
 *
 * @return as with sys_work_reschedule_for_queue().
 */
static inline int sys_work_reschedule(struct sys_work_delayable *dwork, uint32_t delay)
{
    (void)sys_timeout_abort(&dwork->work.timeout);
    sys_timeout_add(&dwork->work.timeout, sys_work_expiration_handler, delay);
    return 0;
}

/** @brief Initialize a delayable work structure.
 *
 * This must be invoked before scheduling a delayable work structure for the
 * first time.  It need not be invoked again on the same work structure.  It
 * can be re-invoked to change the associated handler, but this must be done
 * when the work item is idle.
 *
 * @funcprops \isr_ok
 *
 * @param dwork the delayable work structure to be initialized.
 *
 * @param handler the handler to be invoked by the work item.
 */
static inline void sys_work_init_delayable(struct sys_work_delayable *dwork, sys_work_handler_t handler)
{
    sys_work_init(&dwork->work, handler);
}

/**
 * @brief Get the parent delayable work structure from a work pointer.
 *
 * This function is necessary when a @c sys_work_handler_t function is passed to
 * sys_work_schedule_for_queue() and the handler needs to access data from the
 * container of the containing `sys_work_delayable`.
 *
 * @param work Address passed to the work handler
 *
 * @return Address of the containing @c sys_work_delayable structure.
 */
static inline struct sys_work_delayable *sys_work_delayable_from_work(struct sys_work *work)
{
    return (struct sys_work_delayable *)work;
}

/** @brief Get the number of ticks until a scheduled delayable work will be
 * submitted.
 *
 * @note This is a live snapshot of state, which may change before the result
 * can be inspected.  Use locks where appropriate.
 *
 * @funcprops \isr_ok
 *
 * @param dwork pointer to the delayable work item.
 *
 * @return the number of ticks until the timer that will schedule the work
 * item will expire, or zero if the item is not scheduled.
 */
static inline uint32_t sys_work_delayable_remaining_get(const struct sys_work_delayable *dwork)
{
    return sys_timeout_remaining(&dwork->work.timeout);
}

/** @brief Submit an idle work item to the system work queue after a
 * delay.
 *
 * This is a thin wrapper around sys_work_schedule_for_queue(), with all the API
 * characteristics of that function.
 *
 * @param dwork pointer to the delayable work item.
 *
 * @param delay the time to wait before submitting the work item.  If @c
 * K_NO_WAIT this is equivalent to sys_work_submit_to_queue().
 *
 * @return as with sys_work_schedule_for_queue().
 */
static inline int sys_work_schedule(struct sys_work_delayable *dwork, uint32_t delay)
{
    return sys_work_reschedule(dwork, delay);
}


/**
 * @addtogroup workqueue_apis
 * @{
 */

#define Z_WORK_INITIALIZER(work_handler) { \
	.handler = work_handler, \
}

/**
 * @brief Initialize a statically-defined work item.
 *
 * This macro can be used to initialize a statically-defined workqueue work
 * item, prior to its first use. For example,
 *
 * @code static SYS_WORK_DEFINE(<work>, <work_handler>); @endcode
 *
 * @param work Symbol name for work item object
 * @param work_handler Function to invoke each time work item is processed.
 */
#define SYS_WORK_DEFINE(work, work_handler) \
	struct sys_work work = Z_WORK_INITIALIZER(work_handler)


#endif