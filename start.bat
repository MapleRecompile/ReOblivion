@echo off
setlocal EnableExtensions DisableDelayedExpansion
pushd "%~dp0" || exit /b 1
where node >nul 2>nul
if errorlevel 1 (
  echo Install Node.js 24 or newer.
  goto failed
)
node tools\desktop.mjs
if errorlevel 1 goto failed
popd
exit /b 0
:failed
popd
if not defined CI pause
exit /b 1
