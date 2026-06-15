@echo off
del /q crosshair.exe 2>nul
taskkill /IM crosshair.exe /F 2>nul
g++ src/main.cpp src/overlay.cpp -o crosshair.exe -lgdi32 -luser32 -mwindows
crosshair.exe
if %errorlevel% equ 0 (
    echo Build succeeded.
) else (
    echo Build failed.
)
pause