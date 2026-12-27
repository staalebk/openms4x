"""Build the verified MS430069 C layout without modifying a developer's stock extraction."""
from contextlib import contextmanager
from pathlib import Path
import os
import shutil
import subprocess
import sys
import tempfile

from ms43_build import write_atomic
import ms43_hashes

ROOT = Path(__file__).resolve().parents[1]
CACHE = ROOT / '.cache/ms43x'


@contextmanager
def stub_workspace():
    CACHE.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=CACHE) as td:
        work = Path(td)
        # The stock linker needs sizes and labels for its assembly-only units.
        # Generate placeholders in isolation. Only C text is used by MS43X.
        for directory in ('tools', 'link', 'src/ms43', 'cal/layout'):
            shutil.copytree(ROOT / directory, work / directory, ignore=shutil.ignore_patterns(
                '__pycache__', 'snap*', 'out', 'reports', 'cache', 'import',
                'data', 'asm', 'generated', '*.bin', '*.pkl'))
        for path in ('src/c166cc/c166cc', 'third-party/therudywolf-MS4X/tools/c166.py'):
            target = work / path
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(ROOT / path, target)
        env = dict(os.environ, SW_VERSION='430069', MS43_DATA='0')
        subprocess.run([sys.executable, 'tools/ms43_ci_stubs.py'], cwd=work, env=env,
                       check=True, stdout=subprocess.DEVNULL)
        yield work


def prepare():
    with stub_workspace() as work:
        env = dict(os.environ, SW_VERSION='430069', MS43_DATA='0')
        subprocess.run([sys.executable, 'tools/ms43_link.py', 'link', '--no-images'],
                       cwd=work, env=env, check=True)
        code = (work / 'link/out/ms430069_code.bin').read_bytes()
        if ms43_hashes.sha256(code) != ms43_hashes.of(430069)['ci_source_code']:
            raise ValueError('MS430069 C baseline differs from the verified source build')
        write_atomic(str(CACHE / 'coverage.tsv'), (work / 'link/reports/coverage.tsv').read_bytes())
        write_atomic(str(CACHE / 'base.bin'), code)


if __name__ == '__main__':
    prepare()
