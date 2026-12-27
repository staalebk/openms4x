#!/usr/bin/env python3
"""Rebuild the MS43X releases from fixed C ranges and local, unported sections."""
import argparse
from collections import Counter
import csv
import json
from pathlib import Path

from ms43_build import write_atomic
import ms43_hashes
from ms43x_base import CACHE, ROOT
from ms43x_cc import compile_units
from ms43x_map import plan, reuse

PROGRAM = 0x70000
IMAGE = 0x80000
LAYOUT = ROOT / 'link/ms43x'
VERSIONS = ('001', '002')


def ranges(text):
    starts = []
    for line in text.splitlines():
        if not line or line.startswith('#'):
            continue
        address, kind = line.split()
        start = int(address, 16)
        if kind not in ('C', 'X', 'F', 'L', 'R') or not 0 <= start < PROGRAM:
            raise ValueError('invalid range: ' + line)
        if starts and start <= starts[-1][0]:
            raise ValueError('out of order: ' + line)
        starts.append((start, kind))
    if not starts or starts[0][0] != 0:
        raise ValueError('layout must start at zero')
    return [(start, end, kind) for (start, kind), (end, _) in
            zip(starts, starts[1:] + [(PROGRAM, None)])]


def checked(version, name, data, expected):
    tag = ('43X' + version).encode()
    if len(data) != IMAGE or data[0x6ffba:0x6ffc0] != tag or data[0x70008:0x7000e] != tag:
        raise ValueError(f'{name}: expected a 512 KiB MS43X{version} release')
    if ms43_hashes.sha256(data) != expected:
        raise ValueError(f'{name}: contents differ from the supported release')
    return data


def extract(spans, image):
    return b''.join(image[a:b] for a, b, kind in spans if kind == 'L')


def link(spans, base, units, local, reused=None):
    # Start empty. Each byte has one producer. Never copy a failing C unit
    # from the release or fall back to a donor image.
    out = bytearray()
    pos = 0
    stock = dict(reused or {})
    pending = dict(units)
    for start, end, kind in spans:
        if len(out) != start:
            raise ValueError(f'non-contiguous layout at {start:05X}')
        if kind == 'C':
            out.extend(base[start:end])
        elif kind == 'F':
            out.extend(b'\xff' * (end - start))
        elif kind == 'L':
            length = end - start
            out.extend(local[pos:pos + length])
            pos += length
        elif kind in ('R', 'X'):
            blocks = pending if kind == 'X' else stock
            while len(out) < end:
                code = blocks.pop(len(out), None)
                if not code:
                    raise ValueError(f'missing {kind} unit at {len(out):05X}')
                out.extend(code)
        if len(out) != end:
            raise ValueError(f'wrong section length at {start:05X}')
    if pos != len(local) or pending or stock or len(out) != PROGRAM:
        raise ValueError('unused local bytes, misplaced C units or incomplete program')
    return bytes(out)


def coverage(spans, path):
    # Per-function work list, distinguishing partial C reuse from a whole match.
    lines = ['offset\tbytes\tstock_C_bytes\tcustom_C_bytes\tobject\tsource']
    totals = Counter()
    with path.open() as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            if row['class'] not in ('C:list', 'C:ramcode', 'C:outside_list'):
                continue
            start = int(row['start'], 16)
            size = int(row['size'])
            count = Counter()
            for a, b, kind in spans:
                if a >= start + size:
                    break
                if b > start:
                    count['C' if kind == 'R' else kind] += min(b, start + size) - max(a, start)
            if count['C'] == size:
                totals['whole'] += 1
                continue
            totals['partial' if count['C'] else 'replaced'] += 1
            lines.append(f"{start:05X}\t{size}\t{count['C']}\t{count['X']}\t"
                         f"{row['object']}\t{row['source']}")
    print('MS430069 C functions:', dict(totals))
    return ('\n'.join(lines) + '\n').encode()


def local_inventory(spans, path):
    """Show which local slices overlap each stock object, including old gaps."""
    with path.open() as stream:
        rows = list(csv.DictReader(stream, delimiter='\t'))
    lines = ['offset\tbytes\tlocal_offset\tstock_class\tstock_object\tstock_source']
    pos = 0
    for a, b, kind in spans:
        if kind != 'L':
            continue
        for row in rows:
            start = int(row['start'], 16)
            if start >= b:
                break
            left = max(a, start)
            length = min(b, start + int(row['size'])) - left
            if length > 0:
                lines.append(f"{left:05X}\t{length}\t{pos:05X}\t{row['class']}\t"
                             f"{row['object']}\t{row['source']}")
                pos += length
    if pos != sum(b - a for a, b, k in spans if k == 'L'):
        raise ValueError('incomplete local inventory')
    return ('\n'.join(lines) + '\n').encode()


def build(version, repo, rebuild=False, review_map=False, development=False):
    tag = 'MS43X' + version
    base = (CACHE / 'base.bin').read_bytes()
    if ms43_hashes.sha256(base) != ms43_hashes.of(430069)['ci_source_code']:
        raise ValueError('bad C baseline, rerun make ms43x-base')
    if development:
        from ms43x_dev import development_units, place_bodies, checksums
        slots = (LAYOUT / f'{version}.slots').read_text().splitlines()
        limits = {int(a, 16): int(n) for a, n in (s.split() for s in slots if s and not s.startswith('#'))}
        units, bodies, redirects = development_units(version, limits)
    else:
        units = compile_units(version)
    moves = reuse(LAYOUT / f'{version}.reuse', CACHE / 'coverage.tsv', base)
    catalog = json.loads((LAYOUT / f'{version}.json').read_text())
    cache = CACHE / tag
    output = ROOT / 'images' / (tag + '-dev' if development else tag)
    cache.mkdir(parents=True, exist_ok=True)
    refs = {}
    if not rebuild:
        for name, expected in catalog.items():
            file = repo / tag / 'firmware' / name
            refs[name] = checked(version, name, file.read_bytes(), expected)
        sample = next(iter(refs.values()))
        if any(b[:PROGRAM] != sample[:PROGRAM] for b in refs.values()):
            raise ValueError('release variants do not share a program')
    if review_map:
        proposed = plan(base, CACHE / 'coverage.tsv', units, sample, moves)
        (cache / 'proposed.map').write_text(proposed)
        print('Review', cache / 'proposed.map')
        return
    spans = ranges((LAYOUT / f'{version}.map').read_text())
    local_path = cache / 'unported.bin'
    local = local_path.read_bytes() if rebuild else extract(spans, sample)
    program = link(spans, base, units, local, moves[0])
    if development:
        program = place_bodies(program, spans, bodies)
    elif not rebuild and program != sample[:PROGRAM]:
        off = next(i for i, (a, b) in enumerate(zip(program, sample)) if a != b)
        raise ValueError(f'{tag}: first program difference at 0x{off:05X}')
    results = {}
    for name, expected in catalog.items():
        cal = (cache / name).read_bytes() if rebuild else refs[name][PROGRAM:]
        if development:
            results[name] = checksums(program + cal)
            continue
        results[name] = checked(version, name, program + cal, expected)
        if not rebuild and results[name] != refs[name]:
            raise ValueError(f'{name}: byte comparison failed')
    # Publish only after every variant has passed.
    output.mkdir(parents=True, exist_ok=True)
    if development:
        rows = ['entry\taddress\tbytes']
        rows += [f'{start:05X}\t{dest:05X}\t{len(bodies[dest])}' for start, dest in redirects.items()]
        write_atomic(str(output / 'relocations.tsv'), ('\n'.join(rows) + '\n').encode())
        for name, data in results.items():
            write_atomic(str(output / (Path(name).stem + '-dev.bin')), data)
        print(f'{tag}: {len(results)} development images in {output}, {len(bodies)} relocated functions')
        return
    if not rebuild:
        write_atomic(str(local_path), local)
        for name, data in results.items():
            write_atomic(str(cache / name), data[PROGRAM:])
    write_atomic(str(output / 'remaining.tsv'), coverage(spans, CACHE / 'coverage.tsv'))
    write_atomic(str(output / 'local.tsv'), local_inventory(spans, CACHE / 'coverage.tsv'))
    for name, data in results.items():
        write_atomic(str(output / name), data)
    counts = Counter()
    for a, b, kind in spans:
        counts[kind] += b - a
    print(f"{tag}: {counts['C'] + counts['R']} stock C, {counts['X']} custom C, {counts['F']} erased, "
          f"{counts['L']} local program bytes, plus {IMAGE - PROGRAM} per calibration")
    print(f'{len(results)} verified images in {output}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('version', choices=VERSIONS)
    parser.add_argument('--repo', type=Path, default=ROOT.parent / 'MS43X-Custom-Firmware')
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--dev', action='store_true', help='build separately without release scheduling')
    mode.add_argument('--rebuild', action='store_true', help='use previously extracted sections')
    mode.add_argument('--review-map', action='store_true', help='propose a layout without installing it')
    args = parser.parse_args()
    try:
        build(args.version, args.repo, args.rebuild, args.review_map, args.dev)
    except (OSError, ValueError, RuntimeError) as exc:
        parser.error(str(exc))
