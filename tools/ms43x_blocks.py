"""Compile straight-line C fragments that share registers with adjacent stock C.

This target subset deliberately has no prologue or implicit return. Only the
forms below are accepted. Preprocess and type-check the same translation
units with the host compiler. Emit symbolic C166 instructions for the normal
linker's encoder, with no release listing, byte templates or input ROM.
"""
from pathlib import Path
import re
import subprocess

import c166

ROOT = Path(__file__).resolve().parents[1] / 'src/ms43x/blocks'
FLAGS = dict(equal='EQ', unequal='NE', below='ULT', above='UGT',
             at_most='ULE', at_least='UGE', negative='SLT', nonnegative='SGE', overflow='V')
TEST = {'==': 'EQ', '!=': 'NE', '<': 'ULT', '>': 'UGT', '<=': 'ULE', '>=': 'UGE'}
PORTS = {'port7': 'P7', 'port8': 'P8', 'cc6ic': 'CC6IC'}


def operand(expr):
    if re.fullmatch(r'r(?:[0-9]|1[0-5]|l[0-7])', expr):
        return expr
    if re.fullmatch(r'0x[\da-fA-F]+|\d+', expr):
        return '#' + expr
    if expr in ('ZEROS', 'ONES'):
        return expr
    if m := re.fullmatch(r'MEM(?:8|16)\((0x\w+|r\d+)(?: \+ (\w+))?\)', expr):
        return '[' + m[1] + ('+#' + m[2] if m[2] else '') + ']'
    raise ValueError('unknown operand ' + expr)


def bit(expr):
    if m := re.fullmatch(r'BIT\((0x\w+),\s*(\d+)\)', expr):
        return m[1] + '.' + m[2]
    if m := re.fullmatch(r'(\w+)\.b(\d+)', expr):
        return PORTS[m[1]] + '.' + m[2]


def suffix(expr):
    return 'b' if expr.startswith(('rl', 'MEM8(')) else ''


def far(addr):
    return f'0x{8 + (addr >> 16):02X}:0x{addr & 0xffff:04X}'


def branch(test, action):
    if action.startswith('goto '):
        kind, target = 'jmpr', action[5:]
    else:
        m = re.fullmatch(r'return resume(_long|_far)?\((0x\w+)\)', action)
        if not m:
            raise ValueError(action)
        kind, target = ('jmpa' if m[1] else 'jmpr'), m[2]
        if m[1] == '_far':
            if test:
                raise ValueError('conditional far transfer')
            return ['jmps ' + far(int(target, 16))]
    lines = []
    if not test:
        cond = 'UC'
    elif test.startswith('flags.'):
        cond = FLAGS[test[6:]]
    elif re.fullmatch(r'!?rl?\d+', test):
        # A zero test directly after a register load uses its Z flag.
        cond = 'EQ' if test.startswith('!') else 'NE'
    elif field := bit(test.lstrip('!')):
        if kind != 'jmpr':
            raise ValueError('bit branch must be relative')
        return [('jnb ' if test.startswith('!') else 'jb ') + field + ', ' + target]
    else:
        a, op, b = test.split(' ', 2) if not test.startswith('(s16)') else test[5:].split(' ', 2)
        cond = TEST[op]
        if test.startswith('(s16)'):
            cond = 'S' + cond.removeprefix('U')
        lines.append(f'cmp{suffix(a)} {operand(a)}, {operand(b)}')
    lines.append(f'{kind} cc_{cond}, {target}')
    return lines


def statement(line):
    if line.endswith(':'):
        return [line]
    if not line.endswith(';'):
        raise ValueError(line)
    line = line[:-1]
    if m := re.fullmatch(r'(?:if \((.+)\) )?(goto \w+|return resume\w*\(.+\))', line):
        return branch(m[1], m[2])
    special = {'return': 'rets', 'restore_context()': 'pop CP',
               'interrupt_return()': 'reti'}
    if line in special:
        return [special[line]]
    # Both lookups use the axes set by the enclosing function. Evaluate
    # the second argument first and preserve its byte across the next call.
    if m := re.fullmatch(r'rl4 = interpolate\((\w+), (.+), \(s8\)(MEM8\(\w+\))\)', line):
        target, args, factor = m.groups()
        lookup = r'lookup8\((\w+), (\w+), (\w+)\)'
        if pair := re.fullmatch(lookup + ', ' + lookup, args):
            def evaluate(fn, offset, page):
                return statement(f'invoke({fn}, {offset}, {page});')
            x, y, z, u, v, w = pair.groups()
            lines = evaluate(u, v, w) + ['movbz r4, rl4', 'mov [-r0], r4']
            lines += evaluate(x, y, z) + ['movbz r12, rl4']
            second = 'mov r13, [r0+]'
        else:
            a, b = args.split(', ')
            lines = ['movbz r12, ' + operand(a)]
            second = 'movbz r13, ' + operand(b)
        return lines + ['movbs r14, ' + operand(factor), second, 'calls ' + far(int(target, 16))]
    if m := re.fullmatch(r'invoke\((0x\w+), (.+)\)', line):
        args = m[2].split(', ')
        if not 2 <= len(args) <= 4:
            raise ValueError(line)
        loads = [statement(f'r{12 + i} = {value};') for i, value in enumerate(args)]
        return sum(loads, []) + ['calls ' + far(int(m[1], 16))]
    if m := re.fullmatch(r'call\((0x\w+)\)', line):
        return ['calls ' + far(int(m[1], 16))]
    if m := re.fullmatch(r'idle_slots\((\d+)\)', line):
        return ['nop'] * int(m[1])
    if m := re.fullmatch(r'save_context\((0x\w+)\)', line):
        return ['scxt CP, #' + m[1]]
    if m := re.fullmatch(r'update_(low|high)\(&(\w+), (\w+), (\w+)\)', line):
        op = 'bfld' + m[1][0]
        prefix = ['extr #1'] if m[2] in ('CC23IC', 'CC29IC') else []
        return prefix + [f'{op} {m[2]}, #{m[3]}, #{m[4]}']
    if m := re.fullmatch(r'compare(8|16)\((\w+), (.+)\)', line):
        return [('cmpb ' if m[1] == '8' else 'cmp ') + m[2] + ', ' + operand(m[3])]
    if m := re.fullmatch(r'save\((r\d+)\)', line):
        return ['mov [-r0], ' + m[1]]
    if m := re.fullmatch(r'(r\d+) = restore\(\)', line):
        return ['mov ' + m[1] + ', [r0+]']
    if m := re.fullmatch(r'product = \(([us])32\)(?:\(s16\))?(r\d+) \* (?:\(s16\))?(r\d+)', line):
        return [('mulu ' if m[1] == 'u' else 'mul ') + m[2] + ', ' + m[3]]
    a, op, b = re.fullmatch(r'(.+?) ([-+&|<>]*=) (.+)', line).groups()
    if field := bit(a):
        if b in ('0', '1') and op == '=':
            return [('bclr ' if b == '0' else 'bset ') + field]
        raise ValueError(line)
    if op == '=' and b.endswith(' - ' + a):
        return ['neg ' + operand(a), f'add {a}, {operand(b.split()[0])}']
    if op == '=' and (m := re.fullmatch(r'(\w+) \+ \(\(u16\)(\w+) << (\d+)\)', b)):
        return [f'movbz {a}, {operand(m[2])}', f'shl {a}, #{m[3]}', f'add {a}, #{m[1]}']
    if op == '=' and (m := re.fullmatch(r'((?:\(u16\))?MEM\w+\(\w+\)) \+ (\w+)', b)):
        return statement(f'{a} = {m[1]};') + [f'add {a}, #{m[2]}']
    if op == '=' and b == '-' + a:
        return ['neg ' + operand(a)]
    code = {'=': 'mov', '+=': 'add', '-=': 'sub', '&=': 'and', '|=': 'or',
            '>>=': 'shr', '<<=': 'shl'}[op] + suffix(a)
    if op == '=' and b.startswith(('(s8)', '(u16)')):
        code, b = ('movbs', b[4:]) if b.startswith('(s8)') else ('movbz', b[5:])
    return [f'{code} {operand(a)}, {operand(b)}']


def compile_file(path):
    args = ['cc', '-std=c11', '-Wall', '-Werror', '-nostdinc']
    subprocess.run(args + ['-fsyntax-only', path], check=True)
    body = subprocess.check_output(args + ['-E', '-P', '-DMS43X_LOWER', path], text=True)
    addr = None
    for raw in body.splitlines():
        line = raw.strip()
        if not line:
            continue
        if addr is None:
            addr = int(re.fullmatch(r'BLOCK\((0x\w+), \w+\)', line)[1], 16)
            lines = []
        elif line == '}':
            data = b''.join(c166.assemble(lines, addr).values())
            if not data:
                raise ValueError(f'empty block at {addr:05X}')
            yield addr, data
            addr = None
        elif line != '{':
            try:
                # A fused test is only valid while the immediately preceding
                # load still defines both the tested register and the Z flag.
                if m := re.match(r'if \(!?(rl?\d+)\) ', line):
                    if not lines or not re.match(fr'movb? {m[1]}, ', lines[-1]):
                        raise ValueError('zero test requires a preceding load')
                lines.extend(statement(line))
            except (KeyError, ValueError, AttributeError) as exc:
                raise ValueError(f'{path}:{addr:05X}: {line}') from exc
    if addr is not None:
        raise ValueError('unfinished block')


def compile_blocks(version, result):
    for directory in ('common', version):
        for path in sorted((ROOT / directory).glob('*.c')):
            for addr, data in compile_file(path):
                if addr in result:
                    raise ValueError(f'duplicate entry at {addr:05X}')
                result[addr] = data
