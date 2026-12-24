#pragma once
#include <windows.h>
#include <commctrl.h>
namespace openmfc { namespace detail {
// Window, class-info and library wrappers share the module's cached activation
// context and preserve failed API last-error values.
struct WindowActivationState {
    BOOL cleanupStarted=FALSE;
    BOOL bypass=FALSE;
    BOOL unavailable=FALSE;
    HANDLE context=INVALID_HANDLE_VALUE;
};
extern WindowActivationState windowActivation;
BOOL InitializeWindowActivation();
BOOL ActivateWindowContext(ULONG_PTR*);
HWND ContextCreateWindow(CREATESTRUCTW);
HWND ContextCreateDialog(HINSTANCE, const DLGTEMPLATE*, HWND, DLGPROC);
INT_PTR ContextPropertySheet(const PROPSHEETHEADERW*);
HPROPSHEETPAGE ContextCreatePropertySheetPage(const PROPSHEETPAGEW*);
BOOL ContextDestroyPropertySheetPage(HPROPSHEETPAGE);
BOOL ContextMenuClassInfo(WNDCLASSEXW*);
HMODULE ContextLoadLibrary(const wchar_t*,HANDLE,DWORD);
} }
