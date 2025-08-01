%2\tools\srec_cat.exe .\obj\%1.hex -intel -offset -0x10000000 -o .\obj\%1.bin -binary
%2\tools\srec_cat.exe .\obj\%1.bin -binary -crop 0x2000 -offset -0x2000 -o .\obj\%1.ota.bin -binary
