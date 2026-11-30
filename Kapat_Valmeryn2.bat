@echo off
title Valmeryn2 Server Kapatma
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0Server\stop_valmeryn2.ps1"
pause
