"""Compute the building bounds and solid boxes the building draw uses to skip hidden buildings.

Usage: building_bounds.py <rom.z64> <link map> > src/overlay_gameplay/outside/building_bounds.inc.h

Run it again only if a building model changes. Needs numpy, and takes a few minutes. The ROM is a
built one: its model display lists are F3DEX3's.

For every outdoor building model it writes:
- the bounds of the model and its damaged model, for the off-screen and hidden tests;
- a box inside the undamaged model that nothing can be seen through, from any side. A grid of points
  is tested along lines of sight all around the building: a point is solid if on every one of them an
  opaque triangle facing the viewer, or the ground, comes first. Triangles with a cut-out texture do not count. The box
  is the one with the most solid height times width, standing on the ground.
"""

import re
import struct
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np

GENERAL = "general_gameplay_models"
# (bank, segment, [(model, damaged model), ...]), from each level's buildingTypes.
BANKS = [
    ("greece_models", 9, [
        (0x13680, 0x27288), (0x0ce98, 0x246c0), (0x0f438, 0), (0x11040, 0), (0x0ba30, 0), (0x16180, 0),
        (0x193f8, 0), (0x0ad50, 0), (0x0e0a8, 0), (0x1a488, 0), (0x15348, 0), (0x14658, 0x2c200),
        (0x1c058, 0), (0x16e80, 0), (0x0fb58, 0), (0x12858, 0x295d0), (0x11908, 0x2e7e0), (0x1d408, 0),
        (0x12198, 0x2a1c8), (0x0a220, 0), (0x1b478, 0x286b0), (0x18590, 0), (0x108e0, 0x25ca8)]),
    ("java_models", 10, [
        (0x1f868, 0), (0x16830, 0), (0x25440, 0), (0x21f50, 0x2e918), (0x1bb48, 0), (0x26aa0, 0),
        (0x158a8, 0), (0x13928, 0), (0x27978, 0x31f58), (0x28370, 0x2dc18), (0x24300, 0), (0x28b30, 0x2fbc0),
        (0x29348, 0x2f2b8), (0x12160, 0), (0x01b00, 0), (0x1ec58, 0), (0x1e340, 0), (0x211f8, 0x311e8),
        (0x23278, 0), (0x1ce40, 0), (0x14ad8, 0), (0x19b48, 0), (0x0f338, 0)]),
    ("america_models", 11, [
        (0x24b90, 0), (0x1cbd8, 0x2a4d0), (0x0e4e8, 0), (0x26170, 0), (0x19048, 0x2aed8), (0x17dd0, 0),
        (0x15370, 0x2cae0), (0x0d230, 0), (0x166e0, 0x2d700), (0x20308, 0), (0x1eea8, 0), (0x0b798, 0x2e1f0),
        (0x1b458, 0), (0x09aa0, 0x30db8), (0x14700, 0), (0x23c18, 0x2ef08), (0x1d848, 0), (0x226d8, 0),
        (0x0ab18, 0x2fde8), (0x07f80, 0), (0x109e0, 0), (0x127d0, 0), (0x25450, 0x30550)]),
    ("siberia_models", 12, [
        (0x12598, 0), (0x133b8, 0x2a268), (0x13b88, 0), (0x11588, 0), (0x07b78, 0x26f48), (0x14920, 0),
        (0x15718, 0x2b090), (0x16668, 0), (0x18a10, 0), (0x19ce8, 0x2ca48), (0x1a878, 0), (0x1b070, 0),
        (0x1d898, 0), (0x067f0, 0), (0x0a570, 0), (0x0bd20, 0), (0x08d88, 0), (0x0ce20, 0x29350),
        (0x0de88, 0), (0x0f508, 0), (0x10d70, 0), (0x176d8, 0)]),
    ("comet_models", 13, [
        (0x10eb0, 0x1c5c0), (0x11660, 0), (0x084f8, 0), (0x091c8, 0), (0x12098, 0), (0x0b608, 0),
        (0x0ab08, 0), (0x127e8, 0), (0x0c4b8, 0x1b400), (0x0dc30, 0), (0x13750, 0), (0x0cf28, 0x1bee0),
        (0x09d48, 0x1a400), (0x14548, 0x1d170), (0x0e710, 0), (0x07170, 0), (0x14fa8, 0), (0x15c38, 0),
        (0x05c50, 0)]),
]
AZIMUTHS = 40
ELEVATIONS = range(-32, 73, 7)  # degrees the viewer is above the point
GRID = (22, 26, 22)
TEX_EDGE = 0x3078


class Bank:
    def __init__(self, data):
        self.data = data

    def word(self, offset):
        return struct.unpack_from(">I", self.data, offset)[0]


def read_model(banks, address):
    """Triangles as (points, opaque, double-sided) and every vertex position of a display list."""
    bank = banks[address >> 24]
    offset = address & 0xFFFFFF
    vertices, triangles, buffer = [], [], {}
    opaque, mode = True, 0x600
    while True:
        w0, w1 = bank.word(offset), bank.word(offset + 4)
        offset += 8
        op = w0 >> 24
        if op == 0xDF:
            return triangles, vertices
        if op in (0xDE, 0xDA):
            raise ValueError(f"{address:#x}: a building model with a call or a matrix")
        if op == 0x01:
            count, end = (w0 >> 12) & 0xFF, (w0 & 0xFF) >> 1
            for i in range(count):
                position = struct.unpack_from(">hhh", banks[w1 >> 24].data, (w1 & 0xFFFFFF) + i * 16)
                buffer[end - count + i] = position
                vertices.append(position)
        elif op in (0x05, 0x06):
            for word in (w0,) if op == 0x05 else (w0, w1):
                points = [buffer[((word >> shift) & 0xFF) >> 1] for shift in (16, 8, 0)]
                triangles.append((points, opaque, not mode & 0x400))
        elif op == 0xD9:
            mode = (mode & w0 & 0xFFFFFF) | w1
        elif op == 0xE2 and w0 & 0xFFFF == 0x1C:
            opaque = w1 & 0xFFFF != TEX_EDGE


def solid_box(triangles, vertices):
    points = np.array([t[0] for t in triangles if t[1]], float)
    if not len(points):
        return None
    double_sided = np.array([t[2] for t in triangles if t[1]])
    low, high = np.min(vertices, axis=0).astype(float), np.max(vertices, axis=0).astype(float)
    # The ground under the building stops lines of sight from below.
    corners = [(x, 0.0, z) for x in (low[0], high[0]) for z in (low[2], high[2])]
    points = np.concatenate([points, [corners[:3], corners[1:]]])
    double_sided = np.append(double_sided, [True, True])
    axes = [np.linspace(a + (b - a) * 0.015, b - (b - a) * 0.015, n) for a, b, n in zip(low, high, GRID)]
    axes[1] = np.linspace(min(6.0, high[1] * 0.1), high[1] * 0.985, GRID[1])
    grid = np.stack(np.meshgrid(*axes, indexing="ij"), -1).reshape(-1, 3)
    a, b, c = points[:, 0], points[:, 1], points[:, 2]
    normals = np.cross(b - a, c - a)
    middle = (low + high) / 2
    middle[1] = high[1] * 0.3
    if np.sum(np.einsum("ij,ij->i", normals, (a + b + c) / 3 - middle)[:-2]) < 0:
        normals = -normals  # outwards
    solid = np.ones(len(grid), bool)
    for step, elevation in enumerate(ELEVATIONS):
        for i in range(AZIMUTHS):
            angle = 2 * np.pi * (i + 0.37 + step * 0.29) / AZIMUTHS
            up = np.radians(elevation + 0.7)
            to_eye = np.array([np.cos(up) * np.cos(angle), np.sin(up), np.cos(up) * np.sin(angle)])
            side = np.array([-np.sin(angle), 0, np.cos(angle)])
            top = np.cross(side, to_eye)
            left = np.nonzero(solid)[0]
            if not len(left):
                return None
            facing = normals @ to_eye
            use = (facing > 1e-6) | (double_sided & (np.abs(facing) > 1e-6))
            pu, pv, pd = grid[left] @ side, grid[left] @ top, grid[left] @ to_eye
            covered = np.zeros(len(left), bool)
            for p, q, r in zip(a[use], b[use], c[use]):
                u, v, d = (np.array([x @ axis for x in (p, q, r)]) for axis in (side, top, to_eye))
                area = (u[1] - u[0]) * (v[2] - v[0]) - (u[2] - u[0]) * (v[1] - v[0])
                near = np.nonzero(~covered & (pu >= u.min()) & (pu <= u.max()) & (pv >= v.min()) & (pv <= v.max()))[0]
                if not len(near) or abs(area) < 1e-9:
                    continue
                x, y = pu[near], pv[near]
                s = ((x - u[0]) * (v[2] - v[0]) - (u[2] - u[0]) * (y - v[0])) / area
                t = ((u[1] - u[0]) * (y - v[0]) - (x - u[0]) * (v[1] - v[0])) / area
                hit = (s >= -1e-9) & (t >= -1e-9) & (s + t <= 1 + 1e-9)
                hit &= d[0] + s * (d[1] - d[0]) + t * (d[2] - d[0]) >= pd[near] - 0.01
                covered[near[hit]] = True
            solid[left[~covered]] = False
    solid = solid.reshape(GRID)
    # Solid height of every column, from the ground.
    height = np.where(solid.all(1), GRID[1], np.argmin(solid, axis=1))
    best = (0, None)
    for x0 in range(GRID[0]):
        lowest = np.full(GRID[2], GRID[1])
        for x1 in range(x0, GRID[0]):
            lowest = np.minimum(lowest, height[x1])
            for z0 in range(GRID[2]):
                h = GRID[1]
                for z1 in range(z0, GRID[2]):
                    h = min(h, lowest[z1])
                    if h < 2:
                        break
                    score = axes[1][h - 1] * (axes[0][x1] - axes[0][x0] + axes[2][z1] - axes[2][z0])
                    if score > best[0] and x1 > x0 and z1 > z0:
                        best = (score, (x0, x1, z0, z1, h - 1))
    if best[1] is None:
        return None
    x0, x1, z0, z1, h = best[1]
    return [int(np.ceil(axes[0][x0])), int(axes[0][x1]), int(np.ceil(axes[2][z0])), int(axes[2][z1]), int(axes[1][h])]


def row(task):
    banks, address, damaged = task
    triangles, vertices = read_model(banks, address)
    box = solid_box(triangles, vertices) or [0, 0, 0, 0, 0]
    everything = vertices + (read_model(banks, damaged)[1] if damaged else [])
    low, high = np.min(everything, axis=0), np.max(everything, axis=0)
    return (address, [int(low[0]), int(high[0]), int(low[2]), int(high[2]), int(low[1]), int(high[1])], box)


def load_banks(rom, link_map):
    data = Path(rom).read_bytes()
    starts = {name: int(address, 16) for address, name in
              re.findall(r"(?m)^\s+(0x[0-9a-f]+)\s+_(\w+)SegmentRomStart = __romPos", Path(link_map).read_text())}
    return lambda name: Bank(data[starts[name]:starts[name] + 0x80000])


def main(rom, link_map):
    load = load_banks(rom, link_map)
    tasks = []
    for name, segment, models in BANKS:
        banks = {5: load(GENERAL), segment: load(name)}
        tasks += [(banks, segment << 24 | model, segment << 24 | damaged if damaged else 0) for model, damaged in models]
    with ProcessPoolExecutor() as pool:
        rows = list(pool.map(row, tasks))
    print("/* Generated by tools/building_bounds.py: do not edit. */")
    for address, bounds, box in rows:
        print("\t{ 0x%07X, %s, /* solid */ %s }," % (address, ", ".join(map(str, bounds)), ", ".join(map(str, box))))


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(*sys.argv[1:])
