/*
 * Standalone driver for the object puncher renderer.
 * Usage: punch-object-test <144-byte-card-image>
 * Produces stdarray.out / cosy.out in the current directory.
 */
#include <stdio.h>

#include "punch-object.h"

int
main(int argc, char **argv)
{
        unsigned char buf[144];
        FILE *f;

        if (argc != 2)
                return 2;
        f = fopen(argv[1], "rb");
        if (!f)
                return 2;
        if (fread(buf, 1, sizeof(buf), f) != sizeof(buf)) {
                fclose(f);
                return 2;
        }
        fclose(f);

        punch_object_card(buf);
        punch_object_finish();
        return 0;
}
