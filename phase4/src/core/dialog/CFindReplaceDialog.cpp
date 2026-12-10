// CFindReplaceDialog — OpenMFC implementation.
// Sources: ctrl_ownerdraw.cpp, dlgcommon.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CtrlOwnerdrawSupport.h"
#include "detail/DlgcommonSupport.h"

#include "detail/OleDialogAbi.h"
extern "C" void MS_ABI impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(CWnd*);
extern "C" int MS_ABI impl__AfxUnhookWindowCreate__YAHXZ();
extern "C" UINT_PTR CALLBACK impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z(HWND, UINT, WPARAM, LPARAM);

// Symbol: ?GetRuntimeClass@CFindReplaceDialog@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CFindReplaceDialog__UEBAPEAUCRuntimeClass__XZ(
    const CFindReplaceDialog* pThis) {
    return CFindReplaceDialog::GetThisClass();
}
// Symbol: ?GetThisClass@CFindReplaceDialog@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFindReplaceDialog__SAPEAUCRuntimeClass__XZ() {
    return CFindReplaceDialog::GetThisClass();
}
// Symbol: ?PostNcDestroy@CFindReplaceDialog@@MEAAXXZ
extern "C" void MS_ABI impl__PostNcDestroy_CFindReplaceDialog__MEAAXXZ(CFindReplaceDialog* pThis) {
    if(pThis)openmfc::ole_dialog_abi::Call<1,void>(pThis,1u); // retail 0x20f410
}
// Symbol: ?Create@CFindReplaceDialog@@UEAAHHPEB_W0KPEAVCWnd@@@Z
int CFindReplaceDialog::Create(int bFindDialogOnly,
                               const wchar_t* lpszFindWhat,
                               const wchar_t* lpszReplaceWith,
                               unsigned long dwFlags,
                               CWnd* pParentWnd) {
    // Register the find/replace message if not already done
    if (s_nFindReplaceMsg == 0) {
        s_nFindReplaceMsg = RegisterWindowMessageW(FINDMSGSTRINGW);
    }

    // Copy initial strings
    if (lpszFindWhat != nullptr) {
        wcsncpy(m_szFindWhat, lpszFindWhat, 127);
        m_szFindWhat[127] = L'\0';
    }
    if (lpszReplaceWith != nullptr) {
        wcsncpy(m_szReplaceWith, lpszReplaceWith, 127);
        m_szReplaceWith[127] = L'\0';
    }

    // Setup the FINDREPLACE structure
    FINDREPLACEW* pfr = &m_fr;
    pfr->lStructSize = sizeof(FINDREPLACEW);
    m_nIDHelp=bFindDialogOnly?0x700a:0x700b;
    if(!pParentWnd) { auto* app=AfxGetApp(); if(app)pParentWnd=openmfc::ole_dialog_abi::Call<31,CWnd*>(app); }
    pfr->hwndOwner=pParentWnd?pParentWnd->m_hWnd:nullptr;
    pfr->hInstance = nullptr;
    pfr->Flags |= dwFlags;
    pfr->lpstrFindWhat = m_szFindWhat;
    pfr->lpstrReplaceWith = m_szReplaceWith;
    pfr->wFindWhatLen = sizeof(m_szFindWhat) / sizeof(wchar_t);
    pfr->wReplaceWithLen = sizeof(m_szReplaceWith) / sizeof(wchar_t);
    pfr->lCustData = reinterpret_cast<LPARAM>(this);  // Store 'this' for GetNotifier

    impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(this);
    HWND hDlg;
    if (bFindDialogOnly) {
        hDlg = FindTextW(pfr);
    } else {
        hDlg = ReplaceTextW(pfr);
    }

    if(!impl__AfxUnhookWindowCreate__YAHXZ())openmfc::ole_dialog_abi::Call<74,void>(this);
    return hDlg!=nullptr; // retail 0x20f430
}
CFindReplaceDialog::CFindReplaceDialog()
    : CCommonDialog() {
    openmfc::ole_dialog_abi::Install(this, g_retailVft_CFindReplaceDialog);
    memset(&m_fr, 0, sizeof(m_fr));
    // Retail 0x20f340 initializes only the first character in each buffer.
    m_szFindWhat[0] = m_szReplaceWith[0] = 0;
    m_fr.lStructSize = sizeof(m_fr);
    m_fr.lpfnHook = impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z;
    m_fr.Flags = FR_ENABLEHOOK;
    m_fr.lpstrFindWhat = m_szFindWhat;
}
// NOT-A-STUB: afxdlgs.h declares no derived destructor; CDialog owns window cleanup.
CFindReplaceDialog::~CFindReplaceDialog() {}

CString CFindReplaceDialog::GetFindString() const {
    return CString(m_szFindWhat);
}
CString CFindReplaceDialog::GetReplaceString() const {
    return CString(m_szReplaceWith);
}
int CFindReplaceDialog::SearchDown() const {
    const FINDREPLACEW* pfr = &m_fr;
    return (pfr->Flags & FR_DOWN) != 0;
}
int CFindReplaceDialog::FindNext() const {
    const FINDREPLACEW* pfr = &m_fr;
    return (pfr->Flags & FR_FINDNEXT) != 0;
}
int CFindReplaceDialog::MatchCase() const {
    const FINDREPLACEW* pfr = &m_fr;
    return (pfr->Flags & FR_MATCHCASE) != 0;
}
int CFindReplaceDialog::MatchWholeWord() const {
    const FINDREPLACEW* pfr = &m_fr;
    return (pfr->Flags & FR_WHOLEWORD) != 0;
}
int CFindReplaceDialog::ReplaceCurrent() const {
    const FINDREPLACEW* pfr = &m_fr;
    return (pfr->Flags & FR_REPLACE) != 0;
}
int CFindReplaceDialog::ReplaceAll() const {
    const FINDREPLACEW* pfr = &m_fr;
    return (pfr->Flags & FR_REPLACEALL) != 0;
}
int CFindReplaceDialog::IsTerminating() const {
    const FINDREPLACEW* pfr = &m_fr;
    return (pfr->Flags & FR_DIALOGTERM) != 0;
}
CFindReplaceDialog* CFindReplaceDialog::GetNotifier(LPARAM lParam) {
    FINDREPLACEW* pfr = reinterpret_cast<FINDREPLACEW*>(lParam);
    if (pfr != nullptr && pfr->lCustData != 0) {
        return reinterpret_cast<CFindReplaceDialog*>(pfr->lCustData);
    }
    return nullptr;
}
unsigned int CFindReplaceDialog::GetFindReplaceMessage() {
    if (s_nFindReplaceMsg == 0) {
        s_nFindReplaceMsg = RegisterWindowMessageW(FINDMSGSTRINGW);
    }
    return s_nFindReplaceMsg;
}

extern "C" void __cdecl openmfcDestroyCFindReplaceDialog(void* p) { static_cast<CFindReplaceDialog*>(p)->CFindReplaceDialog::~CFindReplaceDialog(); }
