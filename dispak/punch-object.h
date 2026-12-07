/*
 * Object module puncher: standard array and COSY card images.
 *
 * Canonical source: /home/azizz/Yandex.Disk/besm6-new/dubna/puncher.cpp
 * (MIT, Copyright (c) 2024 Serge Vakulenko).  The card layout and the
 * output formats are reproduced byte for byte; dispak's own encoding
 * tables supply the character conversion.
 */
#ifndef PUNCH_OBJECT_H
#define PUNCH_OBJECT_H

/* Render one 24-word (144-byte) punched-card image. */
void punch_object_card(const unsigned char buf[144]);

/* Close the output streams at task end. */
void punch_object_finish(void);

#endif
