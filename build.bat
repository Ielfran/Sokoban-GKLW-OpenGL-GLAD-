@echo off
setlocal

set COMPILER=g++
set ROOT=%~dp0

rem === Source file ===
set SOURCE=main.cpp

rem === Output name ===
set OUTPUT=%ROOT%main.exe

rem === All engine/source files ===
set CORE=window.cpp input.cpp game.cpp level.cpp grid.cpp mesh.cpp shader.cpp utility.cpp graphics.cpp level_loader.cpp menu.cpp text.cpp globals.cpp
set GLAD=libs/glad.c

rem === Include directories ===
set INCLUDE=-g -I. -Ilibs -Ilibs/GLFW/include -Ilibs/freetype -Ilibs/freetype/include -Ilibs/glad/include

rem === Library directory ===
set LIBDIR=-Llibs/GLFW/lib-mingw-w64 -Llibs/freetype/lib

rem === Libraries ===
set LIBS=-lglfw3 -lopengl32 -lgdi32 -luser32 -lkernel32 -lfreetype -lfreetype-6

echo Compiling Breakout...
echo Using includes: %INCLUDE%
echo Using libs: %LIBDIR%
echo.

%COMPILER% ^
%SOURCE% %CORE% %GLAD% ^
%INCLUDE% %LIBDIR% %LIBS% ^
-o "%OUTPUT%"

if exist "%OUTPUT%" (
    echo.
    echo Build successful!
    echo Running Breakout...
    "%OUTPUT%"
) else (
    echo.
    echo Build failed!
    echo Check the error messages above.
)

endlocal
