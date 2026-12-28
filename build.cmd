@echo off
rem Compila moneta.exe. Requer cobc (GnuCOBOL) no PATH.
cd /d "%~dp0"
cobc -x -free -std=default -O2 -fnot-reserved=RECEIVED -fnot-reserved=NAME -fnot-reserved=CAPACITY -fstatic-call -I src -o moneta.exe src\moneta.cob src\config.cob src\json.cob src\iris.cob src\events.cob src\commands.cob src\update.cob src\system.c -lws2_32
