/*
 * ov2page - convert an expanded Monitor-80 / Dubna overlay stream
 * (48-bit words, e.g. output of monitor80-re/tools/ovl2bin) into a
 * Dubna page-padded static overlay binary accepted by dispak's
 * disk_mount_overlay() and Dubna's Machine::is_overlay():
 *   - pad with zeros to a whole number of 1024-word pages,
 *   - at least two pages,
 *   - word 1 byte 4..5: base address 0770,
 *   - word 0o1762: marker "OVERLA".
 *
 * Usage: ov2page < in.raw > out.bin   (or: ovl2bin < scratch | ov2page > out.bin)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_NWORDS     1024
#define PAGE_NBYTES     (PAGE_NWORDS * 6)
#define MARKER_WORD     01762
#define MARKER          "OVERLA"
#define BASE_ADDRESS    0770

int
main(void)
{
        unsigned char *image;
        size_t len = 0, cap = PAGE_NBYTES * 2, got;
        size_t target;
        int c;

        image = malloc(cap);
        if (!image) {
                fprintf(stderr, "ov2page: out of memory\n");
                return 1;
        }

        /* Read all input bytes. */
        while ((c = getchar()) != EOF) {
                if (len == cap) {
                        unsigned char *n = realloc(image, cap * 2);
                        if (!n) {
                                fprintf(stderr, "ov2page: out of memory\n");
                                free(image);
                                return 1;
                        }
                        image = n;
                        cap *= 2;
                }
                image[len++] = (unsigned char)c;
        }

        /* Whole words. */
        if (len % 6 != 0) {
                fprintf(stderr, "ov2page: input size %zu is not a multiple of 6\n", len);
                free(image);
                return 1;
        }

        /* Pad to whole pages, at least two. */
        target = len;
        if (target < 2 * PAGE_NBYTES)
                target = 2 * PAGE_NBYTES;
        target = ((target + PAGE_NBYTES - 1) / PAGE_NBYTES) * PAGE_NBYTES;

        if (target > cap) {
                unsigned char *n = realloc(image, target);
                if (!n) {
                        fprintf(stderr, "ov2page: out of memory\n");
                        free(image);
                        return 1;
                }
                image = n;
                cap = target;
        }
        memset(image + len, 0, target - len);

        /* Base address of the binary: word 1 byte 4..5. */
        image[6 + 4] = (BASE_ADDRESS >> 8) & 0xFF;
        image[6 + 5] = BASE_ADDRESS & 0xFF;

        /* Overlay marker word. */
        memcpy(image + MARKER_WORD * 6, MARKER, sizeof(MARKER) - 1);

        /* Word-aligned output. */
        got = fwrite(image, 1, target, stdout);
        free(image);
        if (got != target) {
                fprintf(stderr, "ov2page: write failed\n");
                return 1;
        }
        return 0;
}
