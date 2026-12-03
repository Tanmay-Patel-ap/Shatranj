@echo off
setlocal

cd /d "%~dp0"
set "EXIT_CODE=0"

if /i "%~1"=="clean" (
    if exist "build" (
        echo Cleaning build directory...
        rmdir /s /q "build"
    )
)

where cmake >nul 2>nul
if errorlevel 1 (
    if exist "C:\msys64\ucrt64\bin\cmake.exe" (
        set "PATH=C:\msys64\ucrt64\bin;%PATH%"
    ) else (
        echo [ERROR] cmake not found in PATH or C:\msys64\ucrt64\bin.
        set "EXIT_CODE=1"
        goto :done
    )
)

if not exist "build\CMakeCache.txt" (
    where ninja >nul 2>nul
    if not errorlevel 1 (
        echo Configuring CMake with Ninja...
        cmake -B build -G Ninja
    ) else (
        echo Configuring CMake with default generator...
        cmake -B build
    )
    if errorlevel 1 (
        echo [ERROR] CMake configuration failed.
        set "EXIT_CODE=1"
        goto :done
    )
)

echo Building Shatranj...
cmake --build build
if errorlevel 1 (
    echo [ERROR] Build failed.
    set "EXIT_CODE=1"
    goto :done
)

echo [OK] Build succeeded: build\Shatranj.exe

:done
echo %cmdcmdline% | find /i "%~nx0"" """ >nul
if not errorlevel 1 (
    echo.
    pause
)
exit /b %EXIT_CODE%
