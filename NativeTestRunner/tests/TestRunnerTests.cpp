#include "../src/Core/TestRunner.hpp"

#include <array>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace NativeTestRunner::Core;

#define CHECK(expr) do { if (!(expr)) { \
    std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); \
    return false; } } while (false)

namespace
{
    int calls = 0;

    TestOutcome Pass() noexcept
    {
        ++calls;
        return {TestStatus::Pass, 1, 1};
    }

    TestOutcome Fail() noexcept
    {
        ++calls;
        return {TestStatus::Fail, 1, 2};
    }

    TestOutcome Error() noexcept
    {
        ++calls;
        return {TestStatus::Error};
    }

    TestOutcome Skip() noexcept
    {
        ++calls;
        return {TestStatus::Skip};
    }

    TestOutcome First() noexcept
    {
        return {TestStatus::Pass, 1, ++calls};
    }

    TestOutcome Second() noexcept
    {
        return {TestStatus::Pass, 2, ++calls};
    }

    TestOutcome Invalid() noexcept
    {
        ++calls;
        return {static_cast<TestStatus>(99)};
    }

    TestCase Case(const char* id, TestFunction function)
    {
        return {id, "Test", function};
    }

    bool Expect(
        std::initializer_list<TestCase> suite,
        RunStatus status,
        std::size_t pass,
        std::size_t fail,
        std::size_t error,
        std::size_t skip)
    {
        std::array<TestResult, 8> results{};

        calls = 0;

        const auto s = TestRunner::Run(
            suite.begin(),
            suite.size(),
            results.data(),
            results.size()
        );

        CHECK(s.status == status);
        CHECK(s.error == RunError::None);
        CHECK(s.totalCount == suite.size());
        CHECK(s.resultCount == suite.size());
        CHECK(s.passCount == pass && s.failCount == fail);
        CHECK(s.errorCount == error && s.skipCount == skip);

        CHECK(s.resultCount == pass + fail + error + skip);

        CHECK(calls == static_cast<int>(suite.size()));

        return true;
    }

    bool Reject(
        const TestCase* suite,
        std::size_t count,
        TestResult* results,
        std::size_t capacity,
        RunError error)
    {
        calls = 0;

        const auto s = TestRunner::Run(
            suite,
            count,
            results,
            capacity
        );

        CHECK(s.status == RunStatus::Error && s.error == error);
        CHECK(s.resultCount == 0 && calls == 0);

        CHECK(s.passCount + s.failCount +
              s.errorCount + s.skipCount == 0);

        if (results != nullptr)
        {
            for (std::size_t i = 0; i < capacity; ++i)
                CHECK(results[i].id == nullptr);
        }

        return true;
    }

    bool AllPass()
    {
        return Expect(
            {Case("A", Pass), Case("B", Pass)},
            RunStatus::Pass, 2, 0, 0, 0
        );
    }

    bool HasFail()
    {
        return Expect(
            {Case("A", Pass), Case("B", Fail)},
            RunStatus::Fail, 1, 1, 0, 0
        );
    }

    bool HasError()
    {
        return Expect(
            {Case("A", Pass), Case("B", Error)},
            RunStatus::Error, 1, 0, 1, 0
        );
    }

    bool HasSkip()
    {
        return Expect(
            {Case("A", Pass), Case("B", Skip)},
            RunStatus::Incomplete, 1, 0, 0, 1
        );
    }

    bool AllSkip()
    {
        return Expect(
            {Case("A", Skip), Case("B", Skip)},
            RunStatus::Incomplete, 0, 0, 0, 2
        );
    }

    bool ErrorPriority()
    {
        return Expect(
            {Case("A", Fail), Case("B", Skip), Case("C", Error)},
            RunStatus::Error, 0, 1, 1, 1
        );
    }

    bool Empty()
    {
        TestResult results[1]{};

        return Reject(
            nullptr, 0, results, 1,
            RunError::EmptySuite
        );
    }

    bool Duplicate()
    {
        const TestCase cases[]{
            Case("A", Pass),
            Case("A", Fail)
        };

        TestResult results[2]{};

        return Reject(
            cases, 2, results, 2,
            RunError::DuplicateId
        );
    }

    bool MissingFunction()
    {
        const TestCase cases[]{
            Case("A", nullptr)
        };

        TestResult results[1]{};

        return Reject(
            cases, 1, results, 1,
            RunError::MissingFunction
        );
    }

    bool Capacity()
    {
        const TestCase cases[]{
            Case("A", Pass),
            Case("B", Pass)
        };

        TestResult results[1]{};

        return Reject(
            cases, 2, results, 1,
            RunError::InsufficientCapacity
        );
    }

    bool Order()
    {
        const TestCase cases[]{
            Case("A", First),
            Case("B", Second)
        };

        TestResult results[2]{};

        calls = 0;

        const auto s = TestRunner::Run(
            cases, 2, results, 2
        );

        CHECK(s.status == RunStatus::Pass);
        CHECK(s.resultCount == 2);
        CHECK(std::strcmp(results[0].id, "A") == 0);
        CHECK(std::strcmp(results[1].id, "B") == 0);
        CHECK(results[0].outcome.actual == 1);
        CHECK(results[1].outcome.actual == 2);

        return true;
    }

    bool ContinueAfterFail()
    {
        return Expect(
            {Case("A", Fail), Case("B", Pass)},
            RunStatus::Fail, 1, 1, 0, 0
        );
    }

    bool Rerun()
    {
        const TestCase first[]{
            Case("A", Fail),
            Case("B", Pass)
        };

        const TestCase second[]{
            Case("C", Pass)
        };

        TestResult results[2]{};

        CHECK(
            TestRunner::Run(first, 2, results, 2).status
            == RunStatus::Fail
        );

        const auto s = TestRunner::Run(
            second, 1, results, 2
        );

        CHECK(s.status == RunStatus::Pass);
        CHECK(s.resultCount == 1);
        CHECK(s.passCount == 1 && s.failCount == 0);
        CHECK(std::strcmp(results[0].id, "C") == 0);
        CHECK(results[1].id == nullptr);

        return true;
    }

    bool RejectBeforeExecute()
    {
        const TestCase cases[]{
            Case("A", Pass),
            Case("B", nullptr)
        };

        TestResult results[2]{
            {"OLD", "Old result", {TestStatus::Pass}}
        };

        return Reject(
            cases, 2, results, 2,
            RunError::MissingFunction
        );
    }

    bool NullSuite()
    {
        TestResult results[1]{};

        return Reject(
            nullptr, 1, results, 1,
            RunError::NullSuite
        );
    }

    bool NullBuffer()
    {
        const TestCase cases[]{
            Case("A", Pass)
        };

        return Reject(
            cases, 1, nullptr, 1,
            RunError::NullResultBuffer
        );
    }

    bool InvalidIdentity()
    {
        const TestCase missingId[]{
            Case("", Pass)
        };

        const TestCase missingName[]{
            {"A", nullptr, Pass}
        };

        TestResult results[1]{};

        CHECK(Reject(
            missingId, 1, results, 1,
            RunError::InvalidId
        ));

        CHECK(Reject(
            missingName, 1, results, 1,
            RunError::InvalidName
        ));

        return true;
    }

    bool InvalidStatus()
    {
        const TestCase cases[]{
            Case("A", Invalid)
        };

        TestResult results[1]{};

        const auto s = TestRunner::Run(
            cases, 1, results, 1
        );

        CHECK(s.status == RunStatus::Error);
        CHECK(s.errorCount == 1);
        CHECK(results[0].outcome.status == TestStatus::Error);

        return true;
    }
}

int main()
{
    const struct
    {
        const char* name;
        bool (*run)();
    }
    tests[]{
        {"CORE-01 All pass", AllPass},
        {"CORE-02 Fail", HasFail},
        {"CORE-03 Error", HasError},
        {"CORE-04 Skip", HasSkip},
        {"CORE-05 All skip", AllSkip},
        {"CORE-06 Error priority", ErrorPriority},
        {"CORE-07 Empty suite", Empty},
        {"CORE-08 Duplicate ID", Duplicate},
        {"CORE-09 Missing function", MissingFunction},
        {"CORE-10 Insufficient capacity", Capacity},
        {"CORE-11 Order", Order},
        {"CORE-12 Continue after fail", ContinueAfterFail},
        {"CORE-13 Rerun", Rerun},
        {"CORE-14 Reject before execute", RejectBeforeExecute},
        {"CORE-15 Null suite", NullSuite},
        {"CORE-16 Null buffer", NullBuffer},
        {"CORE-17 Invalid identity", InvalidIdentity},
        {"CORE-18 Invalid status", InvalidStatus}
    };

    std::size_t passed = 0;

    for (const auto& test : tests)
    {
        const bool ok = test.run();

        std::printf(
            "%s: %s\n",
            test.name,
            ok ? "PASS" : "FAIL"
        );

        if (ok)
            ++passed;
    }

    const auto total = sizeof(tests) / sizeof(tests[0]);

    std::printf(
        "RESULT: %zu / %zu PASS\n",
        passed,
        total
    );

    return passed == total ? 0 : 1;
}
