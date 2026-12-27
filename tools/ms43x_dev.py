"""Development layout for the two MS43X releases, without matching plans."""
from ms43x_variants import stock_units, layout
import struct

from ms43cal import crc16_arc_seeded, u16, u32
from ms43x_cc import complete_units, ms43x_blocks

# Within a program CRC range, in an erased interval in both releases.
POOL, END = 0x2E000, 0x2F000


def development_units(version, slots):
    """Keep every public entry and compile larger far functions at their new PC."""
    sizes = {u['off']: len(u['code']) for u in complete_units(version, False)}
    functions, bindings = layout(version)
    fixed = {bindings[name] for name in functions}
    if sizes.keys() & fixed or sizes.keys() | fixed != slots.keys():
        raise ValueError('unexpected development function inventory')
    cursor = POOL
    moves, options = {}, []
    for start, size in sorted(sizes.items()):
        if size <= slots[start]:
            continue
        if slots[start] < 4 or cursor + size > END:
            raise ValueError(f'no room for far function {start:05X}')
        options.extend(['--place', f'{start:X}:{cursor:X}'])
        moves[start] = cursor
        cursor += size

    units, bodies = {}, {}
    for unit in complete_units(version, False, options):
        start, code = unit['off'], unit['code']
        if start in units or len(code) != sizes[start] or unit['tabs']:
            raise ValueError(f'invalid development unit at {start:05X}')
        if start in moves:
            if unit['run'] != moves[start] or len(unit['entry']) != 4:
                raise ValueError(f'invalid entry at {start:05X}')
            bodies[moves[start]] = code
            code = unit['entry']
        units[start] = code.ljust(slots[start], b'\xff')
    # A switch can have 16-bit targets in the original code segment.
    # Keep these functions in place and check each public boundary.
    for start, code in stock_units(version, match=False):
        if not code or start in units:
            raise ValueError(f'duplicate or empty C unit at {start:05X}')
        if start in fixed:
            if len(code) > slots[start]:
                raise ValueError(f'variant exceeds its slot at {start:05X}')
            code = code.ljust(slots[start], b'\xff')
        units[start] = code
    ms43x_blocks.compile_blocks(version, units, match=False)
    return units, bodies, moves


def place_bodies(program, spans, bodies):
    if not any(kind == 'F' and a <= POOL and b >= END for a, b, kind in spans):
        raise ValueError('development pool must be wholly erased')
    image = bytearray(program)
    last = POOL
    for addr, code in sorted(bodies.items()):
        end = addr + len(code)
        if addr < last or end > END or image[addr:end] != b'\xff' * len(code):
            raise ValueError(f'overlapping development code at {addr:05X}')
        image[addr:end] = code
        last = end
    return bytes(image)


def checksums(image):
    """Refresh sums before their containing CRCs. Boot is never edited."""
    data = bytearray(image)
    mask = len(data) - 1
    for store, seed, table in ((0x6FDAE, 0x6FDB2, 0x6FDBE), (0x72FFC, 0x6FDB8, 0x6FDCE)):
        total = u32(data, seed)
        for j in range(2):
            a, b = (v & mask for v in struct.unpack_from('<II', data, table + 8*j))
            if b <= a or (a | b) & 1:
                raise ValueError('invalid monitor range')
            total += sum(word for word, in struct.iter_unpack('<H', data[a:b]))
        struct.pack_into('<I', data, store, total & 0xffffffff)
    for desc, ptr in ((0x6FDE0, 0x6ED42), (0x73FE0, 0x6ED5A)):
        crc = u16(data, u32(data, ptr) & mask)
        count = data[desc+2]
        if not 1 <= count <= 8:
            raise ValueError('invalid CRC descriptor')
        for j in range(count):
            a, b = (v & mask for v in struct.unpack_from('<II', data, desc + 4 + 8*j))
            if b < a or a <= desc <= b:
                raise ValueError('invalid CRC range')
            crc = crc16_arc_seeded(data[a:b+1], crc)
        struct.pack_into('<H', data, desc, crc)
    return bytes(data)
