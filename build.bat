@echo off
REM Build script for MMTerm-Win32 using MinGW or MSVC

echo MMTerm-Win32 Build Script
echo ========================

REM Check if we're using MinGW
where /q g++
if %ERRORLEVEL% == 0 (
    echo Found MinGW, building with g++...
    mingw32-make
    if %ERRORLEVEL% == 0 (
        echo.
        echo Build successful! Created mmterm32.exe
    ) else (
        echo.
        echo Build failed!
        exit /b 1
    )
    goto :end
)

REM Check if we're using MSVC
where /q cl
if %ERRORLEVEL% == 0 (
    echo Found MSVC, building with cl.exe...

    if not exist build mkdir build

    cl /nologo /O2 /EHsc /std:c++14 /Iinclude ^
       src\main.cpp src\telnet.cpp src\terminal.cpp ^
       src\config.cpp src\macro.cpp src\automation.cpp ^
       src\recorder.cpp ^
       /Fe:mmterm32.exe /Fobuild\ ^
       ws2_32.lib

    if %ERRORLEVEL% == 0 (
        echo.
        echo Build successful! Created mmterm32.exe
    ) else (
        echo.
        echo Build failed!
        exit /b 1
    )
    goto :end
)

echo Error: No compiler found!
echo Please install MinGW-w64 or Microsoft Visual C++
exit /b 1

:end
echo.
echo Run with: mmterm32.exe [database_name]
pause
