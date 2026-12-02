@echo off
setlocal
where node.exe >nul 2>&1
if errorlevel 1 goto localnode
node "%~dp0watch-class-hierarchies.mjs"
exit /b %errorlevel%

:localnode
set "HIERARCHY_NODE="
for /d %%N in ("%LOCALAPPDATA%\Programs\node-v*-win-x64") do if exist "%%~fN\node.exe" set "HIERARCHY_NODE=%%~fN\node.exe"
if not defined HIERARCHY_NODE (
    echo Node.js 22 or newer is required. Install it and add node to PATH. 1>&2
    exit /b 1
)
"%HIERARCHY_NODE%" "%~dp0watch-class-hierarchies.mjs"
exit /b %errorlevel%
