#include "Core/TestRunner.hpp"
#include "TestCases/SmokeTests.hpp"
#include "Presentation/ResultScreen.hpp"

#include <gint/keyboard.h>

int main()
{
    using namespace NativeTestRunner;

    bool mixed = false;
    unsigned long runNumber = 0;

    Core::TestResult results[4]{};

    while (true)
    {
        const auto suite = TestCases::GetSmokeSuite(mixed);

        const auto summary = Core::TestRunner::Run(
            suite.cases,
            suite.count,
            results,
            sizeof(results) / sizeof(results[0])
        );

        ++runNumber;

        Presentation::DrawResults(
            mixed,
            runNumber,
            summary,
            results
        );

        while (true)
        {
            const int key = getkey().key;

            if (key == KEY_EXIT)
                return 0;

            if (key == KEY_F1)
            {
                mixed = !mixed;
                break;
            }

            if (key == KEY_EXE)
                break;
        }
    }
}
