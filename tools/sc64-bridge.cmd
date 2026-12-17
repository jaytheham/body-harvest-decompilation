@echo off
title SC64 bridge
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0sc64-bridge.ps1" || pause
