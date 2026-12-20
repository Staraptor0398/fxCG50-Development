#pragma once

#include "TestStatus.hpp"
#include <cstdint>
#include <optional>

namespace NativeTestRunner::Core
{
    struct TestOutcome
    {
        TestStatus status{TestStatus::Error};
        std::optional<std::int32_t> expected{};
        std::optional<std::int32_t> actual{};
        const char* detail{""};
    };

    struct TestResult
    {
        const char* id{nullptr};
        const char* name{nullptr};
        TestOutcome outcome{};
    };
}
