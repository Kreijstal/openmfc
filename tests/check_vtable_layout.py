#!/usr/bin/env python3
"""Compare the vtables in a build with the ones the public MFC headers describe.

    python tests/check_vtable_layout.py --build /tmp/openmfc-msvc --sdk /path/to/msvc

An application calls virtual functions by slot number, so a library object works
only if its class has the same functions in the same slots. The expected tables
come from compiling an empty subclass of every MFC class; no Microsoft binary is
read. KNOWN_GAPS lists the classes that still differ; the check fails for any
other difference, and for a listed class that has become correct.
"""
import argparse
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'phase4/scripts'))
import build_msvc

KNOWN_GAPS = set('''
CDHtmlDialog CDHtmlEventSink CMFCHeaderCtrl CMFCRibbonBaseElement CMFCRibbonButton
CMFCRibbonButtonsGroup CMFCRibbonCaptionButton CMFCRibbonCategory CMFCRibbonCheckBox
CMFCRibbonColorButton CMFCRibbonComboBox CMFCRibbonContextCaption CMFCRibbonEdit
CMFCRibbonFontComboBox CMFCRibbonGallery CMFCRibbonGalleryIcon CMFCRibbonLabel CMFCRibbonLinkCtrl
CMFCRibbonMainPanel CMFCRibbonPanel CMFCRibbonProgressBar CMFCRibbonSeparator CMFCRibbonSlider
CMFCRibbonStatusBarPane CMFCRibbonTab CMFCStatusBar CMFCToolBarImages CMultiPageDHtmlDialog
CVSListBoxEditCtrl
'''.split())

SKIPPED_HEADERS = {'afxdllx', 'afxwinforms', 'afxhh', 'afxres', 'afxribbonres', 'afxcom_', 'afxdao', 'afxv_dll',
                   'afxv_cfg', 'afxv_w32', 'afxver_', 'afxdd_', 'afxmsg_', 'afxdll_', 'afxtls_', 'afxcontrolbarimpl',
                   'afxstat_'}
FIRST_HEADERS = 'afxwin afxext afxole afxdisp afxctl afxcmn afxcview afxdlgs afxdb afxhtml afxdhtml afxcontrolbars'.split()


def vtables(path):
    """Read {vtable symbol: [slot symbols]} from an x64 COFF object."""
    data = Path(path).read_bytes()
    if data[:4] == b'\0\0\xff\xff':
        offset, count = struct.unpack_from('<II', data, 48)
        sections, entry = 56, struct.Struct('<8sIiHBB')
    else:
        offset, count = struct.unpack_from('<II', data, 8)
        sections, entry = 20, struct.Struct('<8sIhHBB')
    strings = offset + count * entry.size

    symbols, index = [], 0
    while index < count:
        raw, value, section, _, _, auxiliary = entry.unpack_from(data, offset + index * entry.size)
        if raw[:4] == b'\0' * 4:
            start = strings + struct.unpack_from('<I', raw, 4)[0]
            name = data[start:data.index(b'\0', start)].decode()
        else:
            name = raw.rstrip(b'\0').decode()
        symbols += [(name, value, section)] + [None] * auxiliary
        index += 1 + auxiliary

    tables = {}
    for symbol in filter(None, symbols):
        name, position, section = symbol
        if not name.startswith('??_7') or section <= 0:
            continue
        header = sections + (section - 1) * 40
        relocations, relocation_count = struct.unpack_from('<I4xH', data, header + 24)
        targets = {}
        for i in range(relocation_count):
            address, target, _ = struct.unpack_from('<IIH', data, relocations + i * 10)
            targets[address] = symbols[target][0]
        slots, first = [], position
        while position in targets and (position == first or not targets[position].startswith('??_R4')):
            slots.append(targets[position])
            position += 8
        tables[name] = slots
    return tables


def function_name(symbol):
    if symbol.startswith(('??1', '??_G', '??_E')):
        return '~'
    match = re.match(r'\?(\?\w|\w+)@', symbol)
    return match[1] if match else symbol


def expected_tables(sdk, compiler):
    flags, _ = build_msvc.compile_flags(sdk, compiler)
    flags = [flag for flag in flags if not flag.startswith(('/DOPENMFC', '/FI'))
             and flag not in ('/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'phase4/src'))]
    include = build_msvc.latest(sdk / 'VC/Tools/MSVC') / 'atlmfc/include'
    headers = FIRST_HEADERS + [path.stem for path in sorted(include.glob('afx*.h'))
                               if path.stem not in SKIPPED_HEADERS and path.stem not in FIRST_HEADERS]
    names = set()
    for path in include.glob('afx*.h'):
        names.update(re.findall(r'^\s*(?:class|struct)\s+(?:AFX_NOVTABLE\s+|_\w+\s+)?(C\w+)\s*(?::[^;{]*)?$',
                                path.read_text(errors='replace'), re.M))
    prologue = ('#define _AFX_NOFORCE_LIBS\n#define _ATL_NO_DEFAULT_LIBS\n'
                + ''.join(f'#include <{header}.h>\n' for header in headers) + 'void use(void*);\n')
    names = sorted(names)
    with tempfile.TemporaryDirectory() as directory:
        source, output = Path(directory, 'sdk.cpp'), Path(directory, 'sdk.obj')
        for _ in range(8):
            source.write_text(prologue + '\n'.join(
                f'struct D_{name} : {name} {{ ~D_{name}(); }}; D_{name}::~D_{name}() {{ use(this); }}' for name in names))
            options = [*flags, '/I' + str(include), '/D_AFXDLL', '/w', '/Od']
            if Path(compiler).name.startswith('clang'):
                options.append('/clang:-ferror-limit=0')
            result = subprocess.run(build_msvc.compile_command(source, output, compiler, options),
                                    capture_output=True, text=True)
            if result.returncode == 0:
                return vtables(output)
            # Some classes are templates, have no usable destructor, or are not public.
            first = prologue.count('\n') + 1
            failed = {int(line) - first for line in
                      re.findall(r'sdk\.cpp\((\d+)[,)].*?error', result.stdout + result.stderr)}
            remaining = [name for i, name in enumerate(names) if i not in failed]
            if len(remaining) == len(names):
                break
            names = remaining
    raise SystemExit('Cannot compile the public headers:\n' + (result.stdout + result.stderr)[-3000:])


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--build', type=Path, required=True, help='build directory of build_msvc.py')
    parser.add_argument('--sdk', type=Path, required=True, help='SDK with MFC installed')
    parser.add_argument('--compiler', default='cl' if os.name == 'nt' else 'clang-cl')
    parser.add_argument('--list-gaps', action='store_true', help='print the classes that differ and exit')
    args = parser.parse_args()

    actual = {}
    for path in (args.build / 'obj').rglob('*.obj'):
        for name, slots in vtables(path).items():
            actual.setdefault(name, slots)
    matching, differing, absent = 0, {}, 0
    for symbol, slots in sorted(expected_tables(args.sdk.resolve(), args.compiler).items()):
        match = re.fullmatch(r'\?\?_7D_(\w+)@@(6B.*)', symbol)
        if not match:
            continue
        ours = actual.get(f'??_7{match[1]}@@{match[2]}')
        if ours is None:
            absent += 1
            continue
        for slot, (have, want) in enumerate(zip(ours + [None] * len(slots), slots)):
            # A function that the headers leave pure may have a body here, and the reverse.
            if have != want and '_purecall' not in (have, want) and (
                    have is None or function_name(have) != function_name(want)):
                differing.setdefault(match[1], f'slot {slot}: {have} instead of {want}')
                break
        else:
            matching += 1
    if args.list_gaps:
        print('\n'.join(sorted(differing)))
        return
    unexpected = {name: text for name, text in differing.items() if name not in KNOWN_GAPS}
    for name, text in unexpected.items():
        print(f'{name}: {text}')
    fixed = sorted(KNOWN_GAPS - set(differing))
    if fixed:
        print('No longer different, remove from KNOWN_GAPS:', *fixed)
    print(f'{matching} vtables match, {len(differing)} differ ({len(unexpected)} unexpected), '
          f'{absent} classes have no vtable of their own')
    sys.exit(bool(unexpected or fixed))


if __name__ == '__main__':
    main()
