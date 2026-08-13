cmake_minimum_required(VERSION 3.20)
project(ChronosModule CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

add_library(chronos_module MODULE
    src/module_main.cpp
    src/core/api_resolver.cpp
    src/core/memory_manager.cpp
    src/core/string_vault.cpp
    src/core/config.cpp
    src/core/unload_handler.cpp
    src/hooks/hook_manager.cpp
    src/hooks/opengl_hook.cpp
    src/hooks/game_tick_hook.cpp
    src/features/esp/esp_module.cpp
    src/features/esp/entity_scanner.cpp
    src/features/esp/world_to_screen.cpp
    src/features/esp/esp_renderer.cpp
    src/features/reach/reach_module.cpp
    src/features/reach/reach_finder.cpp
    src/features/triggerbot/triggerbot_module.cpp
    src/features/triggerbot/crosshair_check.cpp
    src/features/triggerbot/input_simulator.cpp
    src/jvm/jvm_bridge.cpp
    src/jvm/class_resolver.cpp
    src/jvm/field_accessor.cpp
    src/features/menu/cheat_menu.cpp
    src/stealth/anti_detect.cpp
    src/stealth/streamproof.cpp
    src/core/crt_stubs.cpp
)

target_include_directories(chronos_module PRIVATE
    src
    include
)

target_compile_definitions(chronos_module PRIVATE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    CHRONOS_INTERNAL
)

target_compile_options(chronos_module PRIVATE
    /O2 /MT /GS- /Gs9999999
    /Gy
    /GR-
    /W3
)

if(MSVC)
    target_compile_options(chronos_module PRIVATE /EHs-c-)
endif()

set_target_properties(chronos_module PROPERTIES
    OUTPUT_NAME "chronos_module"
    SUFFIX ".dll"
)

target_link_options(chronos_module PRIVATE
    /NODEFAULTLIB
    /ENTRY:module_entry
    /SUBSYSTEM:WINDOWS
    /DLL
    /MERGE:.rdata=.text
    /MERGE:.data=.text
    /SECTION:.text,ERW
    /alternatename:memcpy=pic_memcpy_link
    /alternatename:memset=pic_memset_link
)
