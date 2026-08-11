# ============================================================
#  setup_imgui.ps1 — Dear ImGui bootstrap (master branch)
#
#  Downloads core ImGui + Win32/OpenGL3 backends directly from
#  raw.githubusercontent.com and lays them out at:
#     ext\ImGui\               (core .h/.cpp)
#     ext\ImGui\backends\      (Win32 + OpenGL3 impls)
#
#  Idempotent: skips files already on disk. Re-run after a
#  master-branch bump to refresh.
# ============================================================
$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$root = $PSScriptRoot
if (-not $root) { $root = Split-Path -Parent $MyInvocation.MyCommand.Path }
Set-Location $root

$imguiRoot = Join-Path $root 'ext\ImGui'
$backends  = Join-Path $imguiRoot 'backends'
New-Item -ItemType Directory -Path $imguiRoot -Force | Out-Null
New-Item -ItemType Directory -Path $backends  -Force | Out-Null

# TLS 1.2 for GitHub raw
try { [Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12 } catch {}

$base = 'https://raw.githubusercontent.com/ocornut/imgui/master'

# On-wire file list: relative path in the imgui repo -> local subfolder
$files = @(
    @{ Rel='imgui.h';                    Dst=$imguiRoot },
    @{ Rel='imgui.cpp';                  Dst=$imguiRoot },
    @{ Rel='imgui_internal.h';           Dst=$imguiRoot },
    @{ Rel='imgui_draw.cpp';             Dst=$imguiRoot },
    @{ Rel='imgui_tables.cpp';           Dst=$imguiRoot },
    @{ Rel='imgui_widgets.cpp';          Dst=$imguiRoot },
    @{ Rel='imstb_rectpack.h';           Dst=$imguiRoot },
    @{ Rel='imstb_textedit.h';           Dst=$imguiRoot },
    @{ Rel='imstb_truetype.h';           Dst=$imguiRoot },
    @{ Rel='imconfig.h';                 Dst=$imguiRoot },
    @{ Rel='backends/imgui_impl_win32.h';           Dst=$backends },
    @{ Rel='backends/imgui_impl_win32.cpp';         Dst=$backends },
    @{ Rel='backends/imgui_impl_opengl3.h';         Dst=$backends },
    @{ Rel='backends/imgui_impl_opengl3.cpp';       Dst=$backends },
    @{ Rel='backends/imgui_impl_opengl3_loader.h';  Dst=$backends }
)

$prev = $ProgressPreference
$ProgressPreference = 'SilentlyContinue'

$fetched = 0
$skipped = 0
try {
    foreach ($f in $files) {
        $leaf = Split-Path $f.Rel -Leaf
        $out  = Join-Path $f.Dst $leaf
        if (Test-Path $out) {
            $skipped++
            continue
        }
        $url = "$base/$($f.Rel)"
        Write-Host ("[*] {0}" -f $f.Rel) -ForegroundColor Cyan
        Invoke-WebRequest -Uri $url -OutFile $out -UseBasicParsing
        if (-not (Test-Path $out) -or ((Get-Item $out).Length -lt 32)) {
            throw "Download of $($f.Rel) failed or produced empty file."
        }
        $fetched++
    }
} finally {
    $ProgressPreference = $prev
}

Write-Host ""
Write-Host "[+] ImGui ready." -ForegroundColor Green
Write-Host ("    Fetched: {0}   Skipped (already present): {1}" -f $fetched, $skipped)
Write-Host "    Core   : $imguiRoot"
Write-Host "    Backends: $backends"
exit 0
