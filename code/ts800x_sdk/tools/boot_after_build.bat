%2\tools\srec_cat.exe .\obj\%1.hex -intel -offset -0x10000000 -o .\obj\%1.bin -binary
%2\tools\bin2c.exe .\obj\%1.bin %2\soc\ts800x\boot__array.h  __boot__array
