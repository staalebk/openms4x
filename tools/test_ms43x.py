"""MS43X layout, C compiler, release comparison and negative tests."""
import os
from pathlib import Path
import unittest

import ms43x as x


class Layout(unittest.TestCase):
    def test_invalid_map(self):
        for text in ('', '1 L', '0 L\n0 C', '0 L\n10 F\n2 C', '0 L\n70000 C', '0 Q'):
            with self.subTest(text=text), self.assertRaises(ValueError):
                x.ranges(text)

    def test_partition(self):
        spans = x.ranges('0 C\n2 L\n5 X\n8 F')
        base = b'ab' + bytes(x.PROGRAM - 2)
        program = x.link(spans, base, {5: b'c', 6: b'de'}, b'123')
        self.assertEqual(program, b'ab123cde' + b'\xff' * (x.PROGRAM - 8))
        self.assertEqual(x.extract(spans, program), b'123')
        for units, local in (({}, b'123'), ({5: b'cdef'}, b'123'),
                             ({5: b'cde', 8: b'x'}, b'123'),
                             ({5: b'cde'}, b'12'), ({5: b'cde'}, b'1234')):
            with self.subTest(units=units, local=local), self.assertRaises(ValueError):
                x.link(spans, base, units, local)

    def test_reject_invalid_input(self):
        for data in (b'', bytes(x.IMAGE), bytes(x.IMAGE - 1)):
            with self.assertRaises(ValueError):
                x.checked('001', 'invalid', data, x.ms43_hashes.sha256(data))

    def test_release(self):
        repo = Path(os.environ.get('MS43X_REPO', x.ROOT.parent / 'MS43X-Custom-Firmware'))
        for v in x.VERSIONS:
            tag = 'MS43X' + v
            with self.subTest(version=v):
                x.build(v, repo)
                x.build(v, None, rebuild=True)
                source = repo / tag / 'firmware'
                names = {p.name for p in source.glob('*.bin')}
                self.assertEqual(names, set(x.json.loads((x.LAYOUT / f'{v}.json').read_text())))
                for name in names:
                    actual = (x.ROOT / 'images' / tag / name).read_bytes()
                    self.assertEqual(actual, (source / name).read_bytes(), name)
                self.check_sources(v, actual)

    def check_sources(self, version, image):
        base = (x.CACHE / 'base.bin').read_bytes()
        units = x.compile_units(version)
        layout = (x.LAYOUT / f'{version}.map').read_text()
        self.assertEqual(x.plan(base, x.CACHE / 'coverage.tsv', units, image), layout)
        spans = x.ranges(layout)
        local = x.extract(spans, image)
        self.assertEqual(len(local), sum(b - a for a, b, k in spans if k == 'L'))
        for addr, code in units.items():
            self.assertEqual(code, image[addr:addr + len(code)], hex(addr))
        # A wrong C byte must be visible in the output, even with the right donor.
        addr = min(units)
        units[addr] = bytes([units[addr][0] ^ 1]) + units[addr][1:]
        bad = x.link(spans, base, units, local)
        self.assertNotEqual(bad[addr], image[addr])
        with self.assertRaises(ValueError):
            x.checked(version, 'bad C', bad + image[x.PROGRAM:], x.ms43_hashes.sha256(image))


if __name__ == '__main__':
    unittest.main()
