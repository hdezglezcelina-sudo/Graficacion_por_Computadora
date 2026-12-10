
@echo off

cd /d "%~dp0\..\src\main"

echo Compilando proyecto OpenGL...

gcc Menu.c -o "%~dp0\Menu.exe" -lfreeglut -lSOIL -lopengl32 -lglu32 -lwinmm

if errorlevel 1 (
    echo.
    echo Error al compilar.
    pause
    exit /b 1
)

echo.
echo Compilacion exitosa.
echo Ejecutando proyecto...

"%~dp0\Menu.exe"

pause
