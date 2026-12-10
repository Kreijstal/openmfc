// CMFCRibbonMainPanel — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonContainerSupport.h"
#include "detail/RibbonElementSideState.h"
extern "C" void impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(CMFCRibbonPanel*,CMFCRibbonPanel&);
extern "C" int impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject*,const CRuntimeClass*);
extern "C" CRuntimeClass* impl__GetThisClass_CMFCRibbonRecentFilesList__SAPEAUCRuntimeClass__XZ();
extern "C" void impl__RemoveAll_CMFCRibbonButtonsGroup__QEAAXXZ(CMFCRibbonButtonsGroup*);


CMFCRibbonMainPanel::CMFCRibbonMainPanel() {
    // Retail 0x10fb50: the named-panel base is constructed with null name/icon.
    m_nBottomElementsNum=m_nTopMargin=m_nRightPaneWidth=0;
    m_rectMenuElements.SetRectEmpty(); m_pMainButton=nullptr; m_pElemOnRight=nullptr;
    m_bMenuMode=TRUE;
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonMainPanel;
}
CMFCRibbonMainPanel::~CMFCRibbonMainPanel() {
    // Retail 0x10fc10; all owned elements belong to the panel base.
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonMainPanel;
}

// Symbol: ?Add@CMFCRibbonMainPanel@@UEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Add_CMFCRibbonMainPanel__UEAAXPEAVCMFCRibbonBaseElement___Z(
    void* pThis, void* pElement) {
    // Retail 0x110490: insert before right and bottom elements.
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    auto* element=static_cast<CMFCRibbonBaseElement*>(pElement);
    openmfc::ribbon_side::CallSetParentCategory(element,panel->m_pParent);
    panel->m_arElements.InsertAt(panel->m_arElements.GetSize()-panel->m_nBottomElementsNum-(panel->m_pElemOnRight?1:0),element);
}

// Symbol: ?AddRecentFilesList@CMFCRibbonMainPanel@@QEAAXPEB_WH@Z
// Stub: retail mfc140u RVA 0x1102d0 treats a null title as an error; otherwise it allocates and initializes a 0x670-byte recent-files element when allocation succeeds, then calls AddToRight with that pointer and the requested width. The recent-files element and the panel's required retail layout are not modeled.
extern "C" void MS_ABI impl__AddRecentFilesList_CMFCRibbonMainPanel__QEAAXPEB_WH_Z(
    void* pThis, const wchar_t* title, int width) {
    (void)pThis;
    (void)title;
    (void)width;
}

// Symbol: ?AddToBottom@CMFCRibbonMainPanel@@QEAAXPEAVCMFCRibbonMainPanelButton@@@Z
extern "C" void MS_ABI impl__AddToBottom_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonMainPanelButton___Z(
    void* pThis, void* pButton) {
    // Retail 0x110410.
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    auto* element=static_cast<CMFCRibbonBaseElement*>(pButton);
    ++panel->m_nBottomElementsNum;
    openmfc::ribbon_side::CallSetParentCategory(element,panel->m_pParent);
    panel->m_arElements.Add(element);
}

// Symbol: ?AddToRight@CMFCRibbonMainPanel@@QEAAXPEAVCMFCRibbonBaseElement@@H@Z
extern "C" void MS_ABI impl__AddToRight_CMFCRibbonMainPanel__QEAAXPEAVCMFCRibbonBaseElement__H_Z(
    void* pThis, void* pElement, int count) {
    // Retail 0x110340: replace and destroy the previous right element.
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    auto* element=static_cast<CMFCRibbonBaseElement*>(pElement);
    if(panel->m_pElemOnRight) {
        panel->m_arElements.RemoveAt(panel->m_arElements.GetSize()-panel->m_nBottomElementsNum-1);
        delete panel->m_pElemOnRight;
        panel->m_pElemOnRight=nullptr;
    }
    openmfc::ribbon_side::CallSetParentCategory(element,panel->m_pParent);
    panel->m_arElements.InsertAt(panel->m_arElements.GetSize()-panel->m_nBottomElementsNum,element);
    panel->m_pElemOnRight=element; panel->m_nRightPaneWidth=count;
}

// Symbol: ?CopyFrom@CMFCRibbonMainPanel@@MEAAXAEAVCMFCRibbonPanel@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonMainPanel__MEAAXAEAVCMFCRibbonPanel___Z(void* pThis,void* pPanel)
{
    // Retail 0x110520.
    auto* self=static_cast<CMFCRibbonMainPanel*>(pThis);auto* src=static_cast<CMFCRibbonMainPanel*>(pPanel);
    impl__CopyFrom_CMFCRibbonPanel__MEAAXAEAV1__Z(self,*src);
    self->m_nBottomElementsNum=src->m_nBottomElementsNum;self->m_nTopMargin=src->m_nTopMargin;
    self->m_pMainButton=src->m_pMainButton;self->m_nRightPaneWidth=src->m_nRightPaneWidth;self->m_pElemOnRight=nullptr;
    if(src->m_pElemOnRight) {
        for(INT_PTR i=0;i<src->m_arElements.GetSize();++i) if(src->m_arElements[i]==src->m_pElemOnRight) { self->m_pElemOnRight=self->m_arElements[i];break; }
        if(self->m_pElemOnRight&&impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(self->m_pElemOnRight,impl__GetThisClass_CMFCRibbonRecentFilesList__SAPEAUCRuntimeClass__XZ()))
            impl__RemoveAll_CMFCRibbonButtonsGroup__QEAAXXZ(reinterpret_cast<CMFCRibbonButtonsGroup*>(self->m_pElemOnRight));
    }
}

// Symbol: ?DoPaint@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@@Z
// Stub: retail mfc140u RVA 0x1106c0 returns if USER32!IsRectEmpty finds the panel rectangle at +0x10c empty, and also returns if a later USER32!IntersectRect finds no overlap. Otherwise it performs main-panel and element geometry/drawing work using fields through +0x720 and several virtual calls. That layout and the required rendering support are unavailable.
extern "C" void MS_ABI impl__DoPaint_CMFCRibbonMainPanel__MEAAXPEAVCDC___Z(
    void* pThis, void* pDC) {
    (void)pThis;
    (void)pDC;
}

// Symbol: ?DrawApplicationButton@CMFCRibbonMainPanel@@IEAAXPEAVCDC@@PEAVCWnd@@@Z
// Stub: retail mfc140u RVA 0x110a30 returns if the application-button element at +0x718 is null or outside the eligible bounds; otherwise it temporarily changes that element's rectangle, calls its drawing virtuals at +0x430 and +0x308, then restores the rectangle. The panel layout is not modeled.
extern "C" void MS_ABI impl__DrawApplicationButton_CMFCRibbonMainPanel__IEAAXPEAVCDC__PEAVCWnd___Z(
    void* pThis, void* pDC, void* pWnd) {
    (void)pThis;
    (void)pDC;
    (void)pWnd;
}

// Symbol: ?GetCommandsFrame@CMFCRibbonMainPanel@@QEBA?AVCRect@@XZ
extern "C" CRect* MS_ABI impl__GetCommandsFrame_CMFCRibbonMainPanel__QEBA_AVCRect__XZ(void* pThis,CRect* result) {
    // Retail 0x110980 (member-function aggregate return uses RDX).
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    *result=panel->m_rectMenuElements;
    if(panel->m_pElemOnRight) {
        auto* right=panel->m_pElemOnRight;
        auto rect=openmfc::ribbon_side::IsOwnObject(right)?openmfc::ribbon_side::State(right).rect:openmfc::ribbon::Field<RECT>(right,0xc8);
        if(!::IsRectEmpty(&rect)) result->right=rect.right;
    }
    return result;
}

// Symbol: ?GetMenuElements@CMFCRibbonMainPanel@@IEBAHXZ
extern "C" int MS_ABI impl__GetMenuElements_CMFCRibbonMainPanel__IEBAHXZ(void* pThis) {
    // Retail 0x110500.
    auto* panel=static_cast<CMFCRibbonMainPanel*>(pThis);
    return int(panel->m_arElements.GetSize())-panel->m_nBottomElementsNum-(panel->m_pElemOnRight?1:0);
}

// Symbol: ?GetPreferedMenuLocation@CMFCRibbonMainPanel@@MEAAHAEAVCRect@@@Z
// Stub: retail mfc140u RVA 0x110630 returns FALSE and leaves the input rectangle untouched when +0x720 is null; otherwise it copies that element's rectangle, inflates it by -1, and applies a display-state adjustment before returning TRUE. The element field and supporting layout are unavailable.
extern "C" int MS_ABI impl__GetPreferedMenuLocation_CMFCRibbonMainPanel__MEAAHAEAVCRect___Z(
    void* pThis, CRect& rect) {
    (void)pThis;
    (void)rect;
    return 0;
}

// Symbol: ?MouseButtonDown@CMFCRibbonMainPanel@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
// Stub: retail mfc140u RVA 0x110b20 first calls the base-panel hit test, then tests the transformed application-button rectangle at +0x718; a hit calls the button's vtable slot +0x340 and returns null, otherwise it returns the base result. The required object layout is absent.
extern "C" void* MS_ABI impl__MouseButtonDown_CMFCRibbonMainPanel__MEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    void* pThis, long long point) {
    (void)pThis;
    (void)point;
    return nullptr;
}

// Symbol: ?OnDrawMenuBorder@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@PEAVCMFCRibbonPanelMenuBar@@@Z
// Stub: retail mfc140u RVA 0x1109f0 reads the menu-bar HWND at +0x40, calls USER32!GetParent (IAT slot 0x1802c72d8 in mfc140u), resolves the resulting window through an internal helper, then tail-calls DrawApplicationButton. The panel/menu-bar layouts are not modeled.
extern "C" void MS_ABI impl__OnDrawMenuBorder_CMFCRibbonMainPanel__MEAAXPEAVCDC__PEAVCMFCRibbonPanelMenuBar___Z(
    void* pThis, void* pDC, void* pBar) {
    (void)pThis;
    (void)pDC;
    (void)pBar;
}

// Symbol: ?RecalcWidths@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@H@Z
// Stub: --u did not resolve this export. The ANSI twin at mfc140 RVA 0x1109b0 initializes the array at +0x6a8, writes fields at +0xe4/+0xac, calls virtual/helper code, and appends a computed width; those fields are absent from the declared layout.
extern "C" void MS_ABI impl__RecalcWidths_CMFCRibbonMainPanel__MEAAXPEAVCDC__H_Z(
    void* pThis, void* pDC, int index) {
    (void)pThis;
    (void)pDC;
    (void)index;
}

// Symbol: ?Reposition@CMFCRibbonMainPanel@@MEAAXPEAVCDC@@AEBVCRect@@@Z
// Stub: --u did not resolve this export. The ANSI twin at mfc140 RVA 0x110a70 performs extensive element/panel geometry updates, using panel fields through +0x720 and element geometry; no matching shadow layout is available here.
extern "C" void MS_ABI impl__Reposition_CMFCRibbonMainPanel__MEAAXPEAVCDC__AEBVCRect___Z(
    void* pThis, void* pDC, const CRect& rect) {
    (void)pThis;
    (void)pDC;
    (void)rect;
}
