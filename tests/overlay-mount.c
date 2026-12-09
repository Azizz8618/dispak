/*
 * Standalone check of disk_mount_overlay().
 * Usage: overlay-mount-test <overlay.bin> <recovered.bin>
 * Writes back zones 0..N-1 (one 6144-byte page per zone) recovered
 * from disk 060 to <recovered.bin>; returns nonzero on failure.
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int overlay_probe(const char *filename, unsigned *offset_ptr);
void *disk_mount_overlay(unsigned diskno, const char *filename, unsigned file_offset);
int disk_readi(void *ud, unsigned zone, char* buf, char* convol, char* check, unsigned mode);

/* Used by disk.c; not needed for this test. */
uint64_t userid(void) { return 0; }

int
main(int argc, char **argv)
{
        unsigned char buf[6144];
        FILE *out;
        void *d;
        int zone;

        if (argc != 3)
                return 2;

        d = disk_mount_overlay(060, argv[1], 0);
        if (!d)
                return 1;

        out = fopen(argv[2], "wb");
        if (!out)
                return 2;

        for (zone = 0; zone < 2; ++zone) {
                if (disk_readi(d, zone, (char *)buf, NULL, NULL, 0) != 0)
                        return 3;
                fwrite(buf, 1, sizeof(buf), out);
        }
        fclose(out);
        return 0;
}
