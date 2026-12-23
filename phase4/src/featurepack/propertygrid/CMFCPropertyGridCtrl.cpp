// CMFCPropertyGridCtrl — OpenMFC implementation.

#include "openmfc/afxstat_.h"

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "CMFCPropertyGridMembers.h"

#include <oleacc.h>
#include <algorithm>
#include <cstdlib>
#include <new>
#include <string>
#include <vector>

using namespace openmfc::detail::propertygrid;

extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnDestroy_CWnd__IEAAXXZ(CWnd* pThis);
extern "C" __int64 MS_ABI impl__OnGetObject_CWnd__IEAA_J_K_J_Z(CWnd* pThis, unsigned __int64 wParam, __int64 lParam);
extern "C" int MS_ABI impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(CWnd* pThis, WPARAM wParam, LPARAM lParam, LRESULT* pResult);
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CWnd__IEAAPEAUHBRUSH____PEAVCDC__PEAV1_I_Z(CWnd* pThis, CDC* pDC, void* pWnd, unsigned int nCtlColor);
extern "C" int MS_ABI impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(CWnd* pThis, MSG* pMsg);
extern "C" _AFX_THREAD_STATE* MS_ABI impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ();
extern "C" const wchar_t* MS_ABI impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(UINT, HCURSOR, HBRUSH, HICON);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* lpszResource, const wchar_t* lpszType);
extern "C" unsigned int impl__AFX_WM_PROPERTY_CHANGED__3IA;

extern "C" void* MS_ABI impl___0CPaintDC__QEAA_PEAVCWnd___Z(void* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl___1CPaintDC__UEAA_XZ(void* pThis);
extern "C" void* MS_ABI impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(void* pThis, void* pDC, void* pWnd);
extern "C" void MS_ABI impl___1CMemDC__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(
    CDC* pThis, const RECT* lpRect, unsigned long clrTopLeft, unsigned long clrBottomRight);

extern "C" void* MS_ABI impl___0CToolTipCtrl__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CToolTipCtrl__UEAA_XZ(void* pThis);
extern "C" void* MS_ABI impl___0CMFCHeaderCtrl__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CMFCHeaderCtrl__UEAA_XZ(void* pThis);
extern "C" void* MS_ABI impl___0CMFCPropertyGridToolTipCtrl__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CMFCPropertyGridToolTipCtrl__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__Create_CMFCPropertyGridToolTipCtrl__UEAAHPEAVCWnd___Z(void* pThis, CWnd* pWndParent);
extern "C" void MS_ABI impl__Hide_CMFCPropertyGridToolTipCtrl__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__Deactivate_CMFCPropertyGridToolTipCtrl__QEAAXXZ(void* pThis);
extern "C" void MS_ABI impl__Track_CMFCPropertyGridToolTipCtrl__QEAAXVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pThis, RECT* pRect, const CString* pStrText);

extern "C" void* MS_ABI impl___0CTagManager__QEAA_PEB_W_Z(void* pThis, const wchar_t* lpszBuffer);
extern "C" void MS_ABI impl___1CTagManager__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(void* pTagManager, const wchar_t* lpszTag, int* pValue);
extern "C" int MS_ABI impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    void* pThis, const wchar_t* lpszTag, CString* pStrValue, int bIsCharsList);
extern "C" int MS_ABI impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const char* pszUTF8, CString* pStrResult, int cbUTF8);

// Functions of the properties.
extern "C" void MS_ABI impl__AddTerminalProp_CMFCPropertyGridProperty__IEAAXAEAV__CList_PEAVCMFCPropertyGridProperty__PEAV1____Z(
    CMFCPropertyGridProperty* pThis, CList<CMFCPropertyGridProperty*, CMFCPropertyGridProperty*>* pList);
extern "C" CMFCPropertyGridProperty* MS_ABI impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(
    CMFCPropertyGridProperty* pThis, CPoint point, int* pClickArea);
extern "C" void MS_ABI impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(CMFCPropertyGridProperty* pThis, int* pY);
extern "C" void MS_ABI impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(void* pThis, unsigned long color);
void CloseGridColorPopup(CMFCPropertyGridProperty* prop);

// Functions of this class that others above them use.
extern "C" void MS_ABI impl__OnHeaderItemChanged_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, NMHDR* pNMHDR, LRESULT* pResult);
extern "C" void MS_ABI impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar);
extern "C" void MS_ABI impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis);
extern "C" HFONT MS_ABI impl__SetCurrFont_CMFCPropertyGridCtrl__IEAAPEAUHFONT____PEAVCDC___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC);
extern "C" void MS_ABI impl__SetScrollSizes_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis);
extern "C" void MS_ABI impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis);
extern "C" void MS_ABI impl__CalcEditMargin_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis);
extern "C" void MS_ABI impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset);
extern "C" void MS_ABI impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset);
extern "C" void MS_ABI impl__TrackToolTip_CMFCPropertyGridCtrl__IEAAXVCPoint___Z(CMFCPropertyGridCtrl* pThis, CPoint point);
extern "C" CMFCPropertyGridProperty* MS_ABI impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(
    CMFCPropertyGridCtrl* pThis, CPoint point, int* pClickArea, int bPropsOnly);
extern "C" void MS_ABI impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(
    CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp, int bExpandParents);
extern "C" void MS_ABI impl__SetVSDotNetLook_CMFCPropertyGridCtrl__QEAAXH_Z(CMFCPropertyGridCtrl* pThis, int bSet);
extern "C" void MS_ABI impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(CMFCPropertyGridCtrl* pThis, CWnd* pNewWnd);
extern "C" void MS_ABI impl__EnableHeaderCtrl_CMFCPropertyGridCtrl__QEAAXHPEB_W0_Z(
    CMFCPropertyGridCtrl* pThis, int bEnable, const wchar_t* lpszLeftColumn, const wchar_t* lpszRightColumn);
extern "C" void MS_ABI impl__EnableDescriptionArea_CMFCPropertyGridCtrl__QEAAXH_Z(CMFCPropertyGridCtrl* pThis, int bEnable);

namespace {
enum ClickArea { ClickExpandBox, ClickName, ClickValue, ClickDescription };
enum { HeaderId = 1, ScrollBarId = 2 };
constexpr UINT UpdateSpinMessage = WM_USER + 101;
constexpr int TextMargin = 4;
constexpr int MinColumnWidth = 5;      // that the values keep
constexpr int SplitterReach = 2;       // on both sides of the line between the columns
constexpr int DescriptionGap = 4;      // from the list to the border of the description
constexpr int HorizontalStretchCursor = 30980, VerticalStretchCursor = 30981;
constexpr DWORD RedrawNow = RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW;

void* ToolTipOf(CMFCPropertyGridCtrl* grid) { return &Of(grid).m_IPToolTip; }

// The color properties read the layout from a table beside the grid.
void ShowLayoutToColors(const CMFCPropertyGridCtrl* grid) {
    auto& state = EnsurePropertyGridCtrlState(grid);
    const auto& me = Of(grid);
    state.listRect = me.m_rectList;
    state.nRowHeight = me.m_nRowHeight;
    state.nLeftColumnWidth = me.m_nLeftColumnWidth;
}

HFONT CurrentFont(const GridMembers& me) {
    return me.m_hFont ? me.m_hFont : static_cast<HFONT>(::GetStockObject(DEFAULT_GUI_FONT));
}

HBRUSH BackgroundBrush(const GridMembers& me) {
    return static_cast<HBRUSH>((me.m_clrBackground == CLR_INVALID ? Global().brWindow : me.m_brBackground).m_hObject);
}

void Fill(HDC dc, const CRect& rect, COLORREF color) {
    const HBRUSH brush = ::CreateSolidBrush(color);
    ::FillRect(dc, rect, brush);
    ::DeleteObject(brush);
}

HCURSOR StretchCursor(bool vertical) {
    HCURSOR& cursor = vertical ? Global().hcurStretchVert : Global().hcurStretch;
    if (!cursor) {
        const wchar_t* name = MAKEINTRESOURCEW(vertical ? VerticalStretchCursor : HorizontalStretchCursor);
        cursor = ::LoadCursorW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_GROUP_CURSOR), name);
        if (!cursor) cursor = ::LoadCursorW(nullptr, vertical ? IDC_SIZENS : IDC_SIZEWE);
    }
    return cursor;
}

bool IsOnColumnSplitter(const GridMembers& me, CPoint point) {
    return point.y >= me.m_rectList.top && point.y <= me.m_rectList.bottom &&
           std::abs(point.x - me.Split()) <= SplitterReach;
}

bool IsOnDescriptionSplitter(const GridMembers& me, CPoint point) {
    const int offset = point.y - me.m_rectList.bottom;
    return me.m_bDescriptionArea && offset > DescriptionGap / 2 - 1 && offset <= DescriptionGap + 2;
}

// While a border moves without its contents, a line shows the new place.
void InvertTracker(CMFCPropertyGridCtrl* grid, const CRect& rect) {
    if (rect.IsRectEmpty()) return;
    const HDC dc = ::GetDC(grid->m_hWnd);
    ::PatBlt(dc, rect.left, rect.top, rect.Width(), rect.Height(), DSTINVERT);
    ::ReleaseDC(grid->m_hWnd, dc);
}

void SetHeaderWidth(CMFCPropertyGridCtrl* grid, int item, int width) {
    HDITEMW column{};
    column.mask = HDI_WIDTH;
    column.cxy = width;
    ::SendMessageW(Of(grid).Header().m_hWnd, HDM_SETITEMW, item, reinterpret_cast<LPARAM>(&column));
}

// The rows in their order on the screen.
template<class Action> void ForEachVisible(CMFCPropertyGridCtrl* grid, Action action) {
    const auto& me = Of(grid);
    auto visit = [&](auto&& self, CMFCPropertyGridProperty* property) -> void {
        if (!Of(property).m_bIsVisible) return;
        if (!(me.m_bAlphabeticMode && Of(property).IsTitle())) action(property);
        if (Of(property).m_bExpanded)
            ForEach(Of(property).m_lstSubItems, [&](CMFCPropertyGridProperty* item) { self(self, item); });
    };
    ForEach(me.m_bAlphabeticMode ? me.m_lstTerminalProps : me.m_lstProps,
            [&](CMFCPropertyGridProperty* property) { visit(visit, property); });
}

std::vector<CMFCPropertyGridProperty*> VisibleRows(CMFCPropertyGridCtrl* grid) {
    std::vector<CMFCPropertyGridProperty*> rows;
    ForEachVisible(grid, [&](CMFCPropertyGridProperty* property) { rows.push_back(property); });
    return rows;
}

// Opens what belongs to the button and reports a value that it changed.
void ClickButton(CMFCPropertyGridCtrl* grid, CMFCPropertyGridProperty* property, CPoint point) {
    const CString before = property->FormatProperty();
    property->OnClickButton(point);
    if (Of(grid).m_pSel == property && before != property->FormatProperty()) grid->OnPropertyChanged(property);
}

bool HasFocusInside(const CMFCPropertyGridCtrl* grid) {
    return ::IsChild(grid->m_hWnd, ::GetFocus()) != FALSE;
}

// The focus has left the editor and the list of a property. The grid may not have had it itself.
void EditorLostFocus(CMFCPropertyGridCtrl* grid, bool list) {
    auto& me = Of(grid);
    if (!me.m_pSel || !Of(me.m_pSel).m_pWndInPlace || HasFocusInside(grid)) return;
    if (!list && !me.m_pSel->OnEditKillFocus()) return;
    if (grid->EndEditItem(TRUE))
        impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(grid, CWnd::FromHandle(::GetFocus()));
    else if (me.m_pSel && Of(me.m_pSel).m_pWndInPlace)
        ::SetFocus(Of(me.m_pSel).m_pWndInPlace->m_hWnd);
}

// Accessible objects: the control itself, or the property that was found or selected last.
bool IsControl(const VARIANT& child) { return child.vt == VT_I4 && child.lVal == CHILDID_SELF; }

HRESULT CopyText(const wchar_t* text, BSTR* result) {
    *result = ::SysAllocString(text);
    return *result ? S_OK : E_OUTOFMEMORY;
}
} // namespace

CMFCPropertyGridCtrl::CMFCPropertyGridCtrl() {
    auto& me = Of(this);
    std::memset(me.m_ToolTip, 0, sizeof(GridMembers) - offsetof(GridMembers, m_ToolTip));
    impl___0CToolTipCtrl__QEAA_XZ(me.m_ToolTip);
    impl___0CMFCHeaderCtrl__QEAA_XZ(me.m_wndHeader);
    impl___0CMFCPropertyGridToolTipCtrl__QEAA_XZ(&me.m_IPToolTip);
    new (me.m_wndScrollVert) CScrollBar;
    new (&me.m_strTrue) CString(L"True");
    new (&me.m_strFalse) CString(L"False");
    new (&me.m_fontBold) CFont;
    new (&me.m_lstProps) PropertyList;
    new (&me.m_lstTerminalProps) PropertyList;
    new (&me.m_brBackground) CBrush;
    me.m_bHeaderCtrl = TRUE;
    me.m_bAlwaysShowUserTT = TRUE;
    me.m_cListDelimeter = L',';
    me.m_nDescrHeight = -1;
    me.m_nDescrRows = 3;
    me.m_bGroupNameFullWidth = TRUE;
    me.m_bShowDragContext = TRUE;
    me.m_clrBackground = me.m_clrText = me.m_clrGroupBackground = me.m_clrGroupText = CLR_INVALID;
    me.m_clrDescriptionBackground = me.m_clrDescriptionText = me.m_clrLine = CLR_INVALID;
    EnableActiveAccessibility();
}

CMFCPropertyGridCtrl::~CMFCPropertyGridCtrl() {
    if (m_hWnd) DestroyWindow();
    RemoveAll();
    auto& me = Of(this);
    me.m_brBackground.~CBrush();
    me.m_lstTerminalProps.~PropertyList();
    me.m_lstProps.~PropertyList();
    me.m_fontBold.~CFont();
    me.m_strFalse.~CString();
    me.m_strTrue.~CString();
    me.ScrollBar().~CScrollBar();
    impl___1CMFCPropertyGridToolTipCtrl__UEAA_XZ(&me.m_IPToolTip);
    impl___1CMFCHeaderCtrl__UEAA_XZ(me.m_wndHeader);
    impl___1CToolTipCtrl__UEAA_XZ(me.m_ToolTip);
    g_propertyGridCtrlStates.erase(this);
}

// Creation

BOOL CMFCPropertyGridCtrl::Create(DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID) {
    const wchar_t* name = impl__AfxRegisterWndClass__YAPEB_WIPEAUHICON____PEAUHBRUSH____0_Z(
        CS_DBLCLKS, ::LoadCursorW(nullptr, IDC_ARROW), reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1), nullptr);
    return name && CWnd::CreateEx(0, name, L"", dwStyle, rect, pParentWnd, nID);
}

// Symbol: ?PreSubclassWindow@CMFCPropertyGridCtrl@@MEAAXXZ
extern "C" void MS_ABI impl__PreSubclassWindow_CMFCPropertyGridCtrl__MEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    pThis->CWnd::PreSubclassWindow();
    // A window that this object creates is not complete before WM_CREATE.
    if (!impl__AfxGetThreadState__YAPEAV_AFX_THREAD_STATE__XZ()->m_pWndInit) pThis->Init();
}

// Symbol: ?OnCreate@CMFCPropertyGridCtrl@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCPropertyGridCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCPropertyGridCtrl* pThis, CREATESTRUCTW* lpCreateStruct) {
    if (impl__Default_CWnd__IEAA_JXZ(pThis) == -1) return -1;
    pThis->Init();
    return 0;
}

// Symbol: ?Init@CMFCPropertyGridCtrl@@MEAAXXZ
extern "C" void MS_ABI impl__Init_CMFCPropertyGridCtrl__MEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto& me = Of(pThis);
    const CWnd* parent = pThis->GetParent();
    me.m_bControlBarColors = parent && !parent->IsKindOf(CDialog::GetThisClass());
    pThis->InitHeader();
    if (!me.ScrollBar().m_hWnd) {
        const RECT empty{};
        me.ScrollBar().Create(WS_CHILD | WS_VISIBLE | SBS_VERT, empty, pThis, ScrollBarId);
    }
    if (!me.ToolTip().m_hWnd) {
        me.ToolTip().Create(pThis, TTS_ALWAYSTIP);
        me.ToolTip().Activate(TRUE);
    }
    if (!reinterpret_cast<CWnd&>(me.m_IPToolTip).m_hWnd)
        impl__Create_CMFCPropertyGridToolTipCtrl__UEAAHPEAVCWnd___Z(ToolTipOf(pThis), pThis);
    me.m_IPToolTip.m_nTextMargin = TextMargin;
    impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    pThis->AdjustLayout();
    impl__CalcEditMargin_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
}

// Symbol: ?InitHeader@CMFCPropertyGridCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__InitHeader_CMFCPropertyGridCtrl__UEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto& header = Of(pThis).Header();
    if (header.m_hWnd) return;
    const RECT empty{};
    if (!header.CWnd::CreateEx(0, WC_HEADERW, L"", WS_CHILD | WS_VISIBLE, empty, pThis, HeaderId)) return;
    const wchar_t* captions[] = {L"Property", L"Value"};
    for (int i = 0; i < 2; ++i) {
        HDITEMW column{};
        column.mask = HDI_TEXT | HDI_WIDTH | HDI_FORMAT;
        column.fmt = HDF_LEFT | HDF_STRING;
        column.pszText = const_cast<wchar_t*>(captions[i]);
        ::SendMessageW(header.m_hWnd, HDM_INSERTITEMW, i, reinterpret_cast<LPARAM>(&column));
    }
}

// Symbol: ?CreateBoldFont@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto& me = Of(pThis);
    me.m_fontBold.DeleteObject();
    LOGFONTW font{};
    ::GetObjectW(CurrentFont(me), sizeof(font), &font);
    font.lfWeight = FW_BOLD;
    me.m_fontBold.Attach(::CreateFontIndirectW(&font));
}

// Finds out where an edit control starts its text.
// Symbol: ?CalcEditMargin@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__CalcEditMargin_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto& me = Of(pThis);
    me.m_nEditLeftMargin = me.m_nBoldEditLeftMargin = 0;
    if (!pThis->m_hWnd) return;
    const HWND edit = ::CreateWindowExW(0, L"EDIT", L"", WS_CHILD, 0, 0, 0, 0, pThis->m_hWnd,
                                        reinterpret_cast<HMENU>(-1), nullptr, nullptr);
    if (!edit) return;
    auto margin = [&](HGDIOBJ font) {
        ::SendMessageW(edit, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
        return static_cast<int>(LOWORD(::SendMessageW(edit, EM_GETMARGINS, 0, 0)));
    };
    me.m_nEditLeftMargin = margin(CurrentFont(me));
    me.m_nBoldEditLeftMargin = margin(me.m_fontBold.m_hObject);
    ::DestroyWindow(edit);
}

// Restores the settings of a dialog template.
// Symbol: ?OnInitControl@CMFCPropertyGridCtrl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnInitControl_CMFCPropertyGridCtrl__IEAA_J_K_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned __int64 wParam, __int64 lParam) {
    const auto length = static_cast<int>(wParam);
    if (!lParam || length <= 0) return 0;
    CString text;
    impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
        reinterpret_cast<const char*>(lParam), &text, length);
    alignas(16) unsigned char tags[64];
    impl___0CTagManager__QEAA_PEB_W_Z(tags, text);
    auto read = [&](const wchar_t* name, BOOL& value) {
        return impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(tags, name, &value) != FALSE;
    };
    BOOL value = FALSE;
    if (read(L"MFCPropertyGrid_HeaderCtrl", value))
        impl__EnableHeaderCtrl_CMFCPropertyGridCtrl__QEAAXHPEB_W0_Z(pThis, value, L"Property", L"Value");
    if (read(L"MFCPropertyGrid_DescriptionArea", value))
        impl__EnableDescriptionArea_CMFCPropertyGridCtrl__QEAAXH_Z(pThis, value);
    CString rows;
    if (impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
            tags, L"MFCPropertyGrid_DescriptionRows", &rows, FALSE) && !rows.IsEmpty())
        pThis->SetDescriptionRows(_wtoi(rows));
    if (read(L"MFCPropertyGrid_AlphabeticMode", value)) pThis->SetAlphabeticMode(value);
    if (read(L"MFCPropertyGrid_ModifiedProperties", value)) pThis->MarkModifiedProperties(value, TRUE);
    if (read(L"MFCPropertyGrid_VSDotNetLook", value))
        impl__SetVSDotNetLook_CMFCPropertyGridCtrl__QEAAXH_Z(pThis, value);
    impl___1CTagManager__UEAA_XZ(tags);
    return 0;
}

// Symbol: ?OnDestroy@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto& me = Of(pThis);
    pThis->RemoveAll();
    if (me.ToolTip().m_hWnd) me.ToolTip().DestroyWindow();
    auto& tip = reinterpret_cast<CWnd&>(me.m_IPToolTip);
    if (tip.m_hWnd) tip.DestroyWindow();
    impl__OnDestroy_CWnd__IEAAXXZ(pThis);
}

// List of properties

int CMFCPropertyGridCtrl::AddProperty(CMFCPropertyGridProperty* pProp, int nPos, int bRedraw) {
    if (!pProp) return -1;
    auto& me = Of(this);
    pProp->SetOwnerList(this);
    int index = static_cast<int>(me.m_lstProps.GetCount());
    if (nPos < 0 || nPos >= index) {
        me.m_lstProps.AddTail(pProp);
    } else {
        me.m_lstProps.InsertBefore(me.m_lstProps.FindIndex(nPos), pProp);
        index = nPos;
    }
    if (bRedraw && m_hWnd) AdjustLayout();
    return index;
}

BOOL CMFCPropertyGridCtrl::DeleteProperty(CMFCPropertyGridProperty*& pProp, BOOL bRedraw, BOOL bAdjustLayout) {
    if (!pProp) return FALSE;
    auto& me = Of(this);
    BOOL removed = FALSE;
    for (auto position = me.m_lstProps.GetHeadPosition(); position != nullptr && !removed;) {
        const auto current = position;
        CMFCPropertyGridProperty* property = me.m_lstProps.GetNext(position);
        if (property != pProp) {
            removed = property->RemoveSubItem(pProp, TRUE);
            continue;
        }
        if (me.m_pSel == property || (me.m_pSel && property->IsSubItem(me.m_pSel))) me.m_pSel = nullptr;
        me.m_lstProps.RemoveAt(current);
        delete property;
        pProp = nullptr;
        removed = TRUE;
    }
    if (!removed) return FALSE;
    if (m_hWnd && bAdjustLayout) AdjustLayout();
    else if (m_hWnd && bRedraw) ::RedrawWindow(m_hWnd, nullptr, nullptr, RedrawNow);
    return TRUE;
}

BOOL CMFCPropertyGridCtrl::DeleteProperty(void*& pProp, BOOL bRedraw, BOOL bAdjustLayout) {
    auto* property = static_cast<CMFCPropertyGridProperty*>(pProp);
    const BOOL removed = DeleteProperty(property, bRedraw, bAdjustLayout);
    pProp = property;
    return removed;
}

void CMFCPropertyGridCtrl::RemoveAll() {
    auto& me = Of(this);
    me.m_pSel = nullptr;
    me.m_lstTerminalProps.RemoveAll();
    while (!me.m_lstProps.IsEmpty()) delete me.m_lstProps.RemoveHead();
    if (me.ToolTip().m_hWnd) {
        for (; me.m_nTooltipsCount > 0; --me.m_nTooltipsCount) {
            TOOLINFOW tool{};
            tool.cbSize = TTTOOLINFOW_V2_SIZE;
            tool.hwnd = m_hWnd;
            tool.uId = me.m_nTooltipsCount;
            ::SendMessageW(me.ToolTip().m_hWnd, TTM_DELTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
        }
    }
}

int CMFCPropertyGridCtrl::GetPropertyCount() const {
    return static_cast<int>(Of(this).m_lstProps.GetCount());
}

CMFCPropertyGridProperty* CMFCPropertyGridCtrl::GetProperty(int nIndex) const {
    const auto& properties = Of(this).m_lstProps;
    if (nIndex < 0 || nIndex >= properties.GetCount()) return nullptr;
    return properties.GetAt(properties.FindIndex(nIndex));
}

CMFCPropertyGridProperty* CMFCPropertyGridCtrl::FindItemByData(DWORD_PTR dwData, BOOL bSearchSubItems) const {
    CMFCPropertyGridProperty* found = nullptr;
    ForEach(Of(this).m_lstProps, [&](CMFCPropertyGridProperty* property) {
        if (found) return;
        if (property->GetData() == dwData) found = property;
        else if (bSearchSubItems) found = property->FindSubItemByData(dwData);
    });
    return found;
}

int CMFCPropertyGridCtrl::GetTotalItems(BOOL bIncludeHidden) const {
    const auto& me = Of(this);
    int count = 0;
    ForEach(me.m_bAlphabeticMode ? me.m_lstTerminalProps : me.m_lstProps, [&](CMFCPropertyGridProperty* property) {
        if (bIncludeHidden || property->IsVisible()) count += 1 + property->GetExpandedSubItems(bIncludeHidden);
    });
    return count;
}

int CMFCPropertyGridCtrl::CompareProps(const CMFCPropertyGridProperty* pProp1, const CMFCPropertyGridProperty* pProp2) const {
    return pProp1->GetName().Compare(pProp2->GetName());
}

void CMFCPropertyGridCtrl::ExpandAll(BOOL bExpand) {
    if (!m_hWnd) return;
    ForEach(Of(this).m_lstProps, [&](CMFCPropertyGridProperty* property) { property->ExpandDeep(bExpand); });
    AdjustLayout();
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RedrawNow);
}

void CMFCPropertyGridCtrl::ResetOriginalValues(BOOL bRedraw) {
    ForEach(Of(this).m_lstProps, [](CMFCPropertyGridProperty* property) { property->ResetOriginalValue(); });
    if (bRedraw && m_hWnd) ::RedrawWindow(m_hWnd, nullptr, nullptr, RedrawNow);
}

// Settings

CMFCHeaderCtrl& CMFCPropertyGridCtrl::GetHeaderCtrl() { return Of(this).Header(); }

void CMFCPropertyGridCtrl::SetDescriptionRows(int nRows) {
    Of(this).m_nDescrRows = nRows;
    if (!m_hWnd) return;
    AdjustLayout();
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RedrawNow);
}

void CMFCPropertyGridCtrl::MarkModifiedProperties(BOOL bMark, BOOL bRedraw) {
    Of(this).m_bMarkModifiedProperties = bMark;
    if (bRedraw && m_hWnd) ::RedrawWindow(m_hWnd, nullptr, nullptr, RedrawNow);
}

void CMFCPropertyGridCtrl::SetBoolLabels(const wchar_t* lpszTrue, const wchar_t* lpszFalse) {
    Of(this).m_strTrue = lpszTrue ? lpszTrue : L"";
    Of(this).m_strFalse = lpszFalse ? lpszFalse : L"";
    if (m_hWnd) ::RedrawWindow(m_hWnd, nullptr, nullptr, RedrawNow);
}

void CMFCPropertyGridCtrl::SetListDelimiter(wchar_t c) { Of(this).m_cListDelimeter = c; }

void CMFCPropertyGridCtrl::SetGroupNameFullWidth(BOOL bSet, BOOL bRedraw) {
    Of(this).m_bGroupNameFullWidth = bSet;
    if (bRedraw && m_hWnd) ::RedrawWindow(m_hWnd, nullptr, nullptr, RedrawNow);
}

void CMFCPropertyGridCtrl::SetAlphabeticMode(BOOL bSet) {
    auto& me = Of(this);
    if (!me.m_bAlphabeticMode == !bSet) return;
    SetCurSel(nullptr);
    me.m_bAlphabeticMode = bSet;
    me.m_nVertScrollOffset = 0;
    if (bSet) impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(this);
    if (!m_hWnd) return;
    AdjustLayout();
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RedrawNow);
}

// Symbol: ?SetVSDotNetLook@CMFCPropertyGridCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__SetVSDotNetLook_CMFCPropertyGridCtrl__QEAAXH_Z(CMFCPropertyGridCtrl* pThis, int bSet) {
    Of(pThis).m_bVSDotNetLook = bSet;
    if (pThis->m_hWnd) ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RedrawNow);
}

// Symbol: ?EnableDescriptionArea@CMFCPropertyGridCtrl@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableDescriptionArea_CMFCPropertyGridCtrl__QEAAXH_Z(CMFCPropertyGridCtrl* pThis, int bEnable) {
    Of(pThis).m_bDescriptionArea = bEnable;
    if (!pThis->m_hWnd) return;
    pThis->AdjustLayout();
    ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RedrawNow);
}

// Symbol: ?EnableHeaderCtrl@CMFCPropertyGridCtrl@@QEAAXHPEB_W0@Z
extern "C" void MS_ABI impl__EnableHeaderCtrl_CMFCPropertyGridCtrl__QEAAXHPEB_W0_Z(
    CMFCPropertyGridCtrl* pThis, int bEnable, const wchar_t* lpszLeftColumn, const wchar_t* lpszRightColumn) {
    auto& me = Of(pThis);
    if (me.m_pSel && Of(me.m_pSel).m_bInPlaceEdit) me.m_pSel->OnEndEdit();
    me.m_bHeaderCtrl = bEnable;
    if (!pThis->m_hWnd) return;
    if (bEnable) {
        const wchar_t* captions[] = {lpszLeftColumn, lpszRightColumn};
        for (int i = 0; i < 2; ++i) {
            HDITEMW column{};
            column.mask = HDI_TEXT;
            column.pszText = const_cast<wchar_t*>(captions[i] ? captions[i] : L"");
            ::SendMessageW(me.Header().m_hWnd, HDM_SETITEMW, i, reinterpret_cast<LPARAM>(&column));
        }
    }
    pThis->AdjustLayout();
    ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RedrawNow);
}

// Symbol: ?SetCustomColors@CMFCPropertyGridCtrl@@QEAAXKKKKKKK@Z
extern "C" void MS_ABI impl__SetCustomColors_CMFCPropertyGridCtrl__QEAAXKKKKKKK_Z(
    CMFCPropertyGridCtrl* pThis, COLORREF c1, COLORREF c2, COLORREF c3, COLORREF c4, COLORREF c5, COLORREF c6, COLORREF c7) {
    auto& me = Of(pThis);
    me.m_clrBackground = c1;
    me.m_clrText = c2;
    me.m_clrGroupBackground = c3;
    me.m_clrGroupText = c4;
    me.m_clrDescriptionBackground = c5;
    me.m_clrDescriptionText = c6;
    me.m_clrLine = c7;
    me.m_brBackground.DeleteObject();
    if (c1 != CLR_INVALID) me.m_brBackground.Attach(::CreateSolidBrush(c1));
}

// Symbol: ?GetCustomColors@CMFCPropertyGridCtrl@@QEAAXAEAK000000@Z
extern "C" void MS_ABI impl__GetCustomColors_CMFCPropertyGridCtrl__QEAAXAEAK000000_Z(
    CMFCPropertyGridCtrl* pThis, COLORREF* c1, COLORREF* c2, COLORREF* c3, COLORREF* c4, COLORREF* c5, COLORREF* c6, COLORREF* c7) {
    const auto& me = Of(pThis);
    *c1 = me.m_clrBackground;
    *c2 = me.m_clrText;
    *c3 = me.m_clrGroupBackground;
    *c4 = me.m_clrGroupText;
    *c5 = me.m_clrDescriptionBackground;
    *c6 = me.m_clrDescriptionText;
    *c7 = me.m_clrLine;
}

// Layout

// Symbol: ?SetCurrFont@CMFCPropertyGridCtrl@@IEAAPEAUHFONT__@@PEAVCDC@@@Z
extern "C" HFONT MS_ABI impl__SetCurrFont_CMFCPropertyGridCtrl__IEAAPEAUHFONT____PEAVCDC___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    return static_cast<HFONT>(::SelectObject(pDC->GetSafeHdc(), CurrentFont(Of(pThis))));
}

void CMFCPropertyGridCtrl::AdjustLayout() {
    auto& me = Of(this);
    if (!m_hWnd) return;
    impl__Hide_CMFCPropertyGridToolTipCtrl__QEAAXXZ(ToolTipOf(this));

    const HDC dc = ::GetDC(m_hWnd);
    const HGDIOBJ oldFont = ::SelectObject(dc, CurrentFont(me));
    TEXTMETRICW metrics{};
    ::GetTextMetricsW(dc, &metrics);
    ::SelectObject(dc, oldFont);
    ::ReleaseDC(m_hWnd, dc);
    me.m_nRowHeight = metrics.tmHeight + 4;

    CRect client;
    ::GetClientRect(m_hWnd, client);
    me.m_nHeaderHeight = me.m_bHeaderCtrl ? me.m_nRowHeight + 4 : 0;
    me.m_rectList = client;
    me.m_rectList.top += me.m_nHeaderHeight;
    if (me.m_bDescriptionArea && me.m_nDescrHeight != -1) {
        me.m_nDescrHeight = std::min(me.m_nDescrHeight, client.Height() - me.m_nRowHeight);
        me.m_rectList.bottom -= me.m_nDescrHeight;
    }
    impl__SetScrollSizes_CMFCPropertyGridCtrl__IEAAXXZ(this);

    const HWND scroll = me.ScrollBar().m_hWnd;
    if (scroll) {
        CRect bar(0, 0, 0, 0);
        if (me.m_nVertScrollTotal > 0) {
            const int width = ::GetSystemMetrics(SM_CXVSCROLL);
            me.m_rectList.right -= width;
            bar.SetRect(me.m_rectList.right, me.m_rectList.top, me.m_rectList.right + width, me.m_rectList.bottom);
        }
        ::SetWindowPos(scroll, nullptr, bar.left, bar.top, bar.Width(), bar.Height(), SWP_NOZORDER | SWP_NOACTIVATE);
    }

    me.m_nLeftColumnWidth = std::min(me.m_nLeftColumnWidth, me.m_rectList.Width() - MinColumnWidth);
    if (const HWND header = me.Header().m_hWnd) {
        if (me.m_bHeaderCtrl) {
            ::SendMessageW(header, WM_SETFONT, reinterpret_cast<WPARAM>(CurrentFont(me)), TRUE);
            ::SetWindowPos(header, nullptr, 0, 0, client.Width(), me.m_nHeaderHeight,
                           SWP_NOZORDER | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            // The header reports its new widths, which may round this one.
            const int width = me.m_nLeftColumnWidth;
            SetHeaderWidth(this, 0, width + 2);
            SetHeaderWidth(this, 1, client.Width() + 10);
            me.m_nLeftColumnWidth = width;
        } else {
            ::ShowWindow(header, SW_HIDE);
        }
    }
    impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(this);
    if (me.m_pSel && me.m_pSel->HasButton()) me.m_pSel->AdjustButtonRect();
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RedrawNow);
}

// Symbol: ?SetScrollSizes@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__SetScrollSizes_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto& me = Of(pThis);
    const int total = impl__GetTotalItems_CMFCPropertyGridCtrl__IEBAHH_Z(pThis, FALSE);
    const int page = me.m_nRowHeight ? me.m_rectList.Height() / me.m_nRowHeight - 1 : 0;
    if (total > page && me.m_nRowHeight) {
        me.m_nVertScrollTotal = total;
        me.m_nVertScrollPage = page;
        me.m_nVertScrollOffset = std::min(me.m_nVertScrollOffset, total);
    } else {
        me.m_nVertScrollTotal = me.m_nVertScrollPage = me.m_nVertScrollOffset = 0;
    }
    if (!me.ScrollBar().m_hWnd) return;
    SCROLLINFO info{sizeof(info), SIF_ALL};
    info.nMax = me.m_nVertScrollTotal;
    info.nPage = std::max(0, me.m_nVertScrollPage);
    info.nPos = me.m_nVertScrollOffset;
    ::SetScrollInfo(me.ScrollBar().m_hWnd, SB_CTL, &info, TRUE);
}

// Symbol: ?ReposProperties@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto& me = Of(pThis);
    if (!pThis->m_hWnd) return;
    int y = me.m_rectList.top - 1 - me.m_nVertScrollOffset * me.m_nRowHeight;
    me.m_lstTerminalProps.RemoveAll();
    if (me.m_bAlphabeticMode) {
        ForEach(me.m_lstProps, [&](CMFCPropertyGridProperty* property) {
            impl__AddTerminalProp_CMFCPropertyGridProperty__IEAAXAEAV__CList_PEAVCMFCPropertyGridProperty__PEAV1____Z(
                property, &me.m_lstTerminalProps);
        });
        auto clearTitles = [](auto&& self, CMFCPropertyGridProperty* property) -> void {
            if (!Of(property).IsTitle()) return;
            Of(property).m_Rect.SetRectEmpty();
            ForEach(Of(property).m_lstSubItems, [&](CMFCPropertyGridProperty* item) { self(self, item); });
        };
        ForEach(me.m_lstProps, [&](CMFCPropertyGridProperty* property) { clearTitles(clearTitles, property); });
    }
    ForEach(me.m_bAlphabeticMode ? me.m_lstTerminalProps : me.m_lstProps, [&](CMFCPropertyGridProperty* property) {
        impl__Reposition_CMFCPropertyGridProperty__IEAAXAEAH_Z(property, &y);
    });
    ShowLayoutToColors(pThis);

    const HWND toolTip = me.ToolTip().m_hWnd;
    if (!toolTip) return;
    TOOLINFOW tool{};
    tool.cbSize = TTTOOLINFOW_V2_SIZE;
    tool.hwnd = pThis->m_hWnd;
    for (; me.m_nTooltipsCount > 0; --me.m_nTooltipsCount) {
        tool.uId = me.m_nTooltipsCount;
        ::SendMessageW(toolTip, TTM_DELTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
    }
    ForEachVisible(pThis, [&](CMFCPropertyGridProperty* property) {
        const auto& item = Of(property);
        if (item.m_Rect.IsRectEmpty()) return;
        CRect cells[] = {item.m_Rect, item.m_Rect};
        cells[0].right = me.Split();
        cells[1].left = me.Split() + 1;
        for (int i = 0; i < (item.m_bGroup ? 1 : 2); ++i)
            me.ToolTip().AddTool(pThis, LPSTR_TEXTCALLBACKW, cells[i], ++me.m_nTooltipsCount);
    });
}

// Symbol: ?GetScrollBarCtrl@CMFCPropertyGridCtrl@@UEBAPEAVCScrollBar@@H@Z
extern "C" CScrollBar* MS_ABI impl__GetScrollBarCtrl_CMFCPropertyGridCtrl__UEBAPEAVCScrollBar__H_Z(
    const CMFCPropertyGridCtrl* pThis, int nBar) {
    return nBar == SB_VERT && Of(pThis).ScrollBar().m_hWnd ? &Of(pThis).ScrollBar() : nullptr;
}

// Symbol: ?OnVScroll@CMFCPropertyGridCtrl@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nSBCode, unsigned int nPos, CScrollBar* pScrollBar) {
    auto& me = Of(pThis);
    // A spin control in the grid sends this message, too.
    if (pScrollBar && pScrollBar->m_hWnd != me.ScrollBar().m_hWnd) return;
    pThis->EndEditItem(TRUE);
    const int last = me.m_nVertScrollTotal ? std::max(0, me.m_nVertScrollTotal - me.m_nVertScrollPage + 1) : 0;
    int offset = me.m_nVertScrollOffset;
    switch (nSBCode) {
    case SB_LINEUP: --offset; break;
    case SB_LINEDOWN: ++offset; break;
    case SB_PAGEUP: offset -= me.m_nVertScrollPage; break;
    case SB_PAGEDOWN: offset += me.m_nVertScrollPage; break;
    case SB_TOP: offset = 0; break;
    case SB_BOTTOM: offset = last; break;
    case SB_THUMBPOSITION: case SB_THUMBTRACK: offset = static_cast<int>(nPos); break;
    default: return;
    }
    offset = std::max(0, std::min(offset, last));
    const int rows = me.m_nVertScrollOffset - offset;
    if (!rows) return;
    me.m_nVertScrollOffset = offset;
    ::SetScrollPos(me.ScrollBar().m_hWnd, SB_CTL, offset, TRUE);
    ::ScrollWindowEx(pThis->m_hWnd, 0, rows * me.m_nRowHeight, me.m_rectList, me.m_rectList, nullptr, nullptr,
                     SW_INVALIDATE | SW_ERASE);
    impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    if (!me.m_pSel) return;
    CRect& button = Of(me.m_pSel).m_rectButton;
    if (!button.IsRectEmpty()) {
        button.OffsetRect(0, rows * me.m_nRowHeight);
        ::InvalidateRect(pThis->m_hWnd, button, TRUE);
    }
    ::UpdateWindow(pThis->m_hWnd);
}

// Symbol: ?OnMouseWheel@CMFCPropertyGridCtrl@@IEAAHIFVCPoint@@@Z
extern "C" int MS_ABI impl__OnMouseWheel_CMFCPropertyGridCtrl__IEAAHIFVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, short zDelta, CPoint pt) {
    for (int lines = std::abs(zDelta) / WHEEL_DELTA; lines > 0; --lines)
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, zDelta < 0 ? SB_LINEDOWN : SB_LINEUP, 0, nullptr);
    return TRUE;
}

// Symbol: ?EnsureVisible@CMFCPropertyGridCtrl@@QEAAXPEAVCMFCPropertyGridProperty@@H@Z
extern "C" void MS_ABI impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(
    CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp, int bExpandParents) {
    auto& me = Of(pThis);
    if (!pProp || !pThis->m_hWnd) return;
    if (bExpandParents)
        for (auto* parent = Of(pProp).m_pParent; parent; parent = Of(parent).m_pParent) parent->Expand(TRUE);
    const CRect row = Of(pProp).m_Rect;
    if (row.IsRectEmpty() || !me.m_nRowHeight) return;
    const int top = me.m_rectList.top - 1, bottom = me.m_rectList.bottom;
    if (row.top < top && row.bottom >= top) {
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_LINEUP, 0, nullptr);
    } else if (row.bottom > bottom && row.top <= bottom) {
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_LINEDOWN, 0, nullptr);
    } else if (row.top < top || row.bottom > bottom) {
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, SB_THUMBPOSITION, row.top / me.m_nRowHeight - me.m_nVertScrollOffset, nullptr);
    } else {
        return;
    }
    if (pProp == me.m_pSel && !Of(pProp).m_rectButton.IsRectEmpty()) {
        pProp->AdjustButtonRect();
        pProp->Redraw();
    }
}

// Symbol: ?OnSize@CMFCPropertyGridCtrl@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCPropertyGridCtrl__IEAAXIHH_Z(CMFCPropertyGridCtrl* pThis, unsigned int nType, int cx, int cy) {
    impl__Default_CWnd__IEAA_JXZ(pThis);
    pThis->EndEditItem(TRUE);
    Of(pThis).m_nLeftColumnWidth = cx / 2;
    pThis->AdjustLayout();
}

// Symbol: ?OnStyleChanged@CMFCPropertyGridCtrl@@IEAAXHPEAUtagSTYLESTRUCT@@@Z
extern "C" void MS_ABI impl__OnStyleChanged_CMFCPropertyGridCtrl__IEAAXHPEAUtagSTYLESTRUCT___Z(
    CMFCPropertyGridCtrl* pThis, int nStyleType, STYLESTRUCT* lpStyleStruct) {
    impl__Default_CWnd__IEAA_JXZ(pThis);
    pThis->AdjustLayout();
}

// Symbol: ?OnSetFont@CMFCPropertyGridCtrl@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CMFCPropertyGridCtrl__IEAAXPEAVCFont__H_Z(CMFCPropertyGridCtrl* pThis, CFont* pFont, int bRedraw) {
    auto& me = Of(pThis);
    me.m_hFont = pFont ? static_cast<HFONT>(pFont->m_hObject) : nullptr;
    impl__CreateBoldFont_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    impl__CalcEditMargin_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    pThis->AdjustLayout();
}

// Symbol: ?OnGetFont@CMFCPropertyGridCtrl@@IEAAPEAUHFONT__@@XZ
extern "C" HFONT MS_ABI impl__OnGetFont_CMFCPropertyGridCtrl__IEAAPEAUHFONT____XZ(CMFCPropertyGridCtrl* pThis) {
    return CurrentFont(Of(pThis));
}

// Symbol: ?OnNcCalcSize@CMFCPropertyGridCtrl@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCPropertyGridCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMFCPropertyGridCtrl* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (::GetWindowLongW(pThis->m_hWnd, GWL_STYLE) & WS_BORDER) ::InflateRect(&lpncsp->rgrc[0], -1, -1);
}

// Symbol: ?OnNcPaint@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    auto& me = Of(pThis);
    // The height of the description follows from the font, once the window appears.
    if (me.m_nDescrHeight == -1) {
        me.m_nDescrHeight = me.m_nDescrRows * me.m_nRowHeight + 2 * DescriptionGap;
        pThis->AdjustLayout();
    }
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Selection and hit test

// Symbol: ?HitTest@CMFCPropertyGridCtrl@@QEBAPEAVCMFCPropertyGridProperty@@VCPoint@@PEAW4ClickArea@2@H@Z
extern "C" CMFCPropertyGridProperty* MS_ABI impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(
    CMFCPropertyGridCtrl* pThis, CPoint point, int* pClickArea, int bPropsOnly) {
    auto& me = Of(pThis);
    if (!bPropsOnly && !me.m_rectList.PtInRect(point)) {
        if (pClickArea && me.m_bDescriptionArea && point.y > me.m_rectList.bottom - 1) *pClickArea = ClickDescription;
        return nullptr;
    }
    CMFCPropertyGridProperty* hit = nullptr;
    ForEach(me.m_bAlphabeticMode ? me.m_lstTerminalProps : me.m_lstProps, [&](CMFCPropertyGridProperty* property) {
        if (!hit) hit = impl__HitTest_CMFCPropertyGridProperty__QEAAPEAV1_VCPoint__PEAW4ClickArea_1__Z(property, point, pClickArea);
    });
    return hit;
}

void CMFCPropertyGridCtrl::SetCurSel(CMFCPropertyGridProperty* pProp, BOOL bRedraw) {
    auto& me = Of(this);
    if (me.m_pSel == pProp) {
        NotifyAccessibility(pProp);
        return;
    }
    // A value that is not valid keeps its editor, but not the selection.
    if (me.m_pSel && Of(me.m_pSel).m_bInPlaceEdit) EndEditItem(TRUE);
    bRedraw = bRedraw && m_hWnd;
    // The name of a property and the line beside it change with the selection.
    auto invalidate = [&](CMFCPropertyGridProperty* property) {
        CRect rect = Of(property).m_Rect;
        const bool narrow = !Of(property).m_bGroup && property->HasValueField();
        if (narrow && Of(property).m_rectButton.IsRectEmpty()) rect.right = rect.left + me.m_nLeftColumnWidth;
        ::InvalidateRect(m_hWnd, rect, TRUE);
    };
    CMFCPropertyGridProperty* old = me.m_pSel;
    OnChangeSelection(pProp, old);
    if (old) {
        old->OnKillSelection(pProp);
        if (bRedraw) invalidate(old);
    }
    me.m_pSel = pProp;
    if (pProp) {
        pProp->OnSetSelection(old);
        if (pProp->HasButton()) pProp->AdjustButtonRect();
        else Of(pProp).m_rectButton.SetRectEmpty();
        if (bRedraw) invalidate(pProp);
    }
    if (bRedraw) ::UpdateWindow(m_hWnd);
    NotifyAccessibility(pProp);
}

// Symbol: ?EditItem@CMFCPropertyGridCtrl@@UEAAHPEAVCMFCPropertyGridProperty@@PEAUtagPOINT@@@Z
extern "C" int MS_ABI impl__EditItem_CMFCPropertyGridCtrl__UEAAHPEAVCMFCPropertyGridProperty__PEAUtagPOINT___Z(
    CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp, POINT* point) {
    if (!pProp || !pThis->EndEditItem(TRUE)) return FALSE;
    auto& item = Of(pProp);
    if (item.IsTitle()) return FALSE;
    pProp->OnEdit(point);
    if (item.m_pWndInPlace) {
        ::SetFocus(item.m_pWndInPlace->m_hWnd);
        pProp->Redraw();
    }
    pThis->SetCurSel(pProp, TRUE);
    return TRUE;
}

// Symbol: ?EndEditItem@CMFCPropertyGridCtrl@@UEAAHH@Z
extern "C" int MS_ABI impl__EndEditItem_CMFCPropertyGridCtrl__UEAAHH_Z(CMFCPropertyGridCtrl* pThis, int bUpdateData) {
    auto& me = Of(pThis);
    CMFCPropertyGridProperty* property = me.m_pSel;
    if (!property || !Of(property).m_bInPlaceEdit) return TRUE;
    if (bUpdateData) {
        if (!pThis->ValidateItemData(property)) return FALSE;
        const BOOL updated = property->OnUpdateValue();
        // The parent window may have deleted the property when it heard of the change.
        if (me.m_pSel != property) return TRUE;
        if (!updated) return FALSE;
    }
    if (!Of(property).m_bInPlaceEdit) return TRUE;
    const bool focused = HasFocusInside(pThis);
    if (!property->OnEndEdit()) return FALSE;
    if (focused && !::GetFocus()) pThis->SetFocus();
    if (me.m_pSel == property) property->Redraw();
    return TRUE;
}

// Symbol: ?OnPropertyChanged@CMFCPropertyGridCtrl@@UEBAXPEAVCMFCPropertyGridProperty@@@Z
extern "C" void MS_ABI impl__OnPropertyChanged_CMFCPropertyGridCtrl__UEBAXPEAVCMFCPropertyGridProperty___Z(
    const CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp) {
    impl__SetModifiedFlag_CMFCPropertyGridProperty__IEAAXXZ(pProp);
    const HWND owner = pThis->m_hWndOwner ? pThis->m_hWndOwner : ::GetParent(pThis->m_hWnd);
    if (owner)
        ::SendMessageW(owner, impl__AFX_WM_PROPERTY_CHANGED__3IA, ::GetDlgCtrlID(pThis->m_hWnd),
                       reinterpret_cast<LPARAM>(pProp));
}

// Symbol: ?CloseColorPopup@CMFCPropertyGridCtrl@@UEAAXXZ
extern "C" void MS_ABI impl__CloseColorPopup_CMFCPropertyGridCtrl__UEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (Of(pThis).m_pSel) CloseGridColorPopup(Of(pThis).m_pSel);
}

// Symbol: ?UpdateColor@CMFCPropertyGridCtrl@@UEAAXK@Z
extern "C" void MS_ABI impl__UpdateColor_CMFCPropertyGridCtrl__UEAAXK_Z(CMFCPropertyGridCtrl* pThis, unsigned long color) {
    auto* property = Of(pThis).m_pSel;
    const auto* state = FindPropertyGridPropertyState(property);
    if (!state || state->kind != PropertyGridKind::Color) return;
    const CString before = property->FormatProperty();
    impl__SetColor_CMFCPropertyGridColorProperty__QEAAXK_Z(property, color);
    const CString after = property->FormatProperty();
    if (Of(property).m_pWndInPlace) ::SetWindowTextW(Of(property).m_pWndInPlace->m_hWnd, after);
    if (before != after) pThis->OnPropertyChanged(property);
}

// Mouse

// Symbol: ?OnLButtonDown@CMFCPropertyGridCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    auto& me = Of(pThis);
    POINT click{point.x, point.y};
    impl__Hide_CMFCPropertyGridToolTipCtrl__QEAAXXZ(ToolTipOf(pThis));
    pThis->SetFocus();
    if (IsOnColumnSplitter(me, point)) {
        me.m_bTracking = TRUE;
        ::SetCapture(pThis->m_hWnd);
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.x);
        return;
    }
    if (IsOnDescriptionSplitter(me, point)) {
        me.m_bTrackingDescr = TRUE;
        ::SetCapture(pThis->m_hWnd);
        impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.y);
        return;
    }
    int area = -1;
    CMFCPropertyGridProperty* hit = impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, point, &area, FALSE);
    if (!hit && area == ClickDescription) return;
    if (hit && area != ClickExpandBox && !hit->HasValueField()) area = ClickName;
    const bool changed = hit != me.m_pSel;
    pThis->SetCurSel(hit, TRUE);
    if (!hit || me.m_pSel != hit) return;
    auto& item = Of(hit);
    if (area == ClickExpandBox) {
        hit->Expand(!item.m_bExpanded);
    } else if (area == ClickName) {
        hit->OnClickName(point);
    } else if (area == ClickValue && item.m_bEnabled) {
        if (!pThis->EditItem(hit, &click) || me.m_pSel != hit) return;
        if (item.m_rectButton.PtInRect(point)) ClickButton(pThis, hit, point);
        else if (!changed || hit->IsProcessFirstClick()) hit->OnClickValue(WM_LBUTTONDOWN, point);
    }
}

// Symbol: ?OnRButtonDown@CMFCPropertyGridCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnRButtonDown_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    auto& me = Of(pThis);
    POINT click{point.x, point.y};
    impl__Hide_CMFCPropertyGridToolTipCtrl__QEAAXXZ(ToolTipOf(pThis));
    pThis->SetFocus();
    int area = -1;
    CMFCPropertyGridProperty* hit = impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, point, &area, FALSE);
    if (!hit && area == ClickDescription) return;
    if (hit && area != ClickExpandBox && !hit->HasValueField()) area = ClickName;
    const bool changed = hit != me.m_pSel;
    pThis->SetCurSel(hit, TRUE);
    if (!hit || me.m_pSel != hit) return;
    if (area == ClickName) {
        hit->OnRClickName(point);
    } else if (area == ClickValue) {
        hit->OnRClickValue(point, changed);
        if (changed || me.m_pSel != hit || !Of(hit).m_bEnabled) return;
        // The grid keeps the mouse until the editor closes.
        if (pThis->EditItem(hit, &click) && hit->IsProcessFirstClick() && hit->OnClickValue(WM_RBUTTONDOWN, point))
            ::SetCapture(pThis->m_hWnd);
    }
}

// Symbol: ?OnLButtonDblClk@CMFCPropertyGridCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    auto& me = Of(pThis);
    int area = -1;
    CMFCPropertyGridProperty* hit = impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, point, &area, FALSE);
    if (!hit || hit != me.m_pSel) return;
    if (Of(hit).m_bGroup && area != ClickValue) {
        hit->Expand(!Of(hit).m_bExpanded);
    } else if (Of(hit).IsTitle()) {
        hit->Expand(!Of(hit).m_bExpanded);
    } else if (Of(hit).m_bEnabled && pThis->EditItem(hit, nullptr) && me.m_pSel == hit) {
        hit->OnDblClk(point);
    }
}

// Symbol: ?OnMouseMove@CMFCPropertyGridCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    auto& me = Of(pThis);
    if (me.m_bTracking) impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.x);
    else if (me.m_bTrackingDescr) impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, point.y);
    else if (!(nFlags & (MK_LBUTTON | MK_RBUTTON | MK_MBUTTON))) impl__TrackToolTip_CMFCPropertyGridCtrl__IEAAXVCPoint___Z(pThis, point);
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnLButtonUp@CMFCPropertyGridCtrl@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCPropertyGridCtrl__IEAAXIVCPoint___Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nFlags, CPoint point) {
    auto& me = Of(pThis);
    const CRect header = me.m_rectTrackHeader, description = me.m_rectTrackDescr;
    if (me.m_bTracking) {
        if (!me.m_bShowDragContext) InvertTracker(pThis, header);
        me.m_bTracking = FALSE;
        me.m_rectTrackHeader.SetRectEmpty();
        ::ReleaseCapture();
        if (!me.m_bShowDragContext && !header.IsRectEmpty()) {
            me.m_nLeftColumnWidth = std::max<int>(me.m_nRowHeight, header.left - me.m_rectList.left);
            impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
            if (me.m_bHeaderCtrl) {
                SetHeaderWidth(pThis, 0, me.m_nLeftColumnWidth + 2);
                return;
            }
        }
        ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RedrawNow);
        return;
    }
    if (me.m_bTrackingDescr) {
        InvertTracker(pThis, description);
        me.m_bTrackingDescr = FALSE;
        me.m_rectTrackDescr.SetRectEmpty();
        ::ReleaseCapture();
        CRect client;
        ::GetClientRect(pThis->m_hWnd, client);
        me.m_nDescrHeight = client.bottom - description.bottom + DescriptionGap - 1;
        pThis->AdjustLayout();
        ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, RedrawNow);
        return;
    }
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnCancelMode@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    impl__Default_CWnd__IEAA_JXZ(pThis);
    pThis->EndEditItem(TRUE);
    auto& me = Of(pThis);
    if (!me.m_bTracking && !me.m_bTrackingDescr) return;
    if (me.m_bTrackingDescr) InvertTracker(pThis, me.m_rectTrackDescr);
    else if (!me.m_bShowDragContext) InvertTracker(pThis, me.m_rectTrackHeader);
    me.m_bTracking = me.m_bTrackingDescr = FALSE;
    me.m_rectTrackHeader.SetRectEmpty();
    me.m_rectTrackDescr.SetRectEmpty();
    ::ReleaseCapture();
}

// Symbol: ?TrackHeader@CMFCPropertyGridCtrl@@IEAAXH@Z
extern "C" void MS_ABI impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset) {
    auto& me = Of(pThis);
    if (!me.m_bShowDragContext) InvertTracker(pThis, me.m_rectTrackHeader);
    if (nOffset < me.m_rectList.left) {
        me.m_rectTrackHeader.SetRectEmpty();
        return;
    }
    me.m_rectTrackHeader.SetRect(nOffset, me.m_rectList.top, nOffset + 1, me.m_rectList.bottom);
    if (!me.m_bShowDragContext) {
        InvertTracker(pThis, me.m_rectTrackHeader);
        return;
    }
    CRect client;
    ::GetClientRect(pThis->m_hWnd, client);
    const int widest = client.Width() - ::GetSystemMetrics(SM_CXVSCROLL) - MinColumnWidth;
    const int before = me.m_nLeftColumnWidth;
    me.m_nLeftColumnWidth = std::min(widest, std::max(me.m_nRowHeight, nOffset - me.m_rectList.left));
    // The header reports its new width, and the grid is drawn then.
    if (me.m_bHeaderCtrl && me.m_nLeftColumnWidth != before) {
        SetHeaderWidth(pThis, 0, me.m_nLeftColumnWidth + 2);
        return;
    }
    impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    ::RedrawWindow(pThis->m_hWnd, me.m_rectList, nullptr, RedrawNow);
}

// Symbol: ?TrackDescr@CMFCPropertyGridCtrl@@IEAAXH@Z
extern "C" void MS_ABI impl__TrackDescr_CMFCPropertyGridCtrl__IEAAXH_Z(CMFCPropertyGridCtrl* pThis, int nOffset) {
    auto& me = Of(pThis);
    InvertTracker(pThis, me.m_rectTrackDescr);
    CRect client;
    ::GetClientRect(pThis->m_hWnd, client);
    const int y = std::max<int>(me.m_rectList.top + me.m_nRowHeight, std::min<int>(nOffset, client.bottom - me.m_nRowHeight));
    me.m_rectTrackDescr.SetRect(client.left, y - 1, client.right, y + 1);
    InvertTracker(pThis, me.m_rectTrackDescr);
}

// Symbol: ?OnSetCursor@CMFCPropertyGridCtrl@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCPropertyGridCtrl__IEAAHPEAVCWnd__II_Z(
    CMFCPropertyGridCtrl* pThis, CWnd* pWnd, unsigned int nHitTest, unsigned int message) {
    if (nHitTest == HTCLIENT) {
        const auto& me = Of(pThis);
        POINT position{};
        ::GetCursorPos(&position);
        ::ScreenToClient(pThis->m_hWnd, &position);
        const CPoint point(position.x, position.y);
        const bool column = IsOnColumnSplitter(me, point);
        if (column || IsOnDescriptionSplitter(me, point)) {
            ::SetCursor(StretchCursor(!column));
            return TRUE;
        }
    }
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}

// Columns of the header

// Symbol: ?OnHeaderItemChanged@CMFCPropertyGridCtrl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnHeaderItemChanged_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, NMHDR* pNMHDR, LRESULT* pResult) {
    auto& me = Of(pThis);
    *pResult = 0;
    if (reinterpret_cast<NMHEADERW*>(pNMHDR)->iItem != 0) return;
    HDITEMW column{};
    column.mask = HDI_WIDTH;
    if (!::SendMessageW(me.Header().m_hWnd, HDM_GETITEMW, 0, reinterpret_cast<LPARAM>(&column))) return;
    me.m_nLeftColumnWidth = column.cxy - 2;
    impl__ReposProperties_CMFCPropertyGridCtrl__IEAAXXZ(pThis);
    ::RedrawWindow(pThis->m_hWnd, me.m_rectList, nullptr, RedrawNow);
}

// Symbol: ?OnHeaderTrack@CMFCPropertyGridCtrl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnHeaderTrack_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, NMHDR* pNMHDR, LRESULT* pResult) {
    *pResult = 0;
    const auto* change = reinterpret_cast<NMHEADERW*>(pNMHDR);
    if (change->iItem == 0 && change->pitem && (change->pitem->mask & HDI_WIDTH))
        impl__TrackHeader_CMFCPropertyGridCtrl__IEAAXH_Z(pThis, change->pitem->cxy);
}

// Symbol: ?OnHeaderEndTrack@CMFCPropertyGridCtrl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnHeaderEndTrack_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, NMHDR* pNMHDR, LRESULT* pResult) {
    *pResult = 0;
    if (!Of(pThis).m_bShowDragContext) InvertTracker(pThis, Of(pThis).m_rectTrackHeader);
    Of(pThis).m_rectTrackHeader.SetRectEmpty();
}

// Keyboard and focus

// Symbol: ?OnGetDlgCode@CMFCPropertyGridCtrl@@IEAAIXZ
extern "C" unsigned int MS_ABI impl__OnGetDlgCode_CMFCPropertyGridCtrl__IEAAIXZ(CMFCPropertyGridCtrl* pThis) {
    return DLGC_WANTARROWS | DLGC_WANTCHARS;
}

// Symbol: ?OnSetFocus@CMFCPropertyGridCtrl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(CMFCPropertyGridCtrl* pThis, CWnd* pOldWnd) {
    auto& me = Of(pThis);
    impl__Default_CWnd__IEAA_JXZ(pThis);
    me.m_bFocused = TRUE;
    if (me.m_pSel) me.m_pSel->Redraw();
}

// Symbol: ?OnKillFocus@CMFCPropertyGridCtrl@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCPropertyGridCtrl__IEAAXPEAVCWnd___Z(CMFCPropertyGridCtrl* pThis, CWnd* pNewWnd) {
    auto& me = Of(pThis);
    impl__Default_CWnd__IEAA_JXZ(pThis);
    if (pNewWnd && ::IsChild(pThis->m_hWnd, pNewWnd->m_hWnd)) return;
    me.m_bFocused = FALSE;
    if (!me.m_pSel || !me.m_pSel->OnKillFocus(pNewWnd)) return;
    pThis->EndEditItem(TRUE);
    if (me.m_pSel) me.m_pSel->Redraw();
}

// Symbol: ?OnEditKillFocus@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditKillFocus_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    EditorLostFocus(pThis, false);
}

// Symbol: ?OnComboKillFocus@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnComboKillFocus_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    EditorLostFocus(pThis, true);
}

// Symbol: ?OnChar@CMFCPropertyGridCtrl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnChar_CMFCPropertyGridCtrl__IEAAXIII_Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    auto* property = Of(pThis).m_pSel;
    if (property && Of(property).m_bEnabled && pThis->EditItem(property, nullptr) && Of(pThis).m_pSel == property &&
        Of(property).m_pWndInPlace) {
        property->PushChar(nChar);
        return;
    }
    impl__Default_CWnd__IEAA_JXZ(pThis);
}

// Symbol: ?OnKeyDown@CMFCPropertyGridCtrl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CMFCPropertyGridCtrl__IEAAXIII_Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    auto& me = Of(pThis);
    impl__Hide_CMFCPropertyGridToolTipCtrl__QEAAXXZ(ToolTipOf(pThis));
    CMFCPropertyGridProperty* property = me.m_pSel;
    if (property) {
        const bool expands = Of(property).m_bGroup;
        if (nChar == VK_ADD || nChar == VK_SUBTRACT) {
            if (expands) property->Expand(nChar == VK_ADD);
            return;
        }
        if (nChar == VK_F4) {
            if (pThis->EditItem(property, nullptr) && me.m_pSel == property && (Of(property).m_dwFlags & HasButton))
                ClickButton(pThis, property, CPoint(-1, -1));
            return;
        }
        if ((nChar == VK_LEFT && expands && Of(property).m_bExpanded) ||
            (nChar == VK_RIGHT && expands && !Of(property).m_bExpanded)) {
            property->Expand(nChar == VK_RIGHT);
            return;
        }
    }

    const auto rows = VisibleRows(pThis);
    const int last = static_cast<int>(rows.size()) - 1;
    const auto found = std::find(rows.begin(), rows.end(), property);
    int index = property && found != rows.end() ? static_cast<int>(found - rows.begin()) : -1;
    if (index < 0 && nChar != VK_END) {
        if (nChar != VK_UP && nChar != VK_DOWN && nChar != VK_LEFT && nChar != VK_RIGHT &&
            nChar != VK_PRIOR && nChar != VK_NEXT) index = 0;
        else nChar = VK_HOME;
    }
    if (last < 0) {
        impl__Default_CWnd__IEAA_JXZ(pThis);
        return;
    }
    const int page = std::max(1, me.m_nVertScrollTotal ? me.m_nVertScrollPage : last);
    int scroll = -1;
    switch (nChar) {
    case VK_HOME: index = 0; scroll = SB_TOP; break;
    case VK_END: index = last; scroll = SB_BOTTOM; break;
    case VK_UP: case VK_LEFT: --index; break;
    case VK_DOWN: case VK_RIGHT: ++index; break;
    case VK_PRIOR: case VK_NEXT:
        impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, property, FALSE);
        index += nChar == VK_NEXT ? page : -page;
        scroll = nChar == VK_NEXT ? SB_PAGEDOWN : SB_PAGEUP;
        break;
    default:
        impl__Default_CWnd__IEAA_JXZ(pThis);
        return;
    }
    CMFCPropertyGridProperty* next = rows[std::max(0, std::min(index, last))];
    if (next != me.m_pSel || scroll >= 0) {
        pThis->SetCurSel(next, TRUE);
        if (scroll < 0) impl__EnsureVisible_CMFCPropertyGridCtrl__QEAAXPEAVCMFCPropertyGridProperty__H_Z(pThis, next, FALSE);
    }
    if (scroll >= 0) {
        impl__OnVScroll_CMFCPropertyGridCtrl__IEAAXIIPEAVCScrollBar___Z(pThis, scroll, 0, nullptr);
    }
}

// Symbol: ?ProcessClipboardAccelerators@CMFCPropertyGridCtrl@@MEAAHI@Z
extern "C" int MS_ABI impl__ProcessClipboardAccelerators_CMFCPropertyGridCtrl__MEAAHI_Z(
    CMFCPropertyGridCtrl* pThis, unsigned int nChar) {
    const auto* property = Of(pThis).m_pSel;
    if (!property || !Of(property).m_pWndInPlace) return FALSE;
    const bool control = (::GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0;
    const bool shift = (::GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    UINT command;
    if (control && (nChar == 'C' || nChar == VK_INSERT)) command = WM_COPY;
    else if ((control && nChar == 'V') || (shift && nChar == VK_INSERT)) command = WM_PASTE;
    else if ((control && nChar == 'X') || (shift && nChar == VK_DELETE)) command = WM_CUT;
    else return FALSE;
    ::SendMessageW(Of(property).m_pWndInPlace->m_hWnd, command, 0, 0);
    return TRUE;
}

// Symbol: ?PreTranslateMessage@CMFCPropertyGridCtrl@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCPropertyGridCtrl__UEAAHPEAUtagMSG___Z(
    CMFCPropertyGridCtrl* pThis, MSG* pMsg) {
    auto& me = Of(pThis);
    const UINT message = pMsg->message;
    const auto key = static_cast<UINT>(pMsg->wParam);
    switch (message) {
    case WM_KEYDOWN: case WM_SYSKEYDOWN: case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_MBUTTONDOWN:
    case WM_LBUTTONUP: case WM_RBUTTONUP: case WM_MBUTTONUP: case WM_NCLBUTTONDOWN: case WM_NCRBUTTONDOWN:
    case WM_NCMBUTTONDOWN: case WM_NCLBUTTONUP: case WM_NCRBUTTONUP: case WM_NCMBUTTONUP:
        impl__Deactivate_CMFCPropertyGridToolTipCtrl__QEAAXXZ(ToolTipOf(pThis));
        [[fallthrough]];
    case WM_MOUSEMOVE:
        if (me.ToolTip().m_hWnd) ::SendMessageW(me.ToolTip().m_hWnd, TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(pMsg));
        break;
    default: break;
    }

    CMFCPropertyGridProperty* property = me.m_pSel;
    if (!property) return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
    auto& item = Of(property);
    if (message == WM_SYSKEYDOWN && (key == VK_DOWN || key == VK_RIGHT) && (item.m_dwFlags & HasButton) && item.m_bEnabled) {
        if (pThis->EditItem(property, nullptr) && me.m_pSel == property) ClickButton(pThis, property, CPoint(-1, -1));
        return TRUE;
    }
    if (message != WM_KEYDOWN) return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
    if (key == VK_TAB && property->OnActivateByTab()) return TRUE;
    if (!item.m_bInPlaceEdit) {
        if (key == VK_RETURN && item.m_bGroup) {
            property->Expand(!item.m_bExpanded);
            return TRUE;
        }
        return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
    }

    const HWND combo = item.m_pWndCombo ? item.m_pWndCombo->m_hWnd : nullptr;
    const bool dropped = combo && ::SendMessageW(combo, CB_GETDROPPEDSTATE, 0, 0);
    switch (key) {
    case VK_RETURN:
        if (dropped) {
            property->OnSelectCombo();
            ::SendMessageW(combo, CB_SHOWDROPDOWN, FALSE, 0);
        }
        pThis->EndEditItem(TRUE);
        return TRUE;
    case VK_ESCAPE:
        if (dropped) break;
        pThis->EndEditItem(FALSE);
        return TRUE;
    case VK_UP: case VK_DOWN:
        if (dropped) break;
        if (combo) property->OnRotateListValue(key == VK_DOWN);
        else ::SendMessageW(item.m_pWndInPlace->m_hWnd, message, pMsg->wParam, pMsg->lParam);
        return TRUE;
    default:
        if (!dropped && pThis->ProcessClipboardAccelerators(key)) return TRUE;
        break;
    }
    return impl__PreTranslateMessage_CWnd__UEAAHPEAUtagMSG___Z(pThis, pMsg);
}

// Child windows

// Symbol: ?OnClickButton@CMFCPropertyGridCtrl@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClickButton_CMFCPropertyGridCtrl__UEAAXVCPoint___Z(CMFCPropertyGridCtrl* pThis, CPoint point) {
    auto* property = Of(pThis).m_pSel;
    if (!property || !Of(property).m_bInPlaceEdit) return;
    property->OnUpdateValue();
    if (Of(pThis).m_pSel == property) ClickButton(pThis, property, point);
}

// Symbol: ?OnSelectCombo@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelectCombo_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (Of(pThis).m_pSel) Of(pThis).m_pSel->OnSelectCombo();
}

// Symbol: ?OnCloseCombo@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnCloseCombo_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    if (Of(pThis).m_pSel) Of(pThis).m_pSel->OnCloseCombo();
}

// The control changes the text after this notification.
// Symbol: ?OnSpinDeltaPos@CMFCPropertyGridCtrl@@IEAAXPEAUtagNMHDR@@PEA_J@Z
extern "C" void MS_ABI impl__OnSpinDeltaPos_CMFCPropertyGridCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, NMHDR* pNMHDR, LRESULT* pResult) {
    *pResult = 0;
    ::PostMessageW(pThis->m_hWnd, UpdateSpinMessage, 0, 0);
}

// Symbol: ?OnUpdateSpin@CMFCPropertyGridCtrl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnUpdateSpin_CMFCPropertyGridCtrl__IEAA_J_K_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned __int64 wParam, __int64 lParam) {
    auto* property = Of(pThis).m_pSel;
    if (property && Of(property).m_pWndInPlace) property->OnUpdateValue();
    return 0;
}

// Symbol: ?OnNotify@CMFCPropertyGridCtrl@@MEAAH_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnNotify_CMFCPropertyGridCtrl__MEAAH_K_JPEA_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned __int64 wParam, __int64 lParam, __int64* pResult) {
    const auto* header = reinterpret_cast<const NMHDR*>(lParam);
    const HWND toolTip = Of(pThis).ToolTip().m_hWnd;
    if (header && toolTip && header->hwndFrom == toolTip && header->code == static_cast<UINT>(TTN_SHOW))
        ::SetWindowPos(toolTip, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    return impl__OnNotify_CWnd__MEAAH_K_JPEA_J_Z(pThis, wParam, lParam, pResult);
}

// Symbol: ?OnCtlColor@CMFCPropertyGridCtrl@@IEAAPEAUHBRUSH__@@PEAVCDC@@PEAVCWnd@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCPropertyGridCtrl__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, CWnd* pWnd, unsigned int nCtlColor) {
    auto* property = Of(pThis).m_pSel;
    if (property && Of(property).m_bInPlaceEdit)
        if (const HBRUSH brush = property->OnCtlColor(pDC, nCtlColor)) return brush;
    return impl__OnCtlColor_CWnd__IEAAPEAUHBRUSH____PEAVCDC__PEAV1_I_Z(pThis, pDC, pWnd, nCtlColor);
}

// Tooltips

// Symbol: ?OnNeedTipText@CMFCPropertyGridCtrl@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CMFCPropertyGridCtrl__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned int id, NMHDR* pNMH, LRESULT* pResult) {
    static thread_local std::wstring text;
    auto& me = Of(pThis);
    if (!pNMH || !me.ToolTip().m_hWnd || pNMH->hwndFrom != me.ToolTip().m_hWnd) return FALSE;
    POINT position{};
    ::GetCursorPos(&position);
    ::ScreenToClient(pThis->m_hWnd, &position);
    int area = -1;
    auto* property = impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, CPoint(position.x, position.y), &area, FALSE);
    if (!property) return FALSE;
    text = (area == ClickValue ? property->GetValueTooltip() : property->GetNameTooltip()).GetString();
    if (text.empty()) return FALSE;
    reinterpret_cast<NMTTDISPINFOW*>(pNMH)->lpszText = text.data();
    return TRUE;
}

// Shows the whole text over a cell that has no room for it.
// Symbol: ?TrackToolTip@CMFCPropertyGridCtrl@@IEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__TrackToolTip_CMFCPropertyGridCtrl__IEAAXVCPoint___Z(CMFCPropertyGridCtrl* pThis, CPoint point) {
    auto& me = Of(pThis);
    if (me.m_bTracking || me.m_bTrackingDescr) return;
    POINT position{point.x, point.y};
    ::ClientToScreen(pThis->m_hWnd, &position);
    const HWND tip = reinterpret_cast<CWnd&>(me.m_IPToolTip).m_hWnd;
    const bool visible = ::IsWindowVisible(tip) != FALSE;
    if (visible && me.m_IPToolTip.m_rectLast.PtInRect(CPoint(position.x, position.y))) return;

    int area = -1;
    auto* property = impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, point, &area, FALSE);
    CString text;
    CRect cell;
    HFONT font = CurrentFont(me);
    if (property) {
        const auto& item = Of(property);
        cell = item.m_Rect;
        const HFONT bold = static_cast<HFONT>(me.m_fontBold.m_hObject);
        if (area == ClickName && item.m_bNameIsTruncated) {
            text = item.m_strName;
            if (me.m_bAlwaysShowUserTT && !property->GetNameTooltip().IsEmpty()) text.Empty();
            if (item.m_bGroup) cell.left += me.m_nRowHeight;
            if (item.IsTitle()) font = bold;
        } else if (area == ClickValue && item.m_bValueIsTruncated && !item.IsTitle()) {
            text = property->FormatProperty();
            if (me.m_bAlwaysShowUserTT && !property->GetValueTooltip().IsEmpty()) text.Empty();
            cell.left = me.Split() + 1;
            if (item.m_bIsModified && me.m_bMarkModifiedProperties) font = bold;
        }
    }
    // A hidden tooltip does not appear again for the text it already has.
    if (text.IsEmpty() || !visible) impl__Deactivate_CMFCPropertyGridToolTipCtrl__QEAAXXZ(ToolTipOf(pThis));
    if (text.IsEmpty()) return;
    RECT screen = NativeRect(cell);
    ::MapWindowPoints(pThis->m_hWnd, nullptr, reinterpret_cast<POINT*>(&screen), 2);
    ::SendMessageW(tip, WM_SETFONT, reinterpret_cast<WPARAM>(font), FALSE);
    impl__Track_CMFCPropertyGridToolTipCtrl__QEAAXVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        ToolTipOf(pThis), &screen, &text);
}

// Drawing

// Symbol: ?OnEraseBkgnd@CMFCPropertyGridCtrl@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCPropertyGridCtrl__IEAAHPEAVCDC___Z(CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    return TRUE;
}

// Symbol: ?OnPaint@CMFCPropertyGridCtrl@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCPropertyGridCtrl__IEAAXXZ(CMFCPropertyGridCtrl* pThis) {
    alignas(16) unsigned char storage[sizeof(CPaintDC)];
    impl___0CPaintDC__QEAA_PEAVCWnd___Z(storage, pThis);
    pThis->OnDraw(reinterpret_cast<CPaintDC*>(storage));
    impl___1CPaintDC__UEAA_XZ(storage);
}

// Symbol: ?OnPrintClient@CMFCPropertyGridCtrl@@IEAA_JPEAVCDC@@I@Z
extern "C" __int64 MS_ABI impl__OnPrintClient_CMFCPropertyGridCtrl__IEAA_JPEAVCDC__I_Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, unsigned int dwFlags) {
    if (dwFlags & PRF_CLIENT) pThis->OnDraw(pDC);
    return 0;
}

// Symbol: ?OnDraw@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    auto& me = Of(pThis);
    // CMemDC of afxcontrolbarutil.h: the target, whether a buffer is in use, and the buffer.
    struct Buffer {
        void* table;
        CDC* target;
        BOOL buffered;
        HANDLE paint;
        alignas(8) unsigned char memory[sizeof(CDC)];
        alignas(8) unsigned char rest[128];
    } buffer;
    impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(&buffer, pDC, pThis);
    CDC* target = buffer.buffered ? reinterpret_cast<CDC*>(buffer.memory) : pDC;
    const HDC dc = target->GetSafeHdc();

    me.m_clrGray = CMFCVisualManager::GetInstance()->GetPropertyGridGroupColor(pThis);
    const HFONT oldFont = impl__SetCurrFont_CMFCPropertyGridCtrl__IEAAPEAUHFONT____PEAVCDC___Z(pThis, target);
    ::SetTextColor(dc, me.m_clrText == CLR_INVALID ? Global().clrWindowText : me.m_clrText);
    ::SetBkMode(dc, TRANSPARENT);
    CRect client;
    ::GetClientRect(pThis->m_hWnd, client);
    pThis->OnFillBackground(target, client);
    pThis->OnDrawList(target);
    if (me.m_bDescriptionArea) {
        const CRect description(client.left + 1, me.m_rectList.bottom + 1, client.right - 1, client.bottom - 1);
        pThis->OnDrawDescription(target, description);
    }
    ::SelectObject(dc, oldFont);
    impl___1CMemDC__UEAA_XZ(&buffer);
}

// Symbol: ?OnDrawBorder@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(CMFCPropertyGridCtrl* pThis, CDC* pDC) {
}

// Symbol: ?OnFillBackground@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, CRect rect) {
    ::FillRect(pDC->GetSafeHdc(), rect, BackgroundBrush(Of(pThis)));
}

// Symbol: ?OnDrawList@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawList_CMFCPropertyGridCtrl__MEAAXPEAVCDC___Z(CMFCPropertyGridCtrl* pThis, CDC* pDC) {
    auto& me = Of(pThis);
    const HDC dc = pDC->GetSafeHdc();
    const HPEN pen = ::CreatePen(PS_SOLID, 1, 
        me.m_clrLine != CLR_INVALID ? me.m_clrLine : me.m_bVSDotNetLook ? me.m_clrGray : FaceColors(me).shadow);
    const HGDIOBJ oldPen = ::SelectObject(dc, pen);
    ::MoveToEx(dc, me.Split(), me.m_rectList.top - 1, nullptr);
    ::LineTo(dc, me.Split(), me.m_rectList.bottom);
    const auto& properties = me.m_bAlphabeticMode ? me.m_lstTerminalProps : me.m_lstProps;
    for (auto position = properties.GetHeadPosition(); position != nullptr;)
        if (!pThis->OnDrawProperty(pDC, properties.GetNext(position))) break;
    ::SelectObject(dc, oldPen);
    ::DeleteObject(pen);
}

// Draws the property and what it contains. Returns FALSE when nothing below it is visible.
// Symbol: ?OnDrawProperty@CMFCPropertyGridCtrl@@UEBAHPEAVCDC@@PEAVCMFCPropertyGridProperty@@@Z
extern "C" int MS_ABI impl__OnDrawProperty_CMFCPropertyGridCtrl__UEBAHPEAVCDC__PEAVCMFCPropertyGridProperty___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, CMFCPropertyGridProperty* pProp) {
    auto& me = Of(pThis);
    auto& item = Of(pProp);
    const HDC dc = pDC->GetSafeHdc();
    const bool title = item.IsTitle();
    const CRect row = item.m_Rect;
    const bool drawn = item.m_bIsVisible && !(me.m_bAlphabeticMode && title) && !row.IsRectEmpty();
    if (drawn && row.top > me.m_rectList.bottom) return FALSE;

    if (drawn && row.bottom >= me.m_rectList.top) {
        auto clip = [&](const CRect& rect) {
            const HRGN region = ::CreateRectRgn(rect.left, rect.top, rect.right, std::min(rect.bottom, me.m_rectList.bottom));
            ::SelectClipRgn(dc, region);
            ::DeleteObject(region);
        };
        if (me.m_bVSDotNetLook) {
            CRect gray = row;
            gray.left = me.m_rectList.left;
            if (!title) gray.right = row.left + (item.m_bGroup ? me.m_nRowHeight : 0);
            if (gray.right > gray.left)
                Fill(dc, gray, me.m_clrGroupBackground == CLR_INVALID ? me.m_clrGray : me.m_clrGroupBackground);
        }
        const COLORREF oldText = item.m_bEnabled ? CLR_INVALID : ::SetTextColor(dc, Global().clrGrayedText);

        // Rows without a value cover the line between the columns.
        const bool wide = title ? me.m_bGroupNameFullWidth != FALSE : !item.m_bGroup && !pProp->HasValueField();
        if (wide && !(title && me.m_bVSDotNetLook)) {
            CRect back = row;
            ++back.top;
            ::FillRect(dc, back, BackgroundBrush(me));
        }

        CRect name = row;
        if (!(title && me.m_bGroupNameFullWidth) && pProp->HasValueField()) name.right = me.Split();
        if (item.m_bGroup) {
            CRect box = row;
            box.right = box.left + me.m_nRowHeight;
            name.left = box.right;
            clip(box);
            pProp->OnDrawExpandBox(pDC, box);
        }
        clip(name);
        pProp->OnDrawName(pDC, name);

        CRect value = row;
        value.left = me.Split() + 1;
        clip(value);
        pProp->OnDrawValue(pDC, value);
        if (me.m_pSel == pProp && !item.m_rectButton.IsRectEmpty() && item.m_bEnabled && pProp->HasButton())
            pProp->OnDrawButton(pDC, item.m_rectButton);
        ::SelectClipRgn(dc, nullptr);

        ::MoveToEx(dc, me.m_rectList.left, row.bottom, nullptr);
        ::LineTo(dc, me.m_rectList.right, row.bottom);
        if (oldText != CLR_INVALID) ::SetTextColor(dc, oldText);
    }

    if (item.m_bExpanded || (me.m_bAlphabeticMode && title)) {
        for (auto position = item.m_lstSubItems.GetHeadPosition(); position != nullptr;)
            if (!pThis->OnDrawProperty(pDC, item.m_lstSubItems.GetNext(position))) return FALSE;
    }
    return TRUE;
}

// Symbol: ?OnDrawDescription@CMFCPropertyGridCtrl@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawDescription_CMFCPropertyGridCtrl__MEAAXPEAVCDC__VCRect___Z(
    CMFCPropertyGridCtrl* pThis, CDC* pDC, CRect rect) {
    auto& me = Of(pThis);
    const HDC dc = pDC->GetSafeHdc();
    if (me.m_clrDescriptionBackground == CLR_INVALID)
        ::FillRect(dc, rect, FaceColors(me).brush);
    else
        Fill(dc, rect, me.m_clrDescriptionBackground);
    rect.top += DescriptionGap;
    impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC, rect, FaceColors(me).shadow, FaceColors(me).shadow);
    if (me.m_clrDescriptionText != CLR_INVALID) ::SetTextColor(dc, me.m_clrDescriptionText);
    if (!me.m_pSel) return;
    rect.DeflateRect(4, 4);
    me.m_pSel->OnDrawDescription(pDC, rect);
    if (me.m_clrDescriptionText == CLR_INVALID) ::SetTextColor(dc, CLR_INVALID);
}

// Accessibility

// Symbol: ?NotifyAccessibility@CMFCPropertyGridCtrl@@MEAAXPEAVCMFCPropertyGridProperty@@@Z
extern "C" void MS_ABI impl__NotifyAccessibility_CMFCPropertyGridCtrl__MEAAXPEAVCMFCPropertyGridProperty___Z(
    CMFCPropertyGridCtrl* pThis, CMFCPropertyGridProperty* pProp) {
    if (!pProp) return;
    Of(pThis).m_pAccProp = pProp;
    if (!pThis->m_hWnd) return;
    POINT position{Of(pProp).m_Rect.left, Of(pProp).m_Rect.top};
    ::ClientToScreen(pThis->m_hWnd, &position);
    ::NotifyWinEvent(EVENT_OBJECT_FOCUS, pThis->m_hWnd, OBJID_CLIENT, static_cast<LONG>(MAKELONG(position.x, position.y)));
}

// Symbol: ?OnGetObject@CMFCPropertyGridCtrl@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnGetObject_CMFCPropertyGridCtrl__IEAA_J_K_J_Z(
    CMFCPropertyGridCtrl* pThis, unsigned __int64 wParam, __int64 lParam) {
    return impl__OnGetObject_CWnd__IEAA_J_K_J_Z(pThis, wParam, lParam);
}

// Symbol: ?get_accChildCount@CMFCPropertyGridCtrl@@UEAAJPEAJ@Z
extern "C" HRESULT MS_ABI impl__get_accChildCount_CMFCPropertyGridCtrl__UEAAJPEAJ_Z(
    CMFCPropertyGridCtrl* pThis, long* pCountChildren) {
    if (!pCountChildren) return E_INVALIDARG;
    *pCountChildren = 0;
    return S_OK;
}

// Symbol: ?get_accChild@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" HRESULT MS_ABI impl__get_accChild_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, IDispatch** ppdispChild) {
    if (!ppdispChild) return E_INVALIDARG;
    *ppdispChild = nullptr;
    return S_OK;
}

// Symbol: ?get_accName@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accName_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, BSTR* pszName) {
    if (!pszName) return E_INVALIDARG;
    *pszName = nullptr;
    const auto* property = Of(pThis).m_pAccProp;
    if (IsControl(varChild)) return CopyText(L"PropertyList", pszName);
    return property ? CopyText(Of(property).m_strName, pszName) : S_OK;
}

// Symbol: ?get_accValue@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accValue_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, BSTR* pszValue) {
    if (!pszValue) return E_INVALIDARG;
    *pszValue = nullptr;
    auto* property = Of(pThis).m_pAccProp;
    if (IsControl(varChild) || !property || Of(property).IsTitle()) return S_FALSE;
    return CopyText(property->FormatProperty(), pszValue);
}

// Symbol: ?get_accDescription@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accDescription_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, BSTR* pszDescription) {
    return pThis->get_accName(varChild, pszDescription);
}

// Symbol: ?get_accRole@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" HRESULT MS_ABI impl__get_accRole_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAU2__Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, VARIANT* pvarRole) {
    if (!pvarRole) return E_INVALIDARG;
    pvarRole->vt = VT_I4;
    pvarRole->lVal = IsControl(varChild) ? ROLE_SYSTEM_LIST : ROLE_SYSTEM_ROW;
    return S_OK;
}

// Symbol: ?get_accState@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" HRESULT MS_ABI impl__get_accState_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAU2__Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, VARIANT* pvarState) {
    if (!pvarState) return E_INVALIDARG;
    pvarState->vt = VT_I4;
    pvarState->lVal = 0;
    if (IsControl(varChild)) return S_OK;
    pvarState->lVal = STATE_SYSTEM_FOCUSABLE | STATE_SYSTEM_SELECTABLE;
    if (const auto* property = Of(pThis).m_pAccProp) {
        if (Of(pThis).m_pSel == property) pvarState->lVal |= STATE_SYSTEM_FOCUSED | STATE_SYSTEM_SELECTED;
        if (Of(property).m_bGroup || !Of(property).m_bEnabled) pvarState->lVal |= STATE_SYSTEM_READONLY;
    }
    return S_OK;
}

// Symbol: ?get_accFocus@CMFCPropertyGridCtrl@@UEAAJPEAUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__get_accFocus_CMFCPropertyGridCtrl__UEAAJPEAUtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, VARIANT* pvarChild) {
    if (!pvarChild) return E_INVALIDARG;
    return DISP_E_MEMBERNOTFOUND;
}

// Symbol: ?get_accSelection@CMFCPropertyGridCtrl@@UEAAJPEAUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__get_accSelection_CMFCPropertyGridCtrl__UEAAJPEAUtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, VARIANT* pvarChildren) {
    if (!pvarChildren) return E_INVALIDARG;
    return DISP_E_MEMBERNOTFOUND;
}

// Symbol: ?get_accDefaultAction@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accDefaultAction_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl* pThis, VARIANT varChild, BSTR* pszDefaultAction) {
    return DISP_E_MEMBERNOTFOUND;
}

// Symbol: ?get_accHelp@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accHelp_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl* pThis, VARIANT, BSTR* pszHelp) {
    return S_FALSE;
}

// Symbol: ?get_accHelpTopic@CMFCPropertyGridCtrl@@UEAAJPEAPEA_WUtagVARIANT@@PEAJ@Z
extern "C" HRESULT MS_ABI impl__get_accHelpTopic_CMFCPropertyGridCtrl__UEAAJPEAPEA_WUtagVARIANT__PEAJ_Z(
    CMFCPropertyGridCtrl* pThis, BSTR* pszHelpFile, VARIANT, long* pidTopic) {
    return S_FALSE;
}

// Symbol: ?get_accKeyboardShortcut@CMFCPropertyGridCtrl@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accKeyboardShortcut_CMFCPropertyGridCtrl__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCPropertyGridCtrl* pThis, VARIANT, BSTR* pszKeyboardShortcut) {
    return S_FALSE;
}

// Symbol: ?accSelect@CMFCPropertyGridCtrl@@UEAAJJUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__accSelect_CMFCPropertyGridCtrl__UEAAJJUtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, long, VARIANT varChild) {
    return E_INVALIDARG;
}

// Symbol: ?accHitTest@CMFCPropertyGridCtrl@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__accHitTest_CMFCPropertyGridCtrl__UEAAJJJPEAUtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, long xLeft, long yTop, VARIANT* pvarChild) {
    if (!pvarChild) return E_INVALIDARG;
    POINT position{xLeft, yTop};
    ::ScreenToClient(pThis->m_hWnd, &position);
    auto& found = Of(pThis).m_pAccProp;
    found = impl__HitTest_CMFCPropertyGridCtrl__QEBAPEAVCMFCPropertyGridProperty__VCPoint__PEAW4ClickArea_2_H_Z(pThis, CPoint(position.x, position.y), nullptr, FALSE);
    pvarChild->vt = VT_I4;
    pvarChild->lVal = found ? static_cast<LONG>(MAKELONG(xLeft, yTop)) : CHILDID_SELF;
    return S_OK;
}

// Symbol: ?accLocation@CMFCPropertyGridCtrl@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__accLocation_CMFCPropertyGridCtrl__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCPropertyGridCtrl* pThis, long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight, VARIANT varChild) {
    if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_INVALIDARG;
    RECT rect{};
    if (IsControl(varChild)) {
        ::GetWindowRect(pThis->m_hWnd, &rect);
    } else {
        const auto* property = Of(pThis).m_pAccProp;
        if (!property) return S_OK;
        rect = NativeRect(Of(property).m_Rect);
        ::MapWindowPoints(pThis->m_hWnd, nullptr, reinterpret_cast<POINT*>(&rect), 2);
    }
    *pxLeft = rect.left;
    *pyTop = rect.top;
    *pcxWidth = rect.right - rect.left;
    *pcyHeight = rect.bottom - rect.top;
    return S_OK;
}

// Messages arrive through the message map.
LRESULT CMFCPropertyGridCtrl::WindowProc(UINT message, WPARAM wParam, LPARAM lParam) {
    return CWnd::WindowProc(message, wParam, lParam);
}

BOOL CMFCPropertyGridCtrl::PreTranslateMessage(MSG* msg) {
    return impl__PreTranslateMessage_CMFCPropertyGridCtrl__UEAAHPEAUtagMSG___Z(this, msg);
}
