#include "ResultScreen.hpp"

#include <gint/display.h>
#include <stdio.h>

namespace NativeTestRunner::Presentation
{
    namespace
    {
        using namespace Core;

        const char* StatusText(TestStatus status) noexcept
        {
            switch (status)
            {
                case TestStatus::Pass: return "PASS";
                case TestStatus::Fail: return "FAIL";
                case TestStatus::Error: return "ERROR";
                case TestStatus::Skip: return "SKIP";
            }

            return "UNKNOWN";
        }

        const char* RunText(RunStatus status) noexcept
        {
            switch (status)
            {
                case RunStatus::Pass: return "RESULT: PASS";
                case RunStatus::Fail: return "RESULT: FAIL";
                case RunStatus::Error: return "RESULT: ERROR";
                case RunStatus::Incomplete:
                    return "RESULT: INCOMPLETE";
            }

            return "RESULT: UNKNOWN";
        }

        int StatusColor(TestStatus status) noexcept
        {
            if (status == TestStatus::Pass)
                return C_RGB(0, 20, 0);

            if (status == TestStatus::Skip)
                return C_RGB(22, 14, 0);

            return C_RED;
        }

        void DrawValue(
            int x,
            int y,
            const std::optional<std::int32_t>& value) noexcept
        {
            char buffer[16];

            if (value)
            {
                snprintf(
                    buffer,
                    sizeof(buffer),
                    "%ld",
                    static_cast<long>(*value)
                );
            }
            else
            {
                snprintf(buffer, sizeof(buffer), "-");
            }

            dtext(x, y, C_BLACK, buffer);
        }
    }

    void DrawResults(
        bool mixed,
        unsigned long runNumber,
        const Core::RunSummary& summary,
        const Core::TestResult* results) noexcept
    {
        char buffer[80];

        dclear(C_WHITE);

        dtext(8, 5, C_BLACK, "Native Test Runner");

        dtext(
            8, 24, C_BLACK,
            mixed ? "Mode: MIXED DEMO"
                  : "Mode: NORMAL DEMO"
        );

        snprintf(
            buffer,
            sizeof(buffer),
            "Run: %lu",
            runNumber
        );

        dtext(280, 24, C_BLACK, buffer);

        dtext(8,   45, C_BLACK, "ID");
        dtext(115, 45, C_BLACK, "Status");
        dtext(205, 45, C_BLACK, "Expected");
        dtext(302, 45, C_BLACK, "Actual");

        dline(8, 61, 387, 61, C_BLACK);

        for (
            std::size_t i = 0;
            i < summary.resultCount && i < 4;
            ++i
        )
        {
            const auto& result = results[i];
            const int y = 68 + static_cast<int>(i) * 18;

            dtext(8, y, C_BLACK, result.id);

            dtext(
                115, y,
                StatusColor(result.outcome.status),
                StatusText(result.outcome.status)
            );

            DrawValue(205, y, result.outcome.expected);
            DrawValue(302, y, result.outcome.actual);
        }

        snprintf(
            buffer,
            sizeof(buffer),
            "P:%lu F:%lu E:%lu S:%lu",
            static_cast<unsigned long>(summary.passCount),
            static_cast<unsigned long>(summary.failCount),
            static_cast<unsigned long>(summary.errorCount),
            static_cast<unsigned long>(summary.skipCount)
        );

        dtext(8, 149, C_BLACK, buffer);

        if (summary.error != Core::RunError::None)
        {
            snprintf(
                buffer,
                sizeof(buffer),
                "Configuration error: %d",
                static_cast<int>(summary.error)
            );

            dtext(8, 165, C_RED, buffer);
        }

        int color = C_RED;

        if (summary.status == Core::RunStatus::Pass)
            color = C_RGB(0, 20, 0);
        else if (summary.status == Core::RunStatus::Incomplete)
            color = C_RGB(22, 14, 0);

        dtext(8, 183, color, RunText(summary.status));

        dtext(
            8, 208, C_BLACK,
            "F1: Mode  EXE: Rerun  EXIT: Quit"
        );

        dupdate();
    }
}
