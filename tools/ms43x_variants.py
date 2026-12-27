"""Compile complete MS43X variants in the stock source tree."""
import csv
import os
from pathlib import Path
import struct
import subprocess

import ccunits
from ms43x_base import CACHE, ROOT, stub_workspace


def layout(version):
    """Map canonical 430069 identities to MS43X entry points."""
    functions, bindings = {}, {}
    for group in ('common', version):
        path = ROOT / 'link/ms43x' / (group + '.variants')
        if not path.exists():
            continue
        for line in path.read_text().splitlines():
            line = line.partition('#')[0].strip()
            if not line:
                continue
            src, dest, owner = line.split()
            name = 'f_' + src
            if name in bindings:
                raise ValueError('duplicate variant ' + name)
            bindings[name] = int(dest, 16)
            if owner != '-':
                functions[name] = owner
    return functions, bindings


def stock_units(version, match):
    functions, bindings = layout(version)
    tables = {}
    with (CACHE / 'coverage.tsv').open() as stream:
        for row in csv.DictReader(stream, delimiter='\t'):
            name = row['object']
            if row['class'] == 'table_from_source' and name.startswith('swtab_f_'):
                # MS43X drops the full-load switch and reuses the stock
                # load model's switch table for the VE table offsets.
                if name in ('swtab_f_3D3AA_0', 'swtab_f_3B5DA_0'):
                    continue
                if name[6:].rsplit('_', 1)[0] in functions:
                    bindings[name] = int(row['start'], 16)
                    tables[name] = int(row['size'])

    args = []
    if match:
        args.append('--abi=ms43x')
        for group in ('common', version):
            args.extend(['--match-plan', ROOT / f'link/ms43x/{group}.ccplan'])
    for name, address in bindings.items():
        args.extend(['--bind-address', f'{name}:{address:X}'])
    with stub_workspace() as work:
        flags = ccunits.write_target_flags()
        try:
            proc = subprocess.run(
                [ccunits.CC, '--file-flags', flags, *args, '--variant-units',
                 version, 'src/ms43', *sorted(set(functions.values()))],
                cwd=work, env=dict(os.environ, SW_VERSION='430069'),
                check=True, text=True, stdout=subprocess.PIPE)
        finally:
            Path(flags).unlink()

    words = {name: [] for name in tables}
    for unit in ccunits.parse_units(proc.stdout):
        name = unit['name']
        if name not in functions:
            continue
        if (unit['status'] != 'OK' or unit['off'] != bindings[name] or
                Path(unit['file']).name != functions.pop(name)):
            raise ValueError('invalid C variant ' + name)
        yield unit['off'], unit['code']
        for table, idx, label, word in unit['tabs']:
            if table not in words or idx != len(words[table]):
                raise ValueError('unexpected switch table ' + table)
            words[table].append(word)
    if functions:
        raise ValueError(f'missing C variants: {sorted(functions)}')
    for name, entries in words.items():
        if len(entries) * 2 != tables[name]:
            raise ValueError('switch table size changed: ' + name)
        yield bindings[name], struct.pack(f'<{len(entries)}H', *entries)


def add_stock_units(version, units, match):
    for addr, code in stock_units(version, match):
        if not code or addr in units:
            raise ValueError(f'duplicate or empty C unit at {addr:05X}')
        units[addr] = code
