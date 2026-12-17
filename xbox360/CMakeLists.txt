cmake_minimum_required(VERSION 3.25)
project(NineSols360 LANGUAGES C CXX)

if(NOT XSDK)
    message(FATAL_ERROR "Use the xenosworks/xsdk CMake toolchain (cmake/xsdk.cmake).")
endif()

add_executable(ninesols360
    src/main.cpp
)

set_target_properties(ninesols360 PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS ON
)

target_compile_options(ninesols360 PRIVATE
    -Wall
    -Wextra
)

# Produces build/ninesols360.xex from the linked Xenon ELF.
xsdk_add_xex(ninesols360
    TITLE_ID 0x4E533336
    NAME "NineSols360"
    VERSION 0.1.0.0
)
