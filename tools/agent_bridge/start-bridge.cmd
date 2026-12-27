@echo off
rem Nemi Agent Bridge: one-click start on Windows (double-click). Usage: start-bridge.cmd [GAME_FOLDER]
rem Needs Python 3.10+ (py launcher) and openssl (Git for Windows) or the "cryptography" package.
setlocal
set "HERE=%~dp0"
if "%NEMI_ENGINE_DIR%"=="" (set "REPO=%HERE%..\..") else (set "REPO=%NEMI_ENGINE_DIR%")
set "BR=%REPO%\tools\agent_bridge"
if "%NEMI_BRIDGE_HOME%"=="" (set "HOMEDIR=%USERPROFILE%\.nemi\agent-bridge") else (set "HOMEDIR=%NEMI_BRIDGE_HOME%")
if "%NEMI_BRIDGE_PORT%"=="" (set "PORT=8443") else (set "PORT=%NEMI_BRIDGE_PORT%")
if "%NEMI_BRIDGE_HOME%"=="" if not exist "%HOMEDIR%" if exist "%USERPROFILE%\.aiverse\agent-bridge" set "HOMEDIR=%USERPROFILE%\.aiverse\agent-bridge"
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
