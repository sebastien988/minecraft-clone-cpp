#!/usr/bin/env python3
"""Generates a procedural 64x64 texture atlas (4x4 grid of 16x16 tiles)
for the voxel clone. Tile layout (row-major, index = row*4+col):

 0: grass_top    1: grass_side   2: dirt         3: stone
 4: sand         5: wood_top     6: wood_side    7: leaves
 8: (unused)     9: (unused)    10: (unused)    11: (unused)
12: (unused)    13: (unused)    14: (unused)    15: (unused)
"""
import sys
import random
from PIL import Image

TILE = 16
GRID = 4
random.seed(1337)


def clamp(v):
    return max(0, min(255, int(v)))


def jitter(color, amount=10):
    return tuple(clamp(c + random.randint(-amount, amount)) for c in color)


def fill(img, tx, ty, color, amount=10):
    for y in range(TILE):
        for x in range(TILE):
            img.putpixel((tx * TILE + x, ty * TILE + y), jitter(color, amount))


def grass_top(img, tx, ty):
    fill(img, tx, ty, (86, 174, 66), amount=14)
    # scatter darker/lighter speckles for a blade-like texture
    for _ in range(30):
        x = random.randint(0, TILE - 1)
        y = random.randint(0, TILE - 1)
        c = jitter((70, 150, 55), 18)
        img.putpixel((tx * TILE + x, ty * TILE + y), c)


def grass_side(img, tx, ty):
    dirt_color = (134, 96, 67)
    grass_color = (86, 174, 66)
    for y in range(TILE):
        for x in range(TILE):
            if y < 4:
                c = jitter(grass_color, 14)
            elif y == 4:
                # jagged transition row
                c = jitter(grass_color, 14) if (x % 3 != 0) else jitter(dirt_color, 12)
            else:
                c = jitter(dirt_color, 14)
            img.putpixel((tx * TILE + x, ty * TILE + y), c)


def dirt(img, tx, ty):
    fill(img, tx, ty, (134, 96, 67), amount=16)


def stone(img, tx, ty):
    fill(img, tx, ty, (128, 128, 128), amount=12)
    for _ in range(10):
        x = random.randint(0, TILE - 1)
        y = random.randint(0, TILE - 1)
        img.putpixel((tx * TILE + x, ty * TILE + y), jitter((100, 100, 100), 10))


def sand(img, tx, ty):
    fill(img, tx, ty, (219, 205, 132), amount=10)


def wood_top(img, tx, ty):
    base = (156, 117, 74)
    fill(img, tx, ty, base, amount=8)
    cx, cy = TILE / 2 - 0.5, TILE / 2 - 0.5
    for y in range(TILE):
        for x in range(TILE):
            d = ((x - cx) ** 2 + (y - cy) ** 2) ** 0.5
            if int(d) % 2 == 0:
                img.putpixel((tx * TILE + x, ty * TILE + y), jitter((110, 80, 50), 6))


def wood_side(img, tx, ty):
    base = (101, 72, 42)
    for y in range(TILE):
        for x in range(TILE):
            c = jitter(base, 8)
            if x % 3 == 0:
                c = jitter((80, 56, 32), 6)
            img.putpixel((tx * TILE + x, ty * TILE + y), c)


def leaves(img, tx, ty):
    fill(img, tx, ty, (40, 100, 40), amount=16)
    for _ in range(20):
        x = random.randint(0, TILE - 1)
        y = random.randint(0, TILE - 1)
        img.putpixel((tx * TILE + x, ty * TILE + y), jitter((30, 80, 30), 12))


def unused(img, tx, ty):
    fill(img, tx, ty, (255, 0, 255), amount=0)


def main():
    out_path = sys.argv[1] if len(sys.argv) > 1 else "assets/atlas.png"
    img = Image.new("RGB", (TILE * GRID, TILE * GRID))

    tiles = [grass_top, grass_side, dirt, stone,
             sand, wood_top, wood_side, leaves]
    idx = 0
    for row in range(GRID):
        for col in range(GRID):
            if idx < len(tiles):
                tiles[idx](img, col, row)
            else:
                unused(img, col, row)
            idx += 1

    img.save(out_path)
    print(f"Wrote atlas to {out_path} ({img.size[0]}x{img.size[1]})")


if __name__ == "__main__":
    main()
