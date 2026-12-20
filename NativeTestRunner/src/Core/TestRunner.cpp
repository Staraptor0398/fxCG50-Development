#include "TestRunner.hpp"
#include <cstring>

namespace NativeTestRunner::Core
{
    namespace
    {
        bool IsEmpty(const char* text) noexcept
        {
            return text == nullptr || text[0] == '\0';
        }

        RunError Validate(
            const TestCase* cases,
            std::size_t count,
            const TestResult* results,
            std::size_t capacity) noexcept
        {
            if (count == 0) return RunError::EmptySuite;
            if (cases == nullptr) return RunError::NullSuite;
            if (results == nullptr) return RunError::NullResultBuffer;
            if (capacity < count) return RunError::InsufficientCapacity;

            for (std::size_t i = 0; i < count; ++i)
            {
                const auto& test = cases[i];

                if (IsEmpty(test.id)) return RunError::InvalidId;
                if (IsEmpty(test.name)) return RunError::InvalidName;
                if (test.execute == nullptr) return RunError::MissingFunction;

                for (std::size_t j = 0; j < i; ++j)
                {
                    if (std::strcmp(test.id, cases[j].id) == 0)
                        return RunError::DuplicateId;
                }
            }

            return RunError::None;
        }

        void Aggregate(
            TestOutcome& outcome,
            RunSummary& summary) noexcept
        {
            switch (outcome.status)
            {
                case TestStatus::Pass:
                    ++summary.passCount;
                    break;

                case TestStatus::Fail:
                    ++summary.failCount;
                    break;

                case TestStatus::Error:
                    ++summary.errorCount;
                    break;

                case TestStatus::Skip:
                    ++summary.skipCount;
                    break;

                default:
                    outcome = {
                        TestStatus::Error,
                        {},
                        {},
                        "Invalid test status"
                    };

                    ++summary.errorCount;
                    break;
            }
        }

        RunStatus Summarize(const RunSummary& summary) noexcept
        {
            if (summary.error != RunError::None ||
                summary.errorCount != 0)
                return RunStatus::Error;

            if (summary.failCount != 0)
                return RunStatus::Fail;

            if (summary.skipCount != 0 ||
                summary.resultCount == 0)
                return RunStatus::Incomplete;

            return RunStatus::Pass;
        }
    }

    RunSummary TestRunner::Run(
        const TestCase* cases,
        std::size_t count,
        TestResult* results,
        std::size_t capacity) noexcept
    {
        RunSummary summary{};
        summary.totalCount = count;

        if (results != nullptr)
        {
            for (std::size_t i = 0; i < capacity; ++i)
                results[i] = TestResult{};
        }

        summary.error = Validate(
            cases,
            count,
            results,
            capacity
        );

        if (summary.error != RunError::None)
            return summary;

        for (std::size_t i = 0; i < count; ++i)
        {
            const auto& test = cases[i];

            TestOutcome outcome = test.execute();

            Aggregate(outcome, summary);

            results[i] = {
                test.id,
                test.name,
                outcome
            };

            ++summary.resultCount;
        }

        summary.status = Summarize(summary);

        return summary;
    }
}
