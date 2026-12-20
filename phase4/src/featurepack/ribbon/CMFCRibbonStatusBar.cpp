// CMFCRibbonStatusBar — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/CMFCRibbonCmdUISupport.h"
#include "detail/RibbonElementSideState.h"
#include <commctrl.h>

namespace rs = openmfc::ribbon_side;
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonStatusBarPane__MEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonStatusBarPane*, CSize*, CDC*);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(CMFCRibbonStatusBarPane*, CDC*);
extern "C" void MS_ABI impl__OnPaneContextMenu_CMFCRibbonStatusBar__MEAAXPEAVCWnd__VCPoint___Z(
    CMFCRibbonStatusBar*, CWnd*, long long);
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonStatusBar__IEAAXXZ(CMFCRibbonStatusBar*);
extern "C" void MS_ABI impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(CMFCRibbonStatusBar*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonStatusBar__MEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(
    CMFCRibbonStatusBar*, long long, BOOL, BOOL);

extern "C" void MS_ABI impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar*);
extern "C" void MS_ABI impl__OnShowWindow_CMFCRibbonBar__IEAAXHI_Z(CMFCRibbonBar*, BOOL, UINT);
extern "C" void MS_ABI impl__OnSize_CMFCRibbonBar__IEAAXIHH_Z(CMFCRibbonBar*, UINT, int, int);
extern "C" void MS_ABI impl__OnShowWindow_CMFCRibbonStatusBar__IEAAXHI_Z(CMFCRibbonStatusBar*, BOOL, UINT);
extern "C" void MS_ABI impl__OnSize_CMFCRibbonStatusBar__IEAAXIHH_Z(CMFCRibbonStatusBar*, UINT, int, int);
extern "C" LRESULT MS_ABI impl__OnNcHitTest_CMFCRibbonStatusBar__IEAA_JVCPoint___Z(CMFCRibbonStatusBar*, long long);

#include <vector>

static_assert(offsetof(CMFCRibbonStatusBar, m_cxSizeBox) == 0x20d0);
static_assert(offsetof(CMFCRibbonStatusBar, m_rectInfo) == 0x20f8);
static_assert(offsetof(CMFCRibbonStatusBar, m_strInfo) == 0x2110);
static_assert(offsetof(CMFCRibbonStatusBar, m_arElementLabels) == 0x2118);
static_assert(offsetof(CMFCRibbonStatusBar, m_arElements) == 0x2168);
static_assert(offsetof(CMFCRibbonStatusBar, m_arExElements) == 0x2190);
static_assert(offsetof(CMFCRibbonStatusBar, m_arCustomizeItems) == 0x21b8);
static_assert(offsetof(CMFCRibbonStatusBar, m_lstDynElements) == 0x21e0);
static_assert(sizeof(CMFCRibbonStatusBar) == 0x2218);

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonStatusBarCustomizeButton__SAPEAUCRuntimeClass__XZ();

namespace {
struct StatusCustomizeButton final : CMFCRibbonButton {
    BYTE beforeOriginal[0xe8 - sizeof(CMFCRibbonButton)]{};
    CMFCRibbonBaseElement* pane = nullptr;
    BYTE beforeCheck[0x14c - 0xf0]{};
    BOOL checked = FALSE;
    BYTE remaining[0x270 - 0x150]{};

    StatusCustomizeButton(CMFCRibbonBaseElement* item = nullptr, LPCWSTR label = nullptr, BOOL visible = FALSE)
        : CMFCRibbonButton(0, label), pane(item), checked(visible) {
        SetOriginal(item);
        rs::State(this).bIsChecked = checked;
    }
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonStatusBarCustomizeButton__SAPEAUCRuntimeClass__XZ();
    }
};
static_assert(offsetof(StatusCustomizeButton, pane) == 0xe8);
static_assert(sizeof(StatusCustomizeButton) == 0x270);
} // namespace

// Symbol: ?CreateObject@CMFCRibbonStatusBarCustomizeButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonStatusBarCustomizeButton__SAPEAVCObject__XZ() {
    return new (std::nothrow) StatusCustomizeButton;
}

namespace {

using PaneArray = CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>;
struct Elements {
    const PaneArray& items;
    auto begin() const { return items.GetData(); }
    auto end() const { return items.IsEmpty() ? begin() : begin() + items.GetSize(); }
};

bool IsStatusPane(const CMFCRibbonBaseElement* item) {
    return rs::IsKindOf(item, "CMFCRibbonStatusBarPane");
}

void SetVisibility(CMFCRibbonBaseElement* item, BOOL visible) {
    rs::State(item).bIsVisible = visible;
    if (IsStatusPane(item)) static_cast<CMFCRibbonStatusBarPane*>(item)->m_bIsVisible = visible;
}

BOOL IsElementVisible(CMFCRibbonBaseElement* item) {
    if (IsStatusPane(item)) return static_cast<CMFCRibbonStatusBarPane*>(item)->m_bIsVisible;
    return rs::State(item).bIsVisible;
}

void AttachStatusItem(CMFCRibbonStatusBar* bar, CMFCRibbonBaseElement* item, BOOL visible) {
    if (IsStatusPane(item)) item->SetParentRibbonBar(bar);
    else rs::CallSetParentRibbonBar(item, bar);
    SetVisibility(item, visible);
}

void DeleteItems(PaneArray& elements) {
    while (!elements.IsEmpty()) {
        auto* item = elements[elements.GetUpperBound()];
        elements.RemoveAt(elements.GetUpperBound());
        delete item;
    }
}

RECT ElementRect(const CMFCRibbonBaseElement* element) { return rs::Rect(element); }

CSize StatusItemSize(CMFCRibbonBaseElement* item, CDC* dc) {
    if (!IsStatusPane(item)) return rs::MeasureElement(item, dc);
    CSize size;
    impl__GetIntermediateSize_CMFCRibbonStatusBarPane__MEAA_AVCSize__PEAVCDC___Z(
        static_cast<CMFCRibbonStatusBarPane*>(item), &size, dc);
    return size;
}

void PaintStatusItem(CMFCRibbonBaseElement* item, CDC* dc) {
    RECT rect = rs::Rect(item);
    if (::IsRectEmpty(&rect)) return;
    if (IsStatusPane(item))
        impl__OnDraw_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(static_cast<CMFCRibbonStatusBarPane*>(item), dc);
    else if (rs::IsKindOf(item, "CMFCRibbonSeparator"))
        ::DrawEdge(dc->GetSafeHdc(), &rect, EDGE_ETCHED, BF_LEFT);
    else rs::DrawElement(item, dc);
}

class StatusDC : public CDC {
    HWND window;
    HGDIOBJ font = nullptr;
public:
    explicit StatusDC(HWND hwnd) : window(hwnd) {
        m_hDC = ::GetDC(window);
        const auto selected = hwnd ? reinterpret_cast<HGDIOBJ>(::SendMessageW(hwnd, WM_GETFONT, 0, 0)) : nullptr;
        if (m_hDC) font = ::SelectObject(m_hDC, selected ? selected : ::GetStockObject(DEFAULT_GUI_FONT));
    }
    ~StatusDC() {
        if (font) ::SelectObject(m_hDC, font);
        if (m_hDC) ::ReleaseDC(window, m_hDC);
        m_hDC = nullptr;
    }
};

LRESULT CALLBACK StatusWindowProc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR user) {
    auto* bar = reinterpret_cast<CMFCRibbonStatusBar*>(user);
    if (message == WM_NCDESTROY) {
        ::RemoveWindowSubclass(hwnd, StatusWindowProc, id);
    } else if (message == WM_PAINT) {
        impl__OnPaint_CMFCRibbonStatusBar__IEAAXXZ(bar);
        return 0;
    } else if (message == WM_SIZE) {
        impl__OnSize_CMFCRibbonStatusBar__IEAAXIHH_Z(bar, static_cast<UINT>(wp), LOWORD(lp), HIWORD(lp));
    } else if (message == WM_SHOWWINDOW) {
        impl__OnShowWindow_CMFCRibbonStatusBar__IEAAXHI_Z(bar, static_cast<BOOL>(wp), static_cast<UINT>(lp));
    } else if (message == WM_CANCELMODE) {
        impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(bar);
    } else if (message == WM_NCHITTEST) {
        const POINT pt{static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))};
        long long point;
        std::memcpy(&point, &pt, sizeof point);
        const auto result = impl__OnNcHitTest_CMFCRibbonStatusBar__IEAA_JVCPoint___Z(bar, point);
        if (result == HTBOTTOM || result == HTBOTTOMLEFT || result == HTBOTTOMRIGHT) return result;
    } else if (message == WM_CONTEXTMENU || message == WM_LBUTTONDOWN || message == WM_LBUTTONUP) {
        const POINT pt{static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))};
        long long point;
        std::memcpy(&point, &pt, sizeof point);
        if (message == WM_CONTEXTMENU) {
            impl__OnPaneContextMenu_CMFCRibbonStatusBar__MEAAXPEAVCWnd__VCPoint___Z(bar, bar, point);
            return 0;
        }
        auto* hit = impl__HitTest_CMFCRibbonStatusBar__MEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(
            bar, point, FALSE, FALSE);
        auto& state = *bar;
        if (message == WM_LBUTTONDOWN) {
            if (hit && !rs::State(hit).bIsDisabled && (!IsStatusPane(hit) ||
                !static_cast<CMFCRibbonStatusBarPane*>(hit)->m_bIsStatic)) {
                state.m_pPressed = hit;
                rs::State(hit).bIsPressed = TRUE;
                ::SetCapture(hwnd);
            }
        } else if (state.m_pPressed) {
            auto* previous = state.m_pPressed;
            state.m_pPressed = nullptr;
            rs::State(previous).bIsPressed = FALSE;
            if (::GetCapture() == hwnd) ::ReleaseCapture();
            if (previous == hit && hit->GetID()) ::SendMessageW(::GetParent(hwnd), WM_COMMAND, hit->GetID(), 0);
        }
        ::InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    }
    return ::DefSubclassProc(hwnd, message, wp, lp);
}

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
extern "C" void MS_ABI impl__OnRTLChanged_CPane__MEAAXH_Z(CPane* pThis, int bIsRTL);                 // featurepack/docking/CPane.cpp
extern "C" int MS_ABI impl__LoadState_CPane__UEAAHPEB_WHI_Z(
    CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);                 // featurepack/docking/CPane.cpp
extern "C" int MS_ABI impl__SaveState_CPane__UEAAHPEB_WHI_Z(
    CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);                 // featurepack/docking/CPane.cpp
extern "C" void MS_ABI impl__UpdateAllShadows_CMFCPopupMenu__SAXPEAUtagRECT___Z(RECT* lpRect);       // featurepack/menu/CMFCPopupMenu.cpp
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* pRet, const wchar_t* lpszPostFix, const wchar_t* lpszProfileName);                      // featurepack/CMFC_misc_stubs.cpp
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void* pThis, int bAdmin, int bReadOnly);   // core/app/CSettingsStoreSP.cpp
extern "C" int MS_ABI impl__Open_CSettingsStore__UEAAHPEB_W_Z(void* pStore, const wchar_t* lpszPath);       // core/app/CSettingsStore.cpp
extern "C" int MS_ABI impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z(void* pStore, const wchar_t* lpszPath);  // core/app/CSettingsStore.cpp
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(void* pStore, const wchar_t* lpszValueName, CObject* pObj);   // core/app/CSettingsStore.cpp
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(void* pStore, const wchar_t* lpszValueName, CObject* pObj);    // core/app/CSettingsStore.cpp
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

CMFCRibbonStatusBar::CMFCRibbonStatusBar() : CMFCRibbonBar(TRUE) {}
CMFCRibbonStatusBar::~CMFCRibbonStatusBar() {
    if (m_hWnd) ::RemoveWindowSubclass(m_hWnd, StatusWindowProc, reinterpret_cast<UINT_PTR>(this));
    impl__RemoveAll_CMFCRibbonStatusBar__QEAAXXZ(this);
}

//=============================================================================
// Element collection
//=============================================================================

// Symbol: ?AddDynamicElement@CMFCRibbonStatusBar@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__AddDynamicElement_CMFCRibbonStatusBar__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonStatusBar* pThis, CMFCRibbonBaseElement* pElement) {
    if (!pThis) return;
    auto& st = *pThis;
    if (!pElement) return;
    AttachStatusItem(pThis, pElement, TRUE);
    st.m_arElements.Add(pElement);
    st.m_arElementLabels.Add(CString(L""));
    st.m_lstDynElements.AddTail(pElement);
}

// Symbol: ?AddElement@CMFCRibbonStatusBar@@QEAAXPEAVCMFCRibbonBaseElement@@PEB_WH@Z
extern "C" void MS_ABI impl__AddElement_CMFCRibbonStatusBar__QEAAXPEAVCMFCRibbonBaseElement__PEB_WH_Z(
    CMFCRibbonStatusBar* pThis, CMFCRibbonBaseElement* pElement,
    const wchar_t* pszLabel, BOOL bVisible) {
    if (!pThis) return;
    if (pElement == nullptr || pszLabel == nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    auto& st = *pThis;
    AttachStatusItem(pThis, pElement, bVisible);
    st.m_arElements.Add(pElement);
    st.m_arElementLabels.Add(CString(pszLabel));
    impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
}

// Symbol: ?AddExtendedElement@CMFCRibbonStatusBar@@QEAAXPEAVCMFCRibbonBaseElement@@PEB_WH@Z
extern "C" void MS_ABI impl__AddExtendedElement_CMFCRibbonStatusBar__QEAAXPEAVCMFCRibbonBaseElement__PEB_WH_Z(
    CMFCRibbonStatusBar* pThis, CMFCRibbonBaseElement* pElement,
    const wchar_t* pszLabel, BOOL bVisible) {
    if (!pThis) return;
    if (pElement == nullptr || pszLabel == nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    auto& st = *pThis;
    AttachStatusItem(pThis, pElement, bVisible);
    if (IsStatusPane(pElement)) {
        static_cast<CMFCRibbonStatusBarPane*>(pElement)->m_bIsExtended = TRUE;
    }
    st.m_arExElements.Add(pElement);
    st.m_arExElementLabels.Add(CString(pszLabel));
    impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
}

// Symbol: ?AddSeparator@CMFCRibbonStatusBar@@QEAAXXZ
extern "C" void MS_ABI impl__AddSeparator_CMFCRibbonStatusBar__QEAAXXZ(
    CMFCRibbonStatusBar* pThis) {
    if (!pThis) return;
    void* pMem = ::operator new(0x188);
    auto* pSeparator = static_cast<CMFCRibbonBaseElement*>(impl___0CMFCRibbonSeparator__QEAA_H_Z(pMem, FALSE));
    auto& st = *pThis;
    AttachStatusItem(pThis, pSeparator, TRUE);
    st.m_arElements.Add(pSeparator);
    st.m_arElementLabels.Add(CString(L""));
    impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
}

// Symbol: ?CalcFixedLayout@CMFCRibbonStatusBar@@MEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCRibbonStatusBar__MEAA_AVCSize__HH_Z(
    CMFCRibbonStatusBar* pThis, CSize* result, int /*bStretch*/, int /*bHorz*/) {
    if (!result) return nullptr;
    if (!pThis) {
        *result = CSize();
        return result;
    }
    auto& state = *pThis;
    StatusDC dc(pThis->GetSafeHwnd());
    int height = 24;
    for (auto* panes : {&state.m_arElements, &state.m_arExElements})
        for (auto* pane : Elements{*panes})
            if (IsElementVisible(pane)) height = std::max(height, StatusItemSize(pane, &dc).cy + 1);
    // Retail RVA 0x1253df stores the conventional stretch width into the result.
    *result = CSize(0x7fff, height);
    return result;
}

// Symbol: ?CleanUpCustomizeItems@CMFCRibbonStatusBar@@IEAAXXZ
extern "C" void MS_ABI impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(
    CMFCRibbonStatusBar* pThis) {
    if (pThis) DeleteItems(pThis->m_arCustomizeItems);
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
    ::SetWindowSubclass(pThis->m_hWnd, StatusWindowProc, reinterpret_cast<UINT_PTR>(pThis),
                        reinterpret_cast<DWORD_PTR>(pThis));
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
    auto& st = *pThis;
    for (CMFCRibbonBaseElement* p : Elements{st.m_arElements}) if (p->GetID() == uiID) return p;
    for (CMFCRibbonBaseElement* p : Elements{st.m_arExElements}) if (p->GetID() == uiID) return p;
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
    return static_cast<int>(pThis->m_arElements.GetSize());
}

// CMFCRibbonStatusBar::GetDroppedDown() -- retail RVA 0x1267c0 (mfc140u):
//     for each element of m_arElements, then of m_arExElements:
//         if (pElem->GetDroppedDown() != NULL) return pElem;   // vtable +0x398; the element, not the result
//     return NULL;
// Symbol: ?GetDroppedDown@CMFCRibbonStatusBar@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonStatusBar__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonStatusBar* pThis) {
    if (!pThis) return nullptr;
    auto& st = *pThis;
    for (CMFCRibbonBaseElement* p : Elements{st.m_arElements})
        if (impl__GetDroppedDown_CMFCRibbonBaseElement__UEAAPEAV1_XZ(p) != nullptr) return p;
    for (CMFCRibbonBaseElement* p : Elements{st.m_arExElements})
        if (impl__GetDroppedDown_CMFCRibbonBaseElement__UEAAPEAV1_XZ(p) != nullptr) return p;
    return nullptr;
}

// CMFCRibbonStatusBar::GetElement(int) -- retail RVA 0x1259b0 (mfc140u):
//     if (nIndex < 0 || nIndex >= m_arElements.GetSize()) return NULL;
//     return m_arElements[nIndex];
// Symbol: ?GetElement@CMFCRibbonStatusBar@@QEAAPEAVCMFCRibbonBaseElement@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetElement_CMFCRibbonStatusBar__QEAAPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonStatusBar* pThis, int nIndex) {
    if (!pThis) return nullptr;
    auto& st = *pThis;
    if (nIndex < 0 || nIndex >= static_cast<int>(st.m_arElements.GetSize())) return nullptr;
    return st.m_arElements[static_cast<size_t>(nIndex)];
}

// CMFCRibbonStatusBar::GetExCount() const -- retail RVA 0x1259a0:
//     return (int)m_arExElements.GetSize();    // mov 0x21a0(%rcx),%eax
// Symbol: ?GetExCount@CMFCRibbonStatusBar@@QEBAHXZ
extern "C" int MS_ABI impl__GetExCount_CMFCRibbonStatusBar__QEBAHXZ(
    const CMFCRibbonStatusBar* pThis) {
    if (!pThis) return 0;
    return static_cast<int>(pThis->m_arExElements.GetSize());
}

// CMFCRibbonStatusBar::GetExElement(int) -- retail RVA 0x1259f0 (mfc140u):
//     if (nIndex < 0 || nIndex >= m_arExElements.GetSize()) return NULL;
//     return m_arExElements[nIndex];
// Symbol: ?GetExElement@CMFCRibbonStatusBar@@QEAAPEAVCMFCRibbonBaseElement@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetExElement_CMFCRibbonStatusBar__QEAAPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonStatusBar* pThis, int nIndex) {
    if (!pThis) return nullptr;
    auto& st = *pThis;
    if (nIndex < 0 || nIndex >= static_cast<int>(st.m_arExElements.GetSize())) return nullptr;
    return st.m_arExElements[static_cast<size_t>(nIndex)];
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
// Symbol: ?GetExtendedArea@CMFCRibbonStatusBar@@UEBAHAEAVCRect@@@Z
extern "C" int MS_ABI impl__GetExtendedArea_CMFCRibbonStatusBar__UEBAHAEAVCRect___Z(
    const CMFCRibbonStatusBar* pThis, CRect& rect) {
    if (!pThis) return FALSE;
    auto& st = *pThis;
    for (CMFCRibbonBaseElement* p : Elements{st.m_arExElements}) {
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
    auto& st = *pThis;
    for (CMFCRibbonBaseElement* p : Elements{st.m_arElements}) {
        const RECT rectElem = ElementRect(p);
        if (::PtInRect(&rectElem, pt)) return p;
    }
    for (CMFCRibbonBaseElement* p : Elements{st.m_arExElements}) {
        const RECT rectElem = ElementRect(p);
        if (::PtInRect(&rectElem, pt)) return p;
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
    for (CMFCRibbonBaseElement* p : Elements{pThis->m_arExElements}) if (p == pElement) return TRUE;
    return FALSE;
}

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
    auto& st = *pThis;
    for (CMFCRibbonBaseElement* p : Elements{st.m_arElements})
        if (lstInvisiblePanes.Find(p->GetID()) != nullptr) SetVisibility(p, FALSE);
    for (CMFCRibbonBaseElement* p : Elements{st.m_arExElements})
        if (lstInvisiblePanes.Find(p->GetID()) != nullptr) SetVisibility(p, FALSE);
    impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(pThis);
    return impl__LoadState_CPane__UEAAHPEB_WHI_Z(pThis, pszProfileName, nIndex, uiID);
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
    CMFCVisualManager* pVM = CMFCVisualManager::GetInstance();
    const unsigned long clrText = pVM != nullptr
        ? impl__GetRibbonStatusBarTextColor_CMFCVisualManager__UEAAKPEAVCMFCRibbonStatusBar___Z(pVM, pThis)
        : ::GetTextColor(pDC->m_hDC);
    const unsigned long clrTextOld = impl__SetTextColor_CDC__QEAAKK_Z(pDC, clrText);
    impl__DrawTextW_CDC__QEAAHPEB_WHPEAUTAGRECT__I_Z(
        pDC, strInfo.GetString(), strInfo.GetLength(), &rectInfo, 0x8824);
    impl__SetTextColor_CDC__QEAAKK_Z(pDC, clrTextOld);
}

// Symbol: ?OnNcHitTest@CMFCRibbonStatusBar@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMFCRibbonStatusBar__IEAA_JVCPoint___Z(
    CMFCRibbonStatusBar* pThis, long long point) {
    if (!pThis) return 0;
    const POINT pt = { static_cast<LONG>(static_cast<int>(point & 0xffffffff)),
                       static_cast<LONG>(static_cast<int>(point >> 32)) };
    const unsigned long dwExStyle = impl__GetExStyle_CWnd__QEBAKXZ(pThis);
    auto& st = *pThis;
    if (!::IsRectEmpty(&st.m_rectSizeBox)) {
        RECT rect = st.m_rectSizeBox;
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis, &rect);
        if (::PtInRect(&rect, pt)) {
            impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(pThis);
            return (dwExStyle & WS_EX_LAYOUTRTL) ? HTBOTTOMLEFT : HTBOTTOMRIGHT;
        }
        rect = st.m_rectResizeBottom;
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
    if (!pThis || !pThis->m_hWnd) return;
    PAINTSTRUCT paint{};
    HDC hdc = ::BeginPaint(pThis->m_hWnd, &paint);
    if (!hdc) return;
    CDC dc;
    dc.m_hDC = hdc;
    const int saved = ::SaveDC(hdc);
    auto font = reinterpret_cast<HGDIOBJ>(::SendMessageW(pThis->m_hWnd, WM_GETFONT, 0, 0));
    ::SelectObject(hdc, font ? font : ::GetStockObject(DEFAULT_GUI_FONT));
    ::SetBkMode(hdc, TRANSPARENT);
    RECT client{};
    ::GetClientRect(pThis->m_hWnd, &client);
    ::FillRect(hdc, &client, ::GetSysColorBrush(COLOR_BTNFACE));
    auto& state = *pThis;
    auto* manager = CMFCVisualManager::GetInstance();
    if (manager) manager->OnFillBarBackground(&dc, pThis, CRect(client), CRect(client), FALSE);
    if (!::IsRectEmpty(&state.m_rectSizeBox)) {
        auto grip = state.m_rectSizeBox;
        if (state.m_bBottomFrame) ::InflateRect(&grip, -2, -2);
        if (manager) manager->OnDrawStatusBarSizeBox(&dc, nullptr, CRect(grip));
        else ::DrawFrameControl(hdc, &grip, DFC_SCROLL, DFCS_SCROLLSIZEGRIP);
    }
    if (state.m_strInfo.IsEmpty()) {
        for (auto* item : Elements{state.m_arElements}) PaintStatusItem(item, &dc);
    } else {
        const CRect rect(state.m_rectInfo);
        impl__OnDrawInformation_CMFCRibbonStatusBar__MEAAXPEAVCDC__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect___Z(
            pThis, &dc, state.m_strInfo, &rect);
    }
    for (auto* item : Elements{state.m_arExElements}) PaintStatusItem(item, &dc);
    if (saved) ::RestoreDC(hdc, saved);
    dc.m_hDC = nullptr;
    ::EndPaint(pThis->m_hWnd, &paint);
}

// Symbol: ?OnPaneContextMenu@CMFCRibbonStatusBar@@MEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnPaneContextMenu_CMFCRibbonStatusBar__MEAAXPEAVCWnd__VCPoint___Z(
    CMFCRibbonStatusBar* pThis, CWnd* pParentFrame, long long point) {
    if (!pThis || !pThis->GetSafeHwnd()) return;
    auto& state = *pThis;
    const auto owner = pParentFrame ? pParentFrame->GetSafeHwnd() : pThis->GetSafeHwnd();
    if (!::IsWindow(owner)) return;
    std::unique_ptr<std::remove_pointer_t<HMENU>, decltype(&::DestroyMenu)> menu(::CreatePopupMenu(), ::DestroyMenu);
    if (!menu) return;
    wchar_t title[128]{};
    if (!::LoadStringW(AfxGetResourceHandle(), 0x42bf, title, _countof(title)))
        ::lstrcpyW(title, L"Customize Status Bar");
    ::AppendMenuW(menu.get(), MF_GRAYED, 0, title);
    impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
    std::vector<CMFCRibbonBaseElement*> entries;
    auto append = [&](const auto& items, const auto& labels) {
        bool separate = true;
        for (INT_PTR i = 0; i < items.GetSize(); ++i) {
            auto* item = items[i];
            if (rs::IsKindOf(item, "CMFCRibbonSeparator")) {
                separate = true;
                continue;
            }
            if (i >= labels.GetSize() || labels[i].IsEmpty()) continue;
            if (separate) ::AppendMenuW(menu.get(), MF_SEPARATOR, 0, nullptr);
            separate = false;
            auto button = std::make_unique<StatusCustomizeButton>(item, labels[i], IsElementVisible(item));
            button->SetParentRibbonBar(pThis);
            entries.push_back(item);
            ::AppendMenuW(menu.get(), button->checked ? MF_CHECKED : MF_UNCHECKED,
                          entries.size(), button->GetText());
            state.m_arCustomizeItems.Add(button.get());
            button.release();
        }
    };
    append(state.m_arElements, state.m_arElementLabels);
    append(state.m_arExElements, state.m_arExElementLabels);
    if (entries.empty()) return;
    POINT pt;
    std::memcpy(&pt, &point, sizeof pt);
    if (pt.x == -1 && pt.y == -1) {
        RECT bounds{};
        ::GetWindowRect(pThis->m_hWnd, &bounds);
        pt = {bounds.left, bounds.top};
    }
    const HWND window = pThis->GetSafeHwnd();
    const UINT command = ::TrackPopupMenuEx(menu.get(), TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                             pt.x, pt.y, owner, nullptr);
    if (!command || command > entries.size() || !::IsWindow(window)) return;
    auto* item = entries[command - 1];
    bool present = false;
    for (const auto* items : {&state.m_arElements, &state.m_arExElements})
        for (auto* candidate : Elements{*items})
            if (candidate == item) present = true;
    if (!present) return;
    SetVisibility(item, !IsElementVisible(item));
    impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(pThis);
    ::InvalidateRect(window, nullptr, FALSE);
}

// Symbol: ?OnRTLChanged@CMFCRibbonStatusBar@@MEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonStatusBar__MEAAXH_Z(
    CMFCRibbonStatusBar* pThis, BOOL bIsRTL) {
    if (!pThis) return;
    impl__OnRTLChanged_CPane__MEAAXH_Z(pThis, bIsRTL);
    auto& st = *pThis;
    CRuntimeClass* pPaneClass = impl__GetThisClass_CMFCRibbonStatusBarPane__SAPEAUCRuntimeClass__XZ();
    for (const auto* pArr : { &st.m_arElements, &st.m_arExElements }) {
        for (CMFCRibbonBaseElement* p : Elements{*pArr}) {
            if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(p, pPaneClass)) {
                impl__OnRTLChanged_CMFCRibbonStatusBarPane__MEAAXH_Z(
                    static_cast<CMFCRibbonStatusBarPane*>(p), bIsRTL);
            }
        }
    }
}

// Symbol: ?OnShowWindow@CMFCRibbonStatusBar@@IEAAXHI@Z
extern "C" void MS_ABI impl__OnShowWindow_CMFCRibbonStatusBar__IEAAXHI_Z(
    CMFCRibbonStatusBar* pThis, BOOL bShow, UINT nStatus) {
    if (!pThis) return;
    impl__OnShowWindow_CMFCRibbonBar__IEAAXHI_Z(pThis, bShow, nStatus);
    if (auto* frame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis))
        ::PostMessageW(frame->GetSafeHwnd(), impl__AFX_WM_CHANGEVISUALMANAGER__3IA, 0, 0);
}

// Symbol: ?OnSize@CMFCRibbonStatusBar@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCRibbonStatusBar__IEAAXIHH_Z(
    CMFCRibbonStatusBar* pThis, UINT nType, int cx, int cy) {
    if (!pThis) return;
    impl__OnSize_CMFCRibbonBar__IEAAXIHH_Z(pThis, nType, cx, cy);
    impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(pThis);
    ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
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
    if (pThis->m_cxSizeBox != 0 && (nID & 0xFFF0) == SC_SIZE) {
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
    auto& st = *pThis;
    for (CMFCRibbonBaseElement* p : Elements{st.m_arElements})
        impl__OnUpdateCmdUI_CMFCRibbonBaseElement__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
            p, pCmdUI, pTarget, bDisableIfNoHandler);
    for (CMFCRibbonBaseElement* p : Elements{st.m_arExElements})
        impl__OnUpdateCmdUI_CMFCRibbonBaseElement__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
            p, pCmdUI, pTarget, bDisableIfNoHandler);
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
    if (!pThis) return;
    auto& st = *pThis;
    RECT rect = {0, 0, 0, 0};
    ::GetClientRect(pThis->m_hWnd, &rect);
    const int cyClient = rect.bottom - rect.top;
    st.m_cxSizeBox = (::GetSystemMetrics(SM_CXVSCROLL) + 1 < cyClient)
        ? ::GetSystemMetrics(SM_CXVSCROLL) + 1 : cyClient;
    CFrameWnd* pParentFrame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pThis);
    if (pParentFrame != nullptr && ::IsZoomed(pParentFrame->m_hWnd)) st.m_cxSizeBox = 0;
    if ((impl__GetStyle_CWnd__QEBAKXZ(pThis) & 0x0100 /*SBARS_SIZEGRIP*/) == 0) st.m_cxSizeBox = 0;

    rect.right -= st.m_cxSizeBox;
    ::SetRectEmpty(&st.m_rectResizeBottom);
    if (st.m_cxSizeBox != 0) {
        const int cyTopBorder = pThis->m_cyTopBorder;
        st.m_rectSizeBox = rect;
        st.m_rectSizeBox.left = rect.right;
        int cx = st.m_cxSizeBox;
        const int cyLimit = cyTopBorder - rect.top + rect.bottom;
        if (cx >= cyLimit) cx = cyLimit;
        st.m_rectSizeBox.right = rect.right + cx;
        if (st.m_bBottomFrame) {
            ::InflateRect(&st.m_rectSizeBox, 0, -2);
            st.m_rectResizeBottom = rect;
            st.m_rectResizeBottom.top = st.m_rectResizeBottom.bottom - ::GetSystemMetrics(SM_CYSIZEFRAME);
        }
    } else {
        ::SetRectEmpty(&st.m_rectSizeBox);
    }
    ::InflateRect(&rect, 0, -2);

    StatusDC dc(pThis->m_hWnd);
    int end = rect.right - 10;
    auto place = [&](CMFCRibbonBaseElement* item, bool fromRight) {
        RECT bounds{};
        auto& flags = rs::State(item);
        flags.bIsVisible = IsElementVisible(item);
        if (flags.bIsVisible && (fromRight || st.m_strInfo.IsEmpty())) {
            const int width = StatusItemSize(item, &dc).cx;
            if (width > 0 && width <= end - rect.left) {
                bounds = rect;
                if (fromRight) {
                    bounds.right = end;
                    bounds.left = end -= width;
                } else {
                    bounds.left = rect.left;
                    bounds.right = rect.left += width;
                }
            }
        }
        rs::PlaceElement(item, &dc, bounds);
        if (IsStatusPane(item)) static_cast<CMFCRibbonStatusBarPane*>(item)->m_rect = bounds;
    };
    for (auto i = st.m_arExElements.GetSize(); i > 0; --i) place(st.m_arExElements[i - 1], true);
    for (auto* item : Elements{st.m_arElements}) place(item, false);
    ::SetRectEmpty(&st.m_rectInfo);
    if (st.m_strInfo.IsEmpty()) {
        for (auto i = st.m_arElements.GetSize(); i > 0; --i) {
            auto* item = st.m_arElements[i - 1];
            auto bounds = rs::Rect(item);
            if (::IsRectEmpty(&bounds)) continue;
            if (!rs::IsKindOf(item, "CMFCRibbonSeparator")) break;
            rect.left = bounds.left;
            rs::PlaceElement(item, &dc, {});
        }
    } else {
        st.m_rectInfo = rect;
        st.m_rectInfo.right = end;
    }
    st.m_cxFree = std::max<int>(0, end - rect.left);
}

// Symbol: ?RemoveAll@CMFCRibbonStatusBar@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAll_CMFCRibbonStatusBar__QEAAXXZ(
    CMFCRibbonStatusBar* pThis) {
    if (!pThis) return;
    pThis->m_pPressed = nullptr;
    pThis->m_pHighlighted = nullptr;
    impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
    pThis->m_lstDynElements.RemoveAll();
    DeleteItems(pThis->m_arElements);
    DeleteItems(pThis->m_arExElements);
    pThis->m_arElementLabels.RemoveAll();
    pThis->m_arExElementLabels.RemoveAll();
}

// Symbol: ?RemoveElement@CMFCRibbonStatusBar@@QEAAHI@Z
extern "C" int MS_ABI impl__RemoveElement_CMFCRibbonStatusBar__QEAAHI_Z(
    CMFCRibbonStatusBar* pThis, UINT uiID) {
    if (!pThis) return FALSE;
    for (auto* elements : {&pThis->m_arElements, &pThis->m_arExElements}) {
        for (INT_PTR i = 0; i < elements->GetSize(); ++i) {
            auto* item = (*elements)[i];
            if (item->GetID() != uiID) continue;
            auto dynamic = pThis->m_lstDynElements.Find(item);
            if (dynamic.pNode) pThis->m_lstDynElements.RemoveAt(dynamic);
            if (pThis->m_pPressed == item) pThis->m_pPressed = nullptr;
            if (pThis->m_pHighlighted == item) pThis->m_pHighlighted = nullptr;
            auto& labels = elements == &pThis->m_arElements ? pThis->m_arElementLabels : pThis->m_arExElementLabels;
            labels.RemoveAt(i);
            elements->RemoveAt(i);
            impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
            delete item;
            return TRUE;
        }
    }
    return FALSE;
}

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
            auto& st = *pThis;
            for (const auto* pArr : { &st.m_arElements, &st.m_arExElements }) {
                for (CMFCRibbonBaseElement* p : Elements{*pArr}) {
                    if (!IsElementVisible(p) && p->GetID() != 0) lstInvisiblePanes.AddTail(p->GetID());
                }
            }
            impl__Write_CSettingsStore__UEAAHPEB_WAEAVCObject___Z(pReg, L"MFCStatusBarPanes", &lstInvisiblePanes);
        }
    }
    return impl__SaveState_CPane__UEAAHPEB_WHI_Z(pThis, pszProfileName, nIndex, uiID);
}

// CMFCRibbonStatusBar::SetInformation(LPCTSTR) -- retail RVA 0x1273f0 (mfc140u),
// transcribed:
//     CString strInfoOld = m_strInfo;
//     m_strInfo = (lpszInfo == NULL) ? _T("") : lpszInfo;
//     if (m_strInfo == strInfoOld) return;                          // wcscmp
//     if (strInfoOld.IsEmpty() != m_strInfo.IsEmpty()) {
//         RecalcLayout();                                            // vtable +0x430
//         RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);   // 0x105
//     } else
//         RedrawWindow(m_rectInfo, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
//     ::PostMessage(m_hWnd, 0x465, 0, 0);                            // the bar's own update message
// Symbol: ?SetInformation@CMFCRibbonStatusBar@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetInformation_CMFCRibbonStatusBar__QEAAXPEB_W_Z(
    CMFCRibbonStatusBar* pThis, const wchar_t* pszInfo) {
    if (!pThis) return;
    auto& st = *pThis;
    const CString strInfoOld = st.m_strInfo;
    st.m_strInfo = (pszInfo == nullptr) ? L"" : pszInfo;
    if (!pThis->m_hWnd || st.m_strInfo == strInfoOld) return;
    if (strInfoOld.IsEmpty() != st.m_strInfo.IsEmpty()) {
        impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(pThis);
        ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    } else {
        const RECT rectInfo = st.m_rectInfo;
        ::RedrawWindow(pThis->m_hWnd, &rectInfo, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    }
    ::PostMessageW(pThis->m_hWnd, 0x465, 0, 0);
}
