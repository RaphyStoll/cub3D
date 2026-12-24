#!/usr/bin/env python3
"""Dessine les images de la carte « Server Room » : python3 assets/server_room/generate.py [apercu.png]

Le noir pur est transparent dans les sprites et les portes ; INK le remplace pour les contours.
"""
import math
import os
import random
import struct
import sys
import zlib

INK = 0x05060A
CLEAR = 0x000000
KEYS = ''.join(chr(c) for c in range(35, 127) if chr(c) not in '"\\?')


def mix(a, b, t):
    return sum(int((a >> s & 255) + ((b >> s & 255) - (a >> s & 255)) * t) << s for s in (16, 8, 0))


class Picture:
    def __init__(self, width=64, height=64, color=CLEAR):
        self.w, self.h = width, height
        self.px = [[color] * width for _ in range(height)]

    def dot(self, x, y, color):
        x, y = int(x), int(y)
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = color

    def rect(self, x, y, w, h, color):
        for j in range(int(y), int(y + h)):
            for i in range(int(x), int(x + w)):
                self.dot(i, j, color)

    def box(self, x, y, w, h, face, light, dark):
        self.rect(x, y, w, h, face)
        self.rect(x, y, w, 1, light)
        self.rect(x, y, 1, h, light)
        self.rect(x, y + h - 1, w, 1, dark)
        self.rect(x + w - 1, y, 1, h, dark)

    def oval(self, cx, cy, rx, ry, color):
        for j in range(int(cy - ry), int(cy + ry) + 1):
            for i in range(int(cx - rx), int(cx + rx) + 1):
                if ((i - cx) / rx) ** 2 + ((j - cy) / ry) ** 2 <= 1:
                    self.dot(i, j, color(i, j) if callable(color) else color)

    def line(self, x0, y0, x1, y1, color, size=1):
        steps = int(max(abs(x1 - x0), abs(y1 - y0), 1))
        for n in range(steps + 1):
            self.rect(round(x0 + (x1 - x0) * n / steps), round(y0 + (y1 - y0) * n / steps), size, size, color)

    def paste(self, other, x, y, size=1, flip=False):
        for j in range(other.h * size):
            for i in range(other.w * size):
                color = other.px[other.h - 1 - j // size if flip else j // size][i // size]
                if color != CLEAR:
                    self.dot(x + i, y + j, color)

    def outline(self):
        source = [row[:] for row in self.px]
        for y in range(self.h):
            for x in range(self.w):
                if source[y][x] != CLEAR:
                    continue
                around = ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1))
                if any(0 <= i < self.w and 0 <= j < self.h and source[j][i] != CLEAR for i, j in around):
                    self.px[y][x] = INK
        return self

    def brighter(self, gain):
        self.px = [[sum(min(255, int((c >> s & 255) * gain)) << s for s in (16, 8, 0)) for c in row] for row in self.px]
        return self


def rack(seed, lamps):
    """Une baie de serveurs : huit machines, leurs grilles et leurs voyants."""
    rnd = random.Random(seed)
    p = Picture(color=0x10141E)
    for x in (0, 60):
        p.box(x, 0, 4, 64, 0x39455C, 0x4C5B78, 0x1C2331)
        for y in range(3, 64, 8):
            p.rect(x + 1, y, 2, 2, INK)
    for n in range(8):
        y = n * 8
        p.box(5, y, 54, 7, 0x27314A if n % 3 else 0x2F3B57, 0x465578, 0x161C2B)
        if rnd.random() < 0.6:
            for x in range(8, 34, 2):
                p.rect(x, y + 2, 1, 3, 0x131926)
        else:
            for x in range(8, 34, 7):
                p.box(x, y + 2, 6, 3, 0x1B2233, 0x55658A, 0x0E121C)
        for x in range(38, 56, 4):
            if rnd.random() < 0.8:
                p.rect(x, y + 3, 2, 2, rnd.choice(lamps))
    return p


def cables():
    """Une cloison, un chemin de cables et un disjoncteur."""
    p = Picture(color=0x46606E)
    for x in (0, 32):
        p.box(x, 0, 32, 64, 0x46606E, 0x648493, 0x2A3B45)
        for bx in (3, 27):
            for by in (3, 59):
                p.rect(x + bx, by, 2, 2, 0x93B0BC)
    p.box(0, 10, 64, 14, 0x232E36, 0x36464F, 0x151C21)
    for n, color in enumerate((0xE8563F, 0x3FA7E8, 0xF2C230, 0x59C46B)):
        for x in range(64):
            p.dot(x, 12 + n * 3 + round(math.sin((x + n * 9) / 64 * 2 * math.pi)), color)
            p.dot(x, 13 + n * 3 + round(math.sin((x + n * 9) / 64 * 2 * math.pi)), mix(color, 0, 0.35))
    p.box(8, 34, 16, 20, 0xD7DEE2, 0xFFFFFF, 0x8B979E)
    p.line(17, 37, 13, 44, 0xE0A800, 2)
    p.line(13, 44, 18, 44, 0xE0A800, 2)
    p.line(18, 44, 14, 51, 0xE0A800, 2)
    for y in range(36, 54, 4):
        p.rect(38, y, 20, 2, 0x2A3B45)
    return p


def monitor():
    """Un ecran de supervision qui voit la panne arriver."""
    p = Picture(color=0x3F5563)
    p.box(0, 0, 64, 64, 0x3F5563, 0x5B7787, 0x263640)
    p.box(6, 8, 52, 34, 0x1A212B, 0x55657A, INK)
    p.rect(9, 11, 46, 28, 0x06251C)
    for x in range(9, 55, 6):
        p.rect(x, 11, 1, 28, 0x0B3B2C)
    for y in range(11, 39, 6):
        p.rect(9, y, 46, 1, 0x0B3B2C)
    heights = [30, 28, 29, 25, 26, 22, 24, 20, 23, 18, 27, 33, 35, 34, 36]
    for n in range(len(heights) - 1):
        color = 0x4CF0A0 if n < 9 else 0xFF5A4A
        p.line(10 + n * 3, heights[n], 13 + n * 3, heights[n + 1], color, 2)
    p.rect(12, 14, 12, 3, 0xFF5A4A)
    p.box(12, 47, 40, 9, 0x232C38, 0x55657A, INK)
    for y in (49, 52):
        for x in range(14, 50, 3):
            p.rect(x, y, 2, 2, 0x9FB0BF)
    # Le moteur affiche les murs ouest en miroir.
    p.px = [row[::-1] for row in p.px]
    return p


def floor():
    p = Picture(color=0x39424F)
    for x, y in ((0, 0), (32, 32), (32, 0), (0, 32)):
        p.box(x, y, 32, 32, 0x434E5D if x == y else 0x3B4553, 0x566476, 0x262D38)
    for y in range(5, 28, 4):
        for x in range(5, 28, 4):
            p.rect(x, y, 2, 2, 0x1C222B)
    return p


def ceiling():
    p = Picture(color=0x1D2430)
    for x, y in ((0, 0), (32, 32), (32, 0), (0, 32)):
        p.box(x, y, 32, 32, 0x212937, 0x2D3748, 0x141923)
    p.box(24, 6, 16, 52, 0x8FA9BC, 0x5D7384, 0x5D7384)
    p.rect(26, 8, 12, 48, 0xE9F8FF)
    return p


def door():
    p = Picture(color=0x66758A)
    for x in (0, 32):
        p.box(x, 0, 32, 64, 0x66758A, 0x93A5BC, 0x333D4B)
        p.box(x + 6, 8, 20, 16, 0x1D3346, 0x2B4A63, 0x0F1C28)
        p.line(x + 9, 20, x + 18, 11, 0x5E8FB0, 2)
        p.rect(x + 4, 30, 24, 2, 0x46525F)
    for y in range(44, 56):
        for x in range(64):
            p.dot(x, y, 0xF2C230 if (x + y) // 6 % 2 else 0x17191F)
    p.rect(26, 34, 3, 6, 0xD7DEE2)
    p.rect(35, 34, 3, 6, 0xD7DEE2)
    p.rect(31, 0, 2, 64, INK)
    return p


def bug(dead=False, asleep=False):
    """Le bug : une carapace magenta, de grands yeux jaunes et trop de pattes."""
    p = Picture()
    if not dead:
        for side in (-1, 1):
            p.oval(32 + side * 19, 20, 12, 9, lambda i, j: 0xBFE9F5 if (i + j) % 5 else 0x7FB9CC)
    for side in (-1, 1):
        for n, (y, drop) in enumerate(((34, -3), (41, 4), (47, 10))):
            p.line(32 + side * 14, y, 32 + side * 25, y - 2 + n, 0x5A1230, 2)
            p.line(32 + side * 25, y - 2 + n, 32 + side * 28, y + 6 + drop, 0x5A1230, 2)
        p.line(32 + side * 5, 16, 32 + side * 10, 5, 0x5A1230, 2)
        p.oval(32 + side * 10, 5, 2, 2, 0xFFD23F)
    p.oval(32, 38, 17, 18, lambda i, j: mix(0xF0407A, 0x8C1243, max(0, min(1, (j - 20) / 36 + (i - 32) / 60))))
    p.rect(31, 24, 2, 32, 0x5A1230)
    for x, y, r in ((23, 40, 3), (41, 40, 3), (25, 50, 2), (39, 50, 2)):
        p.oval(x, y, r, r, 0x5A1230)
    p.oval(32, 22, 13, 10, lambda i, j: mix(0x7A1A48, 0x3D0A24, max(0, (j - 14) / 18)))
    for side in (-1, 1):
        cx = 32 + side * 7
        p.oval(cx, 20, 5, 6, 0xFFE45C)
        if asleep:
            p.rect(cx - 5, 15, 11, 8, 0x7A1A48)
            p.line(cx - 4, 21, cx + 4, 21, INK, 2)
        elif dead:
            p.line(cx - 3, 17, cx + 2, 23, INK, 2)
            p.line(cx + 2, 17, cx - 3, 23, INK, 2)
        else:
            p.rect(cx - 1 - side, 17, 3, 7, INK)
            p.line(cx - side * 5, 16, cx + side * 5, 12, 0x3D0A24, 3)
    for x in (26, 30, 34, 37):
        p.rect(x, 29, 2, 4 if x in (26, 37) else 2, 0xFFFFFF)
    return p.outline()


def floppy():
    p = Picture()
    p.rect(17, 17, 30, 30, 0x2F6BFF)
    p.rect(17, 17, 30, 2, 0x7FA6FF)
    p.rect(17, 17, 2, 30, 0x7FA6FF)
    p.rect(45, 19, 2, 28, 0x1B3FA8)
    p.rect(17, 45, 30, 2, 0x1B3FA8)
    p.rect(44, 17, 3, 3, CLEAR)
    p.rect(24, 17, 17, 10, 0xC9D3DE)
    p.rect(34, 19, 4, 7, 0x2A3444)
    p.rect(21, 31, 22, 14, 0xF7F4E8)
    for y in (34, 37, 40):
        p.rect(23, y, 18 if y < 40 else 11, 1, 0xE8563F if y == 34 else 0x8A93A0)
    p.outline()
    for x, y in ((11, 14), (52, 20), (50, 50), (12, 46)):
        p.line(x - 3, y, x + 3, y, 0xFFD23F)
        p.line(x, y - 3, x, y + 3, 0xFFD23F)
        p.dot(x, y, 0xFFFFFF)
    return p


def portal():
    """La sortie : un anneau et une invite de commande."""
    p = Picture()

    def glow(i, j):
        r = math.hypot((i - 32) / 24, (j - 32) / 30)
        if r > 0.82:
            return 0x59FFB0 if (math.atan2(j - 32, i - 32) * 8 / math.pi) % 2 < 1 else 0x1FBF78
        turn = math.sin(math.atan2(j - 32, i - 32) * 3 + r * 9)
        return mix(0x0A3B2A, 0x1C8F62, (turn + 1) / 2)

    p.oval(32, 32, 24, 30, glow)
    p.line(20, 25, 27, 32, 0xF2FFF8, 3)
    p.line(27, 32, 20, 39, 0xF2FFF8, 3)
    p.rect(32, 39, 12, 3, 0xF2FFF8)
    return p.outline()


def plant():
    p = Picture()
    for angle, size in ((-80, 26), (-50, 24), (-25, 28), (0, 32), (25, 27), (50, 25), (80, 22)):
        a = math.radians(angle)
        for n in range(size):
            x, y = 32 + math.sin(a) * n, 48 - math.cos(a) * n + (n / size) ** 2 * abs(angle) / 9
            wide = 1 + 3 * math.sin(math.pi * n / size)
            p.oval(x, y, wide, wide, 0x2E9E4F if (n // 4 + angle) % 2 else 0x47C36B)
    p.rect(22, 47, 20, 4, 0xE07B4A)
    for y in range(51, 64):
        inset = (y - 51) // 4
        p.rect(23 + inset, y, 18 - 2 * inset, 1, 0xC05F33)
        p.rect(23 + inset, y, 3, 1, 0xE07B4A)
    return p.outline()


def desk():
    """Un poste de travail : ordinateur ouvert et cafe encore chaud."""
    p = Picture()
    p.box(4, 42, 56, 5, 0xB9844F, 0xDDA66C, 0x7C532B)
    for x in (7, 52):
        p.box(x, 47, 5, 17, 0x55606E, 0x7B8898, 0x333B46)
    p.box(15, 22, 26, 18, 0x39424F, 0x66758A, 0x1D232B)
    p.rect(17, 24, 22, 14, 0x0B2E4A)
    for y, w in ((26, 9), (29, 14), (32, 6), (35, 11)):
        p.rect(19 + (y % 2) * 2, y, w, 1, 0x6FE3FF if y % 3 else 0xFFD23F)
    p.box(12, 40, 32, 2, 0x8C99A8, 0xC3CDD8, 0x55606E)
    p.rect(48, 34, 7, 8, 0xF7F4E8)
    p.rect(55, 36, 2, 4, 0xF7F4E8)
    p.rect(48, 34, 7, 2, 0x5B3318)
    for y in range(24, 33, 2):
        p.rect(50 + (y // 2) % 2 * 2, y, 1, 2, 0xD7DEE2)
    return p.outline()


def crate():
    p = Picture()
    p.box(12, 30, 40, 34, 0xC98F55, 0xE8B67C, 0x8A5C30)
    p.rect(29, 30, 6, 34, 0xE9D9B8)
    p.box(18, 40, 9, 9, 0xF7F4E8, 0xFFFFFF, 0xC9C3AE)
    p.line(22, 42, 22, 46, 0x39424F)
    p.line(22, 42, 20, 44, 0x39424F)
    p.line(22, 42, 24, 44, 0x39424F)
    p.box(18, 14, 28, 16, 0xB57C45, 0xDDA66C, 0x7C532B)
    p.rect(29, 14, 5, 16, 0xE9D9B8)
    return p.outline()


def win():
    """La fin : tout est vert, les disquettes sont la, le bug ne bouge plus."""
    rnd = random.Random(42)
    p = Picture(320, 180, 0x141A26)
    for x in range(0, 320, 64):
        p.paste(rack(x + 7, (0x59FFB0, 0x4CF0A0, 0x2FD088)), x, 34)
    for y in range(98, 180):
        for x in range(320):
            lane = int((x - 160) / (y - 60) * 6 + 100) + int(900 / (y - 60))
            p.dot(x, y, 0x434E5D if lane % 2 else 0x39424F)
    for x in range(20, 320, 56):
        p.rect(x, 8, 36, 5, 0xE9F8FF)
    p.paste(portal(), 96, 24, 2)
    disk = floppy()
    for x, y in ((190, 98), (222, 98), (206, 70)):
        p.paste(disk, x, y)
    p.paste(bug(dead=True), 40, 88, 1, flip=True)
    for _ in range(170):
        x, y = rnd.randrange(320), rnd.randrange(150)
        p.rect(x, y, 2, 3, rnd.choice((0xFFD23F, 0xFF5A8A, 0x6FE3FF, 0x59FFB0, 0xFFFFFF)))
    return p


def waited():
    """La fin secrete : a force d'attendre, tout le monde dort devant le menu."""
    p = Picture(320, 180, 0x101624)
    for y in range(180):
        for x in range(320):
            glow = max(0, 1 - math.hypot(x - 160, (y - 88) * 1.5) / 150)
            p.dot(x, y, mix(0x101624, 0x3A4A6E, round(glow * 9) / 9))
    p.rect(0, 146, 320, 34, 0x1B2233)
    p.box(84, 122, 152, 7, 0x8A5A3A, 0xB87C50, 0x5C3A24)
    for x in (92, 220):
        p.rect(x, 129, 8, 24, 0x5C3A24)
    p.box(121, 54, 78, 58, 0xC9C2B0, 0xF0EADB, 0x8E8878)
    p.rect(127, 60, 66, 44, INK)
    p.rect(129, 62, 62, 40, 0xFFFFFF)
    p.rect(139, 66, 42, 6, INK)
    for n in range(3):
        p.box(147, 77 + n * 8, 26, 6, 0xFFD23F if n == 0 else 0xD0D0D0, INK, INK)
    p.box(143, 112, 34, 10, 0xA8A290, 0xC9C2B0, 0x8E8878)
    for n in range(6):
        p.line(121, 54 + n * 3, 121 - 18 + n * 3, 54, 0x8C97AD)
    p.line(121, 54, 103, 46, 0x8C97AD)
    sleeper = bug(asleep=True)
    p.paste(sleeper, 28, 92)
    p.paste(sleeper, 232, 92)
    for x, y, size in ((84, 84, 8), (96, 70, 11), (288, 84, 8), (300, 68, 11)):
        p.rect(x, y, size, 2, 0xFFFFFF)
        p.rect(x, y + size - 2, size, 2, 0xFFFFFF)
        p.line(x + size - 2, y, x, y + size - 2, 0xFFFFFF, 2)
    return p


PICTURES = {
    'rack_blue': lambda: rack(3, (0x4CF0A0, 0x4CF0A0, 0x3FA7E8, 0xF2C230)).brighter(2.4),
    'rack_red': lambda: rack(8, (0xFF5A4A, 0xF2C230, 0x4CF0A0)).brighter(2.4),
    'cables': lambda: cables().brighter(1.25), 'monitor': lambda: monitor().brighter(1.25),
    'floor': lambda: floor().brighter(1.6), 'ceiling': lambda: ceiling().brighter(1.6), 'door': lambda: door().brighter(1.2),
    'bug': bug, 'floppy': floppy, 'portal': portal, 'plant': plant, 'desk': desk, 'crate': crate, 'win': win,
    'waited': waited,
}


def reduce_colors(picture, most):
    """Regroupe les teintes proches jusqu'a tenir dans la palette."""
    step = 1
    while True:
        seen = {}
        table = {}
        for row in picture.px:
            for c in row:
                if c != CLEAR:
                    near = tuple((c >> s & 255) // step for s in (16, 8, 0))
                    table[c] = seen.setdefault(near, c)
        if len(seen) < most:
            picture.px = [[table.get(c, CLEAR) for c in row] for row in picture.px]
            return
        step += 2


def write_xpm(path, name, picture):
    reduce_colors(picture, len(KEYS))
    colors = sorted({c for row in picture.px for c in row})
    key = dict(zip(colors, KEYS))
    lines = [f'"{picture.w} {picture.h} {len(colors)} 1"']
    lines += [f'"{key[c]} c {"None" if c == CLEAR else f"#{c:06X}"}"' for c in colors]
    lines += ['"' + ''.join(key[c] for c in row) + '"' for row in picture.px]
    with open(path, 'w', encoding='ascii') as out:
        out.write(f'/* XPM */\nstatic char *{name}[] = {{\n' + ',\n'.join(lines) + '\n};\n')


def write_png(path, picture):
    raw = b''.join(b'\0' + b''.join(struct.pack('>I', c)[1:] for c in row) for row in picture.px)
    chunks = [(b'IHDR', struct.pack('>IIBBBBB', picture.w, picture.h, 8, 2, 0, 0, 0)),
              (b'IDAT', zlib.compress(raw)), (b'IEND', b'')]
    with open(path, 'wb') as out:
        out.write(b'\x89PNG\r\n\x1a\n')
        for kind, data in chunks:
            out.write(struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data)))


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    sheet = Picture(5 * 200, 3 * 200 + 380, 0x5B4B7A)
    for n, (name, make) in enumerate(PICTURES.items()):
        picture = make()
        write_xpm(os.path.join(here, name + '.xpm'), name, picture)
        if name in ('win', 'waited'):
            sheet.paste(picture, 10 if name == 'win' else 500, 610, 1)
        else:
            sheet.paste(picture, n % 5 * 200 + 4, n // 5 * 200 + 4, 3)
    if len(sys.argv) > 1:
        write_png(sys.argv[1], sheet)


if __name__ == '__main__':
    main()
