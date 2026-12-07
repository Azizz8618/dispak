#!/usr/bin/env python3
#
# Byte-exact check of the object puncher against Dubna's expect_stdarray.txt.
# Usage: punch-object.py <test-program> <expect-file>
#
import os
import subprocess
import sys

if len(sys.argv) != 3:
    print("FATAL: usage: punch-object.py <program> <expect-file>")
    sys.exit(1)

program = sys.argv[1]
expect_file = sys.argv[2]

# TEXT (6-bit) codes from dispak/dispak/encoding.c:text_to_gost.
text_code = {' ': 0o00}
for i, ch in enumerate('ABCDEFGHIJKLMNOPQRSTUVWXYZ'):
    text_code[ch] = 0o41 + i
for i, ch in enumerate('0123456789'):
    text_code[ch] = 0o20 + i

with open(expect_file, 'r', encoding='utf-8') as f:
    lines = [line.rstrip('\n') for line in f]

# One card = title line + 16 lines of four 4-digit octal groups.
card_lines = lines[:17]
if not card_lines[0].startswith('`77761 '):
    print('FATAL: unexpected etalon header:', card_lines[0])
    sys.exit(1)

name_and_number = card_lines[0][len('`77761 '):]
name = name_and_number[:8]
card_number = int(name_and_number[9:].strip())
if len(name) != 8 or any(ch not in text_code for ch in name):
    print('FATAL: unexpected etalon name:', name)
    sys.exit(1)

values = []
for line in card_lines[1:]:
    for group in line.split('`'):
        if group:
            for i in range(0, len(group), 4):
                values.append(int(group[i:i + 4], 8))
if len(values) != 64:
    print('FATAL: expected 64 column values, got', len(values))
    sys.exit(1)

columns = [0] * 80
columns[0] = 0o1200
columns[1] = card_number
for k in range(8):
    for i in range(8):
        columns[4 + 9 * k + i] = values[k * 8 + i]
for k in range(4):
    columns[76 + k] = (text_code[name[2 * k]] << 6) | text_code[name[2 * k + 1]]

# Inverse of Dubna's Puncher::transpose().
image = bytearray(144)
for col in range(80):
    for line in range(12):
        if columns[col] & (1 << line):
            idx = 1 + 12 * line + (col >= 40) + col // 8
            image[idx] |= 1 << (7 - col % 8)

for path in ('card.bin', 'stdarray.out', 'cosy.out'):
    if os.path.exists(path):
        os.remove(path)
with open('card.bin', 'wb') as f:
    f.write(image)

result = subprocess.call([program, 'card.bin'])
if result != 0:
    print('FATAL: test program failed with status', result)
    sys.exit(1)

if not os.path.isfile('stdarray.out'):
    print('FATAL: stdarray.out was not created')
    sys.exit(1)
with open('stdarray.out', 'r', encoding='utf-8') as f:
    produced = [line.rstrip('\n') for line in f]

if produced != card_lines:
    import difflib
    sys.stdout.writelines(difflib.unified_diff(card_lines, produced, n=0))
    print('FATAL: object puncher output differs from Dubna etalon')
    sys.exit(1)

print('Object puncher: byte-exact match with', expect_file)
