@echo off
cd /d D:\Strata-data\uncensored\probe
call "C:\Users\sshuser\AppData\Local\Strata\terminal\current\bin\strata.cmd" serve --profile D:\Strata-data\uncensored\probe\config-M.json --host 127.0.0.1 --port 8080 > serve-M.out 2> serve-M.err
