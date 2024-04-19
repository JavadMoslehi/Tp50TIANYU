@echo on

set MY_PRJ=-DHW_TP50 -DCOMTEST -DXML_MENU  -DEMV_KERNEL

call .\script\svn_ver.bat DEBUG

call tools\core_launch.bat TP50 debug

cd %PROJECT_OUT% & cmake ..\.. -G Ninja & ninja & cd ../..

call .\script\rename.bat TP50_APP_R mainapp_flash TP50 debug
