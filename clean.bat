@echo off
REM List of directories to clean
REM Define directories
set CORE_DIR=core
set SDL_OBJ=%CORE_DIR%\SDL\obj
set BAS_OBJ=%CORE_DIR%\BAS\obj
REM List of directories to create

set TEST_DIR=tests
set TEST_OBJ=%TEST_DIR%\obj
set BIN_DIR=bin
set DLLS_DIR=DLLS

set CORE_OBJ=%SDL_OBJ% %BAS_OBJ%
set OTH_DIRS=%TEST_OBJ% %BIN_DIR%

REM Usage: clean.bat all
REM        clean.bat objs
REM        clean.bat bin
REM Default is all

set TARGET=%1

if "%TARGET%"=="" set TARGET=all

REM Function to clean directories
:clean_dirs
for %%d in (%*) do (
    if exist "%%d" (
        echo Removing %%d
        rmdir /S /Q "%%d"
    ) else (
        echo Directory %%d does not exist, skipping
    )
)
goto :eof

REM Main logic
if /I "%TARGET%"=="all" (
    call :clean_dirs %CORE_OBJS% 
    call :clean_dirs %OTH_DIRS%
) else if /I "%TARGET%"=="objs" (
    call :clean_dirs %CORE_OBJS% %TEST_OBJ%
) else if /I "%TARGET%"=="bin" (
    call :clean_dirs %BIN_DIR%
) else if /I "%TARGET%"=="dlls" (
    del /Q "%BIN_DIR%\*.dll"
) else if /I "%TARGET%"=="help" (
    echo Usage: clean.bat [all|objs|bin|dlls]
) else if /I "%TARGET%"=="core" (
    call :clean_dirs %CORE_OBJS%
) else (
    echo Unknown target: %TARGET%
    echo Usage: clean.bat [all|objs|bin]
)

