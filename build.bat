@echo off
setlocal enabledelayedexpansion

cd /d "%~dp0"
set "EXIT_CODE=0"
set "CHECK_ONLY=0"

if /i "%~1"=="--check" set "CHECK_ONLY=1"
if /i "%~1"=="clean" (
    if exist "build" (
        echo Cleaning build directory...
        rmdir /s /q "build"
    )
)

if exist "C:\msys64\ucrt64\bin" (
    where cmake >nul 2>nul || set "PATH=C:\msys64\ucrt64\bin;%PATH%"
    where g++ >nul 2>nul || set "PATH=C:\msys64\ucrt64\bin;%PATH%"
    where libsfml-graphics-3.dll >nul 2>nul || set "PATH=C:\msys64\ucrt64\bin;%PATH%"
)

call :verify_requirements
if errorlevel 1 (
    set "EXIT_CODE=1"
    goto :done
)

if "%CHECK_ONLY%"=="1" goto :done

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
goto :done

:verify_requirements
if not exist "requirements.txt" (
    echo [ERROR] requirements.txt not found.
    exit /b 1
)
echo Checking requirements from requirements.txt...
for /f "usebackq eol=# tokens=1,2 delims=>= " %%A in ("requirements.txt") do (
    call :check_item "%%~A" "%%~B"
    if errorlevel 1 exit /b 1
)
exit /b 0

:check_item
set "ITEM=%~1"
set "REQ_VER=%~2"
if "%ITEM%"=="" exit /b 0

if "%REQ_VER%"=="" (
    if not exist "%ITEM%" (
        echo [ERROR] Missing required path: %ITEM%
        exit /b 1
    )
    echo [OK] %ITEM%
    exit /b 0
)

for /f "tokens=1,2 delims=." %%x in ("%REQ_VER%") do (
    set "REQ_MAJ=%%x"
    set "REQ_MIN=0"
    if not "%%y"=="" set "REQ_MIN=%%y"
)

if /i "%ITEM%"=="cmake" (
    where cmake >nul 2>nul || (echo [ERROR] cmake not found.& exit /b 1)
    set "ACT_VER="
    for /f "tokens=3" %%v in ('cmake --version 2^>nul') do if "!ACT_VER!"=="" set "ACT_VER=%%v"
    call :cmp_ver "cmake" "!ACT_VER!" "%REQ_VER%"
    exit /b !errorlevel!
)

if /i "%ITEM%"=="g++" (
    where g++ >nul 2>nul || (echo [ERROR] g++ not found.& exit /b 1)
    set "ACT_VER="
    for /f "tokens=1" %%v in ('g++ -dumpversion 2^>nul') do if "!ACT_VER!"=="" set "ACT_VER=%%v"
    call :cmp_ver "g++" "!ACT_VER!" "%REQ_VER%"
    exit /b !errorlevel!
)

if /i "%ITEM%"=="sfml" (
    set "ACT_VER="
    set "SFML_CFG=C:\msys64\ucrt64\include\SFML\Config.hpp"
    if exist "!SFML_CFG!" (
        set "S_MAJ="
        set "S_MIN=0"
        for /f "tokens=3" %%v in ('findstr /b /c:"#define SFML_VERSION_MAJOR" "!SFML_CFG!" 2^>nul') do set "S_MAJ=%%v"
        for /f "tokens=3" %%v in ('findstr /b /c:"#define SFML_VERSION_MINOR" "!SFML_CFG!" 2^>nul') do set "S_MIN=%%v"
        if not "!S_MAJ!"=="" set "ACT_VER=!S_MAJ!.!S_MIN!"
    )
    if "!ACT_VER!"=="" (
        where libsfml-graphics-%REQ_MAJ%.dll >nul 2>nul && set "ACT_VER=%REQ_MAJ%.0"
    )
    if "!ACT_VER!"=="" (
        where sfml-graphics-%REQ_MAJ%.dll >nul 2>nul && set "ACT_VER=%REQ_MAJ%.0"
    )
    if "!ACT_VER!"=="" (
        echo [ERROR] sfml^>=%REQ_VER% not found.
        exit /b 1
    )
    call :cmp_ver "sfml" "!ACT_VER!" "%REQ_VER%"
    exit /b !errorlevel!
)

echo [ERROR] Unknown requirement in requirements.txt: %ITEM%
exit /b 1

:cmp_ver
set "C_NAME=%~1"
set "C_ACT=%~2"
set "C_REQ=%~3"
if "%C_ACT%"=="" (
    echo [ERROR] Could not determine version for %C_NAME%.
    exit /b 1
)
for /f "tokens=1,2 delims=." %%x in ("%C_ACT%") do (
    set "A_MAJ=%%x"
    set "A_MIN=0"
    if not "%%y"=="" set "A_MIN=%%y"
)
if %A_MAJ% lss %REQ_MAJ% (
    echo [ERROR] %C_NAME% %C_ACT% ^< required %C_REQ%.
    exit /b 1
)
if %A_MAJ% equ %REQ_MAJ% if %A_MIN% lss %REQ_MIN% (
    echo [ERROR] %C_NAME% %C_ACT% ^< required %C_REQ%.
    exit /b 1
)
echo [OK] %C_NAME% %C_ACT% ^(requires ^>=%C_REQ%^)
exit /b 0

:done
if "%CHECK_ONLY%"=="0" (
    echo %cmdcmdline% | find /i "%~nx0"" """ >nul
    if not errorlevel 1 (
        echo.
        pause
    )
)
exit /b %EXIT_CODE%
