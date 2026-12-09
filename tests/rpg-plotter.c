#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "plotter_bridge.h"

static char *
read_file(const char *name, size_t *size)
{
    FILE *f = fopen(name, "rb");
    char *buf;
    long len;

    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    len = ftell(f);
    rewind(f);
    if (len < 0) {
        fclose(f);
        return NULL;
    }
    buf = (char *)malloc((size_t)len + 1);
    if (!buf) {
        fclose(f);
        return NULL;
    }
    if (fread(buf, 1, (size_t)len, f) != (size_t)len) {
        free(buf);
        fclose(f);
        return NULL;
    }
    fclose(f);
    buf[len] = '\0';
    if (size)
        *size = (size_t)len;
    return buf;
}

int
main(void)
{
    char *svg;
    size_t raw_size = 0;
    char *raw;
    int failed = 0;

    remove("rpg.svg");
    remove("rpg.out");

    rpg_plot_put(0x81); /* +X */
    rpg_plot_put(0x84); /* +Y */
    rpg_plot_put(0x82); /* -X */
    rpg_plot_put(0x88); /* -Y */
    rpg_plot_put(0x40); /* pen up */
    rpg_plot_finish();

    svg = read_file("rpg.svg", NULL);
    raw = read_file("rpg.out", &raw_size);
    if (!svg || !raw) {
        fprintf(stderr, "rpg-plotter: output not created\n");
        return 1;
    }
    if (!strstr(svg, "M 0 0 L 1 0 L 1 1 L 0 1 L 0 0")) {
        fprintf(stderr, "rpg-plotter: wrong stroke: %s\n", svg);
        failed = 1;
    }
    if (!strstr(svg, "stroke=\"black\"")) {
        fprintf(stderr, "rpg-plotter: pen 1 color missing\n");
        failed = 1;
    }
    if (raw_size != 5) {
        fprintf(stderr, "rpg-plotter: raw size %lu != 5\n", (unsigned long)raw_size);
        failed = 1;
    }
    free(svg);
    free(raw);
    return failed;
}
