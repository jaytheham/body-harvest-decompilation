#!/usr/bin/env python3
"""Find out from which directions a vehicle hides its driver, so that DisplayVehicles need not draw him.

Usage: driver_visibility.py <rom.z64> <link map> > src/overlay_gameplay/outside/driver_visibility.inc.h

Run it again only if a vehicle model, a driver's offset or the driver's model changes. Needs numpy, and takes a few
minutes. The ROM is a built one: its model display lists are F3DEX3's.

For every vehicle type with a driver (typeFlags & 0x01000000) that hides him from any side, it writes the directions from
the vehicle to the camera, in 32 sectors, from which the body does. Points all over the side of him that faces the camera have to be behind an
opaque triangle of the body, at each of a range of elevations and distances and at the sectors' edges as well.
"""

import re
import struct
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np

from building_bounds import GENERAL, load_banks

LEVELS = [("greece", 9), ("java", 10), ("america", 11), ("siberia", 12), ("comet", 13)]
DRIVER = 0x050445A0
DRIVER_SCALE = 0x37 / 256
HAS_DRIVER = 0x01000000
SECTORS = 32
STEPS = 3  # directions tested in each sector, with one at each edge
ELEVATIONS = range(-25, 86, 10)
DISTANCES = (200, 450, 1500)
TEX_EDGE = 0x3078
CULL_BACK = 0x400


def read_model(banks, address, mode, found, opaque=True, buffer=None):
    """Append (points, opaque, double-sided) for each triangle of a display list and the ones that it calls."""
    buffer = {} if buffer is None else buffer
    data, offset = banks[address >> 24].data, address & 0xFFFFFF
    while True:
        w0, w1 = struct.unpack_from(">II", data, offset)
        offset += 8
        op = w0 >> 24
        if op == 0xDF:
            return mode, opaque
        if op == 0xDE:
            mode, opaque = read_model(banks, w1, mode, found, opaque, buffer)
            if w0 >> 16 & 0xFF:
                return mode, opaque
        elif op == 0xDA:
            raise ValueError(f"{address:#x}: a vehicle model with a matrix")
        elif op == 0x01:
            count, end = (w0 >> 12) & 0xFF, (w0 & 0xFF) >> 1
            for i in range(count):
                buffer[end - count + i] = struct.unpack_from(">hhh", banks[w1 >> 24].data, (w1 & 0xFFFFFF) + i * 16)
        elif op in (0x05, 0x06, 0x07):
            for word in (w0,) if op == 0x05 else (w0, w1):
                found.append(([buffer[((word >> shift) & 0xFF) >> 1] for shift in (16, 8, 0)], opaque, not mode & CULL_BACK))
        elif op == 0x08:
            raise ValueError(f"{address:#x}: a vehicle model with a triangle snake")
        elif op == 0xD9:
            mode = (mode & w0 & 0xFFFFFF) | w1
        elif op == 0xE2 and w0 & 0xFFFF == 0x1C:
            opaque = w1 & 0xFFFF != TEX_EDGE and not w1 & 0xC00


def surface_points(corners):
    """The corners, edge middles and center of every triangle."""
    a, b, c = corners[:, 0], corners[:, 1], corners[:, 2]
    # A little inside, so that points on a line of sight along an edge do not count as visible.
    middle = (a + b + c) / 3
    points = [middle] + [middle + (p - middle) * 0.96 for p in (a, b, c, (a + b) / 2, (b + c) / 2, (c + a) / 2)]
    return np.stack(points, 1)


def is_hidden(eye, points, normals, body, double_sided):
    facing = np.einsum("ij,ij->i", normals, eye - points[:, 0]) > 0
    rays = points[facing].reshape(-1, 3) - eye
    a, u, v = body[:, 0], body[:, 1] - body[:, 0], body[:, 2] - body[:, 0]
    p = np.cross(rays[:, None], v[None])
    det = np.einsum("ijk,jk->ij", p, u)
    usable = (det > 1e-6) | (double_sided & (det < -1e-6))
    det = np.where(usable, det, 1.0)
    from_a = eye - a
    s = np.einsum("ijk,jk->ij", p, from_a) / det
    q = np.cross(from_a, u)
    t = rays @ q.T / det
    depth = np.einsum("ij,ij->i", v, q)[None] / det
    hits = usable & (s >= -1e-6) & (t >= -1e-6) & (s + t <= 1 + 1e-6) & (depth > 0) & (depth < 1)
    return bool(hits.any(1).all())


def row(task):
    banks, address, offset = task
    found = []
    read_model(banks, address, CULL_BACK, found)
    body = np.array([t[0] for t in found if t[1]], float)
    double_sided = np.array([t[2] for t in found if t[1]])
    found = []
    read_model(banks, DRIVER, CULL_BACK, found)
    driver = np.array([t[0] for t in found], float) * DRIVER_SCALE + np.array(offset) * 2.0
    points = surface_points(driver)
    normals = np.cross(driver[:, 1] - driver[:, 0], driver[:, 2] - driver[:, 0])
    mask = 0
    for sector in range(SECTORS):
        hidden = True
        for step in range(STEPS + 1):
            angle = 2 * np.pi * (sector + step / STEPS) / SECTORS
            for elevation in np.radians(ELEVATIONS):
                direction = np.array([np.cos(elevation) * np.cos(angle), np.sin(elevation), np.cos(elevation) * np.sin(angle)])
                for distance in DISTANCES:
                    hidden = hidden and is_hidden(direction * distance, points, normals, body, double_sided)
        if hidden:
            mask |= 1 << sector
    return mask


def driver_types(source):
    """Yield (type index, model, driver's offset) from a level's vehicle_types.c."""
    index = 0
    for line in source.splitlines():
        if not line.startswith("\t{ 0x"):
            continue
        fields = re.findall(r"-?\w+", line)
        words = [i for i, field in enumerate(fields) if re.fullmatch(r"0x[0-9A-F]{8}", field)]
        if int(fields[words[1]], 16) & HAS_DRIVER:
            # The offset comes after 14 bytes that start at unk50.
            start = words[1] + 15
            yield index, int(fields[0], 16), [int(field) for field in fields[start:start + 3]]
        index += 1


def main(rom, link_map):
    load = load_banks(rom, link_map)
    root = Path(__file__).resolve().parent.parent
    general = load(GENERAL)
    tasks, labels = [], []
    for level, (name, segment) in enumerate(LEVELS, 1):
        banks = {5: general, segment: load(f"{name}_models")}
        for index, model, offset in driver_types((root / f"src/overlay_level/{name}/vehicle_types.c").read_text()):
            tasks.append((banks, model, offset))
            labels.append((model, name, index))
    with ProcessPoolExecutor() as pool:
        masks = list(pool.map(row, tasks))
    print("/* Generated by tools/driver_visibility.py: do not edit. */")
    for (model, name, index), mask in zip(labels, masks):
        if mask:
            print(f"\t{{ 0x{model:08X}, 0x{mask:08X} }}, /* {name}, type {index} */")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    main(*sys.argv[1:])
