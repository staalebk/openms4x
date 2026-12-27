"""MS43X layout, C compiler, release comparison and negative tests."""
import csv
import json
import os
from pathlib import Path
import tempfile
import unittest

import ms43x as x
import ms43x_blocks as blocks
from ms43x_cc import c166


class Layout(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        # The original tree is immutable during this suite. Compile each
        # configuration once while still exercising layout on every build.
        from functools import lru_cache
        from unittest.mock import patch
        import ms43x_variants as variants
        compile_stock = variants.stock_units

        @lru_cache(maxsize=4)
        def cached(version, match):
            return tuple(compile_stock(version, match))

        mocked = patch.object(variants, 'stock_units', cached)
        mocked.start()
        cls.addClassCleanup(mocked.stop)

    def test_calibration_descriptors(self):
        import re
        import struct
        import xml.etree.ElementTree as ET
        repo = Path(os.environ.get('MS43X_REPO', x.ROOT.parent / 'MS43X-Custom-Firmware'))
        for version in x.VERSIONS:
            tag = 'MS43X' + version
            path = repo / tag / 'definitions' / f'Siemens_MS43_{tag}_512K.xdf'
            xdf = ET.parse(path)
            base = int(xdf.find('XDFHEADER/BASEOFFSET').get('offset'), 0)
            tables = {t.findtext('title'): t.find("XDFAXIS[@id='z']/EMBEDDEDDATA")
                      for t in xdf.findall('XDFTABLE')}
            for group in ('shared', version):
                header = x.ROOT / 'src/ms43x' / group / 'cal.h'
                entries = re.findall(r'^#define (\w+) +\((0x[0-9A-F]+)UL\)$',
                                     header.read_text(), re.MULTILINE)
                self.assertTrue(entries, header)
                for name, ptr in entries:
                    with self.subTest(version=version, symbol=name):
                        data = tables[name]
                        expected = base + int(data.get('mmedaddress'), 0)
                        # The XDF starts at the first breakpoint. C starts at the count.
                        if name.startswith('ldp'):
                            expected -= int(data.get('mmedelementsizebits')) // 8
                        page, offset = divmod(int(ptr, 0), 0x10000)
                        self.assertLess(offset, 0x4000)
                        self.assertEqual(page * 0x4000 + offset, expected)

            # The speed-density code selects adjacent tables through a near vector.
            for image in (repo / tag / 'firmware').glob('*.bin'):
                offsets = struct.unpack_from('<8H', image.read_bytes(), 0x6CCE4)
                for i, offset in enumerate(offsets, 1):
                    data = tables[f'ip_map_ve_{i}__map__n']
                    self.assertEqual(0x1F * 0x4000 + offset,
                                     base + int(data.get('mmedaddress'), 0), image.name)

    def test_shared_header_bindings(self):
        import ccunits
        import subprocess
        with tempfile.TemporaryDirectory() as tmp:
            headers = Path(tmp) / 'shared'
            source = Path(tmp) / 'units'
            source.mkdir()
            cmd = [ccunits.CC, '--bind-headers', headers, '--binds', source]

            def bindings():
                return subprocess.run(cmd, capture_output=True, text=True)

            self.assertIn('cannot read binding headers', bindings().stderr)
            headers.mkdir()
            (headers / 'api.h').write_text('extern void example(void); /* 430069: 0x16D8A */\n')
            (headers / 'skip.c').write_text('void other(void) /* 430069: 0x16B94 */ {}\n')
            result = bindings()
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertEqual(result.stdout.splitlines(), ['example f_16D8A'])
            (source / 'local.h').write_text('extern void example(void); /* 430069: 0x16B94 */\n')
            conflict = bindings()
            self.assertNotEqual(conflict.returncode, 0)
            self.assertIn('BindError: example bound to', conflict.stderr)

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

    def test_reuse_instruction_boundaries(self):
        data = b''.join(c166.assemble(['mov r4, [0xE0E4]', 'rets'], 0).values())
        with tempfile.TemporaryDirectory() as tmp:
            coverage = Path(tmp) / 'stock.tsv'
            coverage.write_text('start\tsize\tclass\tobject\tlang\tverified\n'
                                '0\t6\tC:list\tread_rpm\tC\tyes\n')
            layout = Path(tmp) / 'reuse'
            layout.write_text('0 0 4 read_rpm\n')
            self.assertEqual(x.reuse(layout, coverage, data), ({0: data[:4]}, {}))
            for line in ('0 0 2 read_rpm', '0 2 2 read_rpm', '0 0 4 other', '0 4 4 read_rpm'):
                layout.write_text(line)
                with self.subTest(line=line), self.assertRaises(ValueError):
                    x.reuse(layout, coverage, data)

    def test_block_edits(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'block.c'

            def compile_one(statement):
                path.write_text(f'#include "{blocks.ROOT / "abi.h"}"\n'
                                'BLOCK(0x10000, example)\n{\n' + statement + '\n}\n')
                return dict(blocks.compile_file(path))[0x10000]

            self.assertEqual(compile_one('r4 = 1; r5 = 2;'), compile_one('r4 = 1;\nr5 = 2;'))
            self.assertNotEqual(compile_one('r4 = 1;'), compile_one('r4 = 2;'))
            self.assertNotEqual(compile_one('r4 = MEM16(0xE0E4);'),
                                compile_one('r4 = MEM16(0xE0E6);'))
            with self.assertRaises(ValueError):
                compile_one('r4 = 1;\nif (!r5) return resume(0x10010);')

    def test_reject_invalid_input(self):
        for data in (b'', bytes(x.IMAGE), bytes(x.IMAGE - 1)):
            with self.assertRaises(ValueError):
                x.checked('001', 'invalid', data, x.ms43_hashes.sha256(data))

    def logger_trace(self, code):
        # Number each temporary by the instruction that defines it. This
        # preserves bit sources and data dependencies across register choices.
        import re
        definitions = {}
        trace = []
        pos = 0
        while pos < len(code):
            ins = c166.decode(code, pos)
            self.assertTrue(ins.ok)
            line = ins.text()
            load = re.match(r'mov(?:b|bz)? rl?(\d+), (?:#|\[)', line)
            if load:
                definitions[load[1]] = pos
            trace.append(re.sub(r'\b(rl?)(\d+)\b',
                                lambda m: f'{m[1]}@{definitions[m[2]]}', line))
            pos += ins.size
        self.assertEqual(trace[-1], 'rets')
        return trace

    def test_without_matching_hints(self):
        # A developer may delete the plans entirely.
        from unittest.mock import patch
        import shutil
        import ms43x_cc as cc
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / 'src/ms43x'
            shutil.copytree(x.ROOT / 'src/ms43x', src)
            for v in x.VERSIONS:
                normal = x.compile_units(v, match=False)
                entry = 0x4467E if v == '001' else 0x44686
                self.assertEqual(len(normal[entry]), 610 if v == '001' else 630)
                release = x.compile_units(v)[entry]
                self.assertEqual(self.logger_trace(normal[entry]), self.logger_trace(release))
                with patch.object(cc, 'ROOT', root), patch.object(blocks, 'ROOT', src / 'blocks'):
                    self.assertEqual(x.compile_units(v, match=False), normal)

    def check_branches(self, data, addr, size, continuation=None):
        pos, end = addr, addr + size
        starts, targets = set(), set()
        while pos < end:
            starts.add(pos)
            ins = c166.decode(data, pos)
            self.assertTrue(ins.ok, hex(pos))
            target = ins.target(c166.PROFILES['ms43'])
            if target is not None and not ins.mn.startswith('call'):
                targets.add(target)
            pos += ins.size
        self.assertEqual(pos, end)
        if continuation is not None:
            self.assertEqual(end, continuation)
            self.assertIn(continuation, targets)
            starts.add(continuation)
        self.assertFalse(targets - starts, hex(addr))

    def test_development(self):
        from ms43x_dev import POOL, END, checksums, place_bodies
        repo = Path(os.environ.get('MS43X_REPO', x.ROOT.parent / 'MS43X-Custom-Firmware'))
        with self.assertRaises(ValueError):
            place_bodies(bytes(END), [(POOL, END, 'F')], {POOL: b'xx'})
        with self.assertRaises(ValueError):
            place_bodies(b'\xff' * END, [(POOL, END, 'L')], {})
        for v in x.VERSIONS:
            tag = 'MS43X' + v
            with self.subTest(version=v):
                x.build(v, repo, development=True)
                output = x.ROOT / 'images' / (tag + '-dev')
                with (output / 'relocations.tsv').open() as stream:
                    moves = list(csv.DictReader(stream, delimiter='\t'))
                for name in json.loads((x.LAYOUT / f'{v}.json').read_text()):
                    data = (output / (Path(name).stem + '-dev.bin')).read_bytes()
                    self.assertEqual(len(data), x.IMAGE)
                    self.assertEqual(checksums(data), data)
                    self.check_engine_task(data)
                    previous = POOL
                    for row in moves:
                        addr, size = int(row['address'], 16), int(row['bytes'])
                        self.assertGreaterEqual(addr, previous)
                        self.assertGreater(size, 0)
                        self.assertLessEqual(addr + size, END)
                        ins = c166.decode(data, int(row['entry'], 16))
                        self.assertEqual(ins.mn, 'jmps')
                        self.assertEqual(ins.target(c166.PROFILES['ms43']), addr)
                        self.assertNotEqual(data[addr:addr + size], b'\xff' * size)
                        self.check_branches(data, addr, size)
                        previous = addr + size

    def test_release(self):
        repo = Path(os.environ.get('MS43X_REPO', x.ROOT.parent / 'MS43X-Custom-Firmware'))
        for v in x.VERSIONS:
            tag = 'MS43X' + v
            with self.subTest(version=v):
                x.build(v, repo)
                x.build(v, None, rebuild=True)
                source = repo / tag / 'firmware'
                names = {p.name for p in source.glob('*.bin')}
                self.assertEqual(names, set(json.loads((x.LAYOUT / f'{v}.json').read_text())))
                for name in names:
                    actual = (x.ROOT / 'images' / tag / name).read_bytes()
                    self.assertEqual(actual, (source / name).read_bytes(), name)
                self.check_engine_task(actual)
                self.check_sources(v, actual)
                self.check_inventory(tag, actual)

    def check_engine_task(self, data):
        # These two targets are four bytes past the corresponding stock
        # operations. Preserve the published control flow in both builds.
        profile = c166.PROFILES['ms43']
        self.assertEqual(c166.decode(data, 0x588EE).target(profile), 0x58918)
        self.assertEqual(c166.decode(data, 0x58914).text(), 'mov r12, [0x8FEA]')
        self.assertEqual(c166.decode(data, 0x58908).target(profile), 0x58938)
        self.assertEqual(c166.decode(data, 0x58912).target(profile), 0x58934)
        self.assertEqual(c166.decode(data, 0x58934).target(profile), 0x53D00)

    def check_inventory(self, tag, image):
        data = (x.CACHE / tag / 'unported.bin').read_bytes()
        offset = 0
        with (x.ROOT / 'images' / tag / 'local.tsv').open() as stream:
            for row in csv.DictReader(stream, delimiter='\t'):
                self.assertNotIn(row['stock_class'], ('C:list', 'C:ramcode', 'C:outside_list'), row)
                self.assertEqual(offset, int(row['local_offset'], 16))
                start, size = int(row['offset'], 16), int(row['bytes'])
                self.assertEqual(image[start:start + size], data[offset:offset + size])
                offset += size
        self.assertEqual(offset, len(data))

    def test_original_functions(self):
        from ms43x_variants import layout, stock_units

        for version in x.VERSIONS:
            functions, bindings = layout(version)
            release = dict(stock_units(version, True))
            development = dict(stock_units(version, False))
            self.assertEqual(release.keys(), development.keys())
            for name, owner in functions.items():
                start = bindings[name]
                with self.subTest(version=version, owner=owner, name=name):
                    self.assertIn(start, release)
                    # Development emits continuous code without matching gaps.
                    code = development[start]
                    tail = 0x588EE if start == 0x58730 else None
                    self.check_branches(bytes(start) + code, start, len(code), tail)
            self.assertEqual(release[0x58730], development[0x58730])
            entries = {}
            blocks.compile_blocks(version, entries)
            self.assertEqual(set(entries), {0x588EE, 0x58908})
            self.assertEqual(len(release[0x10000]), 3854)
            self.assertEqual(len(release[0x170A4]), 6088)
            self.assertEqual(len(release[0x60090]), 2348 if version == '001' else 2188)
            self.assertNotIn(0x600D8, release)
            self.assertEqual(len(release[0x2BE92]), 1010)
            self.assertNotIn(0x2BEC8, release)
            self.assertEqual(len(release[0x2C2AE]), 4484)
            self.assertEqual(len(release[0x32C92]), 7194)
            self.assertEqual(len(release[0x35C84]), 3414)
            self.assertEqual(len(development[0x35C84]), 3412)
            self.assertNotIn(0x360EA, release)
            self.assertEqual(len(release[0x3B50A]), 968)
            self.assertEqual(len(release[0x3B8D2]), 656)
            self.assertNotIn(0x3B9BA, release)
            self.assertEqual(len(release[0x3BB62]), 348)
            self.assertEqual(len(release[0x3D3AA]), 678)
            self.assertEqual(release[0x3D3AA][606:], b'\xff' * 72)
            self.assertNotIn(0x3D3EA, release)
            self.assertNotIn(0x6CEA6, release)
            self.assertNotIn(0x3BBCE, release)
            # Each build must generate its own dispatch table for the five
            # temperature and load tasks, including the moved fourth slot.
            for units in (release, development):
                code = units[0x433D8]
                self.assertEqual(len(code), 2294 if version == '001' else 2342)
                table = units[0x6CEE2]
                self.assertEqual(len(table), 10)
                self.assertEqual(int.from_bytes(table[6:8], 'little'), 0x382E)
                self.assertEqual(int.from_bytes(table[8:], 'little'),
                                 0x3A56 if version == '001' else 0x3A86)
            self.assertEqual(len(release[0x6C8B0]), 12)
            self.assertEqual(len(release[0x6C6F0]), 16)
            # In both published images selector 6 goes to the gear-1 arm
            # while selector 7 shares the default. Stock shares 5 and 6.
            for units in (release, development):
                table = units[0x6C6F0]
                self.assertNotEqual(table[10:12], table[12:14])
                self.assertNotEqual(table[12:14], table[14:16])
            if version == '002':
                self.assertEqual(len(release[0x45C80]), 2282)
                self.assertEqual(len(release[0x32C92]) - len(development[0x32C92]), 150)
            else:
                self.assertNotIn(0x45C80, release)

    def test_distinct_versions(self):
        first, second = (x.compile_units(v) for v in x.VERSIONS)
        self.assertEqual(first[0x5F7F6], second[0x5F7F6])
        self.assertNotEqual(first[0x5F842], second[0x5F842])
        for units in (first, second):
            for entry in (0x5F7F6, 0x5F842):
                code = units[entry]
                self.assertEqual(len(code), 76)
                self.assertEqual(c166.decode(code, 0).mn, 'scxt')
                self.assertEqual(c166.decode(code, 74).mn, 'reti')
        self.assertEqual(first[0x1F41A], second[0x1F41A])
        self.assertNotEqual(first[0x2A3A8], second[0x2A3A8])
        for addr in (0x3FCCC, 0x3FCF2, 0x3FD44, 0x3FDA4):
            self.assertEqual(first[addr], second[addr])
        for addr in (0x4430C, 0x4431E, 0x4B434, 0x4B476):
            self.assertNotEqual(first[addr], second[addr])
        self.assertEqual(first[0x444CC], second[0x444D6])
        self.assertEqual(first[0x4461A], second[0x44622])
        self.assertNotEqual(first[0x44630], second[0x44638])
        self.assertEqual(len(first[0x4467E]), 610)
        self.assertEqual(len(second[0x44686]), 630)
        self.assertNotIn(0x3E162, first)
        self.assertEqual(len(second[0x3E162]), 306)
        self.assertNotEqual(first[0x44664], second[0x4466C])

    def check_sources(self, version, image):
        base = (x.CACHE / 'base.bin').read_bytes()
        units = x.compile_units(version)
        moves = x.reuse(x.LAYOUT / f'{version}.reuse', x.CACHE / 'coverage.tsv', base)
        layout = (x.LAYOUT / f'{version}.map').read_text()
        self.assertEqual(x.plan(base, x.CACHE / 'coverage.tsv', units, image, moves), layout)
        spans = x.ranges(layout)
        local = x.extract(spans, image)
        self.assertEqual(len(local), sum(b - a for a, b, k in spans if k == 'L'))
        for addr, code in units.items():
            self.assertEqual(code, image[addr:addr + len(code)], hex(addr))
        # A wrong C byte must be visible in the output, even with the right donor.
        addr = min(units)
        units[addr] = bytes([units[addr][0] ^ 1]) + units[addr][1:]
        bad = x.link(spans, base, units, local, moves[0])
        self.assertNotEqual(bad[addr], image[addr])
        with self.assertRaises(ValueError):
            x.checked(version, 'bad C', bad + image[x.PROGRAM:], x.ms43_hashes.sha256(image))


if __name__ == '__main__':
    unittest.main()
