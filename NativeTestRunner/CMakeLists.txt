cmake_minimum_required(VERSION 3.15)

project(NativeTestRunner LANGUAGES C CXX)

include(GenerateG3A)

find_package(Gint 2.9 REQUIRED)

set(SOURCES
    src/main.cpp
    src/Core/TestRunner.cpp
    src/TestCases/SmokeTests.cpp
    src/Presentation/ResultScreen.cpp
)

add_executable(myaddin ${SOURCES})

# Prevent builtin expansion of snprintf
# in the presentation layer.
set_property(
    SOURCE src/Presentation/ResultScreen.cpp
    APPEND PROPERTY COMPILE_OPTIONS
    -fno-builtin-snprintf
)

target_compile_features(myaddin PRIVATE cxx_std_17)

set_target_properties(myaddin PROPERTIES
    CXX_EXTENSIONS OFF
)

target_compile_options(myaddin PRIVATE
    -Wall
    -Wextra
    -Os
    -g
    -flto
    -fno-exceptions
    -fno-rtti
)

# Workaround for fxSDK 2.11.0
get_target_property(
    COMPILE_OPTIONS_CURRENT
    myaddin
    COMPILE_OPTIONS
)

list(REMOVE_ITEM
    COMPILE_OPTIONS_CURRENT
    "-ffreestanding"
    "-fhosted"
)

set_property(
    TARGET myaddin
    PROPERTY COMPILE_OPTIONS
    "${COMPILE_OPTIONS_CURRENT}"
)

target_link_libraries(myaddin
    Gint::Gint
    -lstdc++
)

generate_g3a(
    TARGET myaddin
    OUTPUT "TestRun.g3a"
    NAME "TestRun"
    ICONS
        assets-cg/icon-uns.png
        assets-cg/icon-sel.png
)
