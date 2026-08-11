# ============================================================
#  Lunar_V — CMake equivalent of build.bat
#  Usage:
#    cmake -S . -B build -A x64 -DJDK_ROOT="C:/Program Files/Java/jdk-21"
#    cmake --build build --config Release
# ============================================================
cmake_minimum_required(VERSION 3.24)
project(Lunar_V LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT WIN32)
    message(FATAL_ERROR "Windows only.")
endif()

# --- static CRT, no exceptions on RTTI need, x64 only -----------------------
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

if(NOT DEFINED JDK_ROOT)
    if(DEFINED ENV{JAVA_HOME})
        set(JDK_ROOT "$ENV{JAVA_HOME}")
    else()
        message(FATAL_ERROR "Set -DJDK_ROOT=... or JAVA_HOME env var (JDK 17+).")
    endif()
endif()

set(MINHOOK_ROOT "${CMAKE_SOURCE_DIR}/ext/MinHook")
if(NOT EXISTS "${MINHOOK_ROOT}/lib/libMinHook.x64.lib")
    message(FATAL_ERROR "Drop libMinHook.x64.lib into ext/MinHook/lib and MinHook.h into ext/MinHook/include.")
endif()

set(COMMON_CXX_OPTIONS
    /nologo /EHsc /GS- /permissive- /W3
    /Zc:preprocessor
    /DUNICODE /D_UNICODE
    $<$<CONFIG:Release>:/O2>)

set(COMMON_INCLUDES
    ${CMAKE_SOURCE_DIR}/include
    ${MINHOOK_ROOT}/include
    ${JDK_ROOT}/include
    ${JDK_ROOT}/include/win32)

# --- payload.dll -----------------------------------------------------------
add_library(payload SHARED
    src/payload/payloadmain.cpp
    src/payload/jni_hook.cpp
    src/payload/jni_cache.cpp
    src/payload/esp_hook.cpp
    src/payload/entity_loop.cpp
    src/payload/self_destruct.cpp
    src/common/forensic_snapshot.cpp
    src/common/snapshot_wire.cpp)
target_include_directories(payload PRIVATE ${COMMON_INCLUDES})
target_compile_options    (payload PRIVATE ${COMMON_CXX_OPTIONS})
target_link_libraries(payload PRIVATE
    ${MINHOOK_ROOT}/lib/libMinHook.x64.lib
    kernel32 user32 gdi32 advapi32 ntdll opengl32 psapi)
set_target_properties(payload PROPERTIES
    OUTPUT_NAME "payload"
    PREFIX ""
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# --- .rc consumes payload.dll from build root ------------------------------
# rc.exe reads the DLL at .rc compile time, so we must sit next to it.
add_custom_command(TARGET payload POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "$<TARGET_FILE:payload>"
            "${CMAKE_SOURCE_DIR}/src/loader/payload.dll")

# --- loader.exe ------------------------------------------------------------
add_executable(loader
    src/loader/main.cpp
    src/loader/manual_mapper.cpp
    src/loader/payload_resource.rc
    src/common/forensic_snapshot.cpp
    src/common/snapshot_wire.cpp)
target_include_directories(loader PRIVATE ${COMMON_INCLUDES})
target_compile_options    (loader PRIVATE ${COMMON_CXX_OPTIONS})
target_link_libraries(loader PRIVATE
    kernel32 user32 advapi32 ntdll psapi)
set_target_properties(loader PROPERTIES
    OUTPUT_NAME "loader"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    LINK_FLAGS "/ENTRY:wmainCRTStartup /SUBSYSTEM:CONSOLE")

# loader must build AFTER payload so the .rc has the DLL to embed.
add_dependencies(loader payload)

# --- scrub intermediate DLL from src/loader after loader is linked ---------
add_custom_command(TARGET loader POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E remove -f
            "${CMAKE_SOURCE_DIR}/src/loader/payload.dll")
