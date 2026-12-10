// CCommonDialog — OpenMFC implementation.
// Sources: dlgcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcoreSupport.h"

extern "C" int MS_ABI impl__UpdateData_CWnd__QEAAHH_Z(CWnd* pThis, int save);
extern "C" LONGLONG MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);

// CCommonDialog is absent from include/openmfc; retail afxdlgs.h:105-117
// declares it as a fieldless CDialog-derived class. These handlers touch no
// CCommonDialog fields; pin the CWnd/CDialog base sizes used by the thunks.
static_assert(sizeof(CWnd) == 0xe8 && sizeof(CDialog) == 0x130,
              "retail CCommonDialog CWnd/CDialog base layout");

// Symbol: ?OnOK@CCommonDialog@@MEAAXXZ
// Ordinal: 10703
extern "C" void MS_ABI impl__OnOK_CCommonDialog__MEAAXXZ(void* pThis) {
    // Retail mfc140u.dll (Unicode), RVA 0x207b80: call UpdateData(TRUE),
    // then call Default only when the update succeeds.
    CWnd* pWnd = reinterpret_cast<CWnd*>(pThis);
    if (impl__UpdateData_CWnd__QEAAHH_Z(pWnd, TRUE)) {
        (void)impl__Default_CWnd__IEAA_JXZ(pWnd);
    }
}
// Symbol: ?OnCancel@CCommonDialog@@MEAAXXZ
// Ordinal: 8730
extern "C" void MS_ABI impl__OnCancel_CCommonDialog__MEAAXXZ(void* pThis) {
    // Retail mfc140u.dll (Unicode), ordinal 8730 at RVA 0xda30: this shared
    // entry tail-jumps to CWnd::Default.
    (void)impl__Default_CWnd__IEAA_JXZ(reinterpret_cast<CWnd*>(pThis));
}
// Symbol: ?OnPaint@CCommonDialog@@IEAAXXZ
// Ordinal: 10724
extern "C" void MS_ABI impl__OnPaint_CCommonDialog__IEAAXXZ(CDialog* pThis) {
    // Retail mfc140u.dll (Unicode), ordinal 10724 shares RVA 0xda30 with
    // OnCancel and tail-jumps to CWnd::Default.
    (void)impl__Default_CWnd__IEAA_JXZ(reinterpret_cast<CWnd*>(pThis));
}
// Symbol: ?OnHelpInfo@CCommonDialog@@IEAAHPEAUtagHELPINFO@@@Z
// Ordinal: 10082
extern "C" int MS_ABI impl__OnHelpInfo_CCommonDialog__IEAAHPEAUtagHELPINFO___Z(
    void* pThis, HELPINFO* pHelpInfo) {
    (void)pHelpInfo;
    // Retail mfc140u.dll (Unicode), RVA 0x207bb0: return whether CWnd::Default
    // returns a nonzero result.
    return impl__Default_CWnd__IEAA_JXZ(reinterpret_cast<CWnd*>(pThis)) != 0 ? TRUE : FALSE;
}

#include "detail/OleDialogAbi.h"
#include "openmfc/afxstat_.h"
extern "C" CWnd* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" BOOL MS_ABI impl__SubclassWindow_CWnd__QEAAHPEAUHWND_____Z(CWnd*,HWND);
extern "C" INT_PTR CALLBACK impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(HWND,UINT,WPARAM,LPARAM);

UINT openmfcCommDlgSetRGBMessage=0;

// Internal common-dialog hook, retail 0x207940. The creation hook owns the
// pending CWnd; bind it before WM_INITDIALOG reaches the virtual override.
extern "C" UINT_PTR CALLBACK impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z(
    HWND hwnd,UINT message,WPARAM w,LPARAM l) {
    if (!hwnd) return 0;
    auto* thread=AfxGetThreadState();
    if (!thread) AfxThrowInvalidArgException();
    CWnd* window=impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(hwnd);
    if (thread->m_pWndInit && !window) {
        window=thread->m_pWndInit;
        impl__SubclassWindow_CWnd__QEAAHPEAUHWND_____Z(window,hwnd);
        thread->m_pWndInit=nullptr;
    }
    static UINT help=0,colorOK=0,listChange=0,shareViolation=0,fileOK=0;
    if (message==WM_INITDIALOG) {
        listChange=RegisterWindowMessageW(LBSELCHSTRINGW);
        shareViolation=RegisterWindowMessageW(SHAREVISTRINGW);
        fileOK=RegisterWindowMessageW(FILEOKSTRINGW);
        colorOK=RegisterWindowMessageW(COLOROKSTRINGW);
        help=RegisterWindowMessageW(HELPMSGSTRINGW);
        openmfcCommDlgSetRGBMessage=RegisterWindowMessageW(SETRGBSTRINGW);
        return impl__AfxDlgProc__YA_JPEAUHWND____I_K_J_Z(hwnd,message,w,l);
    }
    if (message==help || (message==WM_COMMAND && LOWORD(w)==0x40e)) {
        ::SendMessageW(hwnd,WM_COMMAND,0xe146,0);
        return TRUE;
    }
    if(message>=0xc000 && window) {
        if(window->IsKindOf(CFileDialog::GetThisClass())) {
            auto* ofn=*reinterpret_cast<OPENFILENAMEW**>(reinterpret_cast<BYTE*>(window)+0x130);
            if(ofn && reinterpret_cast<UINT_PTR>(ofn)>0xffff && (ofn->Flags&OFN_EXPLORER))return 0;
        }
        if(message==shareViolation)return openmfc::ole_dialog_abi::Call<102,UINT>(window,reinterpret_cast<const wchar_t*>(l));
        if(message==fileOK) {
            auto** current=reinterpret_cast<void**>(reinterpret_cast<BYTE*>(window)+0x570);
            *current=reinterpret_cast<void*>(l);
            int result=openmfc::ole_dialog_abi::Call<103,BOOL>(window);
            *current=nullptr;return result;
        }
        if(message==listChange) {
            openmfc::ole_dialog_abi::Call<104,void>(window,static_cast<UINT>(w),static_cast<UINT>(LOWORD(l)),static_cast<UINT>(HIWORD(l)));
            return 0;
        }
    }
    if (message==colorOK && window)
        return openmfc::ole_dialog_abi::Call<101,BOOL>(window);
    return 0;
}
