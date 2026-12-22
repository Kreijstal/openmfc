// CFindReplaceDialog — OpenMFC implementation.
// Sources: ctrl_ownerdraw.cpp, dlgcommon.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CtrlOwnerdrawSupport.h"
#include "detail/DlgcommonSupport.h"

extern "C" UINT_PTR CALLBACK impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z(HWND, UINT, WPARAM, LPARAM);
extern "C" HWND MS_ABI impl__PreModal_CDialog__IEAAPEAUHWND____XZ(CDialog*);
extern "C" void MS_ABI impl__PostModal_CDialog__IEAAXXZ(CDialog*);
extern "C" BOOL MS_ABI impl__AfxHelpEnabled__YAHXZ();
extern "C" void MS_ABI impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(CWnd*);
extern "C" BOOL MS_ABI impl__AfxUnhookWindowCreate__YAHXZ();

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
    delete pThis;   // it was created with new
}
// Symbol: ?Create@CFindReplaceDialog@@UEAAHHPEB_W0KPEAVCWnd@@@Z
int CFindReplaceDialog::Create(int bFindDialogOnly,
                               const wchar_t* lpszFindWhat,
                               const wchar_t* lpszReplaceWith,
                               unsigned long dwFlags,
                               CWnd* pParentWnd) {
    m_nIDHelp = bFindDialogOnly ? 0x700a : 0x700b;   // AFX_IDD_FIND, AFX_IDD_REPLACE
    m_fr.Flags |= dwFlags;
    if (!pParentWnd) pParentWnd = AfxGetMainWnd();
    m_fr.hwndOwner = pParentWnd ? pParentWnd->m_hWnd : nullptr;   // it receives the notifications
    m_fr.wFindWhatLen = _countof(m_szFindWhat);
    m_fr.wReplaceWithLen = _countof(m_szReplaceWith);
    if (lpszFindWhat) lstrcpynW(m_szFindWhat, lpszFindWhat, _countof(m_szFindWhat));
    if (lpszReplaceWith) lstrcpynW(m_szReplaceWith, lpszReplaceWith, _countof(m_szReplaceWith));

    impl__AfxHookWindowCreate__YAXPEAVCWnd___Z(this);
    const HWND window = bFindDialogOnly ? ::FindTextW(&m_fr) : ::ReplaceTextW(&m_fr);
    if (!impl__AfxUnhookWindowCreate__YAHXZ()) PostNcDestroy();
    return window != nullptr;
}
CFindReplaceDialog::CFindReplaceDialog() : m_fr{}, m_szFindWhat{}, m_szReplaceWith{} {
    m_fr.lStructSize = sizeof(m_fr);
    m_fr.Flags = FR_ENABLEHOOK;
    if (impl__AfxHelpEnabled__YAHXZ()) m_fr.Flags |= FR_SHOWHELP;
    m_fr.lpfnHook = impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z;
    m_fr.lpstrFindWhat = m_szFindWhat;
    m_fr.lpstrReplaceWith = m_szReplaceWith;
}
CFindReplaceDialog::~CFindReplaceDialog() = default;
CString CFindReplaceDialog::GetFindString() const {
    return CString(m_fr.lpstrFindWhat);
}
CString CFindReplaceDialog::GetReplaceString() const {
    return CString(m_fr.lpstrReplaceWith);
}
int CFindReplaceDialog::SearchDown() const {
    return (m_fr.Flags & FR_DOWN) != 0;
}
int CFindReplaceDialog::FindNext() const {
    return (m_fr.Flags & FR_FINDNEXT) != 0;
}
int CFindReplaceDialog::MatchCase() const {
    return (m_fr.Flags & FR_MATCHCASE) != 0;
}
int CFindReplaceDialog::MatchWholeWord() const {
    return (m_fr.Flags & FR_WHOLEWORD) != 0;
}
int CFindReplaceDialog::ReplaceCurrent() const {
    return (m_fr.Flags & FR_REPLACE) != 0;
}
int CFindReplaceDialog::ReplaceAll() const {
    return (m_fr.Flags & FR_REPLACEALL) != 0;
}
int CFindReplaceDialog::IsTerminating() const {
    return (m_fr.Flags & FR_DIALOGTERM) != 0;
}
CFindReplaceDialog* CFindReplaceDialog::GetNotifier(LPARAM lParam) {
    if (!lParam) AfxThrowInvalidArgException();
    return CONTAINING_RECORD(reinterpret_cast<FINDREPLACEW*>(lParam), CFindReplaceDialog, m_fr);
}
unsigned int CFindReplaceDialog::GetFindReplaceMessage() {
    if (s_nFindReplaceMsg == 0) {
        s_nFindReplaceMsg = RegisterWindowMessageW(FINDMSGSTRINGW);
    }
    return s_nFindReplaceMsg;
}
