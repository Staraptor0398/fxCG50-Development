#include <gint/display.h>
#include <gint/keyboard.h>
#include <gint/gint.h>

#include <stdio.h>
#include <string.h>

static int ReadProbe(void)
{
    char buffer[64] = {0};
    const char expected[] = "FILEPROBE-001";

    FILE *file = fopen("/FPINPUT.TXT", "rb");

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

int main(void)
{
    int result = gint_world_switch(GINT_CALL(ReadProbe));

    dclear(C_WHITE);
    dtext(10, 10, C_BLACK, "File System Probe");

    if (result == 0)
        dtext(10, 50, C_RGB(0,20,0), "RESULT: PASS");
    else if (result == 1)
        dtext(10, 50, C_RED, "FAIL: Open file");
    else if (result == 2)
        dtext(10, 50, C_RED, "FAIL: Read file");
    else if (result == 3)
        dtext(10, 50, C_RED, "FAIL: Close file");
    else
        dtext(10, 50, C_RED, "FAIL: Content mismatch");

    dtext(10, 200, C_BLACK, "Press EXIT to quit.");

    dupdate();

    while (getkey().key != KEY_EXIT)
    {
    }

    return 0;
}
