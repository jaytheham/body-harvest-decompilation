"""Build and profile independent candidates from the 2× terrain stress fixture."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re
import shutil
import subprocess
import sys

from elftools.elf.elffile import ELFFile


HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
OUTPUT = Path('build/terrain-2x-perf/2026-12-12_2')
ANALYZER = 'tools/ares-cpu-profiler/analyze_profile.py'
SYMBOLS = ('D_80052A8C', 'gameplayMode', 'cpuFramePrepTime', 'gfxTaskLatency',
           'alienInstances', 'terrainDistanceMultiplier', 'performanceInvincible', 'displaySettings')


def run(*args, **kwargs):
    return subprocess.run(args, cwd=ROOT, check=True, text=True, **kwargs)


def build(name):
    patch = HERE / 'patches' / f'{name}.patch'
    if name != 'baseline':
        run('git', 'apply', '--check', '--', patch)
        run('git', 'apply', '--', patch)
    try:
        run('pwsh', '-NoProfile', '-File', 'tools/make.ps1', '-NonMatching')
        for ext in ('z64', 'elf', 'map'):
            shutil.copyfile(ROOT / 'build' / f'bh.us.{ext}', ROOT / OUTPUT / f'{name}.{ext}')
    finally:
        if name != 'baseline':
            run('git', 'apply', '-R', '--', patch)


def measure(name, frames):
    artifact = OUTPUT / name
    image = (ROOT / f'{artifact}.z64').read_bytes()
    with (ROOT / f'{artifact}.elf').open('rb') as handle:
        for segment in ELFFile(handle).iter_segments():
            if segment['p_type'] != 'PT_LOAD' or not segment['p_filesz']:
                continue
            start = segment['p_paddr']
            data = segment.data()
            actual = image[start:start + len(data)]
            if start == 0:
                actual = actual[:16] + data[16:24] + actual[24:]
            if data != actual:
                raise ValueError(f'{name}: ROM and ELF differ at segment {start:#x}')

    link_map = (ROOT / f'{artifact}.map').read_text(encoding='utf-8')
    addresses = []
    for symbol in SYMBOLS:
        match = re.search(rf'^ +(0x[0-9a-f]+) +{symbol}\s*$', link_map, re.MULTILINE)
        if match is None:
            raise ValueError(f'{name}: missing symbol {symbol}')
        addresses.append(match[1])
    addresses.insert(6, '0x80000318')  # IPL3-detected RDRAM size
    bases = run(sys.executable, ANALYZER, f'{artifact}.elf', '--overlay-bases',
                capture_output=True).stdout.split()
    runner = (HERE / 'run.sh').relative_to(ROOT).as_posix()
    with (ROOT / f'{artifact}_runner.log').open('w', encoding='utf-8') as log:
        run('wsl.exe', '-d', 'Ubuntu', '--', 'bash', runner, artifact.as_posix(), str(frames),
            *addresses, *bases, stdout=log, stderr=subprocess.STDOUT)
    run(sys.executable, ANALYZER, f'{artifact}.elf', str(artifact), '--symbol-addrs', 'symbol_addrs.us.txt',
        '--md', f'{artifact}_report.md', '--csv', f'{artifact}_functions.csv', '--top', '55',
        stdout=subprocess.DEVNULL)
    print(f'{name}: profiled {frames} game updates', flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('names', nargs='+')
    parser.add_argument('--reuse-rom', action='store_true')
    parser.add_argument('--build-only', action='store_true')
    parser.add_argument('--jobs', type=int, default=3)
    parser.add_argument('--frames', type=int, default=120)
    args = parser.parse_args()
    (ROOT / OUTPUT).mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor(max_workers=args.jobs) as workers:
        profiles = []
        for name in args.names:
            if not re.fullmatch('[a-z0-9-]+', name):
                parser.error(f'invalid artifact name {name!r}')
            if not args.reuse_rom:
                build(name)
            if not args.build_only:
                profiles.append(workers.submit(measure, name, args.frames))
        for profile in profiles:
            profile.result()


if __name__ == '__main__':
    main()
