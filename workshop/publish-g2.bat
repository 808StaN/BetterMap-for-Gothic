@echo off
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0..\scripts\workshop.ps1" -Game g2 -Action publish %*
exit /b %errorlevel%
