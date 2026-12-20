cmake_minimum_required(VERSION 3.15)
project(FileWrite)

include(GenerateG3A)
include(Fxconv)

find_package(Gint 2.9 REQUIRED)

set(SOURCES
    src/main.c
)

set(ASSETS
    assets-cg/example.png
)

fxconv_declare_assets(
    ${ASSETS}
    WITH_METADATA
)

add_executable(myaddin
    ${SOURCES}
    ${ASSETS}
)

target_compile_options(myaddin PRIVATE
    -Wall
    -Wextra
    -Os
    -g
    -flto
)

target_link_libraries(myaddin Gint::Gint)

generate_g3a(TARGET myaddin
    OUTPUT "FileWrt.g3a"
    NAME "FileWrt"
    ICONS assets-cg/icon-uns.png assets-cg/icon-sel.png
)
