<#
.SYNOPSIS
  Windows + NVIDIA: build the Strata pack for Qwen4-35B-A3B-Uncensored Q4_K_M and write run-config.json.
.DESCRIPTION
  Stock `strata launch` does not recognise this model ("not a model size Strata knows"), so we build
  the pack ourselves with two tools that ship inside Strata Terminal:
    1. tools\qwen4_split_gguf.py  GGUF -> trunk40.gguf  (cuts the MTP block and the n-gram table, splits merged tensors; byte-exact slices)
    2. tools\iq_pack.py --compat-bf16  trunk40.gguf -> pack\ (index, dense weights, tokenizer)
  then write run-config.json with our tuned settings (resident experts, int8 KV, learned expert profile).
  Needs: Strata Terminal + engine installed (see README), the model GGUF, ~25 GB free in -DataDir.
  PUT THE MODEL AND -DataDir ON AN SSD: cache misses are read from trunk40.gguf and from the original GGUF (n-gram table);
  a hard disk will be much slower (not measured by us). Our measurements had both on a SATA SSD.
.EXAMPLE
  .\windows\setup-strata.ps1 -Model C:\models\Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf -DataDir C:\Strata-qwen4
#>
param(
  [Parameter(Mandatory)][string]$Model,
  [string]$DataDir = (Join-Path $env:USERPROFILE 'Strata-qwen4'),
  [int]$Context = 100000,       # the value all our measurements used (16 GB RAM, int8 KV); RAM gets tight at very long contexts - lower it if the pagefile grows
  [string]$StrataHome = (Join-Path $env:LOCALAPPDATA 'Strata')
)
$ErrorActionPreference = 'Stop'
function Run($exe, $argList) { & $exe @argList; if ($LASTEXITCODE -ne 0) { throw "failed: $exe $($argList -join ' ')" } }

$term = Join-Path $StrataHome 'terminal\current'
$py   = Join-Path $term 'python\python.exe'
if (-not (Test-Path $py)) { throw "Strata Terminal not found in $term - install it first (README, 'Windows + NVIDIA')" }
$engine = Get-ChildItem (Join-Path $StrataHome 'components\shapes\q4_lite\engine') -Directory -ErrorAction SilentlyContinue |
  Where-Object Name -like '*windows-x86_64-cuda*' | Sort-Object Name -Descending | Select-Object -First 1
if (-not $engine) { throw "no CUDA engine installed - run:  $term\bin\strata.cmd update" }
$exe = Join-Path $engine.FullName 'strata.exe'
if (-not (Test-Path $Model)) { throw "model not found: $Model (scripts\get_model.ps1 downloads it)" }

New-Item -ItemType Directory -Force $DataDir | Out-Null
$trunk = Join-Path $DataDir 'trunk40.gguf'
$pack  = Join-Path $DataDir 'pack'

if (-not (Test-Path $trunk)) { Write-Host '1/3 split GGUF -> trunk40.gguf (~22 GB, a few minutes) ...'
  Run $py @((Join-Path $term 'tools\qwen4_split_gguf.py'), '--gguf', $Model, '--out', $trunk) }
if (-not (Test-Path (Join-Path $pack 'index.txt'))) { Write-Host '2/3 pack ...'
  Run $py @((Join-Path $term 'tools\iq_pack.py'), '--gguf', $trunk, '--out', $pack, '--compat-bf16') }

# Learned expert profile (which experts are hot). NOT the uniform expert-profile-40x256.bin: its expert order is by id, not heat.
$profile = Join-Path $DataDir 'expert-profile-learned.bin'
if (-not (Test-Path $profile)) { Copy-Item (Join-Path $PSScriptRoot 'expert-profile-learned.bin') $profile }

Write-Host '3/3 run-config.json'
$cfg = [ordered]@{
  exe = $exe; model_name = 'qwen4-35b-a3b-uncensored-strata'
  args = @('--pack', $pack, '--native', $trunk, '--native-dense-gguf', $trunk, '--ple-gguf', (Resolve-Path $Model).Path,
           '--expert-profile', $profile, '--expert-profile-save', $profile,
           '--resident-experts', '--expert-cache', 'auto', '--prefill', '4096', '--max-context', "$Context",
           '--kv', 'int8', '--spec', '2', '--vram-reserve-mib', '512', '--gpu', '0', '--kv-grow')
  gpu = @(0); env = [ordered]@{ STRATA_PREFILL_CPU_SHARE = '0' }
  tokenizer = (Join-Path $pack 'tokenizer')
}
[IO.File]::WriteAllText((Join-Path $DataDir 'run-config.json'), ($cfg | ConvertTo-Json -Depth 5), (New-Object Text.UTF8Encoding $false))
Write-Host "Ready. Start the server with:  .\windows\run-strata.ps1 -DataDir $DataDir"
