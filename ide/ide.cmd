@echo off
rem What the IDE projects run, see ide\README.md: ide.cmd build, rebuild or clean, then Compact, NormalMatching,
rem NormalX32, Modern or ModernOpt.
rem It runs tools\ide.py with GTASA_PYTHON if that is set, else with the py launcher, else with python from the PATH.
rem Written by tools\gen-ide.py.
setlocal
set "GTASA_IDE_SCRIPT=%~dp0..\tools\ide.py"
if defined GTASA_PYTHON goto given
where py >nul 2>nul
if errorlevel 1 goto path
call py -3 "%GTASA_IDE_SCRIPT%" %*
exit /b %ERRORLEVEL%
:path
call python "%GTASA_IDE_SCRIPT%" %*
exit /b %ERRORLEVEL%
:given
call "%GTASA_PYTHON%" "%GTASA_IDE_SCRIPT%" %*
exit /b %ERRORLEVEL%
