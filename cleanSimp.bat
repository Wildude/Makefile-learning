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

REM Iterate over each directory and remove it if it exists
REM for %%d in (%CORE_DIRS%) do (
REM    if exist "%%d" (
REM        echo Removing %%d
REM        rmdir /S /Q "%%d"
REM    )
REM )
REM for %%f in (%BIN_DIR%\*.dll) do (
REM     if exist "%%f" (
REM        echo Deleting %%f
REM        del /Q "%%f"
REM    )
REM )
REM Optional: also remove DLL copies if needed
REM set BIN_DIR=bin
REM set DLLS_DIR=DLLS
REM for %%f in (%BIN_DIR%\*.dll) do (
REM     if exist "%%f" (
REM         echo Deleting %%f
REM         del /Q "%%f"
REM     )
REM )