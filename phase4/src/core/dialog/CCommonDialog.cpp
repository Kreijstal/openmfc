// CCommonDialog and the hook procedure of the common dialogs of Windows.
#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcoreSupport.h"
#include "openmfc/afxstat_.h"

#include <commdlg.h>
#include <dlgs.h>

extern "C" INT_PTR CALLBACK impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

// Symbol: ?OnOK@CCommonDialog@@MEAAXXZ
// Ordinal: 10703
extern "C" void MS_ABI impl__OnOK_CCommonDialog__MEAAXXZ(void* pThis) {
    // Windows owns the dialog and closes it.
    auto* dialog = static_cast<CDialog*>(pThis);
    if (dialog->UpdateData(TRUE)) dialog->Default();
}
// Symbol: ?OnCancel@CCommonDialog@@MEAAXXZ
// Ordinal: 8730
extern "C" void MS_ABI impl__OnCancel_CCommonDialog__MEAAXXZ(void* pThis) {
    static_cast<CDialog*>(pThis)->Default();
}
// Symbol: ?OnPaint@CCommonDialog@@IEAAXXZ
// Ordinal: 10724
extern "C" void MS_ABI impl__OnPaint_CCommonDialog__IEAAXXZ(CDialog* pThis) {
    pThis->Default();
}
// Symbol: ?OnHelpInfo@CCommonDialog@@IEAAHPEAUtagHELPINFO@@@Z
// Ordinal: 10082
extern "C" int MS_ABI impl__OnHelpInfo_CCommonDialog__IEAAHPEAUtagHELPINFO___Z(
    void* pThis, HELPINFO* pHelpInfo) {
    (void)pHelpInfo;             // the common dialogs have a help of their own
    return static_cast<int>(static_cast<CDialog*>(pThis)->Default());
}

namespace {
constexpr UINT helpCommand = 0xE146;       // ID_HELP

struct ColorDialog : CColorDialog {
    using CColorDialog::OnColorOK;
};
struct FileDialog : CFileDialog {
    using CFileDialog::OnFileNameOK;
    using CFileDialog::OnLBSelChangedNotify;
    using CFileDialog::OnShareViolation;
    using CFileDialog::m_pofnTemp;
    using CFileDialog::m_pOFN;
};

// Messages of the file dialog without OFN_EXPLORER. The other one sends WM_NOTIFY instead.
UINT_PTR NotifyFileDialog(FileDialog& dialog, UINT message, WPARAM wParam, LPARAM lParam) {
    static const UINT fileOk = ::RegisterWindowMessageW(FILEOKSTRINGW);
    static const UINT selectionChanged = ::RegisterWindowMessageW(LBSELCHSTRINGW);
    static const UINT shareViolation = ::RegisterWindowMessageW(SHAREVISTRINGW);
    if (message == shareViolation) return dialog.OnShareViolation(reinterpret_cast<const wchar_t*>(lParam));
    if (message == selectionChanged) {
        dialog.OnLBSelChangedNotify(static_cast<UINT>(wParam), LOWORD(lParam), HIWORD(lParam));
    } else if (message == fileOk) {
        dialog.m_pofnTemp = reinterpret_cast<OPENFILENAMEW*>(lParam);
        const UINT_PTR rejected = dialog.OnFileNameOK();
        dialog.m_pofnTemp = nullptr;
        return rejected;
    }
    return 0;
}
}

extern "C" UINT_PTR CALLBACK impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z(
    HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (!hwnd) return 0;
    // The dialog can be created without the hook that attaches other windows.
    auto* state = AfxGetThreadState();
    if (state->m_pAlternateWndInit && !CWnd::FromHandlePermanent(hwnd)) {
        CWnd* window = state->m_pAlternateWndInit;
        state->m_pAlternateWndInit = nullptr;
        window->SubclassWindow(hwnd);
    }

    if (message == WM_INITDIALOG)
        return static_cast<UINT_PTR>(impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(hwnd, message, wParam, lParam));
    static const UINT help = ::RegisterWindowMessageW(HELPMSGSTRINGW);
    if (message == help || (message == WM_COMMAND && LOWORD(wParam) == pshHelp)) {
        ::SendMessageW(hwnd, WM_COMMAND, helpCommand, 0);
        return TRUE;
    }

    auto* dialog = static_cast<CWnd*>(CWnd::FromHandlePermanent(hwnd));
    if (!dialog) return 0;
    static const UINT colorOk = ::RegisterWindowMessageW(COLOROKSTRINGW);
    if (message == colorOk && dialog->IsKindOf(CColorDialog::GetThisClass()))
        return static_cast<ColorDialog*>(static_cast<CColorDialog*>(dialog))->OnColorOK();
    if (dialog->IsKindOf(CFileDialog::GetThisClass())) {
        auto& file = *static_cast<FileDialog*>(static_cast<CFileDialog*>(dialog));
        if (!(file.m_pOFN->Flags & OFN_EXPLORER)) return NotifyFileDialog(file, message, wParam, lParam);
    }
    return 0;
}
