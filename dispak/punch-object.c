/*
 * Object module puncher for dispak.
 *
 * Ported from Dubna's Puncher::transpose(), punch_stdarray() and
 * punch_cosy() (puncher.cpp:91-203, MIT).  Dubna keeps this logic in the
 * monitor, dispak has no monitor tape, so it lives in the emulator.
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "encoding.h"
#include "punch-object.h"

static FILE *stdarray;
static FILE *cosy;

/* Transpose the byte-horizontal card image into 80 columns of 12 bits. */
static void
transpose(const unsigned char buf[144], uint16_t columns[80])
{
        int col, line;

        memset(columns, 0, 80 * sizeof(columns[0]));
        for (col = 0; col < 80; ++col) {
                for (line = 0; line < 12; ++line) {
                        int idx = 1 + 12 * line + (col >= 40) + col / 8;
                        int bit = (buf[idx] >> (7 - col % 8)) & 1;
                        if (bit)
                                columns[col] |= 1 << line;
                }
        }
}

/* TEXT (6-bit) character to Unicode, as in Dubna's text_to_unicode().
 * Dubna's GOST_LATIN is compile-time; dispak's is a runtime flag, so the
 * object module name must be rendered in Latin regardless of the ACPU mode. */
static unsigned short
text_unicode(unsigned ch)
{
        int saved = gost_latin;
        unsigned short result;

        gost_latin = 1;
        result = gost_to_unicode(text_to_gost[ch & 077]);
        gost_latin = saved;
        return result;
}

/* Dubna's utf8_put(ch, stream): UTF-8 without a BOM. */
static void
utf8_put(unsigned short ch, FILE *f)
{
        if (ch < 0x80) {
                fputc(ch, f);
        } else if (ch < 0x800) {
                fputc((ch >> 6) | 0xc0, f);
                fputc((ch & 0x3f) | 0x80, f);
        } else {
                fputc((ch >> 12) | 0xe0, f);
                fputc(((ch >> 6) & 0x3f) | 0x80, f);
                fputc((ch & 0x3f) | 0x80, f);
        }
}

static void
punch_stdarray(const uint16_t columns[80])
{
        int col, i;

        if (columns[1] == 0)            /* title card, no data */
                return;
        if (!stdarray) {
                stdarray = fopen("stdarray.out", "w");
                if (!stdarray) {
                        perror("stdarray.out");
                        return;
                }
        }

        fprintf(stdarray, "`77761 ");
        for (col = 76; col < 80; ++col) {
                utf8_put(text_unicode(columns[col] >> 6), stdarray);
                utf8_put(text_unicode(columns[col] & 077), stdarray);
        }
        fprintf(stdarray, " %u\n", (unsigned) columns[1]);

        for (col = 4; col < 75; col += 9) {
                for (i = 0; i < 8; ++i) {
                        if (i % 4 == 0)
                                fputc('`', stdarray);
                        fprintf(stdarray, "%04o", (unsigned) columns[col + i]);
                        if (i % 4 == 3)
                                fputc('\n', stdarray);
                }
        }
}

static void
punch_cosy(const uint16_t columns[80])
{
        static unsigned char text[256];
        static size_t len;
        int col, i, j;

        if (!cosy) {
                cosy = fopen("cosy.out", "w");
                if (!cosy) {
                        perror("cosy.out");
                        return;
                }
        }

        if (columns[1] == 0) {
                len = 0;
                fputc('{', cosy);
                for (col = 76; col < 80; ++col) {
                        utf8_put(text_unicode(columns[col] >> 6), cosy);
                        utf8_put(text_unicode(columns[col] & 077), cosy);
                }
                fprintf(cosy, "}\n");
                return;
        }

        for (col = 4; col < 75; col += 9) {
                uint64_t w = 0;
                for (i = 0; i < 8; ++i) {
                        if (i % 4 == 0)
                                w = 0;
                        w = (w << 12) | columns[col + i];
                        if (i % 4 == 3) {
                                w &= 0777777777777ULL;
                                for (j = 40; j >= 0; j -= 8) {
                                        unsigned c = (w >> j) & 0377;
                                        if (c == '\n') {
                                                while (len && text[len - 1] == ' ')
                                                        --len;
                                                for (size_t p = 0; p < len; ++p)
                                                        utf8_put(koi7_to_unicode[text[p]], cosy);
                                                fputc('\n', cosy);
                                                len = 0;
                                                break;
                                        }
                                        if (c < 0200) {
                                                if (len < sizeof(text) - 1)
                                                        text[len++] = c;
                                        } else {
                                                while (c-- > 0200 && len < sizeof(text) - 1)
                                                        text[len++] = ' ';
                                        }
                                }
                        }
                }
        }
}

void
punch_object_card(const unsigned char buf[144])
{
        uint16_t columns[80];

        transpose(buf, columns);
        if (columns[0] == 01200)
                punch_stdarray(columns);
        else if (columns[0] == 05000)
                punch_cosy(columns);
}

void
punch_object_finish(void)
{
        if (stdarray) {
                fclose(stdarray);
                stdarray = NULL;
        }
        if (cosy) {
                fclose(cosy);
                cosy = NULL;
        }
}
