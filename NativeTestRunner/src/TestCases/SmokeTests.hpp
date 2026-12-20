#pragma once

#include "../Core/TestCase.hpp"
#include <cstddef>

namespace NativeTestRunner::TestCases
{
    struct SuiteView
    {
        const Core::TestCase* cases;
        std::size_t count;
    };

    SuiteView GetSmokeSuite(bool mixed) noexcept;
}
