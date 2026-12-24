#include "DlgcoreSupport.h"
#include "detail/ClassTables.h"
#include "detail/DialogExMembers.h"

// Implementations this unit calls that are defined with their own class.
extern "C" void MS_ABI impl__SetBackgroundImage_CDialogEx__QEAAXPEAUHBITMAP____W4BackgroundLocation_1_HH_Z(
    CDialogEx* pThis, HBITMAP hBitmap, int backgroundLocation, BOOL bAutoDestroy, BOOL bRepaint);

IMPLEMENT_DYNAMIC(CDialogEx, CDialog)
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CCommonDialog__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* AFXAPI CPropertyPage::_GetBaseClass() { return impl__GetThisClass_CCommonDialog__SAPEAUCRuntimeClass__XZ(); }
CRuntimeClass CPropertyPage::classCPropertyPage = {
    "CPropertyPage", sizeof(CPropertyPage), 0xFFFF, nullptr, &CPropertyPage::_GetBaseClass, nullptr, nullptr};
IMPLEMENT_DYNAMIC(CPropertySheet, CWnd)
namespace openmfc { namespace detail { namespace dlgcore {
thread_local CPropertySheet* g_pendingPropertySheet = nullptr;
const AFX_MSGMAP* EmptyMessageMap_Dlgcore() {
    static const AFX_MSGMAP_ENTRY entries[] = {{0, 0, 0, 0, 0, nullptr}};
    static const AFX_MSGMAP msgMap = {nullptr, entries};
    return &msgMap;
}
// Symbol: ??0CDialogEx@@QEAA@XZ
extern "C" void* MS_ABI impl___0CDialogEx__QEAA_XZ(CDialogEx* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CDialogEx);
    impl___0CDialog__QEAA_XZ(pThis);
    openmfc::detail::ConstructMembers(pThis);
    impl__CommonConstruct_CDialogEx__IEAAXXZ(pThis);
    return pThis;
}
// Symbol: ??0CDialogEx@@QEAA@IPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CDialogEx__QEAA_IPEAVCWnd___Z(
    CDialogEx* pThis, UINT nIDTemplate, CWnd* pParentWnd)
{
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CDialogEx);
    impl___0CDialog__QEAA_IPEAVCWnd___Z(pThis, nIDTemplate, pParentWnd);
    openmfc::detail::ConstructMembers(pThis);
    impl__CommonConstruct_CDialogEx__IEAAXXZ(pThis);
    return pThis;
}
// Symbol: ??0CDialogEx@@QEAA@PEB_WPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CDialogEx__QEAA_PEB_WPEAVCWnd___Z(
    CDialogEx* pThis, const wchar_t* lpszTemplateName, CWnd* pParentWnd)
{
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CDialogEx);
    impl___0CDialog__QEAA_PEB_WPEAVCWnd___Z(pThis, lpszTemplateName, pParentWnd);
    openmfc::detail::ConstructMembers(pThis);
    impl__CommonConstruct_CDialogEx__IEAAXXZ(pThis);
    return pThis;
}
extern "C" int MS_ABI impl__SetBackgroundImage_CDialogEx__QEAAHIW4BackgroundLocation_1_H_Z(
    CDialogEx* pThis, UINT uiBmpResId, int backgroundLocation, BOOL bRepaint) {
    if (!pThis || uiBmpResId == 0) return FALSE;
    HINSTANCE instance = AfxGetInstanceHandle();
    if (!instance) instance = ::GetModuleHandleW(nullptr);
    HBITMAP bitmap = static_cast<HBITMAP>(::LoadImageW(
        instance, MAKEINTRESOURCEW(uiBmpResId), IMAGE_BITMAP, 0, 0, LR_CREATEDIBSECTION));
    if (!bitmap) return FALSE;
    impl__SetBackgroundImage_CDialogEx__QEAAXPEAUHBITMAP____W4BackgroundLocation_1_HH_Z(
        pThis, bitmap, backgroundLocation, TRUE, bRepaint);
    return TRUE;
}
extern "C" int MS_ABI impl__GetDlgItemText_CWnd__QEAAHHAEAV_CStringT___Z(
    CWnd* pThis, int nID, CString* rString)
{
    if (!pThis || !pThis->m_hWnd || !rString) {
        return 0;
    }

    HWND hCtrl = ::GetDlgItem(pThis->m_hWnd, nID);
    if (!hCtrl) {
        rString->Empty();
        return 0;
    }

    int nLen = ::GetWindowTextLengthW(hCtrl);
    if (nLen == 0) {
        rString->Empty();
        return 0;
    }

    // GetBuffer(nLen + 1) to accommodate null terminator for GetWindowTextW
    wchar_t* pBuf = rString->GetBuffer(nLen + 1);
    nLen = ::GetWindowTextW(hCtrl, pBuf, nLen + 1);
    rString->ReleaseBuffer(nLen);
    return nLen;
}
extern "C" void MS_ABI impl__SetDlgItemText_CWnd__QEAAXHPEB_W_Z(
    CWnd* pThis, int nID, const wchar_t* lpszString)
{
    if (!pThis || !pThis->m_hWnd) {
        return;
    }

    HWND hCtrl = ::GetDlgItem(pThis->m_hWnd, nID);
    if (hCtrl) {
        ::SetWindowTextW(hCtrl, lpszString ? lpszString : L"");
    }
}
static LRESULT CALLBACK SheetSubclass(HWND hwnd, UINT message, WPARAM wParam,
                                      LPARAM lParam, UINT_PTR id, DWORD_PTR data) {
    auto* sheet = reinterpret_cast<CPropertySheet*>(data);
    if (message == WM_NCDESTROY) {
        ::RemoveWindowSubclass(hwnd, SheetSubclass, id);
        if (sheet->m_hWnd == hwnd) sheet->Detach();
    } else if (sheet->m_hWnd == hwnd) {
        LRESULT result = 0;
        if (sheet->OnWndMsg(message, wParam, lParam, &result)) return result;
    }
    return ::DefSubclassProc(hwnd, message, wParam, lParam);
}
int CALLBACK PropSheetCallback(HWND hDlg, UINT message, LPARAM) {
    auto* sheet = g_pendingPropertySheet;
    if (message == PSCB_INITIALIZED && sheet && sheet->Attach(hDlg)) {
        ::SetWindowSubclass(hDlg, SheetSubclass, 0, reinterpret_cast<DWORD_PTR>(sheet));
        if (!(sheet->m_psh.dwFlags & PSH_MODELESS)) sheet->OnInitDialog();
    }
    return 0;
}
} } }  // namespace openmfc::detail::dlgcore

CDialogEx::CDialogEx() {
    openmfc::detail::ConstructMembers(this);
    impl__CommonConstruct_CDialogEx__IEAAXXZ(this);
}
CDialogEx::CDialogEx(UINT id, CWnd* parent) : CDialog(id, parent) {
    openmfc::detail::ConstructMembers(this);
    impl__CommonConstruct_CDialogEx__IEAAXXZ(this);
}
CDialogEx::CDialogEx(const wchar_t* name, CWnd* parent) : CDialog(name, parent) {
    openmfc::detail::ConstructMembers(this);
    impl__CommonConstruct_CDialogEx__IEAAXXZ(this);
}
