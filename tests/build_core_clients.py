#!/usr/bin/env python3
"""Build and run the tests of strings, objects, arrays, dispatch and application state."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess

import production_library

ROOT = Path(__file__).resolve().parent.parent
# These use the DLL like an application does.
CLIENTS = ('cstring', 'carray_removeat', 'ole_dispatch', 'ole_dispatch_exception', 'ole_dispatch_integration')
# These derive classes with the macros of include/openmfc, which describe the
# inside of the library, so they link its objects.
INTERNAL = ('cobject', 'cwnd', 'core_app')


def latest(path):
    names = [p for p in path.iterdir() if p.name.replace('.', '').isdigit()]
    return max(names, key=lambda p: [int(n) for n in p.name.split('.')])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--compiler', default='cl' if os.name == 'nt' else 'clang-cl')
    parser.add_argument('--sdk', type=Path)
    parser.add_argument('--build', type=Path, required=True)
    production_library.add_argument(parser)
    args = parser.parse_args()
    if not args.library:
        parser.error('--library is required; openmfc.dll and openmfc.lib are taken from its directory')
    out = args.build.resolve()
    out.mkdir(parents=True, exist_ok=True)
    production = args.library.resolve().parent
    shutil.copy2(production / 'openmfc.dll', out / 'openmfc.dll')
    system, libraries = [], []
    if args.sdk:
        vc = latest(args.sdk / 'VC/Tools/MSVC')
        sdk = latest(args.sdk / 'Windows Kits/10/Include')
        system = ['/I' + str(p) for p in [vc / 'include', *[sdk / n for n in ('ucrt', 'um', 'shared')]]]
        libraries = ['/LIBPATH:' + str(p) for p in
                     [vc / 'lib/x64', *[args.sdk / 'Windows Kits/10/Lib' / sdk.name / n / 'x64' for n in ('ucrt', 'um')]]]
        for name in ('vcruntime140.dll', 'vcruntime140_1.dll', 'msvcp140.dll'):
            for runtime in (args.sdk / 'VC/Redist/MSVC').glob('*/x64/Microsoft.VC*.CRT/' + name):
                shutil.copy2(runtime, out / name)
    env = {'WINEDEBUG': '-all', 'WINEDLLOVERRIDES': 'vcruntime140,vcruntime140_1,msvcp140=n', **os.environ}

    def run(*command, **options):
        subprocess.run([str(part) for part in command], check=True, cwd=out, env=env, **options)

    for name in CLIENTS + INTERNAL:
        test = 'test_' + name
        client = name in CLIENTS
        run(args.compiler, '/nologo', '/EHsc', '/MD', '/std:c++17', '/W0', '/DUNICODE', '/D_UNICODE', '/DNOMINMAX',
            '/D_AFXDLL' if client else '/DOPENMFC_APPCORE_IMPL', *system, '/I' + str(ROOT / 'include'),
            '/c', ROOT / 'tests' / (test + '.cpp'), '/Fo' + str(out / (test + '.obj')))
        inputs = ([str(production / 'openmfc.lib'), 'kernel32.lib', 'user32.lib', 'ole32.lib', 'oleaut32.lib']
                  if client else production_library.link_arguments(args))
        response = out / (test + '.rsp')
        response.write_text('\n'.join('"' + part + '"' for part in [
            '/nologo', '/SUBSYSTEM:CONSOLE', '/OUT:' + test + '.exe', *libraries, test + '.obj', *inputs]))
        run('link' if os.name == 'nt' else 'lld-link', '@' + str(response))
        run(*([] if os.name == 'nt' else ['wine']), out / (test + '.exe'), timeout=60)
        print(test + ' passed', flush=True)


if __name__ == '__main__':
    main()
