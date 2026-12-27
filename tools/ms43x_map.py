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



def reuse(path, coverage, base):
    """Resolve fixed slices of verified C text, never tables or asm placeholders."""
    if not path.exists():
        return {}, {}
    text = bytearray(len(base))
    owners = {}
    with coverage.open() as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            if row['class'] == 'C:list' and row['verified'] == 'yes' and row['lang'] == 'C':
                start = int(row['start'], 16)
                end = start + int(row['size'])
                text[start:end] = b'\1' * (end - start)
                for off in range(start, end, 2):
                    owners[off] = row['object']
    pieces, padding = {}, {}
    prev = 0
    for line in path.read_text().splitlines():
        if not line or line.startswith('#'):
            continue
        dest, src, length, owner = line.split()
        a, n = int(dest, 16), int(length)
        if a < prev or n <= 0 or (a | n) & 1 or a + n > len(base):
            raise ValueError('invalid C layout: ' + line)
        prev = a + n
        if src == 'erase':
            padding[a] = n
            continue
        s = int(src, 16)
        if owners.get(s) != owner or text[s:s+n] != b'\1' * n:
            raise ValueError('source outside verified C: ' + line)
        pieces[a] = base[s:s+n]
    return pieces, padding

def plan(base, coverage, units, release, reuse_map=None):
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
    pieces, padding = reuse_map or ({}, {})
    for a, n in padding.items():
        if source[a:a+n] != b'L' * n or release[a:a+n] != b'\xff' * n:
            raise ValueError(f'invalid padding at {a:05X}')
        source[a:a+n] = b'F' * n
    for a, data in pieces.items():
        n = len(data)
        if source[a:a+n] != b'L' * n or release[a:a+n] != data:
            raise ValueError(f'relocated stock C mismatch at {a:05X}')
        source[a:a+n] = b'R' * n
    for start, code in units.items():
        end = start + len(code)
        if release[start:end] != code or source[start:end].strip(b'LC'):
            raise ValueError(f'MS43X C mismatch at {start:05X}')
        source[start:end] = b'X' * len(code)
    for run in re.finditer(b'\xff{16,}', release[:len(base)]):
        a, b = run.span()
        source[a:b] = source[a:b].replace(b'L', b'F')
    lines = ['# Start (hex), source up to next start: C stock C, X custom C, F erased, L local']
    if pieces:
        lines[0] += ', R reused C text'
    pos = 0
    for kind, group in groupby(source):
        lines.append(f'{pos:05X} {chr(kind)}')
        pos += sum(1 for _ in group)
    return '\n'.join(lines) + '\n'
