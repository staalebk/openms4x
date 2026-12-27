"""Identify reusable MS430069 C text. Used for porting, never to repair a build."""
import csv
from itertools import groupby
import re

from ms43x_cc import c166


def matching_spans(base, release, start, end):
    """Whole C functions, or substantial runs of unchanged complete instructions."""
    if base[start:end] == release[start:end]:
        yield start, end
        return
    pos = first = start
    while pos < end:
        insn = c166.decode(base, pos)
        next_pos = pos + insn.size
        if not insn.ok or next_pos > end or base[pos:next_pos] != release[pos:next_pos]:
            if pos - first >= 24:
                yield first, pos
            first = next_pos
        pos = next_pos
    if end - first >= 24:
        yield first, end


def plan(base, coverage, units, release):
    """Produce an exhaustive partition. No code or calibration bytes in the map."""
    source = bytearray(b'L' * len(base))
    with coverage.open() as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            if row['class'] not in ('C:list', 'C:ramcode', 'C:outside_list'):
                continue
            if row['verified'] != 'yes' or row['lang'] != 'C':
                raise ValueError('unverified C unit: ' + row['object'])
            start = int(row['start'], 16)
            end = start + int(row['size'])
            for a, b in matching_spans(base, release, start, end):
                source[a:b] = b'C' * (b - a)
    for start, code in units.items():
        end = start + len(code)
        if release[start:end] != code:
            raise ValueError(f'MS43X C mismatch at {start:05X}')
        source[start:end] = b'X' * len(code)
    for run in re.finditer(b'\xff{16,}', release[:len(base)]):
        a, b = run.span()
        source[a:b] = source[a:b].replace(b'L', b'F')
    lines = ['# Start (hex), source up to next start: C stock C, X custom C, F erased, L local']
    pos = 0
    for kind, group in groupby(source):
        lines.append(f'{pos:05X} {chr(kind)}')
        pos += sum(1 for _ in group)
    return '\n'.join(lines) + '\n'
