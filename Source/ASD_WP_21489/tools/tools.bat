:: Keep these paths up to date as CCES and EZ_Kit versions change
@SET cces_loc=C:\Analog Devices\CrossCore Embedded Studio 2.10.0

@SET ALG_NAME=%1%
@SET DYN_NAME=../module_files/GUI/%ALG_NAME%.dyn
@SET CODE_TYPE1=_BPROCESS_%ALG_NAME%
@SET CODE_TYPE2=_INIT_%ALG_NAME%
@SET DXE_loc=../Release/%ALG_NAME%.dxe


::elf2dyn  scaler.dyn  _BPROCESS_Scaler  _INIT_Scaler scaler.dxe


"%cces_loc%\elf2dyn"^
            -o "%DYN_NAME%"^
			-e "%CODE_TYPE1%"^
			-e "%CODE_TYPE2%" "%DXE_loc%"
			
@PAUSE