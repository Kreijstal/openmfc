#include "openmfc/afxstat_.h"
// CMFCPropertyGridCtrl — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include <cstddef>   // offsetof (AfxThreadStateMirror pins below)


// Implementations this unit calls that are defined with their own class.
extern "C" void MS_ABI impl__OnDrawName_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect);
extern "C" void MS_ABI impl__OnDrawValue_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, CRect rect);

// ---------------------------------------------------------------------------
// Retail layout notes for the message handlers below (all offsets read from
// the mfc140u.dll disassembly; bodies are byte-identical to mfc140.dll).
//
// Retail CMFCPropertyGridCtrl is 0x6b8 bytes -- its ctor (RVA 0xc5ef0,
// mfc140u) writes members up to +0x6b0.  OpenMFC's object is CWnd (0xe8) plus
// 128 bytes of padding, so none of the members the retail handlers touch has a
// home in the object.  The list/selection members are already modelled by the
// PropertyGridCtrlState side table in detail/MfccoreSupport.h:
//     +0x608 CList m_lstProps            -> state->properties
//     +0x678 CMFCPropertyGridProperty* m_pSel -> state->current
//     +0x5a4 int m_nDescrRows            -> state->descriptionRows
//     +0x684..+0x69c seven COLORREFs     -> state->customColors[0..6]
// The same side table records window resources and layout metrics.
//     +0x0e8 CToolTipCtrl m_ToolTip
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
// PropertyGridPropertyState holds the row, flags and owned child windows.
//
// Property vtable slots (mfc140u vftable 0x1802fb460) dispatched below, all
// through the sibling's impl__ thunks (the OpenMFC vtable is not the retail
// one): 11 FormatProperty, 12 OnUpdateValue, 16 OnEndEdit, 17 OnClickButton,
// 18 OnClickValue, 19 OnDblClk, 20 OnSelectCombo, 21 OnCloseCombo,
// 22 OnSetCursor, 23 PushChar, 26 OnClickName, 27 OnRClickName,
// 28 OnRClickValue (26..28 are `ret` in retail: entry 0x27d0), 34 OnCtlColor,
// 37 OnKillFocus (`mov eax,1; ret`: entry 0x3a60), 40 IsProcessFirstClick
// (same `return TRUE` body).
// Grid vtable slots (mfc140u vftable 0x1802fab48) dispatched below, through
// this file's own thunks: 94 AdjustLayout, 95 OnPropertyChanged, 98 EditItem,
// 99 OnClickButton, 100 EndEditItem, 103 InitHeader, 104 Init, 106 OnDraw,
// 107 OnDrawBorder, 108 OnDrawList, 109 OnDrawDescription,
// 110 ProcessClipboardAccelerators.
// ---------------------------------------------------------------------------

// Thunks defined in this file further down that the handlers call.
extern "C" void MS_ABI impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis);
extern "C" void MS_ABI impl__EnableHeaderCtrl_CMFCPropertyGridCtrl__QEAAXHPEB_W0_Z(
    CMFCPropertyGridCtrl* pThis, int bEnable, const wchar_t* lpszLeftColumn, const wchar_t* lpszRightColumn);
extern "C" void MS_ABI impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(CMFCPropertyGridCtrl* pThis, CWnd* pNewWnd);
extern "C" void MS_ABI impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z(
    const CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp);
extern "C" void MS_ABI impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar);
extern "C" void MS_ABI impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis);
extern "C" void MS_ABI impl__SetVSDotNetLook_CMFCPropertyGridCtrl__QEAAXH_Z(CMFCPropertyGridCtrl* pThis, int bSet);
extern "C" void MS_ABI impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset);
extern "C" void MS_ABI impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset);
extern "C" void MS_ABI impl__TrackToolTip_CMFCPropertyGridCtrl__IEAAXVCPoint___Z(CMFCPropertyGridCtrl* pThis, CPoint point);

// Thunks defined elsewhere in the tree (each grepped to its definition):
//   core/window/Thunks.cpp     : Default@CWnd, OnSetFocus@CWnd, OnDestroy@CWnd,
//                                OnGetObject@CWnd, SetFocus@CWnd
//   core/window/CWnd.cpp       : FromHandle@CWnd, SendChildNotifyLastMsg@CWnd, OnNotify@CWnd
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
//   featurepack/propertygrid/CMFCPropertyGridProperty.cpp : OnClickButton / OnClickValue /
//                                OnDblClk / PushChar / OnSetCursor / OnDrawDescription /
//                                HasButton / OnCtlColor
//   featurepack/propertygrid/Thunks.cpp : Redraw@CMFCPropertyGridProperty
//   core/window/CWnd.cpp       : PreTranslateMessage@CWnd
//   detail/CWinAppSupport.cpp  : impl__AfxGetThreadState
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, void* pOldWnd);
extern "C" void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* pThis);
extern "C" __int64 MS_ABI impl__OnGetObject_CWnd__IEAA_J_K_J_Z(CWnd* pThis, unsigned __int64 wParam, __int64 lParam);
extern "C" void* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" int MS_ABI impl__SendChildNotifyLastMsg_CWnd__QEAAHPEA_J_Z(CWnd* pThis, LONGLONG* pResult);
extern "C" int MS_ABI impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(CWnd* pThis, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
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
extern "C" void MS_ABI impl___0CTagManager__QEAA_PEB_W_Z(void* pThis, const wchar_t* lpszBuffer);
extern "C" void MS_ABI impl___1CTagManager__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    void* pThis, const wchar_t* lpszTag, CString* pValue, int bTrim);
extern "C" int MS_ABI impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const char* pszUTF8, CString* pStrResult, int cbUTF8);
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
extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(UINT, HCURSOR, HBRUSH, HICON);
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);
extern "C" int MS_ABI impl__OnEdit_CMFCPropertyGridProperty__UEAAHPEAUtagPOINT___Z(CMFCPropertyGridProperty*, POINT*);
extern "C" int MS_ABI impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(CMFCPropertyGridCtrl*, int);
extern "C" void MS_ABI impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(CMFCPropertyGridCtrl*, CMFCPropertyGridProperty*, int);
extern "C" void MS_ABI impl__InitHeader_CMFCPropertyGridCtrl__UEAAXXZ(CMFCPropertyGridCtrl*);
extern "C" void MS_ABI impl__SetScrollSizes_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl*);
extern "C" void MS_ABI impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(CMFCPropertyGridProperty*, int*);
extern "C" int MS_ABI impl__ProcessClipboardAccelerators_CMFCPropertyGridCtrl__MEAAHI_Z(CMFCPropertyGridCtrl*, unsigned);
extern "C" int MS_ABI impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z(CMFCPropertyGridProperty*, int);
extern "C" CMFCPropertyGridProperty* MS_ABI impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(CMFCPropertyGridProperty*, CPoint, int*);
extern "C" void MS_ABI impl__OnDrawValue_CMFCPropertyGridColorProperty__UEAAXPEAVCDC__VCRect___Z(void*, CDC*, CRect);
extern "C" void MS_ABI impl__OnDrawDescription_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z(CMFCPropertyGridCtrl*, CDC*, CRect);
extern "C" void MS_ABI impl__OnDrawExpandBox_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(CMFCPropertyGridProperty*, CDC*, CRect);
void CloseGridColorPopup(CMFCPropertyGridProperty*);
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z(
    CMFCPropertyGridProperty* pThis, CDC* pDC, unsigned int nCtlColor);

namespace {

using AfxThreadStateMirror = _AFX_THREAD_STATE;
using PropertyGridWndState = PropertyGridCtrlState;
PropertyGridWndState& WndState(const CMFCPropertyGridCtrl* ctrl) {
    return EnsurePropertyGridCtrlState(ctrl);
}

void ReleaseGridWindows(PropertyGridCtrlState& grid) {
    if (grid.toolTip) ::DestroyWindow(grid.toolTip);
    grid.toolTip = nullptr;
    grid.toolCount = 0;
    grid.trackedText.clear();
    if (grid.header) ::DestroyWindow(grid.header);
    grid.header = nullptr;
    grid.scrollBar.reset();
}

TOOLINFOW ToolInfo(HWND owner, UINT_PTR id) {
    TOOLINFOW tool{};
    tool.cbSize = sizeof(tool);
    tool.hwnd = owner;
    tool.uId = id;
    return tool;
}

void HideTrackedTip(CMFCPropertyGridCtrl* ctrl) {
    auto* grid = FindMutablePropertyGridCtrlState(ctrl);
    if (!grid || !grid->toolTip || grid->trackedText.empty()) return;
    auto tool = ToolInfo(ctrl->m_hWnd, 0);
    ::SendMessageW(grid->toolTip, TTM_TRACKACTIVATE, FALSE, reinterpret_cast<LPARAM>(&tool));
    grid->trackedText.clear();
}

void EditorLostFocus(CMFCPropertyGridCtrl* ctrl, bool combo) {
    auto* grid = FindMutablePropertyGridCtrlState(ctrl);
    auto* item = grid ? FindMutablePropertyGridPropertyState(grid->current) : nullptr;
    if (!item || item->buttonDown || item->endingEdit || !grid->current->IsEnabled()) return;
    CWnd* child = (combo ? item->combo : item->edit).get();
    HWND focus = ::GetFocus();
    if (!child || ::IsChild(ctrl->m_hWnd, focus)) return;
    HWND editor = child->GetSafeHwnd();
    if (!impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(ctrl, TRUE)) {
        if (::IsWindow(editor)) ::SetFocus(editor);
    } else if (auto* live = FindMutablePropertyGridCtrlState(ctrl)) {
        live->bFocused = focus == ctrl->m_hWnd;
        ctrl->Invalidate(FALSE);
    }
}

// m_pSel (+0x678) -> PropertyGridCtrlState::current.
CMFCPropertyGridProperty* CurSelOf(const CMFCPropertyGridCtrl* pCtrl) {
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(pCtrl);
    return state ? state->current : nullptr;
}

// m_bDescriptionArea (+0x54c): EnableDescriptionArea above models it as
// SetDescriptionRows(2 / 0), so a non-zero row count is the flag.
BOOL DescriptionAreaOf(const CMFCPropertyGridCtrl* pCtrl) {
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(pCtrl);
    return (state && state->descriptionRows > 0) ? TRUE : FALSE;
}

CRect ListRectOf(const CMFCPropertyGridCtrl* ctrl) {
    const auto* grid = FindPropertyGridCtrlState(ctrl);
    return grid ? grid->listRect : CRect{};
}

CRect PropRectOf(CMFCPropertyGridCtrl* ctrl, CMFCPropertyGridProperty* prop) {
    const auto* item = FindPropertyGridPropertyState(prop);
    return item && item->owner == ctrl ? item->row : CRect{};
}

BOOL IsGroupOf(const CMFCPropertyGridProperty* prop) {
    const auto* item = FindPropertyGridPropertyState(prop);
    return item && (item->kind == PropertyGridKind::Group || !item->subItems.empty());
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
        impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A);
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
// Use the standard sizing cursors if the client has no MFC cursor resources.
inline void EnsureSplitterCursors() {
    EnsureGlobalDataInitialized();
    if (GlobalDataPtr(kGlobalDataCurStretch) == nullptr) {
        auto cursor = LoadAfxCursor(kIdcHSplitBar);
        SetGlobalDataPtr(kGlobalDataCurStretch, cursor ? cursor : ::LoadCursorW(nullptr, IDC_SIZEWE));
    }
    if (GlobalDataPtr(kGlobalDataCurStretchV) == nullptr) {
        auto cursor = LoadAfxCursor(kIdcVSplitBar);
        SetGlobalDataPtr(kGlobalDataCurStretchV, cursor ? cursor : ::LoadCursorW(nullptr, IDC_SIZENS));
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

void ClickButtonAndNotify(CMFCPropertyGridCtrl* ctrl, CMFCPropertyGridProperty* prop, CPoint point) {
    const auto* item = FindPropertyGridPropertyState(prop);
    if (!item || !item->HasButton()) return;
    const auto kind = item->kind;
    const CString before = prop->CMFCPropertyGridProperty::FormatProperty();
    WaitCursorScope wait;
    impl__OnClickButton_CMFCPropertyGridProperty__UEAAXVCPoint___Z(prop, point);
    // The font dialog and color palette notify on selection themselves.
    if (kind == PropertyGridKind::File && CurSelOf(ctrl) == prop &&
        before != prop->CMFCPropertyGridProperty::FormatProperty())
        impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z(ctrl, prop);
}

} // namespace

// Tool zero is the tracking tooltip for clipped text. Numbered callback
// tools cover the name and value cells currently visible in the viewport.
void AddGridTools(CMFCPropertyGridCtrl* ctrl, const CRect& row) {
    auto& grid = WndState(ctrl);
    if (!grid.toolTip) return;
    RECT visible{};
    if (!::IntersectRect(&visible, row, grid.listRect)) return;
    for (int col = 0; col < 2; ++col) {
        auto tool = ToolInfo(ctrl->m_hWnd, grid.toolCount + 1);
        tool.rect = visible;
        const int split = grid.listRect.left + grid.nLeftColumnWidth;
        if (col) tool.rect.left = split;
        else tool.rect.right = split;
        if (::IsRectEmpty(&tool.rect)) continue;
        tool.lpszText = LPSTR_TEXTCALLBACKW;
        if (::SendMessageW(grid.toolTip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&tool))) ++grid.toolCount;
    }
}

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
    CMFCPropertyGridProperty* prop = childID == CHILDID_SELF ? (FindPropertyGridCtrlState(pThis) ? FindPropertyGridCtrlState(pThis)->current : nullptr)
                                                             : PropertyGridPropertyFromChildID(pThis, childID);
    if (!prop) return S_FALSE;
    CString value = prop->CMFCPropertyGridProperty::FormatProperty();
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
    const PropertyGridCtrlState* ctrlState = FindPropertyGridCtrlState(pThis);
    if (!prop->IsEnabled()) pvarState->lVal |= STATE_SYSTEM_UNAVAILABLE;
    if (!prop->IsVisible()) pvarState->lVal |= STATE_SYSTEM_INVISIBLE;
    if (ctrlState && ctrlState->current == prop) pvarState->lVal |= STATE_SYSTEM_SELECTED | STATE_SYSTEM_FOCUSED;
    if (prop->GetSubItemsCount() > 0) pvarState->lVal |= prop->IsExpanded() ? STATE_SYSTEM_EXPANDED : STATE_SYSTEM_COLLAPSED;
    return S_OK;
}
// Symbol: ?get_accFocus@CMFCPropertyGridCtrl@@UEAAJPEAUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__get_accFocus_CMFCPropertyGridCtrl__UEAAJPEAUtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, VARIANT* pvarChild) {
    if (!pvarChild) return E_POINTER;
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(pThis);
    SetPropertyGridVariantChild(pvarChild, state ? PropertyGridChildIDFromProperty(pThis, state->current) : CHILDID_SELF);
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
// Symbol: ?EditItem@CMFCPropertyGridCtrl@@UEAAHPEAVCMFCPropertyGridProperty@@PEAUtagPOINT@@@Z
extern "C" int MS_ABI impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z(
    CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp, POINT* point) {
    const auto* item = FindPropertyGridPropertyState(pProp);
    if (!pThis || !item || item->owner != pThis || !pProp->IsEnabled() ||
        !pProp->IsVisible() || IsGroupOf(pProp)) return FALSE;
    HideTrackedTip(pThis);
    impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, pProp, TRUE);
    return impl__OnEdit_CMFCPropertyGridProperty__UEAAHPEAUtagPOINT___Z(pProp, point);
}
// Symbol: ?EndEditItem@CMFCPropertyGridCtrl@@UEAAHH@Z
extern "C" int MS_ABI impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(CMFCPropertyGridCtrl* pThis, int bUpdateData) {
    auto* prop = CurSelOf(pThis);
    auto* item = FindMutablePropertyGridPropertyState(prop);
    if (!item || !item->edit || item->endingEdit) return TRUE;
    item->endingEdit = true;
    const BOOL valid = !bUpdateData || prop->CMFCPropertyGridProperty::OnUpdateValue();
    // AFX_WM_PROPERTY_CHANGED is synchronous and may delete this property.
    if (FindPropertyGridPropertyState(prop) != item) return TRUE;
    if (valid) prop->CMFCPropertyGridProperty::OnEndEdit();
    item->endingEdit = false;
    return valid;
}
// Symbol: ?EnsureVisible@CMFCPropertyGridCtrl@@QEAAXPEAVCMFCPropertyGridProperty@@H@Z
extern "C" void MS_ABI impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(
    CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp, int bExpandParents) {
    const auto* item = FindPropertyGridPropertyState(pProp);
    if (!pThis || !item || item->owner != pThis) return;
    auto& grid = WndState(pThis);
    if (bExpandParents && !grid.alphabeticMode) {
        for (auto* parent = item->parent; parent; ) {
            if (!parent->IsExpanded()) parent->Expand(TRUE);
            const auto* ancestor = FindPropertyGridPropertyState(parent);
            parent = ancestor ? ancestor->parent : nullptr;
        }
    }
    if (item->row.IsRectEmpty()) pThis->AdjustLayout();
    if (!grid.nRowHeight || item->row.IsRectEmpty()) return;
    // The first row starts one pixel above the list. A partially visible
    // target needs a single line scroll, while a distant one needs a jump.
    const int top = grid.listRect.top - 1, bottom = grid.listRect.bottom;
    const auto& row = item->row;
    if (row.top >= top && row.bottom <= bottom) return;
    if (row.top < top && row.bottom >= top)
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_LINEUP, 0, nullptr);
    else if (row.bottom > bottom && row.top <= bottom)
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_LINEDOWN, 0, nullptr);
    else {
        const int index = grid.nVertScrollOffset + (row.top - top) / grid.nRowHeight;
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_THUMBPOSITION, index, nullptr);
    }
}
// Symbol: ?HitTest@CMFCPropertyGridCtrl@@QEBAPEAVCMFCPropertyGridProperty@@VCPoint@@PEAW4ClickArea@2@H@Z
extern "C" CMFCPropertyGridProperty* MS_ABI impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(
    CMFCPropertyGridCtrl* pThis, CPoint point, int* pClickArea, int) {
    auto* hit = PropertyGridHitTestByPoint(pThis, point);
    return hit ? impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(hit, point, pClickArea) : nullptr;
}
// Symbol: ?OnDrawProperty@CMFCPropertyGridCtrl@@UEBAHPEAVCDC@@PEAVCMFCPropertyGridProperty@@@Z
extern "C" int MS_ABI impl__OnDrawProperty_CMFCPropertyGridCtrl__UEBAHPEAVCDC__PEAVCMFCPropertyGridProperty___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, CMFCPropertyGridProperty* pProp) {
    const auto* grid = FindPropertyGridCtrlState(pThis);
    const auto* item = FindPropertyGridPropertyState(pProp);
    if (!grid || !item || !pDC || !pDC->GetSafeHdc()) return FALSE;
    CRect rect = item->row;
    if (rect.IsRectEmpty() || rect.bottom <= grid->listRect.top || rect.top >= grid->listRect.bottom) return FALSE;
    HDC dc = pDC->GetSafeHdc();
    const int saved = ::SaveDC(dc);
    const bool group = IsGroupOf(pProp);
    const bool selected = grid->current == pProp;
    const int split = grid->listRect.left + grid->nLeftColumnWidth;
    COLORREF back = grid->customColors[group ? 2 : 0], text = grid->customColors[group ? 3 : 1];
    if (back == CLR_NONE) back = ::GetSysColor(group || !pProp->IsEnabled() ? COLOR_BTNFACE : COLOR_WINDOW);
    if (text == CLR_NONE) text = ::GetSysColor(pProp->IsEnabled() ? COLOR_WINDOWTEXT : COLOR_GRAYTEXT);
    ::SetBkColor(dc, back);
    ::SetTextColor(dc, text);
    ::SetBkMode(dc, TRANSPARENT);
    ::ExtTextOutW(dc, 0, 0, ETO_OPAQUE, rect, nullptr, 0, nullptr);
    CRect name(rect.left, rect.top, group && grid->groupNameFullWidth ? rect.right : split, rect.bottom);
    if (selected) {
        ::FillRect(dc, name, ::GetSysColorBrush(COLOR_HIGHLIGHT));
        ::SetTextColor(dc, ::GetSysColor(COLOR_HIGHLIGHTTEXT));
    }
    if (group) {
        CRect box(name.left + 3, name.top + 3, name.left + grid->nRowHeight - 3, name.bottom - 3);
        impl__OnDrawExpandBox_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(pProp, pDC, box);
        name.left += grid->nRowHeight;
    }
    name.left += 4;
    impl__OnDrawName_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(pProp, pDC, name);
    if (!group) {
        ::SetTextColor(dc, text);
        if (grid->bMarkModifiedProperties && pProp->IsModified() && grid->hFontBold)
            ::SelectObject(dc, grid->hFontBold);
        CRect value(split + 4, rect.top, rect.right - 2, rect.bottom);
        if (selected && !item->button.IsRectEmpty()) {
            CRect button = item->button;
            value.right = button.left;
            const UINT pushed = item->buttonDown ? DFCS_PUSHED : 0;
            if (item->hasList || item->kind == PropertyGridKind::Color)
                ::DrawFrameControl(dc, button, DFC_SCROLL, DFCS_SCROLLCOMBOBOX | pushed);
            else {
                ::DrawFrameControl(dc, button, DFC_BUTTON, DFCS_BUTTONPUSH | pushed);
                ::DrawTextW(dc, L"...", -1, button, DT_CENTER | DT_SINGLELINE | DT_VCENTER);
            }
        }
        if (item->kind == PropertyGridKind::Color)
            impl__OnDrawValue_CMFCPropertyGridColorProperty__UEAAXPEAVCDC__VCRect___Z(pProp, pDC, value);
        else
            impl__OnDrawValue_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(pProp, pDC, value);
    }
    ::RestoreDC(dc, saved);
    return TRUE;
}
// Symbol: ?OnDraw@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    const auto* grid = FindPropertyGridCtrlState(pThis);
    if (!grid || !pDC || !pDC->GetSafeHdc()) return;
    HDC dc = pDC->GetSafeHdc();
    CRect client = grid->listRect;
    if (pThis->m_hWnd) ::GetClientRect(pThis->m_hWnd, client);
    ::FillRect(dc, client, grid->backgroundBrush ? grid->backgroundBrush : ::GetSysColorBrush(COLOR_WINDOW));
    const auto& list = grid->listRect;
    int saved = ::SaveDC(dc);
    ::SelectObject(dc, grid->hFont ? grid->hFont : ::GetStockObject(DEFAULT_GUI_FONT));
    ::IntersectClipRect(dc, list.left, list.top, list.right, list.bottom);
    for (auto* prop : VisiblePropertyGridItems(pThis))
        impl__OnDrawProperty_CMFCPropertyGridCtrl__UEBAHPEAVCDC__PEAVCMFCPropertyGridProperty___Z(pThis, pDC, prop);
    ::RestoreDC(dc, saved);
    if (grid->descriptionRows > 0) {
        client.top = list.bottom;
        impl__OnDrawDescription_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z(pThis, pDC, client);
    }
}
// Symbol: ?OnFillBackground@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridCtrl*, CDC* pDC, CRect rect) {
    if (!pDC || !pDC->GetSafeHdc()) return;
    RECT nativeRect = NativeRect(rect);
    ::ExtTextOutW(pDC->GetSafeHdc(), 0, 0, ETO_OPAQUE, &nativeRect, nullptr, 0, nullptr);
}
// Symbol: ?OnDrawList@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawList_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    impl__OnDraw_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(pThis, pDC);
}
// Symbol: ?SetCustomColors@CMFCPropertyGridCtrl@@QEAAXKKKKKKK@Z
extern "C" void MS_ABI impl__SetCustomColors_CMFCPropertyGridCtrl__QEAAXKKKKKKK_Z(
    CMFCPropertyGridCtrl* pThis, COLORREF c1, COLORREF c2, COLORREF c3, COLORREF c4, COLORREF c5, COLORREF c6, COLORREF c7) {
    if (!pThis) return;
    PropertyGridCtrlState& state = EnsurePropertyGridCtrlState(pThis);
    COLORREF values[7] = {c1, c2, c3, c4, c5, c6, c7};
    std::copy(std::begin(values), std::end(values), std::begin(state.customColors));
    if (state.backgroundBrush) ::DeleteObject(state.backgroundBrush);
    state.backgroundBrush = c1 == CLR_NONE ? nullptr : ::CreateSolidBrush(c1);
    if (pThis->m_hWnd) ::InvalidateRect(pThis->m_hWnd, nullptr, TRUE);
}
// Symbol: ?GetCustomColors@CMFCPropertyGridCtrl@@QEAAXAEAK000000@Z
extern "C" void MS_ABI impl__GetCustomColors_CMFCPropertyGridCtrl__QEAAXAEAK000000_Z(
    CMFCPropertyGridCtrl* pThis, COLORREF* c1, COLORREF* c2, COLORREF* c3, COLORREF* c4, COLORREF* c5, COLORREF* c6, COLORREF* c7) {
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(pThis);
    const COLORREF defaults[7] = {CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE, CLR_NONE};
    const COLORREF* colors = state ? state->customColors : defaults;
    if (c1) *c1 = colors[0];
    if (c2) *c2 = colors[1];
    if (c3) *c3 = colors[2];
    if (c4) *c4 = colors[3];
    if (c5) *c5 = colors[4];
    if (c6) *c6 = colors[5];
    if (c7) *c7 = colors[6];
}
// Symbol: ?EnableDescriptionArea@CMFCPropertyGridCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableDescriptionArea_CMFCPropertyGridCtrl__QEAAXH_Z(CMFCPropertyGridCtrl* pThis, int bEnable) {
    if (pThis) pThis->SetDescriptionRows(bEnable ? 2 : 0);
}
// Symbol: ?Init@CMFCPropertyGridCtrl@@MEAAXXZ
extern "C" void MS_ABI impl__Init_CMFCPropertyGridCtrl__MEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis || !::IsWindow(pThis->m_hWnd)) return;
    auto& grid = WndState(pThis);
    impl__InitHeader_CMFCPropertyGridCtrl__UEAAXXZ(pThis);
    if (!grid.scrollBar) {
        auto bar = std::make_unique<CScrollBar>();
        RECT rect{};
        if (bar->Create(WS_CHILD | WS_VISIBLE | SBS_VERT, rect, pThis, 2)) grid.scrollBar = std::move(bar);
    }
    if (!grid.toolTip) {
        grid.toolTip = ::CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASSW, nullptr, WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX,
                                         0, 0, 0, 0, pThis->m_hWnd, nullptr, nullptr, nullptr);
        auto tool = ToolInfo(pThis->m_hWnd, 0);
        tool.uFlags = TTF_TRACK | TTF_ABSOLUTE;
        tool.lpszText = const_cast<wchar_t*>(L"");
        ::SendMessageW(grid.toolTip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
    }
    impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    pThis->AdjustLayout();
}
// Symbol: ?NotifyAccessibility@CMFCPropertyGridCtrl@@MEAAXPEAVCMFCPropertyGridProperty@@@Z
extern "C" void MS_ABI impl__NotifyAccessibility_CMFCPropertyGridCtrl__MEAAXPEAVCMFCPropertyGridProperty___Z(
    CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp) {
    (void)pProp;
    TouchPropertyGridCtrl(pThis, FALSE);
}
// Symbol: ?CalcEditMargin@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__CalcEditMargin_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    TouchPropertyGridCtrl(pThis, FALSE);
}
CMFCPropertyGridCtrl::CMFCPropertyGridCtrl() {
    memset(_propgridctrl_padding, 0, sizeof(_propgridctrl_padding));
    EnsurePropertyGridCtrlState(this);
}
CMFCPropertyGridCtrl::~CMFCPropertyGridCtrl() {
    if (m_hWnd) DestroyWindow();
    if (auto* grid = FindMutablePropertyGridCtrlState(this)) {
        ReleaseGridWindows(*grid);
        if (grid->hFontBold) ::DeleteObject(grid->hFontBold);
        if (grid->backgroundBrush) ::DeleteObject(grid->backgroundBrush);
        auto properties = std::move(grid->properties);
        grid->current = nullptr;
        for (auto* prop : properties) delete prop;
    }
    g_propertyGridCtrlStates.erase(this);
}
BOOL CMFCPropertyGridCtrl::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID) {
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_LISTVIEW_CLASSES | ICC_UPDOWN_CLASS | ICC_WIN95_CLASSES};
    if (!::InitCommonControlsEx(&init)) return FALSE;
    const wchar_t* cls = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
        CS_DBLCLKS, ::LoadCursorW(nullptr, IDC_ARROW), nullptr, nullptr);
    return cls && CWnd::CreateEx(0, cls, L"", dwStyle | WS_CLIPCHILDREN, rect, pParentWnd, nID, this);
}
int CMFCPropertyGridCtrl::AddProperty(CMFCPropertyGridProperty* pProp, int nPos, int bRedraw) {
    if (!pProp) return -1;

    auto& properties = EnsurePropertyGridCtrlState(this).properties;
    properties.erase(std::remove(properties.begin(), properties.end(), pProp), properties.end());
    DetachPropertyFromParent(pProp);
    DetachPropertyFromGrid(pProp);
    PropertyGridPropertyState& propState = EnsurePropertyGridPropertyState(pProp);
    propState.parent = nullptr;
    SetPropertyGridOwnerRecursive(pProp, this);

    if (nPos < 0 || nPos > static_cast<int>(properties.size())) {
        properties.push_back(pProp);
        if (bRedraw) {
            TouchPropertyGridCtrl(this, TRUE);
        }
        return static_cast<int>(properties.size() - 1);
    }

    auto it = properties.begin() + nPos;
    properties.insert(it, pProp);
    if (bRedraw) {
        TouchPropertyGridCtrl(this, TRUE);
    }
    return nPos;
}
int CMFCPropertyGridCtrl::GetPropertyCount() const {
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(this);
    return state ? static_cast<int>(state->properties.size()) : 0;
}
CMFCPropertyGridProperty* CMFCPropertyGridCtrl::GetProperty(int nIndex) const {
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(this);
    if (!state || nIndex < 0 || nIndex >= static_cast<int>(state->properties.size())) return nullptr;
    return state->properties[static_cast<size_t>(nIndex)];
}
BOOL CMFCPropertyGridCtrl::DeleteProperty(CMFCPropertyGridProperty*& pProp, BOOL bRedraw, BOOL bAdjustLayout) {
    if (!pProp) return FALSE;
    PropertyGridCtrlState& state = EnsurePropertyGridCtrlState(this);
    auto top = std::find(state.properties.begin(), state.properties.end(), pProp);
    if (top != state.properties.end()) {
        CMFCPropertyGridProperty* removed = *top;
        state.properties.erase(top);
        if (state.current == removed || IsPropertyGridAncestorOf(removed, state.current)) {
            state.current = nullptr;
        }
        SetPropertyGridOwnerRecursive(removed, nullptr);
        delete removed;
        pProp = nullptr;
        if (bRedraw) {
            TouchPropertyGridCtrl(this, bAdjustLayout);
        }
        return TRUE;
    }

    PropertyGridPropertyState* propState = FindMutablePropertyGridPropertyState(pProp);
    if (propState && propState->parent) {
        if (propState->owner != this) return FALSE;
        CMFCPropertyGridProperty* parent = propState->parent;
        CMFCPropertyGridProperty* removed = pProp;
        if (state.current == removed || IsPropertyGridAncestorOf(removed, state.current)) {
            state.current = nullptr;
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
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(this);
    if (!state) return nullptr;
    for (CMFCPropertyGridProperty* prop : state->properties) {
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
    std::vector<CMFCPropertyGridProperty*> properties = state.properties;
    state.properties.clear();
    state.current = nullptr;
    for (CMFCPropertyGridProperty* pProp : properties) {
        SetPropertyGridOwnerRecursive(pProp, nullptr);
        delete pProp;
    }
    TouchPropertyGridCtrl(this, TRUE);
}
void CMFCPropertyGridCtrl::ExpandAll(BOOL bExpand) {
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(this);
    if (!state) return;
    for (CMFCPropertyGridProperty* pProp : state->properties) {
        ExpandPropertyRecursive(pProp, bExpand);
    }
    TouchPropertyGridCtrl(this, TRUE);
}
void CMFCPropertyGridCtrl::AdjustLayout() {
    auto& grid = WndState(this);
    if (grid.adjustingLayout) return;
    grid.adjustingLayout = true;
    ++grid.layoutRevision;
    if (m_hWnd) {
        CRect client;
        ::GetClientRect(m_hWnd, client);
        HFONT font = grid.hFont ? grid.hFont : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
        HDC dc = ::GetDC(m_hWnd);
        if (dc) {
            HGDIOBJ old = ::SelectObject(dc, font);
            TEXTMETRICW metrics{};
            if (::GetTextMetricsW(dc, &metrics)) grid.nRowHeight = metrics.tmHeight + 4;
            ::SelectObject(dc, old);
            ::ReleaseDC(m_hWnd, dc);
        }
        grid.nHeaderHeight = grid.bHeaderCtrl && grid.header ? grid.nRowHeight + 4 : 0;
        grid.listRect = client;
        grid.listRect.top += grid.nHeaderHeight;
        if (grid.descriptionRows > 0) {
            int height = grid.nDescrHeight < 0 ? grid.descriptionRows * grid.nRowHeight + 8 : grid.nDescrHeight;
            grid.listRect.bottom = std::max(grid.listRect.top, client.bottom - height);
        }
        impl__SetScrollSizes_CMFCPropertyGridCtrl__IEAAXXZ(this);
        if (grid.scrollBar) {
            if (grid.nVertScrollTotal) {
                int width = ::GetSystemMetrics(SM_CXVSCROLL);
                grid.listRect.right = std::max(grid.listRect.left, grid.listRect.right - width);
                ::MoveWindow(grid.scrollBar->m_hWnd, grid.listRect.right, grid.listRect.top,
                             width, std::max(0, grid.listRect.Height()), TRUE);
            } else {
                ::MoveWindow(grid.scrollBar->m_hWnd, 0, 0, 0, 0, TRUE);
            }
        }
        grid.nLeftColumnWidth = std::max(0, std::min(grid.nLeftColumnWidth, grid.listRect.Width() - 5));
        if (grid.header) {
            ::SendMessageW(grid.header, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
            ::MoveWindow(grid.header, 0, 0, client.Width(), grid.nHeaderHeight, TRUE);
            ::ShowWindow(grid.header, grid.bHeaderCtrl ? SW_SHOWNOACTIVATE : SW_HIDE);
            for (int col = 0; col < 2; ++col) {
                HDITEMW item{};
                item.mask = HDI_WIDTH | HDI_TEXT;
                item.cxy = col ? std::max(0, client.Width() - grid.nLeftColumnWidth - 2) : grid.nLeftColumnWidth + 2;
                item.pszText = (col ? grid.rightCaption : grid.leftCaption).data();
                ::SendMessageW(grid.header, HDM_SETITEMW, col, reinterpret_cast<LPARAM>(&item));
            }
        }
    }
    impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(this);
    grid.adjustingLayout = false;
    if (m_hWnd) Invalidate(FALSE);
}
void CMFCPropertyGridCtrl::SetDescriptionRows(int nRows) {
    EnsurePropertyGridCtrlState(this).nDescrHeight = -1;
    EnsurePropertyGridCtrlState(this).descriptionRows = (nRows < 0) ? 0 : nRows;
    TouchPropertyGridCtrl(this, TRUE);
}
void CMFCPropertyGridCtrl::SetCurSel(CMFCPropertyGridProperty* pProp, BOOL bRedraw) {
    auto& state = EnsurePropertyGridCtrlState(this);
    if (pProp) {
        const PropertyGridPropertyState* propState = FindPropertyGridPropertyState(pProp);
        if (!propState || propState->owner != this) return;
    }
    if (state.current != pProp && !impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(this, TRUE)) return;
    if (FindPropertyGridCtrlState(this) != &state) return;
    const auto* item = FindPropertyGridPropertyState(pProp);
    if (pProp && (!item || item->owner != this)) return;
    state.current = pProp;
    if (bRedraw) {
        TouchPropertyGridCtrl(this, FALSE);
    }
}
void CMFCPropertyGridCtrl::ResetOriginalValues(BOOL bRedraw) {
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(this);
    if (!state) return;
    for (CMFCPropertyGridProperty* prop : state->properties) {
        ResetPropertyGridOriginalValueRecursive(prop);
    }
    if (bRedraw) {
        TouchPropertyGridCtrl(this, FALSE);
    }
}
void CMFCPropertyGridCtrl::MarkModifiedProperties(BOOL bModified, BOOL bRedraw) {
    WndState(this).bMarkModifiedProperties = bModified;
    if (bRedraw) {
        TouchPropertyGridCtrl(this, FALSE);
    }
}
void CMFCPropertyGridCtrl::SetBoolLabels(const wchar_t* lpszTrue, const wchar_t* lpszFalse) {
    auto& state = EnsurePropertyGridCtrlState(this);
    state.boolTrue = lpszTrue ? lpszTrue : L"";
    state.boolFalse = lpszFalse ? lpszFalse : L"";
    TouchPropertyGridCtrl(this, FALSE);
}
void CMFCPropertyGridCtrl::SetListDelimiter(wchar_t c) {
    EnsurePropertyGridCtrlState(this).listDelimiter = c;
    TouchPropertyGridCtrl(this, FALSE);
}
void CMFCPropertyGridCtrl::SetAlphabeticMode(BOOL bSet) {
    auto& state = EnsurePropertyGridCtrlState(this);
    state.alphabeticMode = bSet ? TRUE : FALSE;
    TouchPropertyGridCtrl(this, TRUE);
}
void CMFCPropertyGridCtrl::SetGroupNameFullWidth(BOOL bSet, BOOL bRedraw) {
    EnsurePropertyGridCtrlState(this).groupNameFullWidth = bSet ? TRUE : FALSE;
    if (bRedraw) {
        TouchPropertyGridCtrl(this, TRUE);
    }
}
int CMFCPropertyGridCtrl::GetTotalItems(BOOL bIncludeHidden) const {
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(this);
    if (!state) return 0;
    if (!bIncludeHidden) return static_cast<int>(VisiblePropertyGridItems(this).size());
    int count = 0;
    for (CMFCPropertyGridProperty* prop : state->properties) {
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
extern "C" void MS_ABI impl__CloseColorPopup_CMFCPropertyGridCtrl__UEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto* prop = CurSelOf(pThis);
    const auto* item = FindPropertyGridPropertyState(prop);
    if (item && item->kind == PropertyGridKind::Color) CloseGridColorPopup(prop);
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
    PropertyGridWndState& wnd = WndState(pThis);
    if (wnd.hFontBold != nullptr) {
        ::DeleteObject(wnd.hFontBold);
        wnd.hFontBold = nullptr;
    }
    HFONT hFont = wnd.hFont != nullptr ? wnd.hFont : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    LOGFONTW lf;
    std::memset(&lf, 0, sizeof(lf));
    ::GetObjectW(hFont, sizeof(lf), &lf);
    lf.lfWeight = FW_BOLD;
    wnd.hFontBold = ::CreateFontIndirectW(&lf);
}

// Symbol: ?EnableHeaderCtrl@CMFCPropertyGridCtrl@@QEAAXHPEB_W0@Z
extern "C" void MS_ABI impl__EnableHeaderCtrl_CMFCPropertyGridCtrl__QEAAXHPEB_W0_Z(
    CMFCPropertyGridCtrl* pThis, int bEnable, const wchar_t* lpszLeftColumn, const wchar_t* lpszRightColumn) {
    if (!pThis || !lpszLeftColumn || !lpszRightColumn) return;
    impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(pThis, FALSE);
    auto& grid = WndState(pThis);
    grid.bHeaderCtrl = bEnable;
    if (bEnable) {
        grid.leftCaption = lpszLeftColumn;
        grid.rightCaption = lpszRightColumn;
        impl__InitHeader_CMFCPropertyGridCtrl__UEAAXXZ(pThis);
    }
    pThis->AdjustLayout();
}

// Symbol: ?GetScrollBarCtrl@CMFCPropertyGridCtrl@@UEBAPEAVCScrollBar@@H@Z
extern "C" CScrollBar* MS_ABI impl__GetScrollBarCtrl_CMFCPropertyGridCtrl__UEBAPEAVCScrollBar__H_Z(
    const CMFCPropertyGridCtrl* pThis, int nBar) {
    const auto* grid = FindPropertyGridCtrlState(pThis);
    return nBar != SB_HORZ && grid && grid->scrollBar && ::IsWindow(grid->scrollBar->m_hWnd)
        ? grid->scrollBar.get() : nullptr;
}

// Symbol: ?InitHeader@CMFCPropertyGridCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__InitHeader_CMFCPropertyGridCtrl__UEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis || !::IsWindow(pThis->m_hWnd)) return;
    auto& grid = WndState(pThis);
    if (grid.header) return;
    grid.header = ::CreateWindowExW(0, WC_HEADERW, L"", WS_CHILD | WS_VISIBLE | HDS_HORZ | HDS_FULLDRAG,
                                    0, 0, 0, 0, pThis->m_hWnd, reinterpret_cast<HMENU>(1), nullptr, nullptr);
    if (!grid.header) return;
    for (int col = 0; col < 2; ++col) {
        HDITEMW header{};
        header.mask = HDI_TEXT | HDI_WIDTH | HDI_FORMAT;
        header.fmt = HDF_STRING | HDF_LEFT;
        header.pszText = (col ? grid.rightCaption : grid.leftCaption).data();
        header.cxy = grid.nLeftColumnWidth;
        ::SendMessageW(grid.header, HDM_INSERTITEMW, col, reinterpret_cast<LPARAM>(&header));
    }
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
extern "C" void MS_ABI impl__OnCancelMode_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    PropertyGridWndState& wnd = WndState(pThis);
    if (wnd.bTracking) {
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, -1);
        wnd.bTracking = FALSE;
        if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
    }
    if (wnd.bTrackingDescr) {
        impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, INT_MIN);
        wnd.bTrackingDescr = FALSE;
        if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
    }
    if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
    HideTrackedTip(pThis);
    impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(pThis, TRUE);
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
        if (impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z(pThis, pSel, nullptr)) {
            impl__PushChar_CMFCPropertyGridProperty__UEAAHI_Z(CurSelOf(pThis), nChar);
        }
    }
}

// Symbol: ?OnClickButton@CMFCPropertyGridCtrl@@UEAAXVCPoint@@@Z
// Transcribed from retail entry RVA 0xc8fd0 (mfc140u):
//     if (m_pSel->OnUpdateValue()) {                              // property vslot 12 (no NULL test in retail)
//         CString strPrev = m_pSel->FormatProperty();             // vslot 11
//         CWaitCursor wait;                                       // AfxGetModuleState()->m_pCurrentWinApp->BeginWaitCursor()
//         m_pSel->OnClickButton(point);                           // vslot 17
//         if (strPrev != m_pSel->FormatProperty()) OnPropertyChanged(m_pSel);   // wcscmp; grid vslot 95
//     }
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridCtrl__UEAAXVCPoint___Z(CMFCPropertyGridCtrl* pThis, CPoint point) {
    if (!pThis) return;
    CMFCPropertyGridProperty* pSel = CurSelOf(pThis);
    if (pSel == nullptr) return;
    if (!impl__OnUpdateValue_CMFCPropertyGridProperty__UEAAHXZ(pSel) || CurSelOf(pThis) != pSel) return;
    ClickButtonAndNotify(pThis, pSel, point);   // strPrev / CWaitCursor / click / compare
}

// Symbol: ?OnCloseCombo@CMFCPropertyGridCtrl@@IEAAXXZ
// Transcribed from retail entry RVA 0xcae50 (mfc140u):
//     if (m_pSel != NULL) m_pSel->OnCloseCombo();     // property vslot 21
extern "C" void MS_ABI impl__OnCloseCombo_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    if (CMFCPropertyGridProperty* pSel = CurSelOf(pThis)) {
        pSel->CMFCPropertyGridProperty::OnCloseCombo();
    }
}

// Symbol: ?OnComboKillFocus@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnComboKillFocus_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    EditorLostFocus(pThis, true);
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
    impl__Init_CMFCPropertyGridCtrl__MEAAXXZ(pThis);
    return 0;
}

// Symbol: ?OnCtlColor@CMFCPropertyGridCtrl@@IEAAPEAUHBRUSH__@@PEAVCDC@@PEAVCWnd@@I@Z
// Transcribed from retail entry RVA 0xcac60 (mfc140u):
//     LRESULT lResult;
//     HBRUSH hbr = pWnd->SendChildNotifyLastMsg(&lResult) ? (HBRUSH)lResult : (HBRUSH)Default();
//     if (m_pSel != NULL) {                                                    // +0x678
//         HWND hWnd     = pWnd != NULL ? pWnd->m_hWnd : NULL;
//         HWND hInPlace = m_pSel->m_pWndInPlace != NULL ? m_pSel->m_pWndInPlace->m_hWnd : NULL;   // +0x100
//         if (hInPlace && hWnd == hInPlace) {
//             HBRUSH hbrProp = m_pSel->OnCtlColor(pDC, nCtlColor);           // property vslot 34
//             if (hbrProp != NULL) hbr = hbrProp;
//         }
//     }
//     return hbr;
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
        const auto* item = FindPropertyGridPropertyState(pSel);
        const HWND hInPlace = item && item->edit ? item->edit->m_hWnd : nullptr;
        if (hInPlace && hWnd == hInPlace) {
            HBRUSH hbrProp = impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z(pSel, pDC, nCtlColor);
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
extern "C" void MS_ABI impl__OnDestroy_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    if (PropertyGridCtrlState* state = FindMutablePropertyGridCtrlState(pThis)) {
        while (!state->properties.empty()) {
            CMFCPropertyGridProperty* pProp = state->properties.front();
            state->properties.erase(state->properties.begin());
            if (pProp != nullptr) {
                SetPropertyGridOwnerRecursive(pProp, nullptr);
                delete pProp;
            }
        }
        state->current = nullptr;
    }
    if (auto* grid = FindMutablePropertyGridCtrlState(pThis)) ReleaseGridWindows(*grid);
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
// state->customColors[4] / [5] (the +0x684.. array in SetCustomColors order);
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
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(pThis);
    const COLORREF clrDescrBack = state ? state->customColors[4] : static_cast<COLORREF>(-1);
    const COLORREF clrDescrText = state ? state->customColors[5] : static_cast<COLORREF>(-1);
    const BOOL bControlBarColors = WndState(pThis).bControlBarColors;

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
        impl__OnDrawDescription_CMFCPropertyGridProperty__UEAAXPEAVCDC__VCRect___Z(pSel, pDC, rect);
        if (clrTextOld == static_cast<COLORREF>(-1)) {
            ::SetTextColor(hdc, static_cast<COLORREF>(-1));
        }
    }
}

// Symbol: ?OnEditKillFocus@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditKillFocus_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    EditorLostFocus(pThis, false);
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
    const HFONT hFont = WndState(pThis).hFont;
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
        PropertyGridWndState& wnd = WndState(pThis);
        const int nMaxWidth = static_cast<int>(rectClient.right - rectClient.left) - ::GetSystemMetrics(SM_CXHSCROLL) - 5;
        wnd.nLeftColumnWidth = std::min(std::max(wnd.nRowHeight, hdItem.cxy - 2), nMaxWidth);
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
        WndState(pThis).bMarkModifiedProperties = bModifiedProperties ? TRUE : FALSE;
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
//             CString strPrev = m_pSel->FormatProperty(); CWaitCursor wait;
//             m_pSel->OnClickButton(CPoint(-1, -1));
//             if (strPrev != m_pSel->FormatProperty()) OnPropertyChanged(m_pSel);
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
    const PropertyGridCtrlState* state = FindPropertyGridCtrlState(pThis);
    const auto items = VisiblePropertyGridItems(pThis);
    if (!state || items.empty()) {
        impl__Default_CWnd__IEAA_JXZ(pThis);
        return;
    }
    PropertyGridWndState& wnd = WndState(pThis);
    CMFCPropertyGridProperty* pSel = state->current;

    auto selectFirst = [&]() {
        pThis->SetCurSel(items.front(), TRUE);
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_TOP, 0, nullptr);
    };
    auto selectLast = [&]() {
        pThis->SetCurSel(items.back(), TRUE);
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_BOTTOM, 0, nullptr);
    };
    // The visible item `delta` rows away from m_pSel, or NULL: what retail's
    // HitTest 2px above / below m_pSel->m_Rect (or one page away) resolves to.
    auto neighbourAt = [&](int delta) -> CMFCPropertyGridProperty* {
        const int index = IndexOfVisible(items, pSel);
        if (index < 0) return nullptr;
        const int target = index + delta;
        if (target < 0 || target >= static_cast<int>(items.size())) return nullptr;
        return items[static_cast<size_t>(target)];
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
        const BOOL bSave = wnd.bShowDragContext;
        wnd.bShowDragContext = TRUE;
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, nOffset);
        wnd.bShowDragContext = bSave;
    };

    switch (nChar) {
    case VK_LEFT:
        if (::GetAsyncKeyState(VK_CONTROL) & 0x8000) {
            trackHeaderWithContext(wnd.nLeftColumnWidth - 5);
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
            trackHeaderWithContext(wnd.nLeftColumnWidth + 5);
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
        if (pSel == nullptr || wnd.nVertScrollPage == 0) { selectFirst(); return; }
        impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, pSel, FALSE);
        CMFCPropertyGridProperty* pProp = neighbourAt(-wnd.nVertScrollPage);
        if (pProp == nullptr) { selectFirst(); return; }
        pThis->SetCurSel(pProp, TRUE);
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_PAGEUP, 0, nullptr);
        return;
    }

    case VK_NEXT: {
        if (pSel == nullptr) { selectFirst(); return; }
        if (wnd.nVertScrollPage == 0) { selectLast(); return; }
        impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, pSel, FALSE);
        CMFCPropertyGridProperty* pProp = neighbourAt(wnd.nVertScrollPage);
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
        if (pSel != nullptr && IsGroupOf(pSel) && !pSel->IsExpanded()) {
            pSel->Expand(TRUE);
        }
        return;

    case VK_SUBTRACT:
        if (pSel != nullptr && IsGroupOf(pSel) && pSel->IsExpanded()) {
            pSel->Expand(FALSE);
        }
        return;

    case VK_F4:
        if (pSel != nullptr && pSel->IsEnabled() &&
            impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z(pThis, pSel, nullptr)) {
            pSel = CurSelOf(pThis);
            if (pSel != nullptr && impl__HasButton_CMFCPropertyGridProperty__MEBAHXZ(pSel)) {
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
extern "C" void MS_ABI impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(CMFCPropertyGridCtrl* pThis, CWnd* pNewWnd) {
    if (!pThis) return;
    const HWND hNew = pNewWnd != nullptr ? pNewWnd->m_hWnd : nullptr;
    const auto* item = FindPropertyGridPropertyState(CurSelOf(pThis));
    if (!::IsChild(pThis->m_hWnd, hNew) && !(item && item->buttonDown)) {
        impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(pThis, TRUE);
        WndState(pThis).bFocused = FALSE;
        if (CMFCPropertyGridProperty* pSel = CurSelOf(pThis)) {
            impl__Redraw_CMFCPropertyGridProperty__QEAAXXZ(pSel);
        }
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
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    PropertyGridWndState& wnd = WndState(pThis);
    const CRect rectList = ListRectOf(pThis);
    if (point.y <= rectList.bottom && std::abs(point.x - wnd.nLeftColumnWidth - rectList.left) <= 2) {
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(pThis->m_hWnd, &rectClient);
        wnd.nLeftColumnWidth = static_cast<int>(rectClient.right - rectClient.left) / 2;
        pThis->AdjustLayout();
        return;
    }
    CMFCPropertyGridProperty* pSel = CurSelOf(pThis);
    if (pSel == nullptr) return;
    if (IsGroupOf(pSel)) {
        pSel->Expand(!pSel->IsExpanded());
        return;
    }
    if (!pSel->IsEnabled()) return;
    impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z(pThis, pSel, nullptr);
    pSel = CurSelOf(pThis);
    if (pSel != nullptr && PropRectOf(pThis, pSel).PtInRect(point)) {
        impl__OnDblClk_CMFCPropertyGridProperty__UEAAHVCPoint___Z(pSel, point);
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
//             CString strPrev = pHit->FormatProperty();
//             if (::GetCapture() == m_hWnd) ::ReleaseCapture();
//             pHit->OnClickButton(point);
//             if (strPrev != pHit->FormatProperty()) OnPropertyChanged(pHit);
//         } else if (pHit == pOldSel || pHit->IsProcessFirstClick()) {         // property vslot 40 (base: TRUE)
//             pHit->OnClickValue(WM_LBUTTONDOWN, point);                       // property vslot 18
//         }
//         break;
//     }
extern "C" void MS_ABI impl__OnLButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    impl__SetFocus_CWnd__QEAAPEAV1_XZ(pThis);
    PropertyGridWndState& wnd = WndState(pThis);
    const CRect rectList = ListRectOf(pThis);
    if (DescriptionAreaOf(pThis)) {
        if (std::abs(point.y - rectList.bottom - 4) <= 2) {
            ::SetCapture(pThis->m_hWnd);
            impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.y);
            wnd.bTrackingDescr = TRUE;
            return;
        }
        if (point.y > rectList.bottom) return;
    }
    if (std::abs(point.x - wnd.nLeftColumnWidth - rectList.left) <= 2) {
        ::SetCapture(pThis->m_hWnd);
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.x);
        wnd.bTracking = TRUE;
        return;
    }
    int clickArea = 0;
    CMFCPropertyGridProperty* pHit =
        impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, point, &clickArea, FALSE);
    pThis->SetCurSel(pHit, TRUE);
    if (!pHit || CurSelOf(pThis) != pHit) return;
    if (rectList.Height() > PropRectOf(pThis, pHit).Height()) {
        impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, pHit, FALSE);
    }
    POINT ptClick = {point.x, point.y};
    switch (clickArea) {
    case 0:   // ClickExpandBox
        pHit->Expand(!pHit->IsExpanded());
        break;
    case 1:   // ClickName: retail dispatches the empty OnClickName
        break;
    case 2:   // ClickValue
        if (!pHit->IsEnabled()) break;
        if (!impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z(pThis, pHit, &ptClick)) break;
        if (const auto* item = FindPropertyGridPropertyState(pHit); item && item->button.PtInRect(point))
            ClickButtonAndNotify(pThis, pHit, point);
        else
            impl__OnClickValue_CMFCPropertyGridProperty__UEAAHIVCPoint___Z(pHit, WM_LBUTTONDOWN, point);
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
extern "C" void MS_ABI impl__OnLButtonUp_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    PropertyGridWndState& wnd = WndState(pThis);
    if (wnd.bTracking) {
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, -1);
        wnd.bTracking = FALSE;
        if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(pThis->m_hWnd, &rectClient);
        const int nMaxWidth = static_cast<int>(rectClient.right - rectClient.left) - ::GetSystemMetrics(SM_CXHSCROLL) - 5;
        wnd.nLeftColumnWidth = std::min(std::max(wnd.nRowHeight, static_cast<int>(point.x)), nMaxWidth);
        pThis->AdjustLayout();
    }
    if (wnd.bTrackingDescr) {
        impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, INT_MIN);
        wnd.bTrackingDescr = FALSE;
        if (::GetCapture() == pThis->m_hWnd) ::ReleaseCapture();
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(pThis->m_hWnd, &rectClient);
        const int y = std::max(static_cast<int>(point.y), wnd.nHeaderHeight + wnd.nRowHeight);
        wnd.nDescrHeight = std::max(wnd.nRowHeight, static_cast<int>(rectClient.bottom - rectClient.top) - y + 2);
        pThis->AdjustLayout();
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
    const PropertyGridWndState& wnd = WndState(pThis);
    if (wnd.bTracking) {
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.x);
    } else if (wnd.bTrackingDescr) {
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
extern "C" int MS_ABI impl__OnMouseWheel_CMFCPropertyGridCtrl__IEAAHIFVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, short zDelta, CPoint pt) {
    (void)nFlags; (void)pt;
    if (!pThis) return TRUE;
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA == nullptr && WndState(pThis).nVertScrollTotal > 0) {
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
// m_nDescrRows is state->descriptionRows (side-table default 0; retail's ctor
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
    PropertyGridWndState& wnd = WndState(pThis);
    if (wnd.nDescrHeight == -1) {
        const PropertyGridCtrlState* state = FindPropertyGridCtrlState(pThis);
        const int nDescrRows = state ? state->descriptionRows : 0;
        wnd.nDescrHeight = wnd.nRowHeight * nDescrRows + wnd.nRowHeight / 2;
        impl__AdjustLayout_CMFCPropertyGridCtrl__UEAAXXZ(pThis);
    }
    if (pThis->m_hWnd != nullptr && (::GetWindowLongW(pThis->m_hWnd, GWL_STYLE) & WS_BORDER)) {
        CMFCVisualManager* pManager = static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
        if (pManager != nullptr) {
            pManager->OnDrawControlBorder(pThis);
        }
    }
}

// Symbol: ?OnNeedTipText@CMFCPropertyGridCtrl@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CMFCPropertyGridCtrl__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned int id, NMHDR* pNMH, LRESULT* pResult) {
    auto* grid = FindMutablePropertyGridCtrlState(pThis);
    if (!grid || !grid->toolTip || !pNMH || pNMH->hwndFrom != grid->toolTip) return FALSE;
    POINT pt{};
    if (!::GetCursorPos(&pt) || !::ScreenToClient(pThis->m_hWnd, &pt)) return FALSE;
    auto* prop = PropertyGridHitTestByPoint(pThis, CPoint(pt.x, pt.y));
    if (!prop || !grid->trackedText.empty()) return FALSE;
    const bool name = pt.x < grid->listRect.left + grid->nLeftColumnWidth;
    CString text = name ? prop->CMFCPropertyGridProperty::GetNameTooltip()
                        : prop->CMFCPropertyGridProperty::GetValueTooltip();
    if (text.IsEmpty()) return FALSE;
    grid->tipText = text.GetString();
    reinterpret_cast<NMTTDISPINFOW*>(pNMH)->lpszText = grid->tipText.data();
    ::SendMessageW(grid->toolTip, WM_SETFONT, reinterpret_cast<WPARAM>(grid->hFont), FALSE);
    if (pResult) *pResult = 0;
    return TRUE;
}

// Symbol: ?OnNotify@CMFCPropertyGridCtrl@@MEAAH_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnNotify_CMFCPropertyGridCtrl__MEAAH_K_JPEA_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned __int64 wParam, __int64 lParam, __int64* pResult) {
    auto* grid = FindMutablePropertyGridCtrlState(pThis);
    auto* hdr = reinterpret_cast<NMHDR*>(lParam);
    if (!grid || !hdr || !hdr->hwndFrom) return FALSE;
    if (hdr->hwndFrom == grid->toolTip) {
        if (hdr->code == TTN_GETDISPINFOW)
            return impl__OnNeedTipText_CMFCPropertyGridCtrl__IEAAHIPEAUtagNMHDR__PEA_J_Z(
                pThis, static_cast<unsigned>(wParam), hdr, pResult);
        if (hdr->code == TTN_SHOW)
            ::SetWindowPos(grid->toolTip, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    } else if (hdr->hwndFrom == grid->header && !grid->adjustingLayout) {
        switch (hdr->code) {
        case HDN_ITEMCHANGEDW: case HDN_ITEMCHANGEDA:
            impl__OnHeaderItemChanged_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(pThis, hdr, pResult);
            return TRUE;
        case HDN_TRACKW: case HDN_TRACKA:
            impl__OnHeaderTrack_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(pThis, hdr, pResult);
            return TRUE;
        case HDN_ENDTRACKW: case HDN_ENDTRACKA:
            impl__OnHeaderEndTrack_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(pThis, hdr, pResult);
            return TRUE;
        }
    }
    return impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(pThis, wParam, lParam, pResult);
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
    impl__OnDraw_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(pThis, pDC);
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
        impl__OnDraw_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(pThis, pDC);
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
extern "C" void MS_ABI impl__OnRButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    (void)nFlags;
    if (!pThis) return;
    impl__Default_CWnd__IEAA_JXZ(pThis);
    impl__SetFocus_CWnd__QEAAPEAV1_XZ(pThis);
    const PropertyGridWndState& wnd = WndState(pThis);
    const CRect rectList = ListRectOf(pThis);
    if (DescriptionAreaOf(pThis)) {
        if (std::abs(point.y - rectList.bottom - 4) <= 2) return;
        if (point.y > rectList.bottom) return;
    }
    if (std::abs(point.x - wnd.nLeftColumnWidth - rectList.left) <= 2) return;
    int clickArea = 0;
    CMFCPropertyGridProperty* pHit =
        impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, point, &clickArea, FALSE);
    CMFCPropertyGridProperty* pOldSel = CurSelOf(pThis);
    pThis->SetCurSel(pHit, TRUE);
    if (!pHit || CurSelOf(pThis) != pHit) return;
    impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, pHit, FALSE);
    switch (clickArea) {
    case 1:   // ClickName: retail dispatches the empty OnRClickName
        break;
    case 2: { // ClickValue: retail dispatches the empty OnRClickValue first
        if (!pHit->IsEnabled() || pHit != pOldSel) break;
        POINT ptClick = {point.x, point.y};
        if (!impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z(pThis, pHit, &ptClick)) break;
        if (const auto* item = FindPropertyGridPropertyState(pHit); item && !item->button.PtInRect(point))
            impl__OnClickValue_CMFCPropertyGridProperty__UEAAHIVCPoint___Z(pHit, WM_RBUTTONDOWN, point);
        break;
    }
    default:
        break;
    }
}

// Symbol: ?OnSelectCombo@CMFCPropertyGridCtrl@@IEAAXXZ
// Transcribed from retail entry RVA 0xcae20 (mfc140u):
//     if (m_pSel != NULL) m_pSel->OnSelectCombo();     // property vslot 20
extern "C" void MS_ABI impl__OnSelectCombo_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (!pThis) return;
    if (CMFCPropertyGridProperty* pSel = CurSelOf(pThis)) {
        pSel->CMFCPropertyGridProperty::OnSelectCombo();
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
extern "C" int MS_ABI impl__OnSetCursor_CMFCPropertyGridCtrl__IEAAHPEAVCWnd__II_Z(
    CMFCPropertyGridCtrl* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message) {
    (void)pWnd; (void)message;
    if (!pThis) return FALSE;
    if (nHitTest == HTCLIENT && pThis->m_hWnd != nullptr) {
        POINT pt = {0, 0};
        ::GetCursorPos(&pt);
        ::ScreenToClient(pThis->m_hWnd, &pt);
        const PropertyGridWndState& wnd = WndState(pThis);
        const CRect rectList = ListRectOf(pThis);
        if (DescriptionAreaOf(pThis) && std::abs(pt.y - rectList.bottom - 4) <= 2) {
            EnsureSplitterCursors();
            ::SetCursor(static_cast<HCURSOR>(GlobalDataPtr(kGlobalDataCurStretchV)));
            return TRUE;
        }
        if (pt.y <= rectList.bottom) {
            if (std::abs(pt.x - wnd.nLeftColumnWidth - rectList.left) <= 2) {
                EnsureSplitterCursors();
                ::SetCursor(static_cast<HCURSOR>(GlobalDataPtr(kGlobalDataCurStretch)));
                return TRUE;
            }
            int clickArea = 0;
            CMFCPropertyGridProperty* pHit =
                impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(
                    pThis, CPoint(pt.x, pt.y), &clickArea, FALSE);
            const auto* item = FindPropertyGridPropertyState(pHit);
            if (item && pHit == CurSelOf(pThis) && clickArea == 2 && !item->button.PtInRect(CPoint(pt.x, pt.y)) &&
                impl__OnSetCursor_CMFCPropertyGridProperty__UEBAHXZ(pHit)) {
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
    WndState(pThis).bFocused = TRUE;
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
    WndState(pThis).hFont = pFont != nullptr ? static_cast<HFONT>(pFont->m_hObject) : nullptr;
    impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    impl__CalcEditMargin_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    pThis->AdjustLayout();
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
    impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(pThis, TRUE);
    WndState(pThis).nLeftColumnWidth = cx / 2;
    pThis->AdjustLayout();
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
    pThis->AdjustLayout();
}

// Symbol: ?OnUpdateSpin@CMFCPropertyGridCtrl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnUpdateSpin_CMFCPropertyGridCtrl__IEAA_J_K_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned __int64 wParam, __int64 lParam) {
    auto* prop = CurSelOf(pThis);
    const auto* item = FindPropertyGridPropertyState(prop);
    if (item && item->edit && !item->endingEdit && prop->IsEnabled())
        prop->CMFCPropertyGridProperty::OnUpdateValue();
    return 0;
}

// Symbol: ?OnVScroll@CMFCPropertyGridCtrl@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar) {
    auto* grid = FindMutablePropertyGridCtrlState(pThis);
    if (!grid || !grid->scrollBar || !grid->nVertScrollTotal) return;
    if (pScrollBar && pScrollBar->m_hWnd != grid->scrollBar->m_hWnd) return;
    HideTrackedTip(pThis);
    if (!impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(pThis, TRUE)) return;
    if (FindPropertyGridCtrlState(pThis) != grid || !grid->scrollBar || !grid->nVertScrollTotal) return;
    const int limit = std::max(0, grid->nVertScrollTotal - grid->nVertScrollPage + 1);
    int next = grid->nVertScrollOffset;
    switch (nSBCode) {
    case SB_TOP: next = 0; break;
    case SB_BOTTOM: next = limit; break;
    case SB_LINEUP: --next; break;
    case SB_LINEDOWN: ++next; break;
    case SB_PAGEUP: next -= grid->nVertScrollPage; break;
    case SB_PAGEDOWN: next += grid->nVertScrollPage; break;
    case SB_THUMBTRACK: case SB_THUMBPOSITION:
        next = static_cast<int>(std::min(nPos, static_cast<unsigned>(limit)));
        break;
    default: return;
    }
    next = std::clamp(next, 0, limit);
    const int delta = grid->nVertScrollOffset - next;
    if (!delta) return;
    grid->nVertScrollOffset = next;
    ::SetScrollPos(grid->scrollBar->m_hWnd, SB_CTL, next, TRUE);
    impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    ::ScrollWindowEx(pThis->m_hWnd, 0, delta * grid->nRowHeight, grid->listRect,
                     grid->listRect, nullptr, nullptr, SW_INVALIDATE | SW_ERASE);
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
        impl__Init_CMFCPropertyGridCtrl__MEAAXXZ(pThis);
    }
}

// Symbol: ?PreTranslateMessage@CMFCPropertyGridCtrl@@UEAAHPEAUtagMSG@@@Z
// Native child controls receive mouse and spin messages directly. The grid
// intercepts edit commands and leaves ordinary typing to the edit control.
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCPropertyGridCtrl__UEAAHPEAUtagMSG___Z(
    CMFCPropertyGridCtrl* pThis, MSG* pMsg) {
    const auto* grid = FindPropertyGridCtrlState(pThis);
    if (!grid || !pMsg) return FALSE;
    if (pMsg->message == WM_MOUSEMOVE || pMsg->message == WM_KEYDOWN || pMsg->message == WM_SYSKEYDOWN ||
        (pMsg->message >= WM_LBUTTONDOWN && pMsg->message <= WM_MBUTTONUP)) {
        if (grid->toolTip)
            ::SendMessageW(grid->toolTip, TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(pMsg));
        if (pMsg->message != WM_MOUSEMOVE) HideTrackedTip(pThis);
    }
    auto* prop = grid->current;
    const auto* item = FindPropertyGridPropertyState(prop);
    if (item && prop->IsEnabled()) {
        const auto key = static_cast<UINT>(pMsg->wParam);
        if (pMsg->message == WM_SYSKEYDOWN && (key == VK_RIGHT || key == VK_DOWN) && item->HasButton() &&
            impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z(pThis, prop, nullptr)) {
            ClickButtonAndNotify(pThis, prop, CPoint(-1, -1));
            return TRUE;
        }
        if (pMsg->message == WM_KEYDOWN) {
            if (key == VK_RETURN && !item->edit && IsGroupOf(prop)) {
                prop->Expand(!prop->IsExpanded());
                return TRUE;
            }
            if (key == VK_TAB && !item->edit && !IsGroupOf(prop))
                return impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z(pThis, prop, nullptr);
            if (item->edit) {
                const bool dropped = item->combo && ::SendMessageW(item->combo->m_hWnd, CB_GETDROPPEDSTATE, 0, 0);
                if (dropped && key != VK_RETURN) return FALSE;
                if (key == VK_RETURN || key == VK_ESCAPE) {
                    if (dropped) prop->CMFCPropertyGridProperty::OnSelectCombo();
                    if (impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(pThis, key == VK_RETURN))
                        ::SetFocus(pThis->m_hWnd);
                    else ::MessageBeep(-1);
                    return TRUE;
                }
                if ((key == VK_UP || key == VK_DOWN) && item->options.size() > 1)
                    return impl__OnRotateListValue_CMFCPropertyGridProperty__MEAAHH_Z(prop, key == VK_DOWN);
                return impl__ProcessClipboardAccelerators_CMFCPropertyGridCtrl__MEAAHI_Z(pThis, key);
            }
        }
    }
    return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}

// Symbol: ?ProcessClipboardAccelerators@CMFCPropertyGridCtrl@@MEAAHI@Z
extern "C" int MS_ABI impl__ProcessClipboardAccelerators_CMFCPropertyGridCtrl__MEAAHI_Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nChar) {
    const auto* item = FindPropertyGridPropertyState(CurSelOf(pThis));
    if (!item || !item->edit || !::IsWindow(item->edit->m_hWnd)) return FALSE;
    const bool ctrl = (::GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    const bool shift = (::GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    UINT message;
    if (ctrl && (nChar == 'C' || nChar == VK_INSERT)) message = WM_COPY;
    else if ((ctrl && nChar == 'V') || (shift && nChar == VK_INSERT)) message = WM_PASTE;
    else if ((ctrl && nChar == 'X') || (shift && nChar == VK_DELETE)) message = WM_CUT;
    else return FALSE;
    ::SendMessageW(item->edit->m_hWnd, message, 0, 0);
    return TRUE;
}

// Symbol: ?ReposProperties@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto* grid = FindMutablePropertyGridCtrlState(pThis);
    if (!grid) return;
    HideTrackedTip(pThis);
    while (grid->toolCount) {
        auto tool = ToolInfo(pThis->m_hWnd, grid->toolCount--);
        ::SendMessageW(grid->toolTip, TTM_DELTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
    }
    int y = grid->listRect.top - grid->nVertScrollOffset * grid->nRowHeight - 1;
    if (grid->alphabeticMode) {
        for (auto* prop : VisiblePropertyGridItems(pThis))
            impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(prop, &y);
    } else {
        for (auto* prop : grid->properties)
            impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(prop, &y);
    }
}

// Symbol: ?SetCurrFont@CMFCPropertyGridCtrl@@IEAAPEAUHFONT__@@PEAVCDC@@@Z
// Transcribed from retail entry RVA 0xc6e30 (mfc140u):
//     HFONT hFont = m_hFont != NULL ? m_hFont : (HFONT)::GetStockObject(DEFAULT_GUI_FONT);   // +0x578; 0x11
//     return (HFONT)::SelectObject(pDC != NULL ? pDC->m_hDC : NULL, hFont);                  // CDC +0x8; tail-jump
// (Retail selects into a NULL HDC when pDC is NULL; that is transcribed as-is,
// SelectObject then fails and returns NULL.)
extern "C" HFONT MS_ABI impl__SetCurrFont_CMFCPropertyGridCtrl__IEAAPEAUHFONT____PEAVCDC___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    HFONT hFont = pThis != nullptr ? WndState(pThis).hFont : nullptr;
    if (hFont == nullptr) hFont = static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    const HDC hdc = pDC != nullptr ? pDC->GetSafeHdc() : nullptr;
    return static_cast<HFONT>(::SelectObject(hdc, hFont));
}

// Symbol: ?SetScrollSizes@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__SetScrollSizes_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto* grid = FindMutablePropertyGridCtrlState(pThis);
    if (!grid || !grid->scrollBar || !grid->scrollBar->m_hWnd) return;
    const int count = static_cast<int>(VisiblePropertyGridItems(pThis).size());
    // MFC leaves one row of overlap when paging and uses the visible count
    // itself as the inclusive scrollbar maximum (mfc140u RVA 0xc9c60).
    const int page = grid->nRowHeight > 0 ? std::max(1, grid->listRect.Height() / grid->nRowHeight - 1) : 0;
    const bool enabled = page && count > page;
    grid->nVertScrollTotal = enabled ? count : 0;
    grid->nVertScrollPage = enabled ? page : 0;
    grid->nVertScrollOffset = enabled ? std::clamp(grid->nVertScrollOffset, 0, count - page + 1) : 0;
    SCROLLINFO info{sizeof(info), SIF_RANGE | SIF_PAGE | SIF_POS | SIF_DISABLENOSCROLL,
                    0, grid->nVertScrollTotal, static_cast<UINT>(grid->nVertScrollPage), grid->nVertScrollOffset};
    HWND bar = grid->scrollBar->m_hWnd;
    ::SetScrollInfo(bar, SB_CTL, &info, TRUE);
    ::EnableWindow(bar, TRUE);
    ::EnableScrollBar(bar, SB_CTL, enabled ? ESB_ENABLE_BOTH : ESB_DISABLE_BOTH);
}

// Symbol: ?SetVSDotNetLook@CMFCPropertyGridCtrl@@QEAAXH@Z
// Transcribed from retail entry RVA 0xcb170 (mfc140u):
//     m_bVSDotNetLook = bSet;                                                       // +0x558
//     if (m_hWnd != NULL) ::RedrawWindow(m_hWnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE);
extern "C" void MS_ABI impl__SetVSDotNetLook_CMFCPropertyGridCtrl__QEAAXH_Z(CMFCPropertyGridCtrl* pThis, int bSet) {
    if (!pThis) return;
    WndState(pThis).bVSDotNetLook = bSet ? TRUE : FALSE;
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
// m_rectTrackDescr, m_nHeaderHeight and m_nRowHeight live in PropertyGridWndState.
extern "C" void MS_ABI impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset) {
    if (!pThis) return;
    PropertyGridWndState& wnd = WndState(pThis);
    alignas(16) unsigned char dcStorage[sizeof(CClientDC)];
    CClientDC* pDC = impl___0CClientDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CClientDC*>(dcStorage), pThis);
    if (!::IsRectEmpty(&wnd.rectTrackDescr)) ::InvertRect(pDC->m_hDC, &wnd.rectTrackDescr);
    if (nOffset == INT_MIN) {
        ::SetRectEmpty(&wnd.rectTrackDescr);
    } else {
        RECT rectClient = {0, 0, 0, 0};
        ::GetClientRect(pThis->m_hWnd, &rectClient);
        nOffset = std::max(nOffset, static_cast<int>(rectClient.top) + wnd.nHeaderHeight + wnd.nRowHeight);
        nOffset = std::min(nOffset, static_cast<int>(rectClient.bottom) - wnd.nRowHeight);
        wnd.rectTrackDescr = rectClient;
        wnd.rectTrackDescr.top = nOffset - 1;
        wnd.rectTrackDescr.bottom = nOffset + 1;
        ::InvertRect(pDC->m_hDC, &wnd.rectTrackDescr);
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
extern "C" void MS_ABI impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset) {
    if (!pThis) return;
    PropertyGridWndState& wnd = WndState(pThis);
    alignas(16) unsigned char dcStorage[sizeof(CClientDC)];
    CClientDC* pDC = impl___0CClientDC__QEAA_PEAVCWnd___Z(reinterpret_cast<CClientDC*>(dcStorage), pThis);
    if (!::IsRectEmpty(&wnd.rectTrackHeader) && !wnd.bShowDragContext) {
        ::InvertRect(pDC->m_hDC, &wnd.rectTrackHeader);
    }
    if (nOffset < 0) {
        ::SetRectEmpty(&wnd.rectTrackHeader);
    } else {
        const CRect rectList = ListRectOf(pThis);
        wnd.rectTrackHeader = {rectList.left, rectList.top, rectList.right, rectList.bottom};
        wnd.rectTrackHeader.left += nOffset;
        wnd.rectTrackHeader.right = wnd.rectTrackHeader.left + 1;
        if (wnd.bShowDragContext) {
            RECT rectClient = {0, 0, 0, 0};
            ::GetClientRect(pThis->m_hWnd, &rectClient);
            const int nMaxWidth = static_cast<int>(rectClient.right - rectClient.left) - ::GetSystemMetrics(SM_CXHSCROLL) - 5;
            wnd.nLeftColumnWidth = std::min(std::max(wnd.nRowHeight, nOffset), nMaxWidth);
            pThis->AdjustLayout();
        } else {
            ::InvertRect(pDC->m_hDC, &wnd.rectTrackHeader);
        }
    }
    impl___1CClientDC__UEAA_XZ(pDC);
}

// Symbol: ?TrackToolTip@CMFCPropertyGridCtrl@@IEAAXVCPoint@@@Z
// A tracking tool in the native tooltip window overlays truncated cell text.
extern "C" void MS_ABI impl__TrackToolTip_CMFCPropertyGridCtrl__IEAAXVCPoint___Z(CMFCPropertyGridCtrl* pThis, CPoint point) {
    auto* grid = FindMutablePropertyGridCtrlState(pThis);
    if (!grid || !grid->toolTip || grid->bTracking || grid->bTrackingDescr) return;
    auto* prop = PropertyGridHitTestByPoint(pThis, point);
    const auto* item = FindPropertyGridPropertyState(prop);
    const int split = grid->listRect.left + grid->nLeftColumnWidth;
    if (!item || item->edit || std::abs(point.x - split) <= 2) {
        HideTrackedTip(pThis);
        return;
    }
    const bool name = point.x < split;
    CRect cell = item->row;
    if (name) {
        cell.right = split;
        if (IsGroupOf(prop)) cell.left += grid->nRowHeight;
    } else {
        cell.left = split;
        if (!item->button.IsRectEmpty() && prop == grid->current) cell.right = item->button.left;
    }
    const CString text = name ? prop->GetName() : prop->CMFCPropertyGridProperty::FormatProperty();
    HFONT font = grid->hFont ? grid->hFont : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
    if (!name && grid->bMarkModifiedProperties && prop->IsModified() && grid->hFontBold) font = grid->hFontBold;
    HDC dc = ::GetDC(pThis->m_hWnd);
    SIZE size{};
    if (dc) {
        HGDIOBJ old = ::SelectObject(dc, font);
        ::GetTextExtentPoint32W(dc, text, text.GetLength(), &size);
        ::SelectObject(dc, old);
        ::ReleaseDC(pThis->m_hWnd, dc);
    }
    if (text.IsEmpty() || !cell.PtInRect(point) || size.cx + 6 <= cell.Width()) {
        HideTrackedTip(pThis);
        return;
    }
    POINT pos{cell.left, cell.top};
    ::ClientToScreen(pThis->m_hWnd, &pos);
    auto tool = ToolInfo(pThis->m_hWnd, 0);
    tool.uFlags = TTF_TRACK | TTF_ABSOLUTE;
    grid->trackedText = text.GetString();
    tool.lpszText = grid->trackedText.data();
    ::SendMessageW(grid->toolTip, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
    ::SendMessageW(grid->toolTip, TTM_UPDATETIPTEXTW, 0, reinterpret_cast<LPARAM>(&tool));
    ::SendMessageW(grid->toolTip, TTM_TRACKPOSITION, 0, MAKELPARAM(pos.x, pos.y));
    ::SendMessageW(grid->toolTip, TTM_TRACKACTIVATE, TRUE, reinterpret_cast<LPARAM>(&tool));
}

// Symbol: ?UpdateColor@CMFCPropertyGridCtrl@@UEAAXK@Z
extern "C" void MS_ABI impl__UpdateColor_CMFCPropertyGridCtrl__UEAAXK_Z(CMFCPropertyGridCtrl* pThis, unsigned long color) {
    auto* prop = CurSelOf(pThis);
    const auto* item = FindPropertyGridPropertyState(prop);
    if (!item || item->kind != PropertyGridKind::Color) return;
    COLORREF old = static_cast<COLORREF>(prop->GetValue().lVal);
    impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(prop, color);
    if (color == CLR_NONE && item->edit) ::SetWindowTextW(item->edit->m_hWnd, L"");
    if (color != old) impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z(pThis, prop);
}


BOOL CMFCPropertyGridCtrl::PreTranslateMessage(MSG* msg) {
    return impl__PreTranslateMessage_CMFCPropertyGridCtrl__UEAAHPEAUtagMSG___Z(this, msg);
}

// The exported handlers and the CWnd dispatch path share a single state.
// Child controls use the same ID, so route WM_COMMAND by HWND as well.
LRESULT CMFCPropertyGridCtrl::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) {
    const CPoint pt(static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam)));
    auto* grid = FindMutablePropertyGridCtrlState(this);
    if (!grid) return CWnd::WindowProc(message, wParam, lParam);
    switch (message) {
    case WM_CREATE:
        return impl__OnCreate_CMFCPropertyGridCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(this, reinterpret_cast<CREATESTRUCTW*>(lParam));
    case WM_DESTROY:
        impl__OnDestroy_CMFCPropertyGridCtrl__IEAAXXZ(this);
        return 0;
    case WM_SIZE:
        impl__OnSize_CMFCPropertyGridCtrl__IEAAXIHH_Z(this, static_cast<UINT>(wParam), LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_SETFONT:
        grid->hFont = reinterpret_cast<HFONT>(wParam);
        impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(this);
        AdjustLayout();
        return 0;
    case WM_GETFONT: return reinterpret_cast<LRESULT>(grid->hFont);
    case WM_GETDLGCODE: return impl__OnGetDlgCode_CMFCPropertyGridCtrl__IEAAIXZ(this);
    case WM_PAINT: impl__OnPaint_CMFCPropertyGridCtrl__IEAAXXZ(this); return 0;
    case WM_ERASEBKGND: return TRUE;
    case WM_PRINTCLIENT:
        return impl__OnPrintClient_CMFCPropertyGridCtrl__IEAA_JPEAVCDC__I_Z(this,
            impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(reinterpret_cast<HDC>(wParam)), static_cast<UINT>(lParam));
    case WM_SETFOCUS:
        impl__OnSetFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(this,
            impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(reinterpret_cast<HWND>(wParam)));
        return 0;
    case WM_KILLFOCUS:
        impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(this,
            impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(reinterpret_cast<HWND>(wParam)));
        return 0;
    case WM_KEYDOWN:
        impl__OnKeyDown_CMFCPropertyGridCtrl__IEAAXIII_Z(this, static_cast<UINT>(wParam), LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_CHAR:
        impl__OnChar_CMFCPropertyGridCtrl__IEAAXIII_Z(this, static_cast<UINT>(wParam), LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_SETCURSOR:
        if (impl__OnSetCursor_CMFCPropertyGridCtrl__IEAAHPEAVCWnd__II_Z(
                this, this, LOWORD(lParam), HIWORD(lParam))) return TRUE;
        break;
    case WM_CANCELMODE:
        impl__OnCancelMode_CMFCPropertyGridCtrl__IEAAXXZ(this);
        return 0;
    case WM_RBUTTONDOWN:
        HideTrackedTip(this);
        impl__OnRButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wParam), pt);
        return 0;
    case WM_LBUTTONDOWN:
        HideTrackedTip(this);
        impl__OnLButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wParam), pt);
        return 0;
    case WM_LBUTTONDBLCLK:
        impl__OnLButtonDblClk_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wParam), pt);
        return 0;
    case WM_LBUTTONUP:
        impl__OnLButtonUp_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wParam), pt);
        return 0;
    case WM_MOUSEMOVE: {
        impl__OnMouseMove_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wParam), pt);
        if (!wParam) {
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, m_hWnd, 0};
            ::TrackMouseEvent(&track);
            impl__TrackToolTip_CMFCPropertyGridCtrl__IEAAXVCPoint___Z(this, pt);
        }
        return 0;
    }
    case WM_MOUSELEAVE: HideTrackedTip(this); break;
    case WM_MOUSEWHEEL:
        return impl__OnMouseWheel_CMFCPropertyGridCtrl__IEAAHIFVCPoint___Z(this, LOWORD(wParam), GET_WHEEL_DELTA_WPARAM(wParam), pt);
    case WM_VSCROLL:
        if (!lParam || (grid->scrollBar && reinterpret_cast<HWND>(lParam) == grid->scrollBar->m_hWnd))
            impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(this, LOWORD(wParam), HIWORD(wParam), grid->scrollBar.get());
        return 0;
    case WM_COMMAND: {
        const auto* item = FindPropertyGridPropertyState(grid->current);
        HWND child = reinterpret_cast<HWND>(lParam);
        if (!item || !child) break;
        if (item->edit && child == item->edit->m_hWnd && HIWORD(wParam) == EN_KILLFOCUS) {
            impl__OnEditKillFocus_CMFCPropertyGridCtrl__IEAAXXZ(this);
            return 0;
        }
        if (item->combo && child == item->combo->m_hWnd) {
            switch (HIWORD(wParam)) {
            case CBN_SELENDOK: impl__OnSelectCombo_CMFCPropertyGridCtrl__IEAAXXZ(this); return 0;
            case CBN_CLOSEUP: impl__OnCloseCombo_CMFCPropertyGridCtrl__IEAAXXZ(this); return 0;
            case CBN_KILLFOCUS: impl__OnComboKillFocus_CMFCPropertyGridCtrl__IEAAXXZ(this); return 0;
            }
        }
        break;
    }
    case WM_NOTIFY: {
        auto* hdr = reinterpret_cast<NMHDR*>(lParam);
        LRESULT result = 0;
        if (hdr && hdr->code == UDN_DELTAPOS)
            impl__OnSpinDeltaPos_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(this, hdr, &result);
        else
            impl__OnNotify_CMFCPropertyGridCtrl__MEAAH_K_JPEA_J_Z(this, wParam, lParam, &result);
        return result;
    }
    case WM_CTLCOLOREDIT: case WM_CTLCOLORSTATIC: {
        const auto* item = FindPropertyGridPropertyState(grid->current);
        if (item && item->edit && item->edit->m_hWnd == reinterpret_cast<HWND>(lParam)) {
            auto* dc = impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(reinterpret_cast<HDC>(wParam));
            if (auto brush = impl__OnCtlColor_CMFCPropertyGridProperty__MEAAPEAUHBRUSH____PEAVCDC__I_Z(
                    grid->current, dc, message - WM_CTLCOLORMSGBOX)) return reinterpret_cast<LRESULT>(brush);
        }
        break;
    }
    case WM_USER + 101: return impl__OnUpdateSpin_CMFCPropertyGridCtrl__IEAA_J_K_J_Z(this, wParam, lParam);
    }
    return CWnd::WindowProc(message, wParam, lParam);
}

// This grid draws no header window, so callers get one that has no window.
CMFCHeaderCtrl& CMFCPropertyGridCtrl::GetHeaderCtrl() {
    static CMFCHeaderCtrl header;
    return header;
}
