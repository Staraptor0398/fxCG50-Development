#include <gint/display.h>
#include <gint/keyboard.h>
#include <gint/gint.h>
#include <libprof.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define SAMPLE_COUNT 7
#define CSV_CAPACITY 2048
#define MAX_FILE_ID 9999

typedef void (*Work)(void);

typedef struct
{
    uint32_t min;
    uint32_t avg;
    uint32_t max;

    uint32_t samples[SAMPLE_COUNT];
} Statistics;

typedef struct
{
    const char *name;
    Work work;
} Benchmark;

typedef enum
{
    SAVE_NOT_EXECUTED = -1,
    SAVE_OK = 0,
    SAVE_FORMAT_ERROR = 1,
    SAVE_OPEN_ERROR = 2,
    SAVE_WRITE_ERROR = 3,
    SAVE_CLOSE_ERROR = 4,
    SAVE_READ_ERROR = 5,
    SAVE_MISMATCH = 6,
    SAVE_LIMIT_REACHED = 7
} SaveStatus;

static unsigned char source[1024];
static unsigned char destination[1024];

static char csvBuffer[CSV_CAPACITY];
static char readbackBuffer[CSV_CAPACITY];

static char savedPath[24];

static unsigned int nextFileId = 1;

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


/* ========================================
 * Performance measurement
 * ======================================== */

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

        result.samples[i] = elapsed;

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


/* ========================================
 * CSV generation
 * ======================================== */

static int BuildCsv(unsigned int runId)
{
    int written = snprintf(
        csvBuffer,
        sizeof(csvBuffer),
        "run_id,operation,sample_count,"
        "min_us,avg_us,max_us,"
        "sample_1_us,sample_2_us,sample_3_us,"
        "sample_4_us,sample_5_us,sample_6_us,"
        "sample_7_us\n"
    );

    if(written < 0 ||
       (size_t)written >= sizeof(csvBuffer))
    {
        return -1;
    }

    size_t used = (size_t)written;

    for(unsigned int i = 0; i < BENCHMARK_COUNT; i++)
    {
        const Statistics *result = &results[i];

        written = snprintf(
            csvBuffer + used,
            sizeof(csvBuffer) - used,
            "%u,%s,%u,%lu,%lu,%lu",
            runId,
            benchmarks[i].name,
            (unsigned int)SAMPLE_COUNT,
            (unsigned long)result->min,
            (unsigned long)result->avg,
            (unsigned long)result->max
        );

        if(written < 0 ||
           (size_t)written >= sizeof(csvBuffer) - used)
        {
            return -1;
        }

        used += (size_t)written;

        for(unsigned int j = 0; j < SAMPLE_COUNT; j++)
        {
            written = snprintf(
                csvBuffer + used,
                sizeof(csvBuffer) - used,
                ",%lu",
                (unsigned long)result->samples[j]
            );

            if(written < 0 ||
               (size_t)written >= sizeof(csvBuffer) - used)
            {
                return -1;
            }

            used += (size_t)written;
        }

        if(used + 1 >= sizeof(csvBuffer))
        {
            return -1;
        }

        csvBuffer[used++] = '\n';
        csvBuffer[used] = '\0';
    }

    return (int)used;
}


/* ========================================
 * File verification
 * ======================================== */

static SaveStatus VerifyCsv(
    const char *path,
    size_t expectedSize
)
{
    FILE *file = fopen(path, "rb");

    if(file == NULL)
    {
        return SAVE_READ_ERROR;
    }

    size_t readSize = fread(
        readbackBuffer,
        1,
        sizeof(readbackBuffer),
        file
    );

    int readError = ferror(file);
    int closeError = fclose(file);

    if(readError || closeError != 0)
    {
        return SAVE_READ_ERROR;
    }

    if(readSize != expectedSize)
    {
        return SAVE_MISMATCH;
    }

    if(memcmp(
        csvBuffer,
        readbackBuffer,
        expectedSize
    ) != 0)
    {
        return SAVE_MISMATCH;
    }

    return SAVE_OK;
}


/* ========================================
 * Exclusive file creation
 * ======================================== */

static int SaveCsv(void)
{
    savedPath[0] = '\0';

    for(unsigned int id = nextFileId;
        id <= MAX_FILE_ID;
        id++)
    {
        char path[24];

        snprintf(
            path,
            sizeof(path),
            "/PF%06u.CSV",
            id
        );

        int length = BuildCsv(id);

        if(length < 0)
        {
            return SAVE_FORMAT_ERROR;
        }

        int fd = open(
            path,
            O_WRONLY | O_CREAT | O_EXCL,
            0644
        );

        if(fd < 0)
        {
            if(errno == EEXIST)
            {
                continue;
            }

            return SAVE_OPEN_ERROR;
        }

        nextFileId = id + 1;

        snprintf(
            savedPath,
            sizeof(savedPath),
            "%s",
            path
        );

        size_t offset = 0;
        size_t total = (size_t)length;

        while(offset < total)
        {
            ssize_t written = write(
                fd,
                csvBuffer + offset,
                total - offset
            );

            if(written <= 0)
            {
                close(fd);
                return SAVE_WRITE_ERROR;
            }

            offset += (size_t)written;
        }

        if(close(fd) != 0)
        {
            return SAVE_CLOSE_ERROR;
        }

        return VerifyCsv(path, total);
    }

    return SAVE_LIMIT_REACHED;
}


/* ========================================
 * User interface
 * ======================================== */

static void DrawResults(
    int initialized,
    SaveStatus saveStatus
)
{
    char buffer[96];

    dclear(C_WHITE);

    dtext(8, 5, C_BLACK, "Performance Logger");

    if(!initialized)
    {
        dtext(
            8, 45,
            C_RED,
            "FAIL: Timer initialization"
        );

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

        dtext(
            8, y,
            C_BLACK,
            benchmarks[i].name
        );

        snprintf(
            buffer,
            sizeof(buffer),
            "%lu",
            (unsigned long)results[i].min
        );

        dtext(145, y, C_BLACK, buffer);

        snprintf(
            buffer,
            sizeof(buffer),
            "%lu",
            (unsigned long)results[i].avg
        );

        dtext(225, y, C_BLACK, buffer);

        snprintf(
            buffer,
            sizeof(buffer),
            "%lu",
            (unsigned long)results[i].max
        );

        dtext(305, y, C_BLACK, buffer);
    }

    int scalingPass =
        results[2].avg > results[1].avg;

    dtext(
        8, 179,
        scalingPass ? C_RGB(0, 20, 0) : C_RED,
        scalingPass ?
            "Timing check: PASS" :
            "Timing check: FAIL"
    );

    if(saveStatus == SAVE_OK)
    {
        snprintf(
            buffer,
            sizeof(buffer),
            "Saved: %s [PASS]",
            savedPath
        );

        dtext(
            8, 193,
            C_RGB(0, 20, 0),
            buffer
        );
    }
    else if(saveStatus != SAVE_NOT_EXECUTED)
    {
        snprintf(
            buffer,
            sizeof(buffer),
            "Save FAIL: %d %s",
            (int)saveStatus,
            savedPath
        );

        dtext(8, 193, C_RED, buffer);
    }
    else
    {
        dtext(
            8, 193,
            C_BLACK,
            "CSV: Not saved"
        );
    }

    dtext(
        8, 208,
        C_BLACK,
        "F1: Save  EXE: Rerun  EXIT: Quit"
    );

    dupdate();
}


/* ========================================
 * Entry point
 * ======================================== */

int main(void)
{
    for(unsigned int i = 0; i < sizeof(source); i++)
    {
        source[i] = (unsigned char)i;
    }

    int initialized = RunBenchmarks();

    SaveStatus saveStatus = SAVE_NOT_EXECUTED;

    DrawResults(initialized, saveStatus);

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

            saveStatus = SAVE_NOT_EXECUTED;
            savedPath[0] = '\0';

            DrawResults(initialized, saveStatus);
        }

        if(key == KEY_F1 &&
           initialized &&
           saveStatus != SAVE_OK)
        {
            saveStatus = (SaveStatus)
                gint_world_switch(
                    GINT_CALL(SaveCsv)
                );

            DrawResults(initialized, saveStatus);
        }
    }

    return 0;
}
