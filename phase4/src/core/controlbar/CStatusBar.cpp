// CStatusBar: a control bar with the status bar of the common controls.
//
// The bar keeps the panes itself. The control gets the positions of the panes
// and their texts when the bar updates it.

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/ClassicDockingSupport.h"

#include <cwchar>
#include <new>

extern "C" int MS_ABI impl__AllocElements_CControlBar__QEAAHHH_Z(CControlBar* pThis, int nCount, int nSize);
extern "C" int MS_ABI impl__AllocElements_CStatusBar__QEAAHHH_Z(CStatusBar* pThis, int nElements, int cbElement);
extern "C" void MS_ABI impl__EraseNonClient_CControlBar__QEAAXXZ(CControlBar* pThis);
extern "C" void MS_ABI impl__OnWindowPosChanging_CControlBar__QEAAXPEAUtagWINDOWPOS___Z(
    CControlBar* pThis, WINDOWPOS* pWndPos);

namespace {

constexpr UINT paneDisabled = 0x04000000;    // SBPS_DISABLED
constexpr UINT paneStretch = 0x08000000;     // SBPS_STRETCH

constexpr int paneBorder = 6;       // The space around the text in a pane.
constexpr int borderWidth = 2;
constexpr int unlimited = 32767;

struct Pane {
    UINT id = 0;
    int width = 0;
    UINT style = 0;
    BOOL pending = FALSE;    // The control does not have the text yet.
    CString text;
};

// What the control keeps between its edges and the panes.
struct Borders {
    int horizontal, vertical, between;
};

// Protected members of the base classes.
struct StatusBarAccess : CStatusBar {
    static LRESULT Control(const CStatusBar* bar, UINT message, WPARAM wParam, LPARAM lParam) {
        return (const_cast<CStatusBar*>(bar)->*&StatusBarAccess::DefWindowProcW)(message, wParam, lParam);
    }
};

// Sends a message to the common control, not to the message map of the bar.
LRESULT Control(const CStatusBar* bar, UINT message, WPARAM wParam = 0, LPARAM lParam = 0) {
    return StatusBarAccess::Control(bar, message, wParam, lParam);
}

Pane* Panes(const CStatusBar* bar) {
    return reinterpret_cast<Pane*>(bar->m_pData);
}

Pane* FindPane(const CStatusBar* bar, int index) {
    return index >= 0 && index < bar->m_nCount && bar->m_pData ? Panes(bar) + index : nullptr;
}

// The pane that shows messages. It has the text of the window.
int MessagePane(const CStatusBar* bar) {
    return bar->CommandToIndex(0);
}

Borders BordersOf(const CStatusBar* bar) {
    Borders borders{};
    Control(bar, SB_GETBORDERS, 0, reinterpret_cast<LPARAM>(&borders));
    return borders;
}

HFONT FontOf(const CStatusBar* bar) {
    return reinterpret_cast<HFONT>(const_cast<CStatusBar*>(bar)->SendMessageW(WM_GETFONT));
}

// A device context for measuring, with the font of the bar.
class FontDC {
public:
    explicit FontDC(HFONT font) : dc_(::GetDC(nullptr)), old_(font ? ::SelectObject(dc_, font) : nullptr) {}
    ~FontDC() {
        if (old_) ::SelectObject(dc_, old_);
        ::ReleaseDC(nullptr, dc_);
    }
    FontDC(const FontDC&) = delete;
    FontDC& operator=(const FontDC&) = delete;

    int WidthOf(const CString& text) const {
        SIZE size{};
        ::GetTextExtentPoint32W(dc_, text, text.GetLength(), &size);
        return size.cx;
    }
    TEXTMETRICW Metrics() const {
        TEXTMETRICW metrics{};
        ::GetTextMetricsW(dc_, &metrics);
        return metrics;
    }

private:
    HDC dc_;
    HGDIOBJ old_;
};

BOOL SendText(CStatusBar* bar, int index) {
    Pane& pane = Panes(bar)[index];
    pane.pending = FALSE;
    // The control may draw at once, which can change the panes. An owner-drawn
    // pane keeps the pointer for DrawItem.
    const CString text = pane.text;
    const bool empty = (pane.style & paneDisabled) != 0;
    return static_cast<BOOL>(Control(bar, SB_SETTEXTW, LOWORD(pane.style) | index,
        reinterpret_cast<LPARAM>(empty ? nullptr : static_cast<const wchar_t*>(text))));
}

// The space that the panes leave is for those that stretch.
void PlacePanes(CStatusBar* bar) {
    CRect rect;
    ::GetWindowRect(bar->m_hWnd, rect);
    rect = CRect(0, 0, rect.Width(), rect.Height());
    bar->CalcInsideRect(rect, TRUE);
    const Borders borders = BordersOf(bar);

    const int count = bar->m_nCount;
    int free = rect.Width() + borders.between;
    int stretching = 0;
    for (int i = 0; i < count; ++i) {
        free -= Panes(bar)[i].width + paneBorder + borders.between;
        if (Panes(bar)[i].style & paneStretch) ++stretching;
    }

    std::vector<int> edges(count);
    int right = borders.horizontal - borders.between;
    for (int i = 0; i < count; ++i) {
        const Pane& pane = Panes(bar)[i];
        right += borders.between + pane.width + paneBorder;
        if ((pane.style & paneStretch) && free > 0) {
            const int share = free / stretching--;
            right += share;
            free -= share;
        }
        edges[i] = right;
    }
    Control(bar, SB_SETPARTS, count, reinterpret_cast<LPARAM>(edges.data()));
}

void SendPendingTexts(CStatusBar* bar) {
    for (int i = 0; i < bar->m_nCount; ++i)
        if (Panes(bar)[i].pending) SendText(bar, i);
}

void UpdatePanes(CStatusBar* bar, BOOL places, BOOL texts) {
    if (places) PlacePanes(bar);
    if (texts) SendPendingTexts(bar);
}

// Shows the state of a command in the style of its pane.
class StatusCmdUI : public CCmdUI {
public:
    void Enable(BOOL enabled) override {
        m_bEnableChanged = TRUE;
        SetStyleBit(paneDisabled, !enabled);
    }
    void SetCheck(int check) override { SetStyleBit(SBT_POPOUT, check != 0); }
    void SetText(const wchar_t* text) override { Bar()->SetPaneText(m_nIndex, text); }

private:
    CStatusBar* Bar() const { return static_cast<CStatusBar*>(m_pOther); }
    void SetStyleBit(UINT bit, bool on) {
        const UINT style = Bar()->GetPaneStyle(m_nIndex) & ~bit;
        Bar()->SetPaneStyle(m_nIndex, on ? style | bit : style);
    }
};

} // namespace

// ---------------------------------------------------------------------------
// Construction

CStatusBar::CStatusBar() : m_nMinHeight(0) {
    m_cxLeftBorder = 0;
    m_cyTopBorder = borderWidth;
    m_cxRightBorder = 0;
    m_cyBottomBorder = 0;
}

CStatusBar::~CStatusBar() {
    impl__AllocElements_CStatusBar__QEAAHHH_Z(this, 0, 0);
}

// Symbol: ?AllocElements@CStatusBar@@QEAAHHH@Z
extern "C" int MS_ABI impl__AllocElements_CStatusBar__QEAAHHH_Z(CStatusBar* pThis, int nElements, int cbElement)
{
    if (nElements >= 0 && cbElement >= 0) {
        // A string without text needs no destructor if there is no memory for new panes.
        for (int i = 0; i < pThis->m_nCount; ++i) Panes(pThis)[i].text.Empty();
        if (cbElement) cbElement = std::max<int>(cbElement, sizeof(Pane));
    }
    if (!impl__AllocElements_CControlBar__QEAAHHH_Z(pThis, nElements, cbElement)) return FALSE;
    for (int i = 0; i < nElements; ++i) new (Panes(pThis) + i) Pane;
    return TRUE;
}

BOOL CStatusBar::Create(CWnd* parent, DWORD style, UINT id) {
    return CreateEx(parent, 0, style, id);
}

BOOL CStatusBar::CreateEx(CWnd* parent, DWORD controlStyle, DWORD style, UINT id) {
    if (!parent || !parent->m_hWnd || m_hWnd) return FALSE;
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_BAR_CLASSES};
    if (!::InitCommonControlsEx(&controls)) return FALSE;

    m_dwStyle = style & CBRS_ALL;
    DWORD windowStyle = (style & ~CBRS_ALL) | controlStyle |
        CCS_NORESIZE | CCS_NOPARENTALIGN | CCS_NOMOVEY | CCS_NODIVIDER;
    if (parent->GetStyle() & WS_THICKFRAME) windowStyle |= SBARS_SIZEGRIP;
    return CWnd::Create(STATUSCLASSNAMEW, nullptr, windowStyle, RECT{}, parent, id, nullptr);
}

// Symbol: ?CreateEx@CStatusBar@@UEAAHPEAVCWnd@@KKI@Z
extern "C" int MS_ABI impl__CreateEx_CStatusBar__UEAAHPEAVCWnd__KKI_Z(CStatusBar* pThis, CWnd* pParentWnd, unsigned long dwCtrlStyle, unsigned long dwStyle, unsigned int nID)
{
    return pThis->CStatusBar::CreateEx(pParentWnd, dwCtrlStyle, dwStyle, nID);
}

// Symbol: ?PreCreateWindow@CStatusBar@@UEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CStatusBar__UEAAHAEAUtagCREATESTRUCTW___Z(CStatusBar* pThis, CREATESTRUCTW* cs)
{
    // The control draws its own border at the top.
    if ((pThis->m_dwStyle & (CBRS_ALIGN_ANY | CBRS_BORDER_ANY)) == CBRS_BOTTOM)
        pThis->m_dwStyle &= ~(CBRS_BORDER_ANY | CBRS_BORDER_3D);
    return pThis->CControlBar::PreCreateWindow(*cs);
}

BOOL CStatusBar::SetIndicators(const UINT* ids, int count) {
    if (!impl__AllocElements_CStatusBar__QEAAHHH_Z(this, count, sizeof(Pane))) return FALSE;

    BOOL result = TRUE;
    if (ids) {
        const FontDC dc(FontOf(this));
        for (int i = 0; i < count; ++i) {
            Pane& pane = Panes(this)[i];
            pane.id = ids[i];
            if (pane.id) {
                if (!pane.text.LoadStringW(pane.id)) {
                    result = FALSE;
                    pane.pending = TRUE;
                    break;
                }
                pane.width = dc.WidthOf(pane.text);
            } else {
                pane.width = ::GetSystemMetrics(SM_CXSCREEN) / 4;
                if (i == 0) pane.style = paneStretch | SBT_NOBORDERS;    // For messages.
            }
            pane.pending = TRUE;
        }
    }
    UpdatePanes(this, TRUE, TRUE);
    return result;
}

// ---------------------------------------------------------------------------
// Panes

int CStatusBar::CommandToIndex(UINT id) const {
    for (int i = 0; i < m_nCount; ++i)
        if (Panes(this)[i].id == id) return i;
    return -1;
}

UINT CStatusBar::GetItemID(int index) const {
    const Pane* pane = FindPane(this, index);
    return pane ? pane->id : 0;
}

void CStatusBar::GetItemRect(int index, LPRECT rect) const {
    if (!Control(this, SB_GETRECT, index, reinterpret_cast<LPARAM>(rect))) ::SetRectEmpty(rect);
}

UINT CStatusBar::GetPaneStyle(int index) const {
    const Pane* pane = FindPane(this, index);
    return pane ? pane->style : 0;
}

void CStatusBar::SetPaneStyle(int index, UINT style) {
    Pane* pane = FindPane(this, index);
    if (!pane || pane->style == style) return;
    const bool moved = ((pane->style ^ style) & paneStretch) != 0;
    pane->style = style;
    if (moved) PlacePanes(this);
    SendText(this, index);
}

void CStatusBar::GetPaneInfo(int index, UINT& id, UINT& style, int& width) const {
    const Pane* pane = FindPane(this, index);
    id = pane ? pane->id : 0;
    style = pane ? pane->style : 0;
    width = pane ? pane->width : 0;
}

// Symbol: ?GetPaneInfo@CStatusBar@@QEBAXHAEAI0AEAH@Z
extern "C" void MS_ABI impl__GetPaneInfo_CStatusBar__QEBAXHAEAI0AEAH_Z(
    const CStatusBar* pThis, int nIndex, UINT* pnID, UINT* pnStyle, int* pcxWidth) {
    pThis->GetPaneInfo(nIndex, *pnID, *pnStyle, *pcxWidth);
}

BOOL CStatusBar::SetPaneInfo(int index, UINT id, UINT style, int width) {
    Pane* pane = FindPane(this, index);
    if (!pane) return FALSE;
    pane->id = id;
    bool moved = false;
    if (pane->style != style) {
        // The text gets another style only together with one that does not move the panes.
        moved = ((pane->style ^ style) & paneStretch) != 0;
        pane->style = style;
        if (!moved) SendText(this, index);
    }
    pane = FindPane(this, index);
    if (pane && pane->width != width) {
        pane->width = width;
        moved = true;
    }
    if (moved) PlacePanes(this);
    return TRUE;
}

BOOL CStatusBar::SetPaneText(int index, const wchar_t* text, BOOL update) {
    Pane* pane = FindPane(this, index);
    if (!pane) return FALSE;
    if (!text) text = L"";
    if (!pane->pending && pane->text == text) return TRUE;
    pane->text = text;
    if (!update) {
        pane->pending = TRUE;    // The next update shows it.
        return TRUE;
    }
    SendText(this, index);
    return TRUE;
}

CString CStatusBar::GetPaneText(int index) const {
    const Pane* pane = FindPane(this, index);
    return pane ? pane->text : CString();
}

void CStatusBar::GetPaneText(int index, CString& text) const {
    text = GetPaneText(index);
}

// Symbol: ?GetPaneText@CStatusBar@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" CString* MS_ABI impl__GetPaneText_CStatusBar__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const CStatusBar* pThis, CString* pRet, int nIndex) {
    return new (pRet) CString(pThis->GetPaneText(nIndex));
}

// Symbol: ?GetPaneText@CStatusBar@@QEBAXHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetPaneText_CStatusBar__QEBAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CStatusBar* pThis, int nIndex, CString* pStr) {
    pThis->GetPaneText(nIndex, *pStr);
}

// Symbol: ?UpdateAllPanes@CStatusBar@@IEAAXHH@Z
extern "C" void MS_ABI impl__UpdateAllPanes_CStatusBar__IEAAXHH_Z(CStatusBar* pThis, int bUpdateRects, int bUpdateText)
{
    UpdatePanes(pThis, bUpdateRects, bUpdateText);
}

// ---------------------------------------------------------------------------
// Layout

CSize CStatusBar::CalcFixedLayout(BOOL stretch, BOOL horizontal) {
    const TEXTMETRICW metrics = FontDC(FontOf(this)).Metrics();
    CRect rect(0, 0, 0, 0);
    CalcInsideRect(rect, horizontal);
    const int text = metrics.tmHeight - metrics.tmInternalLeading + 1;
    const int height = text + 2 * BordersOf(this).vertical - rect.Height();
    return CSize(unlimited, std::max(height, m_nMinHeight));
}

// Symbol: ?CalcFixedLayout@CStatusBar@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CStatusBar__UEAA_AVCSize__HH_Z(CStatusBar* pThis, CSize* pRet, int bStretch, int bHorz)
{
    return new (pRet) CSize(pThis->CStatusBar::CalcFixedLayout(bStretch, bHorz));
}

void CStatusBar::CalcInsideRect(CRect& rect, BOOL horizontal) const {
    CControlBar::CalcInsideRect(rect, horizontal);
    if (!m_hWnd || !(GetStyle() & SBARS_SIZEGRIP) || ::IsZoomed(::GetParent(m_hWnd))) return;
    // The control draws the size grip next to the last pane.
    rect.right -= BordersOf(this).horizontal + ::GetSystemMetrics(SM_CXVSCROLL) + 2 * ::GetSystemMetrics(SM_CXBORDER);
}

// Symbol: ?CalcInsideRect@CStatusBar@@UEBAXAEAVCRect@@H@Z
extern "C" void MS_ABI impl__CalcInsideRect_CStatusBar__UEBAXAEAVCRect__H_Z(const CStatusBar* pThis, CRect& rect, int bHorz)
{
    pThis->CStatusBar::CalcInsideRect(rect, bHorz);
}

void CStatusBar::OnBarStyleChange(DWORD oldStyle, DWORD newStyle) {
    if (m_hWnd && ((oldStyle ^ newStyle) & CBRS_BORDER_ANY))
        ::SetWindowPos(m_hWnd, nullptr, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
}

// Symbol: ?OnBarStyleChange@CStatusBar@@UEAAXKK@Z
extern "C" void MS_ABI impl__OnBarStyleChange_CStatusBar__UEAAXKK_Z(CStatusBar* pThis, unsigned long dwOldStyle, unsigned long dwNewStyle)
{
    pThis->CStatusBar::OnBarStyleChange(dwOldStyle, dwNewStyle);
}

// Symbol: ?OnNcCalcSize@CStatusBar@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CStatusBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(CStatusBar* pThis, int /*bCalcValidRects*/, NCCALCSIZE_PARAMS* lpncsp)
{
    CRect borders(0, 0, 0, 0);
    pThis->CControlBar::CalcInsideRect(borders, TRUE);
    RECT& client = lpncsp->rgrc[0];
    client.left += borders.left;
    client.top += borders.top - borderWidth;    // This border is a part of the control.
    client.right += borders.right;
    client.bottom += borders.bottom;
}

// Symbol: ?OnSize@CStatusBar@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CStatusBar__IEAAXIHH_Z(CStatusBar* pThis, unsigned int /*nType*/, int /*cx*/, int /*cy*/)
{
    pThis->Default();
    PlacePanes(pThis);
}

// Symbol: ?OnWindowPosChanging@CStatusBar@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CStatusBar__IEAAXPEAUtagWINDOWPOS___Z(CStatusBar* pThis, WINDOWPOS* lpWndPos)
{
    impl__OnWindowPosChanging_CControlBar__QEAAXPEAUtagWINDOWPOS___Z(pThis, lpWndPos);
}

// Symbol: ?OnSetMinHeight@CStatusBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnSetMinHeight_CStatusBar__IEAA_J_K_J_Z(CStatusBar* pThis, unsigned __int64 wParam, __int64 /*lParam*/)
{
    const LRESULT result = pThis->Default();
    pThis->m_nMinHeight = static_cast<int>(wParam);
    return result;
}

// ---------------------------------------------------------------------------
// Painting

// Symbol: ?OnNcPaint@CStatusBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CStatusBar__IEAAXXZ(CStatusBar* pThis)
{
    impl__EraseNonClient_CControlBar__QEAAXXZ(pThis);
}

// Symbol: ?OnPaint@CStatusBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CStatusBar__IEAAXXZ(CStatusBar* pThis)
{
    SendPendingTexts(pThis);
    pThis->Default();
}

// A program with owner-drawn panes overrides this function.
void CStatusBar::DrawItem(DRAWITEMSTRUCT*) {
}

// Symbol: ?DrawItem@CStatusBar@@UEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CStatusBar__UEAAXPEAUtagDRAWITEMSTRUCT___Z(CStatusBar* /*pThis*/, DRAWITEMSTRUCT* /*lpDrawItemStruct*/)
{
}

// Symbol: ?OnChildNotify@CStatusBar@@MEAAHI_K_JPEA_J@Z
extern "C" int MS_ABI impl__OnChildNotify_CStatusBar__MEAAHI_K_JPEA_J_Z(CStatusBar* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam, __int64* pResult)
{
    if (message != WM_DRAWITEM) return pThis->CWnd::OnChildNotify(message, wParam, lParam, pResult);
    pThis->DrawItem(reinterpret_cast<DRAWITEMSTRUCT*>(lParam));
    return TRUE;
}

BOOL CStatusBar::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* result) {
    return impl__OnChildNotify_CStatusBar__MEAAHI_K_JPEA_J_Z(this, message, wParam, lParam, result);
}

// ---------------------------------------------------------------------------
// Messages

// Symbol: ?OnSetText@CStatusBar@@IEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSetText_CStatusBar__IEAAHPEB_W_Z(CStatusBar* pThis, const wchar_t* lpszText)
{
    const int index = MessagePane(pThis);
    if (index < 0) return -1;
    return pThis->SetPaneText(index, lpszText) ? 0 : -1;
}

// Symbol: ?OnGetText@CStatusBar@@IEAAHHPEA_W@Z
extern "C" int MS_ABI impl__OnGetText_CStatusBar__IEAAHHPEA_W_Z(CStatusBar* pThis, int nMaxChars, wchar_t* lpszDest)
{
    if (nMaxChars <= 0 || !lpszDest) return 0;
    const CString text = pThis->GetPaneText(MessagePane(pThis));
    ::lstrcpynW(lpszDest, text, nMaxChars);
    return std::min(text.GetLength() + 1, nMaxChars);
}

// Symbol: ?OnGetTextLength@CStatusBar@@IEAAIXZ
extern "C" unsigned int MS_ABI impl__OnGetTextLength_CStatusBar__IEAAIXZ(CStatusBar* pThis)
{
    return pThis->GetPaneText(MessagePane(pThis)).GetLength();
}

// Symbol: ?OnNcHitTest@CStatusBar@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CStatusBar__IEAA_JVCPoint___Z(CStatusBar* pThis, long long /*point*/)
{
    // Only the size grip is not a part of the client area.
    return pThis->Default() == HTBOTTOMRIGHT ? HTBOTTOMRIGHT : HTCLIENT;
}

// ---------------------------------------------------------------------------
// Updating while the program is idle

void CStatusBar::OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler) {
    StatusCmdUI state;
    state.m_pOther = this;
    state.m_nIndexMax = m_nCount;
    for (state.m_nIndex = 0; state.m_nIndex < state.m_nIndexMax; ++state.m_nIndex) {
        state.m_nID = GetItemID(state.m_nIndex);
        // The bar itself is asked first.
        if (CWnd::OnCmdMsg(state.m_nID, CN_UPDATE_COMMAND_UI, &state, nullptr)) continue;
        state.DoUpdate(target, FALSE);
    }
    UpdateDialogControls(target, disableIfNoHandler);
}

// Symbol: ?OnUpdateCmdUI@CStatusBar@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CStatusBar__UEAAXPEAVCFrameWnd__H_Z(CStatusBar* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler)
{
    pThis->CStatusBar::OnUpdateCmdUI(pTarget, bDisableIfNoHndler);
}

// ---------------------------------------------------------------------------
// Functions that the class of Microsoft does not have

CSize CStatusBar::GetPaneSize(int index) const {
    CRect rect(0, 0, 0, 0);
    if (m_hWnd) GetItemRect(index, rect);
    return rect.Size();
}

CSize CStatusBar::GetBorders() const {
    if (!m_hWnd) return CSize(0, 0);
    const Borders borders = BordersOf(this);
    return CSize(borders.horizontal, borders.vertical);
}

void CStatusBar::SetToolTips(CToolTipCtrl*) {
}

CToolTipCtrl* CStatusBar::GetToolTips() const {
    return nullptr;
}

void CStatusBar::EnableDocking(DWORD dwDockStyle) {
    impl__EnableDocking_CControlBar__QEAAXK_Z(this, dwDockStyle);
}

BOOL CStatusBar::IsSimple() const {
    return m_hWnd ? static_cast<BOOL>(Control(this, SB_ISSIMPLE)) : FALSE;
}
