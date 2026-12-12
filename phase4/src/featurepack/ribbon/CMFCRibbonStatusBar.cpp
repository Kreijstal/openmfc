// CMFCRibbonStatusBar — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonContainerSupport.h"
extern "C" void impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar*);
extern "C" void impl__OnSize_CMFCRibbonBar__IEAAXIHH_Z(CMFCRibbonBar*,UINT,int,int);
extern "C" CClientDC* impl___0CClientDC__QEAA_PEAVCWnd___Z(CClientDC*,CWnd*);
extern "C" void impl___1CClientDC__UEAA_XZ(CClientDC*);
#include "detail/RibbonElementSideState.h"
#include "detail/CMFCRibbonCmdUISupport.h"
#include "detail/RibbonStatusPaneFields.h"

#include <list>
#include <mutex>
#include <unordered_map>
#include <vector>

// The status-bar member block follows the retail CMFCRibbonBar base. Collection
// algorithms below operate directly on its arrays and dynamic-element list.
namespace {

BOOL& ElementVisible(CMFCRibbonBaseElement* element) {
    // Compact elements are owned by the separate element groundwork family.
    if(openmfc::ribbon_side::IsOwnObject(element)) return element->m_bIsVisible;
    return openmfc::ribbon::Field<BOOL>(element,0x15c);
}
BOOL IsElementVisible(const CMFCRibbonStatusBar&, const CMFCRibbonBaseElement* element) {
    return ElementVisible(const_cast<CMFCRibbonBaseElement*>(element));
}

// Element m_rect (+0xc8): not modeled, see above.
RECT ElementRect(const CMFCRibbonBaseElement* element) {
    return openmfc::ribbon::Field<RECT>(element,0xc8);
}

// `delete pElement` through the virtual deleting destructor (vtable slot 1,
// flag 1) as retail does it.
void DeleteElement(CMFCRibbonBaseElement* pElem) { delete pElem; }

} // namespace

//=============================================================================
// Sibling thunks (each definition located before it was declared here)
//=============================================================================
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();                                    // detail/MfcExceptionsSupport.cpp
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);                                  // core/window/Thunks.cpp
extern "C" int MS_ABI impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(CWnd* pThis, CREATESTRUCTW& cs);   // core/window/CWnd.cpp
extern "C" unsigned long MS_ABI impl__GetStyle_CWnd__QEBAKXZ(const CWnd* pThis);                      // core/window/Thunks.cpp
extern "C" unsigned long MS_ABI impl__GetExStyle_CWnd__QEBAKXZ(const CWnd* pThis);                    // core/window/Thunks.cpp
extern "C" int MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd* pThis);                            // core/window/Thunks.cpp
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* pThis, RECT* lpRect);   // core/window/Thunks.cpp
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);     // core/window/Thunks.cpp
extern "C" CFrameWnd* MS_ABI impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(const CWnd* pWnd);   // featurepack/CMFC_misc_stubs.cpp
extern "C" void MS_ABI impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(
    CWnd* pThis, CCmdTarget* pTarget, int bDisableIfNoHndler);                                        // core/window/Thunks.cpp
extern "C" int MS_ABI impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z(
    CWnd* pThis, const wchar_t* lpszClassName, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const RECT& rect, CWnd* pParentWnd, unsigned int nID,
    CCreateContext* pContext);                                                                        // core/window/CWnd.cpp
extern "C" void MS_ABI impl__RegisterWindowClass_AFX_GLOBAL_DATA__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(
    CString* pRet, void* pThis, const wchar_t* lpszClassNamePrefix);                                 // core/runtime/AFX_GLOBAL_DATA.cpp
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void* pThis);                        // core/runtime/AFX_GLOBAL_DATA.cpp
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];                              // featurepack/CMFC_misc_stubs.cpp
extern "C" unsigned int impl__AFX_WM_CHANGEVISUALMANAGER__3IA;                                        // core/runtime/Globals.cpp
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);                                               // core/runtime/CObject.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ();           // core/frame/CFrameWndEx.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();        // core/frame/CMDIFrameWndEx.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonStatusBarPane__SAPEAUCRuntimeClass__XZ();   // featurepack/ribbon/RuntimeClasses.cpp
extern "C" int MS_ABI impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(CFrameWndEx* pThis, CBasePane* pControlBar, int bTail);       // core/frame/CFrameWndEx.cpp
extern "C" int MS_ABI impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(CMDIFrameWndEx* pThis, CBasePane* pControlBar, int bTail); // core/frame/CMDIFrameWndEx.cpp
extern "C" void MS_ABI impl__OnSize_CBasePane__IEAAXIHH_Z(CBasePane* pThis, unsigned int nType, int cx, int cy);   // featurepack/docking/CBasePane.cpp
extern "C" void MS_ABI impl__OnRTLChanged_CPane__MEAAXH_Z(CPane* pThis, int bIsRTL);                 // featurepack/docking/CPane.cpp
extern "C" int MS_ABI impl__LoadState_CBasePane__UEAAHPEB_WHI_Z(
    CBasePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);                 // featurepack/docking/CBasePane.cpp
extern "C" int MS_ABI impl__SaveState_CBasePane__UEAAHPEB_WHI_Z(
    CBasePane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);                 // featurepack/docking/CBasePane.cpp
extern "C" void MS_ABI impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(RECT* lpRect);       // featurepack/menu/CMFCPopupMenu.cpp
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* pRet, const wchar_t* lpszPostFix, const wchar_t* lpszProfileName);                      // featurepack/CMFC_misc_stubs.cpp
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void* pThis, int bAdmin, int bReadOnly);   // core/app/CSettingsStoreSP.cpp
extern "C" int MS_ABI impl__Open_CSettingsStore__UEAAHPEB_W_Z(void* pStore, const wchar_t* lpszPath);       // core/app/CSettingsStore.cpp
extern "C" int MS_ABI impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z(void* pStore, const wchar_t* lpszPath);  // core/app/CSettingsStore.cpp
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(void* pStore, const wchar_t* lpszValueName, CObject* pObj);   // core/app/CSettingsStore.cpp
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(void* pStore, const wchar_t* lpszValueName, CObject* pObj);    // core/app/CSettingsStore.cpp
extern "C" void* impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;                                    // core/runtime/StaticData.cpp
extern "C" unsigned long MS_ABI impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z(
    CMFCVisualManager* pThis, CMFCRibbonStatusBar* pStatusBar);                                       // featurepack/visualmanager/CMFCVisualManager.cpp
extern "C" unsigned long MS_ABI impl__SetTextColor_CDC__QEAAKK_Z(CDC* pThis, unsigned long clr);      // detail/GdicoreSupport.cpp
extern "C" int MS_ABI impl__SetBkMode_CDC__QEAAHH_Z(CDC* pThis, int nBkMode);                        // core/gdi/CDC.cpp
extern "C" int MS_ABI impl__DrawTextW_CDC__QEAAHPEB_WHPEAUTAGRECT__I_Z(
    CDC* pThis, const wchar_t* lpszString, int nCount, RECT* lpRect, unsigned int nFormat);           // detail/GdicoreSupport.cpp
extern "C" CPaintDC* MS_ABI impl___0CPaintDC__QEAA_PEAVCWnd___Z(CPaintDC* pThis, CWnd* pWnd);         // core/gdi
extern "C" void MS_ABI impl___1CPaintDC__UEAA_XZ(CPaintDC* pThis);                                    // core/gdi
extern "C" CFont* MS_ABI impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(CDC* pThis, CFont* pFont);   // core/gdi
extern "C" CGdiObject* MS_ABI impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(HGDIOBJ hObject);          // core/gdi/CGdiObject.cpp
extern "C" void* MS_ABI impl___0CMFCRibbonSeparator__QEAA_H_Z(void* pThis, int bIsHoriz);             // featurepack/ribbon/Thunks.cpp
class CMFCRibbonCmdUI;
extern "C" void* MS_ABI impl___0CMFCRibbonCmdUI__QEAA_XZ(void* pThis);                                 // featurepack/ribbon/CMFCRibbonCmdUI.cpp
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonBaseElement__UEAAPEAV1_XZ(
    CMFCRibbonBaseElement* pThis);                                                                    // featurepack/ribbon/CMFCRibbonBaseElement.cpp
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonBaseElement__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
    CMFCRibbonBaseElement* pThis, CMFCRibbonCmdUI* pCmdUI, CFrameWnd* pTarget, int bDisableIfNoHandler);   // featurepack/ribbon/CMFCRibbonBaseElement.cpp
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonStatusBarPane__MEAAXH_Z(
    CMFCRibbonStatusBarPane* pThis, BOOL bIsRTL);                                                     // featurepack/ribbon/CMFCRibbonStatusBarPane.cpp

// This file's own thunks that retail reaches through the CMFCRibbonStatusBar
// vtable (RecalcLayout = slot +0x430, OnDrawInformation = slot +0x6e8,
// CreateEx called directly by Create).  Called non-virtually here.
extern "C" void MS_ABI impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(CMFCRibbonStatusBar* pThis);
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonStatusBar__QEAAXXZ(CMFCRibbonStatusBar* pThis);
extern "C" void MS_ABI impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(CMFCRibbonStatusBar* pThis);
extern "C" int MS_ABI impl__CreateEx_CMFCRibbonStatusBar__QEAAHPEAVCWnd__KKI_Z(
    CMFCRibbonStatusBar* pThis, CWnd* pParentWnd, DWORD dwCtrlStyle, DWORD dwStyle, UINT nID);
extern "C" void MS_ABI impl__OnDrawInformation_CMFCRibbonStatusBar__MEAAXPEAVCDC__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect___Z(
    CMFCRibbonStatusBar* pThis, CDC* pDC, CString& strInfo, const CRect* pRectInfo);

namespace {
// afxGlobalData's lazy initialisation as retail inlines it (`cmpl $0,
// afxGlobalData; jne; call Initialize; movl $1, afxGlobalData`): the first int
// of the exported 720-byte blob is m_bInitialized (same idiom as CPane.cpp).
void EnsureGlobalDataInitialized() {
    int bInitialized = 0;
    std::memcpy(&bInitialized, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A, sizeof(bInitialized));
    if (bInitialized == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
        bInitialized = 1;
        std::memcpy(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A, &bInitialized, sizeof(bInitialized));
    }
}

// CMFCVisualManager::GetInstance() as this tree reads it: the exported
// m_pVisManager static (the C++ GetInstance is not an impl__ thunk; retail's
// inlined getter at 0x9774 would create the default manager when none exists).
CMFCVisualManager* VisualManager() {
    return static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
}

// The CSettingsStoreSP stack object (two pointer slots, the store owned in
// slot 0), as featurepack/toolbar/CMFCToolBar.cpp models it.
struct SettingsStoreSP {
    void* slots[2] = { nullptr, nullptr };
    void* Create(int bAdmin, int bReadOnly) {
        return impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(slots, bAdmin, bReadOnly);
    }
    ~SettingsStoreSP() { if (slots[0]) delete static_cast<CObject*>(slots[0]); }
};

// The registry section LoadState / SaveState share (retail 0x127040 /
// 0x126dc0): AFXGetRegPath(L"MFCRibbons" /*0x340ba0*/, lpszProfileName), then
// "%TsMFCRibbonBar-%d" (0x340bb8) or "%TsMFCRibbonBar-%d%x" (0x340be0).
CString StatusBarSection(CMFCRibbonStatusBar* pThis, const wchar_t* lpszProfileName, int& nIndex, UINT uiID) {
    CString strProfileName;
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        &strProfileName, L"MFCRibbons", lpszProfileName);
    if (nIndex == -1) nIndex = impl__GetDlgCtrlID_CWnd__QEBAHXZ(pThis);
    CString strSection;
    if (uiID == static_cast<UINT>(-1)) {
        strSection.Format(L"%sMFCRibbonBar-%d", strProfileName.GetString(), nIndex);
    } else {
        strSection.Format(L"%sMFCRibbonBar-%d%x", strProfileName.GetString(), nIndex, uiID);
    }
    return strSection;
}
} // namespace

extern void* const g_retailVft_CStringArray[];

CMFCRibbonStatusBar::CMFCRibbonStatusBar() {
    // Retail 0x124d00. The two label members have CStringArray's native
    // storage and table; the CArray view only supplies its storage algorithms.
    *reinterpret_cast<void* const**>(&m_arElementLabels)=g_retailVft_CStringArray;
    *reinterpret_cast<void* const**>(&m_arExElementLabels)=g_retailVft_CStringArray;
    m_cxSizeBox=0; m_cxFree=-1; m_bBottomFrame=FALSE;
    m_rectSizeBox.SetRectEmpty(); m_rectResizeBottom.SetRectEmpty(); m_rectInfo.SetRectEmpty();
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonStatusBar;
}
// Retail ~CMFCRibbonStatusBar (RVA 0x124f00, mfc140u) runs RemoveAll() and then
// destroys its native arrays and dynamic-element list.
CMFCRibbonStatusBar::~CMFCRibbonStatusBar() {
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonStatusBar;
    impl__RemoveAll_CMFCRibbonStatusBar__QEAAXXZ(this);

}

//=============================================================================
// Element collection
//=============================================================================

// CMFCRibbonStatusBar::AddDynamicElement(CMFCRibbonBaseElement*) -- retail RVA
// 0x125630 (mfc140u), transcribed:
//     pElement->SetParentRibbonBar(this);        // vtable +0x278 (0xe180: m_pRibbonBar +0xd8 = this)
//     pElement->m_bIsVisible = TRUE;             // +0x15c
//     m_arElements.Add(pElement);                // SetSize(n+1) + store
//     m_arElementLabels.Add(_T(""));             // SetAtGrow(n, L"")
//     m_lstDynElements.AddTail(pElement);        // tail call 0x7908
// No NULL check, no CleanUpCustomizeItems (unlike AddElement).
// Symbol: ?AddDynamicElement@CMFCRibbonStatusBar@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__AddDynamicElement_CMFCRibbonStatusBar__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonStatusBar* pThis, CMFCRibbonBaseElement* pElement) {
    if (!pThis) return;
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    openmfc::ribbon_side::CallSetParentRibbonBar(pElement,pThis);
    ElementVisible(pElement) = TRUE;
    openmfc::ribbon::Array(st.m_arElements).push_back(pElement);
    openmfc::ribbon::Array(st.m_arElementLabels).push_back(CString(L""));
    st.m_lstDynElements.AddTail(pElement);
}

// CMFCRibbonStatusBar::AddElement(CMFCRibbonBaseElement*, LPCTSTR, BOOL) --
// retail RVA 0x125440 (mfc140u), transcribed:
//     ENSURE(pElement != NULL && lpszLabel != NULL);   // else AfxThrowInvalidArgException (0x227720)
//     pElement->SetParentRibbonBar(this);              // vtable +0x278
//     pElement->m_bIsVisible = bIsVisible;             // +0x15c
//     m_arElements.Add(pElement);
//     m_arElementLabels.Add(lpszLabel);
//     CleanUpCustomizeItems();                         // tail call 0x126d40
// Symbol: ?AddElement@CMFCRibbonStatusBar@@QEAAXPEAVCMFCRibbonBaseElement@@PEB_WH@Z
extern "C" void MS_ABI impl__AddElement_CMFCRibbonStatusBar__QEAAXPEAVCMFCRibbonBaseElement__PEB_WH_Z(
    CMFCRibbonStatusBar* pThis, CMFCRibbonBaseElement* pElement,
    const wchar_t* pszLabel, BOOL bVisible) {
    if (!pThis) return;
    if (pElement == nullptr || pszLabel == nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    openmfc::ribbon_side::CallSetParentRibbonBar(pElement,pThis);
    ElementVisible(pElement) = bVisible;
    openmfc::ribbon::Array(st.m_arElements).push_back(pElement);
    openmfc::ribbon::Array(st.m_arElementLabels).push_back(CString(pszLabel));
    impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
}

// Retail mfc140u RVA 0x1254d0.
// Symbol: ?AddExtendedElement@CMFCRibbonStatusBar@@QEAAXPEAVCMFCRibbonBaseElement@@PEB_WH@Z
extern "C" void MS_ABI impl__AddExtendedElement_CMFCRibbonStatusBar__QEAAXPEAVCMFCRibbonBaseElement__PEB_WH_Z(
    CMFCRibbonStatusBar* pThis, CMFCRibbonBaseElement* pElement,
    const wchar_t* pszLabel, BOOL bVisible) {
    if (!pThis) return;
    if (pElement == nullptr || pszLabel == nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    openmfc::ribbon_side::CallSetParentRibbonBar(pElement,pThis);
    ElementVisible(pElement) = bVisible;
    if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pElement, impl__GetThisClass_CMFCRibbonStatusBarPane__SAPEAUCRuntimeClass__XZ())) {
        RibbonPane(pElement).m_bIsExtended = TRUE;
    }
    openmfc::ribbon::Array(st.m_arExElements).push_back(pElement);
    openmfc::ribbon::Array(st.m_arExElementLabels).push_back(CString(pszLabel));
    impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
}

// CMFCRibbonStatusBar::AddSeparator() -- retail RVA 0x125590 (mfc140u),
// transcribed:
//     CMFCRibbonSeparator* pSeparator = new CMFCRibbonSeparator(FALSE);   // operator new(0x188), ctor 0xf6b0
//     pSeparator->SetParentRibbonBar(this);                              // vtable +0x278
//     m_arElements.Add(pSeparator);
//     m_arElementLabels.Add(_T(""));
//     CleanUpCustomizeItems();
// The retail-sized block is constructed through the exported separator ctor
// thunk; the element visibility is left at its default, as retail leaves it.
// Symbol: ?AddSeparator@CMFCRibbonStatusBar@@QEAAXXZ
extern "C" void MS_ABI impl__AddSeparator_CMFCRibbonStatusBar__QEAAXXZ(
    CMFCRibbonStatusBar* pThis) {
    if (!pThis) return;
    void* pMem = ::operator new(0x188);
    auto* pSeparator=static_cast<CMFCRibbonBaseElement*>(pMem);
    openmfc::ribbon::ConstructEmbeddedElement(pSeparator,g_retailVft_CMFCRibbonSeparator,0x188,false);
    openmfc::ribbon::Field<BOOL>(pSeparator,0x180)=FALSE;
    openmfc::ribbon_side::CallSetParentRibbonBar(pSeparator,pThis);
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    openmfc::ribbon::Array(st.m_arElements).push_back(pSeparator);
    openmfc::ribbon::Array(st.m_arElementLabels).push_back(CString(L""));
    impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
}

// Retail RVA 0x125180 (mfc140u) performs window/DC-dependent fixed layout and
// reads the extended-element array. Neither the inherited retail layout nor
// the array representation is available in this class declaration.
// Symbol: ?CalcFixedLayout@CMFCRibbonStatusBar@@MEAA?AVCSize@@HH@Z
extern "C" CSize MS_ABI impl__CalcFixedLayout_CMFCRibbonStatusBar__MEAA_AVCSize__HH_Z(
    CMFCRibbonStatusBar* pThis, int bStretch, int bHorz) {
    return CSize(0, 0);
}

// CMFCRibbonStatusBar::CleanUpCustomizeItems() -- retail RVA 0x126d40
// (mfc140u), transcribed:
//     for (int i = 0; i < m_arCustomizeItems.GetSize(); i++)
//         delete m_arCustomizeItems[i];          // NULL-checked, vtable slot 1 with flag 1
//     m_arCustomizeItems.RemoveAll();            // SetSize(0)
// Symbol: ?CleanUpCustomizeItems@CMFCRibbonStatusBar@@IEAAXXZ
extern "C" void MS_ABI impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(
    CMFCRibbonStatusBar* pThis) {
    if (!pThis) return;
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    std::vector<CMFCRibbonBaseElement*> items;
    openmfc::ribbon::Array(st.m_arCustomizeItems).swap(items);
    for (CMFCRibbonBaseElement* pItem : items) {
        if (pItem != nullptr) DeleteElement(pItem);
    }
}

// CMFCRibbonStatusBar::Create(CWnd*, DWORD, UINT) -- retail RVA 0x124fe0
// (mfc140u): return CreateEx(pParentWnd, 0, dwStyle, nID);  (direct call 0x125000)
// Symbol: ?Create@CMFCRibbonStatusBar@@QEAAHPEAVCWnd@@KI@Z
extern "C" int MS_ABI impl__Create_CMFCRibbonStatusBar__QEAAHPEAVCWnd__KI_Z(
    CMFCRibbonStatusBar* pThis, CWnd* pParentWnd, DWORD dwStyle, UINT nID) {
    return impl__CreateEx_CMFCRibbonStatusBar__QEAAHPEAVCWnd__KKI_Z(pThis, pParentWnd, 0, dwStyle, nID);
}

// CMFCRibbonStatusBar::CreateEx(CWnd*, DWORD, DWORD, UINT) -- retail RVA
// 0x125000 (mfc140u), transcribed:
//     SetPaneStyle(dwStyle & CBRS_ALL);            // vtable +0x3d0 -> 0x8810:
//                                                  //   m_dwStyle = (m_dwStyle & 0xffff0fff) | arg
//     CRect rect; rect.SetRectEmpty();
//     m_dwControlBarStyle = 0;                     // +0x108 (dwCtrlStyle is not used)
//     if (pParentWnd->GetStyle() & WS_THICKFRAME) dwStyle |= SBARS_SIZEGRIP;   // bit 18 -> bit 8
//     afxGlobalData init; CString strClassName =
//         afxGlobalData.RegisterWindowClass(_T("Afx:RibbonStatusBar"));        // 0x341c20
//     dwStyle |= WS_CLIPSIBLINGS;
//     if (!CWnd::Create(strClassName, NULL, dwStyle, rect, pParentWnd, nID, NULL)) return FALSE;
//     if (pParentWnd->IsKindOf(RUNTIME_CLASS(CFrameWndEx)))
//         ((CFrameWndEx*)pParentWnd)->AddPane(this, TRUE);      // 0x67d00
//     else if (pParentWnd->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
//         ((CMDIFrameWndEx*)pParentWnd)->AddPane(this, TRUE);   // 0x890e0
//     return TRUE;
// The SetPaneStyle slot body is applied inline to CBasePane::m_dwStyle.
// Symbol: ?CreateEx@CMFCRibbonStatusBar@@QEAAHPEAVCWnd@@KKI@Z
extern "C" int MS_ABI impl__CreateEx_CMFCRibbonStatusBar__QEAAHPEAVCWnd__KKI_Z(
    CMFCRibbonStatusBar* pThis, CWnd* pParentWnd, DWORD /*dwCtrlStyle*/,
    DWORD dwStyle, UINT nID) {
    if (!pThis || !pParentWnd) return FALSE;
    pThis->m_dwStyle = (pThis->m_dwStyle & 0xffff0fffu) | (dwStyle & 0x40ffffu);
    RECT rect;
    ::SetRectEmpty(&rect);
    pThis->m_dwControlBarStyle = 0;
    if (impl__GetStyle_CWnd__QEBAKXZ(pParentWnd) & WS_THICKFRAME) {
        dwStyle |= 0x0100;   // SBARS_SIZEGRIP
    }
    EnsureGlobalDataInitialized();
    CString strClassName;
    impl__RegisterWindowClass_AFX_GLOBAL_DATA__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(
        &strClassName, impl__afxGlobalData__3UAFX_GLOBAL_DATA__A, L"Afx:RibbonStatusBar");
    dwStyle |= WS_CLIPSIBLINGS;
    if (!impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z(
            pThis, strClassName.GetString(), nullptr, dwStyle, rect, pParentWnd, nID, nullptr)) {
        return FALSE;
    }
    if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pParentWnd, impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(
            reinterpret_cast<CFrameWndEx*>(pParentWnd), pThis, TRUE);
    } else if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                   pParentWnd, impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(
            reinterpret_cast<CMDIFrameWndEx*>(pParentWnd), pThis, TRUE);
    }
    return TRUE;
}

// CMFCRibbonStatusBar::FindElement(UINT) -- retail RVA 0x125a30 (mfc140u):
//     for (i < m_arElements.GetSize())   if (m_arElements[i]->m_nID == uiID) return m_arElements[i];
//     for (i < m_arExElements.GetSize()) if (m_arExElements[i]->m_nID == uiID) return m_arExElements[i];
//     return NULL;
// (no NULL check on the stored elements; m_nID +0x118 is read through GetID()).
// Symbol: ?FindElement@CMFCRibbonStatusBar@@QEAAPEAVCMFCRibbonBaseElement@@I@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindElement_CMFCRibbonStatusBar__QEAAPEAVCMFCRibbonBaseElement__I_Z(
    CMFCRibbonStatusBar* pThis, UINT uiID) {
    if (!pThis) return nullptr;
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arElements)) if (p->GetID() == uiID) return p;
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arExElements)) if (p->GetID() == uiID) return p;
    return nullptr;
}

// ?get_accChildCount@CMFCRibbonStatusBar@@MEAAJPEAJ@Z is identical-code-folded
// with CBasePane's / CMFCBaseAccessibleObject's (RVA 0xcf50, mfc140u):
//     if (pcountChildren == NULL) return E_INVALIDARG; *pcountChildren = 0; return S_OK;
// Symbol: ?get_accChildCount@CMFCRibbonStatusBar@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonStatusBar__MEAAJPEAJ_Z(
    CMFCRibbonStatusBar* /*pThis*/, long* pcountChildren) {
    if (pcountChildren == nullptr) return E_INVALIDARG;
    *pcountChildren = 0;
    return S_OK;
}

// CMFCRibbonStatusBar::GetCount() const -- retail RVA 0x125990:
//     return (int)m_arElements.GetSize();      // mov 0x2178(%rcx),%eax
// Symbol: ?GetCount@CMFCRibbonStatusBar@@QEBAHXZ
extern "C" int MS_ABI impl__GetCount_CMFCRibbonStatusBar__QEBAHXZ(
    const CMFCRibbonStatusBar* pThis) {
    if (!pThis) return 0;
    return static_cast<int>(openmfc::ribbon::Array(const_cast<CMFCRibbonStatusBar*>(pThis)->m_arElements).size());
}

// CMFCRibbonStatusBar::GetDroppedDown() -- retail RVA 0x1267c0 (mfc140u):
//     for each element of m_arElements, then of m_arExElements:
//         if (pElem->GetDroppedDown() != NULL) return pElem;   // vtable +0x398; the element, not the result
//     return NULL;
// Symbol: ?GetDroppedDown@CMFCRibbonStatusBar@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonStatusBar__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonStatusBar* pThis) {
    if (!pThis) return nullptr;
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arElements))
        if (openmfc::ribbon_side::CallGetDroppedDown(p) != nullptr) return p;
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arExElements))
        if (openmfc::ribbon_side::CallGetDroppedDown(p) != nullptr) return p;
    return nullptr;
}

// CMFCRibbonStatusBar::GetElement(int) -- retail RVA 0x1259b0 (mfc140u):
//     if (nIndex < 0 || nIndex >= m_arElements.GetSize()) return NULL;
//     return m_arElements[nIndex];
// Symbol: ?GetElement@CMFCRibbonStatusBar@@QEAAPEAVCMFCRibbonBaseElement@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetElement_CMFCRibbonStatusBar__QEAAPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonStatusBar* pThis, int nIndex) {
    if (!pThis) return nullptr;
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    if (nIndex < 0 || nIndex >= static_cast<int>(openmfc::ribbon::Array(st.m_arElements).size())) return nullptr;
    return openmfc::ribbon::Array(st.m_arElements)[static_cast<size_t>(nIndex)];
}

// CMFCRibbonStatusBar::GetExCount() const -- retail RVA 0x1259a0:
//     return (int)m_arExElements.GetSize();    // mov 0x21a0(%rcx),%eax
// Symbol: ?GetExCount@CMFCRibbonStatusBar@@QEBAHXZ
extern "C" int MS_ABI impl__GetExCount_CMFCRibbonStatusBar__QEBAHXZ(
    const CMFCRibbonStatusBar* pThis) {
    if (!pThis) return 0;
    return static_cast<int>(openmfc::ribbon::Array(const_cast<CMFCRibbonStatusBar*>(pThis)->m_arExElements).size());
}

// CMFCRibbonStatusBar::GetExElement(int) -- retail RVA 0x1259f0 (mfc140u):
//     if (nIndex < 0 || nIndex >= m_arExElements.GetSize()) return NULL;
//     return m_arExElements[nIndex];
// Symbol: ?GetExElement@CMFCRibbonStatusBar@@QEAAPEAVCMFCRibbonBaseElement@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetExElement_CMFCRibbonStatusBar__QEAAPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonStatusBar* pThis, int nIndex) {
    if (!pThis) return nullptr;
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    if (nIndex < 0 || nIndex >= static_cast<int>(openmfc::ribbon::Array(st.m_arExElements).size())) return nullptr;
    return openmfc::ribbon::Array(st.m_arExElements)[static_cast<size_t>(nIndex)];
}

// CMFCRibbonStatusBar::GetExtendedArea(CRect&) const -- retail RVA 0x125ad0
// (mfc140u), transcribed:
//     for (int i = 0; i < m_arExElements.GetSize(); i++) {
//         CRect rectElem = m_arExElements[i]->GetRect();     // +0xc8
//         if (!rectElem.IsRectEmpty()) {
//             CRect rectClient; ::GetClientRect(m_hWnd, rectClient);
//             rect = rectClient; rect.left = rectElem.left - 5;
//             return TRUE;
//         }
//     }
//     return FALSE;
// Element rectangles are not modeled (always empty), see the file header.
// Symbol: ?GetExtendedArea@CMFCRibbonStatusBar@@UEBAHAEAVCRect@@@Z
extern "C" int MS_ABI impl__GetExtendedArea_CMFCRibbonStatusBar__UEBAHAEAVCRect___Z(
    const CMFCRibbonStatusBar* pThis, CRect& rect) {
    if (!pThis) return FALSE;
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arExElements)) {
        const RECT rectElem = ElementRect(p);
        if (!::IsRectEmpty(&rectElem)) {
            RECT rectClient = {0, 0, 0, 0};
            ::GetClientRect(pThis->m_hWnd, &rectClient);
            rect = rectClient;
            rect.left = rectElem.left - 5;
            return TRUE;
        }
    }
    return FALSE;
}

// CMFCRibbonStatusBar::HitTest(CPoint, BOOL, BOOL) -- retail RVA 0x126560
// (mfc140u), transcribed:
//     for each element of m_arElements, then of m_arExElements:
//         if (pElem->GetRect().PtInRect(point)) return pElem->HitTest(point);   // +0xc8, vtable +0x268
//     return NULL;
// The base slot +0x268 is `return this` (0x10130).  Element rectangles are not
// modeled (always empty), so no element is hit.
// CPoint is the 8-byte by-value argument in the MS ABI.
// Symbol: ?HitTest@CMFCRibbonStatusBar@@MEAAPEAVCMFCRibbonBaseElement@@VCPoint@@HH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonStatusBar__MEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(
    CMFCRibbonStatusBar* pThis, long long point, BOOL /*bCheckActiveCategory*/,
    BOOL /*bCheckPanelCaption*/) {
    if (!pThis) return nullptr;
    const POINT pt = { static_cast<LONG>(static_cast<int>(point & 0xffffffff)),
                       static_cast<LONG>(static_cast<int>(point >> 32)) };
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arElements)) {
        const RECT rectElem = ElementRect(p);
        if (::PtInRect(&rectElem, pt)) return openmfc::ribbon::IsCompactElement(p)?p:openmfc::ribbon::Call<CMFCRibbonBaseElement*>(p,0x268,point);
    }
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arExElements)) {
        const RECT rectElem = ElementRect(p);
        if (::PtInRect(&rectElem, pt)) return openmfc::ribbon::IsCompactElement(p)?p:openmfc::ribbon::Call<CMFCRibbonBaseElement*>(p,0x268,point);
    }
    return nullptr;
}

// CMFCRibbonStatusBar::IsExtendedElement(CMFCRibbonBaseElement*) const --
// retail RVA 0x1273a0 (mfc140u): TRUE when the pointer is one of
// m_arExElements, else FALSE.
// Symbol: ?IsExtendedElement@CMFCRibbonStatusBar@@QEBAHPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__IsExtendedElement_CMFCRibbonStatusBar__QEBAHPEAVCMFCRibbonBaseElement___Z(
    const CMFCRibbonStatusBar* pThis, CMFCRibbonBaseElement* pElement) {
    if (!pThis) return FALSE;
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(const_cast<CMFCRibbonStatusBar*>(pThis)->m_arExElements)) if (p == pElement) return TRUE;
    return FALSE;
}

// CMFCRibbonStatusBar::LoadState(LPCTSTR, int, UINT) -- retail RVA 0x127040
// (mfc140u), transcribed:
//     CString strSection = <StatusBarSection above>;
//     CSettingsStoreSP regSP; CSettingsStore& reg = regSP.Create(FALSE, TRUE);
//     if (!reg.Open(strSection)) return FALSE;                     // vtable +0x30
//     CList<UINT, UINT> lstInvisiblePanes;
//     reg.Read(_T("MFCStatusBarPanes"), lstInvisiblePanes);        // 0x341c48, vtable +0x90 (CObject&), result unused
//     for each element of m_arElements, then of m_arExElements:
//         if (lstInvisiblePanes.Find(pElem->m_nID) != NULL) pElem->m_bIsVisible = FALSE;
//     RecalcLayout();                                              // vtable +0x430
//     return CPane::LoadState(lpszProfileName, nIndex, uiID);      // 0xa1ca0
// Deviation: the base call is CBasePane::LoadState -- the clean-room class
// derives from CBasePane, and the CPane thunk addresses CPane members
// (m_recentDockInfo, +0x2b8...) beyond this object.
// Symbol: ?LoadState@CMFCRibbonStatusBar@@MEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CMFCRibbonStatusBar__MEAAHPEB_WHI_Z(
    CMFCRibbonStatusBar* pThis, const wchar_t* pszProfileName, int nIndex,
    UINT uiID) {
    if (!pThis) return FALSE;
    const CString strSection = StatusBarSection(pThis, pszProfileName, nIndex, uiID);
    SettingsStoreSP regSP;
    void* pReg = regSP.Create(FALSE, TRUE);
    if (pReg == nullptr || !impl__Open_CSettingsStore__UEAAHPEB_W_Z(pReg, strSection.GetString())) {
        return FALSE;
    }
    CList<UINT, UINT> lstInvisiblePanes;
    impl__Read_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(pReg, L"MFCStatusBarPanes", &lstInvisiblePanes);
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arElements))
        if (lstInvisiblePanes.Find(p->GetID()) != nullptr) ElementVisible(p) = FALSE;
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arExElements))
        if (lstInvisiblePanes.Find(p->GetID()) != nullptr) ElementVisible(p) = FALSE;
    openmfc::ribbon::Slot<decltype(&impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ)>(pThis,0x430)(pThis);
    return impl__LoadState_CBasePane__UEAAHPEB_WHI_Z(pThis, pszProfileName, nIndex, uiID);
}

// CMFCRibbonStatusBar::OnDrawInformation(CDC*, CString&, CRect) -- retail
// RVA 0x127510 (mfc140u), transcribed:
//     rectInfo.DeflateRect(2, 0);                                   // InflateRect(&rect, -2, 0)
//     COLORREF clrTextOld = pDC->SetTextColor(
//         CMFCVisualManager::GetInstance()->GetRibbonStatusBarTextColor(this));   // VM +0x590, CDC +0x70
//     pDC->DrawText(strInfo, strInfo.GetLength(), rectInfo,
//                   DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS | DT_NOPREFIX);   // 0x8824, CDC +0xe0
//     pDC->SetTextColor(clrTextOld);
// The visual-manager call is the base thunk (the slot is folded with
// GetAutoHideButtonTextColor at 0x18ae00); a NULL manager leaves the colour
// unchanged.  The CRect by-value argument is a pointer to a caller copy.
// Symbol: ?OnDrawInformation@CMFCRibbonStatusBar@@MEAAXPEAVCDC@@AEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawInformation_CMFCRibbonStatusBar__MEAAXPEAVCDC__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect___Z(
    CMFCRibbonStatusBar* pThis, CDC* pDC, CString& strInfo, const CRect* pRectInfo) {
    if (!pThis || !pDC || !pRectInfo) return;
    RECT rectInfo = { pRectInfo->left, pRectInfo->top, pRectInfo->right, pRectInfo->bottom };
    ::InflateRect(&rectInfo, -2, 0);
    CMFCVisualManager* pVM = VisualManager();
    const unsigned long clrText = pVM != nullptr
        ? impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z(pVM, pThis)
        : ::GetTextColor(pDC->m_hDC);
    const unsigned long clrTextOld = impl__SetTextColor_CDC__QEAAKK_Z(pDC, clrText);
    impl__DrawTextW_CDC__QEAAHPEB_WHPEAUTAGRECT__I_Z(
        pDC, strInfo.GetString(), strInfo.GetLength(), &rectInfo, 0x8824);
    impl__SetTextColor_CDC__QEAAKK_Z(pDC, clrTextOld);
}

// CMFCRibbonStatusBar::OnNcHitTest(CPoint) -- retail RVA 0x125bf0 (mfc140u),
// transcribed:
//     BOOL bRTL = GetExStyle() & WS_EX_LAYOUTRTL;
//     if (!m_rectSizeBox.IsRectEmpty()) {
//         CRect rect = m_rectSizeBox; ClientToScreen(&rect);
//         if (rect.PtInRect(point)) { OnCancelMode(); return bRTL ? HTBOTTOMLEFT : HTBOTTOMRIGHT; }
//         rect = m_rectResizeBottom; ClientToScreen(&rect);
//         if (rect.PtInRect(point)) { OnCancelMode(); return HTBOTTOM; }
//     }
//     return CWnd::Default();                                        // 0x28ac80
// OnCancelMode is CMFCRibbonBar::OnCancelMode (0xdc300), which resets
// CMFCRibbonBar tracking members before returning a resize hit.
// CPoint is the 8-byte by-value argument in the MS ABI.
// Symbol: ?OnNcHitTest@CMFCRibbonStatusBar@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMFCRibbonStatusBar__IEAA_JVCPoint___Z(
    CMFCRibbonStatusBar* pThis, long long point) {
    if (!pThis) return 0;
    const POINT pt = { static_cast<LONG>(static_cast<int>(point & 0xffffffff)),
                       static_cast<LONG>(static_cast<int>(point >> 32)) };
    const unsigned long dwExStyle = impl__GetExStyle_CWnd__QEBAKXZ(pThis);
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    if (!::IsRectEmpty(reinterpret_cast<RECT*>(&st.m_rectSizeBox))) {
        RECT rect = *reinterpret_cast<RECT*>(&st.m_rectSizeBox);
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis, &rect);
        if (::PtInRect(&rect, pt)) {
            impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(pThis);
            return (dwExStyle & WS_EX_LAYOUTRTL) ? HTBOTTOMLEFT : HTBOTTOMRIGHT;
        }
        rect = *reinterpret_cast<RECT*>(&st.m_rectResizeBottom);
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis, &rect);
        if (::PtInRect(&rect, pt)) {
            impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(pThis);
            return HTBOTTOM;
        }
    }
    return impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnPaint@CMFCRibbonStatusBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonStatusBar__IEAAXXZ(
    CMFCRibbonStatusBar* pThis) {
    if (!pThis) return;
    alignas(void*) unsigned char dcStorage[sizeof(CPaintDC)] = {};
    CPaintDC* pPaintDC = impl___0CPaintDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CPaintDC*>(dcStorage), pThis);
    CDC* pDC = pPaintDC;

    RECT rectClip = {0, 0, 0, 0};
    ::GetClipBox(pDC->m_hDC, &rectClip);
    HRGN hRgnClip = nullptr;
    if (!::IsRectEmpty(&rectClip)) {
        hRgnClip = ::CreateRectRgnIndirect(&rectClip);
        ::SelectClipRgn(pDC->m_hDC, hRgnClip);
    }
    impl__SetBkMode_CDC__QEAAHH_Z(pDC, TRANSPARENT);

    RECT rectClient = {0, 0, 0, 0};
    ::GetClientRect(pThis->m_hWnd, &rectClient);
    CMFCVisualManager* pVM = VisualManager();
    // Retail 0x12636f: let the ribbon's background override run.
    openmfc::ribbon::Call<void>(pThis,0x6c0,pDC,CRect(rectClient));

    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    if (!::IsRectEmpty(reinterpret_cast<RECT*>(&st.m_rectSizeBox))) {
        RECT rectSizeBox = *reinterpret_cast<RECT*>(&st.m_rectSizeBox);
        if (st.m_bBottomFrame) ::OffsetRect(&rectSizeBox, -2, -2);
        if (pVM != nullptr) pVM->OnDrawStatusBarSizeBox(pDC, nullptr, CRect(rectSizeBox));
    }

    HGDIOBJ hFont = reinterpret_cast<HGDIOBJ>(::SendMessageW(pThis->m_hWnd, WM_GETFONT, 0, 0));
    CFont* pOldFont = impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(
        pDC, static_cast<CFont*>(impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(hFont)));
    if (pOldFont == nullptr) {
        if (hRgnClip) ::DeleteObject(hRgnClip);
        impl___1CPaintDC__UEAA_XZ(pPaintDC);
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }

    if (!st.m_strInfo.IsEmpty()) {
        const CRect rectInfo(st.m_rectInfo);
        openmfc::ribbon::Slot<decltype(&impl__OnDrawInformation_CMFCRibbonStatusBar__MEAAXPEAVCDC__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect___Z)>(pThis,0x6e8)(pThis, pDC, st.m_strInfo, &rectInfo);
    }

    auto draw=[&](auto& array) {for(auto* element:openmfc::ribbon::Array(array)) if(!openmfc::ribbon::IsCompactElement(element)) openmfc::ribbon::Call<void>(element,0x308,pDC);};
    if(st.m_strInfo.IsEmpty()) draw(st.m_arElements);
    draw(st.m_arExElements);
    impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(pDC, pOldFont);
    ::SelectClipRgn(pDC->m_hDC, nullptr);
    if (hRgnClip) ::DeleteObject(hRgnClip);
    impl___1CPaintDC__UEAA_XZ(pPaintDC);
}

#include <array>
extern void* const g_retailVft_CMFCRibbonButton[162];
extern "C" CRuntimeClass* impl__GetThisClass_CMFCRibbonStatusBarCustomizeButton__SAPEAUCRuntimeClass__XZ();
extern "C" void* impl__GetIntermediateSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(const CMFCRibbonButton*,void*,CDC*);
extern "C" void* impl___0CMFCToolBarMenuButton__QEAA_XZ(void*);
extern "C" void impl___1CMFCToolBarMenuButton__UEAA_XZ(void*);
extern "C" void impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(CMFCToolBarMenuButton*,CDC*,const CRect*,CMFCToolBarImages*,BOOL,BOOL,BOOL,BOOL,BOOL);
extern "C" void* impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(void*,void*,const void*,int);
extern "C" void* impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
extern "C" void impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(RECT*);
namespace {
// Retail private vftable 0x30cc60 has the same 0x270-byte Button layout.
CRuntimeClass* StatusCustomizeRuntime(const void*) { return impl__GetThisClass_CMFCRibbonStatusBarCustomizeButton__SAPEAUCRuntimeClass__XZ(); }
CMFCRibbonBaseElement* StatusCustomizeOriginal(CMFCRibbonButton* button) { return reinterpret_cast<CMFCRibbonBaseElement*>(button->m_dwData); }
CString StatusCustomizeValue(CMFCRibbonBaseElement* original) {
    CString value=original->m_strText;
    if(value.GetLength()>50) value=value.Left(49);
    return value;
}
CSize* StatusCustomizeSize(CMFCRibbonButton* button,CSize* result,CDC* dc) { // 0x124930
    auto* original=StatusCustomizeOriginal(button);
    impl__GetIntermediateSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(button,result,dc);
    result->cx+=2*result->cy;
    CString value=StatusCustomizeValue(original);
    if(!value.IsEmpty()) {
        SIZE extent{}; ::GetTextExtentPoint32W(dc->m_hAttribDC,value.GetString(),value.GetLength(),&extent);
        result->cx+=extent.cx+4*button->m_szMargin.cx;
    }
    return result;
}
void StatusCustomizeDraw(CMFCRibbonButton* button,CDC* dc) { // 0x124a30
    struct MenuButton {
        alignas(CMFCToolBarMenuButton) unsigned char memory[sizeof(CMFCToolBarMenuButton)];
        MenuButton() { impl___0CMFCToolBarMenuButton__QEAA_XZ(memory); }
        ~MenuButton() { impl___1CMFCToolBarMenuButton__UEAA_XZ(memory); }
    } storage;
    auto* menu=reinterpret_cast<CMFCToolBarMenuButton*>(storage.memory);
    auto* original=StatusCustomizeOriginal(button);
    menu->m_strText=button->m_strText;
    CString value=StatusCustomizeValue(original);
    if(!value.IsEmpty()) { menu->m_strText+=L'\t'; menu->m_strText+=value; }
    menu->m_bText=TRUE; menu->m_pWndParent=openmfc::ribbon::Call<CWnd*>(button,0x158);
    if(original->m_bIsVisible) menu->m_nStyle|=0x10000;
    impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(menu,dc,&button->m_rect,nullptr,TRUE,FALSE,button->m_bIsHighlighted,TRUE,TRUE);
}
void StatusCustomizeClick(CMFCRibbonButton* button,CPoint) { // 0x124be0
    auto* original=StatusCustomizeOriginal(button); original->m_bIsVisible=!original->m_bIsVisible;
    openmfc::ribbon::Call<void>(button,0x380);
    auto* bar=original->m_pRibbonBar;
    openmfc::ribbon::Call<void>(bar,0x430);
    ::RedrawWindow(bar->m_hWnd,nullptr,nullptr,0x105);
    auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(bar); // RVA 0x124c4f
    ::RedrawWindow(frame->m_hWnd,nullptr,nullptr,0x501);
    RECT rect{}; ::GetWindowRect(bar->m_hWnd,&rect);
    impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(&rect);
}
void InstallStatusCustomize(CMFCRibbonButton* button) {
    static const auto table=[] {
        std::array<void*,162> value; std::copy_n(g_retailVft_CMFCRibbonButton,162,value.begin());
        value[0]=reinterpret_cast<void*>(&StatusCustomizeRuntime); value[0x210/8]=reinterpret_cast<void*>(&StatusCustomizeSize);
        value[0x308/8]=reinterpret_cast<void*>(&StatusCustomizeDraw); value[0x4d8/8]=reinterpret_cast<void*>(&StatusCustomizeClick);
        return value;
    }();
    *reinterpret_cast<const void**>(button)=table.data();
}
}
CObject* OpenMfcCreateStatusCustomizeButton() { auto* button=new CMFCRibbonButton; InstallStatusCustomize(button); return button; }

// Retail mfc140u RVA 0x1268b0.
// Symbol: ?OnPaneContextMenu@CMFCRibbonStatusBar@@MEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnPaneContextMenu_CMFCRibbonStatusBar__MEAAXPEAVCWnd__VCPoint___Z(CMFCRibbonStatusBar* bar,CWnd*,CPoint point) {
    if(::GetAsyncKeyState(::GetSystemMetrics(SM_SWAPBUTTON)?VK_RBUTTON:VK_LBUTTON)<0) return;
    auto& items=bar->m_arCustomizeItems;
    if(items.IsEmpty()) {
        CString title;
        HINSTANCE resource=static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(0x42bf));
        if(!resource || !title.LoadString(resource,0x42bf)) impl__AfxThrowInvalidArgException__YAXXZ();
        items.Add(new CMFCRibbonLabel(title.GetString(),FALSE));
        auto separator=[&]() { auto* element=new CMFCRibbonSeparator(TRUE); element->m_bIsDefaultMenuLook=TRUE; items.Add(element); };
        auto add=[&](CMFCRibbonBaseElement* original,const CString& label,BOOL defaultMenuLook) {
            if(original->IsKindOf(CMFCRibbonSeparator::GetThisClass())) { separator(); return; }
            auto* element=new CMFCRibbonButton(0,label.GetString(),-1,-1,FALSE); InstallStatusCustomize(element);
            element->m_dwData=reinterpret_cast<DWORD_PTR>(original);
            if(defaultMenuLook) element->m_bIsDefaultMenuLook=TRUE; // RVA 0x126a4e; extended buttons skip this at 0x126c33.
            items.Add(element);
        };
        for(INT_PTR i=0;i<bar->m_arElements.GetSize();++i) {
            auto* element=bar->m_arElements[i]; bool dynamic=false;
            for(auto position=bar->m_lstDynElements.GetHeadPosition();position.pNode;) if(bar->m_lstDynElements.GetNext(position)==element) { dynamic=true; break; }
            if(!dynamic) add(element,bar->m_arElementLabels[i],TRUE);
        }
        if(items.GetSize()>1 && !bar->m_arExElements.IsEmpty()) separator();
        for(INT_PTR i=0;i<bar->m_arExElements.GetSize();++i) add(bar->m_arExElements[i],bar->m_arExElementLabels[i],FALSE);
    }
    auto* menu=static_cast<CMFCRibbonPanelMenu*>(impl___0CMFCRibbonPanelMenu__QEAA_PEAVCMFCRibbonBar__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___H_Z(::operator new(sizeof(CMFCRibbonPanelMenu)),bar,&items,FALSE));
    menu->m_wndRibbonBar.m_bIsMenuMode=TRUE; menu->m_wndRibbonBar.m_bIsDefaultMenuLook=TRUE;
    menu->m_wndRibbonBar.m_bCustomizeMenu=FALSE;
    openmfc::ribbon::Call<BOOL>(menu,0x430,bar,point.x,point.y,static_cast<HMENU>(nullptr),FALSE,FALSE);
}

// CMFCRibbonStatusBar::OnRTLChanged(BOOL) -- retail RVA 0x1272e0 (mfc140u):
//     CPane::OnRTLChanged(bIsRTL);                                   // 0xa2670
//     for each element of m_arElements, then of m_arExElements:
//         pElem->OnRTLChanged(bIsRTL);                               // element vtable +0x3f8
// The CPane thunk only touches afxGlobalData and CBasePane members
// (m_pParentDockBar), which the clean-room object has.  The element base slot
// +0x3f8 is the empty 0x27d0; CMFCRibbonStatusBarPane's override (its vftable
// 0x30d208 +0x3f8 = 0x128530) is reached by IsKindOf, the other element
// classes' overrides are not.
// Symbol: ?OnRTLChanged@CMFCRibbonStatusBar@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonStatusBar__MEAAXH_Z(
    CMFCRibbonStatusBar* pThis, BOOL bIsRTL) {
    // Retail 0x1272e0.
    impl__OnRTLChanged_CPane__MEAAXH_Z(static_cast<CPane*>(pThis),bIsRTL);
    for(auto* array:{&pThis->m_arElements,&pThis->m_arExElements})
        for(auto* element:openmfc::ribbon::Array(*array)) openmfc::ribbon_side::CallOnRTLChanged(element,bIsRTL);
}

// CMFCRibbonStatusBar::OnShowWindow(BOOL, UINT) -- retail RVA 0x127600 (mfc140u):
//     CMFCRibbonBar::OnShowWindow(bShow, nStatus);                   // 0xe37b0
//     if (GetParentFrame() != NULL)
//         ::PostMessage(GetParentFrame()->m_hWnd, AFX_WM_CHANGEVISUALMANAGER, 0, 0);   // 0x3c2508
// Deviation: the CMFCRibbonBar base handler maintains CMFCRibbonBar state this
// object does not have (file header); its CWnd part, Default(), is run instead.
// Symbol: ?OnShowWindow@CMFCRibbonStatusBar@@IEAAXHI@Z
extern "C" void MS_ABI impl__OnShowWindow_CMFCRibbonStatusBar__IEAAXHI_Z(
    CMFCRibbonStatusBar* pThis, BOOL /*bShow*/, UINT /*nStatus*/) {
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    CFrameWnd* pFrame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
    if (pFrame != nullptr) {
        ::PostMessageW(impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis)->m_hWnd,
                       impl__AFX_WM_CHANGEVISUALMANAGER__3IA, 0, 0);
    }
}

// CMFCRibbonStatusBar::OnSize(UINT, int, int) -- retail RVA 0x125bb0 (mfc140u):
//     CMFCRibbonBar::OnSize(nType, cx, cy);                          // 0xda1d0
//     RecalcLayout();                                                // vtable +0x430
//     RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);   // 0x105
// Deviation: CMFCRibbonBar::OnSize updates CMFCRibbonBar members (maximize /
// hide flags) this object lacks; the CBasePane handler it derives from here
// is called instead.
// Symbol: ?OnSize@CMFCRibbonStatusBar@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCRibbonStatusBar__IEAAXIHH_Z(
    CMFCRibbonStatusBar* pThis, UINT nType, int cx, int cy) {
    if (!pThis) return;
    impl__OnSize_CMFCRibbonBar__IEAAXIHH_Z(pThis, nType, cx, cy);
    openmfc::ribbon::Slot<decltype(&impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ)>(pThis,0x430)(pThis);
    ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

// CMFCRibbonStatusBar::OnSysCommand(UINT, LPARAM) -- retail RVA 0x125cd0 (mfc140u):
//     if (m_cxSizeBox != 0 && (nID & 0xFFF0) == SC_SIZE) {
//         CFrameWnd* pParentFrame = AFXGetParentFrame(this);
//         if (pParentFrame != NULL) { pParentFrame->SendMessage(WM_SYSCOMMAND, nID, lParam); return; }
//     }
//     Default();
// Symbol: ?OnSysCommand@CMFCRibbonStatusBar@@IEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CMFCRibbonStatusBar__IEAAXI_J_Z(
    CMFCRibbonStatusBar* pThis, UINT nID, LPARAM lParam) {
    if (!pThis) return;
    if ((*const_cast<CMFCRibbonStatusBar*>(pThis)).m_cxSizeBox != 0 && (nID & 0xFFF0) == SC_SIZE) {
        CFrameWnd* pParentFrame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pThis);
        if (pParentFrame != nullptr) {
            ::SendMessageW(pParentFrame->m_hWnd, WM_SYSCOMMAND, nID, lParam);
            return;
        }
    }
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// CMFCRibbonStatusBar::OnUpdateCmdUI(CFrameWnd*, BOOL) -- retail RVA 0x1266a0
// (mfc140u), transcribed:
//     CMFCRibbonCmdUI state;                   // stack object, vtable 0x300020, all fields 0
//     state.m_pOther = this;
//     for each element of m_arElements, then of m_arExElements:
//         pElem->OnUpdateCmdUI(&state, pTarget, bDisableIfNoHndler);   // element vtable +0x460
//     UpdateDialogControls(pTarget, bDisableIfNoHndler);              // 0x291460
// The CMFCRibbonCmdUI is built with its exported constructor.
// Symbol: ?OnUpdateCmdUI@CMFCRibbonStatusBar@@MEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonStatusBar__MEAAXPEAVCFrameWnd__H_Z(
    CMFCRibbonStatusBar* pThis, CFrameWnd* pTarget, BOOL bDisableIfNoHandler) {
    if (!pThis) return;
    S_Cmfcribboncmdui state{};
    impl___0CMFCRibbonCmdUI__QEAA_XZ(&state);
    state.m_pOther = static_cast<CWnd*>(pThis);
    auto* pCmdUI = reinterpret_cast<CMFCRibbonCmdUI*>(&state);
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arElements))
        openmfc::ribbon_side::CallOnUpdateCmdUI(p,pCmdUI,pTarget,bDisableIfNoHandler);
    for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(st.m_arExElements))
        openmfc::ribbon_side::CallOnUpdateCmdUI(p,pCmdUI,pTarget,bDisableIfNoHandler);
    impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(pThis, pTarget, bDisableIfNoHandler);
}

// CMFCRibbonStatusBar::OnUpdateShadows(WPARAM, LPARAM) -- retail RVA 0x1275b0:
//     CRect rectWindow; ::GetWindowRect(m_hWnd, rectWindow);
//     CMFCPopupMenu::UpdateAllShadows(rectWindow);                    // 0xbacd0
//     return 0;
// Symbol: ?OnUpdateShadows@CMFCRibbonStatusBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnUpdateShadows_CMFCRibbonStatusBar__IEAA_J_K_J_Z(
    CMFCRibbonStatusBar* pThis, WPARAM /*wParam*/, LPARAM /*lParam*/) {
    if (!pThis) return 0;
    RECT rectWindow = {0, 0, 0, 0};
    ::GetWindowRect(pThis->m_hWnd, &rectWindow);
    impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(&rectWindow);
    return 0;
}

// CMFCRibbonStatusBar::PreCreateWindow(CREATESTRUCT&) -- retail RVA 0x124fb0:
//     if ((m_dwStyle & 0xff00) == 0x8200) m_dwStyle &= 0xfffff07f;   // +0x104
//     m_dwStyle &= 0xfffff07f;                                        // CBRS_BORDER_ANY | CBRS_BORDER_3D off
//     return CWnd::PreCreateWindow(cs);                               // tail call 0x28b640
// Symbol: ?PreCreateWindow@CMFCRibbonStatusBar@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMFCRibbonStatusBar__MEAAHAEAUtagCREATESTRUCTW___Z(
    CMFCRibbonStatusBar* pThis, CREATESTRUCTW& cs) {
    if (!pThis) return FALSE;
    pThis->m_dwStyle &= 0xfffff07fu;
    return impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs);
}

// Symbol: ?RecalcLayout@CMFCRibbonStatusBar@@UEAAXXZ
extern "C" void MS_ABI impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(
    CMFCRibbonStatusBar* pThis) {
    // Retail 0x125d40.
    using namespace openmfc::ribbon;
    RECT rect{};::GetClientRect(pThis->m_hWnd,&rect);
    pThis->m_cxSizeBox=std::min(::GetSystemMetrics(SM_CXVSCROLL)+1,int(rect.bottom-rect.top));
    auto* frame=impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pThis);
    if((frame&&::IsZoomed(frame->m_hWnd))||!(impl__GetStyle_CWnd__QEBAKXZ(pThis)&0x100)) pThis->m_cxSizeBox=0;
    alignas(CClientDC) unsigned char storage[sizeof(CClientDC)];
    auto* dc=impl___0CClientDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CClientDC*>(storage),pThis);
    auto* font=static_cast<CFont*>(impl__FromHandle_CGdiObject__SAPEAV1_PEAX_Z(reinterpret_cast<HGDIOBJ>(::SendMessageW(pThis->m_hWnd,WM_GETFONT,0,0))));
    auto* oldFont=impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,font);
    if(!oldFont) { impl___1CClientDC__UEAA_XZ(dc);AfxThrowInvalidArgException(); }
    rect.right-=pThis->m_cxSizeBox;pThis->m_rectResizeBottom.SetRectEmpty();
    if(pThis->m_cxSizeBox) {
        pThis->m_rectSizeBox=CRect(rect);
        pThis->m_rectSizeBox.left=rect.right;
        pThis->m_rectSizeBox.right=rect.right+std::min(pThis->m_cxSizeBox,int(Field<int>(pThis,0x1d0)+rect.bottom-rect.top));
        if(pThis->m_bBottomFrame) {
            pThis->m_rectSizeBox.OffsetRect(0,-2);pThis->m_rectResizeBottom=CRect(rect);
            pThis->m_rectResizeBottom.top=pThis->m_rectResizeBottom.bottom-::GetSystemMetrics(SM_CYSIZEFRAME);
        }
    } else pThis->m_rectSizeBox.SetRectEmpty();
    ::InflateRect(&rect,0,-2);
    auto measure=[&](CMFCRibbonBaseElement* element) {
        ElementCalcText(element,dc);return ElementSize(element,dc);
    };
    auto stretch=[&](CMFCRibbonBaseElement* element) { return IsCompactElement(element)?TRUE:Call<BOOL>(element,0x320); };
    auto after=[&](CMFCRibbonBaseElement* element) { if(!IsCompactElement(element)) Call<void>(element,0x258,dc); };
    int right=rect.right;
    for(INT_PTR i=pThis->m_arExElements.GetSize();i-->0;) {
        auto* element=pThis->m_arExElements[i];CSize size=measure(element);auto& bounds=ElementBounds(element);
        if(right-size.cx>=rect.left&&ElementBool(element,0x15c)) {
            int top=stretch(element)?rect.top:rect.top+std::max(0,int(rect.bottom-rect.top-size.cy)/2);
            int bottom=stretch(element)?rect.bottom:top+size.cy;
            bounds={right-size.cx,top,right,bottom};right=bounds.left;
        } else ::SetRectEmpty(&bounds);
        after(element);
    }
    int maximum=right-10;
    if(!pThis->m_strInfo.IsEmpty()) {
        pThis->m_rectInfo=CRect(rect);pThis->m_rectInfo.right=maximum;
        for(auto* element:Array(pThis->m_arElements)) ::SetRectEmpty(&ElementBounds(element));
    } else {
        pThis->m_rectInfo.SetRectEmpty();int left=rect.left;pThis->m_cxFree=maximum-left;
        BOOL previousSeparator=TRUE;CMFCRibbonBaseElement* last=nullptr;
        for(auto* element:Array(pThis->m_arElements)) {
            BOOL separator=openmfc::ribbon_side::IsKindOf(element,"CMFCRibbonSeparator");
            auto& bounds=ElementBounds(element);
            if(separator&&previousSeparator) { ::SetRectEmpty(&bounds);continue; }
            CSize size=measure(element);
            if(left+size.cx<=maximum&&ElementBool(element,0x15c)) {
                BOOL full=stretch(element);size.cy=full?rect.bottom-rect.top:std::min<LONG>(size.cy,rect.bottom-rect.top);
                int top=full?rect.top:rect.top+std::max(0,int(rect.bottom-rect.top-size.cy)/2);
                bounds={left,top,left+size.cx,top+size.cy};left+=size.cx;
                pThis->m_cxFree=maximum-left;previousSeparator=separator;last=element;
            } else ::SetRectEmpty(&bounds);
            after(element);
        }
        if(last&&openmfc::ribbon_side::IsKindOf(last,"CMFCRibbonSeparator")) { ::SetRectEmpty(&ElementBounds(last));after(last); }
    }
    impl__SelectObject_CDC__UEAAPEAVCFont__PEAV2__Z(dc,oldFont);impl___1CClientDC__UEAA_XZ(dc);
}

// CMFCRibbonStatusBar::RemoveAll() -- retail RVA 0x125880 (mfc140u):
//     for each element of m_arElements: delete pElem;  m_arElements.RemoveAll();
//     for each element of m_arExElements: delete pElem; m_arExElements.RemoveAll();
//     m_arElementLabels.RemoveAll(); m_arExElementLabels.RemoveAll();   // SetSize(0, -1)
//     CleanUpCustomizeItems();                                           // tail call
// (m_lstDynElements is not touched.)
// Symbol: ?RemoveAll@CMFCRibbonStatusBar@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonStatusBar__QEAAXXZ(
    CMFCRibbonStatusBar* pThis) {
    if (!pThis) return;
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    std::vector<CMFCRibbonBaseElement*> elements;
    openmfc::ribbon::Array(st.m_arElements).swap(elements);
    for (CMFCRibbonBaseElement* p : elements) {
        if (p != nullptr) {  DeleteElement(p); }
    }
    std::vector<CMFCRibbonBaseElement*> exElements;
    openmfc::ribbon::Array(st.m_arExElements).swap(exElements);
    for (CMFCRibbonBaseElement* p : exElements) {
        if (p != nullptr) {  DeleteElement(p); }
    }
    openmfc::ribbon::Array(st.m_arElementLabels).clear();
    openmfc::ribbon::Array(st.m_arExElementLabels).clear();
    impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
}

// CMFCRibbonStatusBar::RemoveElement(UINT) -- retail RVA 0x1256c0 (mfc140u):
//     for (i < m_arElements.GetSize()) if (m_arElements[i]->m_nID == uiID) {
//         POSITION pos = m_lstDynElements.Find(pElem); if (pos) m_lstDynElements.RemoveAt(pos);
//         if (m_pHighlighted == pElem) m_pHighlighted = NULL;      // CMFCRibbonBar +0x488
//         if (m_pPressed == pElem) m_pPressed = NULL;              // CMFCRibbonBar +0x490
//         delete pElem; m_arElements.RemoveAt(i); return TRUE;
//     }
//     for (i < m_arExElements.GetSize()) if (m_arExElements[i]->m_nID == uiID) {
//         <same m_pHighlighted / m_pPressed reset>; delete pElem;
//         m_arExElements.RemoveAt(i); return TRUE;
//     }
//     return FALSE;
// The label arrays are not shrunk (as in retail).  m_pHighlighted/m_pPressed
// are CMFCRibbonBar members this object does not have (file header).
// Symbol: ?RemoveElement@CMFCRibbonStatusBar@@QEAAHI@Z
extern "C" int MS_ABI impl__RemoveElement_CMFCRibbonStatusBar__QEAAHI_Z(
    CMFCRibbonStatusBar* pThis, UINT uiID) {
    if (!pThis) return FALSE;
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    for (size_t i = 0; i < openmfc::ribbon::Array(st.m_arElements).size(); ++i) {
        CMFCRibbonBaseElement* p = openmfc::ribbon::Array(st.m_arElements)[i];
        if (p->GetID() != uiID) continue;
        auto pos=st.m_lstDynElements.Find(p);
        if(pos!=nullptr) st.m_lstDynElements.RemoveAt(pos);

        if(pThis->m_pHighlighted==p) pThis->m_pHighlighted=nullptr;
        if(pThis->m_pPressed==p) pThis->m_pPressed=nullptr;
        DeleteElement(p);
        openmfc::ribbon::Array(st.m_arElements).erase(openmfc::ribbon::Array(st.m_arElements).begin() + static_cast<std::ptrdiff_t>(i));
        return TRUE;
    }
    for (size_t i = 0; i < openmfc::ribbon::Array(st.m_arExElements).size(); ++i) {
        CMFCRibbonBaseElement* p = openmfc::ribbon::Array(st.m_arExElements)[i];
        if (p->GetID() != uiID) continue;

        if(pThis->m_pHighlighted==p) pThis->m_pHighlighted=nullptr;
        if(pThis->m_pPressed==p) pThis->m_pPressed=nullptr;
        DeleteElement(p);
        openmfc::ribbon::Array(st.m_arExElements).erase(openmfc::ribbon::Array(st.m_arExElements).begin() + static_cast<std::ptrdiff_t>(i));
        return TRUE;
    }
    return FALSE;
}

// CMFCRibbonStatusBar::SaveState(LPCTSTR, int, UINT) -- retail RVA 0x126dc0
// (mfc140u), transcribed:
//     CString strSection = <StatusBarSection above>;
//     CSettingsStoreSP regSP; CSettingsStore& reg = regSP.Create(FALSE, FALSE);
//     if (reg.CreateKey(strSection)) {                              // vtable +0x28
//         CList<UINT, UINT> lstInvisiblePanes;
//         for each element of m_arElements, then of m_arExElements:
//             if (!pElem->m_bIsVisible && pElem->m_nID != 0) lstInvisiblePanes.AddTail(pElem->m_nID);
//         reg.Write(_T("MFCStatusBarPanes"), lstInvisiblePanes);    // vtable +0x58 (CObject&)
//     }
//     return CPane::SaveState(lpszProfileName, nIndex, uiID);       // 0xa1f20
// Deviation: CBasePane::SaveState, for the reason given at LoadState.
// Symbol: ?SaveState@CMFCRibbonStatusBar@@MEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CMFCRibbonStatusBar__MEAAHPEB_WHI_Z(
    CMFCRibbonStatusBar* pThis, const wchar_t* pszProfileName, int nIndex,
    UINT uiID) {
    if (!pThis) return FALSE;
    const CString strSection = StatusBarSection(pThis, pszProfileName, nIndex, uiID);
    {
        SettingsStoreSP regSP;
        void* pReg = regSP.Create(FALSE, FALSE);
        if (pReg != nullptr && impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z(pReg, strSection.GetString())) {
            CList<UINT, UINT> lstInvisiblePanes;
            auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
            for (const auto* pArr : { &st.m_arElements, &st.m_arExElements }) {
                for (CMFCRibbonBaseElement* p : openmfc::ribbon::Array(*pArr)) {
                    if (!IsElementVisible(st, p) && p->GetID() != 0) lstInvisiblePanes.AddTail(p->GetID());
                }
            }
            impl__Write_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(pReg, L"MFCStatusBarPanes", &lstInvisiblePanes);
        }
    }
    return impl__SaveState_CBasePane__UEAAHPEB_WHI_Z(pThis, pszProfileName, nIndex, uiID);
}

// CMFCRibbonStatusBar::SetInformation(LPCTSTR) -- retail RVA 0x1273f0 (mfc140u),
// transcribed:
//     CString strInfoOld = m_strInfo;
//     m_strInfo = (lpszInfo == NULL) ? _T("") : lpszInfo;
//     if (m_strInfo == strInfoOld) return;                          // wcscmp
//     if (strInfoOld.IsEmpty() != m_strInfo.IsEmpty()) {
//         RecalcLayout();                                            // vtable +0x430
//         RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);   // 0x105
//     } else
//         RedrawWindow(m_rectInfo, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
//     ::PostMessage(m_hWnd, 0x465, 0, 0);                            // the bar's own update message
// Symbol: ?SetInformation@CMFCRibbonStatusBar@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetInformation_CMFCRibbonStatusBar__QEAAXPEB_W_Z(
    CMFCRibbonStatusBar* pThis, const wchar_t* pszInfo) {
    if (!pThis) return;
    auto& st = (*const_cast<CMFCRibbonStatusBar*>(pThis));
    const CString strInfoOld = st.m_strInfo;
    st.m_strInfo = (pszInfo == nullptr) ? L"" : pszInfo;
    if (std::wcscmp(st.m_strInfo.GetString(), strInfoOld.GetString()) == 0) return;
    if (strInfoOld.IsEmpty() != st.m_strInfo.IsEmpty()) {
        openmfc::ribbon::Slot<decltype(&impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ)>(pThis,0x430)(pThis);
        ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    } else {
        const RECT rectInfo = *reinterpret_cast<RECT*>(&st.m_rectInfo);
        ::RedrawWindow(pThis->m_hWnd, &rectInfo, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
    }
    ::PostMessageW(pThis->m_hWnd, 0x465, 0, 0);
}
