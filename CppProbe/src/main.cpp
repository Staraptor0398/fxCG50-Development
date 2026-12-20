#include <gint/display.h>
#include <gint/keyboard.h>

#include <vector>
#include <algorithm>
#include <numeric>

int main()
{
    std::vector<int> values{4, 1, 3, 2};

    std::sort(values.begin(), values.end());

    const bool sortOk =
        values[0] == 1 &&
        values[1] == 2 &&
        values[2] == 3 &&
        values[3] == 4;

    const bool sumOk =
        std::accumulate(values.begin(), values.end(), 0) == 10;

    const bool allPassed = sortOk && sumOk;

    const int green = C_RGB(0, 20, 0);
    const int red = C_RGB(31, 0, 0);

    dclear(C_WHITE);

    dtext(10, 10, C_BLACK, "C++ Runtime Probe");

    dtext(10, 40, C_BLACK, "Vector allocation");
    dtext(260, 40, green, "PASS");

    dtext(10, 60, C_BLACK, "STL Sort");
    dtext(260, 60, sortOk ? green : red,
          sortOk ? "PASS" : "FAIL");

    dtext(10, 80, C_BLACK, "STL Accumulate");
    dtext(260, 80, sumOk ? green : red,
          sumOk ? "PASS" : "FAIL");

    drect(10, 110, 120, 140, C_RGB(31, 0, 0));
    drect(140, 110, 250, 140, C_RGB(0, 31, 0));
    drect(270, 110, 380, 140, C_RGB(0, 0, 31));

    dtext(10, 165, allPassed ? green : red,
          allPassed ? "RESULT: PASS" : "RESULT: FAIL");

    dtext(10, 200, C_BLACK, "Press EXIT to quit.");

    dupdate();

    while (getkey().key != KEY_EXIT)
    {
    }

    return 0;
}
