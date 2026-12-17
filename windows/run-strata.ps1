<#
.SYNOPSIS  Start the Strata server (OpenAI-compatible API + web UI at http://127.0.0.1:8080/) in the foreground.
.NOTES     Keep this window open; closing it stops the server. Restarting drops the prompt cache.
           To open the server to other machines use -BindHost 0.0.0.0 (no authentication!).
#>
param(
  [string]$DataDir = (Join-Path $env:USERPROFILE 'Strata-qwen4'),
  [string]$BindHost = '127.0.0.1',
  [int]$Port = 8080,
  [string]$StrataHome = (Join-Path $env:LOCALAPPDATA 'Strata')
)
$cfg = Join-Path $DataDir 'run-config.json'
if (-not (Test-Path $cfg)) { throw "no $cfg - run windows\setup-strata.ps1 first" }
& (Join-Path $StrataHome 'terminal\current\bin\strata.cmd') serve --profile $cfg --host $BindHost --port $Port
