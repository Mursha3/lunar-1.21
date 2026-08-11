# ============================================================
#  setup_minhook.ps1 — one-shot MinHook v1.3.3 bootstrap
#
#  Downloads the official binary release from GitHub, extracts,
#  and moves MinHook.h + libMinHook.x64.lib into the exact paths
#  ext\MinHook\include\ and ext\MinHook\lib\ that build.bat
#  and CMakeLists.txt expect.
#
#  Usage (from Lunar_V root):
#      powershell -ExecutionPolicy Bypass -File setup_minhook.ps1
#
#  Idempotent: if the files are already in place, it does nothing.
# ============================================================

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

# Resolve Lunar_V root (folder this script lives in)
$root = $PSScriptRoot
if (-not $root) { $root = Split-Path -Parent $MyInvocation.MyCommand.Path }
Set-Location $root

$incDir  = Join-Path $root 'ext\MinHook\include'
$libDir  = Join-Path $root 'ext\MinHook\lib'
$hdrDst  = Join-Path $incDir 'MinHook.h'
$libDst  = Join-Path $libDir 'libMinHook.x64.lib'

# --- Fast path: already installed -------------------------------------------
if ((Test-Path $hdrDst) -and (Test-Path $libDst)) {
    Write-Host "[+] MinHook already present — nothing to do." -ForegroundColor Green
    Write-Host "    $hdrDst"
    Write-Host "    $libDst"
    exit 0
}

New-Item -ItemType Directory -Path $incDir -Force | Out-Null
New-Item -ItemType Directory -Path $libDir -Force | Out-Null

$zipUrl  = 'https://github.com/TsudaKageyu/minhook/releases/download/v1.3.3/MinHook_133_bin.zip'
$zipPath = Join-Path $env:TEMP 'MinHook_133_bin.zip'
$extract = Join-Path $env:TEMP ('MinHook_133_' + [guid]::NewGuid().ToString('N'))

# --- Download ---------------------------------------------------------------
Write-Host "[*] Downloading MinHook 1.3.3 ..." -ForegroundColor Cyan
Write-Host "    $zipUrl"

# TLS 1.2 for GitHub on older PowerShell
try { [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12 } catch {}

# Silence the progress bar — it slows IWR by an order of magnitude on Win PS 5.1.
$prev = $ProgressPreference
$ProgressPreference = 'SilentlyContinue'
try {
    Invoke-WebRequest -Uri $zipUrl -OutFile $zipPath -UseBasicParsing
} finally {
    $ProgressPreference = $prev
}

if (-not (Test-Path $zipPath)) {
    Write-Host "[x] Download failed." -ForegroundColor Red
    exit 1
}

# --- Extract ----------------------------------------------------------------
Write-Host "[*] Extracting ..." -ForegroundColor Cyan
New-Item -ItemType Directory -Path $extract -Force | Out-Null
Expand-Archive -Path $zipPath -DestinationPath $extract -Force

# --- Locate + move the two files we care about ------------------------------
$hdrSrc = Get-ChildItem -Path $extract -Recurse -Filter 'MinHook.h'          -File | Select-Object -First 1
$libSrc = Get-ChildItem -Path $extract -Recurse -Filter 'libMinHook.x64.lib' -File | Select-Object -First 1

if (-not $hdrSrc) { Write-Host "[x] MinHook.h not found in archive."           -ForegroundColor Red; exit 2 }
if (-not $libSrc) { Write-Host "[x] libMinHook.x64.lib not found in archive."  -ForegroundColor Red; exit 3 }

Copy-Item -Path $hdrSrc.FullName -Destination $hdrDst -Force
Copy-Item -Path $libSrc.FullName -Destination $libDst -Force

# --- Cleanup ----------------------------------------------------------------
Remove-Item -Path $zipPath -Force -ErrorAction SilentlyContinue
Remove-Item -Path $extract -Recurse -Force -ErrorAction SilentlyContinue

# --- Verify -----------------------------------------------------------------
if ((Test-Path $hdrDst) -and (Test-Path $libDst)) {
    $hSz = (Get-Item $hdrDst).Length
    $lSz = (Get-Item $libDst).Length
    Write-Host ""
    Write-Host "[+] MinHook installed." -ForegroundColor Green
    Write-Host ("    {0}  ({1} B)" -f $hdrDst, $hSz)
    Write-Host ("    {0}  ({1} B)" -f $libDst, $lSz)
    exit 0
} else {
    Write-Host "[x] Post-install verification failed." -ForegroundColor Red
    exit 4
}
