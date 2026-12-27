"""Compile the MS43X C units at fixed addresses, independently of any ROM.

c166cc normally follows the stock TASKING ABI. These routines use a different
scratch register convention. Specialize its symbolic output before final
branch layout, using the same C166 encoder as the stock linker. No release
listing or binary is an input to this module.
"""
from pathlib import Path
import re
import subprocess
import sys

import ccunits

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'third-party/therudywolf-MS4X/tools'))
import c166
import ms43x_blocks


def torque(lines):
    # Local scratch lifetimes are a load followed by a compare or a store.
    # RL5 holds speed or cruise state, RL4 the pedal, R6 the delay.
    for i, line in enumerate(lines):
        load = re.fullmatch(r'movb (rl\d), \[(0x847F|0x80B6|0xE0FF)\]', line)
        if load:
            old = load[1]
            reg = 'rl4' if load[2] == '0xE0FF' else 'rl5'
            lines[i] = line.replace(old, reg)
            if lines[i + 1].startswith('cmpb ' + old + ','):
                lines[i + 1] = lines[i + 1].replace(old, reg)
        if line == 'mov [0xE3B0], r4' and lines[i - 1].startswith('mov r4, #'):
            lines[i - 1] = lines[i - 1].replace('r4', 'r6')
            lines[i] = line.replace('r4', 'r6')
    return lines


def sign_test(text):
    # Fold (a - b) & 0x8000 into a compare and a branch on N. In
    # particular this is not a signed less-than test on overflow.
    def fold(m):
        cond = 'N' if m[3] == 'NE' else 'NN'
        return f'cmp {m[1]}, {m[2]}\njmpr cc_{cond}, '
    return re.sub(r'mov r4, (r12)\nsub r4, (\[0x\w+\])\nand r4, #0x8000\njmpr cc_(NE|EQ), ',
                  fold, text)


def controller(lines):
    # The pilot/result share R4. R6 survives the table lookups. Schedule
    # the previous-pilot store after reading the old value, before the call
    # destroys the result register. All addresses come from the C unit.
    text = '\n'.join(lines)
    text = re.sub(r'^mov (?:\[-r0\], r[789]|r[789], \[r0\+\])\n', '', text, flags=re.M)
    text = re.sub(r'(_G_enabled:\n)movb rl4, \[0x\w+\]\n', r'\1', text)
    text = re.sub(r'mov r12, r7\n(mov r13, .+)\n(calls .+)\nmov r8, r4\n(mov .+, r7)',
                  r'\1\nmov r12, r7\n\3\n\2\nmov r8, r4', text)
    text = re.sub(r'\br[79]\b', 'r4', text).replace('r8', 'r6')
    text = text.replace('mov r4, r4\n', '').replace(', #0\njmpa', ', #0x0000\njmpa')
    # The store already sets N. The nonnegative arm still has the result.
    text = re.sub(r'cmp r4, #0\njmpr cc_SGE, (_L\d+)\nneg r4\njmpr cc_UC, (_K\d+)\n'
                  r'\1:\nmov r4, \[(0x\w+)\]\n\2:', r'jmpr cc_NN, \2\nneg r4\n\2:', text)
    text = text.replace('cmp r5, #0\njmpr cc_SLT, _G_steady', 'jmpr cc_N, _G_steady')
    text = text.replace('sub r5, [0x1326]\nand r5, #0x8000\njmpr cc_NE',
                        'cmp r5, [0x1326]\njmpr cc_N')
    # X002 shifts its four MAP samples through R4..R7 after the D term.
    head, sep, tail = text.partition('_G_pilot_read:')
    text = re.sub(r'\br5\b', 'r4', head) + sep + tail
    text = re.sub(r'\br([23])\b', lambda m: 'r' + str(int(m[1]) + 4), text)
    # Keep the gradient in the scratch register across the axis calls.
    text = re.sub(r'(mov (\[0x(?:9CFE|9B88)\]), r4)\n(.*?)mov r13, \2',
                  r'\1\nmov r6, r4\n\3mov r13, r6', text, flags=re.S)
    return text.replace('mov r12, #0\n', 'mov r12, #0x0000\n').splitlines()


def leaf(text):
    """Strip the stock callee-save frame where the caller owns scratch registers."""
    return re.sub(r'^mov (?:\[-r0\], r[6789]|r[6789], \[r0\+\])\n', '', text, flags=re.M)


def fuel(text, version):
    # The injection calculation keeps the ratio in R4 and spills flow
    # to the stack across the second blend. Order the three blend inputs.
    text = leaf(text).replace('mov r9, r4\n', '')
    text = re.sub(r'(mov\w* r12, .+)\n(mov\w* r13, .+)\n(movbs r14, .+)',
                  r'\2\n\3\n\1' if version == '001' else r'\1\n\3\n\2', text)
    text = re.sub(r'(mov r12, .+)\nmov r13, r9', r'mov r13, r4\n\1', text)
    return (text.replace('mov r8, r4', 'mov [-r0], r4')
            .replace('mov r12, r8', 'mov r12, [r0+]')
            .replace('mov r14, #10', 'mov r14, #0x000A'))


def overboost(text):
    # R5 holds hysteresis across the second lookup. Preserve the limit
    # in RL4 until both sample comparisons have consumed it.
    text = leaf(text).replace('r9', 'r5').replace('movb rl6, rl4\n', '')
    text = text.replace('rl6', 'rl4')
    return re.sub(r'movb rl4, (#0x3F)\nmovb (\[0x8479\]), rl4',
                  r'movb rl5, \1\nmovb \2, rl5', text)


def mil(text):
    # Hold the configuration mask across the first test. Keep the short
    # branch through the local join, as in the hand-scheduled release.
    text = text.replace('mov r4, [0x07D0]', 'mov r5, [0x07D0]')
    text = text.replace('and r4, [0x07D0]\njmpr cc_EQ, _G_done',
                        'and r4, r5\njmpr cc_EQ, _L1')
    return text.replace('mov r4, #0xFFFC\nand [0xFDFA], r4',
                        'mov r5, #0xFFFC\nand [0xFDFA], r5')


def rpm_offset(text):
    return text.replace('mov r4, r14\n', '').replace('r14', 'r4')


def saturated_add(text):
    # Fold the XOR overflow idiom to the V flag from ADD, with the
    # ordinary result on the fall-through path. N selects the saturation.
    test = ('mov r14, r12\nadd r14, r13\nxor r12, r14\nxor r13, r14\n'
            'and r12, r13\ncmp r12, #0\njmpr cc_SGE, _L1\n'
            'cmp r14, #0\njmpr cc_SGE, _L2\n')
    if not text.startswith(test):
        raise ValueError('unexpected signed overflow expression')
    positive, negative, normal = re.split(r'_L[12]:\n', text[len(test):])
    return ('add r12, r13\njmpr cc_V, overflow\n' + normal.replace('r14', 'r12')
            + '\noverflow:\njmpr cc_N, positive\n' + negative + 'positive:\n' + positive)


def scale_product(text):
    # Keep the 32-bit product live in MDH:MDL. Reload halves on demand,
    # coalesce the magnitude/result into R12, and branch on MOV's N flag.
    text = leaf(text)
    high, low = re.findall(r'mov r1[23], (\[0xFE0[CE]\])', text)
    text = re.sub(r'^mov r4, r13\nmul r12, r4\n.*?and r4, ',
                  f'mul r12, r13\nmov r12, {high}\njmpr cc_NN, magnitude\n'
                  'neg r12\nmagnitude:\nand r12, ', text, flags=re.S)
    text = text.replace('cmp r9, #0\njmpr cc_SGE', f'mov r12, {high}\njmpr cc_NN')
    text = text.replace('mov r4, r9', f'mov r4, {high}\nmov r5, {low}').replace('mov r5, r8\n', '')
    return text.replace('r4', 'r12').replace('r5', 'r13').replace('rets', 'mov r4, r12\nrets')


def boost_target(text):
    # Both table results live across calls in R6. Delay saving the
    # scaled pressure until the optional button correction is taken.
    text = leaf(text).replace('r9', 'r6').replace('r8', 'r6')
    text = re.sub(r'(mov r1[23], r6)\n(movbs r14, .+)', r'\2\n\1', text)
    text = text.replace('mov r13, r4\nmov r12, r6\ncalls', 'mov r12, r6\nmov r13, r4\ncalls')
    text = text.replace('mov r6, r4\njb', 'jb')
    text = text.replace('movb rl4, [0x80B6]\ncmpb rl4, #4', 'movb rl5, [0x80B6]\ncmpb rl5, #4')
    text = text.replace('jmpr cc_NE, _G_store', 'jmpr cc_NE, _G_store\nmov r6, r4')
    text = text.replace('mov r13, r4\nshl r13, #8\nmov r12, r6',
                        'shl r4, #8\nmov r12, r6\nmov r13, r4')
    return re.sub(r'mov r6, r4\n_G_store:\nmov (.+), r6', r'_G_store:\nmov \1, r4', text)


def flex(text):
    # The low-fault path and final substitutes recycle the dead ADC scratch.
    text = text.replace('movb rl5, #1\nmovb [0x81BD], rl5',
                        'movb rl4, #1\nmovb [0x81BD], rl4')
    return text.replace('rl3', 'rl4').replace('rl2', 'rl4')


def sample(text):
    return text.replace('rets\n_L1:', 'jmpr cc_UC, _L2\n_L1:')


def ratio(text):
    # Fuse the unsigned high-word guard and the long quotient into DIVLU.
    # Only valid for the exact def-use chain produced by c166cc here.
    pattern = (r'mov \[-r0\], r9\nmov \[-r0\], r8\nmov r4, (r\d+)\nmulu (r\d+), r4\n'
               r'mov r13, \[0xFE0C\]\nmov r12, \[0xFE0E\]\nmov r8, r12\nmov r9, r13\n'
               r'mov r4, r8\nmov r5, r9\nmov r4, r5\nmov r5, \[0xFF1C\]\n'
               r'mov r10, (r\d+)\nmov r11, #0\nsub r4, r10\nsubc r5, r11\n'
               r'jmpr cc_ULT, _L1\n(mov r4, #\w+)\njmpr cc_UC, _L2\n_L1:\n'
               r'mov r4, r8\nmov r5, r9\nmov r10, \3\nmov r11, #0\n'
               r'calls 0x0B:0xFC48\n_L2:\nmov r8, \[r0\+\]\nmov r9, \[r0\+\]\nrets')
    match = re.fullmatch(pattern, text)
    if not match:
        raise ValueError('unrecognised saturating division')
    b, a, divisor, limit = match.groups()
    return (f'mulu {a}, {b}\ndivlu {divisor}\njmpr cc_V, overflow\n'
            f'mov r4, [0xFE0E]\nrets\noverflow:\n{limit}\nrets')


def warmup(text):
    # The first lookup survives the second call on the software stack.
    text = leaf(text).replace('movbz r9, rl4', 'movbz r4, rl4\nmov [-r0], r4')
    return re.sub(r'mov r13, r9\n(movbs r14, .+)', r'\1\nmov r13, [r0+]', text)


def airflow(text):
    text = leaf(text).replace('mov r9, r4\n', '').replace('r9', 'r4')
    return text.replace('mov r12, r4\nshr r12, #1', 'shr r4, #1\nmov r12, r4')


def logger(text):
    # Within this unit only, FD08..FD12 are virtual, bit-addressable
    # temporaries for R4..R9. Coalesce their loads and stores, then cycle
    # through the remaining scratch registers in packet order.
    def reg(match):
        return 'r' + str((int(match[1], 16) - 0xfd00) // 2)

    alias = r'0x(FD0[8ACE]|FD1[02])'
    text = re.sub(alias + r'(?=\.)', reg, text)
    lines = text.splitlines()
    result = []
    cursor = 4
    while lines:
        line = lines.pop(0)
        if line.startswith(('bor ', 'bmov ', 'rets')):
            result.append(line)
            continue
        op, dst, src = re.fullmatch(r'(mov\w*) (rl?\d+), (.+)', line).groups()
        shift = lines.pop(0) if lines[0].startswith('shr ') else ''
        store = lines.pop(0)
        out, loc, value = re.fullmatch(r'(movb?) \[(\w+)\], (rl?\d+)', store).groups()
        if dst.replace('rl', 'r') != value.replace('rl', 'r'):
            raise ValueError('logger: unpaired load/store')
        read = re.fullmatch(r'\[' + alias + r'\]', src)
        write = re.fullmatch(alias, loc)
        if read:
            result.append(f'{out} [{loc}], {reg(read)}')
            continue
        if write:
            cursor = int(reg(write)[1:])
        elif loc == '0xF78C':  # first field of the auxiliary sensor group
            cursor = 4
        elif cursor > (7 if out == 'movb' else 9):
            cursor = 4
        result.append(f'{op} {dst.rstrip("0123456789")}{cursor}, {src}')
        if shift:
            result.append(shift.replace(dst, f'r{cursor}'))
        if not write:
            result.append(f'{out} [{loc}], {value.rstrip("0123456789")}{cursor}')
        cursor += 1
    return '\n'.join(result)


def compile_units(version):
    path = ROOT / 'src/ms43x'
    units = []
    for directory in ('common', version):
        cc = subprocess.run([ccunits.CC, '--units', path / directory], cwd=ROOT,
                            check=True, stdout=subprocess.PIPE, text=True)
        units.extend(ccunits.parse_units(cc.stdout))
    expected = {0x3FCCC: 38, 0x3FCF2: 82, 0x3FD44: 96, 0x3FDA4: 90,
                0x4430C: 18, 0x4B434: 66, 0x4B476: 66}
    expected.update({
        '001': {0x4431E: 430, 0x44664: 26, 0x444CC: 160},
        '002': {0x4431E: 440, 0x4466C: 26, 0x444D6: 160},
    }[version])
    extra = {0x3B4B2: (88, airflow), 0x16D8A: (196, lambda t: leaf(t).replace('rl6', 'rl4')),
             0x16B82: (18, ratio), 0x441EC: (288, flex), 0x16B3A: (72, sample),
             0x3BCEC: (32, rpm_offset)}
    extra.update({
        '001': {0x4467E: (610, logger), 0x4461A: (22, saturated_add),
                0x44630: (52, scale_product), 0x4456C: (172, boost_target)},
        '002': {0x3E162: (306, warmup), 0x44686: (630, logger), 0x44622: (22, saturated_add), 0x44638: (52, scale_product),
                0x44576: (172, boost_target)},
    }[version])
    expected.update({a: n for a, (n, _) in extra.items()})
    result = {}
    for unit in units:
        addr = unit['off']
        if unit['status'] != 'OK' or unit['lang'] != 'C' or addr in result:
            raise ValueError(f"{unit['file']}: {unit['status']} {unit['err']} at {addr:05X}")
        lines = [line.strip() for line in unit['lines']]
        if addr in extra:
            text = '\n'.join(line for line in lines if not line.startswith(';'))
            lines = extra[addr][1](text).splitlines()
        elif addr in (0x3FCF2, 0x3FD44, 0x3FDA4):
            lines = torque(lines)
        elif addr == 0x4431E:
            lines = controller(lines)
        elif addr == 0x44664:
            lines = sign_test('\n'.join(lines)).splitlines()
        elif addr == 0x4B434:
            lines = fuel('\n'.join(lines), version).splitlines()
        elif addr in (0x444CC, 0x444D6):
            lines = overboost('\n'.join(lines)).splitlines()
        elif addr == 0x4B476:
            lines = mil('\n'.join(lines)).splitlines()
        result[addr] = b''.join(c166.assemble(lines, addr).values())
    sizes = {addr: len(code) for addr, code in result.items()}
    if sizes != expected:
        raise ValueError(f'Unexpected MS43X C unit layout: {sizes}')
    ms43x_blocks.compile_blocks(version, result)
    return result
