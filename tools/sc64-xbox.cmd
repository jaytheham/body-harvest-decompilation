@echo off
title SC64 Xbox controller
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0sc64-xbox.ps1" %*
pause
