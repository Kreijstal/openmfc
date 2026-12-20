// CMFCRibbonStatusBar — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/CMFCRibbonCmdUISupport.h"
#include "detail/RibbonStatusPaneFields.h"
#include "detail/RibbonElementSideState.h"
#include <commctrl.h>

namespace rs = openmfc::ribbon_side;
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonStatusBarPane__MEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonStatusBarPane*, CSize*, CDC*);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonStatusBarPane__MEAAXPEAVCDC___Z(CMFCRibbonStatusBarPane*, CDC*);
extern "C" void MS_ABI impl__OnPaneContextMenu_CMFCRibbonStatusBar__MEAAXPEAVCWnd__VCPoint___Z(
    CMFCRibbonStatusBar*, CWnd*, long long);
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonStatusBar__IEAAXXZ(CMFCRibbonStatusBar*);
extern "C" void MS_ABI impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(CMFCRibbonStatusBar*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonStatusBar__MEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(
    CMFCRibbonStatusBar*, long long, BOOL, BOOL);

#include <list>
#include <mutex>
#include <unordered_map>
#include <vector>

//=============================================================================
// State model
//=============================================================================
// Retail CMFCRibbonStatusBar derives from CMFCRibbonBar (sizeof 0x20d0) and
// adds this member block (afxribbonstatusbar.h, MSVC 14.51; offsets read off
// the retail constructor RVA 0x124d00 and destructor RVA 0x124f00, mfc140u):
//   +0x20d0 m_cxSizeBox         +0x2108 m_bBottomFrame
//   +0x20d4 m_cxFree (ctor: -1) +0x2110 m_strInfo
//   +0x20d8 m_rectSizeBox       +0x2118 m_arElementLabels   (CStringArray)
//   +0x20e8 m_rectResizeBottom  +0x2140 m_arExElementLabels (CStringArray)
//   +0x20f8 m_rectInfo          +0x2168 m_arElements / +0x2190 m_arExElements /
//                               +0x21b8 m_arCustomizeItems (CArray, data +8,
//                               count +0x10) / +0x21e0 m_lstDynElements (CList)
// OpenMFC's CMFCRibbonStatusBar (include/openmfc/afxmfc.h) is instead a
// CBasePane with a 64-byte pad (0x1e8 bytes), so a client compiled against the
// OpenMFC headers allocates far less than the retail 0x2218 bytes and none of
// those offsets is addressable.  The block is therefore kept in a file-local
// side table keyed by `this` (the DockingState.h pattern), created on first
// use with the retail constructor's values and dropped by the destructor.
//
// Pane rectangles, focus and visibility are shared with the ribbon element
// dispatchers. The status bar holds the labels and ownership of both lists.
namespace {

struct RibbonStatusBarState {
    int   cxSizeBox = 0;                  // ctor: mov %ebp,0x20d0
    int   cxFree = -1;                    // ctor: movl $-1,0x20d4
    RECT rectSizeBox{0, 0, 0, 0};
    RECT rectResizeBottom{0, 0, 0, 0};
    RECT rectInfo{0, 0, 0, 0};
    BOOL  bBottomFrame = FALSE;
    CMFCRibbonBaseElement* pressed = nullptr;
    CString strInfo;
    std::vector<CString> arElementLabels;
    std::vector<CString> arExElementLabels;
    std::vector<CMFCRibbonBaseElement*> arElements;
    std::vector<CMFCRibbonBaseElement*> arExElements;
    std::vector<CMFCRibbonBaseElement*> arCustomizeItems;
    std::list<CMFCRibbonBaseElement*> lstDynElements;
    // CMFCRibbonBaseElement::m_bIsVisible (+0x15c) of the elements added here;
    // retail's element constructor default is TRUE.
    std::unordered_map<const CMFCRibbonBaseElement*, BOOL> visible;
};

std::mutex g_statusBarStatesLock;
std::unordered_map<const CMFCRibbonStatusBar*, std::unique_ptr<RibbonStatusBarState>> g_statusBarStates;

RibbonStatusBarState& StateOf(const CMFCRibbonStatusBar* pThis) {
    std::lock_guard<std::mutex> lock(g_statusBarStatesLock);
    auto& slot = g_statusBarStates[pThis];
    if (!slot) slot = std::make_unique<RibbonStatusBarState>();
    return *slot;
}

void EraseState(const CMFCRibbonStatusBar* pThis) {
    std::unique_ptr<RibbonStatusBarState> doomed;
    std::lock_guard<std::mutex> lock(g_statusBarStatesLock);
    auto it = g_statusBarStates.find(pThis);
    if (it == g_statusBarStates.end()) return;
    doomed = std::move(it->second);
    g_statusBarStates.erase(it);
}

BOOL IsElementVisible(const RibbonStatusBarState& st, const CMFCRibbonBaseElement* pElem) {
    auto it = st.visible.find(pElem);
    return it == st.visible.end() ? TRUE : it->second;
}

RECT ElementRect(const CMFCRibbonBaseElement* element) { return rs::Rect(element); }

bool IsStatusPane(const CMFCRibbonBaseElement* item) {
    return rs::IsKindOf(item, "CMFCRibbonStatusBarPane");
}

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
        impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(bar);
        ::InvalidateRect(hwnd, nullptr, FALSE);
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
        auto& state = StateOf(bar);
        if (message == WM_LBUTTONDOWN) {
            if (hit && !rs::State(hit).bIsDisabled && (!IsStatusPane(hit) ||
                !openmfc::ribbon_status_pane::FieldsOf(hit).bIsStatic)) {
                state.pressed = hit;
                rs::State(hit).bIsPressed = TRUE;
                ::SetCapture(hwnd);
            }
        } else if (state.pressed) {
            auto* previous = state.pressed;
            state.pressed = nullptr;
            rs::State(previous).bIsPressed = FALSE;
            if (::GetCapture() == hwnd) ::ReleaseCapture();
            if (previous == hit && hit->GetID()) ::SendMessageW(::GetParent(hwnd), WM_COMMAND, hit->GetID(), 0);
        }
        ::InvalidateRect(hwnd, nullptr, FALSE);
        return 0;
    }
    return ::DefSubclassProc(hwnd, message, wp, lp);
}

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

CMFCRibbonStatusBar::CMFCRibbonStatusBar() { memset(_pad, 0, sizeof(_pad)); }
// Retail ~CMFCRibbonStatusBar (RVA 0x124f00, mfc140u) runs RemoveAll() and then
// destroys the member block; the side-table entry is that block here.
CMFCRibbonStatusBar::~CMFCRibbonStatusBar() {
    if (m_hWnd) ::RemoveWindowSubclass(m_hWnd, StatusWindowProc, reinterpret_cast<UINT_PTR>(this));
    impl__RemoveAll_CMFCRibbonStatusBar__QEAAXXZ(this);
    EraseState(this);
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
    auto& st = StateOf(pThis);
    if (!pElement) return;
    st.visible[pElement] = TRUE;
    rs::State(pElement).bIsVisible = TRUE;
    st.arElements.push_back(pElement);
    st.arElementLabels.push_back(CString(L""));
    st.lstDynElements.push_back(pElement);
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
    auto& st = StateOf(pThis);
    st.visible[pElement] = bVisible;
    rs::State(pElement).bIsVisible = bVisible;
    st.arElements.push_back(pElement);
    st.arElementLabels.push_back(CString(pszLabel));
    impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
}

// CMFCRibbonStatusBar::AddExtendedElement(CMFCRibbonBaseElement*, LPCTSTR,
// BOOL) -- retail RVA 0x1254d0 (mfc140u), transcribed:
//     ENSURE(pElement != NULL && lpszLabel != NULL);
//     pElement->SetParentRibbonBar(this);              // vtable +0x278
//     pElement->m_bIsVisible = bIsVisible;             // +0x15c
//     if (pElement->IsKindOf(RUNTIME_CLASS(CMFCRibbonStatusBarPane)))   // 0x30d1a0
//         ((CMFCRibbonStatusBarPane*)pElement)->m_bIsExtended = TRUE;   // +0x274
//     m_arExElements.Add(pElement);
//     m_arExElementLabels.Add(lpszLabel);
//     CleanUpCustomizeItems();
// m_bIsExtended is the pane side-table field (detail/RibbonStatusPaneFields.h).
// Symbol: ?AddExtendedElement@CMFCRibbonStatusBar@@QEAAXPEAVCMFCRibbonBaseElement@@PEB_WH@Z
extern "C" void MS_ABI impl__AddExtendedElement_CMFCRibbonStatusBar__QEAAXPEAVCMFCRibbonBaseElement__PEB_WH_Z(
    CMFCRibbonStatusBar* pThis, CMFCRibbonBaseElement* pElement,
    const wchar_t* pszLabel, BOOL bVisible) {
    if (!pThis) return;
    if (pElement == nullptr || pszLabel == nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    auto& st = StateOf(pThis);
    st.visible[pElement] = bVisible;
    rs::State(pElement).bIsVisible = bVisible;
    if (IsStatusPane(pElement)) {
        openmfc::ribbon_status_pane::FieldsOf(pElement).bIsExtended = TRUE;
    }
    st.arExElements.push_back(pElement);
    st.arExElementLabels.push_back(CString(pszLabel));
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
    auto* pSeparator = static_cast<CMFCRibbonBaseElement*>(impl___0CMFCRibbonSeparator__QEAA_H_Z(pMem, FALSE));
    auto& st = StateOf(pThis);
    st.arElements.push_back(pSeparator);
    st.arElementLabels.push_back(CString(L""));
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
    auto& state = StateOf(pThis);
    StatusDC dc(pThis->GetSafeHwnd());
    int height = 24;
    for (auto* panes : {&state.arElements, &state.arExElements})
        for (auto* pane : *panes)
            if (IsElementVisible(state, pane)) height = std::max(height, StatusItemSize(pane, &dc).cy + 1);
    // Retail RVA 0x1253df stores the conventional stretch width into the result.
    *result = CSize(0x7fff, height);
    return result;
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
    auto& st = StateOf(pThis);
    std::vector<CMFCRibbonBaseElement*> items;
    items.swap(st.arCustomizeItems);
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
    auto& st = StateOf(pThis);
    for (CMFCRibbonBaseElement* p : st.arElements) if (p->GetID() == uiID) return p;
    for (CMFCRibbonBaseElement* p : st.arExElements) if (p->GetID() == uiID) return p;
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
    return static_cast<int>(StateOf(pThis).arElements.size());
}

// CMFCRibbonStatusBar::GetDroppedDown() -- retail RVA 0x1267c0 (mfc140u):
//     for each element of m_arElements, then of m_arExElements:
//         if (pElem->GetDroppedDown() != NULL) return pElem;   // vtable +0x398; the element, not the result
//     return NULL;
// Symbol: ?GetDroppedDown@CMFCRibbonStatusBar@@MEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonStatusBar__MEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonStatusBar* pThis) {
    if (!pThis) return nullptr;
    auto& st = StateOf(pThis);
    for (CMFCRibbonBaseElement* p : st.arElements)
        if (impl__GetDroppedDown_CMFCRibbonBaseElement__UEAAPEAV1_XZ(p) != nullptr) return p;
    for (CMFCRibbonBaseElement* p : st.arExElements)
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
    auto& st = StateOf(pThis);
    if (nIndex < 0 || nIndex >= static_cast<int>(st.arElements.size())) return nullptr;
    return st.arElements[static_cast<size_t>(nIndex)];
}

// CMFCRibbonStatusBar::GetExCount() const -- retail RVA 0x1259a0:
//     return (int)m_arExElements.GetSize();    // mov 0x21a0(%rcx),%eax
// Symbol: ?GetExCount@CMFCRibbonStatusBar@@QEBAHXZ
extern "C" int MS_ABI impl__GetExCount_CMFCRibbonStatusBar__QEBAHXZ(
    const CMFCRibbonStatusBar* pThis) {
    if (!pThis) return 0;
    return static_cast<int>(StateOf(pThis).arExElements.size());
}

// CMFCRibbonStatusBar::GetExElement(int) -- retail RVA 0x1259f0 (mfc140u):
//     if (nIndex < 0 || nIndex >= m_arExElements.GetSize()) return NULL;
//     return m_arExElements[nIndex];
// Symbol: ?GetExElement@CMFCRibbonStatusBar@@QEAAPEAVCMFCRibbonBaseElement@@H@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetExElement_CMFCRibbonStatusBar__QEAAPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonStatusBar* pThis, int nIndex) {
    if (!pThis) return nullptr;
    auto& st = StateOf(pThis);
    if (nIndex < 0 || nIndex >= static_cast<int>(st.arExElements.size())) return nullptr;
    return st.arExElements[static_cast<size_t>(nIndex)];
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
    auto& st = StateOf(pThis);
    for (CMFCRibbonBaseElement* p : st.arExElements) {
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
    auto& st = StateOf(pThis);
    for (CMFCRibbonBaseElement* p : st.arElements) {
        const RECT rectElem = ElementRect(p);
        if (::PtInRect(&rectElem, pt)) return p;
    }
    for (CMFCRibbonBaseElement* p : st.arExElements) {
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
    for (CMFCRibbonBaseElement* p : StateOf(pThis).arExElements) if (p == pElement) return TRUE;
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
    auto& st = StateOf(pThis);
    for (CMFCRibbonBaseElement* p : st.arElements)
        if (lstInvisiblePanes.Find(p->GetID()) != nullptr) st.visible[p] = FALSE;
    for (CMFCRibbonBaseElement* p : st.arExElements)
        if (lstInvisiblePanes.Find(p->GetID()) != nullptr) st.visible[p] = FALSE;
    impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(pThis);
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
// CMFCRibbonBar tracking members this object does not have (see the file
// header); it is not called.
// CPoint is the 8-byte by-value argument in the MS ABI.
// Symbol: ?OnNcHitTest@CMFCRibbonStatusBar@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CMFCRibbonStatusBar__IEAA_JVCPoint___Z(
    CMFCRibbonStatusBar* pThis, long long point) {
    if (!pThis) return 0;
    const POINT pt = { static_cast<LONG>(static_cast<int>(point & 0xffffffff)),
                       static_cast<LONG>(static_cast<int>(point >> 32)) };
    const unsigned long dwExStyle = impl__GetExStyle_CWnd__QEBAKXZ(pThis);
    auto& st = StateOf(pThis);
    if (!::IsRectEmpty(&st.rectSizeBox)) {
        RECT rect = st.rectSizeBox;
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis, &rect);
        if (::PtInRect(&rect, pt)) {
            return (dwExStyle & WS_EX_LAYOUTRTL) ? HTBOTTOMLEFT : HTBOTTOMRIGHT;
        }
        rect = st.rectResizeBottom;
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis, &rect);
        if (::PtInRect(&rect, pt)) {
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
    auto& state = StateOf(pThis);
    auto* manager = VisualManager();
    if (manager) manager->OnFillBarBackground(&dc, pThis, CRect(client), CRect(client), FALSE);
    if (!::IsRectEmpty(&state.rectSizeBox)) {
        auto grip = state.rectSizeBox;
        if (state.bBottomFrame) ::InflateRect(&grip, -2, -2);
        if (manager) manager->OnDrawStatusBarSizeBox(&dc, nullptr, CRect(grip));
        else ::DrawFrameControl(hdc, &grip, DFC_SCROLL, DFCS_SCROLLSIZEGRIP);
    }
    if (state.strInfo.IsEmpty()) {
        for (auto* item : state.arElements) PaintStatusItem(item, &dc);
    } else {
        const CRect rect(state.rectInfo);
        impl__OnDrawInformation_CMFCRibbonStatusBar__MEAAXPEAVCDC__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect___Z(
            pThis, &dc, state.strInfo, &rect);
    }
    for (auto* item : state.arExElements) PaintStatusItem(item, &dc);
    if (saved) ::RestoreDC(hdc, saved);
    dc.m_hDC = nullptr;
    ::EndPaint(pThis->m_hWnd, &paint);
}

// Symbol: ?OnPaneContextMenu@CMFCRibbonStatusBar@@MEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnPaneContextMenu_CMFCRibbonStatusBar__MEAAXPEAVCWnd__VCPoint___Z(
    CMFCRibbonStatusBar* pThis, CWnd* pParentFrame, long long point) {
    if (!pThis || !pThis->GetSafeHwnd()) return;
    auto& state = StateOf(pThis);
    const auto owner = pParentFrame ? pParentFrame->GetSafeHwnd() : pThis->GetSafeHwnd();
    if (!::IsWindow(owner)) return;
    std::unique_ptr<std::remove_pointer_t<HMENU>, decltype(&::DestroyMenu)> menu(::CreatePopupMenu(), ::DestroyMenu);
    if (!menu) return;
    wchar_t title[128]{};
    if (!::LoadStringW(AfxGetResourceHandle(), 0x42bf, title, _countof(title)))
        ::lstrcpyW(title, L"Customize Status Bar");
    ::AppendMenuW(menu.get(), MF_GRAYED, 0, title);
    std::vector<CMFCRibbonBaseElement*> entries;
    auto append = [&](const auto& items, const auto& labels) {
        bool separate = true;
        for (size_t i = 0; i < items.size(); ++i) {
            auto* item = items[i];
            if (rs::IsKindOf(item, "CMFCRibbonSeparator")) {
                separate = true;
                continue;
            }
            if (i >= labels.size() || labels[i].IsEmpty()) continue;
            if (separate) ::AppendMenuW(menu.get(), MF_SEPARATOR, 0, nullptr);
            separate = false;
            entries.push_back(item);
            ::AppendMenuW(menu.get(), IsElementVisible(state, item) ? MF_CHECKED : MF_UNCHECKED,
                          entries.size(), labels[i].GetString());
        }
    };
    append(state.arElements, state.arElementLabels);
    append(state.arExElements, state.arExElementLabels);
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
    if (state.visible.find(item) == state.visible.end()) return;
    state.visible[item] = !state.visible[item];
    rs::State(item).bIsVisible = state.visible[item];
    impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(pThis);
    ::InvalidateRect(window, nullptr, FALSE);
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
    if (!pThis) return;
    impl__OnRTLChanged_CPane__MEAAXH_Z(reinterpret_cast<CPane*>(static_cast<CBasePane*>(pThis)), bIsRTL);
    auto& st = StateOf(pThis);
    CRuntimeClass* pPaneClass = impl__GetThisClass_CMFCRibbonStatusBarPane__SAPEAUCRuntimeClass__XZ();
    for (const auto* pArr : { &st.arElements, &st.arExElements }) {
        for (CMFCRibbonBaseElement* p : *pArr) {
            if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(p, pPaneClass)) {
                impl__OnRTLChanged_CMFCRibbonStatusBarPane__MEAAXH_Z(
                    static_cast<CMFCRibbonStatusBarPane*>(p), bIsRTL);
            }
        }
    }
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
//     RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);   // 0x105
// Deviation: CMFCRibbonBar::OnSize updates CMFCRibbonBar members (maximize /
// hide flags) this object lacks; the CBasePane handler it derives from here
// is called instead.
// Symbol: ?OnSize@CMFCRibbonStatusBar@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCRibbonStatusBar__IEAAXIHH_Z(
    CMFCRibbonStatusBar* pThis, UINT nType, int cx, int cy) {
    if (!pThis) return;
    impl__OnSize_CBasePane__IEAAXIHH_Z(pThis, nType, cx, cy);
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
    if (StateOf(pThis).cxSizeBox != 0 && (nID & 0xFFF0) == SC_SIZE) {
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
    auto& st = StateOf(pThis);
    for (CMFCRibbonBaseElement* p : st.arElements)
        impl__OnUpdateCmdUI_CMFCRibbonBaseElement__MEAAXPEAVCMFCRibbonCmdUI__PEAVCFrameWnd__H_Z(
            p, pCmdUI, pTarget, bDisableIfNoHandler);
    for (CMFCRibbonBaseElement* p : st.arExElements)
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
    auto& st = StateOf(pThis);
    RECT rect = {0, 0, 0, 0};
    ::GetClientRect(pThis->m_hWnd, &rect);
    const int cyClient = rect.bottom - rect.top;
    st.cxSizeBox = (::GetSystemMetrics(SM_CXVSCROLL) + 1 < cyClient)
        ? ::GetSystemMetrics(SM_CXVSCROLL) + 1 : cyClient;
    CFrameWnd* pParentFrame = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(pThis);
    if (pParentFrame != nullptr && ::IsZoomed(pParentFrame->m_hWnd)) st.cxSizeBox = 0;
    if ((impl__GetStyle_CWnd__QEBAKXZ(pThis) & 0x0100 /*SBARS_SIZEGRIP*/) == 0) st.cxSizeBox = 0;

    rect.right -= st.cxSizeBox;
    ::SetRectEmpty(&st.rectResizeBottom);
    if (st.cxSizeBox != 0) {
        const int cyTopBorder = 0;   // CPane::m_cyTopBorder (+0x1d0), not modeled
        st.rectSizeBox = rect;
        st.rectSizeBox.left = rect.right;
        int cx = st.cxSizeBox;
        const int cyLimit = cyTopBorder - rect.top + rect.bottom;
        if (cx >= cyLimit) cx = cyLimit;
        st.rectSizeBox.right = rect.right + cx;
        if (st.bBottomFrame) {
            ::InflateRect(&st.rectSizeBox, 0, -2);
            st.rectResizeBottom = rect;
            st.rectResizeBottom.top = st.rectResizeBottom.bottom - ::GetSystemMetrics(SM_CYSIZEFRAME);
        }
    } else {
        ::SetRectEmpty(&st.rectSizeBox);
    }
    ::InflateRect(&rect, 0, -2);

    StatusDC dc(pThis->m_hWnd);
    int end = rect.right - 10;
    auto place = [&](CMFCRibbonBaseElement* item, bool fromRight) {
        RECT bounds{};
        auto& flags = rs::State(item);
        flags.bIsVisible = IsElementVisible(st, item);
        if (IsStatusPane(item)) openmfc::ribbon_status_pane::FieldsOf(item).parent = pThis->m_hWnd;
        if (flags.bIsVisible && (fromRight || st.strInfo.IsEmpty())) {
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
    };
    for (auto it = st.arExElements.rbegin(); it != st.arExElements.rend(); ++it) place(*it, true);
    for (auto* item : st.arElements) place(item, false);
    ::SetRectEmpty(&st.rectInfo);
    if (st.strInfo.IsEmpty()) {
        for (auto it = st.arElements.rbegin(); it != st.arElements.rend(); ++it) {
            auto bounds = rs::Rect(*it);
            if (::IsRectEmpty(&bounds)) continue;
            if (!rs::IsKindOf(*it, "CMFCRibbonSeparator")) break;
            rect.left = bounds.left;
            rs::PlaceElement(*it, &dc, {});
        }
    } else {
        st.rectInfo = rect;
        st.rectInfo.right = end;
    }
    st.cxFree = std::max<int>(0, end - rect.left);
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
    auto& st = StateOf(pThis);
    std::vector<CMFCRibbonBaseElement*> elements;
    elements.swap(st.arElements);
    for (CMFCRibbonBaseElement* p : elements) {
        if (p != nullptr) { st.visible.erase(p); DeleteElement(p); }
    }
    std::vector<CMFCRibbonBaseElement*> exElements;
    exElements.swap(st.arExElements);
    for (CMFCRibbonBaseElement* p : exElements) {
        if (p != nullptr) { st.visible.erase(p); DeleteElement(p); }
    }
    st.pressed = nullptr;
    st.lstDynElements.clear();
    st.arElementLabels.clear();
    st.arExElementLabels.clear();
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
    auto& st = StateOf(pThis);
    for (size_t i = 0; i < st.arElements.size(); ++i) {
        CMFCRibbonBaseElement* p = st.arElements[i];
        if (p->GetID() != uiID) continue;
        for (auto it = st.lstDynElements.begin(); it != st.lstDynElements.end(); ++it) {
            if (*it == p) { st.lstDynElements.erase(it); break; }
        }
        st.visible.erase(p);
        DeleteElement(p);
        st.arElements.erase(st.arElements.begin() + static_cast<std::ptrdiff_t>(i));
        st.arElementLabels.erase(st.arElementLabels.begin() + static_cast<std::ptrdiff_t>(i));
        if (st.pressed == p) st.pressed = nullptr;
        impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
        return TRUE;
    }
    for (size_t i = 0; i < st.arExElements.size(); ++i) {
        CMFCRibbonBaseElement* p = st.arExElements[i];
        if (p->GetID() != uiID) continue;
        st.visible.erase(p);
        DeleteElement(p);
        st.arExElements.erase(st.arExElements.begin() + static_cast<std::ptrdiff_t>(i));
        st.arExElementLabels.erase(st.arExElementLabels.begin() + static_cast<std::ptrdiff_t>(i));
        if (st.pressed == p) st.pressed = nullptr;
        impl__CleanUpCustomizeItems_CMFCRibbonStatusBar__IEAAXXZ(pThis);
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
            auto& st = StateOf(pThis);
            for (const auto* pArr : { &st.arElements, &st.arExElements }) {
                for (CMFCRibbonBaseElement* p : *pArr) {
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
//         RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);   // 0x105
//     } else
//         RedrawWindow(m_rectInfo, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
//     ::PostMessage(m_hWnd, 0x465, 0, 0);                            // the bar's own update message
// Symbol: ?SetInformation@CMFCRibbonStatusBar@@QEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetInformation_CMFCRibbonStatusBar__QEAAXPEB_W_Z(
    CMFCRibbonStatusBar* pThis, const wchar_t* pszInfo) {
    if (!pThis) return;
    auto& st = StateOf(pThis);
    const CString strInfoOld = st.strInfo;
    st.strInfo = (pszInfo == nullptr) ? L"" : pszInfo;
    if (!pThis->m_hWnd || st.strInfo == strInfoOld) return;
    if (strInfoOld.IsEmpty() != st.strInfo.IsEmpty()) {
        impl__RecalcLayout_CMFCRibbonStatusBar__UEAAXXZ(pThis);
        ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    } else {
        const RECT rectInfo = st.rectInfo;
        ::RedrawWindow(pThis->m_hWnd, &rectInfo, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
    }
    ::PostMessageW(pThis->m_hWnd, 0x465, 0, 0);
}
