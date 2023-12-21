:: Keep these paths up to date as CCES and EZ_Kit versions change
@SET cces_loc=C:\Analog Devices\CrossCore Embedded Studio 2.10.0
@SET driver_loc=21489_m25p16_dpia.dxe
 
set hh_start=%time:~0,2%
set mi_start=%time:~3,2%
set ss_start=%time:~6,2% 
echo %hh_start%:%mi_start%:%ss_start%

		
"%cces_loc%\cldp.exe"^
            -proc ADSP-21489^
            -emu 1000^
			-log ^
            -driver "%driver_loc%"^
            -cmd prog v ^
			-erase affected -format bin -offset 0x9D000 -file 1000HZ_1S.pcm
pause