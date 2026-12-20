cmake_minimum_required(VERSION 3.15)

project(NativeTestRunnerTests LANGUAGES CXX)

enable_testing()

add_executable(TestRunnerTests
    TestRunnerTests.cpp
    ../src/Core/TestRunner.cpp
)

target_compile_features(TestRunnerTests PRIVATE cxx_std_17)

set_target_properties(TestRunnerTests PROPERTIES
    CXX_EXTENSIONS OFF
)

target_compile_options(TestRunnerTests PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
    -fno-exceptions
    -fno-rtti
)

add_test(
    NAME TestRunnerTests
    COMMAND TestRunnerTests
)
