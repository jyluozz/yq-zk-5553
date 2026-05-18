## SmallRig WR-08（TS8001 BLE HID 相机遥控器）

基于 **Techstorm TS8001/TS800x** 平台的 **BLE HID** 外设工程，通过向手机上报 HID 触摸/媒体按键，实现对 **iOS / Android（含三星等）** 手机相机的遥控操作（拍照/录像触发、变焦、EV 调节、镜头/对焦切换等）。

本仓库为可直接在 **Keil uVision (AC6/ARMCLANG)** 编译下载的工程，主工程位于 `code/ble_hid_slave/`。

---

## 功能概览

- **BLE HID 外设**
  - 设备名：`SmallRig WR-08`（见 `code/ble_hid_slave/include/cfg_def_ble.h`）
  - HID 描述符（Report Map）会根据识别到的手机类型 **动态返回**（iOS/Android 不同）
  - 启用 **SMP 配对/绑定**（HID 必需）
- **手机类型识别**
  - 连接后通过反向服务发现（ANCS UUID）判定更可能是 **iOS**，否则按 **Android** 处理（见 `user_slave.c`）
- **iOS 取消配对后仍可再次搜索**
  - 工程中强制使用 **普通可发现广播**（不启用白名单过滤 / 不做定向广播），避免 iOS“取消配对”后外设在系统蓝牙列表里搜不到的问题（见 `userSlave_ForceDiscoverableAdv()`）
- **低功耗**
  - 使能 `TS_EN_DEEP_SLEEP` 深睡眠（见 `code/ble_hid_slave/include/cfg_def_app.h`）
  - 连接后根据策略调整连接间隔，并在空闲时进入休眠（见 `user_slave.c`）
  - **10 分钟无操作自动待机**（见 `task_fun.c` 中 `SYSTEM_STANDBY_TIME_CNT`）
- **电池电压检测**
  - 低电压阈值：约 **3.3V**（`adc_ctrl.c`），触发低电量提示并进入待机/断开连接策略

---

## 工程目录结构（关键）

- `code/ble_hid_slave/`
  - `mdk/ble_hid_slave.uvprojx`：Keil 工程（AC6）
  - `include/`
    - `cfg_def_app.h`：系统/睡眠/看门狗等宏配置（`TS_EN_DEEP_SLEEP` 在此打开）
    - `cfg_def_ble.h`：BLE 名称/外观/角色/连接数等
    - `key_ctrl.h`：按键枚举、GPIO 定义、队列接口
    - `led_ctrl.h`：LED 状态枚举与 GPIO
    - `sleep_ctrl.h`：开关机/待机/连接休眠标志
  - `source/`
    - `main.c`：入口，初始化 BLE + 外设任务轮询 + 休眠检查
    - `task_fun.c`：10ms 调度（按键扫描、ADC、HID 上报、待机计时、LED、开关机拨码检测）
    - `user_slave.c`：BLE 事件处理、广播、连接参数、iOS/Android 识别、HID 上报流程
    - `user_profile_hidkb.c`：HID Service + Report Map（iOS/Android 两套）
    - `key_ctrl.c`：按键扫描/消抖/短按/长按/双击识别，生成 HID 动作队列
    - `adc_ctrl.c`：电池电压采集 + “摇杆/电阻梯”采样（EV/变焦）
    - `led_ctrl.c`：LED 闪烁/常亮等状态机
    - `sleep_ctrl.c`：开关机/待机相关流程（配合深睡眠标志）
- `code/ts800x_sdk/`
  - `tools/ble_after_build.bat`：Keil 编译后处理脚本（见下文“产物”）

---

## 硬件与按键（工程内定义）

### 按键 GPIO（数字按键）

见 `code/ble_hid_slave/include/key_ctrl.h`：

- `P_KEY1_IN`：TS_GPIO_PIN21（`KEY_PP_SHORT`）
- `P_KEY2_IN`：TS_GPIO_PIN20（`KEY_PWR`）
- `P_KEY3_IN`：TS_GPIO_PIN2（`KEY_SWAP`）
- `P_KEY4_IN`：TS_GPIO_PIN4（`KEY_PP`）
- `P_KEY5_IN`：TS_GPIO_PIN5（电源拨码/开关机电平输入，带消抖）
- `P_KEY6_OUT`：TS_GPIO_PIN23（ADC 采样使能控制脚）

### “摇杆/电阻梯”模拟按键（ADC）

见 `code/ble_hid_slave/source/adc_ctrl.c`：

- `ADC_CH_GPIO15`：EV 上/下（映射为 `KEY_EV_UP` / `KEY_EV_DOWN`）
- `ADC_CH_GPIO19`：变焦放大/缩小（映射为 `KEY_MAG` / `KEY_SHR`）

该部分由 `task_main()` 在连接状态下轮询触发（`keyCtrl_HSScan()`）。

---

## 按键功能映射（软件行为）

> 说明：按键事件由 `key_ctrl.c` 识别为 **短按/长按开始/长按释放/双击**，并转换为 `HID_REPORT_TYPE_e` 放入队列；随后由 `user_slave.c` 每 10ms 取队列并按 **iOS/Android** 上报不同 HID 报告。

### 数字按键

- **`KEY_PWR`（短按）**：`CAMERA`（触发拍照/录像快门逻辑）
- **`KEY_SWAP`（短按）**：`SWITCH_FCUS`（对焦/镜头切换一类动作）
- **`KEY_SWAP`（双击）**：`SWAP`（模式切换/镜头翻转类动作）
- **`KEY_PP_SHORT`（短按）**
  - 若当前未锁定：`PP`（一次动作）
  - 若处于锁定：取消锁定（不发 `PP`）
- **`KEY_PP`（短按）**：`PP_LOCK`（进入/保持某种锁定状态，同时会影响 EV 相关按键使能）
- **`KEY_PP`（长按开始）**：切换 `uc_EvSwitvchSts`（横/竖屏状态），并进入 `LED_SPEED_EV` 提示
- **`KEY_PWR`（长按保持）**：计数到阈值后触发系统复位（`REG_WRT(0x40000008, 1)`）

### 摇杆/ADC 按键（连接后生效）

- **`KEY_MAG`（长按开始/释放）**：`MAG_HOLD` / `MAG_HOLD_OVER`（无级变焦放大）
- **`KEY_SHR`（长按开始/释放）**：`SHR_HOLD` / `SHR_HOLD_OVER`（无级变焦缩小）
- **`KEY_EV_UP` / `KEY_EV_DOWN`（长按开始/释放）**
  - 仅在 `PP_LOCK` 使能（`uc_pp_lock_flag==1`）时进入 EV 调节流程：`EVUP_HOLD` / `EVDOWN_HOLD` 及其 *_OVER
  - iOS 在特定屏幕状态下会采用“持续滑动”方式调节，结束由 `g_ucEvChangeOver` 协调

---

## BLE 行为与兼容性要点

### 广播策略（iOS 取消配对后可再发现）

`user_slave.c` 中的 `userSlave_ForceDiscoverableAdv()` 在启动广播时强制：

- `GAPADV_TYPE_IND`（普通可连接可扫描广播）
- `GAPADV_FP_NO`（不启用白名单过滤）

避免 iOS “取消配对”后外设仍按“已绑定设备策略”（白名单/定向）广播，从而在系统蓝牙列表中不可见。

### iOS / Android 区分

连接建立后，工程会尝试发现 **ANCS 服务 UUID**（iOS 常见），据此设置 `uc_CurConPhoneType`：

- 发现成功倾向 iOS
- 多次发现未命中倾向 Android

### HID Report Map 动态切换

`user_profile_hidkb.c` 的 `read_hid_rpt_map()` 会根据 `uc_CurConPhoneType` 返回不同 Report Map：

- iOS：`ss_rpt_map2`
- Android：`ss_rpt_map1`

这也是工程能同时兼容 iOS 与 Android HID 行为的关键点之一。

---

## 低功耗/待机/开关机

- **深睡眠使能**：`code/ble_hid_slave/include/cfg_def_app.h` 中定义 `TS_EN_DEEP_SLEEP`
- **连接后休眠策略**
  - 连接后会在一定时间后尝试更新连接间隔（降低功耗）
  - 在条件满足时置位 `TS800X_SLEEP_FLAG_SET()` 允许进入睡眠（见 `user_slave.c`）
- **10 分钟无操作待机**
  - `task_fun.c` 中 `SYSTEM_STANDBY_TIME_CNT = 60000`（10ms * 60000 = 10 分钟）
  - 到时断开连接并进入 `LED_SPEED_STANDBY`，最终 `sleepCTRL_Standby()`
- **开关机（拨码/电平）**
  - `keyCtrl_PowerCtrl()` 读取 `P_KEY5_IN`（默认上拉），完成消抖后触发开关机流程
  - 关机：断开连接/关闭广播/LED 去初始化/进入睡眠
  - 开机：恢复广播间隔并进入广播/工作状态

---

## 编译与下载（Keil）

### 1) 环境准备

- **Keil uVision 5**（工程为 **AC6 / ARMCLANG** 配置）
- TS800x 相关 **DFP/Pack**（工程中 `PackID` 为 `TechStorm.DFP.1.0.0`）
- 下载器：工程目录下已包含 `mdk/JLinkSettings.ini`（默认按 J-Link 调试下载配置）

### 2) 打开工程

打开 `code/ble_hid_slave/mdk/ble_hid_slave.uvprojx`，选择 Target：`ble_hid_slave`。

### 3) 编译

直接 Build 即可。工程已配置 **编译后处理步骤**（After Make）：

- 调用：`code/ts800x_sdk/tools/ble_after_build.bat`
- 目的：将 Keil 生成的 `HEX` 转 `BIN`，并生成适用于 OTA 的 `*.ota.bin`，最后对 OTA bin 做 CRC 处理

### 4) 产物位置

默认输出目录在 `code/ble_hid_slave/mdk/obj/`（见 `.uvprojx` 的 `OutputDirectory`）：

- `*.hex`：Keil 生成的 HEX
- `*.bin`：由脚本从 HEX 转出
- `*.ota.bin`：脚本从 `*.bin` **裁剪前 0x2000** 并重新对齐生成，用于 OTA
- `*.ota.bin` 的 CRC：由 `crc_auto_tool.exe` 处理写入/附加（具体由工具实现）

---

## 常见问题（FAQ）

- **手机“取消配对”后搜不到设备**
  - 工程已默认强制可发现广播（不启用白名单/定向）。若你又改回了过滤策略，请优先检查 `userSlave_ForceDiscoverableAdv()` 是否仍被调用。

- **iOS/Android 动作不一致**
  - 先确认 `uc_CurConPhoneType` 判定结果（连接后服务发现逻辑）。
  - HID Report Map 会随 `uc_CurConPhoneType` 切换；若判定错误，表现会非常明显。

- **低电量频繁待机/断开**
  - `adc_ctrl.c` 中低电压阈值约 3.3V，且需要连续计数满足条件才触发；可根据硬件分压/电池曲线调整。

---

## 维护入口（建议从这里读代码）

- **入口与主循环**：`code/ble_hid_slave/source/main.c`
- **10ms 调度与整机策略**：`code/ble_hid_slave/source/task_fun.c`
- **BLE 事件/广播/手机类型识别**：`code/ble_hid_slave/source/user_slave.c`
- **HID Service + Report Map**：`code/ble_hid_slave/source/user_profile_hidkb.c`
- **按键事件与映射**：`code/ble_hid_slave/source/key_ctrl.c`
- **电池/摇杆 ADC**：`code/ble_hid_slave/source/adc_ctrl.c`
