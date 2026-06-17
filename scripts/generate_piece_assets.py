#!/usr/bin/env python3
from __future__ import annotations

import argparse
import hashlib
import struct
import zlib
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, List, Sequence, Tuple

SIZE = 256
SCALE = 3
CANVAS = SIZE * SCALE
OUTLINE = 7 * SCALE

Piece = Tuple[str, str]
PIECES: Sequence[Piece] = (
    ("k", "king"),
    ("q", "queen"),
    ("r", "rook"),
    ("b", "bishop"),
    ("n", "knight"),
    ("p", "pawn"),
)

Color = Tuple[int, int, int, int]
Point = Tuple[int, int]


def crc_chunk(kind: bytes, data: bytes) -> bytes:
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xFFFFFFFF)


def write_png(path: Path, width: int, height: int, pixels: bytes) -> None:
    stride = width * 4
    raw = b"".join(b"\x00" + pixels[y * stride : (y + 1) * stride] for y in range(height))
    payload = b"\x89PNG\r\n\x1a\n"
    payload += crc_chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0))
    payload += crc_chunk(b"IDAT", zlib.compress(raw, 9))
    payload += crc_chunk(b"IEND", b"")
    path.write_bytes(payload)


@dataclass
class Canvas:
    width: int = CANVAS
    height: int = CANVAS

    def __post_init__(self) -> None:
        self.pixels: List[Color] = [(0, 0, 0, 0)] * (self.width * self.height)

    def set_px(self, x: int, y: int, color: Color) -> None:
        if 0 <= x < self.width and 0 <= y < self.height:
            self.pixels[y * self.width + x] = color

    def rect(self, x0: int, y0: int, x1: int, y1: int, color: Color) -> None:
        x0, x1 = sorted((max(0, x0), min(self.width, x1)))
        y0, y1 = sorted((max(0, y0), min(self.height, y1)))
        for y in range(y0, y1):
            row = y * self.width
            for x in range(x0, x1):
                self.pixels[row + x] = color

    def ellipse(self, cx: int, cy: int, rx: int, ry: int, color: Color) -> None:
        if rx <= 0 or ry <= 0:
            return
        x0 = max(0, cx - rx)
        x1 = min(self.width - 1, cx + rx)
        y0 = max(0, cy - ry)
        y1 = min(self.height - 1, cy + ry)
        rx2 = rx * rx
        ry2 = ry * ry
        limit = rx2 * ry2
        for y in range(y0, y1 + 1):
            dy2 = (y - cy) * (y - cy)
            row = y * self.width
            for x in range(x0, x1 + 1):
                dx2 = (x - cx) * (x - cx)
                if dx2 * ry2 + dy2 * rx2 <= limit:
                    self.pixels[row + x] = color

    def polygon(self, points: Sequence[Point], color: Color) -> None:
        if len(points) < 3:
            return
        min_y = max(0, min(y for _, y in points))
        max_y = min(self.height - 1, max(y for _, y in points))
        for y in range(min_y, max_y + 1):
            intersections: List[float] = []
            for (x1, y1), (x2, y2) in zip(points, points[1:] + points[:1]):
                if y1 == y2:
                    continue
                if (y >= min(y1, y2)) and (y < max(y1, y2)):
                    t = (y - y1) / (y2 - y1)
                    intersections.append(x1 + t * (x2 - x1))
            intersections.sort()
            for a, b in zip(intersections[0::2], intersections[1::2]):
                x0 = max(0, int(round(a)))
                x1 = min(self.width - 1, int(round(b)))
                row = y * self.width
                for x in range(x0, x1 + 1):
                    self.pixels[row + x] = color

    def line(self, x0: int, y0: int, x1: int, y1: int, radius: int, color: Color) -> None:
        dx = x1 - x0
        dy = y1 - y0
        steps = max(abs(dx), abs(dy), 1)
        for i in range(steps + 1):
            t = i / steps
            x = round(x0 + dx * t)
            y = round(y0 + dy * t)
            self.ellipse(x, y, radius, radius, color)

    def downsample(self) -> bytes:
        out = bytearray(SIZE * SIZE * 4)
        area = SCALE * SCALE
        for y in range(SIZE):
            for x in range(SIZE):
                acc = [0, 0, 0, 0]
                for sy in range(SCALE):
                    for sx in range(SCALE):
                        px = self.pixels[(y * SCALE + sy) * self.width + (x * SCALE + sx)]
                        for i in range(4):
                            acc[i] += px[i]
                idx = (y * SIZE + x) * 4
                out[idx : idx + 4] = bytes(round(v / area) for v in acc)
        return bytes(out)


def s(v: int) -> int:
    return v * SCALE


def inset(points: Iterable[Tuple[int, int]]) -> List[Point]:
    return [(s(x), s(y)) for x, y in points]


def colors(side: str) -> Tuple[Color, Color, Color]:
    if side == "w":
        return (238, 238, 238, 255), (28, 28, 28, 255), (170, 170, 170, 255)
    return (28, 28, 28, 255), (238, 238, 238, 255), (96, 96, 96, 255)


def base(c: Canvas, fill: Color, stroke: Color) -> None:
    c.rect(s(63) - OUTLINE, s(204) - OUTLINE, s(193) + OUTLINE, s(226) + OUTLINE, stroke)
    c.rect(s(74) - OUTLINE, s(182) - OUTLINE, s(182) + OUTLINE, s(205) + OUTLINE, stroke)
    c.rect(s(63), s(204), s(193), s(226), fill)
    c.rect(s(74), s(182), s(182), s(205), fill)


def draw_king(c: Canvas, fill: Color, stroke: Color, accent: Color) -> None:
    base(c, fill, stroke)
    c.polygon(inset([(96, 181), (160, 181), (149, 74), (107, 74)]), stroke)
    c.polygon(inset([(104, 181), (152, 181), (143, 82), (113, 82)]), fill)
    c.ellipse(s(128), s(68), s(28) + OUTLINE, s(24) + OUTLINE, stroke)
    c.ellipse(s(128), s(68), s(28), s(24), fill)
    c.rect(s(123) - OUTLINE, s(22) - OUTLINE, s(133) + OUTLINE, s(73), stroke)
    c.rect(s(103) - OUTLINE, s(41) - OUTLINE, s(153) + OUTLINE, s(51) + OUTLINE, stroke)
    c.rect(s(123), s(22), s(133), s(73), fill)
    c.rect(s(103), s(41), s(153), s(51), fill)
    c.line(s(102), s(159), s(154), s(159), s(3), accent)


def draw_queen(c: Canvas, fill: Color, stroke: Color, accent: Color) -> None:
    base(c, fill, stroke)
    crown = [(76, 93), (96, 156), (160, 156), (180, 93), (147, 126), (128, 78), (109, 126)]
    c.polygon(inset(crown), stroke)
    inner = [(88, 102), (103, 146), (153, 146), (168, 102), (144, 132), (128, 96), (112, 132)]
    c.polygon(inset(inner), fill)
    for x, y in [(76, 89), (128, 76), (180, 89), (109, 123), (147, 123)]:
        c.ellipse(s(x), s(y), s(12) + OUTLINE, s(12) + OUTLINE, stroke)
        c.ellipse(s(x), s(y), s(12), s(12), fill)
    c.rect(s(91) - OUTLINE, s(157) - OUTLINE, s(165) + OUTLINE, s(181) + OUTLINE, stroke)
    c.rect(s(91), s(157), s(165), s(181), fill)
    c.line(s(100), s(166), s(156), s(166), s(3), accent)


def draw_rook(c: Canvas, fill: Color, stroke: Color, accent: Color) -> None:
    base(c, fill, stroke)
    c.rect(s(82) - OUTLINE, s(69) - OUTLINE, s(174) + OUTLINE, s(181) + OUTLINE, stroke)
    c.rect(s(82), s(69), s(174), s(181), fill)
    for x in [84, 119, 154]:
        c.rect(s(x) - OUTLINE, s(39) - OUTLINE, s(x + 18) + OUTLINE, s(76) + OUTLINE, stroke)
        c.rect(s(x), s(39), s(x + 18), s(76), fill)
    c.rect(s(79) - OUTLINE, s(76) - OUTLINE, s(177) + OUTLINE, s(96) + OUTLINE, stroke)
    c.rect(s(79), s(76), s(177), s(96), fill)
    c.line(s(96), s(121), s(160), s(121), s(3), accent)
    c.line(s(96), s(150), s(160), s(150), s(3), accent)


def draw_bishop(c: Canvas, fill: Color, stroke: Color, accent: Color) -> None:
    base(c, fill, stroke)
    c.ellipse(s(128), s(113), s(45) + OUTLINE, s(63) + OUTLINE, stroke)
    c.ellipse(s(128), s(113), s(45), s(63), fill)
    c.ellipse(s(128), s(52), s(19) + OUTLINE, s(20) + OUTLINE, stroke)
    c.ellipse(s(128), s(52), s(19), s(20), fill)
    c.rect(s(107) - OUTLINE, s(157) - OUTLINE, s(149) + OUTLINE, s(184) + OUTLINE, stroke)
    c.rect(s(107), s(157), s(149), s(184), fill)
    c.line(s(149), s(77), s(109), s(142), s(5), stroke)
    c.line(s(148), s(80), s(112), s(139), s(2), fill)
    c.line(s(116), s(161), s(140), s(161), s(3), accent)


def draw_knight(c: Canvas, fill: Color, stroke: Color, accent: Color) -> None:
    base(c, fill, stroke)
    outline = [(91, 181), (99, 139), (82, 113), (94, 84), (128, 47), (166, 71), (150, 92), (171, 121), (151, 151), (165, 181)]
    inner = [(103, 174), (110, 138), (95, 113), (104, 91), (130, 61), (153, 75), (137, 93), (157, 122), (139, 149), (151, 174)]
    c.polygon(inset(outline), stroke)
    c.polygon(inset(inner), fill)
    c.ellipse(s(132), s(84), s(5), s(5), stroke)
    c.line(s(103), s(108), s(131), s(118), s(4), accent)
    c.line(s(112), s(137), s(144), s(143), s(3), accent)


def draw_pawn(c: Canvas, fill: Color, stroke: Color, accent: Color) -> None:
    base(c, fill, stroke)
    c.ellipse(s(128), s(83), s(28) + OUTLINE, s(28) + OUTLINE, stroke)
    c.ellipse(s(128), s(83), s(28), s(28), fill)
    c.polygon(inset([(94, 181), (162, 181), (148, 112), (108, 112)]), stroke)
    c.polygon(inset([(104, 181), (152, 181), (141, 120), (115, 120)]), fill)
    c.line(s(109), s(151), s(147), s(151), s(3), accent)


DRAWERS = {
    "k": draw_king,
    "q": draw_queen,
    "r": draw_rook,
    "b": draw_bishop,
    "n": draw_knight,
    "p": draw_pawn,
}


def generate(output_dir: Path) -> None:
    output_dir.mkdir(parents=True, exist_ok=True)
    for side in ("w", "b"):
        fill, stroke, accent = colors(side)
        for letter, _name in PIECES:
            canvas = Canvas()
            DRAWERS[letter](canvas, fill, stroke, accent)
            write_png(output_dir / f"{side}{letter}.png", SIZE, SIZE, canvas.downsample())


def manifest(output_dir: Path) -> str:
    lines = []
    for path in sorted(output_dir.glob("*.png")):
        lines.append(f"{hashlib.sha256(path.read_bytes()).hexdigest()}  {path.name}")
    return "\n".join(lines) + "\n"


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate original KindleLichess chess piece PNG assets.")
    parser.add_argument("output_dir", type=Path)
    parser.add_argument("--manifest", action="store_true", help="print sha256 manifest after generation")
    args = parser.parse_args()
    generate(args.output_dir)
    if args.manifest:
        print(manifest(args.output_dir), end="")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
