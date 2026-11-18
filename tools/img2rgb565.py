#!/usr/bin/env python3
"""img2rgb565 - turn any picture into a raw RGB565 file for the ESPressMiner32 picture pages.

The miner loads raw pixels, no PNG/JPG decoding on the chip:
  240 x 240 x 2 bytes = 115200 bytes  (NM-TV, CYD portrait, CYD landscape with black side margins)
  320 x 240 x 2 bytes = 153600 bytes  (CYD landscape, full screen)
Each pixel is RGB565, big-endian (high byte first), rows top to bottom.

Usage:
  python img2rgb565.py photo.jpg                     -> photo.rgb565 (240x240, cropped to fill)
  python img2rgb565.py photo.jpg --size 320x240      -> full screen on a CYD in landscape
  python img2rgb565.py photo.jpg --fit               -> keep the whole picture, black bars
  python img2rgb565.py photo.jpg -o page1.rgb565 --preview
Needs Pillow:  pip install pillow
"""
import argparse
import os
import sys

try:
    from PIL import Image
except ImportError:
    sys.exit("Pillow is missing: pip install pillow")


def convert(src, dst, w, h, fit, preview):
    img = Image.open(src).convert("RGB")
    if fit:                                            # whole picture, black bars
        img.thumbnail((w, h), Image.LANCZOS)
        canvas = Image.new("RGB", (w, h), (0, 0, 0))
        canvas.paste(img, ((w - img.width) // 2, (h - img.height) // 2))
        img = canvas
    else:                                              # fill the screen, crop the rest
        scale = max(w / img.width, h / img.height)
        img = img.resize((max(w, round(img.width * scale)), max(h, round(img.height * scale))), Image.LANCZOS)
        left, top = (img.width - w) // 2, (img.height - h) // 2
        img = img.crop((left, top, left + w, top + h))
    out = bytearray()
    for r, g, b in img.getdata():
        v = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)
        out += bytes((v >> 8, v & 0xFF))               # big-endian
    with open(dst, "wb") as f:
        f.write(out)
    if preview:
        img.save(os.path.splitext(dst)[0] + "_preview.png")
    print(f"{dst}: {w}x{h}, {len(out)} bytes")


def main():
    ap = argparse.ArgumentParser(description="Picture -> raw RGB565 (big-endian) for ESPressMiner32 picture pages")
    ap.add_argument("image")
    ap.add_argument("-o", "--out", help="output file (default: <image>.rgb565)")
    ap.add_argument("--size", default="240x240", choices=["240x240", "320x240"])
    ap.add_argument("--fit", action="store_true", help="keep the whole picture (black bars) instead of cropping")
    ap.add_argument("--preview", action="store_true", help="also save a PNG of what the display will show")
    a = ap.parse_args()
    w, h = (int(x) for x in a.size.split("x"))
    convert(a.image, a.out or os.path.splitext(a.image)[0] + ".rgb565", w, h, a.fit, a.preview)


if __name__ == "__main__":
    main()
