<#
.SYNOPSIS
  Download Qwen4-35B-A3B-Uncensored Q4_K_M (36 GB), resumable, verified by SHA-256.
.DESCRIPTION
  `hf download` (xet) hung at 99% and left holes in the file, so: plain curl.exe, resume in a loop,
  check size + SHA-256, and only then rename. Needs ~40 GB free on the destination drive.
.EXAMPLE
  .\scripts\get_model.ps1 -Dest D:\models\Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf
#>
param(
  [string]$Dest = (Join-Path (Split-Path $PSScriptRoot) 'models\Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf'),
  [string]$Url = 'https://huggingface.co/OpenUncensored/Qwen4-35B-A3B-Uncensored-GGUF/resolve/main/Qwen4-35B-A3B-Uncensored-Q4_K_M.gguf',
  [string]$Sha256 = '15de1f950864ffa55ab2dcfe1da06addb69cff87e83538afed2165024d329e05',
  [long]$Size = 36007915296,
  [switch]$SkipSpaceCheck   # used for tests with a small file
)
$ErrorActionPreference = 'Stop'
$part = "$Dest.part"
New-Item -ItemType Directory -Force (Split-Path $Dest) | Out-Null

if (Test-Path $Dest) {
  Write-Host "found $Dest, verifying SHA-256 ..."
  if ((Get-FileHash $Dest -Algorithm SHA256).Hash -eq $Sha256) { Write-Host 'OK, nothing to download'; return }
  Write-Host "existing file does not match, re-downloading as $part"
}

if (-not $SkipSpaceCheck) {
  $drive = (Get-Item (Split-Path $Dest)).PSDrive
  if ($drive.Free -lt 40GB) { throw "need ~40 GB free on $($drive.Name):" }
}

for ($try = 1; $try -le 50; $try++) {
  & curl.exe -C - -L --fail --retry 3 -o $part $Url
  if ($LASTEXITCODE -eq 0) { break }
  Write-Host "curl failed (attempt $try), resuming in 5 s ..."; Start-Sleep 5
}

if ((Get-Item $part).Length -ne $Size) { throw "size mismatch: $((Get-Item $part).Length) != $Size" }
Write-Host 'verifying SHA-256 ...'
if ((Get-FileHash $part -Algorithm SHA256).Hash -ne $Sha256) { throw "SHA-256 mismatch, file kept as $part" }
Move-Item $part $Dest -Force
Write-Host "done: $Dest"
