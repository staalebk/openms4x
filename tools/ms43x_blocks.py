"""Type-check fixed entries and pass the preprocessed C to c166cc."""
from pathlib import Path
import subprocess

import ccunits

ROOT = Path(__file__).resolve().parents[1] / 'src/ms43x/blocks'


def compile_file(path, match=True):
    args = ['cc', '-std=c11', '-Wall', '-Werror', '-nostdinc']
    subprocess.run(args + ['-fsyntax-only', path], check=True)
    body = subprocess.check_output(args + ['-E', '-P', '-DMS43X_LOWER', path])
    flags = ['--match-registers'] if match else []
    result = subprocess.run([ccunits.CC, *flags, '--blocks'], input=body, capture_output=True)
    if result.returncode:
        raise ValueError(f'{path}: {result.stderr.decode().strip()}')
    for line in result.stdout.decode().splitlines():
        addr, code = line.split()
        yield int(addr, 16), bytes.fromhex(code)


def compile_blocks(version, result, match=True):
    for directory in ('common', version):
        for path in sorted((ROOT / directory).glob('*.c')):
            for addr, data in compile_file(path, match):
                if addr in result:
                    raise ValueError(f'duplicate entry at {addr:05X}')
                result[addr] = data
