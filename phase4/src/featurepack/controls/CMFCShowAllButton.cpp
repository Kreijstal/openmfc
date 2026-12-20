// Menu expander for the recently used commands view.
#define OPENMFC_APPCORE_IMPL
#include "detail/MfccoreSupport.h"
#include <cstdlib>

extern CRuntimeClass classCMFCShowAllButton;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__StartPopupMenuTimer_CMFCPopupMenuBar__QEAAXPEAVCMFCToolBarMenuButton__H_Z(
    CMFCPopupMenuBar*, CMFCToolBarMenuButton*, int);
extern "C" void MS_ABI impl__ShowAllCommands_CMFCPopupMenu__QEAAXXZ(void*);
extern "C" BOOL impl__m_bShowAllMenusDelay_CMFCMenuBar__1HA;
extern "C" void MS_ABI impl__FillInterior_CMFCToolBarButton__IEAAXPEAVCDC__AEBVCRect__HH_Z(
    void*, CDC*, const CRect*, int, int);
extern "C" void* MS_ABI impl___0CMFCAcceleratorKey__QEAA_PEAUtagACCEL___Z(void*, LPACCEL);
extern "C" void MS_ABI impl___1CMFCAcceleratorKey__UEAA_XZ(void*);
extern "C" void MS_ABI impl__Format_CMFCAcceleratorKey__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const void*, CString*);
extern "C" int MS_ABI impl__AfxLoadString__YAHIPEA_WI_Z(UINT, wchar_t*, UINT);

class CMFCShowAllButton final : public CMFCToolBarMenuButton {
public:
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCShowAllButton; }
    BOOL OpenPopupMenu(CWnd* parent) override { return OnClick(parent, FALSE); }
    BOOL OnClick(CWnd*, BOOL delay) override {
        auto* owner = m_pWndParent;
        if (!owner || !(owner->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar)) ||
                        owner->IsKindOf(impl__GetThisClass_CMFCPopupMenuBar__SAPEAUCRuntimeClass__XZ())))
            return FALSE;
        if (delay) {
            if (impl__m_bShowAllMenusDelay_CMFCMenuBar__1HA)
                impl__StartPopupMenuTimer_CMFCPopupMenuBar__QEAAXPEAVCMFCToolBarMenuButton__H_Z(
                    static_cast<CMFCPopupMenuBar*>(owner), this, 2);
            return TRUE;
        }
        auto* popup = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(owner->GetSafeHwnd())));
        if (!popup || !(popup->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu)) ||
                        popup->IsKindOf(impl__GetThisClass_CMFCPopupMenu__SAPEAUCRuntimeClass__XZ())))
            return FALSE;
        impl__ShowAllCommands_CMFCPopupMenu__QEAAXXZ(popup);
        return TRUE;
    }
    SIZE OnCalculateSize(CDC* dc, const CSize& size, BOOL) override {
        return {50, CMFCVisualManager::GetInstance()->GetShowAllMenuItemsHeight(dc, size)};
    }
    void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages*, BOOL, BOOL,
                BOOL highlight, BOOL, BOOL) override {
        if (!dc) return;
        auto* manager = CMFCVisualManager::GetInstance();
        impl__FillInterior_CMFCToolBarButton__IEAAXPEAVCDC__AEBVCRect__HH_Z(this, dc, &bounds, highlight, FALSE);
        const bool pressed = (m_nStyle & 0x30000u) != 0;
        using State = CMFCVisualManager::AFX_BUTTON_STATE;
        auto inner = bounds;
        inner.DeflateRect(1, 1);
        manager->OnDrawShowAllMenuItems(dc, inner, State(highlight ? 2 : pressed ? 1 : 0));
        if (pressed || highlight) manager->OnDrawButtonBorder(dc, this, inner, State(pressed ? 1 : 2));
    }
    BOOL OnToolHitTest(const CWnd*, TOOLINFOW* info) override {
        if (!info) return FALSE;
        ACCEL shortcut{FVIRTKEY | FCONTROL, VK_DOWN, 0};
        struct { void* vptr; LPACCEL accel; } accelerator;
        impl___0CMFCAcceleratorKey__QEAA_PEAUtagACCEL___Z(&accelerator, &shortcut);
        CString key;
        impl__Format_CMFCAcceleratorKey__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
            &accelerator, &key);
        impl___1CMFCAcceleratorKey__UEAA_XZ(&accelerator);
        wchar_t format[256]{};
        if (!impl__AfxLoadString__YAHIPEA_WI_Z(0x3e99, format, _countof(format)))
            ::lstrcpyW(format, L"Expand (%s)");
        CString text;
        text.Format(format, key.GetString());
        info->lpszText = ::_wcsdup(text.GetString());
        if (!info->lpszText) return FALSE;
        info->uId = 0;
        return TRUE;
    }
};
static_assert(sizeof(CMFCShowAllButton) == 0x128);

// Symbol: ??0CMFCShowAllButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCShowAllButton__QEAA_XZ(void* storage) {
    return new (storage) CMFCShowAllButton;
}
// Symbol: ??1CMFCShowAllButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCShowAllButton__UEAA_XZ(CMFCShowAllButton* button) {
    button->CMFCShowAllButton::~CMFCShowAllButton();
}
// Symbol: ?CreateObject@CMFCShowAllButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCShowAllButton__SAPEAVCObject__XZ() {
    return new CMFCShowAllButton;
}
// Symbol: ?OnCalculateSize@CMFCShowAllButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCShowAllButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCShowAllButton* button, SIZE* result, CDC* dc, const CSize* size, BOOL horizontal) {
    *result = button->CMFCShowAllButton::OnCalculateSize(dc, *size, horizontal);
    return result;
}
// Symbol: ?OnClick@CMFCShowAllButton@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__OnClick_CMFCShowAllButton__UEAAHPEAVCWnd__H_Z(
    CMFCShowAllButton* button, CWnd* parent, BOOL delay) {
    return button->CMFCShowAllButton::OnClick(parent, delay);
}
// Symbol: ?OnDraw@CMFCShowAllButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCShowAllButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCShowAllButton* button, CDC* dc, const CRect* rect, CMFCToolBarImages* images,
    BOOL horizontal, BOOL customize, BOOL highlight, BOOL border, BOOL gray) {
    button->CMFCShowAllButton::OnDraw(dc, *rect, images, horizontal, customize, highlight, border, gray);
}
// Symbol: ?OnToolHitTest@CMFCShowAllButton@@UEAAHPEBVCWnd@@PEAUtagTOOLINFOW@@@Z
extern "C" int MS_ABI impl__OnToolHitTest_CMFCShowAllButton__UEAAHPEBVCWnd__PEAUtagTOOLINFOW___Z(
    CMFCShowAllButton* button, const CWnd* parent, TOOLINFOW* info) {
    return button->CMFCShowAllButton::OnToolHitTest(parent, info);
}
// Symbol: ?OpenPopupMenu@CMFCShowAllButton@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__OpenPopupMenu_CMFCShowAllButton__UEAAHPEAVCWnd___Z(
    CMFCShowAllButton* button, CWnd* parent) {
    return button->CMFCShowAllButton::OpenPopupMenu(parent);
}
