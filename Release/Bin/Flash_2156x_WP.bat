"C:\Analog Devices\CrossCore Embedded Studio 2.10.0\cldp.exe" -proc ADSP-21569 -core 0 -emu ICE-1000 -driver "./is25lp512m_dpia_21569.dxe" -cmd erase

"C:\Analog Devices\CrossCore Embedded Studio 2.10.0\cldp.exe" -proc ADSP-21569 -core 0 -emu ICE-1000 -driver "./is25lp512m_dpia_21569.dxe" -cmd prog -offset 0 -erase none -format bin -file adsp_21569_CCES.ldr
"C:\Analog Devices\CrossCore Embedded Studio 2.10.0\cldp.exe" -proc ADSP-21569 -core 0 -emu ICE-1000 -driver "./is25lp512m_dpia_21569.dxe" -cmd prog -offset 0x9D000 -erase none -format bin -file 1000HZ_1S.pcm
"C:\Analog Devices\CrossCore Embedded Studio 2.10.0\cldp.exe" -proc ADSP-21569 -core 0 -emu ICE-1000 -driver "./is25lp512m_dpia_21569.dxe" -cmd prog -offset 0xBD000 -erase none -format bin -file 2000HZ_1S.pcm

pause