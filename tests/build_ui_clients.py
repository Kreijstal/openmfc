#!/usr/bin/env python3
"""Build and run independent x64 clients against a production OpenMFC DLL."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'phase4/scripts'))
import build_msvc

SDK_CLIENTS = ('common_dialogs', 'app_runtime', 'property_sheets', 'internet_files', 'cfilefind_times_logic', 'sockets',
               'featurepack_graphics', 'featurepack_tabs', 'featurepack_visual', 'featurepack_controls',
               'featurepack_colors', 'frame_menu', 'featurepack_customization', 'featurepack_image_editor', 'winapp_ex', 'context_menus', 'featurepack_menus',
               'featurepack_alerts', 'window_controls', 'ole_sites', 'ole_enumerators', 'ole_control', 'ole_binding',
               'animation', 'rich_edit', 'view_stubs', 'html_editor', 'ole_dialogs', 'ole_storage', 'ole_links', 'ole_server', 'list_positions',
               'settings_store', 'document_templates', 'document_preview', 'user_tools',
               'caption_bar', 'toolbar_state', 'outlook_pane', 'ole_control_state', 'office_visuals',
               'preview_view', 'ole_ip_frames', 'mdi_frames', 'plain_objects', 'ribbon_objects', 'message_maps', 'application_basics', 'frame_docking', 'document_saving', 'class_tables', 'overrides', 'window_input', 'core_classes', 'ole_document_objects', 'ole_connections', 'control_dialogs', 'prop_exchange', 'property_set', 'windows_dialog', 'printer_defaults', 'customize_pages', 'app_services', 'document_opening', 'client_item', 'async_moniker_file', 'in_place_frame', 'frames_ex', 'archive_exchange', 'active_document', 'property_set_font', 'property_bag', 'mdi_keys', 'container_frame', 'property_page', 'palette_windowless_dc', 'metafile_dc', 'dispatch_driver', 'mdi_frame_ex', 'frame_windows', 'mdi_groups', 'bar_state', 'rebar', 'dock_context', 'resize_bar', 'print_preview', 'rich_edit_stream', 'view_basics', 'html_edit_view', 'document_recovery', 'tooltip_rebar', 'menu_images', 'tabbed_pane', 'docking_layout', 'property', 'ole_document', 'document_closing', 'dialogs', 'number_fields', 'office2003_look', 'ole_server_doc', 'pane_dialog', 'docking_windows', 'tab_group', 'status_bar', 'classic_status_bar', 'classic_toolbar', 'toolbar_combo', 'toolbar_control_commands', 'toolbar_edit_box', 'toolbar_date_time', 'pane_divider', 'toolbar_buttons', 'toolbar_images', 'pane_frame', 'toolbar_edits', 'pane_container', 'pane_containers', 'dockable_pane', 'docking_manager', 'multi_pane_frame', 'dock_site', 'popup_menu', 'visual_manager', 'tabs', 'pane_docking', 'outlook_bar', 'property_set_exchange', 'exports', 'runtime_basics', 'property_grid', 'html_hosting', 'app_recovery', 'popup_menu_bar', 'tasks_pane', 'data_exchange', 'dialog_menus', 'dock_bar', 'customize_dialog', 'ribbon_info', 'officexp_look', 'frame_impl', 'toolbar', 'masked_edit', 'drawing_manager', 'base_pane', 'control_site', 'control_bars', 'splitter', 'recordset_exchange', 'direct2d')
CLIENTS = SDK_CLIENTS + ('docking_stubs', 'frame_stubs', 'propertygrid_stubs', 'ribbon_stubs', 'ribbon_xml',
                         'global_ribbon_elements_rtti_logic', 'dhtml_events')

# Microsoft's CContextMenuManager::LoadState sometimes reads beyond a button and
# crashes, and ole_binding and customize_pages crash there at random for an
# unknown reason, the latter inside a window procedure (0xc000041d). The
# reference run repeats these clients. Runs with OpenMFC never repeat.
UNSTABLE_REFERENCE = ('context_menus', 'ole_binding', 'customize_pages')
CRASHES = ('exit code 0xc0000005', 'exit code 0xc000041d')


def open_windows(process_id):
    """The texts of the visible windows of a program, to tell what it waits for."""
    import ctypes
    from ctypes import wintypes
    user32 = ctypes.WinDLL('user32')
    visit = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    lines = []

    def describe(window, indent):
        name, text = ctypes.create_unicode_buffer(128), ctypes.create_unicode_buffer(256)
        user32.GetClassNameW(window, name, 128)
        # Unlike WM_GETTEXT, this does not wait for the program.
        user32.InternalGetWindowText(window, text, 256)
        lines.append(f'{indent}{name.value} "{text.value}"')

    def child(window, _):
        describe(window, '    ')
        return True

    def top(window, _):
        owner = wintypes.DWORD()
        user32.GetWindowThreadProcessId(window, ctypes.byref(owner))
        if owner.value == process_id and user32.IsWindowVisible(window):
            describe(window, '  ')
            user32.EnumChildWindows(window, visit(child), 0)
        return True

    user32.EnumWindows(visit(top), 0)
    return lines


def run_client(command, out, env):
    """None, or the reason why the program failed."""
    process = subprocess.Popen(command, cwd=out, env=env)
    try:
        code = process.wait(timeout=90)
    except subprocess.TimeoutExpired:
        if os.name == 'nt':
            print('Windows of the program:', *open_windows(process.pid), sep='\n', flush=True)
        process.kill()
        process.wait()
        return 'did not end within 90 seconds'
    return f'exit code {code:#x}' if code else None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, required=True, help='directory containing openmfc.dll and openmfc.lib')
    parser.add_argument('--sdk', type=Path, help='msvc-wine SDK with ATL/MFC installed')
    parser.add_argument('--compiler', default='cl' if os.name == 'nt' else 'clang-cl')
    parser.add_argument('--client', choices=CLIENTS, action='append', help='run only the specified client')
    parser.add_argument('--reference', action='store_true', help='run SDK clients against mfc140u')
    args = parser.parse_args()
    out = args.build.resolve()
    out.mkdir(parents=True, exist_ok=True)
    sdk = args.sdk.resolve() if args.sdk else None
    clients = args.client or (SDK_CLIENTS if args.reference else CLIENTS)
    if args.reference and set(clients) - set(SDK_CLIENTS):
        parser.error('Only SDK clients can use the Microsoft import library.')
    if not args.reference and not (out / 'openmfc.dll').is_file():
        parser.error('Build the production DLL in --build first.')

    flags, libraries = build_msvc.compile_flags(sdk, args.compiler)
    # No OpenMFC headers or forced includes. SDK clients get their ABI
    # declarations from the SDK and the other clients use GetProcAddress.
    flags = [flag for flag in flags if not flag.startswith(('/DOPENMFC', '/FI'))
             and flag not in ('/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'phase4/src'))]
    if sdk and set(clients).intersection(SDK_CLIENTS):
        mfc = build_msvc.latest(sdk / 'VC/Tools/MSVC') / 'atlmfc'
        flags.append('/I' + str(mfc / 'include'))
        libraries.append(mfc / 'lib/x64')

    env = os.environ.copy()
    runner = []
    if os.name != 'nt':
        if sdk:
            redist = sdk / 'VC/Redist/MSVC'
            patterns = ['Microsoft.VC*.CRT/*.dll']
            if args.reference:
                patterns.append('Microsoft.VC*.MFC/mfc140u.dll')
            for pattern in patterns:
                for library in redist.glob('*/x64/' + pattern):
                    shutil.copy2(library, out / library.name)
        env.setdefault('WINEDLLOVERRIDES', 'msvcp140,vcruntime140,vcruntime140_1,mfc140u=n;mscoree,mshtml=')
        env.setdefault('WINEDEBUG', '-all')
        runner = (['xvfb-run', '-a'] if not env.get('DISPLAY') else []) + ['wine']

    if os.name == 'nt' and args.reference:
        for library in Path(os.environ['VCToolsRedistDir']).glob('x64/Microsoft.VC*.MFC/mfc140u.dll'):
            shutil.copy2(library, out / library.name)

    failures = []
    for client in clients:
        source = ROOT / 'tests' / f'test_{client}.cpp'
        name = source.stem + ('_reference' if args.reference else '')
        obj = out / (name + '.obj')
        exe = out / (name + '.exe')
        options = flags.copy()
        libs = ['kernel32.lib', 'user32.lib', 'gdi32.lib', 'comctl32.lib', 'comdlg32.lib',
                'shell32.lib', 'ole32.lib', 'oleaut32.lib', 'uuid.lib', 'advapi32.lib']
        if client.startswith('featurepack_') or client in (
                'frame_menu', 'winapp_ex', 'context_menus', 'document_templates', 'view_stubs',
                'settings_store', 'user_tools',
                'caption_bar', 'toolbar_state', 'outlook_pane', 'ole_control_state', 'office_visuals',
                'preview_view', 'ole_ip_frames', 'mdi_frames', 'plain_objects', 'ribbon_objects', 'message_maps', 'application_basics', 'frame_docking', 'document_saving', 'class_tables', 'overrides', 'window_input', 'core_classes', 'ole_document_objects', 'ole_connections', 'control_dialogs', 'prop_exchange', 'property_set', 'windows_dialog', 'printer_defaults', 'customize_pages', 'app_services', 'document_opening', 'client_item', 'async_moniker_file', 'in_place_frame', 'frames_ex', 'archive_exchange', 'active_document', 'property_set_font', 'property_bag', 'mdi_keys', 'container_frame', 'property_page', 'palette_windowless_dc', 'metafile_dc', 'dispatch_driver', 'mdi_frame_ex', 'frame_windows', 'mdi_groups', 'bar_state', 'rebar', 'dock_context', 'resize_bar', 'print_preview', 'rich_edit_stream', 'view_basics', 'html_edit_view', 'document_recovery', 'tooltip_rebar', 'menu_images', 'tabbed_pane', 'docking_layout', 'property', 'ole_document', 'document_closing', 'dialogs', 'number_fields', 'office2003_look', 'ole_server_doc', 'pane_dialog', 'docking_windows', 'tab_group', 'status_bar', 'classic_status_bar', 'classic_toolbar', 'toolbar_combo', 'toolbar_control_commands', 'toolbar_edit_box', 'toolbar_date_time', 'pane_divider', 'toolbar_buttons', 'toolbar_images', 'pane_frame', 'toolbar_edits', 'pane_container', 'pane_containers', 'dockable_pane', 'docking_manager', 'multi_pane_frame', 'dock_site', 'popup_menu', 'visual_manager', 'tabs', 'pane_docking', 'outlook_bar', 'property_set_exchange', 'exports', 'runtime_basics', 'property_grid', 'html_hosting', 'app_recovery', 'popup_menu_bar', 'tasks_pane', 'data_exchange', 'dialog_menus', 'dock_bar', 'customize_dialog', 'ribbon_info', 'officexp_look', 'frame_impl', 'toolbar', 'masked_edit', 'drawing_manager', 'base_pane', 'control_site', 'control_bars', 'splitter', 'recordset_exchange', 'direct2d'):
            libs.extend(['gdiplus.lib', 'oleacc.lib'])
        if client in ('featurepack_visual', 'office2003_look'):
            libs.append('uxtheme.lib')
        if client == 'sockets':
            libs.append('ws2_32.lib')
        if client in ('internet_files', 'core_classes', 'ole_document_objects', 'ole_connections', 'control_dialogs', 'prop_exchange', 'property_set', 'windows_dialog', 'printer_defaults', 'customize_pages', 'app_services', 'document_opening', 'client_item', 'async_moniker_file', 'in_place_frame', 'frames_ex', 'archive_exchange', 'active_document', 'property_set_font', 'property_bag', 'mdi_keys', 'container_frame', 'property_page', 'palette_windowless_dc', 'metafile_dc', 'dispatch_driver', 'mdi_frame_ex', 'frame_windows', 'mdi_groups', 'bar_state', 'rebar', 'dock_context', 'resize_bar', 'print_preview', 'rich_edit_stream', 'view_basics', 'html_edit_view', 'document_recovery', 'tooltip_rebar', 'menu_images', 'tabbed_pane', 'docking_layout', 'property', 'ole_document', 'document_closing', 'dialogs', 'number_fields', 'office2003_look', 'ole_server_doc', 'pane_dialog', 'docking_windows', 'tab_group', 'status_bar', 'classic_status_bar', 'classic_toolbar', 'toolbar_combo', 'toolbar_control_commands', 'toolbar_edit_box', 'toolbar_date_time', 'pane_divider', 'toolbar_buttons', 'toolbar_images', 'pane_frame', 'toolbar_edits', 'pane_container', 'pane_containers', 'dockable_pane', 'docking_manager', 'multi_pane_frame', 'dock_site', 'popup_menu', 'visual_manager', 'tabs', 'pane_docking', 'outlook_bar', 'property_set_exchange', 'exports', 'runtime_basics', 'property_grid', 'html_hosting', 'app_recovery', 'popup_menu_bar', 'tasks_pane', 'data_exchange', 'dialog_menus', 'dock_bar', 'customize_dialog', 'ribbon_info', 'officexp_look', 'frame_impl', 'toolbar', 'masked_edit', 'drawing_manager', 'base_pane', 'control_site', 'control_bars', 'splitter', 'recordset_exchange', 'direct2d'):
            libs.append('wininet.lib')
        if client in SDK_CLIENTS:
            options.append('/D_AFXDLL')
            libs.extend(['mfc140u.lib' if args.reference else 'openmfc.lib', 'atls.lib'])
        print(f'Building and running {name}', flush=True)
        try:
            subprocess.run(build_msvc.compile_command(source, obj, args.compiler, options),
                           cwd=out, env=env, check=True)
            # Tooltips of the feature pack need version 6 of the common controls.
            manifest = ['/manifest:embed', "/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' "
                        "version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'",
                        ] if client in ('caption_bar', 'featurepack_menus') else []
            subprocess.run(['link' if os.name == 'nt' else 'lld-link', '/nologo', '/subsystem:console', *manifest,
                            '/opt:ref', '/out:' + str(exe), *['/libpath:' + str(p) for p in libraries],
                            str(obj), *libs], cwd=out, env=env, check=True)
        except subprocess.CalledProcessError:
            reason = 'does not build'
        else:
            reason = run_client([*runner, str(exe)], out, env)
            for _ in range(3):
                if not (args.reference and client in UNSTABLE_REFERENCE and reason in CRASHES):
                    break
                print(f'{name}: {reason} in the Microsoft DLL, running it again', flush=True)
                reason = run_client([*runner, str(exe)], out, env)
        if reason:
            failures.append(f'FAILED {name}: {reason}')
            print(failures[-1], flush=True)
    print(f'{len(clients) - len(failures)} of {len(clients)} clients passed', *failures, sep='\n', flush=True)
    return 1 if failures else 0


if __name__ == '__main__':
    sys.exit(main())
