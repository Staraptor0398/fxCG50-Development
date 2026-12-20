cmake_minimum_required(VERSION 3.15)
project(CppProbe)

include(GenerateG1A)
include(GenerateG3A)
include(GenerateHH2Bin)
include(Fxconv)
find_package(Gint 2.9 REQUIRED)

set(SOURCES
    src/main.cpp
)

set(ASSETS
)

set(ASSETS_fx
    assets-fx/example.png
)

set(ASSETS_cg
    assets-cg/example.png
)

fxconv_declare_assets(
    ${ASSETS}
    ${ASSETS_fx}
    ${ASSETS_cg}
    WITH_METADATA
)

add_executable(myaddin
    ${SOURCES}
    ${ASSETS}
    ${ASSETS_${FXSDK_PLATFORM}}
)

target_compile_options(myaddin PRIVATE
    -Wall
    -Wextra
    -Os
    -g
    -flto
)

# Workaround for fxSDK 2.11.0
get_target_property(
    CPPPROBE_COMPILE_OPTIONS
    myaddin
    COMPILE_OPTIONS
)

list(REMOVE_ITEM
    CPPPROBE_COMPILE_OPTIONS
    "-ffreestanding"
    "-fhosted"
)

set_property(
    TARGET myaddin
    PROPERTY COMPILE_OPTIONS "${CPPPROBE_COMPILE_OPTIONS}"
)

target_link_libraries(myaddin Gint::Gint -lstdc++)

if("${FXSDK_PLATFORM_LONG}" STREQUAL fx9860G)
    generate_g1a(TARGET myaddin
        OUTPUT "CppProbe.g1a"
        NAME "CppProbe"
        ICON assets-fx/icon.png
    )
elseif("${FXSDK_PLATFORM_LONG}" STREQUAL fxCG50)
    generate_g3a(TARGET myaddin
        OUTPUT "CppProbe.g3a"
        NAME "CppProbe"
        ICONS assets-cg/icon-uns.png assets-cg/icon-sel.png
    )
elseif("${FXSDK_PLATFORM_LONG}" STREQUAL fx9860G_G3A)
    generate_g3a(TARGET myaddin
        OUTPUT "CppProbe-fx.g3a"
        NAME "CppProbe"
        ICONS assets-cg/icon-uns.png assets-cg/icon-sel.png
    )
elseif("${FXSDK_PLATFORM_LONG}" STREQUAL fxCP)
    generate_hh2_bin(TARGET myaddin
        OUTPUT "CppProbe-hh2.bin"
    )
endif()
