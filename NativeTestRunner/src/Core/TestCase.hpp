#pragma once

#include "TestResult.hpp"

namespace NativeTestRunner::Core
{
    using TestFunction = TestOutcome (*)() noexcept;

    struct TestCase
    {
        const char* id;
        const char* name;
        TestFunction execute;
    };
}
