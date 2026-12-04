@echo off
setlocal

cd /d "%~dp0"
set "EXIT_CODE=0"

if exist "C:\msys64\ucrt64\bin" (
    set "PATH=C:\msys64\ucrt64\bin;%PATH%"
)

if not exist "build\Shatranj.exe" (
    echo Executable not found. Running build.bat first...
    call "%~dp0build.bat"
    if errorlevel 1 (
        set "EXIT_CODE=1"
        goto :done
    )
)

"%~dp0build\Shatranj.exe" %*
set "EXIT_CODE=%errorlevel%"

:done
if not "%EXIT_CODE%"=="0" goto :check_pause
if /i "%~1"=="--test" goto :check_pause
exit /b %EXIT_CODE%

:check_pause
echo %cmdcmdline% | find /i "%~nx0"" """ >nul
if not errorlevel 1 (
    echo.
    pause
)
exit /b %EXIT_CODE%
