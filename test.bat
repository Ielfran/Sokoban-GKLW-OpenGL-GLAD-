@echo off
echo Checking GLAD structure...
dir libs\glad /B
echo.
echo Checking for glad.h...
dir libs\glad /S | find "glad.h"
pause
