"""Draws two icons (the user, 2026-12-12) on the Dead or Alive icon's plate (tools/make_doa_icon.ps1: dark rounded square,
gold edge, a slanted bar):
  launcher/art/launcher.ico  the launcher's: a steel bar (Ninja Gaiden) and a red one (Dead or Alive) crossed as an X under
                             a bone-white 隼 with a dark outline. Drawn here, no game art.
  launcher/art/icon.ico      Ninja Gaiden's two programs': the Dragon Sword (launcher/art/sword.png, cut from the earlier
                             icon.ico, the game's texture: launcher/art/SOURCES.md) over the launcher's steel bar, leaning as
                             the mirror of Dead or Alive's red one, with a dark glow around the sword so it reads on the bar.
Each size (256, 64, 48, 32, 24, 16) is drawn on its own at 4x and scaled down, not scaled from the 256 one; the .ico keeps
every size as a PNG. Needs Pillow and Windows' msyhbd.ttc.
    python tools/make_icons.py [--sword launcher/art/sword.png] [--out launcher/art]
"""
import argparse
import io
import os
import struct

from PIL import Image, ImageDraw, ImageFilter, ImageFont

SIZES = (256, 64, 48, 32, 24, 16)
BONE, EDGE, GOLD_EDGE = (236, 231, 221), (11, 10, 13), (207, 166, 80)
RED = ((224, 72, 79), (140, 28, 38))
STEEL = ((132, 140, 154), (58, 62, 72))
PLATE = ((42, 38, 48), (11, 10, 13))
YAHEI = os.path.join(os.environ.get('WINDIR', r'C:\Windows'), 'Fonts', 'msyhbd.ttc')


def gradient(n, c0, c1):
    """n x n, from c0 at the top to c1 at the bottom"""
    g = Image.new('RGB', (1, n))
    for y in range(n):
        t = y / max(1, n - 1)
        g.putpixel((0, y), tuple(int(c0[i] + (c1[i] - c0[i]) * t) for i in range(3)))
    return g.resize((n, n))


def rounded(n, inset, radius):
    m = Image.new('L', (n, n), 0)
    s = n / 256
    ImageDraw.Draw(m).rounded_rectangle([inset * s, inset * s, (256 - inset) * s, (256 - inset) * s], radius=radius * s, fill=255)
    return m


def bar(img, plate, n, x0, x1, colours, slant):
    """a bar from x0..x1 (in 256ths) at mid-height, leaning by slant at the top and bottom, clipped to the plate"""
    s = n / 256
    poly = Image.new('L', (n, n), 0)
    ImageDraw.Draw(poly).polygon([((x0 + slant) * s, 0), ((x1 + slant) * s, 0), ((x1 - slant) * s, n), ((x0 - slant) * s, n)], fill=255)
    img.paste(gradient(n, *colours), (0, 0), Image.composite(poly, Image.new('L', (n, n), 0), plate))


def glyph(img, n, txt, box, fill):
    """txt fitted into a box x box square (in 256ths) at the centre, with a dark outline"""
    s = n / 256
    f = ImageFont.truetype(YAHEI, int(200 * s))
    l, t, r, b = ImageDraw.Draw(Image.new('L', (1, 1))).textbbox((0, 0), txt, font=f)
    layer = Image.new('L', (r - l + 40, b - t + 40), 0)
    ImageDraw.Draw(layer).text((20 - l, 20 - t), txt, font=f, fill=255)
    layer = layer.crop(layer.getbbox())
    k = min(box * s / layer.width, box * s / layer.height)
    layer = layer.resize((max(1, int(layer.width * k)), max(1, int(layer.height * k))), Image.LANCZOS)
    shape = Image.new('L', (n, n), 0)
    shape.paste(layer, ((n - layer.width) // 2, (n - layer.height) // 2))
    pad = max(2, int(7 * s))
    img.paste(Image.new('RGB', (n, n), EDGE), (0, 0), shape.filter(ImageFilter.MaxFilter(pad * 2 + 1)))
    img.paste(Image.new('RGB', (n, n), fill), (0, 0), shape)


def sword_on(img, plate, n, sword):
    s = n / 256
    sw = sword.resize((int(n * 0.9), int(n * 0.9)), Image.LANCZOS)
    off = (n - sw.width) // 2
    alpha = Image.new('L', (n, n), 0)
    alpha.paste(sw.split()[3], (off, off))
    empty = Image.new('L', (n, n), 0)
    glow = alpha.filter(ImageFilter.MaxFilter(max(3, int(9 * s)) | 1)).filter(ImageFilter.GaussianBlur(2 * s))
    img.paste(Image.new('RGB', (n, n), EDGE), (0, 0), Image.composite(glow, empty, plate))
    colour = Image.new('RGB', (n, n))
    colour.paste(sw.convert('RGB'), (off, off))
    img.paste(colour, (0, 0), Image.composite(alpha, empty, plate))


def draw(which, size, sword):
    n = size * 4
    s = n / 256
    plate = rounded(n, 6, 44)
    img = Image.new('RGB', (n, n), (0, 0, 0))
    img.paste(gradient(n, *PLATE), (0, 0), plate)
    if which == 'launcher':
        bar(img, plate, n, 96, 150, STEEL, slant=96)
        bar(img, plate, n, 106, 160, RED, slant=-96)
        glyph(img, n, '隼', 178, BONE)
    else:
        bar(img, plate, n, 87, 169, STEEL, slant=-63)
        sword_on(img, plate, n, sword)
    ImageDraw.Draw(img).rounded_rectangle([6 * s, 6 * s, 250 * s, 250 * s], radius=44 * s, outline=GOLD_EDGE,
                                          width=max(1, int(7 * s)))
    out = Image.new('RGBA', (n, n), (0, 0, 0, 0))
    out.paste(img, (0, 0), rounded(n, 2, 48))  # the dark rim just outside the gold edge
    return out.resize((size, size), Image.LANCZOS)


def write_ico(path, frames):
    """an .ico with each frame as its own PNG (Pillow's ico writer scales one picture to every size)"""
    pngs = []
    for im in frames:
        b = io.BytesIO()
        im.save(b, 'PNG')
        pngs.append(b.getvalue())
    head = struct.pack('<HHH', 0, 1, len(frames))
    offset = 6 + 16 * len(frames)
    for im, data in zip(frames, pngs):
        w = im.width if im.width < 256 else 0
        head += struct.pack('<BBBBHHII', w, w, 0, 0, 1, 32, len(data), offset)
        offset += len(data)
    with open(path, 'wb') as f:
        f.write(head + b''.join(pngs))


def main():
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ap = argparse.ArgumentParser()
    ap.add_argument('--sword', default=os.path.join(root, 'launcher', 'art', 'sword.png'))
    ap.add_argument('--out', default=os.path.join(root, 'launcher', 'art'))
    a = ap.parse_args()
    sword = Image.open(a.sword).convert('RGBA')
    for which, name in (('launcher', 'launcher.ico'), ('ninja_gaiden', 'icon.ico')):
        path = os.path.join(a.out, name)
        write_ico(path, [draw(which, n, sword) for n in SIZES])
        print(path)


if __name__ == '__main__':
    main()
