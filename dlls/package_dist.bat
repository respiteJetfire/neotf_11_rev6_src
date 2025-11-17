@echo off
setlocal ENABLEDELAYEDEXPANSION

REM Root of repo is one level up from this script
set "SCRIPT_DIR=%~dp0"
set "ROOT_DIR=%SCRIPT_DIR%.."
set "DIST_DIR=%ROOT_DIR%\dist\windows"

if "%MINGW_BIN%"=="" set "MINGW_BIN=C:\mingw32\bin"

if not exist "%MINGW_BIN%" (
    echo [package_dist] ERROR: MINGW_BIN directory "%MINGW_BIN%" not found.
    echo Set MINGW_BIN to your MinGW-w64 bin path before running this script.
    exit /b 1
)

if not exist "%SCRIPT_DIR%ntf.dll" (
    echo [package_dist] ERROR: ntf.dll not found in "%SCRIPT_DIR%".
    echo Build the DLL first (mingw32-make -f Makefile.mingw) and re-run.
    exit /b 1
)

for %%d in ("%ROOT_DIR%\dist" "%DIST_DIR%") do (
    if not exist "%%d" mkdir "%%d"
)

echo [package_dist] Copying ntf.dll to %DIST_DIR%
copy /Y "%SCRIPT_DIR%ntf.dll" "%DIST_DIR%\ntf.dll" >nul

set DLL_LIST=libstdc++-6.dll^|
    api-ms-win-crt-convert-l1-1-0.dll^|
    api-ms-win-crt-heap-l1-1-0.dll^|
    api-ms-win-crt-math-l1-1-0.dll^|
    api-ms-win-crt-private-l1-1-0.dll^|
    api-ms-win-crt-runtime-l1-1-0.dll^|
    api-ms-win-crt-stdio-l1-1-0.dll^|
    api-ms-win-crt-string-l1-1-0.dll

for %%f in (%DLL_LIST%) do (
    set "DLL_NAME=%%~f"
    set "SRC_PATH=%MINGW_BIN%\!DLL_NAME!"
    if not exist "!SRC_PATH!" (
        echo [package_dist] WARNING: !DLL_NAME! not found in %MINGW_BIN%.
    ) else (
        echo [package_dist] Copying !DLL_NAME!
        copy /Y "!SRC_PATH!" "%DIST_DIR%\!DLL_NAME!" >nul
    )
)

echo [package_dist] Output ready in %DIST_DIR%
endlocal
