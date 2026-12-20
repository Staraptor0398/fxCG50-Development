#include <gint/display.h>
#include <gint/keyboard.h>
#include <gint/gint.h>

#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define INPUT_PATH  "/FPINPUT.TXT"
#define OUTPUT_PATH "/FPRESULT.TXT"

static int inputResult = -1;

static int ReadInput(void)
{
    char buffer[64] = {0};
    const char expected[] = "FILEPROBE-001";

    FILE *file = fopen(INPUT_PATH, "rb");

    if (file == NULL)
        return 1;

    size_t length = fread(
        buffer, 1, sizeof(buffer), file
    );

    int readError = ferror(file);
    int closeResult = fclose(file);

    if (readError)
        return 2;

    if (closeResult != 0)
        return 3;

    if (length != sizeof(expected) - 1 ||
        memcmp(buffer, expected, length) != 0)
        return 4;

    return 0;
}

static int RunProbe(void)
{
    inputResult = ReadInput();

    char payload[128];

    int length = snprintf(
        payload,
        sizeof(payload),
        "test_id,result,code\n"
        "FILE-01,%s,%d\n",
        inputResult == 0 ? "PASS" : "FAIL",
        inputResult
    );

    if (length < 0 ||
        (size_t)length >= sizeof(payload))
        return 1;

    int fd = open(
        OUTPUT_PATH,
        O_WRONLY | O_CREAT | O_EXCL,
        0644
    );

    if (fd < 0)
        return errno == EEXIST ? 2 : 3;

    size_t offset = 0;

    while (offset < (size_t)length)
    {
        ssize_t written = write(
            fd,
            payload + offset,
            (size_t)length - offset
        );

        if (written <= 0)
        {
            close(fd);
            return 4;
        }

        offset += (size_t)written;
    }

    if (close(fd) != 0)
        return 5;

    FILE *file = fopen(OUTPUT_PATH, "rb");

    if (file == NULL)
        return 6;

    char check[128] = {0};

    size_t readLength = fread(
        check, 1, sizeof(check), file
    );

    int readError = ferror(file);
    int closeResult = fclose(file);

    if (readError || closeResult != 0)
        return 7;

    if (readLength != (size_t)length ||
        memcmp(payload, check, readLength) != 0)
        return 8;

    return 0;
}

int main(void)
{
    int result = gint_world_switch(
        GINT_CALL(RunProbe)
    );

    const int green = C_RGB(0, 20, 0);
    const int red = C_RGB(31, 0, 0);

    dclear(C_WHITE);

    dtext(
        10, 10, C_BLACK,
        "File Write Probe"
    );

    dtext(
        10, 45,
        inputResult == 0 ? green : red,
        inputResult == 0
            ? "INPUT: PASS"
            : "INPUT: FAIL"
    );

    switch (result)
    {
        case 0:
            dtext(10, 70, green, "LOG WRITE: PASS");
            dtext(10, 95, green, "READBACK: PASS");
            break;

        case 1:
            dtext(10, 70, red, "FAIL: Format");
            break;

        case 2:
            dtext(10, 70, red, "FAIL: File exists");
            break;

        case 3:
            dtext(10, 70, red, "FAIL: Create file");
            break;

        case 4:
            dtext(10, 70, red, "FAIL: Write file");
            break;

        case 5:
            dtext(10, 70, red, "FAIL: Close file");
            break;

        case 6:
            dtext(10, 70, red, "FAIL: Reopen file");
            break;

        case 7:
            dtext(10, 70, red, "FAIL: Readback");
            break;

        case 8:
            dtext(10, 70, red, "FAIL: Mismatch");
            break;

        default:
            dtext(10, 70, red, "FAIL: Unknown");
            break;
    }

    dtext(
        10, 130, C_BLACK,
        "Output: FPRESULT.TXT"
    );

    dtext(
        10, 165,
        result == 0 && inputResult == 0
            ? green : red,
        result == 0 && inputResult == 0
            ? "RESULT: PASS" : "RESULT: FAIL"
    );

    dtext(
        10, 200, C_BLACK,
        "Press EXIT to quit."
    );

    dupdate();

    while (getkey().key != KEY_EXIT)
    {
    }

    return 0;
}
