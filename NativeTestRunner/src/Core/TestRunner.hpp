#pragma once

#include "TestCase.hpp"
#include "RunSummary.hpp"

namespace NativeTestRunner::Core
{
    class TestRunner
    {
    public:
        static RunSummary Run(
            const TestCase* cases,
            std::size_t count,
            TestResult* results,
            std::size_t capacity) noexcept;
    };
}
