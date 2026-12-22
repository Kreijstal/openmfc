#!/usr/bin/env python3
"""Compare the size of every class that both the public MFC headers and the
OpenMFC headers define.

An application allocates an object with the size of the public headers, and
their inline functions read its fields. A larger class of ours writes beyond the
object, and a smaller one keeps data where the application does not find it.
KNOWN_GAPS lists the classes that still differ; the check fails for any other
difference, and for a listed class that has become correct.
"""
import argparse
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'phase4/scripts'))
import build_msvc

KNOWN_GAPS = set('''
CDHtmlEventSink CDockablePane CDockingManager CMDIChildWndEx CMDIFrameWndEx CMFCHeaderCtrl
CMFCPropertyGridCtrl CMFCPropertyGridProperty CMFCStatusBar CMFCTasksPaneTask
CMFCTasksPaneTaskGroup COleMessageFilter COleObjectFactory COleTemplateServer
'''.split())

PUBLIC = '''afxwin afxext afxcmn afxole afxodlgs afxdisp afxcontrolbars afxhtml afxinet afxsock afxdb
afxmt afxtempl afxcview afxrich afxdlgs afxpriv afxdhtml afxtaskdialog afxrendertarget
afxanimationcontroller'''.split()


def classes(folder):
    names = set()
    for header in folder.glob('*.h'):
        names.update(re.findall(
            r'^(?:class|struct)\s+(?:AFX_NOVTABLE\s+|__declspec\([^)]*\)\s*)?(C\w+|_?AFX_\w+)[^;{()]*\{',
            header.read_text(errors='replace'), re.M))
    return names


def sizes(folder, name, includes, names, command, env):
    """Return the size of each class; classes hidden by the headers are left out."""
    names = sorted(names)
    source = folder / (name + '.cpp')
    while True:
        lines = [f'#include "{header}"' for header in includes]
        lines += [f'extern "C" const int size_{item} = sizeof({item});' for item in names]
        source.write_text('\n'.join(lines) + '\n')
        listing = folder / (name + '.asm')
        result = subprocess.run([*command, '/c', '/FA', '/Fa' + str(listing), '/Fo' + str(folder / (name + '.obj')),
                                 '--', str(source)], env=env, capture_output=True, text=True, errors='replace')
        if not result.returncode:
            break
        failed = {names[int(line) - len(includes) - 1]
                  for line in re.findall(re.escape(source.name) + r'[(:](\d+)', result.stdout + result.stderr)
                  if int(line) > len(includes)}
        if not failed:
            sys.exit(result.stdout + result.stderr)
        names = [item for item in names if item not in failed]
    text = listing.read_text(errors='replace')
    return {item: int(size) for item, size in re.findall(r'^size_(\w+):\s*\n\s*\.long\s+(\d+)', text, re.M)}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--sdk', type=Path, required=True, help='folder with VC and Windows Kits')
    parser.add_argument('--compiler', default='clang-cl')
    args = parser.parse_args()
    flags, _ = build_msvc.compile_flags(args.sdk, args.compiler)
    public = build_msvc.latest(args.sdk / 'VC/Tools/MSVC') / 'atlmfc/include'
    own = ROOT / 'include/openmfc'
    env = dict(os.environ, CL='/D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH')
    base = [args.compiler, '/w', '-ferror-limit=0']
    system = [flag for flag in flags if not flag.startswith(('/DOPENMFC', '/FI')) and
              flag not in ('/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'phase4/src'))]
    names = classes(public) & classes(own)
    with tempfile.TemporaryDirectory() as folder:
        folder = Path(folder)
        expected = sizes(folder, 'public', [item + '.h' for item in PUBLIC], names,
                         [*base, *system, '/I' + str(public), '/D_AFXDLL'], env)
        actual = sizes(folder, 'own', ['openmfc/afxwin.h'] + ['openmfc/' + header.name for header in sorted(own.glob('afx*.h'))],
                       names, [*base, *flags, '/DOPENMFC_APPCORE_IMPL'], env)
    compared = expected.keys() & actual.keys()
    if len(compared) < 250:
        sys.exit(f'only {len(compared)} classes could be compared')
    different = {item for item in compared if expected[item] != actual[item]}
    for item in sorted(different):
        print(f'{item}: {actual[item]} bytes, {expected[item]} in the public headers'
              f'{" (known)" if item in KNOWN_GAPS else ""}')
    corrected = (KNOWN_GAPS & compared) - different
    for item in sorted(corrected):
        print(f'{item}: correct now, remove it from KNOWN_GAPS')
    unexpected = different - KNOWN_GAPS
    print(f'{len(compared) - len(different)} classes match, {len(different)} differ ({len(unexpected)} unexpected)')
    return 1 if unexpected or corrected else 0


if __name__ == '__main__':
    sys.exit(main())
