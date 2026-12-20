#pragma once

#include "TestStatus.hpp"
#include <cstddef>

namespace NativeTestRunner::Core
{
    enum class RunError
    {
        None,
        EmptySuite,
        NullSuite,
        NullResultBuffer,
        InsufficientCapacity,
        InvalidId,
        InvalidName,
        MissingFunction,
        DuplicateId
    };

    struct RunSummary
    {
        RunStatus status{RunStatus::Error};
        RunError error{RunError::None};
        std::size_t totalCount{};
        std::size_t resultCount{};
        std::size_t passCount{};
        std::size_t failCount{};
        std::size_t errorCount{};
        std::size_t skipCount{};
    };
}
