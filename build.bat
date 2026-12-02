@echo off
setlocal EnableExtensions DisableDelayedExpansion
REM Build script for Ring Buffer Unit Tests (Windows)
REM Supports MinGW GCC or MSVC

echo Building Ring Buffer Unit Tests...

REM Create build directory if it doesn't exist
if not exist build mkdir build
cd build

REM Find the newest MinGW GCC on the PATH: checks gcc.exe and gcc-<version>.exe
set "GCC_COMPILER="
set "GCC_VERSION="
set "BEST_KEY=0"
for /f "delims=" %%G in ('where gcc.exe 2^>nul') do call :check_gcc "%%G"
for /f "delims=" %%G in ('where gcc-*.exe 2^>nul ^| findstr /i /r "\\gcc-[0-9][0-9.]*\.exe$"') do call :check_gcc "%%G"
if not defined GCC_COMPILER goto :try_msvc

echo Using GCC %GCC_VERSION%: %GCC_COMPILER%

REM Put this GCC's folder first so its own DLLs and mingw32-make are used
for %%G in ("%GCC_COMPILER%") do set "PATH=%%~dpG;%PATH%"

REM CMake remembers its first compiler, so discard the cached configuration
REM if it was made with a different one (CMake paths use forward slashes)
set "GCC_CMAKE=%GCC_COMPILER:\=/%"
if not exist CMakeCache.txt goto :configure_gcc
findstr /i /b /c:"CMAKE_C_COMPILER:" CMakeCache.txt | findstr /i /e /l /c:"=%GCC_CMAKE%" >nul
if not errorlevel 1 goto :configure_gcc
echo Compiler changed; reconfiguring from scratch
del /q CMakeCache.txt
if exist CMakeFiles rmdir /s /q CMakeFiles

:configure_gcc
cmake -G "MinGW Makefiles" "-DCMAKE_C_COMPILER=%GCC_CMAKE%" ..
if errorlevel 1 exit /b 1
mingw32-make
if errorlevel 1 exit /b 1
goto :build_complete

:try_msvc
REM Check for MSVC
where cl >nul 2>&1
if errorlevel 1 goto :no_compiler
echo Using MSVC compiler
cmake ..
if errorlevel 1 exit /b 1
cmake --build .
if errorlevel 1 exit /b 1
goto :build_complete

:no_compiler
echo ERROR: No compiler found!
echo Please install one of the following:
echo   - MinGW GCC: https://sourceforge.net/projects/mingw/
echo   - Visual Studio: https://visualstudio.microsoft.com/
exit /b 1

:build_complete
echo.
echo Build complete! Run tests with:
echo   cd build
echo   test_runner.exe
cd ..
exit /b 0

REM ---------------------------------------------------------------------------
REM check_gcc "path": remember this compiler if it is newer than the best so far.
REM Skips compilers that aren't MinGW (e.g. Cygwin) or are really Clang.
:check_gcc
"%~1" -dumpmachine 2>nul | findstr /i "mingw" >nul
if errorlevel 1 exit /b 0
"%~1" --version 2>nul | findstr /i "clang" >nul
if not errorlevel 1 exit /b 0
set "VERSION="
for /f "delims=" %%V in ('""%~1" -dumpfullversion -dumpversion"') do set "VERSION=%%V"
if not defined VERSION exit /b 0
set "KEY="
for /f "tokens=1-3 delims=.-" %%A in ("%VERSION%.0.0") do set /a "KEY=%%A * 1000000 + %%B * 1000 + %%C" 2>nul
if not defined KEY exit /b 0
if %KEY% LEQ %BEST_KEY% exit /b 0
set "BEST_KEY=%KEY%"
set "GCC_VERSION=%VERSION%"
set "GCC_COMPILER=%~1"
exit /b 0
