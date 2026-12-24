#!/usr/bin/env python3
"""Build and run the Direct2D drawing and resource tests against the production objects."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess

import production_library

ROOT = Path(__file__).resolve().parent.parent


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
        parser.error('--library is required')
    out = args.build.resolve()
    out.mkdir(parents=True, exist_ok=True)
    linker = 'link' if os.name == 'nt' else 'lld-link'
    resource_compiler = 'rc' if os.name == 'nt' else 'llvm-rc'
    system, libraries = [], []
    atl = Path(os.environ.get('VCToolsInstallDir', '')) / 'atlmfc'
    if args.sdk:
        vc = latest(args.sdk / 'VC/Tools/MSVC')
        sdk = latest(args.sdk / 'Windows Kits/10/Include')
        system = ['/I' + str(p) for p in [vc / 'include', *[sdk / n for n in ('ucrt', 'um', 'shared')]]]
        atl = vc / 'atlmfc'
        libraries = ['/LIBPATH:' + str(p) for p in
                     [vc / 'lib/x64', *[args.sdk / 'Windows Kits/10/Lib' / sdk.name / n / 'x64' for n in ('ucrt', 'um')]]]
        for name in ('vcruntime140.dll', 'vcruntime140_1.dll'):
            for runtime in (args.sdk / 'VC/Redist/MSVC').glob('*/x64/Microsoft.VC*.CRT/' + name):
                shutil.copy2(runtime, out / name)
    env = {'WINEDEBUG': '-all', 'WINEDLLOVERRIDES': 'vcruntime140,vcruntime140_1=n', **os.environ}

    def run(*command, **options):
        subprocess.run([str(part) for part in command], check=command[0] != 'wine', cwd=out, env=env, **options)

    def execute(name):
        run(*([] if os.name == 'nt' else ['wine']), out / name, timeout=240)

    # The fixtures that the tests load as resources.
    for name in ('typelib_cache_fixture', 'database_exception_fixture'):
        if name == 'typelib_cache_fixture':
            idl = ROOT / 'tests' / (name + '.idl')
            run('midl', '/nologo', '/env', 'x64', '/tlb', name + '.tlb', idl)   # msvc-wine has it too
        script = ROOT / 'tests' / (name + '.rc')
        if os.name != 'nt':   # llvm-rc searches the directory of the script
            script = Path(shutil.copy2(script, out / script.name))
        run(resource_compiler, '/nologo', '/fo', name + '.res', script)
    run(linker, '/nologo', '/dll', '/noentry', '/machine:x64', '/out:database_exception_fixture.dll',
        'database_exception_fixture.res')

    # Strings of the public ATL headers, for comparisons.
    run(args.compiler, '/nologo', '/EHs', '/MT', '/std:c++17', '/W0', *system, '/I' + str(atl / 'include'),
        '/c', ROOT / 'tests/native_string_fixture.cpp', '/Fonative_string_fixture.obj')
    run(linker, '/nologo', '/DLL', '/OUT:native_string_fixture.dll', *libraries, '/LIBPATH:' + str(atl / 'lib/x64'),
        'native_string_fixture.obj', 'user32.lib', 'advapi32.lib', 'ole32.lib')

    flags = ['/nologo', '/EHs', '/MD', '/std:c++17', '/Gy', '/Gw', '/W0', '/DUNICODE', '/D_UNICODE',
             '/DNOMINMAX', '/D_WIN32_WINNT=0x0601', *system,
             '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'phase4/src')]
    for name, resources in (('test_rendertarget_drawing', []),
                            ('test_d2d_resources', ['typelib_cache_fixture.res'])):
        run(args.compiler, *flags, '/c', ROOT / 'tests' / (name + '.cpp'), '/Fo' + str(out / (name + '.obj')))
        response = out / (name + '.rsp')
        response.write_text('\n'.join('"' + part + '"' for part in [
            '/nologo', '/SUBSYSTEM:CONSOLE', '/OPT:REF', '/MAP:' + name + '.map', '/OUT:' + name + '.exe', *libraries,
            name + '.obj', *resources, *production_library.link_arguments(args)]))
        run(linker, '@' + str(response))
        execute(name + '.exe')


if __name__ == '__main__':
    main()
