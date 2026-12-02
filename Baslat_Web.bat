@echo off
title Valmeryn2 Web Sunucusu
cd /d "%~dp0Web"
echo Valmeryn2 Web baslatiliyor: http://localhost:3000
node server.mjs
pause
