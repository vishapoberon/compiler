#!/usr/bin/env python3
"""Compare Oberon QR matrices with Python qrcode and optionally scan them."""
import argparse
import io
from pathlib import Path
import subprocess

from PIL import Image
import qrcode
from qrcode.util import MODE_8BIT_BYTE, QRData

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("fixture", type=Path)
parser.add_argument("--decode", action="store_true", help="scan with the optional zxing-cpp package")
args = parser.parse_args()
if args.decode:
    import zxingcpp
levels = [qrcode.constants.ERROR_CORRECT_L, qrcode.constants.ERROR_CORRECT_M,
          qrcode.constants.ERROR_CORRECT_Q, qrcode.constants.ERROR_CORRECT_H]
checks = 0


def check(ok):
    global checks
    checks += 1
    assert ok, f"QR interoperability check {checks} failed"


def fixture(mode, value, level=1, minimum=1, maximum=40, mask=-1):
    result = subprocess.run([str(args.fixture.resolve()), str(level), str(minimum),
                             str(maximum), str(mask), mode, str(value)],
                            check=True, stdout=subprocess.PIPE, timeout=60)
    if mode == "text":
        payload = value.encode()
    else:
        payload = bytes([0] + [(i*37+11) % 256 for i in range(1, value)]) if value else b""
    image = Image.open(io.BytesIO(result.stdout)).convert("RGB")
    edge = image.width
    check(image.height == edge and edge >= 29 and (edge-25) % 4 == 0)
    version = (edge-25)//4
    grid = [[image.getpixel((x, y)) == (0, 0, 0) for x in range(edge)] for y in range(edge)]
    check(not any(any(row) for row in grid[:4]+grid[-4:]))
    check(not any(any(row[:4]+row[-4:]) for row in grid))
    matches = []
    for candidate in range(8):
        reference = qrcode.QRCode(version=version, error_correction=levels[level],
                                 border=4, mask_pattern=candidate)
        reference.add_data(QRData(payload, mode=MODE_8BIT_BYTE), optimize=0)
        reference.make(fit=False)
        if reference.get_matrix() == grid:
            matches.append(candidate)
    check(len(matches) == 1 and (mask == -1 or matches == [mask]))
    # ZXing reports empty content as no barcode; its matrix is checked above.
    if args.decode and payload:
        scaled = image.resize((edge*4, edge*4), Image.Resampling.NEAREST)
        for scanned in (scaled, scaled.rotate(90)):
            result = zxingcpp.read_barcode(scanned)
            check(result is not None and result.bytes == payload)


key = "0b50f1e88b450d98bffff0ade310db612e9cc66596fc6f1fbe5e33d8bc8800c6"
contact = ("barev://contact/v1/noch%40201%3Aaf82%3A9f2f%3A7809%3Abe0c%3A360a"
           "%3A1587%3A6be7?port=1337&key=" + key)
for text in (contact, "Hello, QR!", "Անի😀", "a"*900):
    fixture("text", text)
for level in range(4):
    for length in (0, 1, 100, 256):
        fixture("bytes", length, level)
for level, limit in enumerate((2953, 2331, 1663, 1273)):
    fixture("bytes", limit, level)
for mask in range(8):
    fixture("bytes", 52, 1, 7, 7, mask)
print(f"QRCode interoperability: {checks} checks passed")
