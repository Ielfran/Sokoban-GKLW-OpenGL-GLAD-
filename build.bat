@echo off
setlocal

set COMPILER=g++
set ROOT=%~dp0

rem === Source file ===
set SOURCE=main.cpp

rem === Output name ===
set OUTPUT=%ROOT%main.exe

rem === All engine/source files (no duplicates!) ===
set CORE=window.cpp input.cpp game.cpp level.cpp shader.cpp grid.cpp mesh.cpp utility.cpp
set GLAD=libs\glad.c

rem === Include directories ===
set INCLUDE=-g -I. -Ilibs -Ilibs\GLFW\include

rem === Library directory ===
set LIBDIR=-Llibs\GLFW\lib-mingw-w64

rem === Libraries ===
set LIBS=-lglfw3 -lopengl32 -lgdi32 -luser32 -lkernel32

echo Compiling Breakout...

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
)

endlocal
