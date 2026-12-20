#include "SmokeTests.hpp"

namespace NativeTestRunner::TestCases
{
    namespace
    {
        using namespace Core;

        TestOutcome Pass() noexcept
        {
            return {TestStatus::Pass, 1, 1, "Injected PASS"};
        }

        TestOutcome Fail() noexcept
        {
            return {TestStatus::Fail, 1, 2, "Injected FAIL"};
        }

        TestOutcome Error() noexcept
        {
            return {TestStatus::Error, {}, {}, "Injected ERROR"};
        }

        TestOutcome Skip() noexcept
        {
            return {TestStatus::Skip, {}, {}, "Injected SKIP"};
        }

        constexpr TestCase normalSuite[]{
            {"SMOKE-01", "Pass demo", Pass},
            {"SMOKE-02", "Pass demo", Pass}
        };

        constexpr TestCase mixedSuite[]{
            {"SMOKE-01", "Pass demo", Pass},
            {"SMOKE-02", "Fail demo", Fail},
            {"SMOKE-03", "Error demo", Error},
            {"SMOKE-04", "Skip demo", Skip}
        };
    }

    SuiteView GetSmokeSuite(bool mixed) noexcept
    {
        if (mixed)
        {
            return {
                mixedSuite,
                sizeof(mixedSuite) / sizeof(mixedSuite[0])
            };
        }

        return {
            normalSuite,
            sizeof(normalSuite) / sizeof(normalSuite[0])
        };
    }
}
