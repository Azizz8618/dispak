#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "plotter_bridge.h"

static const unsigned char rpg_line_gp4[] = {
    96, 74, 192, 42, 160, 96, 64, 192, 40, 160, 97, 70,
    192, 32, 160, 97, 64, 192, 38, 160, 106, 64
};


static int
file_contains(const char *name, const char *needle)
{
    FILE *f = fopen(name, "rb");
    char buf[32768];
    size_t len;
    int found;

    if (!f)
        return 0;
    len = fread(buf, 1, sizeof(buf) - 1, f);
    fclose(f);
    buf[len] = '\0';
    found = strstr(buf, needle) != NULL;
    return found;
}

static void
feed(const unsigned char *commands, size_t count)
{
    size_t i;
    for (i = 0; i < count; ++i)
        rpg_plot_put(commands[i]);
}

int
main(void)
{
    int failed = 0;

    remove("rpg.svg");
    remove("rpg.out");
    feed(rpg_line_gp4, sizeof(rpg_line_gp4));
    rpg_plot_finish();
    if (!file_contains("rpg.svg",
            "<path stroke=\"black\" d=\"M 10 10 L 18 10 L 18 16\"/>") ||
        !file_contains("rpg.svg",
            "<path stroke=\"red\" d=\"M 18 16 L 12 16\"/>")) {
        fprintf(stderr, "rpg-gp4-plotter: packed-frame conversion failed\n");
        failed = 1;
    }

    return failed;
}
