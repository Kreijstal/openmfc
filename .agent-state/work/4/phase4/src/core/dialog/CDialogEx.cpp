// CDialogEx: a dialog with a background and with menus of the feature pack.
#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcoreSupport.h"
#include "detail/DialogExMembers.h"
#include "detail/VirtualCall.h"

#include <cwchar>

// Implementations this unit calls that are defined with their own class.
class CMFCPopupMenu;
extern "C" {
int MS_ABI impl__PreTranslateMessage_CDialogImpl__IEAAHPEAUtagMSG___Z(void* pThis, MSG* pMsg);
int MS_ABI impl__OnCommand_CDialogImpl__IEAAH_K_J_Z(void* pThis, unsigned __int64 wParam, __int64 lParam);
void MS_ABI impl__OnActivate_CDialogImpl__IEAAXIPEAVCWnd___Z(void* pThis, unsigned int nState, CWnd* pWndOther);
void MS_ABI impl__OnNcActivate_CDialogImpl__IEAAXAEAH_Z(void* pThis, int* pbActive);
void MS_ABI impl__OnDestroy_CDialogImpl__IEAAXXZ(void* pThis);
void MS_ABI impl__SetActiveMenu_CDialogImpl__IEAAXPEAVCMFCPopupMenu___Z(void* pThis, CMFCPopupMenu* pMenu);
int MS_ABI impl__SetBkMode_CDC__QEAAHH_Z(CDC* pThis, int nBkMode);
HBRUSH MS_ABI impl__OnCtlColor_CWnd__IEAAPEAUHBRUSH____PEAVCDC__PEAV1_I_Z(CWnd* pThis, CDC* pDC, CWnd* pWnd, UINT nCtlColor);
void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* pThis);
void MS_ABI impl__OnSysColorChange_CWnd__IEAAXXZ(CWnd* pThis);
void MS_ABI impl__OnSettingChange_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
void MS_ABI impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);
extern unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
}
extern "C" void MS_ABI impl__OnActivate_CDialogEx__IEAAXIPEAVCWnd__H_Z(
    CDialogEx* pThis, UINT nState, CWnd* pWndOther, BOOL bMinimized);
extern "C" int MS_ABI impl__OnNcActivate_CDialogEx__IEAAHH_Z(CDialogEx* pThis, BOOL bActive);
extern "C" int MS_ABI impl__OnEraseBkgnd_CDialogEx__IEAAHPEAVCDC___Z(CDialogEx* pThis, CDC* pDC);
extern "C" void MS_ABI impl__OnDestroy_CDialogEx__IEAAXXZ(CDialogEx* pThis);
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CDialogEx__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CDialogEx* pThis, CDC* pDC, CWnd* pWnd, UINT nCtlColor);
extern "C" void MS_ABI impl__OnSysColorChange_CDialogEx__IEAAXXZ(CDialogEx* pThis);
extern "C" void MS_ABI impl__OnSettingChange_CDialogEx__IEAAXIPEB_W_Z(
    CDialogEx* pThis, UINT uFlags, const wchar_t* lpszSection);

namespace {
struct DialogExMessageMapTarget : CDialogEx {
    void OnActivateMessage(UINT state, CWnd* other, int minimized) {
        impl__OnActivate_CDialogEx__IEAAXIPEAVCWnd__H_Z(this, state, other, minimized);
    }
    int OnNcActivateMessage(int active) {
        return impl__OnNcActivate_CDialogEx__IEAAHH_Z(this, active);
    }
    int OnEraseBkgndMessage(CDC* dc) {
        return impl__OnEraseBkgnd_CDialogEx__IEAAHPEAVCDC___Z(this, dc);
    }
    void OnDestroyMessage() {
        impl__OnDestroy_CDialogEx__IEAAXXZ(this);
    }
    HBRUSH OnCtlColorMessage(CDC* dc, CWnd* wnd, UINT kind) {
        return impl__OnCtlColor_CDialogEx__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(this, dc, wnd, kind);
    }
    void OnSysColorChangeMessage() {
        impl__OnSysColorChange_CDialogEx__IEAAXXZ(this);
    }
    void OnSettingChangeMessage(UINT flags, const wchar_t* section) {
        impl__OnSettingChange_CDialogEx__IEAAXIPEB_W_Z(this, flags, section);
    }
};

using openmfc::detail::MembersOf;

enum BackgroundLocation { Tile, TopLeft, TopRight, BottomLeft, BottomRight };     // CDialogEx::BackgroundLocation

class MemoryDC {
public:
    MemoryDC(HDC target, HBITMAP bitmap) : dc_(::CreateCompatibleDC(target)), previous_(::SelectObject(dc_, bitmap)) {}
    ~MemoryDC() {
        ::SelectObject(dc_, previous_);
        ::DeleteDC(dc_);
    }
    MemoryDC(const MemoryDC&) = delete;
    MemoryDC& operator=(const MemoryDC&) = delete;
    operator HDC() const { return dc_; }

private:
    HDC dc_;
    HGDIOBJ previous_;
};

void DrawBackground(HDC dc, const RECT& client, HBITMAP bitmap, SIZE size, int location) {
    if (size.cx <= 0 || size.cy <= 0) return;
    const MemoryDC image(dc, bitmap);
    if (location == Tile) {
        for (int y = client.top; y < client.bottom; y += size.cy)
            for (int x = client.left; x < client.right; x += size.cx)
                ::BitBlt(dc, x, y, size.cx, size.cy, image, 0, 0, SRCCOPY);
        return;
    }
    const bool right = location == TopRight || location == BottomRight;
    const bool bottom = location == BottomLeft || location == BottomRight;
    ::BitBlt(dc, right ? client.right - size.cx : client.left, bottom ? client.bottom - size.cy : client.top,
             size.cx, size.cy, image, 0, 0, SRCCOPY);
}

// Texts and buttons without a background of their own.
bool ShowsDialogBackground(const CWnd* control) {
    wchar_t name[256]{};
    ::GetClassNameW(control->GetSafeHwnd(), name, 256);
    return std::wcscmp(name, L"Static") == 0 || std::wcscmp(name, L"Button") == 0;
}

HBRUSH BackgroundBrush(CDialogEx* dialog) {
    return static_cast<HBRUSH>(MembersOf(dialog).m_brBkgr.GetSafeHandle());
}

const AFX_MSGMAP* DialogExMessageMap() {
    static const AFX_MSGMAP_ENTRY entries[] = {
        {WM_ACTIVATE, 0, 0, 0, AfxSig_ACTIVATE, (AFX_PMSG)&DialogExMessageMapTarget::OnActivateMessage},
        {WM_NCACTIVATE, 0, 0, 0, AfxSig_b_b_v, (AFX_PMSG)&DialogExMessageMapTarget::OnNcActivateMessage},
        {WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, (AFX_PMSG)&DialogExMessageMapTarget::OnEraseBkgndMessage},
        {WM_DESTROY, 0, 0, 0, AfxSig_v_v_v, (AFX_PMSG)&DialogExMessageMapTarget::OnDestroyMessage},
        {0x19, 0, 0, 0, AfxSig_CTLCOLOR, (AFX_PMSG)&DialogExMessageMapTarget::OnCtlColorMessage},
        {WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, (AFX_PMSG)&DialogExMessageMapTarget::OnSysColorChangeMessage},
        {WM_SETTINGCHANGE, 0, 0, 0, AfxSig_v_u_cs, (AFX_PMSG)&DialogExMessageMapTarget::OnSettingChangeMessage},
        {0, 0, 0, 0, AfxSig_end, nullptr}
    };
    static const AFX_MSGMAP map = {&CDialog::GetThisMessageMap, entries};
    return &map;
}
} // namespace

// Symbol: ?CommonConstruct@CDialogEx@@IEAAXXZ
extern "C" void MS_ABI impl__CommonConstruct_CDialogEx__IEAAXXZ(CDialogEx* pThis) {
    auto& members = MembersOf(pThis);
    members.m_hBkgrBitmap = nullptr;
    members.m_sizeBkgrBitmap = {};
    members.m_BkgrLocation = -1;
    members.m_bAutoDestroyBmp = FALSE;
}
// Symbol: ?GetMessageMap@CDialogEx@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CDialogEx__MEBAPEBUAFX_MSGMAP__XZ(
    const CDialogEx* pThis) {
    (void)pThis;
    return DialogExMessageMap();
}
// Symbol: ?GetRuntimeClass@CDialogEx@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CDialogEx__UEBAPEAUCRuntimeClass__XZ(
    const CDialogEx* pThis) {
    (void)pThis;
    return CDialogEx::GetThisClass();
}
// Symbol: ?GetThisClass@CDialogEx@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDialogEx__SAPEAUCRuntimeClass__XZ() {
    return CDialogEx::GetThisClass();
}
// Symbol: ?GetThisMessageMap@CDialogEx@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CDialogEx__KAPEBUAFX_MSGMAP__XZ() {
    return DialogExMessageMap();
}
// Symbol: ?OnActivate@CDialogEx@@IEAAXIPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnActivate_CDialogEx__IEAAXIPEAVCWnd__H_Z(
    CDialogEx* pThis, UINT nState, CWnd* pWndOther, BOOL bMinimized) {
    (void)bMinimized;
    pThis->Default();
    impl__OnActivate_CDialogImpl__IEAAXIPEAVCWnd___Z(&MembersOf(pThis).m_Impl, nState, pWndOther);
}
// Symbol: ?OnCommand@CDialogEx@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CDialogEx__MEAAH_K_J_Z(
    CDialogEx* pThis, WPARAM wParam, LPARAM lParam) {
    return impl__OnCommand_CDialogImpl__IEAAH_K_J_Z(&MembersOf(pThis).m_Impl, wParam, lParam) ||
           pThis->CWnd::OnCommand(wParam, lParam);
}
// Symbol: ?OnCtlColor@CDialogEx@@IEAAPEAUHBRUSH__@@PEAVCDC@@PEAVCWnd@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CDialogEx__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CDialogEx* pThis, CDC* pDC, CWnd* pWnd, UINT nCtlColor) {
    const HBRUSH brush = BackgroundBrush(pThis);
    if ((brush || MembersOf(pThis).m_hBkgrBitmap) && pWnd && nCtlColor == CTLCOLOR_STATIC && ShowsDialogBackground(pWnd)) {
        impl__SetBkMode_CDC__QEAAHH_Z(pDC, TRANSPARENT);
        return brush ? brush : static_cast<HBRUSH>(::GetStockObject(HOLLOW_BRUSH));
    }
    return impl__OnCtlColor_CWnd__IEAAPEAUHBRUSH____PEAVCDC__PEAV1_I_Z(pThis, pDC, pWnd, nCtlColor);
}
// Symbol: ?OnDestroy@CDialogEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CDialogEx__IEAAXXZ(CDialogEx* pThis) {
    auto& members = MembersOf(pThis);
    if (members.m_bAutoDestroyBmp && members.m_hBkgrBitmap) {
        ::DeleteObject(members.m_hBkgrBitmap);
        members.m_hBkgrBitmap = nullptr;
    }
    impl__OnDestroy_CDialogImpl__IEAAXXZ(&members.m_Impl);
    impl__OnDestroy_CWnd__IEAAXXZ(pThis);
}
// Symbol: ?OnEraseBkgnd@CDialogEx@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CDialogEx__IEAAHPEAVCDC___Z(CDialogEx* pThis, CDC* pDC) {
    const auto& members = MembersOf(pThis);
    const HBRUSH brush = BackgroundBrush(pThis);
    const bool tiled = members.m_hBkgrBitmap && members.m_BkgrLocation == Tile;
    const HDC dc = pDC->GetSafeHdc();
    RECT client;
    ::GetClientRect(pThis->m_hWnd, &client);
    if (brush) ::FillRect(dc, &client, brush);
    else if (!tiled) pThis->Default();
    if (members.m_hBkgrBitmap)
        DrawBackground(dc, client, members.m_hBkgrBitmap, members.m_sizeBkgrBitmap, members.m_BkgrLocation);
    return TRUE;
}
// Symbol: ?OnNcActivate@CDialogEx@@IEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CDialogEx__IEAAHH_Z(CDialogEx* pThis, BOOL bActive) {
    impl__OnNcActivate_CDialogImpl__IEAAXAEAH_Z(&MembersOf(pThis).m_Impl, &bActive);
    return static_cast<int>(pThis->DefWindowProcW(WM_NCACTIVATE, bActive, 0));
}
// Symbol: ?OnSettingChange@CDialogEx@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CDialogEx__IEAAXIPEB_W_Z(
    CDialogEx* pThis, UINT uFlags, const wchar_t* lpszSection) {
    (void)uFlags;
    (void)lpszSection;
    pThis->Default();
    impl__OnSettingChange_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
}
// Symbol: ?OnSysColorChange@CDialogEx@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CDialogEx__IEAAXXZ(CDialogEx* pThis) {
    impl__OnSysColorChange_CWnd__IEAAXXZ(pThis);
    impl__UpdateSysColors_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
}
// Symbol: ?PreTranslateMessage@CDialogEx@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CDialogEx__UEAAHPEAUtagMSG___Z(
    CDialogEx* pThis, MSG* pMsg) {
    return impl__PreTranslateMessage_CDialogImpl__IEAAHPEAUtagMSG___Z(&MembersOf(pThis).m_Impl, pMsg) ||
           pThis->CDialog::PreTranslateMessage(pMsg);
}
// Symbol: ?SetActiveMenu@CDialogEx@@IEAAXPEAVCMFCPopupMenu@@@Z
extern "C" void MS_ABI impl__SetActiveMenu_CDialogEx__IEAAXPEAVCMFCPopupMenu___Z(
    CDialogEx* pThis, void* pMenu) {
    impl__SetActiveMenu_CDialogImpl__IEAAXPEAVCMFCPopupMenu___Z(&MembersOf(pThis).m_Impl, static_cast<CMFCPopupMenu*>(pMenu));
}
// Symbol: ?SetBackgroundColor@CDialogEx@@QEAAXKH@Z
extern "C" void MS_ABI impl__SetBackgroundColor_CDialogEx__QEAAXKH_Z(
    CDialogEx* pThis, COLORREF color, BOOL bRepaint) {
    auto& brush = MembersOf(pThis).m_brBkgr;
    if (brush.GetSafeHandle()) brush.DeleteObject();
    if (color != CLR_INVALID) brush.Attach(::CreateSolidBrush(color));
    if (bRepaint && pThis->m_hWnd) {
        ::InvalidateRect(pThis->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(pThis->m_hWnd);
    }
}
// Symbol: ?SetBackgroundImage@CDialogEx@@QEAAXPEAUHBITMAP__@@W4BackgroundLocation@1@HH@Z
extern "C" void MS_ABI impl__SetBackgroundImage_CDialogEx__QEAAXPEAUHBITMAP____W4BackgroundLocation_1_HH_Z(
    CDialogEx* pThis, HBITMAP hBitmap, int backgroundLocation, BOOL bAutoDestroy, BOOL bRepaint) {
    auto& members = MembersOf(pThis);
    if (members.m_bAutoDestroyBmp && members.m_hBkgrBitmap && members.m_hBkgrBitmap != hBitmap)
        ::DeleteObject(members.m_hBkgrBitmap);
    BITMAP description{};
    if (hBitmap) ::GetObjectW(hBitmap, sizeof(description), &description);
    members.m_hBkgrBitmap = hBitmap;
    members.m_sizeBkgrBitmap = {description.bmWidth, description.bmHeight};
    members.m_BkgrLocation = backgroundLocation;
    members.m_bAutoDestroyBmp = bAutoDestroy;
    if (bRepaint && pThis->m_hWnd) {
        ::InvalidateRect(pThis->m_hWnd, nullptr, TRUE);
        ::UpdateWindow(pThis->m_hWnd);
    }
}
