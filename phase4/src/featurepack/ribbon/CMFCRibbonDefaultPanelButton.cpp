#include "detail/FrameVirtualCall.h"
#include "detail/RibbonElementSideState.h"
extern double OpenMfcRibbonImageScale();
extern "C" CMFCRibbonBar* MS_ABI impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(const CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(CMFCRibbonBaseElement*,long long);
extern "C" int MS_ABI impl__IsCollapsed_CMFCRibbonPanel__QEBAHXZ(const CMFCRibbonPanel*);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(CMFCRibbonButton*,CWnd*,CAccessibilityData&);
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd*,RECT*);
extern "C" DWORD MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd*);
// CMFCRibbonDefaultPanelButton — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonContainerSupport.h"
extern "C" void impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(CMFCRibbonButton*,const CMFCRibbonBaseElement*);

extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(
    CMFCRibbonButton* pThis, CDC* pDC);
extern "C" void* MS_ABI impl__ShowPopup_CMFCRibbonPanel__QEAAPEAVCMFCRibbonPanelMenu__PEAVCMFCRibbonDefaultPanelButton___Z(
    void* pPanel, void* pButton);

// The retail constructor at RVA 0x115650 (mfc140u) stores the panel at +0x278
// and clears the icon handle at +0x270; CreateObject allocates 0x280 bytes
// (RVA 0x115610). Keep this verified tail; CMFCRibbonButton declares the base members.
struct CMFCRibbonDefaultPanelButtonRetailTail {
    unsigned char inheritedAndBaseState[0x270];
    HICON m_hIcon;
    void* m_pPanel;
};
static_assert(offsetof(CMFCRibbonDefaultPanelButtonRetailTail, m_hIcon) == 0x270,
              "retail CMFCRibbonDefaultPanelButton icon offset");
static_assert(offsetof(CMFCRibbonDefaultPanelButtonRetailTail, m_pPanel) == 0x278,
              "retail CMFCRibbonDefaultPanelButton panel offset");
static_assert(sizeof(CMFCRibbonDefaultPanelButtonRetailTail) == 0x280,
              "retail CMFCRibbonDefaultPanelButton size");

// Symbol: ??0CMFCRibbonDefaultPanelButton@@QEAA@PEAVCMFCRibbonPanel@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonDefaultPanelButton__QEAA_PEAVCMFCRibbonPanel___Z(
    void* pThis, void* pPanel) {
    // Retail 0x115650.
    openmfc::ribbon::ConstructEmbeddedElement(pThis,g_retailVft_CMFCRibbonDefaultPanelButton,0x280,true);
    openmfc::ribbon::Field<void*>(pThis,0x278)=pPanel;return pThis;
}

// Symbol: ?CopyFrom@CMFCRibbonDefaultPanelButton@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonDefaultPanelButton__UEAAXAEBVCMFCRibbonBaseElement___Z(
    void* pThis, const CMFCRibbonBaseElement& source) {
    // Retail 0x1156d0.
    using namespace openmfc::ribbon;
    impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(static_cast<CMFCRibbonButton*>(pThis),&source);
    auto* panel=Field<CMFCRibbonPanel*>(&source,0x278);Field<void*>(pThis,0x278)=panel;
    Field<void*>(pThis,0xe0)=Field<void*>(&source,0xe0);
    if(panel) Field<CString>(pThis,0xb8)=panel->m_strName;
}

// Symbol: ?CreateObject@CMFCRibbonDefaultPanelButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonDefaultPanelButton__SAPEAVCObject__XZ() {
    // Retail 0x115610.
    return static_cast<CObject*>(impl___0CMFCRibbonDefaultPanelButton__QEAA_PEAVCMFCRibbonPanel___Z(::operator new(0x280),nullptr));
}

// Retail mfc140u RVA 0x1159c0: original-element dispatch, default image, or centered scaled icon.
// Symbol: ?DrawImage@CMFCRibbonDefaultPanelButton@@UEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonDefaultPanelButton__UEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    void* pThis, CDC* pDC, int type, const CRect* rectImage) {
    using namespace openmfc::ribbon;
    auto* button=static_cast<CMFCRibbonButton*>(pThis);
    if (button->m_pOriginal && openmfc::ribbon_side::IsKindOf(button->m_pOriginal,"CMFCRibbonDefaultPanelButton")) {
        openmfc::ribbon_side::CallDrawImage(button->m_pOriginal,pDC,type,*rectImage); return;
    }
    HICON icon=Field<HICON>(pThis,0x270);
    if (!icon) {
        openmfc::detail::FrameCompatibleVirtualCall<0x4e0>(CMFCVisualManager::GetInstance(),&CMFCVisualManager::OnDrawDefaultRibbonImage,pDC,*rectImage,FALSE,FALSE,FALSE);
        return;
    }
    double scale=OpenMfcRibbonImageScale();
    int width=16,height=16;
    if (scale!=1.) width=height=static_cast<int>(16*scale+.5);
    auto* parent=impl__GetTopLevelRibbonBar_CMFCRibbonBaseElement__QEBAPEAVCMFCRibbonBar__XZ(button);
    // Retail 0x115b65 queries CWnd's extended style after checking the parent.
    BOOL rtl=parent && (impl__GetExStyle_CWnd__QEBAKXZ(parent)&WS_EX_LAYOUTRTL);
    int x=(rectImage->left+rectImage->right)/2-width/2;
    int y=(rectImage->top+rectImage->bottom)/2-height/2;
    if (scale==1. && !rtl) ::DrawStateW(pDC->m_hDC,nullptr,nullptr,reinterpret_cast<LPARAM>(icon),0,x,y,width,height,DST_ICON);
    else ::DrawIconEx(pDC ? pDC->m_hDC : nullptr,x,y,icon,width,height,0,nullptr,DI_NORMAL|(rtl?DI_NOMIRROR:0));
}

// Retail RVA 0x115690 (mfc140u) obtains the visual manager through its private
// lazy helper and dispatches slot +0x468 with pDC and this. Reuse the existing
// CMFCRibbonButton OnDraw thunk, which obtains OpenMFC's visual manager and
// calls OnDrawRibbonDefaultPaneButton. Its null guards and the local renderer
// are OpenMFC deviations from the retail dispatch.
// Symbol: ?OnDraw@CMFCRibbonDefaultPanelButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonDefaultPanelButton__UEAAXPEAVCDC___Z(
    void* pThis, CDC* pDC) {
    impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(
        static_cast<CMFCRibbonButton*>(pThis), pDC);
}

// Retail mfc140u RVA 0x1158a0: list text with enabled state, then visual-manager indicator.
// Symbol: ?OnDrawOnList@CMFCRibbonDefaultPanelButton@@UEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonDefaultPanelButton__UEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    void* pThis, CDC* pDC, CString text, int offset, const CRect* rect, int selected, int highlighted) {
    auto* button=static_cast<CMFCRibbonButton*>(pThis);
    BOOL saved=button->m_bIsDisabled; button->m_bIsDisabled=FALSE;
    CRect bounds=*rect; bounds.left+=offset; bounds.DeflateRect(3,0);
    openmfc::ribbon_side::VSlot<int (MS_ABI*)(void*,const wchar_t*,int,CRect*,UINT)>(pDC,0xe0)(pDC,text,text.GetLength(),&bounds,0x824);
    button->m_bIsDisabled=saved;
    openmfc::detail::FrameCompatibleVirtualCall<0x478>(CMFCVisualManager::GetInstance(),&CMFCVisualManager::OnDrawRibbonDefaultPaneButtonIndicator,pDC,button,*rect,selected,highlighted);
}

// Retail mfc140u RVA 0x115cb0: open collapsed/quick-access panel and select its first menu item.
// Symbol: ?OnKey@CMFCRibbonDefaultPanelButton@@UEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonDefaultPanelButton__UEAAHH_Z(void* pThis, int) {
    using openmfc::ribbon_side::VSlot;
    auto* button=static_cast<CMFCRibbonButton*>(pThis);
    if (VSlot<int (MS_ABI*)(void*)>(pThis,0x1c8)(pThis)) return FALSE;
    auto* panel=openmfc::ribbon::Field<CMFCRibbonPanel*>(pThis,0x278);
    if (!::IsRectEmpty(reinterpret_cast<const RECT*>(&panel->m_rect)) && !impl__IsCollapsed_CMFCRibbonPanel__QEBAHXZ(panel) && !button->m_bQuickAccessMode) return FALSE;
    VSlot<void (MS_ABI*)(void*)>(pThis,0x288)(pThis);
    if (button->m_pPopupMenu) ::SendMessageW(button->m_pPopupMenu->m_hWnd,WM_KEYDOWN,VK_DOWN,0);
    return FALSE;
}

// Retail mfc140u RVA 0x115740: base mouse-down followed by virtual popup dispatch.
// Symbol: ?OnLButtonDown@CMFCRibbonDefaultPanelButton@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonDefaultPanelButton__UEAAXVCPoint___Z(void* pThis, long long point) {
    impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(static_cast<CMFCRibbonBaseElement*>(pThis),point);
    openmfc::ribbon_side::VSlot<void (MS_ABI*)(void*)>(pThis,0x288)(pThis);
}

// The ANSI-twin entry RVA 0x116500 (mfc140) tail-jumps to
// CMFCRibbonPanel::ShowPopup (entry RVA 0x11da30, mfc140), passing the panel
// at +0x278 as RCX and this as RDX. The Unicode RVA map does not resolve this
// export. Forward that exact call; OpenMFC's ShowPopup thunk currently returns
// null, so the popup itself remains unavailable in this build.
// Symbol: ?OnShowPopupMenu@CMFCRibbonDefaultPanelButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonDefaultPanelButton__UEAAXXZ(
    void* pThis) {
    auto* tail = static_cast<CMFCRibbonDefaultPanelButtonRetailTail*>(pThis);
    (void)impl__ShowPopup_CMFCRibbonPanel__QEAAPEAVCMFCRibbonPanelMenu__PEAVCMFCRibbonDefaultPanelButton___Z(
        tail->m_pPanel, pThis);
}

// Retail mfc140u RVA 0x115780: group accessibility for the hidden button; popup-button state otherwise.
// Symbol: ?SetACCData@CMFCRibbonDefaultPanelButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonDefaultPanelButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void* pThis, CWnd* pParentWnd, CAccessibilityData& data) {
    auto* button=static_cast<CMFCRibbonButton*>(pThis);
    if (!impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(button,pParentWnd,data)) return FALSE;
    if (button->m_rect.left==button->m_rect.right && button->m_rect.top==button->m_rect.bottom) {
        data.m_nAccRole=0x16; data.m_strAccValue=L"group";
        data.m_rectAccLocation=openmfc::ribbon::Field<CMFCRibbonPanel*>(pThis,0x278)->m_rect;
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pParentWnd,reinterpret_cast<RECT*>(&data.m_rectAccLocation));
        data.m_bAccState=0; data.m_strAccDefAction=L"";
    } else {
        data.m_bAccState|=0x40000000; data.m_nAccRole=0x3a; data.m_strAccDefAction=L"Open";
        if (openmfc::ribbon_side::VSlot<int (MS_ABI*)(void*)>(pThis,0x1d8)(pThis)) {
            data.m_bAccState|=8; data.m_strAccDefAction=L"Close";
        }
    }
    return TRUE;
}

