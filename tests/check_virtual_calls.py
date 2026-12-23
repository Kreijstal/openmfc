#!/usr/bin/env python3
"""Compare the slot numbers in the source with the ones of the public headers.

    python tests/check_virtual_calls.py --sdk /path/to/msvc

The library calls most virtual functions as Virtual<slot>(impl__function...),
and phase4/src/detail/ClassTableData.cpp lists virtual functions by slot. A
wrong number would call another function of the program. The expected tables
come from the public headers, as in check_vtable_layout.py.

Exported constructors must return the object.
"""
import argparse
import os
from pathlib import Path
import re
import sys

import check_vtable_layout as layout

SOURCE = layout.ROOT / 'phase4/src'


def exported_name(symbol):
    """The C function in this library that implements a C++ symbol."""
    return 'impl__' + re.sub(r'\W', '_', symbol[1:])


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--sdk', type=Path, required=True, help='SDK with MFC installed')
    parser.add_argument('--compiler', default='cl' if os.name == 'nt' else 'clang-cl')
    args = parser.parse_args()

    tables = {}
    for symbol, slots in layout.expected_tables(args.sdk.resolve(), args.compiler).items():
        match = re.fullmatch(r'\?\?_7D_(\w+)@@6B.*', symbol)
        if match:
            tables.setdefault(match[1], slots)
    slot_of = {exported_name(symbol): slot for slots in tables.values() for slot, symbol in enumerate(slots)
               if symbol.startswith('?') and not symbol.startswith('??')}

    errors, calls, entries = [], 0, 0
    for path in sorted(SOURCE.rglob('*')):
        if path.suffix not in ('.cpp', '.h'):
            continue
        text = path.read_text(encoding='utf-8', errors='replace')
        for match in re.finditer(r'\bVirtual<(\d+)>\((impl__\w+)\)', text):
            calls += 1
            if slot_of.get(match[2]) != int(match[1]):
                line = text.count('\n', 0, match.start()) + 1
                errors.append(f'{path.relative_to(layout.ROOT)}:{line}: {match[2]} has slot {slot_of.get(match[2])}')
        # A compiler can use the pointer that a constructor returns.
        for match in re.finditer(r'^extern "C"\s+void\s+(?:MS_ABI\s+)?(impl___0\w+)\s*\(', text, re.M):
            if path.name != 'ClassTableData.cpp':
                errors.append(f'{path.relative_to(layout.ROOT)}: {match[1]} does not return the object')
    data = (SOURCE / 'detail/ClassTableData.cpp').read_text()
    for name, body in re.findall(r'^const Override (\w+)_\[\] = \{\n(.*?)^\};', data, re.M | re.S):
        for slot, function in re.findall(r'\{(\d+), &(\w+)\}', body):
            entries += 1
            symbol = tables[name][int(slot)]
            expected = {exported_name(symbol), re.sub(r'\?(\w+)@(\w+)@@.*', r'inline__\1_\2', symbol)}
            if function not in expected:
                errors.append(f'ClassTableData.cpp: {name} slot {slot} is {function} instead of {symbol}')
    print(*errors, f'{calls} calls and {entries} table entries, {len(errors)} errors', sep='\n')
    sys.exit(bool(errors))


if __name__ == '__main__':
    main()
