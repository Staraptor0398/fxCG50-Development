#pragma once

#include "../Core/TestResult.hpp"
#include "../Core/RunSummary.hpp"

namespace NativeTestRunner::Presentation
{
    void DrawResults(
        bool mixed,
        unsigned long runNumber,
        const Core::RunSummary& summary,
        const Core::TestResult* results) noexcept;
}
