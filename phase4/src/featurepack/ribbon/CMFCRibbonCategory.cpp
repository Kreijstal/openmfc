#include <ctime>
extern "C" void* impl___0CMFCBaseAccessibleObject__QEAA_XZ(void*);
#include "detail/RibbonContainerSupport.h"

extern "C" CMFCRibbonBaseElement* impl__FindByData_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement___K_Z(const CMFCRibbonPanel*,unsigned long long);
extern "C" unsigned long impl__ExternalAddRef_CCmdTarget__QEAAKXZ(CCmdTarget*);
extern "C" IUnknown* impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(CCmdTarget*,const void*);
extern "C" void impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar*,int);
extern "C" CMFCRibbonBaseElement* impl__FindNextFocusedElement_CMFCRibbonBar__KAPEAVCMFCRibbonBaseElement__HAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___VCRect__PEAV2_HHAEAH_Z(int,const CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*>&,CRect,CMFCRibbonBaseElement*,int,int,int&);
extern "C" void impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd*,RECT*);
extern "C" void impl__ResetPanelsLayout_CMFCRibbonCategory__IEAAXXZ(CMFCRibbonCategory*);
extern "C" void impl__RecalcPanelWidths_CMFCRibbonCategory__IEAAXPEAVCDC___Z(CMFCRibbonCategory*,CDC*);
extern "C" int impl__SetPanelsLayout_CMFCRibbonCategory__IEAAHH_Z(CMFCRibbonCategory*,int);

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
// Symbol: ?EnsureVisible@CMFCRibbonCategory@@IEAAXPEAVCMFCRibbonButton@@@Z
extern "C" void MS_ABI impl__EnsureVisible_CMFCRibbonCategory__IEAAXPEAVCMFCRibbonButton___Z(CMFCRibbonCategory* pThis, CMFCRibbonButton* button)
{
    // Retail 0xefab0.
    using namespace openmfc::ribbon;
    if(pThis->m_rect.IsRectEmpty()) return;
    const auto bounds=Field<CRect>(button,0xc8);
    const int left=pThis->m_rect.left+4,right=pThis->m_rect.right-4;
    if(!bounds.IsRectEmpty()) {
        if(bounds.left<pThis->m_rect.left-2) Call<BOOL>(pThis,0x1d0,TRUE,left-bounds.left);
        else if(bounds.right>pThis->m_rect.right+2) Call<BOOL>(pThis,0x1d0,FALSE,bounds.right-right);
        return;
    }
    auto* panel=Call<CMFCRibbonPanel*>(button,0x270);
    if(!panel) return;
    int target=-1,first=-1,last=-1;
    for(int i=0;i<pThis->m_arPanels.GetSize();++i) {
        auto* current=pThis->m_arPanels[i];
        if(current==panel) target=i;
        if(!current->m_rect.IsRectEmpty()) {if(first<0) first=i;last=i;}
    }
    if(target<0||first<0||last<0) return;
    if(target<first) {
        do { if(!Call<BOOL>(pThis,0x1d0,TRUE,0)) break; }
        while(panel->m_rect.IsRectEmpty()||panel->m_rect.left<left);
    } else if(target>last) {
        do { if(!Call<BOOL>(pThis,0x1d0,FALSE,0)) break; }
        while(panel->m_rect.IsRectEmpty()||panel->m_rect.right>right);
    }
}
// Symbol: ?FindByData@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@_KH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement___KH_Z(const CMFCRibbonCategory* pThis, unsigned long long data, int visibleOnly)
{
    // Retail 0xeec70.
    for(INT_PTR i=0;i<pThis->m_arPanels.GetSize();++i)
        if(auto* found=impl__FindByData_CMFCRibbonPanel__QEBAPEAVCMFCRibbonBaseElement___K_Z(pThis->m_arPanels[i],data)) return found;
    if(!visibleOnly) for(auto* element:openmfc::ribbon::Array(pThis->m_arElements))
        if(element->m_dwData==data) return element;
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
// Symbol: ?GetMaxHeight@CMFCRibbonCategory@@QEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__GetMaxHeight_CMFCRibbonCategory__QEAAHPEAVCDC___Z(CMFCRibbonCategory* pThis, CDC* dc)
{
    // Retail 0xedaa0.
    int height=0;
    for(INT_PTR i=0;i<pThis->m_arPanels.GetSize();++i) {
        auto* panel=pThis->m_arPanels[i];
        if(height<=openmfc::ribbon::Call<int>(panel,0x1d0,dc)) height=openmfc::ribbon::Call<int>(panel,0x1d0,dc);
    }
    SIZE text{};
    ::GetTextExtentPoint32W(dc->m_hAttribDC,pThis->m_strName,pThis->m_strName.GetLength(),&text);
    return height+text.cy+7;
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
    images.Draw(dc,x,y,index,FALSE,disabled,FALSE,FALSE,FALSE,255);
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
// Symbol: ?accHitTest@CMFCRibbonCategory@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonCategory__UEAAJJJPEAUtagVARIANT___Z(CMFCRibbonCategory* pThis, long x, long y, VARIANT* child)
{
    // Retail 0xf0760.
    if(!child) return E_INVALIDARG;
    auto* bar=pThis->m_pParentRibbonBar;
    if(!bar||!bar->m_hWnd) return S_FALSE;
    child->vt=VT_I4;child->lVal=0;
    POINT point{x,y};::ScreenToClient(bar->m_hWnd,&point);
    static const IID dispatchID={0x00020400,0,0,{0xc0,0,0,0,0,0,0,0x46}};
    for(INT_PTR i=0;i<pThis->m_arPanels.GetSize();++i) {
        auto* panel=pThis->m_arPanels[i];
        if(!panel||!panel->m_rect.PtInRect(CPoint(point.x,point.y))) continue;
        impl__ExternalAddRef_CCmdTarget__QEAAKXZ(panel);
        auto* dispatch=impl__GetInterface_CCmdTarget__QEAAPEAUIUnknown__PEBX_Z(panel,&dispatchID);
        if(!dispatch) continue;
        using Fn=BOOL (*)(void*,CWnd*,CAccessibilityData&);
        openmfc::ribbon::Slot<Fn>(panel,0x168)(panel,bar,pThis->m_AccData);
        child->vt=VT_DISPATCH;child->pdispVal=reinterpret_cast<IDispatch*>(dispatch);
        return S_OK;
    }
    return S_FALSE;
}

// Symbol: ?accLocation@CMFCRibbonCategory@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonCategory__UEAAJPEAJ000UtagVARIANT___Z(CMFCRibbonCategory* pThis, long* left, long* top, long* width, long* height, VARIANT child)
{
    // Retail 0xf0520.
    if(!left||!top||!width||!height) return E_INVALIDARG;
    if(child.vt!=VT_I4||child.lVal<0) return S_OK;
    CRect rect;
    if(!child.lVal) {
        auto* bar=pThis->m_pParentRibbonBar;
        if(!bar||!bar->m_hWnd) return S_OK;
        rect=pThis->m_rect;impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(bar,reinterpret_cast<RECT*>(&rect));
    } else {
        openmfc::ribbon::Call<BOOL>(pThis,0x160,child.lVal);
        rect=pThis->m_AccData.m_rectAccLocation;
    }
    *left=rect.left;*top=rect.top;*width=rect.Width();*height=rect.Height();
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
// Symbol: ?HighlightPanel@CMFCRibbonCategory@@QEAAPEAVCMFCRibbonPanel@@PEAV2@VCPoint@@@Z
extern "C" CMFCRibbonPanel* MS_ABI impl__HighlightPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEAV2_VCPoint___Z(CMFCRibbonCategory* pThis, CMFCRibbonPanel* highlighted, CPoint point)
{
    // Retail 0xee6b0.
    CMFCRibbonPanel* previous=nullptr;
    for(INT_PTR i=0;i<pThis->m_arPanels.GetSize();++i) {
        auto* panel=pThis->m_arPanels[i];
        if(panel->m_bIsHighlighted) {
            if(panel!=highlighted) openmfc::ribbon::Call<void>(panel,0x238,FALSE,point);
            previous=panel;
        }
        if(panel==highlighted) openmfc::ribbon::Call<void>(panel,0x238,TRUE,point);
    }
    CWnd* window=pThis->m_pParentMenuBar?static_cast<CWnd*>(pThis->m_pParentMenuBar):pThis->m_pParentRibbonBar;
    ::UpdateWindow(window->m_hWnd);
    return previous;
}


// Symbol: ?HitTest@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@VCPoint@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(const CMFCRibbonCategory* pThis,CPoint point,int bCheckPanelCaption) {
    // Retail 0xee510, scroll hit-test 0xee570, panel selection 0xee640.
    using namespace openmfc::ribbon;POINT pt{point.x,point.y};
    for(auto* scroll:{pThis->m_ScrollLeft,pThis->m_ScrollRight}) if(::PtInRect(&Field<RECT>(scroll,0xc8),pt)) return reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(scroll));
    for(auto* panel:Array(pThis->m_arPanels)) if(::PtInRect(reinterpret_cast<const RECT*>(&panel->m_rect),pt)) return Call<CMFCRibbonBaseElement*>(panel,0x180,point,bCheckPanelCaption);
    return nullptr;
}
// Symbol: ?HitTestEx@CMFCRibbonCategory@@QEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__HitTestEx_CMFCRibbonCategory__QEBAHVCPoint___Z(const CMFCRibbonCategory* pThis, CPoint point)
{
    // Retail 0xee600.
    auto* panel=impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(pThis,point);
    return panel?openmfc::ribbon::Call<int>(panel,0x188,point):-1;
}
// Symbol: ?HitTestScrollButtons@CMFCRibbonCategory@@QEBAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTestScrollButtons_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(const CMFCRibbonCategory* pThis, CPoint point)
{
    // Retail 0xee570.
    for(auto* scroll:{pThis->m_ScrollLeft,pThis->m_ScrollRight})
        if(openmfc::ribbon::Field<CRect>(scroll,0xc8).PtInRect(point))
            return reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<unsigned char*>(scroll));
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
// Symbol: ?NotifyControlCommand@CMFCRibbonCategory@@UEAAHHH_K_J@Z
extern "C" int MS_ABI impl__NotifyControlCommand_CMFCRibbonCategory__UEAAHHH_K_J_Z(CMFCRibbonCategory* pThis, int accelerator, int code, unsigned long long wParam, long long lParam)
{
    // Retail 0xee970.
    for(INT_PTR i=0;i<pThis->m_arPanels.GetSize();++i)
        if(openmfc::ribbon::Call<BOOL>(pThis->m_arPanels[i],0x208,accelerator,code,wParam,lParam)) return TRUE;
    return FALSE;
}


// Symbol: ?OnCancelMode@CMFCRibbonCategory@@UEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCRibbonCategory__UEAAXXZ(CMFCRibbonCategory* pThis)
{
    // Retail 0xee790.
    pThis->m_bMouseIsPressed=FALSE;
    for(auto panel:openmfc::ribbon::Array(pThis->m_arPanels)) impl__CancelMode_CMFCRibbonPanel__IEAAXXZ(panel);
}
// Symbol: ?OnDraw@CMFCRibbonCategory@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonCategory__UEAAXPEAVCDC___Z(CMFCRibbonCategory* pThis, CDC* dc)
{
    // Retail 0xed690.
    using namespace openmfc::ribbon;
    if(pThis->m_rect.IsRectEmpty()) return;
    Call<void>(CMFCVisualManager::GetInstance(),0x438,dc,pThis,pThis->m_rect);
    const bool clip=!Field<CRect>(pThis->m_ScrollLeft,0xc8).IsRectEmpty()||!Field<CRect>(pThis->m_ScrollRight,0xc8).IsRectEmpty();
    // Retail unwind map 0x37e131 uses 0x2e5f0 to destroy the region even
    // when a panel or scroll-button drawing callback throws.
    struct RegionGuard {
        HRGN handle=nullptr;
        ~RegionGuard() { if(handle) ::DeleteObject(handle); }
    } region;
    if(clip) {
        CRect bounds=pThis->m_rect;bounds.left+=2;bounds.top+=3;bounds.right-=2;bounds.bottom-=4;
        region.handle=::CreateRectRgnIndirect(reinterpret_cast<RECT*>(&bounds));
        // CDC::SelectClipRgn (0x2a2e20) updates both output and attribute DCs.
        if(dc->m_hDC!=dc->m_hAttribDC) ::SelectClipRgn(dc->m_hDC,region.handle);
        if(dc->m_hAttribDC) ::SelectClipRgn(dc->m_hAttribDC,region.handle);
    }
    for(INT_PTR i=0;i<pThis->m_arPanels.GetSize();++i) Call<void>(pThis->m_arPanels[i],0x1e0,dc);
    if(clip) {
        if(dc->m_hDC!=dc->m_hAttribDC) ::SelectClipRgn(dc->m_hDC,nullptr);
        if(dc->m_hAttribDC) ::SelectClipRgn(dc->m_hAttribDC,nullptr);
    }
    Call<void>(pThis->m_ScrollLeft,0x308,dc);Call<void>(pThis->m_ScrollRight,0x308,dc);
}


// Symbol: ?OnDrawImage@CMFCRibbonCategory@@UEAAHPEAVCDC@@VCRect@@PEAVCMFCRibbonBaseElement@@HHH@Z
extern "C" int MS_ABI impl__OnDrawImage_CMFCRibbonCategory__UEAAHPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__HHH_Z(
    CMFCRibbonCategory* category, CDC* dc, CRect bounds,
    CMFCRibbonBaseElement* element, BOOL large, int index, BOOL center)
{
    return category && category->CMFCRibbonCategory::OnDrawImage(dc, bounds, element, large, index, center);
}
// Symbol: ?OnKey@CMFCRibbonCategory@@UEAAHI@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonCategory__UEAAHI_Z(CMFCRibbonCategory* pThis, unsigned key)
{
    // Retail 0xf0050.
    using namespace openmfc::ribbon;
    if(key==VK_RETURN||key==VK_SPACE) {
        auto* focused=impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pThis);
        if(!focused) return FALSE;
        Call<BOOL>(focused,0x3c8,FALSE);return TRUE;
    }
    if(key!=VK_TAB&&(key<VK_LEFT||key>VK_DOWN)) return FALSE;
    ElementArray visible;
    impl__GetVisibleElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis,visible);
    if(visible.IsEmpty()) return FALSE;
    auto* old=impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pThis);
    CMFCRibbonBaseElement* next=nullptr;
    if(!old) {
        for(auto* element:Array(visible)) if(Call<BOOL>(element,0x248)&&!Field<CRect>(element,0xc8).IsRectEmpty()) {next=element;break;}
    } else {
        int scroll=0;
        next=impl__FindNextFocusedElement_CMFCRibbonBar__KAPEAVCMFCRibbonBaseElement__HAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___VCRect__PEAV2_HHAEAH_Z(key,visible,pThis->m_rect,old,!Field<CRect>(pThis->m_ScrollLeft,0xc8).IsRectEmpty(),!Field<CRect>(pThis->m_ScrollRight,0xc8).IsRectEmpty(),scroll);
        if(scroll==-2) next=impl__GetFirstVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(pThis);
        else if(scroll==2) next=impl__GetLastVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(pThis);
        else if(scroll==-1||scroll==1) Call<BOOL>(pThis,0x1d0,BOOL(scroll<0),0);
    }
    if(next==old) return TRUE;
    if(!next) return FALSE;
    if(pThis->m_pParentRibbonBar) impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis->m_pParentRibbonBar,FALSE);
    if(old) {
        Field<BOOL>(old,0x13c)=Field<BOOL>(old,0x140)=FALSE;
        Call<void>(old,0x458,FALSE);Call<void>(old,0x380);
    }
    Field<BOOL>(next,0x140)=TRUE;Call<void>(next,0x458,TRUE);Call<void>(next,0x380);
    return TRUE;
}

// Symbol: ?OnLButtonDown@CMFCRibbonCategory@@UEAAPEAVCMFCRibbonBaseElement@@VCPoint@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__OnLButtonDown_CMFCRibbonCategory__UEAAPEAVCMFCRibbonBaseElement__VCPoint___Z(CMFCRibbonCategory* pThis, CPoint point)
{
    // Retail 0xee800.
    auto* scroll=impl__HitTestScrollButtons_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(pThis,point);
    if(scroll) {
        openmfc::ribbon::Call<BOOL>(scroll,0x2b0);
        return impl__HitTestScrollButtons_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint___Z(pThis,point)==scroll?scroll:nullptr;
    }
    auto* panel=impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(pThis,point);
    if(!panel) return nullptr;
    pThis->m_bMouseIsPressed=TRUE;
    return openmfc::ribbon::Call<CMFCRibbonBaseElement*>(panel,0x240,point);
}
// Symbol: ?OnLButtonUp@CMFCRibbonCategory@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonCategory__UEAAXVCPoint___Z(CMFCRibbonCategory* pThis, CPoint point)
{
    // Retail 0xee890.
    openmfc::ribbon::Field<BOOL>(pThis->m_ScrollLeft,0x13c)=FALSE;
    openmfc::ribbon::Field<BOOL>(pThis->m_ScrollRight,0x13c)=FALSE;
    if(auto* panel=impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(pThis,point)) {
        pThis->m_bMouseIsPressed=FALSE;
        openmfc::ribbon::Call<void>(panel,0x248,point);
    }
}
// Symbol: ?OnMouseMove@CMFCRibbonCategory@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonCategory__UEAAXVCPoint___Z(CMFCRibbonCategory* pThis, CPoint point)
{
    // Retail 0xee470.
    using namespace openmfc::ribbon;
    Call<void>(pThis->m_ScrollLeft,0x440,point);Call<void>(pThis->m_ScrollRight,0x440,point);
    if(!Call<BOOL>(pThis->m_ScrollLeft,0x1b0)&&!Call<BOOL>(pThis->m_ScrollRight,0x1b0))
        impl__HighlightPanel_CMFCRibbonCategory__QEAAPEAVCMFCRibbonPanel__PEAV2_VCPoint___Z(pThis,impl__GetPanelFromPoint_CMFCRibbonCategory__QEBAPEAVCMFCRibbonPanel__VCPoint___Z(pThis,point),point);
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
// Symbol: ?OnSetAccData@CMFCRibbonCategory@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonCategory__UEAAHJ_Z(CMFCRibbonCategory* pThis, long child)
{
    // Retail 0xf0350.
    auto& data=pThis->m_AccData;
    data.m_nAccRole=data.m_bAccState=data.m_nAccHit=0;
    data.m_rectAccLocation.SetRectEmpty();data.m_ptAccHit=CPoint(0,0);
    data.m_strAccName.Empty();data.m_strAccValue.Empty();data.m_strDescription.Empty();
    data.m_strAccKeys.Empty();data.m_strAccHelp.Empty();data.m_strAccName.Empty();data.m_strAccDefAction.Empty();
    if(child<=0||child-1>=pThis->m_arPanels.GetSize()) return FALSE;
    using Fn=BOOL (*)(void*,CWnd*,CAccessibilityData&);
    auto* panel=pThis->m_arPanels[child-1];
    return openmfc::ribbon::Slot<Fn>(panel,0x168)(panel,pThis->m_pParentRibbonBar,data);
}

// Symbol: ?OnUpdateCmdUI@CMFCRibbonCategory@@UEAAXPEAVCMFCRibbonCmdUI@@PEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonCategory__UEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(CMFCRibbonCategory* pThis, void* ui, CFrameWnd* target, int disable)
{
    // Retail 0xee8f0.
    for(INT_PTR i=0;i<pThis->m_arPanels.GetSize();++i)
        openmfc::ribbon::Call<void>(pThis->m_arPanels[i],0x200,ui,target,disable);
}
// Symbol: ?RecalcLayout@CMFCRibbonCategory@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__RecalcLayout_CMFCRibbonCategory__UEAAXPEAVCDC___Z(CMFCRibbonCategory* pThis, CDC* dc)
{
    // Retail 0xedb70.
    using namespace openmfc::ribbon;
    if(pThis->m_rect.IsRectEmpty()) return;
    if(pThis->m_pParentMenuBar) impl__CleanUpSizes_CMFCRibbonCategory__IEAAXXZ(pThis);
    impl__RecalcPanelWidths_CMFCRibbonCategory__IEAAXPEAVCDC___Z(pThis,dc);
    if(pThis->m_arPanels.IsEmpty()) return;
    BOOL repositioned=FALSE;
    const int hide=Field<int>(pThis->m_pParentRibbonBar,0x478)&3;
    if(pThis->m_nMinWidth<0) pThis->m_nMinWidth=impl__GetMinWidth_CMFCRibbonCategory__IEAAHPEAVCDC___Z(pThis,dc);
    if(hide&&!pThis->m_pParentMenuBar) {
        for(INT_PTR i=0;i<pThis->m_arPanels.GetSize();++i) {
            auto* panel=pThis->m_arPanels[i];CRect empty(0,0,0,0);
            using Repos=void (*)(void*,CDC*,const CRect&);
            Slot<Repos>(panel,0x1e8)(panel,dc,empty);Call<void>(panel,0x218,FALSE);
        }
        pThis->m_nLastCategoryWidth=pThis->m_nMinWidth=-1;
    } else if(pThis->m_nLastCategoryWidth!=pThis->m_rect.Width()||pThis->m_nLastCategoryOffsetY!=pThis->m_rect.top) {
        pThis->m_nLastCategoryWidth=pThis->m_rect.Width();pThis->m_nLastCategoryOffsetY=pThis->m_rect.top;
        impl__ResetPanelsLayout_CMFCRibbonCategory__IEAAXXZ(pThis);
        const int available=pThis->m_rect.Width()-8;
        if(available<=pThis->m_nMinWidth) {
            for(auto* panel:Array(pThis->m_arPanels)) {panel->m_bForceCollpapse=TRUE;panel->m_nCurrWidthIndex=int(panel->m_arWidths.GetSize())-1;}
        } else {
            bool fitted=false;
            if(!pThis->m_arCollapseOrder.IsEmpty()) {
                int i=0;
                while(!(fitted=impl__SetPanelsLayout_CMFCRibbonCategory__IEAAHH_Z(pThis,available)!=FALSE)) {
                    if(i==pThis->m_arCollapseOrder.GetSize()) break;
                    int index=pThis->m_arCollapseOrder[i];
                    if(index<0||index>=pThis->m_arPanels.GetSize()) break;
                    auto* panel=pThis->m_arPanels[index];
                    if(i<pThis->m_arCollapseOrder.GetSize()-1&&pThis->m_arCollapseOrder[i+1]==-1) {
                        panel->m_bForceCollpapse=TRUE;panel->m_nCurrWidthIndex=int(panel->m_arWidths.GetSize())-1;++i;
                    } else if(panel->m_nCurrWidthIndex<panel->m_arWidths.GetSize()-1) ++panel->m_nCurrWidthIndex;
                    if(++i>pThis->m_arCollapseOrder.GetSize()) break;
                }
                if(!fitted) impl__ResetPanelsLayout_CMFCRibbonCategory__IEAAXXZ(pThis);
            }
            while(!fitted&&!impl__SetPanelsLayout_CMFCRibbonCategory__IEAAHH_Z(pThis,available)) {
                int best=-1,remaining=1;
                for(int i=0;i<pThis->m_arPanels.GetSize();++i) {
                    auto* panel=pThis->m_arPanels[i];int count=int(panel->m_arWidths.GetSize())-panel->m_nCurrWidthIndex-1;
                    if(count>=remaining) {best=i;remaining=count;}
                }
                if(best<0) break;
                ++pThis->m_arPanels[best]->m_nCurrWidthIndex;
            }
        }
        Call<void>(pThis,0x1d8,dc);repositioned=TRUE;
    }
    impl__UpdateScrollButtons_CMFCRibbonCategory__IEAAXXZ(pThis);
    auto* bar=pThis->m_pParentRibbonBar;
    if(repositioned&&bar&&bar->m_hWnd&&(!Field<CRect>(pThis->m_ScrollLeft,0xc8).IsRectEmpty()||!Field<CRect>(pThis->m_ScrollRight,0xc8).IsRectEmpty()))
        ::RedrawWindow(bar->m_hWnd,reinterpret_cast<RECT*>(&pThis->m_rect),nullptr,0x105);
}

// Symbol: ?RecalcPanelWidths@CMFCRibbonCategory@@IEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__RecalcPanelWidths_CMFCRibbonCategory__IEAAXPEAVCDC___Z(CMFCRibbonCategory* pThis, CDC* dc)
{
    // Retail 0xee2c0.
    int height=-1;
    for(INT_PTR i=0;i<pThis->m_arPanels.GetSize();++i) {
        auto* panel=pThis->m_arPanels[i];
        if(!panel->m_arWidths.IsEmpty()) continue;
        if(height==-1) height=impl__GetMaxHeight_CMFCRibbonCategory__QEAAHPEAVCDC___Z(pThis,dc);
        openmfc::ribbon::Call<void>(panel,0x1a0,dc,height);
        pThis->m_nLastCategoryWidth=-1;
    }
    pThis->m_nMinWidth=-1;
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
