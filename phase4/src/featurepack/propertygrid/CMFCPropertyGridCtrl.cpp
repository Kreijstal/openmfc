#include "openmfc/afxstat_.h"
// CMFCPropertyGridCtrl — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RetailControlDispatch.h"
#include "detail/RetailControlPainting.h"
extern "C" void* OpenMFCControlVisualManager();
#include <cstddef>   // offsetof (AfxThreadStateMirror pins below)


#include "detail/RetailControlVftables.h"
extern "C" void* MS_ABI impl___0CMFCPropertyGridToolTipCtrl__QEAA_XZ(void*);
extern "C" void MS_ABI impl___1CMFCPropertyGridToolTipCtrl__UEAA_XZ(void*);
// Retail ctor RVA 0xc5ef0. Embedded windows are constructed before the scalar stores.
static void InitializeGridMembers(CMFCPropertyGridCtrl* p) {
    InstallControlVft(p, g_retailVft_CMFCPropertyGridCtrl);
    p->m_hFont = nullptr;
    p->m_nEditLeftMargin = p->m_nBoldEditLeftMargin = 0;
    p->m_bHeaderCtrl = TRUE;
    p->m_bDescriptionArea = FALSE;
    p->m_nDescrHeight = -1;
    p->m_nDescrRows = 3;
    p->m_bAlphabeticMode = p->m_bVSDotNetLook = FALSE;
    p->m_rectList.SetRectEmpty();
    p->m_nLeftColumnWidth = 0;
    p->m_rectTrackHeader.SetRectEmpty();
    p->m_rectTrackDescr.SetRectEmpty();
    p->m_nHeaderHeight = p->m_nRowHeight = 0;
    p->m_nVertScrollOffset = p->m_nVertScrollTotal = p->m_nVertScrollPage = 0;
    p->m_pSel = nullptr;
    p->m_bTrackingDescr = p->m_bFocused = p->m_bTracking = FALSE;
    p->m_nTooltipsCount = 0;
    p->m_bAlwaysShowUserTT = TRUE;
    p->m_strTrue = L"True";
    p->m_strFalse = L"False";
    p->m_cListDelimeter = L',';
    p->m_bControlBarColors = FALSE;
    p->m_bGroupNameFullWidth = p->m_bShowDragContext = TRUE;
    p->m_clrBackground = p->m_clrText = p->m_clrGroupBackground = p->m_clrGroupText = COLORREF(-1);
    p->m_clrDescriptionBackground = p->m_clrDescriptionText = p->m_clrLine = COLORREF(-1);
    p->m_bMarkModifiedProperties = FALSE;
    p->m_pAccProp = nullptr;
    p->m_bEnableActiveAccessibility = true;
}

// Implementations this unit calls that are defined with their own class.
extern "C" void MS_ABI impl__OnDrawName_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect);
extern "C" void MS_ABI impl__OnDrawValue_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect);

// ---------------------------------------------------------------------------
// Retail layout notes for the message handlers below (all offsets read from
// the mfc140u.dll disassembly; bodies are byte-identical to mfc140.dll).
//
// Retail members are declared and asserted in afxmfc.h. Member map:
//     +0x0e8 CToolTipCtrl m_ToolTip              (no OpenMFC counterpart)
//     +0x208 CMFCHeaderCtrl m_wndHeader          (vslot 91 returns &this->+0x208)
//     +0x348 CMFCPropertyGridToolTipCtrl m_IPToolTip
//     +0x460 CScrollBar m_wndScrollVert
//     +0x548 BOOL m_bHeaderCtrl (ctor 1)   +0x54c BOOL m_bDescriptionArea
//     +0x554 BOOL m_bAlphabeticMode        +0x558 BOOL m_bVSDotNetLook
//     +0x55c BOOL m_bMarkModifiedProperties
//     +0x578 HFONT m_hFont                 +0x580 CFont m_fontBold
//     +0x590 CRect m_rectList              +0x5a0 int m_nDescrHeight (ctor -1)
//     +0x5a8 int m_nTooltipsCount          +0x5b8 int m_nHeaderHeight
//     +0x5bc int m_nRowHeight              +0x5c0 int m_nLeftColumnWidth
//     +0x5c4 int m_nVertScrollOffset       +0x5c8 int m_nVertScrollTotal
//     +0x5cc int m_nVertScrollPage         +0x5d0 CRect m_rectTrackHeader
//     +0x5e0 CRect m_rectTrackDescr        +0x5f0 BOOL m_bTracking
//     +0x5f4 BOOL m_bTrackingDescr         +0x5f8 BOOL m_bFocused
//     +0x5fc BOOL m_bControlBarColors      +0x604 BOOL (ctor 1; forced to 1
//                                                 around TrackHeader by OnKeyDown)
// Retail CMFCPropertyGridProperty members the handlers read (Init 0xc0e80,
// Reposition 0xc1a80, IsSelected 0xc1840, Expand 0xc1600, HasButton 0xc11a0,
// all mfc140u):
//     +0x40 DWORD m_dwFlags (bit 1 = AFX_PROP_HAS_LIST, bit 2 = HAS_BUTTON)
//     +0x44 CRect m_Rect      +0x54 CRect m_rectButton   +0x64 BOOL m_bButtonIsDown
//     +0x6c BOOL m_bInPlaceEdit  +0x70 BOOL m_bGroup  +0x74 BOOL m_bExpanded
//     +0x78 BOOL m_bEnabled   +0x80 BOOL m_bIsValueList
//     +0x100 CWnd* m_pWndInPlace  +0x108 CComboBox* m_pWndCombo
//     +0x118 CMFCPropertyGridCtrl* m_pWndList  +0x120 m_pParent
//     +0x128 CList m_lstSubItems (head +0x130, tail +0x138, count +0x140)
// Property vtable slots (mfc140u vftable 0x1802fb460) dispatched below, all
// through the retail slots: 11 FormatProperty, 12 OnUpdateValue, 16 OnEndEdit, 17 OnClickButton,
// 18 OnClickValue, 19 OnDblClk, 20 OnSelectCombo, 21 OnCloseCombo,
// 22 OnSetCursor, 23 PushChar, 26 OnClickName, 27 OnRClickName,
// 28 OnRClickValue (26..28 are `ret` in retail: entry 0x27d0), 34 OnCtlColor,
// 37 OnKillFocus (`mov eax,1; ret`: entry 0x3a60), 40 IsProcessFirstClick
// (same `return TRUE` body).
// Grid vtable slots (mfc140u vftable 0x1802fab48) dispatched below, through
// the retail slots: 94 AdjustLayout, 95 OnPropertyChanged, 98 EditItem,
// 99 OnClickButton, 100 EndEditItem, 103 InitHeader, 104 Init, 106 OnDraw,
// 107 OnDrawBorder, 108 OnDrawList, 109 OnDrawDescription,
// 110 ProcessClipboardAccelerators.
// ---------------------------------------------------------------------------

extern "C" void MS_ABI impl__Deactivate_CMFCPropertyGridToolTipCtrl__QEAAXXZ(void*);
extern "C" void MS_ABI impl__Track_CMFCPropertyGridToolTipCtrl__QEAAXVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void*, RECT*, const CString*);
extern "C" int MS_ABI impl__GetTotalItems_CMFCPropertyGridCtrl__IEBAHH_Z(const CMFCPropertyGridCtrl*, int);
// Thunks defined in this file further down that the handlers call.
extern "C" void MS_ABI impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis);
extern "C" void MS_ABI impl__EnableHeaderCtrl_CMFCPropertyGridCtrl__QEAAXHPEB_W0_Z(
    CMFCPropertyGridCtrl* pThis, int bEnable, const wchar_t* lpszLeftColumn, const wchar_t* lpszRightColumn);
extern "C" void MS_ABI impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(CMFCPropertyGridCtrl* pThis, CWnd* pNewWnd);
extern "C" void MS_ABI impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z(
    const CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp);
extern "C" void MS_ABI impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar);
extern "C" void MS_ABI impl__SetScrollSizes_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl*);
extern "C" void MS_ABI impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis);
extern "C" void MS_ABI impl__SetVSDotNetLook_CMFCPropertyGridCtrl__QEAAXH_Z(CMFCPropertyGridCtrl* pThis, int bSet);
extern "C" void MS_ABI impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset);
extern "C" void MS_ABI impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset);
extern "C" void MS_ABI impl__TrackToolTip_CMFCPropertyGridCtrl__IEAAXVCPoint___Z(CMFCPropertyGridCtrl* pThis, CPoint point);

// Thunks defined elsewhere in the tree (each grepped to its definition):
//   core/window/Thunks.cpp     : Default@CWnd, OnSetFocus@CWnd, OnDestroy@CWnd,
//                                OnGetObject@CWnd, SetFocus@CWnd
//   core/window/CWnd.cpp       : FromHandle@CWnd, SendChildNotifyLastMsg@CWnd, OnNotify@CWnd
//   core/runtime/CObject.cpp   : IsKindOf@CObject
//   core/runtime/AFX_GLOBAL_DATA.cpp : Initialize@AFX_GLOBAL_DATA (a no-op here)
//   core/runtime/Globals.cpp   : AfxFindResourceHandle, ?AFX_WM_PROPERTY_CHANGED@@3IA
//   core/runtime/StaticData.cpp: ?m_pActivePopupMenu@CMFCPopupMenu@@ (?m_pVisManager@
//                                CMFCVisualManager@@ is declared by detail/MfccoreSupport.h)
//   core/runtime/CCmdTarget.cpp: BeginWaitCursor / EndWaitCursor@CCmdTarget
//   detail/RegcoreSupport.cpp  : impl__AfxGetApp__YAPEAVCWinApp__XZ
//   core/gdi/CPaintDC.cpp      : ??0CPaintDC / ??1CPaintDC
//   featurepack/CMFC_misc_stubs.cpp : ?afxGlobalData@@3UAFX_GLOBAL_DATA@@A (720-byte
//                                blob), ReadBoolProp
//   featurepack/controls/CTagManager.cpp : ??0CTagManager / ??1CTagManager / ExcludeTag
//   featurepack/controls/CMFCControlContainer.cpp : UTF8ToString
//   featurepack/propertygrid/RuntimeClasses.cpp : GetThisClass@CMFCPropertyGridColorProperty
//   featurepack/propertygrid/CMFCPropertyGridProperty.cpp : OnClickButton / OnClickValue /
//                                OnDblClk / PushChar / OnSetCursor / OnDrawDescription /
//                                HasButton / OnCtlColor (placeholder-typed there)
//   featurepack/propertygrid/Thunks.cpp : Redraw@CMFCPropertyGridProperty
//   core/window/CWnd.cpp       : PreTranslateMessage@CWnd
//   featurepack/propertygrid/CMFCPropertyGridProperty.cpp : OnActivateByTab (typed there
//                                with the same (this) list declared here)
//   detail/CWinAppSupport.cpp  : impl__AfxGetThreadState
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, void* pOldWnd);
extern "C" void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* pThis);
extern "C" __int64 MS_ABI impl__OnGetObject_CWnd__IEAA_J_K_J_Z(CWnd* pThis, unsigned __int64 wParam, __int64 lParam);
extern "C" void* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" int MS_ABI impl__SendChildNotifyLastMsg_CWnd__QEAAHPEA_J_Z(CWnd* pThis, LONGLONG* pResult);
extern "C" int MS_ABI impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(CWnd* pThis, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ();
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* lpszResource, const wchar_t* lpszType);
extern "C" unsigned int impl__AFX_WM_PROPERTY_CHANGED__3IA;
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" void MS_ABI impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" void MS_ABI impl__EndWaitCursor_CCmdTarget__QEAAXXZ(CCmdTarget* pThis);
extern "C" CWinApp* MS_ABI impl__AfxGetApp__YAPEAVCWinApp__XZ();
extern "C" CPaintDC* MS_ABI impl___0CPaintDC__QEAA_PEAVCWnd___Z(CPaintDC* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl___1CPaintDC__UEAA_XZ(CPaintDC* pThis);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" int MS_ABI impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(void* pTagManager, const wchar_t* lpszTag, int* pValue);
extern "C" void* MS_ABI impl___0CTagManager__QEAA_PEB_W_Z(void* pThis, const wchar_t* lpszBuffer);
extern "C" void MS_ABI impl___1CTagManager__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    void* pThis, const wchar_t* lpszTag, CString* pValue, int bTrim);
extern "C" int MS_ABI impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const char* pszUTF8, CString* pStrResult, int cbUTF8);
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPropertyGridColorProperty__SAPEAUCRuntimeClass__XZ();
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridProperty__UEAAXVCPoint___Z(CMFCPropertyGridProperty* pThis, CPoint point);
extern "C" int MS_ABI impl__OnUpdateValue_CMFCPropertyGridProperty__UEAAHXZ(CMFCPropertyGridProperty* pThis);
extern "C" void MS_ABI impl__Expand_CMFCPropertyGridProperty__QEAAXH_Z(
    CMFCPropertyGridProperty* pThis, int bExpand);
extern "C" void MS_ABI impl__AdjustLayout_CMFCPropertyGridCtrl__UEAAXXZ(CMFCPropertyGridCtrl* pThis);
extern "C" int MS_ABI impl__OnClickValue_CMFCPropertyGridProperty__UEAAHIVCPoint___Z(CMFCPropertyGridProperty* pThis, unsigned int uiMsg, CPoint point);
extern "C" int MS_ABI impl__OnDblClk_CMFCPropertyGridProperty__UEAAHVCPoint___Z(CMFCPropertyGridProperty* pThis, CPoint point);
extern "C" int MS_ABI impl__PushChar_CMFCPropertyGridProperty__UEAAHI_Z(CMFCPropertyGridProperty* pThis, unsigned int nChar);
extern "C" int MS_ABI impl__OnSetCursor_CMFCPropertyGridProperty__UEBAHXZ(CMFCPropertyGridProperty* pThis);
extern "C" void MS_ABI impl__OnDrawDescription_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect);
extern "C" int MS_ABI impl__HasButton_CMFCPropertyGridProperty__MEBAHXZ(CMFCPropertyGridProperty* pThis);
extern "C" void MS_ABI impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(CMFCPropertyGridProperty* pThis);
extern "C" int MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(CWnd* pThis, MSG* pMsg);
extern "C" int MS_ABI impl__OnActivateByTab_CMFCPropertyGridProperty__MEAAHXZ(CMFCPropertyGridProperty* pThis);
// _AFX_THREAD_STATE is only forward-declared by afxwin.h; its definition lives in
// detail/CWinAppSupport.h, which cannot be included here because that header
// also carries top-level asm(".set") aliases that add undefined C++ symbols to
// every unit including it (the campaign's link audit rejects them).
extern "C" _AFX_THREAD_STATE* MS_ABI impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ();
// TrackHeader / TrackDescr / UpdateColor: core/gdi/CClientDC.cpp,
// featurepack/propertygrid/CMFCPropertyGridColorProperty.cpp (SetColor, OnUpdateValue).
extern "C" CClientDC* MS_ABI impl___0CClientDC__QEAA_PEAVCWnd___Z(CClientDC* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl___1CClientDC__UEAA_XZ(CClientDC* pThis);
extern "C" void MS_ABI impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(void* pThis, unsigned long color);
extern "C" int MS_ABI impl__OnUpdateValue_CMFCPropertyGridColorProperty__UEAAHXZ(void* pThis);
// The sibling defines this one with the auto-generated list `(void** p0, unsigned p1)`
// (no `this`); it is a `return nullptr` stub, so the extra argument is harmless.
// Its real signature per the mangled name is the one declared here.
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, unsigned int nCtlColor);

namespace {

// Retail state is stored in the control itself.
CMFCPropertyGridCtrl& WndState(const CMFCPropertyGridCtrl* p) { return *const_cast<CMFCPropertyGridCtrl*>(p); }
extern "C" void MS_ABI impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(CMFCPropertyGridProperty*, int*);
using AfxThreadStateMirror=_AFX_THREAD_STATE;
// m_pSel (+0x678) -> CMFCPropertyGridCtrl::current.
CMFCPropertyGridProperty* CurSelOf(const CMFCPropertyGridCtrl* pCtrl) {
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(pCtrl);
    return state ? state->m_pSel : nullptr;
}

// m_bDescriptionArea (+0x54c): EnableDescriptionArea above models it as
// SetDescriptionRows(2 / 0), so a non-zero row count is the flag.
BOOL DescriptionAreaOf(const CMFCPropertyGridCtrl* pCtrl) {
    return pCtrl && pCtrl->m_bDescriptionArea;
}

// m_rectList (+0x590): retail AdjustLayout derives it from the client rect minus
// the header and description area.  OpenMFC's AdjustLayout computes no geometry
// and PropertyGridItemRect treats the whole client area as the list, so the
// client rect is the list rect here.
CRect ListRectOf(const CMFCPropertyGridCtrl* pCtrl) {
    return pCtrl ? pCtrl->m_rectList : CRect(0, 0, 0, 0);
}

// pProp->m_Rect (+0x44): OpenMFC keeps no per-property rect; PropertyGridItemRect
// is what this file's drawing and accessibility code use for the same purpose.
CRect PropRectOf(CMFCPropertyGridCtrl* pCtrl, CMFCPropertyGridProperty* pProp) {
    return pProp ? pProp->m_Rect : CRect(0, 0, 0, 0);
}

// pProp->m_bGroup (+0x70): OpenMFC's property has no group flag (the
// (name, data, rowHeight) ctor that sets it is the sibling's); a property with
// sub-items is the closest observable equivalent.
BOOL IsGroupOf(const CMFCPropertyGridProperty* pProp) {
    return pProp && pProp->m_bGroup;
}

int IndexOfVisible(const std::vector<CMFCPropertyGridProperty*>& items, const CMFCPropertyGridProperty* pProp) {
    for (size_t i = 0; i < items.size(); ++i) {
        if (items[i] == pProp) return static_cast<int>(i);
    }
    return -1;
}

// afxGlobalData: the 720-byte zero-filled blob featurepack/CMFC_misc_stubs.cpp
// exports.  Retail's one-time gate `if (!afxGlobalData.<+0>) { Initialize();
// <+0> = 1; }` precedes every read; the slots read here (offsets from
// ?UpdateSysColors@AFX_GLOBAL_DATA@@ 0x6b1c0 mfc140u, ?Init@CMFCPropertyGridCtrl@@
// 0xc6390 and the CPaneDivider.cpp precedent):
//   +0x02c COLORREF clrBtnShadow, +0x064 COLORREF clrBarShadow (both GetSysColor(COLOR_BTNSHADOW))
//   +0x0b0 HBRUSH  brBtnFace.m_hObject, +0x120 HBRUSH brBarFace.m_hObject
//   +0x158 HCURSOR m_hcurStretch, +0x160 HCURSOR m_hcurStretchVert
//   +0x278 BOOL    accessibility-support gate (as CMDIFrameWndEx.cpp reads it)
constexpr int kGlobalDataInitGate     = 0x000;
constexpr int kGlobalDataClrBtnShadow = 0x02c;
constexpr int kGlobalDataClrBarShadow = 0x064;
constexpr int kGlobalDataBrBtnFace    = 0x0b0;
constexpr int kGlobalDataBrBarFace    = 0x120;
constexpr int kGlobalDataCurStretch   = 0x158;
constexpr int kGlobalDataCurStretchV  = 0x160;
constexpr int kGlobalDataAccessibility = 0x278;
// AFX_IDC_HSPLITBAR / AFX_IDC_VSPLITBAR (afxres.h 30980 / 30981), the cursor ids
// retail Init (0xc6390 mfc140u) loads into the two slots above.
constexpr WORD kIdcHSplitBar = 30980;
constexpr WORD kIdcVSplitBar = 30981;

inline unsigned char* GlobalDataBytes() { return impl__afxGlobalData__3UAFX_GLOBAL_DATA__A; }
inline int GlobalDataInt(int off) { int v; std::memcpy(&v, GlobalDataBytes() + off, sizeof v); return v; }
inline void* GlobalDataPtr(int off) { void* v; std::memcpy(&v, GlobalDataBytes() + off, sizeof v); return v; }
inline void SetGlobalDataPtr(int off, void* v) { std::memcpy(GlobalDataBytes() + off, &v, sizeof v); }
inline void EnsureGlobalDataInitialized() {
    if (GlobalDataInt(kGlobalDataInitGate) == 0) {
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ();
        const int one = 1;
        std::memcpy(GlobalDataBytes() + kGlobalDataInitGate, &one, sizeof one);
    }
}
inline HCURSOR LoadAfxCursor(WORD id) {
    HINSTANCE hInst = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
        MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(12) /* RT_GROUP_CURSOR */);
    return ::LoadCursorW(hInst, MAKEINTRESOURCEW(id));
}
// Retail loads the two splitter cursors lazily in Init (0xc6390 mfc140u):
//     if (afxGlobalData.m_hcurStretch == NULL)     m_hcurStretch     = AfxGetApp()->LoadCursor(AFX_IDC_HSPLITBAR);
//     if (afxGlobalData.m_hcurStretchVert == NULL) m_hcurStretchVert = AfxGetApp()->LoadCursor(AFX_IDC_VSPLITBAR);
// DEVIATION: this file's Init (above) predates this and does not, so OnSetCursor
// runs the same lazy load before reading the slots.
inline void EnsureSplitterCursors() {
    EnsureGlobalDataInitialized();
    if (GlobalDataPtr(kGlobalDataCurStretch) == nullptr) {
        SetGlobalDataPtr(kGlobalDataCurStretch, LoadAfxCursor(kIdcHSplitBar));
    }
    if (GlobalDataPtr(kGlobalDataCurStretchV) == nullptr) {
        SetGlobalDataPtr(kGlobalDataCurStretchV, LoadAfxCursor(kIdcVSplitBar));
    }
}

// CDC::FillSolidRect / CDC::Draw3dRect as afxwin.h inlines them (SetBkColor +
// ETO_OPAQUE ExtTextOut; four one-pixel edges, top/left in the first colour,
// bottom/right in the second), on the raw HDC so no CDC method is linked.
void FillSolidRectHdc(HDC hdc, int x, int y, int cx, int cy, COLORREF clr) {
    const COLORREF clrOld = ::SetBkColor(hdc, clr);
    RECT rc = {x, y, x + cx, y + cy};
    ::ExtTextOutW(hdc, 0, 0, ETO_OPAQUE, &rc, nullptr, 0, nullptr);
    ::SetBkColor(hdc, clrOld);
}
void Draw3dRectHdc(HDC hdc, const CRect& rect, COLORREF clrTopLeft, COLORREF clrBottomRight) {
    const int x = rect.left, y = rect.top, cx = rect.Width(), cy = rect.Height();
    FillSolidRectHdc(hdc, x, y, cx - 1, 1, clrTopLeft);
    FillSolidRectHdc(hdc, x, y, 1, cy - 1, clrTopLeft);
    FillSolidRectHdc(hdc, x + cx, y, -1, cy, clrBottomRight);
    FillSolidRectHdc(hdc, x, y + cy, cx, -1, clrBottomRight);
}

// CWaitCursor: retail's `CWaitCursor wait;` is AfxGetApp()->BeginWaitCursor()
// (via AfxGetModuleState()->m_pCurrentWinApp) with EndWaitCursor in the dtor.
struct WaitCursorScope {
    CWinApp* pApp;
    WaitCursorScope() : pApp(impl__AfxGetApp__YAPEAVCWinApp__XZ()) {
        if (pApp) impl__BeginWaitCursor_CCmdTarget__QEAAXXZ(pApp);
    }
    ~WaitCursorScope() {
        if (pApp) impl__EndWaitCursor_CCmdTarget__QEAAXXZ(pApp);
    }
};

// The `CString strPrev = RetailControlString(pSel, 11); CWaitCursor wait;
// pSel->OnClickButton(pt); if (strPrev != RetailControlString(pSel, 11))
// OnPropertyChanged(pSel);` sequence (retail compares the two buffers with
// wcscmp, i.e. CString::operator!=) shared by OnClickButton (0xc8fd0), two
// OnKeyDown arms (0xca3c0) and the WM_SYSKEYDOWN arm of PreTranslateMessage
// (0xc91b0), all mfc140u.  In every one of them retail takes strPrev BEFORE
// BeginWaitCursor (FormatProperty at vslot 0x58, then ?AfxGetModuleState@@ +
// ?BeginWaitCursor@CCmdTarget@@), so the wait-cursor scope lives here, after
// the first FormatProperty, and EndWaitCursor runs after OnPropertyChanged as
// the CWaitCursor destructor does. DEVIATION: the property thunks below use
// OpenMFC's property vptr; CMFCPropertyGridColorProperty keeps the base vptr,
// so its retail FormatProperty / OnClickButton overrides are not selected.
struct FormattedPropertyValue {
    alignas(CString) unsigned char storage[sizeof(CString)];
    bool initialized = false;

    CString* Get() { return reinterpret_cast<CString*>(storage); }
    void Format(CMFCPropertyGridProperty* pProp) {
        RetailControlCall<CString*>(pProp, 11 , Get());
        initialized = true;
    }
    ~FormattedPropertyValue() {
        if (initialized) Get()->~CString();
    }
};

void ClickButtonAndNotify(CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp, CPoint point) {
    FormattedPropertyValue strPrev;
    strPrev.Format(pProp);
    WaitCursorScope wait;
    RetailControlCall<void>(pProp, 17 , point);
    FormattedPropertyValue strNew;
    strNew.Format(pProp);
    if (strPrev.Get()->Compare(*strNew.Get()) != 0) {
        RetailControlCall<void>(pThis, 95 , pProp);
    }
}

} // namespace


extern "C" CMFCPropertyGridProperty* MS_ABI impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(CMFCPropertyGridProperty*, CPoint, int*);
extern "C" int MS_ABI impl__Create_CEdit__QEAAHKAEBUtagRECT__PEAVCWnd__I_Z(CEdit*, DWORD, const RECT*, CWnd*, UINT);
// Symbol: ?get_accChildCount@CMFCPropertyGridCtrl@@UEAAJPEAJ@Z
extern "C" HRESULT MS_ABI impl__get_accChildCount_CMFCPropertyGridCtrl__UEAAJPEAJ_Z(
    CMFCPropertyGridCtrl* pThis, long* pCountChildren) {
    if (!pCountChildren) return E_POINTER;
    *pCountChildren = pThis ? static_cast<long>(VisiblePropertyGridItems(pThis).size()) : 0;
    return S_OK;
}
// Symbol: ?get_accChild@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" HRESULT MS_ABI impl__get_accChild_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CMFCPropertyGridCtrl*, VARIANT varChild, IDispatch** ppdispChild) {
    if (!ppdispChild) return E_POINTER;
    *ppdispChild = nullptr;
    return PropertyGridChildIDFromVariant(varChild) >= CHILDID_SELF ? S_FALSE : E_INVALIDARG;
}
// Symbol: ?get_accName@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accName_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, BSTR* pszName) {
    if (!pszName) return E_POINTER;
    *pszName = nullptr;
    int childID = PropertyGridChildIDFromVariant(varChild);
    if (childID == CHILDID_SELF) return AllocPropertyGridString(L"Property Grid", pszName);
    CMFCPropertyGridProperty* prop = PropertyGridPropertyFromChildID(pThis, childID);
    if (!prop) return E_INVALIDARG;
    return AllocPropertyGridString(static_cast<const wchar_t*>(prop->GetName()), pszName);
}
// Symbol: ?get_accValue@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accValue_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, BSTR* pszValue) {
    if (!pszValue) return E_POINTER;
    *pszValue = nullptr;
    int childID = PropertyGridChildIDFromVariant(varChild);
    CMFCPropertyGridProperty* prop = childID == CHILDID_SELF ? (FindPropertyGridCtrlState(pThis) ? FindPropertyGridCtrlState(pThis)->m_pSel : nullptr)
                                                             : PropertyGridPropertyFromChildID(pThis, childID);
    if (!prop) return S_FALSE;
    CString value = RetailControlString(prop, 11);
    return AllocPropertyGridString(static_cast<const wchar_t*>(value), pszValue);
}
// Symbol: ?get_accDescription@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accDescription_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, BSTR* pszDescription) {
    return impl__get_accName_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(pThis, varChild, pszDescription);
}
// Symbol: ?get_accDefaultAction@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accDefaultAction_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, BSTR* pszDefaultAction) {
    int childID = PropertyGridChildIDFromVariant(varChild);
    if (childID == CHILDID_SELF) return S_FALSE;
    CMFCPropertyGridProperty* prop = PropertyGridPropertyFromChildID(pThis, childID);
    if (!prop) return E_INVALIDARG;
    return AllocPropertyGridString(prop->GetSubItemsCount() > 0 ? L"Expand or collapse" : L"Edit", pszDefaultAction);
}
// Symbol: ?get_accRole@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" HRESULT MS_ABI impl__get_accRole_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAU2__Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, VARIANT* pvarRole) {
    (void)pThis;
    if (!pvarRole) return E_POINTER;
    int childID = PropertyGridChildIDFromVariant(varChild);
    if (childID < CHILDID_SELF) return E_INVALIDARG;
    VariantInit(pvarRole);
    pvarRole->vt = VT_I4;
    pvarRole->lVal = childID == CHILDID_SELF ? ROLE_SYSTEM_OUTLINE : ROLE_SYSTEM_OUTLINEITEM;
    return S_OK;
}
// Symbol: ?get_accState@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" HRESULT MS_ABI impl__get_accState_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAU2__Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, VARIANT* pvarState) {
    if (!pvarState) return E_POINTER;
    int childID = PropertyGridChildIDFromVariant(varChild);
    if (childID < CHILDID_SELF) return E_INVALIDARG;
    VariantInit(pvarState);
    pvarState->vt = VT_I4;
    pvarState->lVal = 0;
    if (childID == CHILDID_SELF) return S_OK;

    CMFCPropertyGridProperty* prop = PropertyGridPropertyFromChildID(pThis, childID);
    if (!prop) return E_INVALIDARG;
    const CMFCPropertyGridCtrl* ctrlState = FindPropertyGridCtrlState(pThis);
    if (!prop->IsEnabled()) pvarState->lVal |= STATE_SYSTEM_UNAVAILABLE;
    if (!prop->IsVisible()) pvarState->lVal |= STATE_SYSTEM_INVISIBLE;
    if (ctrlState && ctrlState->m_pSel == prop) pvarState->lVal |= STATE_SYSTEM_SELECTED | STATE_SYSTEM_FOCUSED;
    if (prop->GetSubItemsCount() > 0) pvarState->lVal |= prop->IsExpanded() ? STATE_SYSTEM_EXPANDED : STATE_SYSTEM_COLLAPSED;
    return S_OK;
}
// Symbol: ?get_accFocus@CMFCPropertyGridCtrl@@UEAAJPEAUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__get_accFocus_CMFCPropertyGridCtrl__UEAAJPEAUtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, VARIANT* pvarChild) {
    if (!pvarChild) return E_POINTER;
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(pThis);
    SetPropertyGridVariantChild(pvarChild, state ? PropertyGridChildIDFromProperty(pThis, state->m_pSel) : CHILDID_SELF);
    return S_OK;
}
// Symbol: ?get_accSelection@CMFCPropertyGridCtrl@@UEAAJPEAUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__get_accSelection_CMFCPropertyGridCtrl__UEAAJPEAUtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, VARIANT* pvarChildren) {
    return impl__get_accFocus_CMFCPropertyGridCtrl__UEAAJPEAUtagVARIANT___Z(pThis, pvarChildren);
}
// Symbol: ?accSelect@CMFCPropertyGridCtrl@@UEAAJJUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__accSelect_CMFCPropertyGridCtrl__UEAAJJUtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, long, VARIANT varChild) {
    int childID = PropertyGridChildIDFromVariant(varChild);
    CMFCPropertyGridProperty* prop = PropertyGridPropertyFromChildID(pThis, childID);
    if (!prop) return E_INVALIDARG;
    pThis->SetCurSel(prop, TRUE);
    return S_OK;
}
// Symbol: ?accHitTest@CMFCPropertyGridCtrl@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__accHitTest_CMFCPropertyGridCtrl__UEAAJJJPEAUtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, long xLeft, long yTop, VARIANT* pvarChild) {
    if (!pvarChild) return E_POINTER;
    POINT pt{xLeft, yTop};
    if (pThis && pThis->GetSafeHwnd()) ::ScreenToClient(pThis->GetSafeHwnd(), &pt);
    CMFCPropertyGridProperty* prop = PropertyGridHitTestByPoint(pThis, CPoint(pt.x, pt.y));
    SetPropertyGridVariantChild(pvarChild, PropertyGridChildIDFromProperty(pThis, prop));
    return S_OK;
}
// Symbol: ?accLocation@CMFCPropertyGridCtrl@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__accLocation_CMFCPropertyGridCtrl__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild) {
    if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_POINTER;
    int childID = PropertyGridChildIDFromVariant(varChild);
    CRect itemRect = PropertyGridItemRect(pThis, childID);
    POINT pt{itemRect.left, itemRect.top};
    if (pThis && pThis->GetSafeHwnd()) ::ClientToScreen(pThis->GetSafeHwnd(), &pt);
    *pxLeft = pt.x;
    *pyTop = pt.y;
    *pcxWidth = itemRect.Width();
    *pcyHeight = itemRect.Height();
    return S_OK;
}
// Symbol: ?get_accHelp@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accHelp_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl*, VARIANT, BSTR* pszHelp) {
    if (!pszHelp) return E_POINTER;
    *pszHelp = nullptr;
    return S_FALSE;
}
// Symbol: ?get_accHelpTopic@CMFCPropertyGridCtrl@@UEAAJPEAPEA_WUtagVARIANT@@PEAJ@Z
extern "C" HRESULT MS_ABI impl__get_accHelpTopic_CMFCPropertyGridCtrl__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z(
    CMFCPropertyGridCtrl*, BSTR* pszHelpFile, VARIANT, long* pidTopic) {
    if (pszHelpFile) *pszHelpFile = nullptr;
    if (pidTopic) *pidTopic = 0;
    return S_FALSE;
}
// Symbol: ?get_accKeyboardShortcut@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accKeyboardShortcut_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl*, VARIANT, BSTR* pszKeyboardShortcut) {
    if (!pszKeyboardShortcut) return E_POINTER;
    *pszKeyboardShortcut = nullptr;
    return S_FALSE;
}
// Retail mfc140u RVA 0xc8f30.
// Symbol: ?EditItem@CMFCPropertyGridCtrl@@UEAAHPEAVCMFCPropertyGridProperty@@PEAUtagPOINT@@@Z
extern "C" int MS_ABI impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z(
    CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp, POINT* point) {
    if (!RetailControlCall<BOOL>(pThis, 100, TRUE)) return FALSE;
    if (pProp->m_bGroup && !pProp->m_bIsValueList) return FALSE;
    if (RetailControlCall<BOOL>(pProp, 13, point)) {
        impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(pProp);
        pThis->SetCurSel(pProp, TRUE);
        ::SetCapture(pThis->m_hWnd);
    }
    return TRUE;
}
// Retail mfc140u RVA 0xc9100.
// Symbol: ?EndEditItem@CMFCPropertyGridCtrl@@UEAAHH@Z
extern "C" int MS_ABI impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(CMFCPropertyGridCtrl* pThis, int bUpdateData) {
    if (!pThis->m_pSel || !pThis->m_pSel->m_bInPlaceEdit) return TRUE;
    if (bUpdateData) {
        if (!RetailControlCall<BOOL>(pThis, 101, pThis->m_pSel)) return FALSE;
        if (!RetailControlCall<BOOL>(pThis->m_pSel, 12)) return FALSE;
    }
    if (pThis->m_pSel && !RetailControlCall<BOOL>(pThis->m_pSel, 16)) return FALSE;
    if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
    if (pThis->m_pSel) impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(pThis->m_pSel);
    return TRUE;
}
// Symbol: ?EnsureVisible@CMFCPropertyGridCtrl@@QEAAXPEAVCMFCPropertyGridProperty@@H@Z
extern "C" void MS_ABI impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(
    CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp, int bExpandParents) {
    // Retail 0xcaa20: scrolling never changes selection.
    if (!pThis->m_nRowHeight) return;
    if (bExpandParents) for (auto* parent = pProp->m_pParent; parent; parent = parent->m_pParent) parent->Expand(TRUE);
    int top = pProp->m_Rect.top, bottom = pProp->m_Rect.bottom;
    if (top >= pThis->m_rectList.top - 1 && bottom <= pThis->m_rectList.bottom) return;
    CRect button = pProp->m_rectButton; pProp->m_rectButton.SetRectEmpty();
    ::RedrawWindow(pThis->m_hWnd, reinterpret_cast<RECT*>(&button), nullptr, 0x105);
    UINT code, position = 0;
    if (top < pThis->m_rectList.top - 1 && bottom >= pThis->m_rectList.top - 1) code = SB_LINEUP;
    else if (bottom > pThis->m_rectList.bottom && top <= pThis->m_rectList.bottom) code = SB_LINEDOWN;
    else { code = SB_THUMBPOSITION; position = UINT(top / pThis->m_nRowHeight - pThis->m_nVertScrollOffset); }
    impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, code, position, nullptr);
    if (!button.IsRectEmpty()) {
        RetailControlCall<void>(pProp, 32);
        ::RedrawWindow(pThis->m_hWnd, reinterpret_cast<RECT*>(&pProp->m_rectButton), nullptr, 0x105);
    }
}
// Symbol: ?HitTest@CMFCPropertyGridCtrl@@QEBAPEAVCMFCPropertyGridProperty@@VCPoint@@PEAW4ClickArea@2@H@Z
extern "C" CMFCPropertyGridProperty* MS_ABI impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(
    CMFCPropertyGridCtrl* pThis, CPoint point, int* pClickArea, int bPropsOnly) {
    // Retail 0xc8630: bPropsOnly allows coordinate navigation outside the list.
    if (!pThis->m_rectList.PtInRect(point) && !bPropsOnly) {
        CRect description; ::GetClientRect(pThis->m_hWnd, reinterpret_cast<RECT*>(&description));
        description.top = pThis->m_rectList.bottom;
        if (pClickArea && description.PtInRect(point)) *pClickArea = 3;
        return nullptr;
    }
    const auto& properties = pThis->m_bAlphabeticMode ? pThis->m_lstTerminalProps : pThis->m_lstProps;
    for (auto* property : properties)
        if (auto* hit = impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(property, point, pClickArea)) return hit;
    return nullptr;
}
// Symbol: ?OnDrawProperty@CMFCPropertyGridCtrl@@UEBAHPEAVCDC@@PEAVCMFCPropertyGridProperty@@@Z
extern "C" int MS_ABI impl__OnDrawProperty_CMFCPropertyGridCtrl__UEBAHPEAVCDC__PEAVCMFCPropertyGridProperty___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, CMFCPropertyGridProperty* pProp) {
    // Retail 0xc7400: each clipped row is rendered through the property's hooks.
    CRect row = pProp->m_Rect;
    if (!row.IsRectEmpty()) {
        if (row.top >= pThis->m_rectList.bottom) return FALSE;
        if (row.bottom >= pThis->m_rectList.top) {
            int column = pThis->m_rectList.left + pThis->m_nLeftColumnWidth;
            if (pThis->m_bVSDotNetLook) {
                CRect group = row;
                if (!pProp->m_bGroup) group.right = std::min<int>(column, row.left);
                if (pProp->m_bIsValueList) group.right = row.left + row.Height();
                group.left = pThis->m_rectList.left; group.bottom = std::min(group.bottom, pThis->m_rectList.bottom);
                if (group.right > group.left) {
                    HBRUSH brush = ::CreateSolidBrush(pThis->m_clrGroupBackground == COLORREF(-1) ? pThis->m_clrGray : pThis->m_clrGroupBackground);
                    ::FillRect(pDC->m_hDC, reinterpret_cast<RECT*>(&group), brush); ::DeleteObject(brush);
                }
            }
            COLORREF oldColor = COLORREF(-1);
            if (!pProp->m_bEnabled) { EnsureGlobalDataInitialized(); oldColor = RetailControlCall<COLORREF>(pDC, 14, COLORREF(GlobalDataInt(0x44))); }
            CRect name = row;
            bool pureGroup = pProp->m_bGroup && !pProp->m_bIsValueList;
            if (!(pureGroup && pThis->m_bGroupNameFullWidth) && RetailControlCall<BOOL>(pProp, 41)) name.right = column;
            auto clip = [&](const CRect& bounds) {
                CRect limited = bounds; limited.bottom = std::min(limited.bottom, pThis->m_rectList.bottom);
                HRGN region = ::CreateRectRgnIndirect(reinterpret_cast<RECT*>(&limited));
                ::SelectClipRgn(pDC->m_hDC, region); ::DeleteObject(region);
            };
            auto background = [&](CRect bounds) {
                ++bounds.top;
                HBRUSH brush = reinterpret_cast<HBRUSH>(pThis->m_brBackground.m_hObject);
                if (!brush) { EnsureGlobalDataInitialized(); brush = static_cast<HBRUSH>(GlobalDataPtr(0x110)); }
                ::FillRect(pDC->m_hDC, reinterpret_cast<RECT*>(&bounds), brush);
            };
            if (pProp->m_bGroup) {
                if (pureGroup && pThis->m_bGroupNameFullWidth && !pThis->m_bVSDotNetLook) background(name);
                CRect expand = row; expand.right = expand.left + pThis->m_nRowHeight;
                name.left += pThis->m_nRowHeight; clip(expand);
                RetailControlCall<void>(pProp, 8, pDC, expand);
            } else if (!RetailControlCall<BOOL>(pProp, 41)) background(name);
            if (name.right > name.left) {
                clip(name);
                HGDIOBJ font = pureGroup ? ::SelectObject(pDC->m_hDC, pThis->m_fontBold.m_hObject) : nullptr;
                RetailControlCall<void>(pProp, 6, pDC, name);
                if (font) ::SelectObject(pDC->m_hDC, font);
            }
            CRect value = row; value.left = column + 1; clip(value);
            RetailControlCall<void>(pProp, 7, pDC, value);
            if (!pProp->m_rectButton.IsRectEmpty()) RetailControlCall<void>(pProp, 9, pDC, pProp->m_rectButton);
            ::SelectClipRgn(pDC->m_hDC, nullptr);
            ::MoveToEx(pDC->m_hDC, pThis->m_rectList.left, row.bottom, nullptr);
            ::LineTo(pDC->m_hDC, pThis->m_rectList.right, row.bottom);
            if (oldColor != COLORREF(-1)) RetailControlCall<COLORREF>(pDC, 14, oldColor);
        }
    }
    if (pProp->m_bExpanded || pThis->m_bAlphabeticMode)
        for (auto* child : pProp->m_lstSubItems) if (!RetailControlCall<BOOL>(pThis, 102, pDC, child)) return FALSE;
    return TRUE;
}
// Retail mfc140u RVA 0xc6ee0.
// Symbol: ?OnDraw@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    RetailControlPaintBuffer buffer(pDC, pThis);
    CDC* dc = buffer.GetDC();
    pThis->m_clrGray = RetailControlCall<COLORREF>(OpenMFCControlVisualManager(), 101, pThis);
    CRect client; ::GetClientRect(pThis->m_hWnd, reinterpret_cast<RECT*>(&client));
    RetailControlCall<void>(pThis, 105, dc, client);
    HFONT font = pThis->m_hFont ? pThis->m_hFont : HFONT(::GetStockObject(DEFAULT_GUI_FONT));
    HGDIOBJ old = ::SelectObject(dc->GetSafeHdc(), font);
    COLORREF textColor = pThis->m_clrText;
    if (textColor == COLORREF(-1)) { EnsureGlobalDataInitialized(); textColor = COLORREF(GlobalDataInt(0x7c)); }
    RetailControlCall<COLORREF>(dc, 14, textColor);
    ::SetBkMode(dc->GetSafeHdc(), TRANSPARENT);
    RetailControlCall<void>(pThis, 108, dc);
    if (pThis->m_bDescriptionArea) {
        CRect description = client; description.top = pThis->m_rectList.bottom;
        if (description.Height() > 0) { description.DeflateRect(1, 1); RetailControlCall<void>(pThis, 109, dc, description); }
    }
    ::SelectObject(dc->GetSafeHdc(), old);
}
// Retail mfc140u RVA 0xc7090.
// Symbol: ?OnFillBackground@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, CRect rect) {
    HBRUSH brush = reinterpret_cast<HBRUSH>(pThis->m_brBackground.m_hObject);
    if (!brush) brush = ::GetSysColorBrush(COLOR_WINDOW);
    ::FillRect(pDC->GetSafeHdc(), static_cast<const RECT*>(rect), brush);
}
// Retail mfc140u RVA 0xc7100.
// Symbol: ?OnDrawList@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawList_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    EnsureGlobalDataInitialized();
    COLORREF lineColor = pThis->m_clrLine;
    if (lineColor == COLORREF(-1)) lineColor = pThis->m_bVSDotNetLook ? pThis->m_clrGray
        : COLORREF(GlobalDataInt(pThis->m_bControlBarColors ? kGlobalDataClrBarShadow : kGlobalDataClrBtnShadow));
    HPEN pen = ::CreatePen(PS_SOLID, 1, lineColor);
    HGDIOBJ old = ::SelectObject(pDC->GetSafeHdc(), pen);
    int x = pThis->m_rectList.left + pThis->m_nLeftColumnWidth;
    ::MoveToEx(pDC->GetSafeHdc(), x, pThis->m_rectList.top - 1, nullptr);
    ::LineTo(pDC->GetSafeHdc(), x, pThis->m_rectList.bottom);
    auto& properties = pThis->m_bAlphabeticMode ? pThis->m_lstTerminalProps : pThis->m_lstProps;
    for (auto* property : properties) if (!RetailControlCall<BOOL>(pThis, 102, pDC, property)) break;
    ::SelectObject(pDC->GetSafeHdc(), old);
    ::DeleteObject(pen);
}
// Retail mfc140u RVA 0xcb7a0.
// Symbol: ?SetCustomColors@CMFCPropertyGridCtrl@@QEAAXKKKKKKK@Z
extern "C" void MS_ABI impl__SetCustomColors_CMFCPropertyGridCtrl__QEAAXKKKKKKK_Z(
    CMFCPropertyGridCtrl* pThis, COLORREF c1, COLORREF c2, COLORREF c3, COLORREF c4, COLORREF c5, COLORREF c6, COLORREF c7) {
    if (!pThis) return;
    CMFCPropertyGridCtrl& state = EnsurePropertyGridCtrlState(pThis);
    COLORREF values[7] = {c1, c2, c3, c4, c5, c6, c7};
    std::copy(std::begin(values), std::end(values), (&state.m_clrBackground));
    state.m_brBackground.DeleteObject();
    if (c1 != COLORREF(-1)) state.m_brBackground.Attach(::CreateSolidBrush(c1));
}
// Symbol: ?GetCustomColors@CMFCPropertyGridCtrl@@QEAAXAEAK000000@Z
extern "C" void MS_ABI impl__GetCustomColors_CMFCPropertyGridCtrl__QEAAXAEAK000000_Z(
    CMFCPropertyGridCtrl* pThis, COLORREF* c1, COLORREF* c2, COLORREF* c3, COLORREF* c4, COLORREF* c5, COLORREF* c6, COLORREF* c7) {
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(pThis);
    const COLORREF defaults[7] = {RGB(0, 0, 0), RGB(128, 128, 128), RGB(128, 0, 0), RGB(0, 128, 0), RGB(0, 0, 128), RGB(255, 255, 255), RGB(255, 255, 0)};
    const COLORREF* colors = state ? (&state->m_clrBackground) : defaults;
    if (c1) *c1 = colors[0];
    if (c2) *c2 = colors[1];
    if (c3) *c3 = colors[2];
    if (c4) *c4 = colors[3];
    if (c5) *c5 = colors[4];
    if (c6) *c6 = colors[5];
    if (c7) *c7 = colors[6];
}
// Retail mfc140u RVA 0xc7c90.
// Symbol: ?EnableDescriptionArea@CMFCPropertyGridCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableDescriptionArea_CMFCPropertyGridCtrl__QEAAXH_Z(CMFCPropertyGridCtrl* pThis, int bEnable) {
    pThis->m_bDescriptionArea = bEnable;
    RetailControlCall<void>(pThis, 94);
    if (pThis->m_hWnd) ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, 0x105);
}
// Symbol: ?Init@CMFCPropertyGridCtrl@@MEAAXXZ
extern "C" void MS_ABI impl__Init_CMFCPropertyGridCtrl__MEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (pThis) EnsurePropertyGridCtrlState(pThis);
}
// Symbol: ?NotifyAccessibility@CMFCPropertyGridCtrl@@MEAAXPEAVCMFCPropertyGridProperty@@@Z
extern "C" void MS_ABI impl__NotifyAccessibility_CMFCPropertyGridCtrl__MEAAXPEAVCMFCPropertyGridProperty___Z(
    CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp) {
    (void)pProp;
    TouchPropertyGridCtrl(pThis, FALSE);
}
// Symbol: ?CalcEditMargin@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__CalcEditMargin_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    // Retail 0xc6cf0: measure the native edit's margins with both grid fonts.
    CEdit edit; InstallControlVft(&edit, g_retailVft_CEdit);
    RECT rect = {0, 0, 10, 10};
    impl__Create_CEdit__QEAAHKAEBUtagRECT__PEAVCWnd__I_Z(&edit, WS_CHILD, &rect, pThis, UINT(-1));
    HFONT regular = HFONT(::SendMessageW(pThis->m_hWnd, WM_GETFONT, 0, 0));
    ::SendMessageW(edit.m_hWnd, WM_SETFONT, WPARAM(regular), TRUE);
    pThis->m_nEditLeftMargin = LOWORD(::SendMessageW(edit.m_hWnd, EM_GETMARGINS, 0, 0));
    ::SendMessageW(edit.m_hWnd, WM_SETFONT, WPARAM(pThis->m_fontBold.m_hObject), TRUE);
    pThis->m_nBoldEditLeftMargin = LOWORD(::SendMessageW(edit.m_hWnd, EM_GETMARGINS, 0, 0));
    RetailControlCall<BOOL>(&edit, 26);
}
CMFCPropertyGridCtrl::CMFCPropertyGridCtrl() {
    InitializeGridMembers(this);
    EnsurePropertyGridCtrlState(this);
}
CMFCPropertyGridCtrl::~CMFCPropertyGridCtrl() {
    InstallControlVft(this, g_retailVft_CMFCPropertyGridCtrl);
    CMFCPropertyGridCtrl* state = FindMutablePropertyGridCtrlState(this);
    if (state) {
        std::vector<CMFCPropertyGridProperty*> properties = state->m_lstProps;
        state->m_lstProps.clear();
        state->m_pSel = nullptr;
        for (CMFCPropertyGridProperty* prop : properties) {
            SetPropertyGridOwnerRecursive(prop, nullptr);
            delete prop;
        }
    }

    // The embedded CFont releases its handle after this body.

}
BOOL CMFCPropertyGridCtrl::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID) {
    EnsurePropertyGridCtrlState(this);
    return CWnd::CreateEx(0, L"SysListView32", L"", dwStyle, rect.left, rect.top,
                          rect.right - rect.left, rect.bottom - rect.top,
                          pParentWnd ? pParentWnd->GetSafeHwnd() : nullptr,
                          reinterpret_cast<HMENU>(static_cast<UINT_PTR>(nID)), this);
}
int CMFCPropertyGridCtrl::AddProperty(CMFCPropertyGridProperty* pProp, BOOL bRedraw, BOOL bAdjustLayout) {
    // Retail 0xc8460: reject existing descendants and append in insertion order.
    for (auto* property : m_lstProps)
        if (property == pProp || IsPropertyGridAncestorOf(property, pProp)) return -1;
    SetPropertyGridOwnerRecursive(pProp, this);
    m_lstProps.push_back(pProp);
    int index = static_cast<int>(m_lstProps.size()) - 1;
    if (bAdjustLayout) {
        RetailControlCall<void>(this, 94);
        if (bRedraw && m_hWnd) pProp->Redraw();
    }
    return index;
}
int CMFCPropertyGridCtrl::GetPropertyCount() const {
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(this);
    return state ? static_cast<int>(state->m_lstProps.size()) : 0;
}
CMFCPropertyGridProperty* CMFCPropertyGridCtrl::GetProperty(int nIndex) const {
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(this);
    if (!state || nIndex < 0 || nIndex >= static_cast<int>(state->m_lstProps.size())) return nullptr;
    return state->m_lstProps[static_cast<size_t>(nIndex)];
}
BOOL CMFCPropertyGridCtrl::DeleteProperty(CMFCPropertyGridProperty*& pProp, BOOL bRedraw, BOOL bAdjustLayout) {
    if (!pProp) return FALSE;
    CMFCPropertyGridCtrl& state = EnsurePropertyGridCtrlState(this);
    auto top = std::find(state.m_lstProps.begin(), state.m_lstProps.end(), pProp);
    if (top != state.m_lstProps.end()) {
        CMFCPropertyGridProperty* removed = *top;
        state.m_lstProps.erase(top);
        if (state.m_pSel == removed || IsPropertyGridAncestorOf(removed, state.m_pSel)) {
            state.m_pSel = nullptr;
        }
        SetPropertyGridOwnerRecursive(removed, nullptr);
        delete removed;
        pProp = nullptr;
        if (bRedraw) {
            TouchPropertyGridCtrl(this, bAdjustLayout);
        }
        return TRUE;
    }

    CMFCPropertyGridProperty* propState = FindMutablePropertyGridPropertyState(pProp);
    if (propState && propState->m_pParent) {
        if (propState->m_pWndList != this) return FALSE;
        CMFCPropertyGridProperty* parent = propState->m_pParent;
        CMFCPropertyGridProperty* removed = pProp;
        if (state.m_pSel == removed || IsPropertyGridAncestorOf(removed, state.m_pSel)) {
            state.m_pSel = nullptr;
        }
        if (parent->RemoveSubItem(pProp, TRUE)) {
            if (bRedraw) {
                TouchPropertyGridCtrl(this, bAdjustLayout);
            }
            return TRUE;
        }
    }
    return FALSE;
}
BOOL CMFCPropertyGridCtrl::DeleteProperty(void*& pProp, BOOL bRedraw, BOOL bAdjustLayout) {
    CMFCPropertyGridProperty* typed = static_cast<CMFCPropertyGridProperty*>(pProp);
    BOOL result = DeleteProperty(typed, bRedraw, bAdjustLayout);
    pProp = typed;
    return result;
}
CMFCPropertyGridProperty* CMFCPropertyGridCtrl::FindItemByData(DWORD_PTR dwData, BOOL bSearchSubItems) const {
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(this);
    if (!state) return nullptr;
    for (CMFCPropertyGridProperty* prop : state->m_lstProps) {
        if (!prop) continue;
        if (prop->GetData() == dwData) return prop;
        if (bSearchSubItems) {
            if (CMFCPropertyGridProperty* found = prop->FindSubItemByData(dwData)) {
                return found;
            }
        }
    }
    return nullptr;
}
void CMFCPropertyGridCtrl::RemoveAll() {
    auto& state = EnsurePropertyGridCtrlState(this);
    std::vector<CMFCPropertyGridProperty*> properties = state.m_lstProps;
    state.m_lstProps.clear();
    state.m_pSel = nullptr;
    for (CMFCPropertyGridProperty* pProp : properties) {
        SetPropertyGridOwnerRecursive(pProp, nullptr);
        delete pProp;
    }
    TouchPropertyGridCtrl(this, TRUE);
}
void CMFCPropertyGridCtrl::ExpandAll(BOOL bExpand) {
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(this);
    if (!state) return;
    for (CMFCPropertyGridProperty* pProp : state->m_lstProps) {
        ExpandPropertyRecursive(pProp, bExpand);
    }
    TouchPropertyGridCtrl(this, TRUE);
}
void CMFCPropertyGridCtrl::AdjustLayout() {
    if (!m_hWnd) return;
    CClientDC dc(this);
    HFONT font = m_hFont ? m_hFont : HFONT(::GetStockObject(DEFAULT_GUI_FONT));
    HGDIOBJ oldFont = ::SelectObject(dc.GetSafeHdc(), font);
    TEXTMETRICW metrics = {}; ::GetTextMetricsW(dc.m_hAttribDC, &metrics);
    m_nRowHeight = metrics.tmHeight + 4; m_nHeaderHeight = 0;
    RECT client = {}; ::GetClientRect(m_hWnd, &client);
    auto* header = RetailControlCall<CMFCHeaderCtrl*>(this, 91);
    if (m_bHeaderCtrl) {
        m_nHeaderHeight = m_nRowHeight + 4;
        ::SendMessageW(header->m_hWnd, WM_SETFONT, WPARAM(font), FALSE);
        ::SetWindowPos(header->m_hWnd, nullptr, client.left, client.top, client.right - client.left, m_nHeaderHeight, 0x14);
        HDITEMW item = {}; item.mask = HDI_WIDTH; item.cxy = m_nLeftColumnWidth + 2;
        ::SendMessageW(header->m_hWnd, HDM_SETITEMW, 0, LPARAM(&item));
        item.cxy = client.right - client.left + 10; ::SendMessageW(header->m_hWnd, HDM_SETITEMW, 1, LPARAM(&item));
        ::ShowWindow(header->m_hWnd, SW_SHOWNOACTIVATE);
    } else ::ShowWindow(header->m_hWnd, SW_HIDE);
    ::SelectObject(dc.GetSafeHdc(), oldFont);
    m_rectList = CRect(client); m_rectList.top += m_nHeaderHeight;
    if (m_bDescriptionArea && m_nDescrHeight != -1 && client.bottom - client.top > 0) {
        m_nDescrHeight = std::min<int>(std::max(m_nDescrHeight, m_nRowHeight), client.bottom - client.top - m_nRowHeight);
        m_rectList.bottom -= m_nDescrHeight;
    }
    int scrollWidth = ::GetSystemMetrics(SM_CXVSCROLL);
    impl__SetScrollSizes_CMFCPropertyGridCtrl__IEAAXXZ(this);
    if (m_nVertScrollTotal > 0) {
        m_rectList.right -= scrollWidth;
        ::SetWindowPos(m_wndScrollVert.m_hWnd, nullptr, m_rectList.right, m_rectList.top, scrollWidth, m_rectList.Height(), 0x14);
    } else ::SetWindowPos(m_wndScrollVert.m_hWnd, nullptr, 0, 0, 0, 0, 0x14);
    impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(this);
    if (m_pSel && RetailControlCall<BOOL>(m_pSel, 39)) RetailControlCall<void>(m_pSel, 32);
    ::RedrawWindow(m_hWnd, nullptr, nullptr, 0x105);
}
void CMFCPropertyGridCtrl::SetDescriptionRows(int nRows) {
    m_nDescrRows = nRows;
    if (m_hWnd) { RetailControlCall<void>(this, 94); ::RedrawWindow(m_hWnd, nullptr, nullptr, 0x105); }
}
void CMFCPropertyGridCtrl::SetCurSel(CMFCPropertyGridProperty* pProp, BOOL bRedraw) {
    // Retail 0xc8710: selection callbacks may themselves change grid state.
    auto* previous = m_pSel;
    if (previous != pProp) {
        if (previous && previous->m_bInPlaceEdit) RetailControlCall<BOOL>(this, 100, TRUE);
        m_pSel = pProp;
        RetailControlCall<void>(this, 97, pProp, previous);
        auto invalidateRow = [&](CMFCPropertyGridProperty* property, const CRect& button) {
            CRect row = property->m_Rect;
            LONG right = !property->m_bGroup && RetailControlCall<BOOL>(property, 41) ? row.left + m_nLeftColumnWidth : row.right;
            row.right = std::max<LONG>(right, button.right);
            ::InvalidateRect(m_hWnd, reinterpret_cast<const RECT*>(&button), TRUE);
            ::InvalidateRect(m_hWnd, reinterpret_cast<RECT*>(&row), TRUE);
        };
        if (previous) {
            RetailControlCall<void>(previous, 31, pProp);
            CRect button = previous->m_rectButton; previous->m_rectButton.SetRectEmpty();
            if (bRedraw) invalidateRow(previous, button);
        }
        if (pProp) {
            RetailControlCall<void>(pProp, 30, previous);
            if (RetailControlCall<BOOL>(pProp, 39)) RetailControlCall<void>(pProp, 32);
            if (bRedraw) invalidateRow(pProp, pProp->m_rectButton);
        }
        if (bRedraw) {
            if (m_bDescriptionArea) {
                CRect description; ::GetClientRect(m_hWnd, reinterpret_cast<RECT*>(&description));
                description.top = m_rectList.bottom; description.DeflateRect(4, 4);
                ::InvalidateRect(m_hWnd, reinterpret_cast<RECT*>(&description), TRUE);
            }
            ::UpdateWindow(m_hWnd);
        }
    }
    RetailControlCall<void>(this, 112, m_pSel);
}
void CMFCPropertyGridCtrl::ResetOriginalValues(BOOL bRedraw) {
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(this);
    if (!state) return;
    for (CMFCPropertyGridProperty* prop : state->m_lstProps) {
        ResetPropertyGridOriginalValueRecursive(prop);
    }
    if (bRedraw) {
        TouchPropertyGridCtrl(this, FALSE);
    }
}
void CMFCPropertyGridCtrl::MarkModifiedProperties(BOOL bModified, BOOL bRedraw) {
    // Retail 0xcba90: this is a display preference, not property value state.
    m_bMarkModifiedProperties = bModified;
    if (bRedraw && m_hWnd) ::RedrawWindow(m_hWnd, nullptr, nullptr, 0x105);
}
void CMFCPropertyGridCtrl::SetBoolLabels(const wchar_t* lpszTrue, const wchar_t* lpszFalse) {
    auto& state = EnsurePropertyGridCtrlState(this);
    state.m_strTrue = lpszTrue ? lpszTrue : L"";
    state.m_strFalse = lpszFalse ? lpszFalse : L"";
    TouchPropertyGridCtrl(this, FALSE);
}
void CMFCPropertyGridCtrl::SetListDelimiter(wchar_t c) {
    EnsurePropertyGridCtrlState(this).m_cListDelimeter = c;
    TouchPropertyGridCtrl(this, FALSE);
}
void CMFCPropertyGridCtrl::SetAlphabeticMode(BOOL bSet) {
    // Retail 0xcb0f0: insertion order remains authoritative.
    if (m_bAlphabeticMode == bSet) return;
    m_bAlphabeticMode = bSet; m_nVertScrollOffset = 0;
    SetCurSel(nullptr, TRUE);
    if (!m_hWnd) return;
    if (m_bAlphabeticMode) impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(this);
    RetailControlCall<void>(this, 94);
    ::RedrawWindow(m_hWnd, nullptr, nullptr, 0x105);
}
void CMFCPropertyGridCtrl::SetGroupNameFullWidth(BOOL bSet, BOOL bRedraw) {
    EnsurePropertyGridCtrlState(this).m_bGroupNameFullWidth = bSet ? TRUE : FALSE;
    if (bRedraw) {
        TouchPropertyGridCtrl(this, TRUE);
    }
}
int CMFCPropertyGridCtrl::GetTotalItems(BOOL bIncludeHidden) const {
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(this);
    if (!state) return 0;
    int count = 0;
    for (CMFCPropertyGridProperty* prop : state->m_lstProps) {
        count += CountPropertyGridItems(prop, bIncludeHidden);
    }
    return count;
}
int CMFCPropertyGridCtrl::CompareProps(const CMFCPropertyGridProperty* pProp1, const CMFCPropertyGridProperty* pProp2) const {
    if (pProp1 == pProp2) return 0;
    if (!pProp1) return -1;
    if (!pProp2) return 1;
    return pProp1->GetName().Compare(pProp2->GetName());
}
// Symbol: ?CloseColorPopup@CMFCPropertyGridCtrl@@UEAAXXZ
// Transcribed from retail entry RVA 0xcadc0 (mfc140u):
//     CMFCPropertyGridProperty* pSel = m_pSel;                              // +0x678
//     if (pSel != NULL && pSel->IsKindOf(RUNTIME_CLASS(CMFCPropertyGridColorProperty))) {
//         ((CMFCPropertyGridColorProperty*)pSel)->m_pPopup = NULL;          // +0x180
//         pSel->m_bButtonIsDown = FALSE;                                    // +0x64
//         pSel->Redraw();                                                   // ?Redraw@CMFCPropertyGridProperty@@ 0xc1730 (mfc140u)
//         if (pSel->m_pWndInPlace != NULL) pSel->m_pWndInPlace->SetFocus(); // +0x100
//     }
// DEVIATION: OpenMFC's colour property (CMFCPropertyGridColorProperty.cpp) does
// keep m_pPopup at retail +0x180, but only its ctor writes it (NULL; its
// OnClickButton is a stub), so the NULL store is omitted as a no-op; the base
// has no button-down flag, and no in-place edit window is ever created, so of
// the four statements only the Redraw has an effect here.
extern "C" void MS_ABI impl__CloseColorPopup_CMFCPropertyGridCtrl__UEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    CMFCPropertyGridProperty* pSel = CurSelOf(pThis);
    if (pSel == nullptr) return;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pSel, impl__GetThisClass_CMFCPropertyGridColorProperty__SAPEAUCRuntimeClass__XZ())) {
        return;
    }
    impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(pSel);
}

// Symbol: ?CreateBoldFont@CMFCPropertyGridCtrl@@IEAAXXZ
// Transcribed from retail entry RVA 0xc6c20 (mfc140u):
//     if (m_fontBold.GetSafeHandle() != NULL) m_fontBold.DeleteObject();        // +0x580 / +0x588
//     HFONT hFont = m_hFont != NULL ? m_hFont : (HFONT)::GetStockObject(DEFAULT_GUI_FONT);   // +0x578, 0x11
//     CFont* pFont = CFont::FromHandle(hFont);                                   // ?FromHandle@CGdiObject@@
//     LOGFONTW lf; memset(&lf, 0, sizeof(LOGFONTW) /* 0x5c in mfc140u; the ANSI twin uses LOGFONTA, 0x3c */);
//     pFont->GetLogFont(&lf);                                                    // ::GetObjectW(hFont, 0x5c, &lf)
//     lf.lfWeight = FW_BOLD;                                                     // 0x2bc at +0x10
//     m_fontBold.Attach(::CreateFontIndirectW(&lf));
// The CFont member has no OpenMFC home; the side table owns the HFONT directly
// (DeleteObject / CreateFontIndirectW on the handle), which is what CFont's
// DeleteObject / Attach reduce to.  The CGdiObject::FromHandle round trip is
// skipped: GetObject reads the same handle either way.
extern "C" void MS_ABI impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    CMFCPropertyGridCtrl& wnd = WndState(pThis);
    if (wnd.m_fontBold.m_hObject != nullptr) {
        ::DeleteObject(wnd.m_fontBold.m_hObject);
        wnd.m_fontBold.m_hObject = nullptr;
    }
    HFONT hFont = wnd.m_hFont != nullptr ? wnd.m_hFont : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    LOGFONTW lf;
    std::memset(&lf, 0, sizeof(lf));
    ::GetObjectW(hFont, sizeof(lf), &lf);
    lf.lfWeight = FW_BOLD;
    wnd.m_fontBold.m_hObject = ::CreateFontIndirectW(&lf);
}

static void GridHeaderWidths(CMFCPropertyGridCtrl* self, int clientWidth) {
    auto* header = RetailControlCall<CMFCHeaderCtrl*>(self, 91);
    HDITEMW item{}; item.mask = HDI_WIDTH; item.cxy = self->m_nLeftColumnWidth + 2;
    ::SendMessageW(header->m_hWnd, HDM_SETITEMW, 0, reinterpret_cast<LPARAM>(&item));
    item.cxy = clientWidth + 10;
    ::SendMessageW(header->m_hWnd, HDM_SETITEMW, 1, reinterpret_cast<LPARAM>(&item));
}

// Symbol: ?EnableHeaderCtrl@CMFCPropertyGridCtrl@@QEAAXHPEB_W0@Z
// Transcribed from retail entry RVA 0xc7b80 (mfc140u):
//     ENSURE(lpszLeftColumn != NULL && lpszRightColumn != NULL);   // AfxThrowInvalidArgException
//     if (m_pSel != NULL) RetailControlCall<int>(m_pSel, 16);                      // property vslot 16
//     m_bHeaderCtrl = bEnable;                                      // +0x548
//     if (bEnable) {
//         HDITEM hdItem; hdItem.mask = HDI_TEXT; hdItem.pszText = lpszLeftColumn; hdItem.cchTextMax = wcslen + 1;
//         GetHeaderCtrl().SetItem(0, &hdItem);                       // vslot 91 -> &m_wndHeader; HDM_SETITEM
//         hdItem.pszText = lpszRightColumn; ...; GetHeaderCtrl().SetItem(1, &hdItem);
//     }
//     AdjustLayout();                                               // vslot 94
//     RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);   // 0x105
extern "C" void MS_ABI impl__EnableHeaderCtrl_CMFCPropertyGridCtrl__QEAAXHPEB_W0_Z(
    CMFCPropertyGridCtrl* pThis, int bEnable, const wchar_t* lpszLeftColumn, const wchar_t* lpszRightColumn) {
    if (!pThis || lpszLeftColumn == nullptr || lpszRightColumn == nullptr) return;
    if (CMFCPropertyGridProperty* pSel = CurSelOf(pThis)) {
        RetailControlCall<int>(pSel, 16);
    }
    pThis->m_bHeaderCtrl = bEnable;
    if (bEnable) {
        HDITEMW item{};
        item.mask = HDI_TEXT;
        auto* header = RetailControlCall<CMFCHeaderCtrl*>(pThis, 91);
        item.pszText = const_cast<wchar_t*>(lpszLeftColumn);
        item.cchTextMax = static_cast<int>(std::wcslen(lpszLeftColumn)) + 1;
        ::SendMessageW(header->m_hWnd, HDM_SETITEMW, 0, reinterpret_cast<LPARAM>(&item));
        item.pszText = const_cast<wchar_t*>(lpszRightColumn);
        item.cchTextMax = static_cast<int>(std::wcslen(lpszRightColumn)) + 1;
        ::SendMessageW(header->m_hWnd, HDM_SETITEMW, 1, reinterpret_cast<LPARAM>(&item));
    }
    RetailControlCall<void>(pThis, 94);
    pThis->RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
}

// Symbol: ?GetScrollBarCtrl@CMFCPropertyGridCtrl@@UEBAPEAVCScrollBar@@H@Z
// Retail entry RVA 0xc9fb0 (mfc140u):
//     if (nBar == SB_HORZ) return NULL;
//     return m_wndScrollVert.GetSafeHwnd() != NULL ? &m_wndScrollVert : NULL;   // +0x460, +0x4a0
extern "C" CScrollBar* MS_ABI impl__GetScrollBarCtrl_CMFCPropertyGridCtrl__UEBAPEAVCScrollBar__H_Z(
    const CMFCPropertyGridCtrl* pThis, int nBar) {
    if (!pThis || nBar == SB_HORZ || !pThis->m_wndScrollVert.m_hWnd) return nullptr;
    return const_cast<CScrollBar*>(&pThis->m_wndScrollVert);
}

// Symbol: ?InitHeader@CMFCPropertyGridCtrl@@UEAAXXZ
// Retail entry RVA 0xc66c0 (mfc140u):
//     CRect rectDummy; rectDummy.SetRectEmpty();
//     GetHeaderCtrl().Create(WS_CHILD | WS_VISIBLE, rectDummy, this, 1);   // vslot 91 -> +0x208; CWnd vslot 91
extern "C" void MS_ABI impl__InitHeader_CMFCPropertyGridCtrl__UEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    CRect rect(0, 0, 0, 0);
    auto* header = RetailControlCall<CMFCHeaderCtrl*>(pThis, 91);
    RetailControlCall<int>(header, 91, DWORD(WS_CHILD | WS_VISIBLE), &rect, static_cast<CWnd*>(pThis), UINT(1));
}

// Symbol: ?OnCancelMode@CMFCPropertyGridCtrl@@IEAAXXZ
// Transcribed from retail entry RVA 0xc9a80 (mfc140u):
//     if (m_bTracking) {                                                   // +0x5f0
//         TrackHeader(-1); m_bTracking = FALSE;
//         if (::GetCapture() == m_hWnd) ::ReleaseCapture();
//     }
//     if (m_bTrackingDescr) {                                              // +0x5f4
//         TrackDescr(INT_MIN /* 0x80000000 */); m_bTrackingDescr = FALSE;
//         if (::GetCapture() == m_hWnd) ::ReleaseCapture();
//     }
//     if (::GetCapture() == m_hWnd) ::ReleaseCapture();
//     m_IPToolTip.Deactivate();                                            // +0x348
//     EndEditItem(TRUE);                                                   // vslot 100
//     CWnd::OnCancelMode();  -> tail-jump to ?Default@CWnd@@
// DEVIATIONS: m_IPToolTip has no OpenMFC member; its Deactivate is skipped.
// This implementation also returns for a NULL pThis, which retail assumes valid.
extern "C" void MS_ABI impl__OnCancelMode_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    CMFCPropertyGridCtrl& wnd = WndState(pThis);
    if (wnd.m_bTracking) {
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, -1);
        wnd.m_bTracking = FALSE;
        if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
    }
    if (wnd.m_bTrackingDescr) {
        impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, INT_MIN);
        wnd.m_bTrackingDescr = FALSE;
        if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
    }
    if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
    impl__Deactivate_CMFCPropertyGridToolTipCtrl__QEAAXXZ(&pThis->m_IPToolTip);
    RetailControlCall<int>(pThis, 100 , TRUE);
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnChar@CMFCPropertyGridCtrl@@IEAAXIII@Z
// Transcribed from retail entry RVA 0xcabf0 (mfc140u):
//     CWnd::OnChar(...);  -> ?Default@CWnd@@
//     if (m_pSel != NULL && m_pSel->m_bEnabled) {                         // +0x678, +0x78
//         if (EditItem(m_pSel, NULL)) m_pSel->PushChar(nChar);             // grid vslot 98, property vslot 23
//     }
// nRepCnt / nFlags are not read by retail.
extern "C" void MS_ABI impl__OnChar_CMFCPropertyGridCtrl__IEAAXIII_Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    (void)nRepCnt; (void)nFlags;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    CMFCPropertyGridProperty* pSel = CurSelOf(pThis);
    if (pSel != nullptr && pSel->IsEnabled()) {
        if (RetailControlCall<int>(pThis, 98 , pSel, nullptr)) {
            RetailControlCall<int>(CurSelOf(pThis), 23 , nChar);
        }
    }
}

// Symbol: ?OnClickButton@CMFCPropertyGridCtrl@@UEAAXVCPoint@@@Z
// Transcribed from retail entry RVA 0xc8fd0 (mfc140u):
//     if (RetailControlCall<int>(m_pSel, 12)) {                              // property vslot 12 (no NULL test in retail)
//         CString strPrev = RetailControlString(m_pSel, 11);             // vslot 11
//         CWaitCursor wait;                                       // AfxGetModuleState()->m_pCurrentWinApp->BeginWaitCursor()
//         m_pSel->OnClickButton(point);                           // vslot 17
//         if (strPrev != RetailControlString(m_pSel, 11)) OnPropertyChanged(m_pSel);   // wcscmp; grid vslot 95
//     }
// NULL pThis and m_pSel guards are added; retail assumes a valid this pointer
// and dereferences m_pSel without checking it. DEVIATION: the property click is
// routed through OpenMFC's base-property impl__ thunk, so derived property
// OnClickButton overrides (e.g. color/file/font dialogs) are not dispatched.
// This class declaration has no compatible property vslot for that override.
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridCtrl__UEAAXVCPoint___Z(CMFCPropertyGridCtrl* pThis, CPoint point) {
    if (!pThis) return;
    CMFCPropertyGridProperty* pSel = CurSelOf(pThis);
    if (pSel == nullptr) return;
    if (!RetailControlCall<int>(pSel, 12)) return;
    ClickButtonAndNotify(pThis, pSel, point);   // strPrev / CWaitCursor / click / compare
}

// Symbol: ?OnCloseCombo@CMFCPropertyGridCtrl@@IEAAXXZ
// Transcribed from retail entry RVA 0xcae50 (mfc140u):
//     if (m_pSel != NULL) RetailControlCall<void>(m_pSel, 21);     // property vslot 21
extern "C" void MS_ABI impl__OnCloseCombo_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    if (CMFCPropertyGridProperty* pSel = CurSelOf(pThis)) {
        RetailControlCall<void>(pSel, 21);
    }
}

// Retail mfc140u RVA 0xcaf50.
// Symbol: ?OnComboKillFocus@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnComboKillFocus_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto* property = pThis->m_pSel;
    if (!property || !property->m_pWndCombo || !property->m_bEnabled) return;
    if (::IsChild(pThis->m_hWnd, ::GetFocus())) return;
    if (!RetailControlCall<BOOL>(pThis, 100, TRUE)) ::SetFocus(pThis->m_pSel->m_pWndCombo->m_hWnd);
    else impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(pThis, CWnd::FromHandle(::GetFocus()));
}

// Symbol: ?OnCreate@CMFCPropertyGridCtrl@@IEAAHPEAUtagCREATESTRUCTW@@@Z
// Transcribed from retail entry RVA 0xc6350 (mfc140u):
//     if (CWnd::OnCreate(lpCreateStruct) == -1) return -1;   // ?Default@CWnd@@, `cmp $-1,%eax`
//     Init();                                                // grid vslot 104
//     return 0;
// lpCreateStruct is never read by retail.
extern "C" int MS_ABI impl__OnCreate_CMFCPropertyGridCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCPropertyGridCtrl* pThis, CREATESTRUCTW* lpCreateStruct) {
    (void)lpCreateStruct;
    if (!pThis) return -1;
    if (static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis)) == -1) return -1;
    RetailControlCall<void>(pThis, 104);
    return 0;
}

// Symbol: ?OnCtlColor@CMFCPropertyGridCtrl@@IEAAPEAUHBRUSH__@@PEAVCDC@@PEAVCWnd@@I@Z
// Transcribed from retail entry RVA 0xcac60 (mfc140u):
//     LRESULT lResult;
//     HBRUSH hbr = pWnd->SendChildNotifyLastMsg(&lResult) ? (HBRUSH)lResult : (HBRUSH)Default();
//     if (m_pSel != NULL) {                                                    // +0x678
//         HWND hWnd     = pWnd != NULL ? pWnd->m_hWnd : NULL;
//         HWND hInPlace = m_pSel->m_pWndInPlace != NULL ? m_pSel->m_pWndInPlace->m_hWnd : NULL;   // +0x100
//         if (hWnd == hInPlace) {
//             HBRUSH hbrProp = m_pSel->OnCtlColor(pDC, nCtlColor);           // property vslot 34
//             if (hbrProp != NULL) hbr = hbrProp;
//         }
//     }
//     return hbr;
// Retail calls SendChildNotifyLastMsg through pWnd without a NULL test; a guard
// is added.  DEVIATION: OpenMFC never creates an in-place edit window, so
// hInPlace is always NULL here and the property's OnCtlColor is consulted only
// when pWnd is NULL (the same comparison retail makes with m_pWndInPlace == NULL).
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCPropertyGridCtrl__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, CWnd* pWnd, unsigned int nCtlColor) {
    if (!pThis) return nullptr;
    LONGLONG lResult = 0;
    HBRUSH hbr = nullptr;
    if (pWnd != nullptr && impl__SendChildNotifyLastMsg_CWnd__QEAAHPEA_J_Z(pWnd, &lResult)) {
        hbr = reinterpret_cast<HBRUSH>(lResult);
    } else {
        hbr = reinterpret_cast<HBRUSH>(impl__Default_CWnd__IEAA_JXZ(pThis));
    }
    CMFCPropertyGridProperty* pSel = CurSelOf(pThis);
    if (pSel != nullptr) {
        const HWND hWnd = pWnd != nullptr ? pWnd->m_hWnd : nullptr;
        const HWND hInPlace = pSel->m_pWndInPlace ? pSel->m_pWndInPlace->m_hWnd : nullptr;
        if (hWnd == hInPlace) {
            HBRUSH hbrProp = RetailControlCall<HBRUSH>(pSel, 34 , pDC, nCtlColor);
            if (hbrProp != nullptr) hbr = hbrProp;
        }
    }
    return hbr;
}

// Symbol: ?OnDestroy@CMFCPropertyGridCtrl@@IEAAXXZ
// Transcribed from retail entry RVA 0xcb210 (mfc140u):
//     while (!m_lstProps.IsEmpty()) {                                 // +0x620 m_nCount
//         CMFCPropertyGridProperty* pProp = m_lstProps.RemoveHead();  // CList::RemoveHead helper 0xcc2a4 (mfc140u)
//         if (pProp != NULL) delete pProp;                            // vslot 1, flag 1
//     }
//     m_pSel = NULL;                                                  // +0x678
//     m_IPToolTip.DestroyWindow();                                    // +0x348, CWnd vslot 26
//     m_ToolTip.DestroyWindow();                                      // +0x0e8
//     CWnd::OnDestroy();  -> tail-jump to ?OnDestroy@CWnd@@
// The property list lives in CMFCPropertyGridCtrl; each property is detached
// from the side tables (SetPropertyGridOwnerRecursive(NULL), as RemoveAll above
// does) before delete. DEVIATIONS: neither tooltip has an OpenMFC member; their
// DestroyWindow calls are skipped, and this body returns for NULL pThis although
// retail assumes a valid object.
extern "C" void MS_ABI impl__OnDestroy_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    if (CMFCPropertyGridCtrl* state = FindMutablePropertyGridCtrlState(pThis)) {
        while (!state->m_lstProps.empty()) {
            CMFCPropertyGridProperty* pProp = state->m_lstProps.front();
            state->m_lstProps.erase(state->m_lstProps.begin());
            if (pProp != nullptr) {
                SetPropertyGridOwnerRecursive(pProp, nullptr);
                delete pProp;
            }
        }
        state->m_pSel = nullptr;
    }
    RetailControlCall<int>(&pThis->m_IPToolTip, 26);
    RetailControlCall<int>(&pThis->m_ToolTip, 26);
    impl__OnDestroy_CWnd__IEAAXXZ(pThis);
}

// Symbol: ?OnDrawBorder@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@@Z
// Retail: mfc140u ordinal 9291 resolves through the export address table to RVA
// 0x27d0, the shared `ret` body (ICF-folded, which is why the RVA symbol map
// lists it under another name); grid vftable slot 107 holds the same address.
// The retail method is empty, so this body is the complete transcription.
extern "C" void MS_ABI impl__OnDrawBorder_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    (void)pThis; (void)pDC;
}

// Symbol: ?OnDrawDescription@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@VCRect@@@Z
// Transcribed from retail entry RVA 0xc7250 (mfc140u):
//     if (m_clrDescriptionBackground != (COLORREF)-1) {                       // +0x694
//         CBrush br(m_clrDescriptionBackground); ::FillRect(pDC->m_hDC, &rect, br);
//     } else {
//         ::FillRect(pDC->m_hDC, &rect, m_bControlBarColors ? afxGlobalData.brBarFace : afxGlobalData.brBtnFace);  // +0x5fc; +0x120 / +0x0b0
//     }
//     rect.top += 4;
//     COLORREF clrLine = m_bControlBarColors ? afxGlobalData.clrBarShadow : afxGlobalData.clrBtnShadow;   // +0x64 / +0x2c
//     pDC->Draw3dRect(&rect, clrLine, clrLine);
//     if (m_pSel != NULL) {                                                   // +0x678
//         ::InflateRect(&rect, -4, -4);
//         COLORREF clrTextOld = (COLORREF)-1;
//         if (m_clrDescriptionText != (COLORREF)-1) clrTextOld = pDC->SetTextColor(m_clrDescriptionText);   // +0x698; CDC vslot 14
//         m_pSel->OnDrawDescription(pDC, rect);                                // property vslot 10
//         if (clrTextOld == (COLORREF)-1) pDC->SetTextColor((COLORREF)-1);    // sic: `cmp $-1,%ebp; jne end; SetTextColor(-1)`
//     }
// The last statement is what retail does (the restore condition is inverted, so
// a custom text colour is never restored and SetTextColor(CLR_INVALID) is a
// no-op); it is transcribed as-is.  m_clrDescriptionBackground / Text are
// (&state->m_clrBackground)[4] / [5] (the +0x684.. array in SetCustomColors order);
// note that side table defaults them to real colours rather than retail's -1,
// so the afxGlobalData branch is only reached after SetCustomColors(..., -1, ...).
// DEVIATION: OpenMFC's afxGlobalData blob is zero-filled, so when a brush /
// colour slot is empty the system value UpdateSysColors would have put there is
// used (GetSysColorBrush(COLOR_BTNFACE), GetSysColor(COLOR_BTNSHADOW)) instead
// of a NULL brush / black line. This body also adds NULL pThis/pDC/HDC guards;
// retail dereferences its arguments. Also, the sibling property-description thunk
// currently draws GetNameTooltip() (the property's name), not m_strDescr; this
// call therefore does not render retail's description text. m_strDescr is
// protected with no public getter in the OpenMFC declaration, so this unit has
// no safe supported way to retrieve it. The thunk also cannot dispatch retail's
// property vslot-10 override.
// Substitutions: the temporary CBrush (??0CBrush@@QEAA@K@Z, RVA 0x2a4060
// mfc140u) is a CreateSolidBrush/DeleteObject pair (retail's ctor throws if
// creation fails; here FillRect just gets a NULL brush); CDC::Draw3dRect(LPCRECT,
// ...) (RVA 0x2a5bc0 mfc140u, a direct call) is Draw3dRectHdc above, drawing on
// m_hDC as retail's FillSolidRect-based body does.  DEVIATION: the two CDC
// vslot-14 SetTextColor calls are ::SetTextColor on m_hDC only.  Retail's base
// ?SetTextColor@CDC@@UEAAKK@Z (ordinal 13679, RVA 0x2a2960 mfc140u) applies the
// colour to m_hDC when it differs from m_hAttribDC and then to m_hAttribDC
// (+0x10) when that is non-NULL, so for a DC whose attribute handle differs
// (metafile / print-preview DCs) retail also recolours m_hAttribDC and this body
// does not; and a SetTextColor override in a CDC subclass is not honoured.
extern "C" void MS_ABI impl__OnDrawDescription_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, CRect rect) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    const HDC hdc = pDC->GetSafeHdc();
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(pThis);
    const COLORREF clrDescrBack = state ? (&state->m_clrBackground)[4] : static_cast<COLORREF>(-1);
    const COLORREF clrDescrText = state ? (&state->m_clrBackground)[5] : static_cast<COLORREF>(-1);
    const BOOL bControlBarColors = WndState(pThis).m_bControlBarColors;

    RECT rc = NativeRect(rect);
    if (clrDescrBack != static_cast<COLORREF>(-1)) {
        HBRUSH hbr = ::CreateSolidBrush(clrDescrBack);
        ::FillRect(hdc, &rc, hbr);
        ::DeleteObject(hbr);
    } else {
        EnsureGlobalDataInitialized();
        HBRUSH hbr = static_cast<HBRUSH>(GlobalDataPtr(bControlBarColors ? kGlobalDataBrBarFace : kGlobalDataBrBtnFace));
        if (hbr == nullptr) hbr = ::GetSysColorBrush(COLOR_BTNFACE);
        ::FillRect(hdc, &rc, hbr);
    }

    rect.top += 4;
    EnsureGlobalDataInitialized();
    COLORREF clrLine = static_cast<COLORREF>(GlobalDataInt(bControlBarColors ? kGlobalDataClrBarShadow : kGlobalDataClrBtnShadow));
    if (clrLine == 0) clrLine = ::GetSysColor(COLOR_BTNSHADOW);   // slot never filled (see DEVIATION above)
    Draw3dRectHdc(hdc, rect, clrLine, clrLine);

    CMFCPropertyGridProperty* pSel = CurSelOf(pThis);
    if (pSel != nullptr) {
        rect.InflateRect(-4, -4);
        COLORREF clrTextOld = static_cast<COLORREF>(-1);
        if (clrDescrText != static_cast<COLORREF>(-1)) {
            clrTextOld = ::SetTextColor(hdc, clrDescrText);
        }
        RetailControlCall<void>(pSel, 10 , pDC, rect);
        if (clrTextOld == static_cast<COLORREF>(-1)) {
            ::SetTextColor(hdc, static_cast<COLORREF>(-1));
        }
    }
}

// Retail mfc140u RVA 0xcae80.
// Symbol: ?OnEditKillFocus@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditKillFocus_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto* property = pThis->m_pSel;
    if (!property || !property->m_bInPlaceEdit || !property->m_bEnabled) return;
    if (::IsChild(pThis->m_hWnd, ::GetFocus())) return;
    if (!RetailControlCall<BOOL>(property, 38)) return;
    if (!RetailControlCall<BOOL>(pThis, 100, TRUE)) ::SetFocus(pThis->m_pSel->m_pWndInPlace->m_hWnd);
    else impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(pThis, CWnd::FromHandle(::GetFocus()));
}

// Symbol: ?OnEraseBkgnd@CMFCPropertyGridCtrl@@IEAAHPEAVCDC@@@Z
// Retail: mfc140u ordinal 9767 resolves through the export address table to RVA
// 0x3a60, the shared `mov eax,1; ret` body (ICF-folded).  The handler returns
// TRUE without touching the DC: the background is painted by OnDraw.
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCPropertyGridCtrl__IEAAHPEAVCDC___Z(CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    (void)pThis; (void)pDC;
    return TRUE;
}

// Symbol: ?OnGetDlgCode@CMFCPropertyGridCtrl@@IEAAIXZ
// Retail entry RVA 0xc9c50 (mfc140u): `mov $0x81,%eax; ret` ==
// DLGC_WANTARROWS | DLGC_WANTCHARS.
extern "C" unsigned int MS_ABI impl__OnGetDlgCode_CMFCPropertyGridCtrl__IEAAIXZ(CMFCPropertyGridCtrl* pThis) {
    (void)pThis;
    return DLGC_WANTARROWS | DLGC_WANTCHARS;
}

// Symbol: ?OnGetFont@CMFCPropertyGridCtrl@@IEAAPEAUHFONT__@@XZ
// Transcribed from retail entry RVA 0xc6c00 (mfc140u):
//     return m_hFont != NULL ? m_hFont : (HFONT)::GetStockObject(DEFAULT_GUI_FONT);   // +0x578, 0x11
extern "C" HFONT MS_ABI impl__OnGetFont_CMFCPropertyGridCtrl__IEAAPEAUHFONT____XZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    const HFONT hFont = WndState(pThis).m_hFont;
    return hFont != nullptr ? hFont : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
}

// Symbol: ?OnGetObject@CMFCPropertyGridCtrl@@IEAA_J_K_J@Z
// Transcribed from retail entry RVA 0xcb980 (mfc140u):
//     <afxGlobalData init gate>
//     if (afxGlobalData.<+0x278> != 0) return CWnd::OnGetObject(wParam, lParam);   // ?OnGetObject@CWnd@@
//     return 0;
extern "C" __int64 MS_ABI impl__OnGetObject_CMFCPropertyGridCtrl__IEAA_J_K_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis) return 0;
    EnsureGlobalDataInitialized();
    if (GlobalDataInt(kGlobalDataAccessibility) != 0) {
        return impl__OnGetObject_CWnd__IEAA_J_K_J_Z(pThis, wParam, lParam);
    }
    return 0;
}

// Symbol: ?OnHeaderEndTrack@CMFCPropertyGridCtrl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
// Transcribed from retail entry RVA 0xc7d30 (mfc140u):
//     TrackHeader(-1);
//     *pResult = 0;
// pNMHDR is not read by retail.
extern "C" void MS_ABI impl__OnHeaderEndTrack_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, NMHDR* pNMHDR, LRESULT* pResult) {
    (void)pNMHDR;
    if (pThis) impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, -1);
    if (pResult) *pResult = 0;
}

// Symbol: ?OnHeaderItemChanged@CMFCPropertyGridCtrl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
// Transcribed from retail entry RVA 0xc7a30 (mfc140u):
//     ENSURE(pNMHDR != NULL);
//     if (((NMHEADER*)pNMHDR)->iItem == 0) {                                   // +0x18
//         HDITEM hdItem; hdItem.mask = HDI_WIDTH;
//         GetHeaderCtrl().GetItem(0, &hdItem);                                 // vslot 91; HDM_GETITEM
//         CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);
//         m_nLeftColumnWidth = min(max(m_nRowHeight, hdItem.cxy - 2),          // +0x5c0, +0x5bc
//                                  rectClient.Width() - ::GetSystemMetrics(SM_CXHSCROLL) - 5);   // 0x15
//         ReposProperties();
//         ::InvalidateRect(m_hWnd, &m_rectList, TRUE);                         // +0x590
//         ::UpdateWindow(m_hWnd);
//     }
//     *pResult = 0;
// DEVIATION: OpenMFC has no m_wndHeader, so HDM_GETITEM is sent to the header
// that raised the notification (pNMHDR->hwndFrom), which is that member in
// retail; the ENSURE is an early return, and m_rectList is the list rect above.
extern "C" void MS_ABI impl__OnHeaderItemChanged_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, NMHDR* pNMHDR, LRESULT* pResult) {
    if (!pThis || pNMHDR == nullptr) return;
    const NMHEADERW* pNMHeader = reinterpret_cast<const NMHEADERW*>(pNMHDR);
    if (pNMHeader->iItem == 0) {
        HDITEMW hdItem;
        std::memset(&hdItem, 0, sizeof(hdItem));
        hdItem.mask = HDI_WIDTH;
        if (pNMHDR->hwndFrom != nullptr) {
            ::SendMessageW(pNMHDR->hwndFrom, HDM_GETITEMW, 0, reinterpret_cast<LPARAM>(&hdItem));
        }
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(pThis->m_hWnd, &rectClient);
        CMFCPropertyGridCtrl& wnd = WndState(pThis);
        const int nMaxWidth = static_cast<int>(rectClient.right - rectClient.left) - ::GetSystemMetrics(SM_CXHSCROLL) - 5;
        wnd.m_nLeftColumnWidth = std::min(std::max(wnd.m_nRowHeight, hdItem.cxy - 2), nMaxWidth);
        impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
        const RECT rcList = NativeRect(ListRectOf(pThis));
        ::InvalidateRect(pThis->m_hWnd, &rcList, TRUE);
        ::UpdateWindow(pThis->m_hWnd);
    }
    if (pResult) *pResult = 0;
}

// Symbol: ?OnHeaderTrack@CMFCPropertyGridCtrl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
// Transcribed from retail entry RVA 0xc7cd0 (mfc140u):
//     ENSURE(pNMHDR != NULL);
//     HDITEM* pItem = ((NMHEADER*)pNMHDR)->pitem;                       // +0x20
//     pItem->cxy = min(pItem->cxy, m_rectList.Width());                 // +0x590 / +0x598
//     TrackHeader(pItem->cxy);
//     *pResult = 0;
// The ENSURE is an early return; a NULL pitem guard is added (retail has none).
extern "C" void MS_ABI impl__OnHeaderTrack_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, NMHDR* pNMHDR, LRESULT* pResult) {
    if (!pThis || pNMHDR == nullptr) return;
    HDITEMW* pItem = reinterpret_cast<NMHEADERW*>(pNMHDR)->pitem;
    if (pItem != nullptr) {
        pItem->cxy = std::min(pItem->cxy, ListRectOf(pThis).Width());
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, pItem->cxy);
    }
    if (pResult) *pResult = 0;
}

// Symbol: ?OnInitControl@CMFCPropertyGridCtrl@@IEAA_J_K_J@Z
// Transcribed from retail entry RVA 0xcc070 (mfc140u).  wParam is the byte
// count and lParam the UTF-8 initialisation string (the dialog-editor control
// properties); every key is a literal in the image:
//     CString strDst; CMFCControlContainer::UTF8ToString((LPCSTR)lParam, strDst, (int)wParam);
//     CTagManager tagManager(strDst);
//     BOOL bDescriptionArea = TRUE;
//     if (ReadBoolProp(tagManager, L"MFCPropertyGrid_DescriptionArea", bDescriptionArea)) EnableDescriptionArea(bDescriptionArea);
//     CString strDescriptionRows;
//     if (tagManager.ExcludeTag(L"MFCPropertyGrid_DescriptionRows", strDescriptionRows) && !strDescriptionRows.IsEmpty()) {
//         int nRows = _wtoi(strDescriptionRows); if (nRows >= 0) SetDescriptionRows(nRows);
//     }
//     BOOL bHeaderCtrl = TRUE;
//     if (ReadBoolProp(tagManager, L"MFCPropertyGrid_HeaderCtrl", bHeaderCtrl)) EnableHeaderCtrl(bHeaderCtrl, L"Property", L"Value");
//     BOOL bAlphabeticMode = FALSE;
//     if (ReadBoolProp(tagManager, L"MFCPropertyGrid_AlphabeticMode", bAlphabeticMode)) SetAlphabeticMode(bAlphabeticMode);
//     BOOL bModifiedProperties = TRUE;
//     if (ReadBoolProp(tagManager, L"MFCPropertyGrid_ModifiedProperties", bModifiedProperties)) {
//         m_bMarkModifiedProperties = bModifiedProperties;                   // +0x55c
//         if (m_hWnd != NULL) RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
//     }
//     BOOL bVSDotNetLook = TRUE;
//     if (ReadBoolProp(tagManager, L"MFCPropertyGrid_VSDotNetLook", bVSDotNetLook)) SetVSDotNetLook(bVSDotNetLook);
//     return 0;
// CTagManager exists here only as its impl__ thunks over a side table keyed by
// the object address, so it is built in raw storage and torn down through the
// matching thunk (neither dispatches a virtual).
extern "C" __int64 MS_ABI impl__OnInitControl_CMFCPropertyGridCtrl__IEAA_J_K_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned __int64 wParam, __int64 lParam) {
    if (!pThis) return 0;
    CString strDst;
    impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
        reinterpret_cast<const char*>(lParam), &strDst, static_cast<int>(wParam));

    alignas(void*) unsigned char tagStorage[sizeof(CTagManager)] = {};
    void* pTagManager = tagStorage;
    impl___0CTagManager__QEAA_PEB_W_Z(pTagManager, static_cast<const wchar_t*>(strDst));

    int bDescriptionArea = TRUE;
    if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(pTagManager, L"MFCPropertyGrid_DescriptionArea", &bDescriptionArea)) {
        impl__EnableDescriptionArea_CMFCPropertyGridCtrl__QEAAXH_Z(pThis, bDescriptionArea);
    }

    CString strDescriptionRows;
    if (impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
            pTagManager, L"MFCPropertyGrid_DescriptionRows", &strDescriptionRows, TRUE) &&
        !strDescriptionRows.IsEmpty()) {
        const int nRows = static_cast<int>(::wcstol(static_cast<const wchar_t*>(strDescriptionRows), nullptr, 10));
        if (nRows >= 0) pThis->SetDescriptionRows(nRows);
    }

    int bHeaderCtrl = TRUE;
    if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(pTagManager, L"MFCPropertyGrid_HeaderCtrl", &bHeaderCtrl)) {
        impl__EnableHeaderCtrl_CMFCPropertyGridCtrl__QEAAXHPEB_W0_Z(pThis, bHeaderCtrl, L"Property", L"Value");
    }

    int bAlphabeticMode = FALSE;
    if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(pTagManager, L"MFCPropertyGrid_AlphabeticMode", &bAlphabeticMode)) {
        pThis->SetAlphabeticMode(bAlphabeticMode);
    }

    int bModifiedProperties = TRUE;
    if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(pTagManager, L"MFCPropertyGrid_ModifiedProperties", &bModifiedProperties)) {
        WndState(pThis).m_bMarkModifiedProperties = bModifiedProperties ? TRUE : FALSE;
        if (pThis->m_hWnd != nullptr) {
            pThis->RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
        }
    }

    int bVSDotNetLook = TRUE;
    if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(pTagManager, L"MFCPropertyGrid_VSDotNetLook", &bVSDotNetLook)) {
        impl__SetVSDotNetLook_CMFCPropertyGridCtrl__QEAAXH_Z(pThis, bVSDotNetLook);
    }

    impl___1CTagManager__UEAA_XZ(pTagManager);
    return 0;
}

// Symbol: ?OnKeyDown@CMFCPropertyGridCtrl@@IEAAXIII@Z
// Transcribed from retail entry RVA 0xca3c0 (mfc140u); nRepCnt / nFlags are not read.
//     if (m_lstProps.IsEmpty()) { CWnd::OnKeyDown(); return; }                // +0x620; ?Default@CWnd@@
//     switch (nChar) {
//     case VK_LEFT:
//         if (::GetAsyncKeyState(VK_CONTROL) & 0x8000) {
//             BOOL bSave = <+0x604>; <+0x604> = TRUE; TrackHeader(m_nLeftColumnWidth - 5); <+0x604> = bSave; return;
//         }
//         if (m_pSel != NULL && m_pSel->m_bGroup && m_pSel->m_bExpanded) { m_pSel->Expand(FALSE); return; }   // +0x70, +0x74
//         /* fall through to VK_UP */
//     case VK_UP:
//         if (m_pSel == NULL) goto SelectFirst;
//         pProp = HitTest(CPoint(m_pSel->m_Rect.right - 1, m_pSel->m_Rect.top - 2), NULL, TRUE); goto SelectHit;
//     case VK_RIGHT:
//         if (Ctrl) { <+0x604> forced as above around TrackHeader(m_nLeftColumnWidth + 5); return; }
//         if (m_pSel != NULL && m_pSel->m_bGroup && !m_pSel->m_bExpanded) { m_pSel->Expand(TRUE); return; }
//         /* fall through to VK_DOWN */
//     case VK_DOWN:
//         if (m_pSel == NULL) goto SelectFirst;
//         if ((::GetAsyncKeyState(VK_MENU) & 0x8000) && nChar == VK_DOWN) {      // Alt+Down
//             CString strPrev = RetailControlString(m_pSel, 11); CWaitCursor wait;
//             m_pSel->OnClickButton(CPoint(-1, -1));
//             if (strPrev != RetailControlString(m_pSel, 11)) OnPropertyChanged(m_pSel);
//             return;
//         }
//         pProp = HitTest(CPoint(m_pSel->m_Rect.right - 1, m_pSel->m_Rect.bottom + 2), NULL, TRUE);
//     SelectHit:
//         if (pProp != NULL) { SetCurSel(pProp, TRUE); EnsureVisible(pProp, FALSE); }
//         return;
//     case VK_PRIOR:
//         if (m_pSel == NULL || m_nVertScrollPage == 0) goto Home;                 // +0x5cc
//         EnsureVisible(m_pSel, FALSE);
//         pProp = HitTest(CPoint(m_pSel->m_Rect.right - 1, m_pSel->m_Rect.top - m_nRowHeight * m_nVertScrollPage), NULL, TRUE);
//         if (pProp == NULL) goto Home;
//         SetCurSel(pProp, TRUE); OnVScroll(SB_PAGEUP, 0, NULL); return;
//     case VK_NEXT:
//         if (m_pSel == NULL) goto SelectFirstPage;
//         if (m_nVertScrollPage == 0) goto End;
//         EnsureVisible(m_pSel, FALSE);
//         pProp = HitTest(CPoint(m_pSel->m_Rect.right - 1, m_pSel->m_Rect.top + m_nRowHeight * m_nVertScrollPage), NULL, TRUE);
//         if (pProp == NULL) goto End;
//         SetCurSel(pProp, TRUE); OnVScroll(SB_PAGEDOWN, 0, NULL); return;
//     case VK_HOME: Home:
//     SelectFirst / SelectFirstPage:
//         pProp = (m_bAlphabeticMode ? m_lstTerminalProps : m_lstProps).GetHead();  // +0x554; +0x648 / +0x610 (ENSURE non-empty)
//         SetCurSel(pProp, TRUE); OnVScroll(SB_TOP, 0, NULL); return;
//     case VK_END: End:
//         pProp = (m_bAlphabeticMode ? m_lstTerminalProps : m_lstProps).GetTail();  // +0x650 / +0x618
//         while (pProp->m_bExpanded && !pProp->m_lstSubItems.IsEmpty()) pProp = pProp->m_lstSubItems.GetTail();   // +0x140, +0x138
//         SetCurSel(pProp, TRUE); OnVScroll(SB_BOTTOM, 0, NULL); return;
//     case VK_ADD:      if (m_pSel && m_pSel->m_bGroup && !m_pSel->m_bExpanded && !m_pSel->m_bInPlaceEdit) m_pSel->Expand(TRUE);  return;   // +0x6c
//     case VK_SUBTRACT: if (m_pSel && m_pSel->m_bGroup &&  m_pSel->m_bExpanded && !m_pSel->m_bInPlaceEdit) m_pSel->Expand(FALSE); return;
//     case VK_F4:
//         if (m_pSel == NULL || !m_pSel->m_bEnabled || !EditItem(m_pSel, NULL)) break;   // -> Default()
//         if (m_pSel->m_dwFlags & AFX_PROP_HAS_BUTTON) { strPrev/OnClickButton(CPoint(-1,-1))/OnPropertyChanged as for Alt+Down }   // +0x40 bit 2
//         return;
//     default: CWnd::OnKeyDown(); return;
//     }
extern "C" void MS_ABI impl__OnKeyDown_CMFCPropertyGridCtrl__IEAAXIII_Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    (void)nRepCnt; (void)nFlags;
    if (!pThis) return;
    const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(pThis);
    if (state == nullptr || state->m_lstProps.empty()) {
        impl__Default_CWnd__IEAA_JXZ(pThis);
        return;
    }
    CMFCPropertyGridCtrl& wnd = WndState(pThis);
    CMFCPropertyGridProperty* pSel = state->m_pSel;

    const auto& navigation = state->m_bAlphabeticMode ? state->m_lstTerminalProps : state->m_lstProps;
    auto selectFirst = [&]() {
        if (navigation.empty()) return;
        CMFCPropertyGridProperty* pFirst = navigation.front();
        if (pFirst == nullptr) return;
        pThis->SetCurSel(pFirst, TRUE);
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_TOP, 0, nullptr);
    };
    auto selectLast = [&]() {
        if (navigation.empty()) return;
        CMFCPropertyGridProperty* pLast = navigation.back();
        if (pLast == nullptr) return;
        for (;;) {
            const CMFCPropertyGridProperty* propState = FindPropertyGridPropertyState(pLast);
            if (!pLast->IsExpanded() || propState == nullptr || propState->m_lstSubItems.empty()) break;
            pLast = propState->m_lstSubItems.back();
        }
        pThis->SetCurSel(pLast, TRUE);
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_BOTTOM, 0, nullptr);
    };
    // The visible item `delta` rows away from m_pSel, or NULL: what retail's
    // HitTest 2px above / below m_pSel->m_Rect (or one page away) resolves to.
    auto neighbourAt = [&](int delta) -> CMFCPropertyGridProperty* {
        if (!pSel) return nullptr;
        int y = delta == -1 ? pSel->m_Rect.top - 2 : delta == 1 ? pSel->m_Rect.bottom + 2 : pSel->m_Rect.top + delta * wnd.m_nRowHeight;
        return impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, CPoint(pSel->m_Rect.right - 1, y), nullptr, TRUE);
    };
    auto selectNeighbour = [&](int delta) {
        CMFCPropertyGridProperty* pProp = neighbourAt(delta);
        if (pProp == nullptr) return;
        pThis->SetCurSel(pProp, TRUE);
        impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, pProp, FALSE);
    };
    auto clickButtonAtMinusOne = [&]() {
        ClickButtonAndNotify(pThis, pSel, CPoint(-1, -1));   // strPrev / CWaitCursor / click / compare
    };
    auto trackHeaderWithContext = [&](int nOffset) {
        const BOOL bSave = wnd.m_bShowDragContext;
        wnd.m_bShowDragContext = TRUE;
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, nOffset);
        wnd.m_bShowDragContext = bSave;
    };

    switch (nChar) {
    case VK_LEFT:
        if (::GetAsyncKeyState(VK_CONTROL) & 0x8000) {
            trackHeaderWithContext(wnd.m_nLeftColumnWidth - 5);
            return;
        }
        if (pSel != nullptr && IsGroupOf(pSel) && pSel->IsExpanded()) {
            pSel->Expand(FALSE);
            return;
        }
        /* fall through: retail continues into the VK_UP arm */
    case VK_UP:
        if (pSel == nullptr) { selectFirst(); return; }
        selectNeighbour(-1);
        return;

    case VK_RIGHT:
        if (::GetAsyncKeyState(VK_CONTROL) & 0x8000) {
            trackHeaderWithContext(wnd.m_nLeftColumnWidth + 5);
            return;
        }
        if (pSel != nullptr && IsGroupOf(pSel) && !pSel->IsExpanded()) {
            pSel->Expand(TRUE);
            return;
        }
        /* fall through: retail continues into the VK_DOWN arm */
    case VK_DOWN:
        if (pSel == nullptr) { selectFirst(); return; }
        if ((::GetAsyncKeyState(VK_MENU) & 0x8000) && nChar == VK_DOWN) {
            clickButtonAtMinusOne();
            return;
        }
        selectNeighbour(1);
        return;

    case VK_PRIOR: {
        if (pSel == nullptr || wnd.m_nVertScrollPage == 0) { selectFirst(); return; }
        // Not reachable while nVertScrollPage stays 0 (see DEVIATIONS).
        impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, pSel, FALSE);
        CMFCPropertyGridProperty* pProp = impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, CPoint(pSel->m_Rect.right - 1, pSel->m_Rect.top - wnd.m_nVertScrollPage * wnd.m_nRowHeight), nullptr, TRUE);
        if (pProp == nullptr) { selectFirst(); return; }
        pThis->SetCurSel(pProp, TRUE);
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_PAGEUP, 0, nullptr);
        return;
    }

    case VK_NEXT: {
        if (pSel == nullptr) { selectFirst(); return; }
        if (wnd.m_nVertScrollPage == 0) { selectLast(); return; }
        // Not reachable while nVertScrollPage stays 0 (see DEVIATIONS).
        impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, pSel, FALSE);
        CMFCPropertyGridProperty* pProp = impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, CPoint(pSel->m_Rect.right - 1, pSel->m_Rect.top + wnd.m_nVertScrollPage * wnd.m_nRowHeight), nullptr, TRUE);
        if (pProp == nullptr) { selectLast(); return; }
        pThis->SetCurSel(pProp, TRUE);
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_PAGEDOWN, 0, nullptr);
        return;
    }

    case VK_HOME:
        selectFirst();
        return;

    case VK_END:
        selectLast();
        return;

    case VK_ADD:
        if (pSel != nullptr && IsGroupOf(pSel) && !pSel->IsExpanded() && !pSel->m_bInPlaceEdit) {
            pSel->Expand(TRUE);
        }
        return;

    case VK_SUBTRACT:
        if (pSel != nullptr && IsGroupOf(pSel) && pSel->IsExpanded() && !pSel->m_bInPlaceEdit) {
            pSel->Expand(FALSE);
        }
        return;

    case VK_F4:
        if (pSel != nullptr && pSel->IsEnabled() &&
            RetailControlCall<int>(pThis, 98 , pSel, nullptr)) {
            pSel = CurSelOf(pThis);
            if (pSel != nullptr && (pSel->m_dwFlags & 2)) {
                clickButtonAtMinusOne();
            }
            return;
        }
        break;

    default:
        break;
    }
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnKillFocus@CMFCPropertyGridCtrl@@IEAAXPEAVCWnd@@@Z
// Transcribed from retail mfc140.dll (ANSI twin) entry RVA 0xca0a0; the
// mfc140u symbol-map lookup does not resolve this export. The function bodies
// are byte-identical across the two images:
//     if (!::IsChild(m_hWnd, pNewWnd != NULL ? pNewWnd->m_hWnd : NULL)) {
//         if (m_pSel == NULL || m_pSel->OnKillFocus(pNewWnd)) {         // +0x678; property vslot 37
//             EndEditItem(TRUE);                                        // grid vslot 100
//             m_bFocused = FALSE;                                       // +0x5f8
//             if (m_pSel != NULL) m_pSel->Redraw();
//         }
//     }
//     CWnd::OnKillFocus(pNewWnd);  -> tail-jump to ?Default@CWnd@@
// The retail property header says the base OnKillFocus returns TRUE
// (afxpropertygridctrl.h:145); its color-property override at line 271 compares
// pNewWnd's HWND with m_pPopup's HWND. OpenMFC's property declaration omits
// this virtual, and the color-property constructor keeps the base vptr, so its
// runtime type cannot be recovered through the current CObject::IsKindOf path.
// The OpenMFC color constructor sets m_pPopup to NULL and its OnClickButton is
// still a stub. DEVIATION: this body assumes the base TRUE result for all
// selected properties; it cannot honor the color override's conditional result
// until the property vtable/type representation and popup infrastructure exist.
// A NULL pThis guard is also added; retail assumes a valid object.
extern "C" void MS_ABI impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(CMFCPropertyGridCtrl* pThis, CWnd* pNewWnd) {
    HWND focus = pNewWnd ? pNewWnd->m_hWnd : nullptr;
    if (!::IsChild(pThis->m_hWnd, focus) && (!pThis->m_pSel || RetailControlCall<BOOL>(pThis->m_pSel, 37, pNewWnd))) {
        RetailControlCall<BOOL>(pThis, 100, TRUE);
        pThis->m_bFocused = FALSE;
        if (pThis->m_pSel) impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(pThis->m_pSel);
    }
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnLButtonDblClk@CMFCPropertyGridCtrl@@IEAAXIVCPoint@@@Z
// Transcribed from retail entry RVA 0xca050 (mfc140u); nFlags is not read.
//     CWnd::OnLButtonDblClk();  -> ?Default@CWnd@@
//     if (point.y <= m_rectList.bottom && abs(point.x - m_nLeftColumnWidth - m_rectList.left) <= 2) {   // +0x59c, +0x5c0, +0x590
//         CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);
//         m_nLeftColumnWidth = rectClient.Width() / 2;
//         HDITEM hdItem; hdItem.mask = HDI_WIDTH; hdItem.cxy = m_nLeftColumnWidth + 2;
//         GetHeaderCtrl().SetItem(0, &hdItem);                       // HDM_SETITEM
//         hdItem.cxy = rectClient.Width() + 10; GetHeaderCtrl().SetItem(1, &hdItem);
//         return;
//     }
//     if (m_pSel == NULL) return;
//     if (m_pSel->m_bGroup && (!m_pSel->m_bIsValueList || point.x < m_nLeftColumnWidth + m_rectList.left)) {   // +0x70, +0x80
//         m_pSel->Expand(!m_pSel->m_bExpanded); return;
//     }
//     if (!m_pSel->m_bEnabled) return;                                // +0x78
//     if (EditItem(m_pSel, NULL) && m_pSel->m_pWndInPlace != NULL) {  // grid vslot 98; +0x100
//         ::SendMessage(m_pSel->m_pWndInPlace->m_hWnd, WM_LBUTTONDOWN, 0, 0);
//         ::SendMessage(m_pSel->m_pWndInPlace->m_hWnd, WM_LBUTTONUP, 0, 0);
//     }
//     if (::PtInRect(&m_pSel->m_Rect, point)) m_pSel->OnDblClk(point);  // +0x44; property vslot 19
// DEVIATIONS: no header control (the two HDM_SETITEM calls are skipped; the
// column width is still stored), m_bGroup is IsGroupOf, m_bIsValueList is not
// modelled (taken as FALSE, so a group toggles on either column), no in-place
// window (the two forwarded button messages are skipped), m_Rect is PropRectOf.
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    CMFCPropertyGridCtrl& wnd = WndState(pThis);
    const CRect rectList = ListRectOf(pThis);
    if (point.y <= rectList.bottom && std::abs(point.x - wnd.m_nLeftColumnWidth - rectList.left) <= 2) {
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(pThis->m_hWnd, &rectClient);
        wnd.m_nLeftColumnWidth = static_cast<int>(rectClient.right - rectClient.left) / 2;
        GridHeaderWidths(pThis, rectClient.right - rectClient.left);
        return;
    }
    CMFCPropertyGridProperty* pSel = CurSelOf(pThis);
    if (pSel == nullptr) return;
    if (IsGroupOf(pSel)) {
        pSel->Expand(!pSel->IsExpanded());
        return;
    }
    if (!pSel->IsEnabled()) return;
    RetailControlCall<int>(pThis, 98 , pSel, nullptr);
    pSel = CurSelOf(pThis);
    if (pSel != nullptr && PropRectOf(pThis, pSel).PtInRect(point)) {
        RetailControlCall<int>(pSel, 19 , point);
    }
}

// Symbol: ?OnLButtonDown@CMFCPropertyGridCtrl@@IEAAXIVCPoint@@@Z
// Transcribed from retail entry RVA 0xc8980 (mfc140u); nFlags is not read.
//     CWnd::OnLButtonDown();  -> ?Default@CWnd@@
//     SetFocus();                                                       // ?SetFocus@CWnd@@
//     CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);           // (computed, then unused)
//     if (m_bDescriptionArea) {                                         // +0x54c
//         if (abs(point.y - m_rectList.bottom - 4) <= 2) {              // +0x59c
//             SetCapture(); TrackDescr(point.y); m_bTrackingDescr = TRUE; return;   // +0x5f4
//         }
//         if (point.y > m_rectList.bottom) return;
//     }
//     if (abs(point.x - m_nLeftColumnWidth - m_rectList.left) <= 2) {   // +0x5c0, +0x590
//         SetCapture(); TrackHeader(point.x); m_bTracking = TRUE; return;         // +0x5f0
//     }
//     ClickArea clickArea;
//     CMFCPropertyGridProperty* pHit = HitTest(point, &clickArea, FALSE);
//     CMFCPropertyGridProperty* pOldSel = m_pSel;
//     SetCurSel(pHit, TRUE);
//     if (pHit == NULL) return;
//     if (m_rectList.Height() > pHit->m_Rect.Height()) EnsureVisible(pHit, FALSE);
//     switch (clickArea) {
//     case ClickExpandBox: pHit->Expand(!pHit->m_bExpanded); break;
//     case ClickName:      pHit->OnClickName(point); break;                    // property vslot 26 (`ret` in retail)
//     case ClickValue:
//         if (!pHit->m_bEnabled) break;
//         if (!EditItem(pHit, &point)) break;                                  // grid vslot 98
//         if (pHit->m_pWndInPlace == NULL) break;                              // +0x100
//         if (::PtInRect(&pHit->m_rectButton, point)) {                        // +0x54
//             CString strPrev = RetailControlString(pHit, 11);
//             if (::GetCapture() == m_hWnd) ::ReleaseCapture();
//             pHit->OnClickButton(point);
//             if (strPrev != RetailControlString(pHit, 11)) OnPropertyChanged(pHit);
//         } else if (pHit == pOldSel || pHit->IsProcessFirstClick()) {         // property vslot 40 (base: TRUE)
//             pHit->OnClickValue(WM_LBUTTONDOWN, point);                       // property vslot 18
//         }
//         break;
//     }
// DEVIATIONS: TrackDescr / TrackHeader are still stubs (the capture and flag
// handling around them is kept); m_Rect is PropRectOf; ClickExpandBox is never
// produced by this file's HitTest (it reports name or value only), and
// OnClickName is the empty retail base, so those two arms are inert here.
// OpenMFC never creates an in-place window, so the ClickValue arm ends at
// retail's `m_pWndInPlace == NULL` test after EditItem -- the button /
// OnClickValue tail cannot be reached in this model.
extern "C" void MS_ABI impl__OnLButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    impl__SetFocus_CWnd__QEAAPEAV1_XZ(pThis);
    CMFCPropertyGridCtrl& wnd = WndState(pThis);
    const CRect rectList = ListRectOf(pThis);
    if (DescriptionAreaOf(pThis)) {
        if (std::abs(point.y - rectList.bottom - 4) <= 2) {
            ::SetCapture(pThis->m_hWnd);
            impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.y);
            wnd.m_bTrackingDescr = TRUE;
            return;
        }
        if (point.y > rectList.bottom) return;
    }
    if (std::abs(point.x - wnd.m_nLeftColumnWidth - rectList.left) <= 2) {
        ::SetCapture(pThis->m_hWnd);
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.x);
        wnd.m_bTracking = TRUE;
        return;
    }
    int clickArea = 0;
    CMFCPropertyGridProperty* pHit =
        impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, point, &clickArea, FALSE);
    auto* oldSelection = pThis->m_pSel;
    pThis->SetCurSel(pHit, TRUE);
    if (pHit == nullptr) return;
    if (rectList.Height() > PropRectOf(pThis, pHit).Height()) {
        impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, pHit, FALSE);
    }
    POINT ptClick = {point.x, point.y};
    switch (clickArea) {
    case 0:   // ClickExpandBox
        pHit->Expand(!pHit->IsExpanded());
        break;
    case 1:
        RetailControlCall<void>(pHit, 26, point);
        break;
    case 2:   // ClickValue
        if (!pHit->IsEnabled()) break;
        if (!RetailControlCall<int>(pThis, 98 , pHit, &ptClick)) break;
        if (!pHit->m_pWndInPlace) break;
        if (pHit->m_rectButton.PtInRect(point)) {
            if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
            ClickButtonAndNotify(pThis, pHit, point);
        } else if (pHit == oldSelection || RetailControlCall<BOOL>(pHit, 40)) {
            RetailControlCall<BOOL>(pHit, 18, UINT(WM_LBUTTONDOWN), point);
        }
        break;
    default:
        break;
    }
}

// Symbol: ?OnLButtonUp@CMFCPropertyGridCtrl@@IEAAXIVCPoint@@@Z
// Transcribed from retail entry RVA 0xcb490 (mfc140u); nFlags is not read.
//     CWnd::OnLButtonUp();  -> ?Default@CWnd@@
//     if (m_bTracking) {                                                     // +0x5f0
//         TrackHeader(-1); m_bTracking = FALSE;
//         if (::GetCapture() == m_hWnd) ::ReleaseCapture();
//         CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);
//         m_nLeftColumnWidth = min(max(m_nRowHeight, point.x),                 // +0x5c0, +0x5bc
//                                  rectClient.Width() - ::GetSystemMetrics(SM_CXHSCROLL) - 5);
//         HDITEM hdItem; hdItem.mask = HDI_WIDTH; hdItem.cxy = m_nLeftColumnWidth + 2;
//         GetHeaderCtrl().SetItem(0, &hdItem);                                // HDM_SETITEM
//         hdItem.cxy = rectClient.Width() + 10; GetHeaderCtrl().SetItem(1, &hdItem);
//     }
//     if (m_bTrackingDescr) {                                                // +0x5f4
//         TrackDescr(INT_MIN); m_bTrackingDescr = FALSE;
//         if (::GetCapture() == m_hWnd) ::ReleaseCapture();
//         CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);
//         int y = max(point.y, m_nHeaderHeight + m_nRowHeight);              // +0x5b8
//         m_nDescrHeight = max(m_nRowHeight, rectClient.Height() - y + 2);   // +0x5a0
//         AdjustLayout();                                                    // grid vslot 94
//         RedrawWindow(NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
//     }
// DEVIATION: no header control, so the two HDM_SETITEM calls are skipped (the
// width is still stored); m_nHeaderHeight stays 0 in the side table.
extern "C" void MS_ABI impl__OnLButtonUp_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    CMFCPropertyGridCtrl& wnd = WndState(pThis);
    if (wnd.m_bTracking) {
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, -1);
        wnd.m_bTracking = FALSE;
        if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(pThis->m_hWnd, &rectClient);
        const int nMaxWidth = static_cast<int>(rectClient.right - rectClient.left) - ::GetSystemMetrics(SM_CXHSCROLL) - 5;
        wnd.m_nLeftColumnWidth = std::min(std::max(wnd.m_nRowHeight, static_cast<int>(point.x)), nMaxWidth);
        GridHeaderWidths(pThis, rectClient.right - rectClient.left);
    }
    if (wnd.m_bTrackingDescr) {
        impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, INT_MIN);
        wnd.m_bTrackingDescr = FALSE;
        if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(pThis->m_hWnd, &rectClient);
        const int y = std::max(static_cast<int>(point.y), wnd.m_nHeaderHeight + wnd.m_nRowHeight);
        wnd.m_nDescrHeight = std::max(wnd.m_nRowHeight, static_cast<int>(rectClient.bottom - rectClient.top) - y + 2);
        RetailControlCall<void>(pThis, 94);
        pThis->RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
    }
}

// Symbol: ?OnMouseMove@CMFCPropertyGridCtrl@@IEAAXIVCPoint@@@Z
// Transcribed from retail entry RVA 0xcb440 (mfc140u); nFlags is not read.
//     CWnd::OnMouseMove();  -> ?Default@CWnd@@
//     if (m_bTracking) TrackHeader(point.x);            // +0x5f0
//     else if (m_bTrackingDescr) TrackDescr(point.y);   // +0x5f4
extern "C" void MS_ABI impl__OnMouseMove_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    const CMFCPropertyGridCtrl& wnd = WndState(pThis);
    if (wnd.m_bTracking) {
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.x);
    } else if (wnd.m_bTrackingDescr) {
        impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.y);
    }
}

// Symbol: ?OnMouseWheel@CMFCPropertyGridCtrl@@IEAAHIFVCPoint@@@Z
// Transcribed from retail entry RVA 0xc9fd0 (mfc140u); nFlags and pt are not read.
//     if (CMFCPopupMenu::m_pActivePopupMenu == NULL && m_nVertScrollTotal > 0) {   // +0x5c8
//         int nSteps = abs(zDelta) / WHEEL_DELTA;                                   // 0x88888889 magic == / 120
//         for (int i = 0; i < nSteps; i++) OnVScroll(zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, 0, NULL);   // `shr $0xf` of the 16-bit delta
//     }
//     return TRUE;
// m_nVertScrollTotal never leaves 0 in the side table (no scroll layout is
// computed here), so the loop is inert until that changes.
extern "C" int MS_ABI impl__OnMouseWheel_CMFCPropertyGridCtrl__IEAAHIFVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, short zDelta, CPoint pt) {
    (void)nFlags; (void)pt;
    if (!pThis) return TRUE;
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA == nullptr && WndState(pThis).m_nVertScrollTotal > 0) {
        const int nSteps = std::abs(static_cast<int>(zDelta)) / WHEEL_DELTA;
        for (int i = 0; i < nSteps; ++i) {
            impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(
                pThis, zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, 0, nullptr);
        }
    }
    return TRUE;
}

// Symbol: ?OnNcCalcSize@CMFCPropertyGridCtrl@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
// Transcribed from retail entry RVA 0xcb6b0 (mfc140u); bCalcValidRects is not read.
//     CWnd::OnNcCalcSize();  -> ?Default@CWnd@@
//     if (GetStyle() & WS_BORDER) {                     // `bt $0x17,%eax`
//         lpncsp->rgrc[0].left++; .top++; .right--; .bottom--;
//     }
// GetStyle is read with ::GetWindowLongW(m_hWnd, GWL_STYLE) (CWnd::GetStyle
// exists in this DLL only as a C++ member outside this unit).
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCPropertyGridCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMFCPropertyGridCtrl* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    (void)bCalcValidRects;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (lpncsp == nullptr || pThis->m_hWnd == nullptr) return;
    if (::GetWindowLongW(pThis->m_hWnd, GWL_STYLE) & WS_BORDER) {
        lpncsp->rgrc[0].left++;
        lpncsp->rgrc[0].top++;
        lpncsp->rgrc[0].right--;
        lpncsp->rgrc[0].bottom--;
    }
}

// Symbol: ?OnNcPaint@CMFCPropertyGridCtrl@@IEAAXXZ
// Transcribed from retail mfc140.dll (ANSI twin) entry RVA 0xcbc00; the
// mfc140u symbol-map lookup does not resolve this export. The function bodies
// are byte-identical across the two images:
//     if (m_nDescrHeight == -1) {                                          // +0x5a0
//         m_nDescrHeight = m_nRowHeight * m_nDescrRows + m_nRowHeight / 2;  // +0x5bc, +0x5a4
//         AdjustLayout();                                                  // grid vslot 94
//     }
//     if (GetStyle() & WS_BORDER) {
//         CMFCVisualManager::GetInstance()->OnDrawControlBorder(this);     // GetInstance helper 0x9774 (mfc140u); manager vslot 108
//     }
// m_nDescrRows is state->m_nDescrRows (side-table default 0; retail's ctor
// value is 3).  The manager is read from the exported ?m_pVisManager@ mirror of
// CMFCVisualManager::GetInstance(), as docking/CPaneDivider.cpp does; the draw
// is skipped when no manager exists yet (the C++ static is not linkable here).
// DEVIATIONS: retail's GetInstance helper lazily creates the default manager;
// this body only reads the mirror. Retail calls AdjustLayout through grid vslot
// 94, but OpenMFC declares it non-virtual, so the impl__ call below invokes this
// unit's implementation and cannot honor a client override. Retail makes no
// CWnd::OnNcPaint / Default call at all, so neither does this body. A NULL
// pThis guard is added; retail assumes a valid object.
extern "C" void MS_ABI impl__OnNcPaint_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    CMFCPropertyGridCtrl& wnd = WndState(pThis);
    if (wnd.m_nDescrHeight == -1) {
        const CMFCPropertyGridCtrl* state = FindPropertyGridCtrlState(pThis);
        const int nDescrRows = state ? state->m_nDescrRows : 0;
        wnd.m_nDescrHeight = wnd.m_nRowHeight * nDescrRows + wnd.m_nRowHeight / 2;
        RetailControlCall<void>(pThis, 94);
    }
    if (pThis->m_hWnd != nullptr && (::GetWindowLongW(pThis->m_hWnd, GWL_STYLE) & WS_BORDER)) {
        CMFCVisualManager* pManager = static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
        if (pManager != nullptr) {
            pManager->OnDrawControlBorder(pThis);
        }
    }
}

// Symbol: ?OnNeedTipText@CMFCPropertyGridCtrl@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
// Retail entry RVA 0xcb2b0 (mfc140u):
//     if (m_ToolTip.m_hWnd == NULL || pNMH->hwndFrom != m_ToolTip.m_hWnd) return FALSE;   // +0x0e8 / +0x128
//     CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(m_hWnd, &pt);
//     CMFCPropertyGridProperty* pProp = HitTest(pt, NULL, FALSE);
//     if (pProp == NULL) return FALSE;
//     if (pt.x < m_rectList.left + m_nLeftColumnWidth) { if (!pProp-><+0x84> || <+0x550>) strTipText = RetailControlString(pProp, 24); }
//     else                                             { if (!pProp-><+0x88> || <+0x550>) strTipText = RetailControlString(pProp, 25); }
//     if (strTipText.IsEmpty()) return FALSE;
//     ((NMTTDISPINFO*)pNMH)->lpszText = strTipText;                          // static CString at 0x3bb1c8 (mfc140)
//     m_ToolTip.SetFont(CFont::FromHandle((HFONT)::SendMessage(m_hWnd, WM_GETFONT, 0, 0)));   // WM_SETFONT to +0x128
//     return TRUE;
extern "C" int MS_ABI impl__OnNeedTipText_CMFCPropertyGridCtrl__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned int id, NMHDR* pNMH, LRESULT* pResult) {
    (void)id; (void)pResult;
    if (!pThis || !pNMH || !pThis->m_ToolTip.m_hWnd || pNMH->hwndFrom != pThis->m_ToolTip.m_hWnd) return FALSE;
    POINT point{};
    ::GetCursorPos(&point);
    ::ScreenToClient(pThis->m_hWnd, &point);
    auto* prop = impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, CPoint(point.x, point.y), nullptr, FALSE);
    if (!prop) return FALSE;
    static CString tip; // Retail 0x3c2468 retains the previous non-empty result.
    if (point.x < pThis->m_rectList.left + pThis->m_nLeftColumnWidth) {
        if (!prop->m_bNameIsTruncated || pThis->m_bAlwaysShowUserTT) tip = RetailControlString(prop, 24);
    } else if (!prop->m_bValueIsTruncated || pThis->m_bAlwaysShowUserTT) tip = RetailControlString(prop, 25);
    if (tip.IsEmpty()) return FALSE;
    reinterpret_cast<NMTTDISPINFOW*>(pNMH)->lpszText = const_cast<wchar_t*>(tip.GetString());
    ::SendMessageW(pThis->m_ToolTip.m_hWnd, WM_SETFONT, ::SendMessageW(pThis->m_hWnd, WM_GETFONT, 0, 0), 0);
    return TRUE;
}

// Symbol: ?OnNotify@CMFCPropertyGridCtrl@@MEAAH_K_JPEA_J@Z
// Transcribed from retail entry RVA 0xcb1a0 (mfc140u):
//     BOOL bRes = CWnd::OnNotify(wParam, lParam, pResult);           // ?OnNotify@CWnd@@
//     NMHDR* pNMHDR = (NMHDR*)lParam; ENSURE(pNMHDR != NULL);
//     if (pNMHDR->code == TTN_SHOW)                                  // 0xfffffdf7
//         m_ToolTip.SetWindowPos(&CWnd::wndTop, -1, -1, -1, -1, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);   // +0x0e8; 0x13
//     return bRes;
// DEVIATION: m_ToolTip has no OpenMFC member, so the TTN_SHOW z-order fix-up
// has nothing to act on and is skipped; the ENSURE is an early return.
extern "C" int MS_ABI impl__OnNotify_CMFCPropertyGridCtrl__MEAAH_K_JPEA_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned __int64 wParam, __int64 lParam, __int64* pResult) {
    if (!pThis) return FALSE;
    const int bRes = impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(pThis, static_cast<WPARAM>(wParam), static_cast<LPARAM>(lParam),
                                                          reinterpret_cast<LRESULT*>(pResult));
    const NMHDR* pNMHDR = reinterpret_cast<const NMHDR*>(lParam);
    if (pNMHDR == nullptr) return bRes;
    if (pNMHDR->code == static_cast<UINT>(TTN_SHOW)) {
        ::SetWindowPos(pThis->m_ToolTip.m_hWnd, HWND_TOP, -1, -1, -1, -1, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    return bRes;
}

// Symbol: ?OnPaint@CMFCPropertyGridCtrl@@IEAAXXZ
// Transcribed from retail entry RVA 0xc6e70 (mfc140u):
//     CPaintDC dc(this);       // ??0CPaintDC@@
//     OnDraw(&dc);             // grid vslot 106
//     (dc.~CPaintDC())
// CPaintDC exists in this DLL only as its impl__ thunks, so the object is built
// in raw storage and torn down through the matching thunk (as
// docking/CDockablePane.cpp does); neither thunk dispatches a virtual.
extern "C" void MS_ABI impl__OnPaint_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    alignas(void*) unsigned char dcStorage[sizeof(CPaintDC)] = {};
    CPaintDC* pDC = reinterpret_cast<CPaintDC*>(dcStorage);
    impl___0CPaintDC__QEAA_PEAVCWnd___Z(pDC, pThis);
    RetailControlCall<void>(pThis, 106 , pDC);
    impl___1CPaintDC__UEAA_XZ(pDC);
}

// Symbol: ?OnPrintClient@CMFCPropertyGridCtrl@@IEAA_JPEAVCDC@@I@Z
// Transcribed from retail entry RVA 0xcc280 (mfc140u):
//     if (dwFlags & PRF_CLIENT) OnDraw(pDC);   // 0x4; grid vslot 106
//     return 0;
extern "C" __int64 MS_ABI impl__OnPrintClient_CMFCPropertyGridCtrl__IEAA_JPEAVCDC__I_Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, unsigned int dwFlags) {
    if (!pThis) return 0;
    if (dwFlags & PRF_CLIENT) {
        RetailControlCall<void>(pThis, 106 , pDC);
    }
    return 0;
}

// Symbol: ?OnPropertyChanged@CMFCPropertyGridCtrl@@UEBAXPEAVCMFCPropertyGridProperty@@@Z
// Transcribed from retail entry RVA 0xc79c0 (mfc140u):
//     pProp->SetModifiedFlag();                                              // ?SetModifiedFlag@CMFCPropertyGridProperty@@ 0xc43e0 (mfc140u)
//     CWnd* pOwner = GetOwner();   // inline: m_hWndOwner (CWnd +0xa0) ? it : ::GetParent(m_hWnd); then ?FromHandle@CWnd@@
//     pOwner->SendMessage(AFX_WM_PROPERTY_CHANGED, GetDlgCtrlID(), (LPARAM)pProp);   // ?AFX_WM_PROPERTY_CHANGED@@3IA
// DEVIATION: OpenMFC's CWnd does not name m_hWndOwner (that range is padding),
// so the ::GetParent branch is taken unconditionally, as toolbar/CMFCToolBar.cpp
// does for the same inline.  GetDlgCtrlID is ::GetDlgCtrlID on m_hWnd.  Retail
// has no NULL tests on pProp or the owner; both are guarded here.
extern "C" void MS_ABI impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z(
    const CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp) {
    if (!pThis || !pProp) return;
    impl__SetModifiedFlag_CMFCPropertyGridProperty__IEAAXXZ(pProp);
    if (pThis->m_hWnd == nullptr) return;
    CWnd* pOwner = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
    if (pOwner == nullptr || pOwner->m_hWnd == nullptr) return;
    ::SendMessageW(pOwner->m_hWnd, impl__AFX_WM_PROPERTY_CHANGED__3IA,
                   static_cast<WPARAM>(::GetDlgCtrlID(pThis->m_hWnd)), reinterpret_cast<LPARAM>(pProp));
}

// Symbol: ?OnRButtonDown@CMFCPropertyGridCtrl@@IEAAXIVCPoint@@@Z
// Transcribed from retail entry RVA 0xc8c90 (mfc140u); nFlags is not read.
//     CWnd::OnRButtonDown();  -> ?Default@CWnd@@
//     SetFocus();
//     CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);            // (computed, then unused)
//     if (m_bDescriptionArea) {                                          // +0x54c
//         if (abs(point.y - m_rectList.bottom - 4) <= 2) return;
//         if (point.y > m_rectList.bottom) return;
//     }
//     if (abs(point.x - m_nLeftColumnWidth - m_rectList.left) <= 2) return;
//     ClickArea clickArea;
//     CMFCPropertyGridProperty* pHit = HitTest(point, &clickArea, FALSE);
//     CMFCPropertyGridProperty* pOldSel = m_pSel;
//     BOOL bSelChanged = (pHit != pOldSel);
//     SetCurSel(pHit, TRUE);
//     if (pHit == NULL) return;
//     EnsureVisible(pHit, FALSE);
//     switch (clickArea) {
//     case ClickName:  pHit->OnRClickName(point); break;                   // property vslot 27 (`ret`)
//     case ClickValue:
//         pHit->OnRClickValue(point, bSelChanged);                         // property vslot 28 (`ret`)
//         if (!pHit->m_bEnabled || pHit != pOldSel) break;
//         if (!EditItem(pHit, &point)) break;                              // grid vslot 98
//         if (pHit->m_pWndInPlace == NULL) break;                          // +0x100
//         if (::PtInRect(&pHit->m_rectButton, point)) break;
//         if (pHit->IsProcessFirstClick()) pHit->OnClickValue(WM_RBUTTONDOWN, point);   // vslots 40, 18
//         break;
//     }
// DEVIATIONS as for OnLButtonDown: OnRClickName / OnRClickValue are the empty
// retail bases, and the ClickValue arm ends at retail's `m_pWndInPlace == NULL`
// test after EditItem.
extern "C" void MS_ABI impl__OnRButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    impl__SetFocus_CWnd__QEAAPEAV1_XZ(pThis);
    const CMFCPropertyGridCtrl& wnd = WndState(pThis);
    const CRect rectList = ListRectOf(pThis);
    if (DescriptionAreaOf(pThis)) {
        if (std::abs(point.y - rectList.bottom - 4) <= 2) return;
        if (point.y > rectList.bottom) return;
    }
    if (std::abs(point.x - wnd.m_nLeftColumnWidth - rectList.left) <= 2) return;
    int clickArea = 0;
    CMFCPropertyGridProperty* pHit =
        impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, point, &clickArea, FALSE);
    CMFCPropertyGridProperty* pOldSel = CurSelOf(pThis);
    pThis->SetCurSel(pHit, TRUE);
    if (pHit == nullptr) return;
    impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, pHit, FALSE);
    switch (clickArea) {
    case 1:
        RetailControlCall<void>(pHit, 27, point);
        break;
    case 2: {
        RetailControlCall<void>(pHit, 28, point, BOOL(pHit != pOldSel));
        if (!pHit->IsEnabled() || pHit != pOldSel) break;
        POINT ptClick = {point.x, point.y};
        if (!RetailControlCall<int>(pThis, 98 , pHit, &ptClick)) break;
        if (pHit->m_pWndInPlace && !pHit->m_rectButton.PtInRect(point) && RetailControlCall<BOOL>(pHit, 40))
            RetailControlCall<BOOL>(pHit, 18, UINT(WM_RBUTTONDOWN), point);
        break;
    }
    default:
        break;
    }
}

// Symbol: ?OnSelectCombo@CMFCPropertyGridCtrl@@IEAAXXZ
// Transcribed from retail entry RVA 0xcae20 (mfc140u):
//     if (m_pSel != NULL) RetailControlCall<void>(m_pSel, 20);     // property vslot 20
extern "C" void MS_ABI impl__OnSelectCombo_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    if (CMFCPropertyGridProperty* pSel = CurSelOf(pThis)) {
        RetailControlCall<void>(pSel, 20);
    }
}

// Symbol: ?OnSetCursor@CMFCPropertyGridCtrl@@IEAAHPEAVCWnd@@II@Z
// Transcribed from retail entry RVA 0xca260 (mfc140u); pWnd and message are not read.
//     if (nHitTest == HTCLIENT) {
//         CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(m_hWnd, &pt);
//         if (m_bDescriptionArea && abs(pt.y - m_rectList.bottom - 4) <= 2) {          // +0x54c, +0x59c
//             <afxGlobalData init gate>; ::SetCursor(afxGlobalData.m_hcurStretchVert); return TRUE;   // +0x160
//         }
//         if (pt.y <= m_rectList.bottom) {
//             if (abs(pt.x - m_nLeftColumnWidth - m_rectList.left) <= 2) {              // +0x5c0, +0x590
//                 <init gate>; ::SetCursor(afxGlobalData.m_hcurStretch); return TRUE;    // +0x158
//             }
//             ClickArea clickArea;
//             CMFCPropertyGridProperty* pHit = HitTest(pt, &clickArea, FALSE);
//             if (pHit != NULL && pHit == m_pSel && clickArea == ClickValue &&
//                 !::PtInRect(&pHit->m_rectButton, pt) && pHit->OnSetCursor()) return TRUE;   // +0x54; property vslot 22
//         }
//     }
//     return CWnd::OnSetCursor();  -> ?Default@CWnd@@
// DEVIATION: m_rectButton is not modelled (an empty rect, so PtInRect is FALSE);
// the cursor slots are lazily filled first (see EnsureSplitterCursors) because
// this file's Init does not run retail's load.
extern "C" int MS_ABI impl__OnSetCursor_CMFCPropertyGridCtrl__IEAAHPEAVCWnd__II_Z(
    CMFCPropertyGridCtrl* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message) {
    (void)pWnd; (void)message;
    if (!pThis) return FALSE;
    if (nHitTest == HTCLIENT && pThis->m_hWnd != nullptr) {
        POINT pt = {0, 0};
        ::GetCursorPos(&pt);
        ::ScreenToClient(pThis->m_hWnd, &pt);
        const CMFCPropertyGridCtrl& wnd = WndState(pThis);
        const CRect rectList = ListRectOf(pThis);
        if (DescriptionAreaOf(pThis) && std::abs(pt.y - rectList.bottom - 4) <= 2) {
            EnsureSplitterCursors();
            ::SetCursor(static_cast<HCURSOR>(GlobalDataPtr(kGlobalDataCurStretchV)));
            return TRUE;
        }
        if (pt.y <= rectList.bottom) {
            if (std::abs(pt.x - wnd.m_nLeftColumnWidth - rectList.left) <= 2) {
                EnsureSplitterCursors();
                ::SetCursor(static_cast<HCURSOR>(GlobalDataPtr(kGlobalDataCurStretch)));
                return TRUE;
            }
            int clickArea = 0;
            CMFCPropertyGridProperty* pHit =
                impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(
                    pThis, CPoint(pt.x, pt.y), &clickArea, FALSE);
            if (pHit != nullptr && pHit == CurSelOf(pThis) && clickArea == 2 &&
                RetailControlCall<int>(pHit, 22)) {
                return TRUE;
            }
        }
    }
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}

// Symbol: ?OnSetFocus@CMFCPropertyGridCtrl@@IEAAXPEAVCWnd@@@Z
// Transcribed from retail entry RVA 0xc9b40 (mfc140u):
//     CWnd::OnSetFocus(pOldWnd);                                          // ?OnSetFocus@CWnd@@
//     m_bFocused = TRUE;                                                  // +0x5f8
//     if (m_pSel != NULL)                                                 // +0x678
//         ::RedrawWindow(m_hWnd, &m_pSel->m_Rect, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);   // +0x44; 0x105
// m_Rect is PropRectOf (see the map above).
extern "C" void MS_ABI impl__OnSetFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(CMFCPropertyGridCtrl* pThis, CWnd* pOldWnd) {
    if (!pThis) return;
    impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(pThis, pOldWnd);
    WndState(pThis).m_bFocused = TRUE;
    if (CMFCPropertyGridProperty* pSel = CurSelOf(pThis)) {
        const RECT rc = NativeRect(PropRectOf(pThis, pSel));
        if (pThis->m_hWnd != nullptr) {
            ::RedrawWindow(pThis->m_hWnd, &rc, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
        }
    }
}

// Symbol: ?OnSetFont@CMFCPropertyGridCtrl@@IEAAXPEAVCFont@@H@Z
// Transcribed from retail entry RVA 0xc6bb0 (mfc140u); bRedraw is not read.
//     m_hFont = pFont != NULL ? (HFONT)pFont->m_hObject : NULL;   // +0x578; CGdiObject +0x8
//     CreateBoldFont();
//     CalcEditMargin();
//     AdjustLayout();  -> tail-jump through grid vslot 94
extern "C" void MS_ABI impl__OnSetFont_CMFCPropertyGridCtrl__IEAAXPEAVCFont__H_Z(CMFCPropertyGridCtrl* pThis, CFont* pFont, int bRedraw) {
    (void)bRedraw;
    if (!pThis) return;
    WndState(pThis).m_hFont = pFont != nullptr ? static_cast<HFONT>(pFont->m_hObject) : nullptr;
    impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    impl__CalcEditMargin_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    RetailControlCall<void>(pThis, 94);
}

// Symbol: ?OnSize@CMFCPropertyGridCtrl@@IEAAXIHH@Z
// Transcribed from retail entry RVA 0xc6b50 (mfc140u); nType and cy are not read.
//     CWnd::OnSize();  -> ?Default@CWnd@@
//     EndEditItem(TRUE);                    // grid vslot 100
//     m_nLeftColumnWidth = cx / 2;          // +0x5c0
//     AdjustLayout();  -> tail-jump through grid vslot 94
extern "C" void MS_ABI impl__OnSize_CMFCPropertyGridCtrl__IEAAXIHH_Z(CMFCPropertyGridCtrl* pThis, unsigned int nType, int cx, int cy) {
    (void)nType; (void)cy;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    RetailControlCall<int>(pThis, 100 , TRUE);
    WndState(pThis).m_nLeftColumnWidth = cx / 2;
    RetailControlCall<void>(pThis, 94);
}

// Symbol: ?OnSpinDeltaPos@CMFCPropertyGridCtrl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
// Transcribed from retail entry RVA 0xc7d50 (mfc140u); pNMHDR is not read.
//     *pResult = 0;
//     ::PostMessage(m_hWnd, AFX_UM_UPDATESPIN /* WM_USER + 101 == 0x465 */, 0, 0);
// (The posted message lands in OnUpdateSpin below.)
extern "C" void MS_ABI impl__OnSpinDeltaPos_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, NMHDR* pNMHDR, LRESULT* pResult) {
    (void)pNMHDR;
    if (pResult) *pResult = 0;
    if (pThis && pThis->m_hWnd != nullptr) {
        ::PostMessageW(pThis->m_hWnd, WM_USER + 101, 0, 0);
    }
}

// Symbol: ?OnStyleChanged@CMFCPropertyGridCtrl@@IEAAXHPEAUtagSTYLESTRUCT@@@Z
// Transcribed from retail entry RVA 0xc9c20 (mfc140u); nStyleType and
// lpStyleStruct are not read:
//     CWnd::OnStyleChanged(nStyleType, lpStyleStruct);   // the afxwin.h inline: ?Default@CWnd@@ (0x28ac80 mfc140u)
//     AdjustLayout();  -> tail-jump through grid vslot 94
extern "C" void MS_ABI impl__OnStyleChanged_CMFCPropertyGridCtrl__IEAAXHPEAUtagSTYLESTRUCT___Z(
    CMFCPropertyGridCtrl* pThis, int nStyleType, STYLESTRUCT* lpStyleStruct) {
    (void)nStyleType; (void)lpStyleStruct;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    RetailControlCall<void>(pThis, 94);
}

// Retail mfc140u RVA 0xc7d70.
// Symbol: ?OnUpdateSpin@CMFCPropertyGridCtrl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnUpdateSpin_CMFCPropertyGridCtrl__IEAA_J_K_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned __int64 wParam, __int64 lParam) {
    auto* property = pThis->m_pSel;
    if (property && property->m_bInPlaceEdit && property->m_bEnabled) RetailControlCall<BOOL>(property, 12);
    return 0;
}

// Retail mfc140u RVA 0xc9e40.
// Symbol: ?OnVScroll@CMFCPropertyGridCtrl@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar) {
    auto* property = pThis->m_pSel;
    if (property && pScrollBar && pScrollBar->m_hWnd && property->m_pWndSpin && property->m_pWndSpin->m_hWnd == pScrollBar->m_hWnd) return;
    if (pThis->m_IPToolTip.m_hWnd) ::ShowWindow(pThis->m_IPToolTip.m_hWnd, SW_HIDE);
    RetailControlCall<BOOL>(pThis, 100, TRUE);
    int old = pThis->m_nVertScrollOffset, next = int(nPos);
    switch (nSBCode) {
    case SB_LINEUP: next = old - 1; break;
    case SB_LINEDOWN: next = old + 1; break;
    case SB_PAGEUP: next = old - pThis->m_nVertScrollPage; break;
    case SB_PAGEDOWN: next = old + pThis->m_nVertScrollPage; break;
    case SB_THUMBPOSITION: case SB_THUMBTRACK: break;
    case SB_TOP: next = 0; break;
    case SB_BOTTOM: next = pThis->m_nVertScrollTotal; break;
    default: return;
    }
    next = std::min(std::max(next, 0), pThis->m_nVertScrollTotal - pThis->m_nVertScrollPage + 1);
    pThis->m_nVertScrollOffset = next;
    if (old == next) return;
    ::SetScrollPos(pThis->m_wndScrollVert.m_hWnd ? pThis->m_wndScrollVert.m_hWnd : pThis->m_hWnd,
        pThis->m_wndScrollVert.m_hWnd ? SB_CTL : SB_VERT, next, TRUE);
    impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    ::ScrollWindow(pThis->m_hWnd, 0, (old - next) * pThis->m_nRowHeight, nullptr, static_cast<const RECT*>(pThis->m_rectList));
    if (pThis->m_pSel) ::RedrawWindow(pThis->m_hWnd, static_cast<const RECT*>(pThis->m_pSel->m_rectButton), nullptr, 0x105);
}

// Symbol: ?PreSubclassWindow@CMFCPropertyGridCtrl@@MEAAXXZ
// Transcribed from retail entry RVA 0xc6320 (mfc140u); the body makes no
// base-class call before the thread-state read:
//     _AFX_THREAD_STATE* pThreadState = AfxGetThreadState();   // ?AfxGetThreadState@@ 0x1332a0 (mfc140u)
//     if (pThreadState->m_pWndInit == NULL) Init();            // +0x28; grid vslot 104
// OpenMFC keeps the same member as _AFX_THREAD_STATE::m_pWndInit
// (detail/CWinAppSupport.h; AfxHookWindowCreate / the CBT hook in
// CMFC_misc_stubs.cpp set and clear it for the same purpose), read here
// through AfxThreadStateMirror (see the anonymous namespace above).  Retail
// dereferences the thread state unconditionally; a NULL guard is added.
extern "C" void MS_ABI impl__PreSubclassWindow_CMFCPropertyGridCtrl__MEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    const AfxThreadStateMirror* pThreadState =
        reinterpret_cast<const AfxThreadStateMirror*>(impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ());
    if (pThreadState == nullptr || pThreadState->m_pWndInit == nullptr) {
        RetailControlCall<void>(pThis, 104);
    }
}

// Symbol: ?PreTranslateMessage@CMFCPropertyGridCtrl@@UEAAHPEAUtagMSG@@@Z
// Transcribed from retail mfc140.dll (ANSI twin) entry RVA 0xc96c0; the
// mfc140u symbol-map lookup does not resolve this export. The function bodies
// are byte-identical across the two images:
//     switch (pMsg->message) {
//     case WM_KEYDOWN: case WM_SYSKEYDOWN:
//     case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_RBUTTONDOWN: case WM_RBUTTONUP:
//     case WM_MBUTTONDOWN: case WM_MBUTTONUP:
//     case WM_NCLBUTTONDOWN: case WM_NCLBUTTONUP: case WM_NCRBUTTONDOWN: case WM_NCRBUTTONUP:
//     case WM_NCMBUTTONDOWN: case WM_NCMBUTTONUP:
//         ::SendMessage(m_ToolTip.m_hWnd, TTM_RELAYEVENT, 0, (LPARAM)pMsg);      // +0x128
//         if (m_IPToolTip.m_hWnd != NULL) m_IPToolTip.ShowWindow(SW_HIDE);         // +0x388
//         break;
//     case WM_MOUSEMOVE:
//         ::SendMessage(m_ToolTip.m_hWnd, TTM_RELAYEVENT, 0, (LPARAM)pMsg);
//         if (pMsg->wParam == 0) { CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(m_hWnd, &pt); TrackToolTip(pt); }
//         break;
//     }
//     if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_TAB && m_pSel != NULL &&
//         m_pSel->OnActivateByTab()) return TRUE;                                  // property vslot 44
//     if (pMsg->message == WM_SYSKEYDOWN && (pMsg->wParam == VK_RIGHT || pMsg->wParam == VK_DOWN) &&
//         m_pSel != NULL && m_pSel->m_bEnabled && (m_pSel->m_dwFlags & AFX_PROP_HAS_BUTTON) &&   // +0x78; +0x40 bit 2
//         EditItem(m_pSel, NULL)) {                                                // grid vslot 98
//         CString strPrev = RetailControlString(m_pSel, 11); CWaitCursor wait;
//         m_pSel->OnClickButton(CPoint(-1, -1));                                   // property vslot 17
//         if (strPrev != RetailControlString(m_pSel, 11)) OnPropertyChanged(m_pSel);     // wcscmp; grid vslot 95
//         return TRUE;
//     }
//     if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN && m_pSel != NULL &&
//         m_pSel->m_bGroup && !m_pSel->m_bInPlaceEdit) {                           // +0x70, +0x6c
//         m_pSel->Expand(!m_pSel->m_bExpanded); return TRUE;                       // +0x74; ?Expand@ 0xc1600
//     }
//     if (m_pSel == NULL || !m_pSel->m_bInPlaceEdit || !m_pSel->m_bEnabled)
//         return CWnd::PreTranslateMessage(pMsg);                                  // mfc140.dll ANSI entry RVA 0x28a080; mfc140u lookup unresolved
//     -- in-place edit active (retail path; not reachable in this OpenMFC model) --
//     BOOL bDropped = m_pSel->m_pWndCombo != NULL &&                               // +0x108
//                     ::SendMessage(m_pSel->m_pWndCombo->m_hWnd, CB_GETDROPPEDSTATE, 0, 0);
//     if (pMsg->message == WM_KEYDOWN) {
//         if (bDropped && pMsg->wParam != VK_RETURN) return FALSE;
//         switch (pMsg->wParam) {
//         case VK_RETURN:
//             if (m_pSel->m_bButtonIsFocused) { strPrev / OnClickButton(CPoint(-1,-1)) / OnPropertyChanged as above; return TRUE; }   // +0x68
//             if (bDropped) { HWND h = m_pSel->m_pWndInPlace ? m_pSel->m_pWndInPlace->m_hWnd : NULL;   // +0x100, read before the call
//                             RetailControlCall<void>(m_pSel, 20); if (::IsWindow(h)) m_pSel->m_pWndInPlace->SetFocus(); }   // vslot 20; ?SetFocus@CWnd@@ 0x2a9b60
//             if (!EndEditItem(TRUE)) ::MessageBeep((UINT)-1);                     // grid vslot 100
//             SetFocus(); return TRUE;
//         case VK_ESCAPE: EndEditItem(FALSE); SetFocus(); return TRUE;
//         case VK_UP: case VK_DOWN:
//             if (m_pSel->m_lstOptions.GetCount() > 1) { m_pSel->OnRotateListValue(pMsg->wParam != VK_UP); return TRUE; }   // +0xe0; vslot 45
//             if (::IsWindow(m_pSel->m_pWndInPlace->m_hWnd)) ::SendMessage(that, WM_KEYDOWN, pMsg->wParam, pMsg->lParam);
//             return TRUE;
//         default:
//             if (!m_pSel->m_bAllowEdit) { m_pSel->PushChar((UINT)pMsg->wParam); return TRUE; }   // +0x7c; vslot 23
//             return ProcessClipboardAccelerators((UINT)pMsg->wParam);             // grid vslot 110
//         }
//     }
//     if (pMsg->message < 0x200 || pMsg->message > 0x20e) return FALSE;            // WM_MOUSEFIRST..WM_MOUSELAST
//     CPoint pt; ::GetCursorPos(&pt); ::ScreenToClient(m_hWnd, &pt);
//     if (m_pSel->m_pWndSpin != NULL) {                                            // +0x110
//         CRect rectSpin; ::GetClientRect(spin, &rectSpin); ::MapWindowPoints(spin, m_hWnd, &rectSpin, 2);
//         if (::PtInRect(&rectSpin, pt)) { ::MapWindowPoints(m_hWnd, spin, &pt, 1);
//             ::SendMessage(spin, pMsg->message, pMsg->wParam, MAKELPARAM(pt.x, pt.y)); return TRUE; }
//     }
//     if (!m_pSel->m_bAllowEdit) ::HideCaret(m_pSel->m_pWndInPlace->m_hWnd);
//     CRect rectEdit; ::GetClientRect(inplace, &rectEdit); ::MapWindowPoints(inplace, m_hWnd, &rectEdit, 2);
//     if (::PtInRect(&rectEdit, pt) && pMsg->message == WM_LBUTTONDBLCLK && m_pSel->OnDblClk(pt)) return TRUE;   // vslot 19
//     if (::PtInRect(&rectEdit, pt) && pMsg->message == WM_RBUTTONDOWN && !m_pSel->m_bAllowEdit) return TRUE;
//     if (!::PtInRect(&rectEdit, pt) && (pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_RBUTTONDOWN ||
//                                        pMsg->message == WM_MBUTTONDOWN || pMsg->message == WM_NCLBUTTONDOWN)) {
//         if (::PtInRect(&m_pSel->m_rectButton, pt)) {                             // +0x54
//             strPrev; CWaitCursor; OnClickButton(pt) /* grid vslot 99 */; compare / OnPropertyChanged; return TRUE;
//         }
//         if (!EndEditItem(TRUE)) return TRUE;
//         return CWnd::PreTranslateMessage(pMsg);
//     }
//     ::MapWindowPoints(m_hWnd, inplace, &pt, 1);
//     ::SendMessage(inplace, pMsg->message, pMsg->wParam, MAKELPARAM(pt.x, pt.y)); return TRUE;
// (Offsets are read from the image; the member names used for the property's
// +0x68 / +0x7c / +0x110 and its +0xc8 option list follow the
// afxpropertygridctrl.h declaration order around the members already pinned in
// the map at the top of this file.)
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCPropertyGridCtrl__UEAAHPEAUtagMSG___Z(
    CMFCPropertyGridCtrl* pThis, MSG* pMsg) {
    // Retail 0xc91b0: tooltip processing precedes the active-editor state machine.
    bool hideTip = false, relay = false;
    switch (pMsg->message) {
    case WM_KEYDOWN: case WM_SYSKEYDOWN:
    case WM_NCLBUTTONDOWN: case WM_NCLBUTTONUP: case WM_NCRBUTTONDOWN: case WM_NCRBUTTONUP:
    case WM_NCMBUTTONDOWN: case WM_NCMBUTTONUP:
    case WM_LBUTTONDOWN: case WM_LBUTTONUP: case WM_RBUTTONDOWN: case WM_RBUTTONUP:
    case WM_MBUTTONDOWN: case WM_MBUTTONUP: hideTip = relay = true; break;
    case WM_MOUSEMOVE: relay = true; break;
    }
    if (relay) ::SendMessageW(pThis->m_ToolTip.m_hWnd, TTM_RELAYEVENT, 0, LPARAM(pMsg));
    if (hideTip && pThis->m_IPToolTip.m_hWnd) ::ShowWindow(pThis->m_IPToolTip.m_hWnd, SW_HIDE);
    if (pMsg->message == WM_MOUSEMOVE && !pMsg->wParam) {
        POINT point = {}; ::GetCursorPos(&point); ::ScreenToClient(pThis->m_hWnd, &point);
        impl__TrackToolTip_CMFCPropertyGridCtrl__IEAAXVCPoint___Z(pThis, CPoint(point.x, point.y));
    }
    auto* property = pThis->m_pSel;
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_TAB && property && RetailControlCall<BOOL>(property, 44)) return TRUE;
    if (pMsg->message == WM_SYSKEYDOWN && (pMsg->wParam == VK_RIGHT || pMsg->wParam == VK_DOWN)
        && property && property->m_bEnabled && (property->m_dwFlags & 2)
        && RetailControlCall<BOOL>(pThis, 98, property, static_cast<POINT*>(nullptr))) {
        ClickButtonAndNotify(pThis, pThis->m_pSel, CPoint(-1, -1)); return TRUE;
    }
    property = pThis->m_pSel;
    if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN && property && property->m_bGroup && !property->m_bInPlaceEdit) {
        property->Expand(!property->m_bExpanded); return TRUE;
    }
    if (!property || !property->m_bInPlaceEdit || !property->m_bEnabled)
        return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
    BOOL dropped = property->m_pWndCombo && ::SendMessageW(property->m_pWndCombo->m_hWnd, CB_GETDROPPEDSTATE, 0, 0);
    if (pMsg->message == WM_KEYDOWN) {
        UINT key = UINT(pMsg->wParam);
        if (dropped && key != VK_RETURN) return FALSE;
        if (key == VK_ESCAPE) {
            RetailControlCall<BOOL>(pThis, 100, FALSE);
            impl__SetFocus_CWnd__QEAAPEAV1_XZ(pThis); return TRUE;
        }
        if (key == VK_RETURN) {
            if (property->m_bButtonIsFocused) { ClickButtonAndNotify(pThis, property, CPoint(-1, -1)); return TRUE; }
            if (dropped) {
                HWND editor = property->m_pWndInPlace ? property->m_pWndInPlace->m_hWnd : nullptr;
                RetailControlCall<void>(property, 20);
                if (::IsWindow(editor)) impl__SetFocus_CWnd__QEAAPEAV1_XZ(pThis->m_pSel->m_pWndInPlace);
            }
            if (!RetailControlCall<BOOL>(pThis, 100, TRUE)) ::MessageBeep(UINT(-1));
            impl__SetFocus_CWnd__QEAAPEAV1_XZ(pThis); return TRUE;
        }
        if (key == VK_UP || key == VK_DOWN) {
            if (property->m_lstOptions.size() > 1) RetailControlCall<BOOL>(property, 45, BOOL(key != VK_UP));
            else if (property->m_pWndInPlace && ::IsWindow(property->m_pWndInPlace->m_hWnd))
                ::SendMessageW(property->m_pWndInPlace->m_hWnd, WM_KEYDOWN, pMsg->wParam, pMsg->lParam);
            return TRUE;
        }
        if (!property->m_bAllowEdit) { RetailControlCall<BOOL>(property, 23, key); return TRUE; }
        return RetailControlCall<BOOL>(pThis, 110, key);
    }
    if (pMsg->message < WM_MOUSEMOVE || pMsg->message > 0x20e) return FALSE;
    CPoint point; ::GetCursorPos(reinterpret_cast<POINT*>(&point)); ::ScreenToClient(pThis->m_hWnd, reinterpret_cast<POINT*>(&point));
    auto bounds = [&](CWnd* window) { CRect rect; ::GetClientRect(window->m_hWnd, reinterpret_cast<RECT*>(&rect));
        ::MapWindowPoints(window->m_hWnd, pThis->m_hWnd, reinterpret_cast<POINT*>(&rect), 2); return rect; };
    auto forward = [&](CWnd* window) {
        CPoint local = point; ::MapWindowPoints(pThis->m_hWnd, window->m_hWnd, reinterpret_cast<POINT*>(&local), 1);
        ::SendMessageW(window->m_hWnd, pMsg->message, pMsg->wParam, MAKELPARAM(local.x, local.y)); return TRUE;
    };
    if (property->m_pWndSpin && bounds(property->m_pWndSpin).PtInRect(point)) return forward(property->m_pWndSpin);
    auto* editor = property->m_pWndInPlace;
    if (!property->m_bAllowEdit) ::HideCaret(editor->m_hWnd);
    CRect editRect = bounds(editor);
    if (editRect.PtInRect(point) && pMsg->message == WM_LBUTTONDBLCLK && RetailControlCall<BOOL>(property, 19, point)) return TRUE;
    if (editRect.PtInRect(point) && pMsg->message == WM_RBUTTONDOWN && !property->m_bAllowEdit) return TRUE;
    bool down = pMsg->message == WM_LBUTTONDOWN || pMsg->message == WM_RBUTTONDOWN || pMsg->message == WM_MBUTTONDOWN || pMsg->message == WM_NCLBUTTONDOWN;
    if (!editRect.PtInRect(point) && down) {
        if (property->m_rectButton.PtInRect(point)) {
            CString previous = RetailControlString(property, 11); WaitCursorScope wait;
            RetailControlCall<void>(pThis, 99, point);
            if (previous != RetailControlString(pThis->m_pSel, 11)) RetailControlCall<void>(pThis, 95, pThis->m_pSel);
            return TRUE;
        }
        if (!RetailControlCall<BOOL>(pThis, 100, TRUE)) return TRUE;
        return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
    }
    return forward(editor);
}

// Retail mfc140u RVA 0xcb870.
// Symbol: ?ProcessClipboardAccelerators@CMFCPropertyGridCtrl@@MEAAHI@Z
extern "C" int MS_ABI impl__ProcessClipboardAccelerators_CMFCPropertyGridCtrl__MEAAHI_Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nChar) {
    auto* property = pThis->m_pSel;
    if (!property || !property->m_pWndInPlace || !property->m_pWndInPlace->m_hWnd) return FALSE;
    BOOL control = (::GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    BOOL shift = (::GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    UINT message;
    if (control && (nChar == 'C' || nChar == VK_INSERT)) message = WM_COPY;
    else if ((control && nChar == 'V') || (shift && nChar == VK_INSERT)) message = WM_PASTE;
    else if ((control && nChar == 'X') || (shift && nChar == VK_DELETE)) message = WM_CUT;
    else return FALSE;
    ::SendMessageW(property->m_pWndInPlace->m_hWnd, message, 0, 0);
    return TRUE;
}

// Retail mfc140u RVA 0xc6a60.
// Symbol: ?ReposProperties@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    pThis->m_lstTerminalProps.clear();
    if (pThis->m_ToolTip.m_hWnd) {
        while (pThis->m_nTooltipsCount > 0) {
            TOOLINFOW tool = {sizeof(tool)};
            tool.hwnd = pThis->m_hWnd; tool.uId = pThis->m_nTooltipsCount--;
            ::SendMessageW(pThis->m_ToolTip.m_hWnd, TTM_DELTOOLW, 0, LPARAM(&tool));
        }
    }
    int y = pThis->m_rectList.top - pThis->m_nVertScrollOffset * pThis->m_nRowHeight - 1;
    if (pThis->m_bAlphabeticMode) {
        auto appendTerminal = [&](auto&& recurse, CMFCPropertyGridProperty* property) -> void {
            if (property->m_bGroup && !property->m_bIsValueList) {
                property->m_Rect.SetRectEmpty();
                for (auto* child : property->m_lstSubItems) recurse(recurse, child);
            } else {
                auto pos = pThis->m_lstTerminalProps.begin();
                for (; pos != pThis->m_lstTerminalProps.end(); ++pos)
                    if (RetailControlCall<int>(pThis, 111, *pos, property) > 0) break;
                pThis->m_lstTerminalProps.insert(pos, property);
            }
        };
        for (auto* property : pThis->m_lstProps) appendTerminal(appendTerminal, property);
        for (auto* property : pThis->m_lstTerminalProps) impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(property, &y);
    } else for (auto* property : pThis->m_lstProps) impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(property, &y);
}

// Symbol: ?SetCurrFont@CMFCPropertyGridCtrl@@IEAAPEAUHFONT__@@PEAVCDC@@@Z
// Transcribed from retail entry RVA 0xc6e30 (mfc140u):
//     HFONT hFont = m_hFont != NULL ? m_hFont : (HFONT)::GetStockObject(DEFAULT_GUI_FONT);   // +0x578; 0x11
//     return (HFONT)::SelectObject(pDC != NULL ? pDC->m_hDC : NULL, hFont);                  // CDC +0x8; tail-jump
// (Retail selects into a NULL HDC when pDC is NULL; that is transcribed as-is,
// SelectObject then fails and returns NULL.)
extern "C" HFONT MS_ABI impl__SetCurrFont_CMFCPropertyGridCtrl__IEAAPEAUHFONT____PEAVCDC___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    HFONT hFont = pThis != nullptr ? WndState(pThis).m_hFont : nullptr;
    if (hFont == nullptr) hFont = static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    const HDC hdc = pDC != nullptr ? pDC->GetSafeHdc() : nullptr;
    return static_cast<HFONT>(::SelectObject(hdc, hFont));
}

// Symbol: ?SetScrollSizes@CMFCPropertyGridCtrl@@IEAAXXZ
// Retail entry RVA 0xc9c60 (mfc140u):
//     if (m_wndScrollVert.m_hWnd == NULL) return;                                  // +0x460 / +0x4a0
//     if (m_nRowHeight == 0) { m_nVertScrollTotal = m_nVertScrollPage = 0; m_nVertScrollOffset = 0; }   // +0x5bc; +0x5c8/+0x5cc; +0x5c4
//     else {
//         m_nVertScrollPage  = m_rectList.Height() / m_nRowHeight - 1;             // +0x590
//         m_nVertScrollTotal = GetTotalItems(FALSE);                               // ?GetTotalItems@ 0xc9da0
//         if (m_nVertScrollTotal <= m_nVertScrollPage) m_nVertScrollTotal = m_nVertScrollPage = 0;
//         m_nVertScrollOffset = min(m_nVertScrollOffset, m_nVertScrollTotal);
//     }
//     SCROLLINFO si = {sizeof si, SIF_RANGE | SIF_PAGE | SIF_POS, 0, m_nVertScrollTotal, m_nVertScrollPage, m_nVertScrollOffset};
//     SetScrollInfo(SB_VERT, &si, TRUE);                                           // CWnd::SetScrollInfo 0x28e890 -> the GetScrollBarCtrl override
//     ::EnableScrollBar(m_wndScrollVert.m_hWnd, SB_CTL, m_nVertScrollTotal > 0 ? ESB_ENABLE_BOTH : ESB_DISABLE_BOTH);
//     m_wndScrollVert.EnableWindow(TRUE);                                          // ?EnableWindow@CWnd@@ 0x2a9b30
extern "C" void MS_ABI impl__SetScrollSizes_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis || !pThis->m_wndScrollVert.m_hWnd) return;
    if (!pThis->m_nRowHeight) pThis->m_nVertScrollTotal = pThis->m_nVertScrollPage = pThis->m_nVertScrollOffset = 0;
    else {
        pThis->m_nVertScrollPage = pThis->m_rectList.Height() / pThis->m_nRowHeight - 1;
        pThis->m_nVertScrollTotal = impl__GetTotalItems_CMFCPropertyGridCtrl__IEBAHH_Z(pThis, FALSE);
        if (pThis->m_nVertScrollTotal <= pThis->m_nVertScrollPage) pThis->m_nVertScrollTotal = pThis->m_nVertScrollPage = 0;
        pThis->m_nVertScrollOffset = (std::min)(pThis->m_nVertScrollOffset, pThis->m_nVertScrollTotal);
    }
    SCROLLINFO info{sizeof(info), SIF_RANGE | SIF_PAGE | SIF_POS, 0, pThis->m_nVertScrollTotal, UINT(pThis->m_nVertScrollPage), pThis->m_nVertScrollOffset, 0};
    ::SetScrollInfo(pThis->m_wndScrollVert.m_hWnd, SB_CTL, &info, TRUE);
    ::EnableScrollBar(pThis->m_wndScrollVert.m_hWnd, SB_CTL, pThis->m_nVertScrollTotal > 0 ? ESB_ENABLE_BOTH : ESB_DISABLE_BOTH);
    ::EnableWindow(pThis->m_wndScrollVert.m_hWnd, TRUE);
}

// Symbol: ?SetVSDotNetLook@CMFCPropertyGridCtrl@@QEAAXH@Z
// Transcribed from retail entry RVA 0xcb170 (mfc140u):
//     m_bVSDotNetLook = bSet;                                                       // +0x558
//     if (m_hWnd != NULL) ::RedrawWindow(m_hWnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
extern "C" void MS_ABI impl__SetVSDotNetLook_CMFCPropertyGridCtrl__QEAAXH_Z(CMFCPropertyGridCtrl* pThis, int bSet) {
    if (!pThis) return;
    WndState(pThis).m_bVSDotNetLook = bSet ? TRUE : FALSE;
    if (pThis->m_hWnd != nullptr) {
        ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
    }
}

// Symbol: ?TrackDescr@CMFCPropertyGridCtrl@@IEAAXH@Z
// Transcribed from retail entry RVA 0xc7f60 (mfc140u):
//     CClientDC dc(this);                                              // 0x2a3b20 / ~ 0x2a3be0
//     if (!m_rectTrackDescr.IsRectEmpty()) dc.InvertRect(m_rectTrackDescr);   // +0x5e0; ::IsRectEmpty, ::InvertRect
//     if (nOffset == INT_MIN) { m_rectTrackDescr.SetRectEmpty(); return; }
//     CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);
//     nOffset = max(nOffset, rectClient.top + m_nHeaderHeight + m_nRowHeight);   // +0x5b8, +0x5bc
//     nOffset = min(nOffset, rectClient.bottom - m_nRowHeight);
//     m_rectTrackDescr = rectClient;
//     m_rectTrackDescr.top = nOffset - 1;  m_rectTrackDescr.bottom = nOffset + 1;
//     dc.InvertRect(m_rectTrackDescr);
// m_rectTrackDescr, m_nHeaderHeight and m_nRowHeight live in CMFCPropertyGridCtrl.
extern "C" void MS_ABI impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset) {
    if (!pThis) return;
    CMFCPropertyGridCtrl& wnd = WndState(pThis);
    alignas(16) unsigned char dcStorage[sizeof(CClientDC)];
    CClientDC* pDC = impl___0CClientDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CClientDC*>(dcStorage), pThis);
    if (!::IsRectEmpty(reinterpret_cast<RECT*>(&wnd.m_rectTrackDescr))) ::InvertRect(pDC->m_hDC, reinterpret_cast<RECT*>(&wnd.m_rectTrackDescr));
    if (nOffset == INT_MIN) {
        ::SetRectEmpty(reinterpret_cast<RECT*>(&wnd.m_rectTrackDescr));
    } else {
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(pThis->m_hWnd, &rectClient);
        nOffset = std::max(nOffset, static_cast<int>(rectClient.top) + wnd.m_nHeaderHeight + wnd.m_nRowHeight);
        nOffset = std::min(nOffset, static_cast<int>(rectClient.bottom) - wnd.m_nRowHeight);
        wnd.m_rectTrackDescr = rectClient;
        wnd.m_rectTrackDescr.top = nOffset - 1;
        wnd.m_rectTrackDescr.bottom = nOffset + 1;
        ::InvertRect(pDC->m_hDC, reinterpret_cast<RECT*>(&wnd.m_rectTrackDescr));
    }
    impl___1CClientDC__UEAA_XZ(pDC);
}

// Symbol: ?TrackHeader@CMFCPropertyGridCtrl@@IEAAXH@Z
// Transcribed from retail entry RVA 0xc7da0 (mfc140u):
//     CClientDC dc(this);
//     if (!m_rectTrackHeader.IsRectEmpty() && !m_bShowDragContext)    // +0x5d0, +0x604
//         dc.InvertRect(m_rectTrackHeader);
//     if (nOffset < 0) { m_rectTrackHeader.SetRectEmpty(); return; }
//     m_rectTrackHeader = m_rectList;                                  // +0x590
//     m_rectTrackHeader.left += nOffset;
//     m_rectTrackHeader.right = m_rectTrackHeader.left + 1;
//     if (m_bShowDragContext) {
//         CRect rectClient; ::GetClientRect(m_hWnd, &rectClient);
//         m_nLeftColumnWidth = min(max(m_nRowHeight, nOffset),         // +0x5c0, +0x5bc
//                                  rectClient.Width() - ::GetSystemMetrics(SM_CXHSCROLL) - 5);
//         HDITEM hdItem; hdItem.mask = HDI_WIDTH; hdItem.cxy = m_nLeftColumnWidth + 2;
//         GetHeaderCtrl().SetItem(0, &hdItem);                         // vslot 91; HDM_SETITEM 0x120c
//         hdItem.cxy = rectClient.Width() + 10;
//         GetHeaderCtrl().SetItem(1, &hdItem);
//     } else dc.InvertRect(m_rectTrackHeader);
// (The min/max is exactly retail's two-branch compare against
// Width - SM_CXHSCROLL(0x15) - 5.)  m_rectList is ListRectOf; the other members
// live in CMFCPropertyGridCtrl.  DEVIATION (as in OnLButtonUp / OnLButtonDblClk
// above): OpenMFC has no header control, so the two HDM_SETITEM calls are
// skipped; the column width is still stored.
extern "C" void MS_ABI impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset) {
    if (!pThis) return;
    CMFCPropertyGridCtrl& wnd = WndState(pThis);
    alignas(16) unsigned char dcStorage[sizeof(CClientDC)];
    CClientDC* pDC = impl___0CClientDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CClientDC*>(dcStorage), pThis);
    if (!::IsRectEmpty(reinterpret_cast<RECT*>(&wnd.m_rectTrackHeader)) && !wnd.m_bShowDragContext) {
        ::InvertRect(pDC->m_hDC, reinterpret_cast<RECT*>(&wnd.m_rectTrackHeader));
    }
    if (nOffset < 0) {
        ::SetRectEmpty(reinterpret_cast<RECT*>(&wnd.m_rectTrackHeader));
    } else {
        const CRect rectList = ListRectOf(pThis);
        wnd.m_rectTrackHeader = {rectList.left, rectList.top, rectList.right, rectList.bottom};
        wnd.m_rectTrackHeader.left += nOffset;
        wnd.m_rectTrackHeader.right = wnd.m_rectTrackHeader.left + 1;
        if (wnd.m_bShowDragContext) {
            RECT rectClient = {0, 0, 0, 0};
            ::GetClientRect(pThis->m_hWnd, &rectClient);
            const int nMaxWidth = static_cast<int>(rectClient.right - rectClient.left) - ::GetSystemMetrics(SM_CXHSCROLL) - 5;
            wnd.m_nLeftColumnWidth = std::min(std::max(wnd.m_nRowHeight, nOffset), nMaxWidth);
            GridHeaderWidths(pThis, rectClient.right - rectClient.left);
        } else {
            ::InvertRect(pDC->m_hDC, reinterpret_cast<RECT*>(&wnd.m_rectTrackHeader));
        }
    }
    impl___1CClientDC__UEAA_XZ(pDC);
}

// Symbol: ?TrackToolTip@CMFCPropertyGridCtrl@@IEAAXVCPoint@@@Z
// Retail entry RVA 0xc8060 (mfc140u):
//     if (m_bTracking || m_bTrackingDescr) return;                                     // +0x5f0, +0x5f4
//     CPoint ptScreen = point; ::ClientToScreen(m_hWnd, &ptScreen);                     // a stack copy; `point` stays in client coordinates
//     CRect rectTT; ::GetWindowRect(m_IPToolTip.m_hWnd, &rectTT);                        // +0x388
//     if (::PtInRect(&rectTT, ptScreen) && ::IsWindowVisible(m_IPToolTip.m_hWnd)) return;
//     if (!::IsWindowVisible(m_IPToolTip.m_hWnd)) ::SetRectEmpty(&rectTT);
//     if (::GetCapture() == m_hWnd) ::ReleaseCapture();
//     CMFCPropertyGridProperty* pProp = HitTest(point, NULL, FALSE);                    // ?HitTest@ 0xc8630; the client point
//     if (pProp == NULL || labs(point.x - m_nLeftColumnWidth - m_rectList.left) <= 2) { m_IPToolTip.Deactivate(); return; }   // ?Deactivate@CMFCPropertyGridToolTipCtrl@@ 0xccd80
//     if (pProp->m_bInPlaceEdit) return;                                                // +0x6c
//     CString strTip; CRect rectTip = pProp->m_Rect; BOOL bValue = FALSE;               // +0x44
//     if (point.x < m_rectList.left + m_nLeftColumnWidth) {
//         if (pProp->m_bGroup) { rectTip.left += m_nRowHeight; if (point.x <= rectTip.left) { m_IPToolTip.Deactivate(); return; } }   // +0x70
//         if (pProp-><+0x84 name-truncated flag>) {
//             BOOL bShow = TRUE;
//             if (<+0x550 grid flag>) bShow = RetailControlString(pProp, 24).IsEmpty();       // property vslot 24
//             if (bShow) strTip = pProp->m_strName;                                     // +0xa0
//         }
//     } else {
//         if (pProp-><+0x88 value-truncated flag>) {
//             BOOL bShow = TRUE;
//             if (<+0x550>) bShow = RetailControlString(pProp, 25).IsEmpty();                 // property vslot 25
//             if (bShow) strTip = RetailControlString(pProp, 11);                              // vslot 11
//         }
//         rectTip.left = m_rectList.left + m_nLeftColumnWidth + 1; bValue = TRUE;
//     }
//     if (strTip.IsEmpty()) { m_IPToolTip.Deactivate(); return; }
//     ClientToScreen(&rectTip);
//     if (rectTip.TopLeft() == rectTT.TopLeft()) return;                                 // already shown there
//     m_IPToolTip.<+0x100> = 4;                                                          // grid +0x448 = m_IPToolTip (+0x348) + 0x100
//     m_IPToolTip.SetFont(bValue && pProp-><+0x8c modified flag> && m_bMarkModifiedProperties   // +0x55c
//                         ? &m_fontBold : CFont::FromHandle((HFONT)::SendMessage(m_hWnd, WM_GETFONT, 0, 0)));   // WM_SETFONT to +0x388
//     m_IPToolTip.Track(rectTip, strTip);                                               // ?Track@CMFCPropertyGridToolTipCtrl@@ 0xcc9f0
//     SetCapture();                                                                     // ::SetCapture(m_hWnd) -> ?FromHandle@CWnd@@
// (Only the offsets above are read from the image; the +0x84 / +0x88 / +0x8c /
// +0x550 flag names are not established here.)
extern "C" void MS_ABI impl__TrackToolTip_CMFCPropertyGridCtrl__IEAAXVCPoint___Z(CMFCPropertyGridCtrl* pThis, CPoint point) {
    if (!pThis || pThis->m_bTracking || pThis->m_bTrackingDescr) return;
    auto& tooltip = pThis->m_IPToolTip;
    POINT screen{point.x, point.y}; ::ClientToScreen(pThis->m_hWnd, &screen);
    RECT previous{}; ::GetWindowRect(tooltip.m_hWnd, &previous);
    if (::PtInRect(&previous, screen) && ::IsWindowVisible(tooltip.m_hWnd)) return;
    if (!::IsWindowVisible(tooltip.m_hWnd)) ::SetRectEmpty(&previous);
    if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
    auto deactivate = [&] { impl__Deactivate_CMFCPropertyGridToolTipCtrl__QEAAXXZ(&tooltip); };
    auto* prop = impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, point, nullptr, FALSE);
    if (!prop || std::abs(point.x - pThis->m_nLeftColumnWidth - pThis->m_rectList.left) <= 2) { deactivate(); return; }
    if (prop->m_bInPlaceEdit) return;
    CString text;
    CRect rect = prop->m_Rect;
    BOOL value = FALSE;
    if (point.x < pThis->m_rectList.left + pThis->m_nLeftColumnWidth) {
        if (prop->m_bGroup) {
            rect.left += pThis->m_nRowHeight;
            if (point.x <= rect.left) { deactivate(); return; }
        }
        if (prop->m_bNameIsTruncated && (!pThis->m_bAlwaysShowUserTT || RetailControlString(prop, 24).IsEmpty())) text = prop->m_strName;
    } else {
        if (prop->m_bValueIsTruncated && (!pThis->m_bAlwaysShowUserTT || RetailControlString(prop, 25).IsEmpty())) text = RetailControlString(prop, 11);
        rect.left = pThis->m_rectList.left + pThis->m_nLeftColumnWidth + 1;
        value = TRUE;
    }
    if (text.IsEmpty()) { deactivate(); return; }
    ::ClientToScreen(pThis->m_hWnd, reinterpret_cast<POINT*>(&rect.left));
    ::ClientToScreen(pThis->m_hWnd, reinterpret_cast<POINT*>(&rect.right));
    if (rect.left == previous.left && rect.top == previous.top) return;
    tooltip.m_nTextMargin = 4;
    HFONT font = value && prop->m_bIsModified && pThis->m_bMarkModifiedProperties
        ? static_cast<HFONT>(pThis->m_fontBold.m_hObject) : reinterpret_cast<HFONT>(::SendMessageW(pThis->m_hWnd, WM_GETFONT, 0, 0));
    ::SendMessageW(tooltip.m_hWnd, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
    impl__Track_CMFCPropertyGridToolTipCtrl__QEAAXVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(&tooltip, static_cast<RECT*>(rect), &text);
    impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::SetCapture(pThis->m_hWnd));
}

// Symbol: ?UpdateColor@CMFCPropertyGridCtrl@@UEAAXK@Z
// Transcribed from retail entry RVA 0xcad10 (mfc140u):
//     if (m_pSel == NULL || !m_pSel->IsKindOf(RUNTIME_CLASS(CMFCPropertyGridColorProperty))) return;   // +0x678; 0x234cf0
//     CMFCPropertyGridColorProperty* pColorProp = (CMFCPropertyGridColorProperty*)m_pSel;
//     COLORREF colorOld = pColorProp->m_Color;                                      // +0x160
//     pColorProp->SetColor(color);                                                  // ?SetColor@CMFCPropertyGridColorProperty@@ 0xc51e0
//     if (color != colorOld) OnPropertyChanged(m_pSel);                             // grid vslot 95
//     if (color == (COLORREF)-1 && m_pSel->m_pWndInPlace != NULL && ::IsWindow(m_pSel->m_pWndInPlace->m_hWnd))   // +0x100
//         m_pSel->m_pWndInPlace->SetWindowText(L"");                                // ?SetWindowTextW@CWnd@@ 0x2a9790
//     RetailControlCall<int>(m_pSel, 12);                                                      // property vslot 12
// m_pSel is CMFCPropertyGridCtrl::current.  m_Color is read at its retail
// offset +0x160 (pinned in CMFCPropertyGridColorProperty.cpp's ColorPropertyTail).
// OpenMFC never creates an in-place edit window, so the SetWindowText branch is
// not reachable.  Vslot 12 is dispatched to the colour property's own
// OnUpdateValue thunk (the selection was just proved to be one), since objects
// built by its constructor keep the OpenMFC base vptr.
extern "C" void MS_ABI impl__UpdateColor_CMFCPropertyGridCtrl__UEAAXK_Z(CMFCPropertyGridCtrl* pThis, unsigned long color) {
    CMFCPropertyGridProperty* pSel = CurSelOf(pThis);
    if (pSel == nullptr) return;
    if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pSel, impl__GetThisClass_CMFCPropertyGridColorProperty__SAPEAUCRuntimeClass__XZ())) return;
    COLORREF colorOld;
    std::memcpy(&colorOld, reinterpret_cast<const unsigned char*>(pSel) + 0x160, sizeof colorOld);
    impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(pSel, color);
    if (color != colorOld) {
        RetailControlCall<void>(pThis, 95 , pSel);
    }
    (void)impl__OnUpdateValue_CMFCPropertyGridColorProperty__UEAAHXZ(pSel);
}
