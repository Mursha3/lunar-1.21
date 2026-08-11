@echo off
REM ============================================================
REM  Lunar_V build.bat — MSVC x64, /std:c++20, /MT, no CRT deps.
REM
REM  Prereqs:
REM    * "x64 Native Tools Command Prompt for VS 2022" active
REM      (cl.exe, rc.exe, link.exe in PATH).
REM    * JAVA_HOME set to a JDK 17+ install (jni.h + jni_md.h).
REM    * MinHook:
REM        ext\MinHook\include\MinHook.h
REM        ext\MinHook\lib\libMinHook.x64.lib
REM
REM  Order of operations (matches the runtime pipeline):
REM    1) compile common/*.cpp  (used by both loader and payload)
REM    2) compile+link payload.dll
REM    3) rc.exe compiles payload_resource.rc — embeds payload.dll
REM    4) compile+link loader.exe with the embedded resource
REM ============================================================
setlocal enableextensions
pushd "%~dp0"

if not defined JAVA_HOME (
    echo [!] JAVA_HOME is not set. Point it at a JDK 17+ install.
    goto :fail
)
if not exist "ext\MinHook\include\MinHook.h" (
    echo [!] Missing ext\MinHook\include\MinHook.h
    goto :fail
)
if not exist "ext\MinHook\lib\libMinHook.x64.lib" (
    echo [!] Missing ext\MinHook\lib\libMinHook.x64.lib
    goto :fail
)

set OUT=build
if not exist "%OUT%" mkdir "%OUT%"

set CXXFLAGS=/nologo /std:c++20 /EHsc /MT /GS- /O2 /W3 /Zc:preprocessor /DUNICODE /D_UNICODE /permissive-
set INCLUDES=/I include /I ext\MinHook\include /I "%JAVA_HOME%\include" /I "%JAVA_HOME%\include\win32"

REM ---- 1) payload.dll --------------------------------------------------------
echo [*] Compiling payload.dll ...
cl %CXXFLAGS% %INCLUDES% /LD ^
    src\payload\payloadmain.cpp ^
    src\payload\jni_hook.cpp ^
    src\payload\jni_cache.cpp ^
    src\payload\esp_hook.cpp ^
    src\payload\entity_loop.cpp ^
    src\payload\self_destruct.cpp ^
    src\common\forensic_snapshot.cpp ^
    src\common\snapshot_wire.cpp ^
    /Fe"%OUT%\payload.dll" /Fo"%OUT%\\" ^
    /link /MACHINE:X64 /SUBSYSTEM:WINDOWS /DYNAMICBASE /NXCOMPAT ^
    /NODEFAULTLIB:MSVCRT ^
    ext\MinHook\lib\libMinHook.x64.lib ^
    kernel32.lib user32.lib gdi32.lib advapi32.lib ^
    ntdll.lib opengl32.lib psapi.lib
if errorlevel 1 goto :fail

REM ---- 2) compile the payload .rc — rc.exe reads build\payload.dll ---------
echo [*] Packing payload.dll into resource ...
copy /Y "%OUT%\payload.dll" "src\loader\payload.dll" >nul
rc /nologo /fo "%OUT%\payload_resource.res" src\loader\payload_resource.rc
if errorlevel 1 goto :fail

REM ---- 3) loader.exe --------------------------------------------------------
echo [*] Compiling loader.exe ...
cl %CXXFLAGS% %INCLUDES% ^
    src\loader\main.cpp ^
    src\loader\manual_mapper.cpp ^
    src\common\forensic_snapshot.cpp ^
    src\common\snapshot_wire.cpp ^
    "%OUT%\payload_resource.res" ^
    /Fe"%OUT%\loader.exe" /Fo"%OUT%\\" ^
    /link /MACHINE:X64 /SUBSYSTEM:CONSOLE /DYNAMICBASE /NXCOMPAT ^
    /ENTRY:wmainCRTStartup ^
    kernel32.lib user32.lib advapi32.lib ^
    ntdll.lib psapi.lib
if errorlevel 1 goto :fail

REM ---- 4) scrub the intermediate copy of payload.dll from src ---------------
del /Q "src\loader\payload.dll" 2>nul

echo.
echo [+] Build OK.
echo     %OUT%\payload.dll   ^<- embedded resource inside loader.exe
echo     %OUT%\loader.exe    ^<- ship this. drops nothing at runtime.
popd
exit /b 0

:fail
echo [x] Build failed.
popd
exit /b 1
