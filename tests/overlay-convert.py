#!/usr/bin/env python3
#
# Check ov2page: expanded raw words -> page-padded overlay; then mount
# recovers content, inserts OVERLA + base.  Uses overlay-mount-test.
# Usage: overlay-convert.py <ov2page-program> <mount-program>
#
import os
import subprocess
import sys
import tempfile

PAGE = 6144
MARKER_WORD = 0o1762
MARKER = b'OVERLA'
BASE_ADDRESS = 0o770

if len(sys.argv) != 3:
    print("FATAL: usage: overlay-convert.py <ov2page> <mount-test>")
    sys.exit(1)

ov2page = sys.argv[1]
mount_test = sys.argv[2]

# Synthetic expanded overlay content: 117 words (702 bytes), patterned.
raw_len_words = 117
raw = bytearray((i * 7 + 3) & 0xFF for i in range(raw_len_words * 6))

with tempfile.TemporaryDirectory() as tmp:
    converted = os.path.join(tmp, 'converted.bin')
    recovered = os.path.join(tmp, 'recovered.bin')

    with subprocess.Popen([ov2page], stdin=subprocess.PIPE, stdout=open(converted, 'wb')) as proc:
        proc.communicate(bytes(raw))
        if proc.returncode != 0:
            print('FATAL: ov2page failed with status', proc.returncode)
            sys.exit(1)

    size = os.path.getsize(converted)
    if size != 2 * PAGE:
        print('FATAL: expected', 2 * PAGE, 'bytes output, got', size)
        sys.exit(1)

    result = subprocess.call([mount_test, converted, recovered])
    if result != 0:
        print('FATAL: mount test failed with status', result)
        sys.exit(1)

    with open(recovered, 'rb') as f:
        rec = f.read()

m = MARKER_WORD * 6
checks = [
    ('leading words intact', rec[0:4] == raw[0:4] and rec[6:10] == raw[6:10]),
    ('marker', rec[m:m + 6] == MARKER),
    ('base address', rec[6 + 4] == ((BASE_ADDRESS >> 8) & 0xFF) and rec[6 + 5] == (BASE_ADDRESS & 0xFF)),
    ('word count', len(rec) == 2 * PAGE),
]
for name, ok in checks:
    if not ok:
        print('FATAL:', name)
        sys.exit(1)

print('ov2page: page padding + OVERLA + base + mounting OK')
