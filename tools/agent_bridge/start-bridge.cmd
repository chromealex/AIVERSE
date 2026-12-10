@echo off
rem AIVERSE Agent Bridge: one-click start on Windows (double-click). Usage: start-bridge.cmd [GAME_FOLDER]
rem Needs Python 3.10+ (py launcher) and openssl (Git for Windows) or the "cryptography" package.
setlocal
set "HERE=%~dp0"
if "%AIVERSE_ENGINE_DIR%"=="" (set "REPO=%HERE%..\..") else (set "REPO=%AIVERSE_ENGINE_DIR%")
set "BR=%REPO%\tools\agent_bridge"
if "%AIVERSE_BRIDGE_HOME%"=="" (set "HOMEDIR=%USERPROFILE%\.aiverse\agent-bridge") else (set "HOMEDIR=%AIVERSE_BRIDGE_HOME%")
if "%AIVERSE_BRIDGE_PORT%"=="" (set "PORT=8443") else (set "PORT=%AIVERSE_BRIDGE_PORT%")
if not exist "%HOMEDIR%" mkdir "%HOMEDIR%"
set "PROJECT=%~1"
if "%PROJECT%"=="" if exist "%HOMEDIR%\launcher.txt" set /p PROJECT=<"%HOMEDIR%\launcher.txt"
if "%PROJECT%"=="" set /p PROJECT=Game folder (with game.json): 
if not exist "%PROJECT%\game.json" (echo No game.json in that folder. & pause & exit /b 2)
>"%HOMEDIR%\launcher.txt" echo %PROJECT%
set "PY=py -3"
if not exist "%HOMEDIR%\venv\Scripts\python.exe" (
  echo First run: creating the bridge Python environment ^(MCP SDK, cryptography^) ...
  %PY% -m venv "%HOMEDIR%\venv" && "%HOMEDIR%\venv\Scripts\python.exe" -m pip install -q -r "%BR%\requirements.txt" cryptography
)
if exist "%HOMEDIR%\venv\Scripts\python.exe" set "PY=%HOMEDIR%\venv\Scripts\python.exe"
echo Keep this computer awake while testing (sleep stops the bridge). Allow Python in Windows Firewall when asked (Private networks).
%PY% "%BR%\run_bridge.py" --home "%HOMEDIR%" start --project "%PROJECT%" --engine "%REPO%" --port %PORT%
pause
