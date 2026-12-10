#include <ctime>
extern "C" void* impl___0CMFCBaseAccessibleObject__QEAA_XZ(void*);
#include "detail/RibbonContainerSupport.h"
extern "C" CClientDC* impl___0CClientDC__QEAA_PEAVCWnd___Z(CClientDC*,CWnd*);
extern "C" void impl___1CClientDC__UEAA_XZ(CClientDC*);
extern "C" CFont* impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(CDC*,CFont*);
extern "C" CGdiObject* impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(HGDIOBJ);
extern "C" void impl__UpdateScrollButtons_CMFCRibbonCategory__IEAAXXZ(CMFCRibbonCategory*);

extern "C" void* impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonCategory__VCSize___Z(void*,CMFCRibbonCategory*,CSize);
extern "C" void impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(CMFCRibbonBaseElement*,CMFCPopupMenu*);

extern "C" int impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(CMFCToolBarImages*,double);
#include "detail/CMFCToolBarImagesSupport.h"
extern "C" void impl__CommonInit_CMFCRibbonPanel__IEAAXPEB_WPEAUHICON_____Z(CMFCRibbonPanel*,const wchar_t*,HICON);
extern "C" CMFCRibbonBaseElement* impl__FindByID_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__I_Z(const CMFCRibbonPanel*,UINT);
extern "C" int impl__HasElement_CMFCRibbonPanel__QEBAHPEBVCMFCRibbonBaseElement___Z(const CMFCRibbonPanel*,const CMFCRibbonBaseElement*);
extern "C" void impl__GetElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonPanel*,openmfc::ribbon::ElementArray&);
extern "C" void impl__GetElementsByID_CMFCRibbonPanel__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonPanel*,UINT,openmfc::ribbon::ElementArray&);
extern "C" void impl__GetItemIDsList_CMFCRibbonPanel__QEBAXAEAV__CList_II___Z(const CMFCRibbonPanel*,CList<UINT,UINT>&);
extern "C" void impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonPanel*,openmfc::ribbon::ElementArray&);
extern "C" int impl__IsCollapsed_CMFCRibbonPanel__QEBAHXZ(const CMFCRibbonPanel*);
#include "detail/RibbonElementSideState.h"
extern "C" CObject* impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(CRuntimeClass*);
extern "C" int impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(CMFCToolBarImages*,CMFCToolBarImages*);

extern "C" CMFCRibbonBaseElement* impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(const CMFCRibbonPanel*);
extern "C" CMFCRibbonBaseElement* impl__GetFocused_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(const CMFCRibbonPanel*);
extern "C" void impl__CancelMode_CMFCRibbonPanel__IEAAXXZ(CMFCRibbonPanel*);
extern "C" int impl__GetMinWidth_CMFCRibbonPanel__IEAAHPEAVCDC___Z(CMFCRibbonPanel*,CDC*);

extern "C" CFrameWnd* impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" int impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(void*);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(CMFCRibbonCategory*,int);

// CMFCRibbonCategory — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-17_impl.cpp, mfccore.cpp, ole_olectors_exports.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CMFCRibbonCategorySupport.h"
#include "detail/MfccoreSupport.h"

#include "openmfc/afxole.h"
#include "openmfc/afxmfc.h"

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif


























extern "C" void impl__CleanUpSizes_CMFCRibbonPanel__IEAAXXZ(CMFCRibbonPanel*);
extern "C" void impl__SetName_CMFCRibbonCategory__QEAAXPEB_W_Z(CMFCRibbonCategory*,const wchar_t*);
// Implementations this unit calls that are defined with their own class.
extern "C" void MS_ABI impl___1CMFCRibbonPanel__UEAA_XZ(void* pThis);

// Symbol: ??0CMFCRibbonCategory@@IEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonCategory__IEAA_XZ(void* pThis) {
    if (!pThis) return nullptr;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    CMFCRibbonCategory* category = new(pThis) CMFCRibbonCategory();
    return category;
}
// Symbol: ??1CMFCRibbonCategory@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonCategory__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CMFCRibbonCategory*>(pThis)->CMFCRibbonCategory::~CMFCRibbonCategory();
}
// Symbol: ?AddPanel@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@PEB_WPEAUHICON__@@PEAUCRuntimeClass@@@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__AddPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEB_WPEAUHICON____PEAUCRuntimeClass___Z(CMFCRibbonCategory* pThis,const wchar_t* lpszLabel,HICON hIcon,CRuntimeClass* pClass) {
    // Retail 0xed860.
    return pThis->CMFCRibbonCategory::AddPanel(lpszLabel,hIcon,pClass);
}
// Symbol: ?GetPanel@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@H@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__GetPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__H_Z(
    CMFCRibbonCategory* pThis, int nIndex) {
    if (!pThis || nIndex < 0) return nullptr;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);

    const auto panels = openmfc::ribbon::Array(pThis->m_arPanels);
    if (nIndex >= static_cast<int>(panels.size())) return nullptr;
    return panels[static_cast<size_t>(nIndex)];
}
// Symbol: ?GetPanelCount@CMFCRibbonCategory@@QEBAHXZ
extern "C" int MS_ABI impl__GetPanelCount_CMFCRibbonCategory__QEBAHXZ(const CMFCRibbonCategory* pThis) {
    if (!pThis) return 0;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);

    return static_cast<int>(openmfc::ribbon::Array((const_cast<CMFCRibbonCategory*>(pThis))->m_arPanels).size());
}
// Symbol: ?CreateObject@CMFCRibbonCategory@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonCategory__SAPEAVCObject__XZ() {
    return new CMFCRibbonCategory();
}
// Symbol: ?GetRuntimeClass@CMFCRibbonCategory@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonCategory__UEBAPEAUCRuntimeClass__XZ(
    const CMFCRibbonCategory* pThis) {
    return CMFCRibbonCategory::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCRibbonCategory@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonCategory__SAPEAUCRuntimeClass__XZ() {
    return CMFCRibbonCategory::GetThisClass();
}
// Symbol: ?AddHidden@CMFCRibbonCategory@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__AddHidden_CMFCRibbonCategory__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonCategory* pThis, CMFCRibbonBaseElement* pElem)
{
    // Retail 0xeef20.
    openmfc::ribbon_side::CallSetParentCategory(pElem,pThis);
    pThis->m_arElements.Add(pElem);
}
// Symbol: ?CleanUpSizes@CMFCRibbonCategory@@IEAAXXZ
extern "C" void MS_ABI impl__CleanUpSizes_CMFCRibbonCategory__IEAAXXZ(
    CMFCRibbonCategory* pThis)
{
    // Retail 0xee370.
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) {
        impl__CleanUpSizes_CMFCRibbonPanel__IEAAXXZ(panel);
        panel->m_arWidths.RemoveAll();
    }
    pThis->m_nLastCategoryWidth=pThis->m_nMinWidth=-1;
}
// Symbol: ?CommonInit@CMFCRibbonCategory@@IEAAXPEAVCMFCRibbonBar@@PEB_WIIVCSize@@2@Z
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonCategory__IEAAXPEAVCMFCRibbonBar__PEB_WIIVCSize__2_Z(
    CMFCRibbonCategory* category, CMFCRibbonBar* bar, const wchar_t* name,
    UINT smallResource, UINT large, CSize smallSize, CSize largeSize)
{
    if (category) category->CommonInit(bar, name, smallResource, large, smallSize, largeSize);
}
// Symbol: ?CopyFrom@CMFCRibbonCategory@@UEAAXAEAV1@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonCategory__UEAAXAEAV1__Z(CMFCRibbonCategory* pThis,CMFCRibbonCategory& src)
{
    // Retail 0xef340.
    pThis->m_strName=src.m_strName;pThis->m_bIsActive=src.m_bIsActive;pThis->m_bIsVisible=src.m_bIsVisible;
    for(auto* original:openmfc::ribbon::Array(src.m_arPanels)) {
        auto* panel=static_cast<CMFCRibbonPanel*>(impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(original->GetRuntimeClass()));
        using CopyPanel=void (*)(CMFCRibbonPanel*,CMFCRibbonPanel&);
        openmfc::ribbon::Slot<CopyPanel>(panel,0x170)(panel,*original);
        auto* button=reinterpret_cast<CMFCRibbonBaseElement*>(panel->m_btnDefault);
        auto* source=reinterpret_cast<CMFCRibbonBaseElement*>(original->m_btnDefault);
        openmfc::ribbon_side::CallCopyFrom(button,*source);openmfc::ribbon_side::CallSetOriginal(button,source);
        pThis->m_arPanels.Add(panel);
    }
    pThis->m_pParentRibbonBar=src.m_pParentRibbonBar;pThis->m_rect=src.m_rect;
    openmfc::ribbon_side::CallCopyFrom(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_Tab),*reinterpret_cast<CMFCRibbonBaseElement*>(src.m_Tab));
    pThis->m_dwData=src.m_dwData;pThis->m_uiContextID=src.m_uiContextID;pThis->m_pParentMenuBar=src.m_pParentMenuBar;
    impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(&src.m_SmallImages,&pThis->m_SmallImages);
    impl__CopyTo_CMFCToolBarImages__QEAAHAEAV1__Z(&src.m_LargeImages,&pThis->m_LargeImages);
    pThis->m_arCollapseOrder.RemoveAll();pThis->m_arCollapseOrder.Copy(src.m_arCollapseOrder);
    openmfc::ribbon_side::CallCopyFrom(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_ScrollLeft),*reinterpret_cast<CMFCRibbonBaseElement*>(src.m_ScrollLeft));
    openmfc::ribbon::Field<void*>(pThis->m_ScrollLeft,0xe0)=pThis;
    openmfc::ribbon_side::CallCopyFrom(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_ScrollRight),*reinterpret_cast<CMFCRibbonBaseElement*>(src.m_ScrollRight));
    openmfc::ribbon::Field<void*>(pThis->m_ScrollRight,0xe0)=pThis;
    pThis->m_uiSmallImagesResID=src.m_uiSmallImagesResID;pThis->m_uiLargeImagesResID=src.m_uiLargeImagesResID;
}
// CMFCRibbonCategory::EnsureVisible(CMFCRibbonButton*) -- retail walks the
// panel hierarchy, hit-tests the button's rect against the visible viewport
// and scrolls the category accordingly (also unwinding focus state). Requires
// the element geometry/scroll model OpenMFC does not have.
// TODO(clean-room): transcribed partially -- element geometry and category
// scrolling are not modeled.
// Symbol: ?EnsureVisible@CMFCRibbonCategory@@IEAAXPEAVCMFCRibbonButton@@@Z
extern "C" void MS_ABI impl__EnsureVisible_CMFCRibbonCategory__IEAAXPEAVCMFCRibbonButton___Z(
    CMFCRibbonCategory* pThis, CMFCRibbonButton* /*pButton*/)
{
    if (!pThis) return;
}
// CMFCRibbonCategory::FindByData(unsigned __int64, int) const -- retail scans
// each panel (calling panel FindByData) and, when nIndexToStart == 0, the
// hidden list first, matching an element's data member (+0x110). OpenMFC's
// CMFCRibbonBaseElement has no data member/accessor, so no element can ever
// match.
// TODO(clean-room): transcribed partially -- element data members are not
// modeled.
// Symbol: ?FindByData@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@_KH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement___KH_Z(
    const CMFCRibbonCategory* pThis, unsigned long long /*dwData*/,
    int /*nIndexToStart*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}

// Symbol: ?FindByID@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@IH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__IH_Z(const CMFCRibbonCategory* pThis,UINT nID,int visibleOnly) {
    // Retail 0xeebc0.
    if(!pThis) return nullptr;
    if(!visibleOnly) for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) if(element->GetID()==nID) return element;
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels))
        if(auto* found=impl__FindByID_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__I_Z(panel,nID)) return found;
    return nullptr;
}
// CMFCRibbonCategory::FindPanelWithElem(const CMFCRibbonBaseElement*) --
// retail calls a panel member test on each panel (0x18011b640) and returns
// the first panel that contains the element. Implemented over the side-table
// element lists, which is where OpenMFC keeps panel membership (see
// CMFCRibbonPanel::Add in cbarcore.cpp).
// Symbol: ?FindPanelWithElem@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@PEBVCMFCRibbonBaseElement@@@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__FindPanelWithElem_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonCategory* pThis, const CMFCRibbonBaseElement* pElement) {
    // Retail 0xeeeb0.
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels))
        if(impl__HasElement_CMFCRibbonPanel__QEBAHPEBVCMFCRibbonBaseElement___Z(panel,pElement)) return panel;
    return nullptr;
}
// Symbol: ?GetDroppedDown@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonCategory* pThis)
{
    // Retail 0xef200.
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) { if(auto* element=impl__GetDroppedDown_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(panel)) return element; }
    return nullptr;
}

// Symbol: ?GetElements@CMFCRibbonCategory@@QEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonCategory* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    arElements.RemoveAll();
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) impl__GetElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(panel,arElements);
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) arElements.Add(element);
}

// Symbol: ?GetElementsByID@CMFCRibbonCategory@@QEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonCategory__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonCategory* pThis, unsigned int uiCmd,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) impl__GetElementsByID_CMFCRibbonPanel__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(panel,uiCmd,arElements);
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) if(element->GetID()==uiCmd) arElements.Add(element);
}

// Symbol: ?GetFirstVisibleElement@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFirstVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonCategory* pThis) {
    if(pThis->m_arPanels.IsEmpty()) return nullptr;
    auto* category=const_cast<CMFCRibbonCategory*>(pThis);
    if(category->m_nScrollOffset>0) openmfc::ribbon::Call<void>(category,0x1d0,TRUE,category->m_nScrollOffset);
    auto* panel=category->m_arPanels[0];
    if(impl__IsCollapsed_CMFCRibbonPanel__QEBAHXZ(panel)) return reinterpret_cast<CMFCRibbonBaseElement*>(panel->m_btnDefault);
    return panel->m_arElements.IsEmpty()?nullptr:panel->m_arElements[0];
}
// Symbol: ?GetFocused@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonCategory* pThis)
{
    // Retail 0xeff30.
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) { if(auto* element=impl__GetFocused_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement__XZ(panel)) return element; }
    return nullptr;
}
// Symbol: ?GetHighlighted@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetHighlighted_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonCategory* pThis)
{
    // Retail 0xeff90.
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) { if(panel->m_pHighlighted) return panel->m_pHighlighted; }
    return nullptr;
}
// Symbol: ?GetImageSize@CMFCRibbonCategory@@QEBA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__GetImageSize_CMFCRibbonCategory__QEBA_AVCSize__H_Z(
    const CMFCRibbonCategory* category, CSize* result, BOOL large)
{
    if (result) *result = category ? category->GetImageSize(large) : CSize(0, 0);
    return result;
}

// Symbol: ?GetItemIDsList@CMFCRibbonCategory@@QEBAXAEAV?$CList@II@@H@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonCategory__QEBAXAEAV__CList_II__H_Z(const CMFCRibbonCategory* pThis,CList<UINT,UINT>& ids,int hiddenOnly) {
    if(!hiddenOnly) for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) impl__GetItemIDsList_CMFCRibbonPanel__QEBAXAEAV__CList_II___Z(panel,ids);
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) openmfc::ribbon_side::CallGetItemIDsList(element,ids);
}

// Symbol: ?GetLastVisibleElement@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetLastVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonCategory* pThis) {
    if(pThis->m_arPanels.IsEmpty()) return nullptr;
    auto* category=const_cast<CMFCRibbonCategory*>(pThis);
    while(!::IsRectEmpty(&openmfc::ribbon::Field<RECT>(category->m_ScrollRight,0xc8))) openmfc::ribbon::Call<void>(category,0x1d0,FALSE,0);
    auto* panel=category->m_arPanels[category->m_arPanels.GetUpperBound()];
    if(impl__IsCollapsed_CMFCRibbonPanel__QEBAHXZ(panel)) return reinterpret_cast<CMFCRibbonBaseElement*>(panel->m_btnDefault);
    return panel->m_arElements.IsEmpty()?nullptr:panel->m_arElements[panel->m_arElements.GetUpperBound()];
}
// CMFCRibbonCategory::GetMaxHeight(CDC*) -- retail returns the maximum of the
// panels' GetMaxHeight results plus the category rect height (+7). Panel
// heights and the category rect are not modeled.
// TODO(clean-room): transcribed partially -- panel layout heights are not
// modeled.
// Symbol: ?GetMaxHeight@CMFCRibbonCategory@@QEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__GetMaxHeight_CMFCRibbonCategory__QEAAHPEAVCDC___Z(
    CMFCRibbonCategory* pThis, CDC* /*pDC*/)
{
    if (!pThis) return 0;
    return 0;
}
// Symbol: ?GetMinWidth@CMFCRibbonCategory@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__GetMinWidth_CMFCRibbonCategory__IEAAHPEAVCDC___Z(CMFCRibbonCategory* pThis,CDC* pDC)
{
    // Retail 0xee400.
    int width=2;
    for(auto panel:openmfc::ribbon::Array(pThis->m_arPanels)) width+=2+impl__GetMinWidth_CMFCRibbonPanel__IEAAHPEAVCDC___Z(panel,pDC);
    return width;
}
// Symbol: ?GetPanelFromPoint@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonPanel@@VCPoint@@@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(
    const CMFCRibbonCategory* pThis, CPoint pt)
{
    // Retail 0xee700: first panel whose rectangle contains the point.
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) if(panel->m_rect.PtInRect(pt)) return panel;
    return nullptr;
}
// CMFCRibbonCategory::GetPanelIndex(const CMFCRibbonPanel*) const -- retail
// scans the panel CArray for the pointer and returns its index or -1.
// Implemented over the side-table panel list.
// Symbol: ?GetPanelIndex@CMFCRibbonCategory@@QEBAHPEBVCMFCRibbonPanel@@@Z
extern "C" int MS_ABI impl__GetPanelIndex_CMFCRibbonCategory__QEBAHPEBVCMFCRibbonPanel___Z(
    const CMFCRibbonCategory* pThis, const CMFCRibbonPanel* pPanel)
{
    if (!pThis || !pPanel) return -1;

    std::lock_guard<std::mutex> lock(RibbonMutex());


    const auto panels = openmfc::ribbon::Array(pThis->m_arPanels);
    for (size_t i = 0; i < panels.size(); i++) {
        if (panels[i] == pPanel) {
            return static_cast<int>(i);
        }
    }
    return -1;
}
// CMFCRibbonCategory::GetParentButton() const -- retail walks the category's
// parent scroll-button chain (+0x768 -> button +0x40 -> parent) and returns
// its parent button. The scroll-button model is not modeled.
// TODO(clean-room): transcribed partially -- the category scroll button
// hierarchy is not modeled.
// Symbol: ?GetParentButton@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetParentButton_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonCategory* pThis)
{
    if (!pThis) return nullptr;
    return nullptr;
}
void CMFCRibbonCategory::SetImageResources(UINT smallResource,UINT largeResource,CSize smallSize,CSize largeSize) {
    using namespace openmfc::ribbon;
    m_uiSmallImagesResID=smallResource;m_uiLargeImagesResID=largeResource;
    if(smallSize.cx||smallSize.cy) Field<CSize>(&m_SmallImages,0x68)=smallSize;
    if(largeSize.cx||largeSize.cy) Field<CSize>(&m_LargeImages,0x68)=largeSize;
    if(smallResource&&!m_SmallImages.Load(WORD(smallResource))) m_uiSmallImagesResID=0;
    if(largeResource&&!m_LargeImages.Load(WORD(largeResource))) m_uiLargeImagesResID=0;
    auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if(!Field<int>(data,0)) impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
    double scale=Field<int>(data,0x2c0)?Field<double>(data,0x2b8):1.0;
    if(scale!=1.0) {
        if(smallSize.cx==16&&smallSize.cy==16) impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(&m_SmallImages,scale);
        if(largeSize.cx==32&&largeSize.cy==32) impl__SmoothResize_CMFCToolBarImages__QEAAHN_Z(&m_LargeImages,scale);
    }
}
CSize CMFCRibbonCategory::GetImageSize(BOOL large) const { return (large ? m_LargeImages : m_SmallImages).GetImageSize(); }
int CMFCRibbonCategory::GetImageCount(BOOL large) const { return (large ? m_LargeImages : m_SmallImages).GetCount(); }
BOOL CMFCRibbonCategory::OnDrawImage(CDC* dc,CRect rect,CMFCRibbonBaseElement* element,BOOL large,int index,BOOL center) {
    // Retail 0xeef90.
    using namespace openmfc::ribbon;
    auto& images=large?m_LargeImages:m_SmallImages;
    if(index>=images.GetCount()) return FALSE;
    CSize size=images.GetImageSize();int x=rect.left,y=rect.top;
    if(center) { x+=std::max(0,(rect.Width()-size.cx)/2);y+=std::max(0,(rect.Height()-size.cy)/2); }
    auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if(!Field<int>(data,0)) impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
    Field<COLORREF>(&images,0xd8)=Field<COLORREF>(data,0x28);
    tagAFXDrawState state{};images.PrepareDrawImage(state,size,FALSE);
    BOOL disabled=IsCompactElement(element)?ElementBool(element,0x148):Call<BOOL>(element,0x1c8);
    images.Draw(dc,x,y,index,FALSE,FALSE,disabled,FALSE,FALSE,255);
    images.EndDrawImage(state);return TRUE;
}
CMFCRibbonBar* CMFCRibbonCategory::GetParentRibbonBar() const { return m_pParentRibbonBar; }

void CMFCRibbonCategory::CommonInit(CMFCRibbonBar* bar, const wchar_t* name, UINT smallResource, UINT large,
                                    CSize smallSize, CSize largeSize) {
    m_bMouseIsPressed=m_bIsActive=FALSE; m_bIsVisible=TRUE; m_uiContextID=0;
    m_nLastCategoryWidth=m_nMinWidth=-1; m_nLastCategoryOffsetY=0; m_dwData=0;
    m_rect.SetRectEmpty(); m_pParentMenuBar=nullptr; m_nScrollOffset=0; m_ActiveTime=-1;
    openmfc::ribbon::Field<void*>(m_Tab,0xe0)=this;
    openmfc::ribbon::Field<void*>(m_ScrollLeft,0xe0)=this;
    openmfc::ribbon::Field<void*>(m_ScrollRight,0xe0)=this;
    openmfc::ribbon::Field<BOOL>(m_ScrollLeft,0x270)=TRUE;
    openmfc::ribbon::Field<BOOL>(m_ScrollRight,0x270)=FALSE;
    impl__SetName_CMFCRibbonCategory__QEAAXPEB_W_Z(this,name);
    SetParentRibbonBar(bar);
    SetImageResources(smallResource, large, smallSize, largeSize);
    int newline=m_strName.Find(L'\n');
    if(newline>=0) {
        CString keys=m_strName.Mid(newline+1);
        openmfc::ribbon::Call<void>(m_Tab,0x180,keys.GetString(),static_cast<const wchar_t*>(nullptr));
        m_strName=m_strName.Left(newline);
    }
}

CMFCRibbonCategory::CMFCRibbonCategory(const wchar_t* name, UINT smallResource, UINT large) {
    openmfc::ribbon::ConstructEmbeddedElement(m_Tab,g_retailVft_CMFCRibbonTab,sizeof(m_Tab),false);
    openmfc::ribbon::ConstructEmbeddedElement(m_ScrollLeft,g_retailVft_CRibbonCategoryScroll,sizeof(m_ScrollLeft),true);
    openmfc::ribbon::ConstructEmbeddedElement(m_ScrollRight,g_retailVft_CRibbonCategoryScroll,sizeof(m_ScrollRight),true);
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonCategory;
    CommonInit(nullptr, name, smallResource, large, CSize(0, 0), CSize(0, 0));

}
CMFCRibbonCategory::~CMFCRibbonCategory() {
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonCategory;
    for(auto panel:openmfc::ribbon::Array(m_arPanels)) if(panel) delete panel;
    for(auto element:openmfc::ribbon::Array(m_arElements)) if(element) delete element;
    openmfc::ribbon::DestroyEmbeddedElement(m_ScrollRight,true);
    openmfc::ribbon::DestroyEmbeddedElement(m_ScrollLeft,true);
    openmfc::ribbon::DestroyEmbeddedElement(m_Tab,false);
}
CMFCRibbonPanel* CMFCRibbonCategory::AddPanel(const wchar_t* label,HICON icon,CRuntimeClass* rtc) {
    if(!label) AfxThrowInvalidArgException();
    CMFCRibbonPanel* panel;
    if(rtc) {
        auto* object=impl__CreateObject_CRuntimeClass__QEAAPEAVCObject__XZ(rtc);
        if(!object||!openmfc::ribbon_side::IsKindOf(object,"CMFCRibbonPanel")) return nullptr;
        panel=static_cast<CMFCRibbonPanel*>(object);
        impl__CommonInit_CMFCRibbonPanel__IEAAXPEB_WPEAUHICON_____Z(panel,label,icon);
    } else panel=new CMFCRibbonPanel(label,icon);
    AddPanel(panel);return panel;
}
void CMFCRibbonCategory::AddPanel(CMFCRibbonPanel* panel) {
    if(!panel) return;
    m_arPanels.Add(panel);panel->m_pParent=this;
    openmfc::ribbon::Field<void*>(panel->m_btnLaunch,0xe0)=this;
    openmfc::ribbon::Field<void*>(panel->m_btnDefault,0xe0)=this;
    m_nLastCategoryWidth=m_nMinWidth=-1;
}
int CMFCRibbonCategory::GetPanelCount() const {

    return static_cast<int>(openmfc::ribbon::Array(this->m_arPanels).size());
}
CMFCRibbonPanel* CMFCRibbonCategory::GetPanel(int nIndex) const {

    if (nIndex < 0 || nIndex >= static_cast<int>(openmfc::ribbon::Array(this->m_arPanels).size())) return nullptr;
    return openmfc::ribbon::Array(this->m_arPanels)[static_cast<size_t>(nIndex)];
}
CString CMFCRibbonCategory::GetName() const { return m_strName; }
// Symbol: ??0CMFCRibbonCategory@@IEAA@PEAVCMFCRibbonBar@@PEB_WIIVCSize@@2@Z
extern "C" void* MS_ABI impl___0CMFCRibbonCategory__IEAA_PEAVCMFCRibbonBar__PEB_WIIVCSize__2_Z(
    void* storage, CMFCRibbonBar* bar, const wchar_t* name, UINT smallResource, UINT large,
    CSize smallSize, CSize largeSize) {
    if (!storage) return nullptr;
    auto* category = new (storage) CMFCRibbonCategory();
    category->CommonInit(bar, name, smallResource, large, smallSize, largeSize);
    return category;
}
//=============================================================================
// CMFCRibbonCategory — remaining exports.
//
// Every body below was decoded from the retail mfc140 export (ordinal -> RVA
// -> objdump); the RVA is cited on each one.  Two facts shape the whole block:
//
//  * The retail category carries far more state than the clean-room class —
//    the bodies below reference members out past +0xb00.  The ones that
//    matter here are
//    the panel CArray (m_arPanels at +0x7a0 — its data pointer at +0x7a8 and
//    its size at +0x7b0), the parent ribbon bar (m_pParentRibbonBar at
//    +0x760), the category rect (m_rect at +0xc0), the per-child rect
//    (+0x7c..+0x88), the horizontal scroll offset (m_nScrollOffset at
//    +0x758), the two embedded scroll buttons (m_ScrollLeft at +0x268 and
//    m_ScrollRight at +0x4e0) plus the parent menu bar (m_pParentMenuBar at
//    +0x768), the embedded tab element (m_Tab at +0xd8), the base class's
//    CAccessibilityData block (+0x40), the two CMFCToolBarImages lists
//    (m_SmallImages at +0x7d0 and m_LargeImages at +0x968, each with its
//    image size at +0x68 into it, i.e. +0x838 / +0x9d0), the collapse-order
//    CArray (m_arCollapseOrder at +0x778) and the non-visible element CArray
//    (m_arElements at +0xb00, data +0xb08 / size +0xb10).  OpenMFC's clean-room
//    CMFCRibbonCategory declares only m_strName plus a 64-byte opaque pad, so
//    NONE of those members exists here.
//  * The one thing OpenMFC does model is the panel list, kept in the
//    ribbon_state side table (see detail/RibbonState.h and AddPanel above).
//    Wherever retail only needs m_arPanels, the body is transcribed in full
//    against that side table; everywhere else the function is left a
//    documented no-op rather than a guess.
//
// Where retail has a branch for "no parent ribbon bar" or "no image size",
// that branch is the only reachable state in OpenMFC and is called out as
// such.  Deviations from retail are named explicitly.
//=============================================================================



// CMFCRibbonCategory::accHitTest(long, long, VARIANT*) — retail (RVA 0xf1330)
// rejects a NULL output with E_INVALIDARG; then, if m_pParentRibbonBar (+0x760) is
// NULL or has no window (+0x40), it returns S_FALSE without touching the
// output.  Otherwise it sets the output to VT_I4/0, maps the screen point to
// bar client coordinates, and returns the first panel whose rect (+0x10c)
// contains it as a VT_DISPATCH.  OpenMFC has no m_pParentRibbonBar member at all,
// so the "no ribbon bar" branch is the only reachable one.
// TODO(clean-room): transcribed partially — the parent ribbon bar and the
// panel rects are not modeled.
// Symbol: ?accHitTest@CMFCRibbonCategory@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonCategory__UEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonCategory* pThis, long /*xLeft*/, long /*yTop*/, VARIANT* pvarChild)
{
    if (!pThis) return E_INVALIDARG;
    if (!pvarChild) return E_INVALIDARG;
    return S_FALSE;
}

// CMFCRibbonCategory::accLocation(long*, long*, long*, long*, VARIANT) —
// retail (RVA 0xf10f0) returns E_INVALIDARG unless all four output pointers
// are non-NULL.  It then returns S_OK *without writing anything* when
// varChild is not VT_I4, when varChild.lVal < 0, or when varChild.lVal == 0
// and m_pParentRibbonBar (+0x760) is NULL / has no window (+0x40).  Only two paths
// fill the outputs: lVal == 0 uses the category rect (+0xc0) mapped to screen
// coordinates, and lVal > 0 calls the virtual at vtable+0x160 and reads the
// child rect at +0x7c..+0x88.  Neither member is modeled here, so the
// "nothing written, S_OK" path is taken — which is exactly retail's own
// behaviour for lVal == 0 with no ribbon bar, and a deviation for lVal > 0.
// TODO(clean-room): transcribed partially — the category/child rects and the
// parent ribbon bar are not modeled.
// Symbol: ?accLocation@CMFCRibbonCategory@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonCategory__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonCategory* pThis, long* pxLeft, long* pyTop, long* pcxWidth,
    long* pcyHeight, VARIANT /*varChild*/)
{
    if (!pThis) return E_INVALIDARG;
    if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_INVALIDARG;
    return S_OK;
}

// CMFCRibbonCategory::accNavigate(long, VARIANT, VARIANT*) — transcribed in
// full from retail RVA 0xf1200.  The only category state it reads is the
// panel count (m_arPanels size at +0x7b0), which OpenMFC keeps in the ribbon
// state side table, so the whole control flow carries over:
//
//   pvarEnd->vt = VT_EMPTY;                        (written before any check)
//   if (varStart.vt != VT_I4) return E_INVALIDARG;
//   NAVDIR_LEFT(3) / NAVDIR_PREVIOUS(6):
//       lVal == 0 -> the parent bar's last tab (see below), else
//       --lVal; pvarEnd = VT_I4/lVal; > 0 ? S_OK : (VT_EMPTY, S_FALSE)
//   NAVDIR_RIGHT(4) / NAVDIR_NEXT(5):
//       lVal == 0 -> S_FALSE, else
//       ++lVal; pvarEnd = VT_I4/lVal; > panel count ? (VT_EMPTY, S_FALSE) : S_OK
//   NAVDIR_FIRSTCHILD(7): lVal != 0 ? S_FALSE : (VT_I4/1, S_OK)
//   NAVDIR_LASTCHILD(8):  lVal != 0 ? S_FALSE : (VT_I4/panel count, S_OK)
//   anything else: S_FALSE
//
// The one branch that cannot be reproduced is LEFT/PREVIOUS with lVal == 0:
// retail walks to m_pParentRibbonBar (+0x760), and when it is NULL or has no
// window (+0x40) returns S_FALSE — which is what happens here, since OpenMFC
// declares no ribbon-bar member.  With a bar it would hand back, as a
// VT_DISPATCH, the last element of the CArray inside the bar's m_TabElements
// group (data at +0x620, size at +0x628) — or the bar's m_Tabs group itself
// (+0x1a58) when that array is empty — via ExternalAddRef + GetInterface with
// the IID at 0x1802d7a98, which objdump reads as
// {00020400-0000-0000-C000-000000000046} = IID_IDispatch.
// Deviation: retail writes through pvarEnd with no NULL check; this guards it.
// Symbol: ?accNavigate@CMFCRibbonCategory@@UEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonCategory__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonCategory* pThis, long navDir, VARIANT varStart, VARIANT* pvarEnd)
{
    if (!pThis || !pvarEnd) return E_INVALIDARG;

    pvarEnd->vt = 0 /*VT_EMPTY*/;
    if (varStart.vt != 3 /*VT_I4*/) return E_INVALIDARG;

    const long nPanels = static_cast<long>(
        impl__GetPanelCount_CMFCRibbonCategory__QEBAHXZ(pThis));

    switch (navDir) {
    case 3 /*NAVDIR_LEFT*/:
    case 6 /*NAVDIR_PREVIOUS*/: {
        long nChild = varStart.lVal;
        if (nChild == 0) return S_FALSE;   // retail: last tab of m_pParentRibbonBar
        nChild--;
        pvarEnd->vt = 3 /*VT_I4*/;
        pvarEnd->lVal = nChild;
        if (nChild > 0) return S_OK;
        pvarEnd->vt = 0 /*VT_EMPTY*/;
        return S_FALSE;
    }
    case 4 /*NAVDIR_RIGHT*/:
    case 5 /*NAVDIR_NEXT*/: {
        long nChild = varStart.lVal;
        if (nChild == 0) return S_FALSE;
        nChild++;
        pvarEnd->vt = 3 /*VT_I4*/;
        pvarEnd->lVal = nChild;
        if (nChild > nPanels) {
            pvarEnd->vt = 0 /*VT_EMPTY*/;
            return S_FALSE;
        }
        return S_OK;
    }
    case 7 /*NAVDIR_FIRSTCHILD*/:
        if (varStart.lVal != 0) return S_FALSE;
        pvarEnd->vt = 3 /*VT_I4*/;
        pvarEnd->lVal = 1;
        return S_OK;
    case 8 /*NAVDIR_LASTCHILD*/:
        if (varStart.lVal != 0) return S_FALSE;
        pvarEnd->vt = 3 /*VT_I4*/;
        pvarEnd->lVal = nPanels;
        return S_OK;
    default:
        return S_FALSE;
    }
}

// CMFCRibbonCategory::get_accChild(VARIANT, IDispatch**) — retail (RVA
// 0xf1060):
//   if (ppdispChild == NULL) return E_INVALIDARG;
//   if (varChild.vt != VT_I4) return S_FALSE;            (output untouched)
//   i = varChild.lVal - 1;  out of [0, panel count) -> AfxThrowInvalidArgException
//   pPanel = m_arPanels[i];  if (!pPanel) return S_FALSE; (output untouched)
//   pPanel->ExternalAddRef();
//   *ppdispChild = pPanel->GetInterface(&IID_IDispatch);  (written even if NULL;
//                        the IID at 0x1802d7a98 reads {00020400-...-46})
//   return *ppdispChild ? S_OK : S_FALSE;
// The bounds check is transcribed against the side-table panel list.  OpenMFC's
// CMFCRibbonPanel is not a CCmdTarget and exposes no IDispatch, so the final
// step always produces NULL — i.e. retail's own "GetInterface returned NULL"
// path: write NULL, return S_FALSE.
// Deviation: an out-of-range child returns S_FALSE here instead of throwing.
// TODO(clean-room): transcribed partially — panel IDispatch is not modeled.
// Symbol: ?get_accChild@CMFCRibbonCategory@@UEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_CMFCRibbonCategory__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CMFCRibbonCategory* pThis, VARIANT varChild, IDispatch** ppdispChild)
{
    if (!pThis) return E_INVALIDARG;
    if (!ppdispChild) return E_INVALIDARG;
    if (varChild.vt != 3 /*VT_I4*/) return S_FALSE;

    const int nIndex = static_cast<int>(varChild.lVal) - 1;
    if (nIndex < 0 ||
        nIndex >= impl__GetPanelCount_CMFCRibbonCategory__QEBAHXZ(pThis)) {
        return S_FALSE;
    }

    CMFCRibbonPanel* pPanel =
        impl__GetPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__H_Z(pThis, nIndex);
    if (!pPanel) return S_FALSE;

    *ppdispChild = nullptr;
    return S_FALSE;
}

// CMFCRibbonCategory::get_accChildCount(long*) — transcribed in full from
// retail RVA 0xf1040:
//   if (pcountChildren == NULL) return E_INVALIDARG;
//   *pcountChildren = (long)m_arPanels.GetSize();   (32-bit store)
//   return S_OK;
// The panel count is the one piece of category state OpenMFC models.
// Symbol: ?get_accChildCount@CMFCRibbonCategory@@UEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonCategory__UEAAJPEAJ_Z(
    CMFCRibbonCategory* pThis, long* pcountChildren)
{
    if (!pThis) return E_INVALIDARG;
    if (!pcountChildren) return E_INVALIDARG;
    *pcountChildren =
        static_cast<long>(impl__GetPanelCount_CMFCRibbonCategory__QEBAHXZ(pThis));
    return S_OK;
}

// CMFCRibbonCategory::get_accParent(IDispatch**) — retail (RVA 0xf0ff0):
//   if (ppdispParent == NULL) return E_INVALIDARG;
//   *ppdispParent = NULL;
//   if (m_pParentRibbonBar == NULL || m_pParentRibbonBar->m_hWnd == NULL) return S_FALSE;
//   IDispatch* p = m_pParentRibbonBar->GetAccessibleDispatch();
//   if (p) *ppdispParent = p;
//   return S_OK;
// OpenMFC declares no m_pParentRibbonBar member, so the S_FALSE branch is the only
// reachable one; the NULL store ahead of it is transcribed as-is.
// TODO(clean-room): transcribed partially — the parent ribbon bar is not
// modeled.
// Symbol: ?get_accParent@CMFCRibbonCategory@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonCategory__UEAAJPEAPEAUIDispatch___Z(
    CMFCRibbonCategory* pThis, IDispatch** ppdispParent)
{
    if (!pThis) return E_INVALIDARG;
    if (!ppdispParent) return E_INVALIDARG;
    *ppdispParent = nullptr;
    return S_FALSE;
}

// Symbol: ?GetTextTopLine@CMFCRibbonCategory@@QEBAHXZ
extern "C" int MS_ABI impl__GetTextTopLine_CMFCRibbonCategory__QEBAHXZ(
    const CMFCRibbonCategory* category)
{
    if (!category) return -1;
    const CSize size = category->GetImageSize(TRUE);
    return size.cx || size.cy ? size.cy + 5 : -1;
}

// Symbol: ?GetVisibleElements@CMFCRibbonCategory@@QEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonCategory* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) impl__GetVisibleElements_CMFCRibbonPanel__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(panel,arElements);
}

// CMFCRibbonCategory::HighlightPanel(CMFCRibbonPanel*, CPoint) — retail (RVA
// 0xef280) walks m_arPanels; for each panel whose m_bIsHighlighted (+0xa8) is
// set it calls the panel virtual at vtable+0x238 with FALSE (un-highlight)
// unless the panel is the requested one, remembers the last such panel as the
// result, and calls the same virtual with TRUE for the requested panel; it
// then calls UpdateWindow on the HWND (+0x40) of m_pParentMenuBar (+0x768) if
// that is non-NULL, otherwise of m_pParentRibbonBar (+0x760).  Panel highlight
// state, that flag and the parent window are not modeled.
// TODO(clean-room): transcribed partially — panel highlight state is not
// modeled.
// Symbol: ?HighlightPanel@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@PEAV2@VCPoint@@@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__HighlightPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEAV2_VCPoint___Z(
    CMFCRibbonCategory* pThis, CMFCRibbonPanel* /*pHighlighted*/, CPoint /*point*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}

// Symbol: ?HitTest@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@VCPoint@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(const CMFCRibbonCategory* pThis,CPoint point,int bCheckPanelCaption) {
    // Retail 0xee510, scroll hit-test 0xee570, panel selection 0xee640.
    using namespace openmfc::ribbon;POINT pt{point.x,point.y};
    for(auto* scroll:{pThis->m_ScrollLeft,pThis->m_ScrollRight}) if(::PtInRect(&Field<RECT>(scroll,0xc8),pt)) return reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(scroll));
    for(auto* panel:Array(pThis->m_arPanels)) if(::PtInRect(reinterpret_cast<const RECT*>(&panel->m_rect),pt)) return Call<CMFCRibbonBaseElement*>(panel,0x180,point,bCheckPanelCaption);
    return nullptr;
}

// CMFCRibbonCategory::HitTestEx(CPoint) const — retail (RVA 0xef1d0) calls
// GetPanelFromPoint(point) and returns -1 when it finds no panel, otherwise
// tail-calls the panel virtual at vtable+0x188.  GetPanelFromPoint above
// returns NULL because panel rects are not modeled, so -1 is the reachable
// answer.
// TODO(clean-room): transcribed partially — panel rects are not modeled.
// Symbol: ?HitTestEx@CMFCRibbonCategory@@QEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__HitTestEx_CMFCRibbonCategory__QEBAHVCPoint___Z(
    const CMFCRibbonCategory* pThis, CPoint /*point*/)
{
    if (!pThis) return -1;
    return -1;
}

// CMFCRibbonCategory::HitTestScrollButtons(CPoint) const — retail (RVA
// 0xef140) PtInRects the point against the rect at +0x330 and returns
// m_ScrollLeft (+0x268), then against the rect at +0x5a8 returning
// m_ScrollRight (+0x4e0), else NULL (each rect is that button's own
// CMFCRibbonBaseElement::m_rect, which sits 0xc8 into the element).  The
// embedded scroll buttons are not modeled.
// TODO(clean-room): transcribed partially — the category scroll buttons are
// not modeled.
// Symbol: ?HitTestScrollButtons@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTestScrollButtons_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    const CMFCRibbonCategory* pThis, CPoint /*point*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}

// CMFCRibbonCategory::IsWindows7Look() const — retail (RVA 0xf0960) returns
// 0 when m_pParentRibbonBar (+0x760) is NULL, otherwise the bar's m_bWindows7Look
// (+0x20c8; the name and offset are confirmed by the CMFCRibbonBar member
// block in include/openmfc/afxmfc.h, where it sits at byte 8392).
// OpenMFC declares no m_pParentRibbonBar member, so the NULL branch — return 0 — is
// the only reachable one.
// TODO(clean-room): transcribed partially — the parent ribbon bar is not
// modeled.
// Symbol: ?IsWindows7Look@CMFCRibbonCategory@@QEBAHXZ
extern "C" int MS_ABI impl__IsWindows7Look_CMFCRibbonCategory__QEBAHXZ(
    const CMFCRibbonCategory* pThis)
{
    if (!pThis) return 0;
    return 0;
}

// Symbol: ?NormalizeFloatingRect@CMFCRibbonCategory@@AEAAXPEAVCMFCRibbonBar@@AEAVCRect@@@Z
extern "C" void MS_ABI impl__NormalizeFloatingRect_CMFCRibbonCategory__AEAAXPEAVCMFCRibbonBar__AEAVCRect___Z(CMFCRibbonCategory*,CMFCRibbonBar* bar,CRect& rect) {
    // Retail 0xefcd0 clamps right and left against the bar monitor's work area.
    RECT window{},work{};::GetWindowRect(openmfc::ribbon::Field<HWND>(bar,0x40),&window);
    MONITORINFO info{};info.cbSize=sizeof(info);
    if(::GetMonitorInfoW(::MonitorFromPoint(POINT{window.left,window.top},MONITOR_DEFAULTTONEAREST),&info)) work=info.rcWork;
    else ::SystemParametersInfoW(SPI_GETWORKAREA,0,&work,0);
    rect.right=std::min(rect.right,int(work.right));rect.left=std::max(rect.left,int(work.left));
}

// CMFCRibbonCategory::NotifyControlCommand(BOOL, int, WPARAM, LPARAM) —
// retail (RVA 0xef540) walks m_arPanels calling each panel's virtual at
// vtable+0x208 with the same four arguments, returns TRUE at the first panel
// that handles it, and FALSE when the loop runs out (it touches nothing else).
// OpenMFC's CMFCRibbonPanel declares no such virtual, so there is nothing to
// dispatch to.
// TODO(clean-room): not transcribed — panel command routing is not modeled.
// Symbol: ?NotifyControlCommand@CMFCRibbonCategory@@UEAAHHH_K_J@Z
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCRibbonCategory__UEAAHHH_K_J_Z(
    CMFCRibbonCategory* pThis, int /*bAccelerator*/, int /*notifyCode*/,
    unsigned long long /*wParam*/, long long /*lParam*/)
{
    if (!pThis) return 0;
    return 0;
}

// Symbol: ?OnCancelMode@CMFCRibbonCategory@@UEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCRibbonCategory__UEAAXXZ(CMFCRibbonCategory* pThis)
{
    // Retail 0xee790.
    pThis->m_bMouseIsPressed=FALSE;
    for(auto panel:openmfc::ribbon::Array(pThis->m_arPanels)) impl__CancelMode_CMFCRibbonPanel__IEAAXXZ(panel);
}

// CMFCRibbonCategory::OnDraw(CDC*) — retail (RVA 0xee260) returns immediately
// when the category rect (+0xc0) is empty; otherwise it fetches the lazily
// created process-wide visual-manager singleton (RVA 0x97f4) and calls its
// virtual at vtable+0x438 with (pDC, this, rect) to paint the category, then
// goes on to draw the panels.  The rect, the panel geometry and the
// visual-manager hook are not modeled.
// TODO(clean-room): not transcribed — category geometry and visual-manager
// drawing are not modeled.
// Symbol: ?OnDraw@CMFCRibbonCategory@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonCategory__UEAAXPEAVCDC___Z(
    CMFCRibbonCategory* pThis, CDC* /*pDC*/)
{
    if (!pThis) return;
}

// Symbol: ?OnDrawImage@CMFCRibbonCategory@@UEAAHPEAVCDC@@VCRect@@PEAVCMFCRibbonBaseElement@@HHH@Z
extern "C" int MS_ABI impl__OnDrawImage_CMFCRibbonCategory__UEAAHPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__HHH_Z(
    CMFCRibbonCategory* category, CDC* dc, CRect bounds,
    CMFCRibbonBaseElement* element, BOOL large, int index, BOOL center)
{
    return category && category->CMFCRibbonCategory::OnDrawImage(dc, bounds, element, large, index, center);
}

// CMFCRibbonCategory::OnKey(UINT) — retail (RVA 0xf0c20) switches on nChar
// through the chained subs at 0x1800f0c4d-0x1800f0c70.  9 (VK_TAB) and
// 37/38/39/40 (VK_LEFT/UP/RIGHT/DOWN) go to 0x1800f0c76, which builds a local
// CArray, fills it with GetVisibleElements(...) (RVA 0xf0bb0) and walks it to
// move the keyboard focus.  13 (VK_RETURN) and 32 (VK_SPACE) go to
// 0x1800f0ccd, which does NOT move focus: it calls GetFocused() (RVA 0xf0b00)
// and, with a focused element, invokes that element's virtual at
// vtable+0x3c8.  Anything else falls straight through to the tail.
// Element focus is not modeled.
// TODO(clean-room): not transcribed — keyboard focus and key tips are not
// modeled.
// Symbol: ?OnKey@CMFCRibbonCategory@@UEAAHI@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonCategory__UEAAHI_Z(
    CMFCRibbonCategory* pThis, unsigned int /*nChar*/)
{
    if (!pThis) return 0;
    return 0;
}

// CMFCRibbonCategory::OnLButtonDown(CPoint) — retail (RVA 0xef3d0) first
// hit-tests the scroll buttons; on a hit it calls that button's virtual at
// vtable+0x2b0, re-runs the hit test and returns the button when it is still
// under the cursor (NULL when it is not).  Otherwise it forwards to
// GetPanelFromPoint(point) and,
// with a panel, sets the tracking flag at +0xa0 and calls the panel virtual
// at vtable+0x240.  Scroll buttons, panel rects and that flag are not
// modeled, so no element is ever pressed.
// TODO(clean-room): not transcribed — scroll buttons and panel rects are not
// modeled.
// Symbol: ?OnLButtonDown@CMFCRibbonCategory@@UEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__OnLButtonDown_CMFCRibbonCategory__UEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(
    CMFCRibbonCategory* pThis, CPoint /*point*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}

// CMFCRibbonCategory::OnLButtonUp(CPoint) — retail (RVA 0xef460) clears the
// two scroll-button pressed flags (+0x3a4, +0x61c), then, when
// GetPanelFromPoint(point) finds a panel, clears the tracking flag at +0xa0
// and calls the panel virtual at vtable+0x248.  Those flags and the panel
// rects are not modeled.
// TODO(clean-room): not transcribed — scroll-button/tracking state and panel
// rects are not modeled.
// Symbol: ?OnLButtonUp@CMFCRibbonCategory@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonCategory__UEAAXVCPoint___Z(
    CMFCRibbonCategory* pThis, CPoint /*point*/)
{
    if (!pThis) return;
}

// CMFCRibbonCategory::OnMouseMove(CPoint) — retail (RVA 0xef040) forwards the
// point to both embedded scroll buttons (+0x268 and +0x4e0) through their
// virtual at vtable+0x440, and when neither reports itself highlighted
// (vtable+0x1b0) calls HighlightPanel(GetPanelFromPoint(point), point).  The
// scroll buttons and the panel rects are not modeled, and HighlightPanel
// above is itself a no-op for the same reason.
// TODO(clean-room): not transcribed — scroll buttons and panel rects are not
// modeled.
// Symbol: ?OnMouseMove@CMFCRibbonCategory@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonCategory__UEAAXVCPoint___Z(
    CMFCRibbonCategory* pThis, CPoint /*point*/)
{
    if (!pThis) return;
}

// Symbol: ?OnRTLChanged@CMFCRibbonCategory@@UEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonCategory__UEAAXH_Z(CMFCRibbonCategory* pThis,int bIsRTL) {
    // Retail 0xef700.
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) openmfc::ribbon::Call<void>(panel,0x230,bIsRTL);
    for(auto* element:openmfc::ribbon::Array(pThis->m_arElements)) openmfc::ribbon_side::CallOnRTLChanged(element,bIsRTL);
    pThis->m_nLastCategoryWidth=-1;
}

// Symbol: ?OnScrollHorz@CMFCRibbonCategory@@UEAAHHH@Z
extern "C" int MS_ABI impl__OnScrollHorz_CMFCRibbonCategory__UEAAHHH_Z(CMFCRibbonCategory* pThis,int bScrollLeft,int nScrollOffset) {
    // Retail 0xef980.
    using namespace openmfc::ribbon;
    int previous=pThis->m_nScrollOffset,delta=nScrollOffset?nScrollOffset:50;
    pThis->m_nScrollOffset=std::min(std::max(0,previous+(bScrollLeft?-delta:delta)),pThis->m_nMinWidth-pThis->m_rect.Width());
    auto* bar=pThis->m_pParentRibbonBar;
    alignas(CClientDC) unsigned char storage[sizeof(CClientDC)];auto* dc=impl___0CClientDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CClientDC*>(storage),bar);
    auto* font=static_cast<CFont*>(impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(reinterpret_cast<HGDIOBJ>(::SendMessageW(bar->m_hWnd,WM_GETFONT,0,0))));
    auto* old=impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,font);
    Call<void>(pThis,0x1d8,dc);impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,old);
    impl__UpdateScrollButtons_CMFCRibbonCategory__IEAAXXZ(pThis);
    if(pThis->m_pParentMenuBar) ::RedrawWindow(pThis->m_pParentMenuBar->m_hWnd,nullptr,nullptr,0x105);
    else ::RedrawWindow(bar->m_hWnd,reinterpret_cast<const RECT*>(&pThis->m_rect),nullptr,0x105);
    impl___1CClientDC__UEAA_XZ(dc);return previous!=pThis->m_nScrollOffset;
}

// CMFCRibbonCategory::OnSetAccData(long) — retail (RVA 0xf0f20) first resets
// the CAccessibilityData block the base class embeds at +0x40 — Empty() on
// its six CStrings (+0x00..+0x28; the +0x00 string is emptied twice, seven
// calls in all) with role/state/hit and the rect/point zeroed — then treats
// lVal - 1 as a panel index:
// out of range returns FALSE, in range it returns the panel's virtual at
// vtable+0x168 called with (m_pParentRibbonBar, that data block).  Neither the
// embedded accessibility block, m_pParentRibbonBar nor the panel virtual is
// modeled, so only the out-of-range answer (FALSE) can be produced.
// TODO(clean-room): not transcribed — the embedded accessibility block and
// panel accessibility are not modeled.
// Symbol: ?OnSetAccData@CMFCRibbonCategory@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonCategory__UEAAHJ_Z(
    CMFCRibbonCategory* pThis, long /*lVal*/)
{
    if (!pThis) return 0;
    return 0;
}

// CMFCRibbonCategory::OnUpdateCmdUI(CMFCRibbonCmdUI*, CFrameWnd*, BOOL) —
// retail (RVA 0xef4c0) calls the panel virtual at vtable+0x200 with the same
// three arguments for every panel in m_arPanels, and does nothing else.
// OpenMFC's CMFCRibbonPanel declares no OnUpdateCmdUI and CMFCRibbonCmdUI is
// not declared at all, so there is nothing to dispatch to.
// TODO(clean-room): not transcribed — panel command-UI updating is not
// modeled.
// Symbol: ?OnUpdateCmdUI@CMFCRibbonCategory@@UEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonCategory__UEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonCategory* pThis, void* /*pCmdUI*/, CFrameWnd* /*pTarget*/,
    int /*bDisableIfNoHndler*/)
{
    if (!pThis) return;
}

// CMFCRibbonCategory::RecalcLayout(CDC*) — retail (RVA 0xee740) returns at
// once when the category rect (+0xc0) is empty; otherwise it calls
// CleanUpSizes() (RVA 0xeef40) when m_pParentMenuBar (+0x768) is
// non-NULL, then RecalcPanelWidths(pDC) (RVA 0xeee90), then returns
// immediately if there are no panels and otherwise runs the panel layout.
// Every input is an unmodeled member, and CleanUpSizes/RecalcPanelWidths are
// themselves no-ops here.
// TODO(clean-room): not transcribed — category geometry is not modeled.
// Symbol: ?RecalcLayout@CMFCRibbonCategory@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__RecalcLayout_CMFCRibbonCategory__UEAAXPEAVCDC___Z(
    CMFCRibbonCategory* pThis, CDC* /*pDC*/)
{
    if (!pThis) return;
}

// CMFCRibbonCategory::RecalcPanelWidths(CDC*) — retail (RVA 0xeee90) walks
// m_arPanels and, for each panel whose m_arWidths is empty (size at +0x6b8),
// calls GetMaxHeight(pDC) (RVA 0xee670) once — the result is memoized in a
// local across the whole loop — then calls the panel's virtual at
// vtable+0x1a0 with (pDC, that height) and writes -1 to the category's
// m_nLastCategoryWidth (+0xb0).  After the loop it writes -1 to m_nMinWidth
// (+0x770) unconditionally.  Panel width caches are not modeled.
// TODO(clean-room): not transcribed — panel width caches are not modeled.
// Symbol: ?RecalcPanelWidths@CMFCRibbonCategory@@IEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__RecalcPanelWidths_CMFCRibbonCategory__IEAAXPEAVCDC___Z(
    CMFCRibbonCategory* pThis, CDC* /*pDC*/)
{
    if (!pThis) return;
}

// CMFCRibbonCategory::RemovePanel(int, BOOL) — transcribed in full from
// retail RVA 0xee510:
//   if (nIndex < 0 || nIndex >= m_arPanels.GetSize()) return FALSE;
//   CMFCRibbonPanel* pPanel = m_arPanels[nIndex];
//   m_arPanels.RemoveAt(nIndex);                 (memmove + size--)
//   if (bDelete && pPanel != NULL) delete pPanel; (vtable slot 1, flag 1)
//   return TRUE;
// The panel list lives in the ribbon state side table here, so the same
// sequence runs against it.  Deviation forced by the port: the side table
// also tracks which panels the category owns, and the entry is dropped from
// that set either way — after RemovePanel the category no longer references
// the panel, so leaving it owned would make ~CMFCRibbonCategory free a panel
// this call either already destroyed or handed back to the caller.
// The destroy path mirrors ~CMFCRibbonCategory above: run the panel's
// exported destructor thunk, then release the storage.
// Symbol: ?RemovePanel@CMFCRibbonCategory@@QEAAHHH@Z
extern "C" int MS_ABI impl__RemovePanel_CMFCRibbonCategory__QEAAHHH_Z(
    CMFCRibbonCategory* pThis, int nIndex, int bDelete) {
    // Retail 0xed940.
    if(nIndex<0||nIndex>=pThis->m_arPanels.GetSize()) return FALSE;
    auto* panel=pThis->m_arPanels[nIndex];pThis->m_arPanels.RemoveAt(nIndex);
    if(bDelete&&panel) openmfc::ribbon::Call<void*>(panel,8,1u);
    return TRUE;
}

// Symbol: ?ReposPanels@CMFCRibbonCategory@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__ReposPanels_CMFCRibbonCategory__UEAAXPEAVCDC___Z(CMFCRibbonCategory* pThis,CDC* pDC) {
    // Retail 0xee0e0.
    using namespace openmfc::ribbon;
    int start=pThis->m_rect.left+4,x=start-pThis->m_nScrollOffset,top=pThis->m_rect.top+3,bottom=pThis->m_rect.bottom-4;
    int available=pThis->m_rect.right-4-start;
    for(auto* panel:Array(pThis->m_arPanels)) {
      if(available<=pThis->m_nMinWidth) {panel->m_bForceCollpapse=TRUE;panel->m_nCurrWidthIndex=int(panel->m_arWidths.GetSize())-1;}
      CRect bounds(x,top,x+panel->m_arWidths[panel->m_nCurrWidthIndex]+2*panel->m_nXMargin,bottom);
      Call<void>(panel,0x1e8,pDC,&bounds);x=panel->m_rect.right+2;
      if(bounds.right<=start+4||bounds.left>=pThis->m_rect.right-8) {bounds.SetRectEmpty();Call<void>(panel,0x1e8,pDC,&bounds);}
      if(available<=pThis->m_nMinWidth) panel->m_bForceCollpapse=TRUE;
      Call<void>(panel,0x210,pDC);
    }
}
// Symbol: ?ResetPanelsLayout@CMFCRibbonCategory@@IEAAXXZ
extern "C" void MS_ABI impl__ResetPanelsLayout_CMFCRibbonCategory__IEAAXXZ(
    CMFCRibbonCategory* pThis)
{
    // Retail 0xef910.
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) {
        panel->m_nCurrWidthIndex=0;panel->m_bTruncateCaption=FALSE;
    }
    pThis->m_nScrollOffset=0;
}

// CMFCRibbonCategory::SetACCData(CWnd*, CAccessibilityData&) — retail (RVA
// 0xf08a0), in order:
//   data.m_strAccName    = m_strName;      (+0xd0 -> data +0x00)
//   data.m_nAccRole      = 0x16;           (ROLE_SYSTEM_TOOLBAR, data +0x30)
//   data.m_strAccValue   = _T("Group");    (data +0x08)
//   data.m_rectAccLocation = m_rect;       (+0xc0 -> data +0x3c)
//   if (m_pParentRibbonBar && m_pParentRibbonBar->m_hWnd)
//       m_pParentRibbonBar->ClientToScreen(&data.m_rectAccLocation);
//   data.m_bAccState     = 0;              (data +0x34)
//   return TRUE;
// Symbol: ?SetACCData@CMFCRibbonCategory@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonCategory__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonCategory* pThis, CWnd* /*pParent*/, CAccessibilityData& data)
{
    if (!pThis) return 0;

    data.m_strAccName = pThis->GetName();
    data.m_nAccRole = 0x16;              // ROLE_SYSTEM_TOOLBAR
    data.m_strAccValue = L"Group";
    data.m_rectAccLocation = pThis->m_rect;
    if(pThis->m_pParentRibbonBar&&pThis->m_pParentRibbonBar->m_hWnd) {
        ::ClientToScreen(pThis->m_pParentRibbonBar->m_hWnd,reinterpret_cast<POINT*>(&data.m_rectAccLocation.left));
        ::ClientToScreen(pThis->m_pParentRibbonBar->m_hWnd,reinterpret_cast<POINT*>(&data.m_rectAccLocation.right));
    }
    data.m_bAccState = 0;
    return 1;
}

// Symbol: ?SetActive@CMFCRibbonCategory@@IEAAXH@Z
extern "C" void MS_ABI impl__SetActive_CMFCRibbonCategory__IEAAXH_Z(CMFCRibbonCategory* pThis,int bIsActive)
{
    // Retail 0xeea10.
    if(pThis->m_bIsActive==bIsActive) return;
    auto* bar=pThis->m_pParentRibbonBar;
    if(bar->m_dwHideFlags&1) { pThis->m_bIsActive=bIsActive;return; }
    auto* global=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if(!bar->m_bIsPrintPreview) impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(pThis,TRUE);
    else {
        if(!openmfc::ribbon::Field<int>(global,0)) impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(global);
        if(!impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(global)) impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(pThis,TRUE);
    }
    pThis->m_bIsActive=bIsActive;
    for(auto panel:openmfc::ribbon::Array(pThis->m_arPanels)) openmfc::ribbon::Call<void>(panel,0x218,bIsActive);
    pThis->m_ActiveTime=bIsActive?static_cast<long>(std::clock()):-1;
}
// Symbol: ?SetCollapseOrder@CMFCRibbonCategory@@QEAAXAEBV?$CArray@HH@@@Z
extern "C" void MS_ABI impl__SetCollapseOrder_CMFCRibbonCategory__QEAAXAEBV__CArray_HH___Z(
    CMFCRibbonCategory* pThis, const CArray<int, int>& arCollapseOrder)
{
    // Retail 0xef800.
    pThis->m_arCollapseOrder.RemoveAll();
    pThis->m_arCollapseOrder.Copy(arCollapseOrder);
}
// Symbol: ?SetKeys@CMFCRibbonCategory@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetKeys_CMFCRibbonCategory__QEAAXPEB_W_Z(
    CMFCRibbonCategory* pThis, const wchar_t* lpszKeys)
{
    // Retail 0xef5c0, embedded tab's SetKeys inline state.
    if(!lpszKeys) AfxThrowInvalidArgException();
    openmfc::ribbon::Field<CString>(pThis->m_Tab,0xa8)=lpszKeys;
    openmfc::ribbon::Field<CString>(pThis->m_Tab,0xb0).Empty();
}

// CMFCRibbonCategory::SetName(LPCTSTR) — the retail image on this host is
// the ANSI mfc140.dll, so what was disassembled is this export's char twin,
// ?SetName@CMFCRibbonCategory@@QEAAXPEBD@Z at RVA 0xf01c0 (the Unicode export
// carries no RVA here):
//   m_strName = lpszName ? lpszName : _T("");     (+0xd0)
//   CString strKeys;
//   for (int i = 0; i < m_strName.GetLength(); i++)
//       if (m_strName[i] == _T('&')) {
//           m_strName.Delete(i, 1);
//           if (i < m_strName.GetLength()) strKeys += m_strName[i];
//       }
//   m_Tab.SetKeys(strKeys);   // virtual at vtable+0x180 of the tab at +0xd8
// The name half is transcribed exactly, including the in-place '&' stripping.
// Deviation: the embedded tab element at +0xd8 has no clean-room member, so
// the collected key tips are computed and then dropped (SetKeys above is a
// no-op for the same reason).
// Symbol: ?SetName@CMFCRibbonCategory@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetName_CMFCRibbonCategory__QEAAXPEB_W_Z(
    CMFCRibbonCategory* pThis, const wchar_t* lpszName)
{
    if (!pThis) return;

    CString strName(lpszName ? lpszName : L"");
    CString strKeys;

    for (int i = 0; i < strName.GetLength(); i++) {
        if (strName.GetAt(i) == L'&') {
            strName.Delete(i, 1);
            if (i < strName.GetLength()) {
                const wchar_t szKey[2] = { strName.GetAt(i), L'\0' };
                strKeys += szKey;
            }
        }
    }

    openmfc::ribbon::Field<CString>(pThis->m_Tab,0xa8)=strKeys;
    openmfc::ribbon::Field<CString>(pThis->m_Tab,0xb0).Empty();
    pThis->m_strName=strName;
}
// Symbol: ?SetPanelsLayout@CMFCRibbonCategory@@IEAAHH@Z
extern "C" int MS_ABI impl__SetPanelsLayout_CMFCRibbonCategory__IEAAHH_Z(
    CMFCRibbonCategory* pThis, int nWidth)
{
    // Retail 0xef840.
    int total=0;
    for(auto* panel:openmfc::ribbon::Array(pThis->m_arPanels)) {
        const auto count=panel->m_arWidths.GetSize();
        panel->m_bForceCollpapse=(count>1&&panel->m_nCurrWidthIndex==count-1);
        total+=2+panel->m_arWidths.GetAt(panel->m_nCurrWidthIndex)+2*panel->m_nXMargin;
        if(total>nWidth) return FALSE;
    }
    return TRUE;
}

// Symbol: ?ShowElements@CMFCRibbonCategory@@IEAAXH@Z
extern "C" void MS_ABI impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(CMFCRibbonCategory* pThis,int bShow)
{
    // Retail 0xeeb10.
    pThis->m_pParentRibbonBar->m_dwHideFlags=!bShow;
    for(auto panel:openmfc::ribbon::Array(pThis->m_arPanels)) openmfc::ribbon::Call<void>(panel,0x218,bShow);
    auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis->m_pParentRibbonBar);
    openmfc::ribbon::Call<void>(frame,0x300,TRUE);
}

// Symbol: ?ShowFloating@CMFCRibbonCategory@@IEAAXVCRect@@@Z
extern "C" void MS_ABI impl__ShowFloating_CMFCRibbonCategory__IEAAXVCRect___Z(CMFCRibbonCategory* pThis,CRect rect) {
    // Retail 0xef260.
    using namespace openmfc::ribbon;
    auto* bar=pThis->m_pParentRibbonBar;if(!(Field<DWORD>(bar,0x478)&1)) return;
    BOOL rtl=(::GetWindowLongPtrW(Field<HWND>(bar,0x40),GWL_EXSTYLE)&WS_EX_LAYOUTRTL)!=0;
    auto* popup=static_cast<CMFCPopupMenu*>(::operator new(0x2f60));
    impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonCategory__VCSize___Z(popup,pThis,CSize(rect.Width(),rect.Height()));
    impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_Tab),popup);
    Call<BOOL>(popup,0x430,bar,rtl?rect.right:rect.left,rect.top,HMENU(nullptr),FALSE,FALSE);
}

// Symbol: ?UpdateScrollButtons@CMFCRibbonCategory@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateScrollButtons_CMFCRibbonCategory__IEAAXXZ(
    CMFCRibbonCategory* pThis) {
    // Retail 0xedf80.
    using namespace openmfc::ribbon;
    Field<void*>(pThis->m_ScrollLeft,0xf8)=Field<void*>(pThis->m_ScrollRight,0xf8)=pThis->m_pParentMenuBar;
    RECT previous=Field<RECT>(pThis->m_ScrollRight,0xc8),left{},right{};
    auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;if(!Field<int>(data,0)) impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data);
    int width=int(13*(Field<BOOL>(data,0x2c0)?Field<double>(data,0x2b8):1.));
    const auto& bounds=pThis->m_rect;
    if(pThis->m_nScrollOffset>0) left={bounds.left,bounds.top,bounds.left+width,bounds.bottom};
    if(bounds.Width()+pThis->m_nScrollOffset<pThis->m_nMinWidth) right={bounds.right-width,bounds.top,bounds.right,bounds.bottom};
    Field<RECT>(pThis->m_ScrollLeft,0xc8)=left;Field<RECT>(pThis->m_ScrollRight,0xc8)=right;
    if(::IsRectEmpty(&right)&&!::IsRectEmpty(&previous)) ::RedrawWindow(pThis->m_pParentRibbonBar->m_hWnd,&previous,nullptr,0x105);
}
