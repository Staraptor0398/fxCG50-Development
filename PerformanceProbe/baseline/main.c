#include <gint/display.h>
#include <gint/keyboard.h>
#include <libprof.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define SAMPLE_COUNT 7

typedef void (*Work)(void);

typedef struct
{
    uint32_t min;
    uint32_t avg;
    uint32_t max;
} Statistics;

typedef struct
{
    const char *name;
    Work work;
} Benchmark;

static unsigned char source[1024];
static unsigned char destination[1024];

static void TestOverhead(void)
{
    __asm__ volatile("" ::: "memory");
}

static void IntegerWork(unsigned int count)
{
    volatile uint32_t value = 1;

    for(unsigned int i = 0; i < count; i++)
    {
        value = value * 1664525u + 1013904223u;
    }
}

static void TestIntegerSmall(void)
{
    IntegerWork(1000);
}

static void TestIntegerLarge(void)
{
    IntegerWork(10000);
}

static void TestFloat(void)
{
    volatile float value = 1.0f;

    for(unsigned int i = 0; i < 10000; i++)
    {
        value = value * 1.000001f + 0.00001f;
    }
}

static void TestMemoryCopy(void)
{
    for(unsigned int i = 0; i < 64; i++)
    {
        memcpy(destination, source, sizeof(source));

        __asm__ volatile("" ::: "memory");
    }
}

static void TestClear(void)
{
    dclear(C_WHITE);
}

static void TestUpdate(void)
{
    dupdate();
}

static const Benchmark benchmarks[] =
{
    { "Overhead",      TestOverhead },
    { "Int x1000",    TestIntegerSmall },
    { "Int x10000",   TestIntegerLarge },
    { "Float x10000", TestFloat },
    { "Copy 1K x64",  TestMemoryCopy },
    { "dclear",       TestClear },
    { "dupdate",      TestUpdate }
};

#define BENCHMARK_COUNT \
    (sizeof(benchmarks) / sizeof(benchmarks[0]))

static Statistics results[BENCHMARK_COUNT];

static uint32_t Measure(Work work)
{
    prof_t context = prof_make();

    prof_enter(context);

    work();

    prof_leave(context);

    return prof_time(context);
}

static Statistics MeasureRepeated(Work work)
{
    Statistics result;

    result.min = UINT32_MAX;
    result.avg = 0;
    result.max = 0;

    uint64_t total = 0;

    /* Warm-up: excluded from statistics. */
    Measure(work);

    for(unsigned int i = 0; i < SAMPLE_COUNT; i++)
    {
        uint32_t elapsed = Measure(work);

        if(elapsed < result.min)
        {
            result.min = elapsed;
        }

        if(elapsed > result.max)
        {
            result.max = elapsed;
        }

        total += elapsed;
    }

    result.avg = (uint32_t)(total / SAMPLE_COUNT);

    return result;
}

static int RunBenchmarks(void)
{
    if(prof_init() != 0)
    {
        return 0;
    }

    for(unsigned int i = 0; i < BENCHMARK_COUNT; i++)
    {
        results[i] = MeasureRepeated(benchmarks[i].work);
    }

    prof_quit();

    return 1;
}

static void DrawResults(int initialized)
{
    char buffer[96];

    dclear(C_WHITE);

    dtext(8, 5, C_BLACK, "Performance Probe");

    if(!initialized)
    {
        dtext(8, 45, C_RED, "FAIL: Timer initialization");
        dtext(8, 205, C_BLACK, "EXIT: Quit");
        dupdate();
        return;
    }

    dtext(8, 24, C_BLACK, "7 samples / Unit: us");

    dtext(8,   43, C_BLACK, "Operation");
    dtext(145, 43, C_BLACK, "Min");
    dtext(225, 43, C_BLACK, "Avg");
    dtext(305, 43, C_BLACK, "Max");

    dline(8, 59, 387, 59, C_BLACK);

    for(unsigned int i = 0; i < BENCHMARK_COUNT; i++)
    {
        int y = 65 + i * 16;

        dtext(8, y, C_BLACK, benchmarks[i].name);

        snprintf(
            buffer, sizeof(buffer),
            "%lu",
            (unsigned long)results[i].min
        );

        dtext(145, y, C_BLACK, buffer);

        snprintf(
            buffer, sizeof(buffer),
            "%lu",
            (unsigned long)results[i].avg
        );

        dtext(225, y, C_BLACK, buffer);

        snprintf(
            buffer, sizeof(buffer),
            "%lu",
            (unsigned long)results[i].max
        );

        dtext(305, y, C_BLACK, buffer);
    }

    int scalingPass =
        results[2].avg > results[1].avg;

    dtext(
        8, 184,
        scalingPass ? C_RGB(0, 20, 0) : C_RED,
        scalingPass ?
            "Timing check: PASS" :
            "Timing check: FAIL"
    );

    dtext(8, 205, C_BLACK, "EXE: Rerun   EXIT: Quit");

    dupdate();
}

int main(void)
{
    for(unsigned int i = 0; i < sizeof(source); i++)
    {
        source[i] = (unsigned char)i;
    }

    int initialized = RunBenchmarks();

    DrawResults(initialized);

    while(1)
    {
        int key = getkey().key;

        if(key == KEY_EXIT)
        {
            break;
        }

        if(key == KEY_EXE)
        {
            initialized = RunBenchmarks();
            DrawResults(initialized);
        }
    }

    return 0;
}
