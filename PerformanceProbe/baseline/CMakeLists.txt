cmake_minimum_required(VERSION 3.15)
project(PerformanceProbe LANGUAGES C)

include(GenerateG3A)
include(Fxconv)

find_package(Gint 2.9 REQUIRED)

set(SOURCES
    src/main.c
)

set(ASSETS
    assets-cg/example.png
)

set(LIBPROF_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/vendor/libprof"
)

fxconv_declare_assets(
    ${ASSETS}
    WITH_METADATA
)

add_executable(myaddin
    ${SOURCES}
    ${ASSETS}
)

target_include_directories(myaddin PRIVATE
    "${LIBPROF_DIR}"
)

target_compile_options(myaddin PRIVATE
    -Wall
    -Wextra
    -Os
    -g
    -flto
)

target_link_libraries(myaddin
    "${LIBPROF_DIR}/libprof-cg.a"
    Gint::Gint
)

generate_g3a(
    TARGET myaddin
    OUTPUT "PerfTest.g3a"
    NAME "PerfTest"
    ICONS
        assets-cg/icon-uns.png
        assets-cg/icon-sel.png
)
