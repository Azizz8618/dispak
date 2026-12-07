#!/usr/bin/env python3
#
# Synthesize a minimal Dubna-format static overlay and check dispak's
# disk_mount_overlay() recovers the raw pages byte for byte.
# Usage: overlay-mount.py <test-program>
#
import os
import subprocess
import sys
import tempfile

PAGE = 6144
MARKER_WORD = 0o1762
BASE_ADDRESS = 0o770

if len(sys.argv) != 2:
    print("FATAL: usage: overlay-mount.py <program>")
    sys.exit(1)

program = sys.argv[1]

# Build a two-page padded image.
image = bytearray(2 * PAGE)
for i in range(0, len(image), 6):
    image[i] = i & 0xFF
    image[i + 1] = (i >> 8) & 0xFF
# Word 1 starts at byte offset 6; its address halves are bytes 10..11
# (see Dubna is_overlay()).
image[6 + 4] = (BASE_ADDRESS >> 8) & 0xFF
image[6 + 5] = BASE_ADDRESS & 0xFF
# Marker word "OVERLA" at word MARKER_WORD.
image[MARKER_WORD * 6:MARKER_WORD * 6 + 6] = b'OVERLA'

with tempfile.TemporaryDirectory() as tmp:
    src = os.path.join(tmp, 'overlay.bin')
    dst = os.path.join(tmp, 'recovered.bin')
    with open(src, 'wb') as f:
        f.write(image)

    result = subprocess.call([program, src, dst])
    if result != 0:
        print('FATAL: test program failed with status', result)
        sys.exit(1)

    with open(dst, 'rb') as f:
        recovered = f.read()

if recovered != bytes(image[:2 * PAGE]):
    print('FATAL: recovered pages differ from source')
    sys.exit(1)

print('Overlay mount: byte-exact page recovery')
