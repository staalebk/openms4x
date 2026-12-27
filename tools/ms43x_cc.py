"""Ask c166cc for complete target objects. Layout and validation only."""
from pathlib import Path
from ms43x_variants import add_stock_units
import subprocess
import sys

import ccunits

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'third-party/therudywolf-MS4X/tools'))
import c166
import ms43x_blocks


def complete_units(version, match=True, extra=()):
    path = ROOT / 'src/ms43x'
    flags = ['--abi=ms43x', '--bind-headers', path / 'shared']
    if match:
        for plan in ('common', version):
            flags.extend(['--match-plan', ROOT / f'link/ms43x/{plan}.ccplan'])
    for directory in ('common', version):
        cc = subprocess.run([ccunits.CC, *flags, *extra, '--units', path / directory],
                            cwd=ROOT, check=True, stdout=subprocess.PIPE, text=True)
        for unit in ccunits.parse_units(cc.stdout):
            if unit['status'] != 'OK' or unit['lang'] != 'C':
                raise ValueError(f"{unit['file']}: {unit['status']} {unit['err']}")
            yield unit


def compile_units(version, match=True):
    result = {}
    for unit in complete_units(version, match):
        addr = unit['off']
        if addr in result or not unit['code']:
            raise ValueError(f'duplicate or empty C unit at {addr:05X}')
        result[addr] = unit['code']
    add_stock_units(version, result, match)
    ms43x_blocks.compile_blocks(version, result, match)
    return result
