cmake_minimum_required(VERSION 3.20)
project(PerfMonitor CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

add_executable(PerfMonitor WIN32
    src/main.cpp
    src/gui/dashboard.cpp
    src/gui/overlay.cpp
    src/core/perf_monitor.cpp
    src/core/process_enum.cpp
    src/injection/injector.cpp
    src/injection/payload_decrypt.cpp
    src/injection/process_finder.cpp
    src/crypto/aes.cpp
    resources/resource.rc
)

# Force resource.rc to depend on payload.bin so ninja rebuilds .res when payload changes
set_property(SOURCE resources/resource.rc
    APPEND PROPERTY OBJECT_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/resources/payload.bin"
)

target_include_directories(PerfMonitor PRIVATE
    src
    resources
    ../internal/include
)

target_link_libraries(PerfMonitor PRIVATE
    pdh
    gdi32
    user32
    kernel32
    psapi
)

target_compile_definitions(PerfMonitor PRIVATE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    UNICODE
    _UNICODE
)

target_compile_options(PerfMonitor PRIVATE
    /O2 /MT /EHsc /W3
)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set_target_properties(PerfMonitor PROPERTIES
        LINK_FLAGS "/SUBSYSTEM:WINDOWS"
    )
endif()
