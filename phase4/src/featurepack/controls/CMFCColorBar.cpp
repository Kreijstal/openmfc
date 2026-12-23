// Color toolbar, embedded color grid and popup palette.
#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCColorButtonSupport.h"
#include "detail/MfccoreSupport.h"
#include <algorithm>
#include <cmath>
#include "detail/MessageMapEntries.h"
#include "detail/VirtualCall.h"

extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);
extern "C" void MS_ABI impl__UpdateColor_CMFCPropertyGridCtrl__UEAAXK_Z(CMFCPropertyGridCtrl*, COLORREF);
extern "C" void MS_ABI impl__UpdateColor_CMFCRibbonColorButton__QEAAXK_Z(CMFCRibbonColorButton*, COLORREF);

namespace colors = openmfc::detail::colors;

extern "C" BOOL MS_ABI impl__OnQueryNewPalette_CMFCColorBar__IEAAHXZ(CMFCColorBar* self);
extern "C" void MS_ABI impl__OnPaletteChanged_CMFCColorBar__IEAAXPEAVCWnd___Z(
    CMFCColorBar* self, CWnd* changed);
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCColorBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMFCColorBar* self, BOOL valid, NCCALCSIZE_PARAMS* params);
extern "C" void MS_ABI impl__OnNcPaint_CMFCColorBar__IEAAXXZ(CMFCColorBar* self);
OPENMFC_BEGIN_MESSAGE_MAP(CMFCColorBar, CMFCPopupMenuBar)
    ON_WM_PAINT()
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_LBUTTONDBLCLK()
    ON_WM_MOUSEMOVE()
    ON_MESSAGE(WM_MOUSELEAVE, &CMFCColorBar::OnMouseLeave)
    OPENMFC_EXPORTED_HANDLER(WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_b_v_v, impl__OnQueryNewPalette_CMFCColorBar__IEAAHXZ)
    OPENMFC_EXPORTED_HANDLER(WM_PALETTECHANGED, 0, 0, 0, AfxSig_v_W_v, impl__OnPaletteChanged_CMFCColorBar__IEAAXPEAVCWnd___Z)
    OPENMFC_EXPORTED_HANDLER(WM_NCCALCSIZE, 0, 0, 0, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CMFCColorBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z)
    OPENMFC_EXPORTED_HANDLER(WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, impl__OnNcPaint_CMFCColorBar__IEAAXXZ)
END_MESSAGE_MAP()

namespace {
int Rows(int count, int columns) {
    return count > 0 && columns > 0 ? 1 + (count - 1) / columns : 0;
}

bool HasDocuments(const CMFCColorBar& bar) {
    return !bar.m_strDocColors.IsEmpty() && !bar.m_lstDocColors.IsEmpty() &&
        (!bar.m_bIsTearOff || bar.m_bShowDocColorsWhenDocked);
}

CMFCColorPopupMenu* PopupFor(CMFCColorBar& bar) {
    if (!bar.GetSafeHwnd()) return nullptr;
    auto* parent = static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(bar.GetSafeHwnd())));
    return parent && parent->GetRuntimeClass() == &classCMFCColorPopupMenu ?
        static_cast<CMFCColorPopupMenu*>(parent) : nullptr;
}

bool Selectable(CMFCToolBarColorButton* cell) {
    return cell && !cell->m_preview && !cell->m_label;
}

class ColorCommandUI final : public CCmdUI {
public:
    explicit ColorCommandUI(CMFCColorBar& owner) : bar(owner) {}
    void Enable(BOOL enabled) override {
        m_bEnableChanged = TRUE;
        if (bar.m_bIsEnabled != enabled) {
            bar.m_bIsEnabled = enabled;
            colors::Invalidate(&bar);
        }
    }
private:
    CMFCColorBar& bar;
};
} // namespace

CMFCColorBar::CMFCColorBar() = default;

CMFCColorBar::CMFCColorBar(const Array& colors, COLORREF color, const wchar_t* automatic, const wchar_t* other,
                           const wchar_t* docs, const List& documentColors, int columns, int rows, int vertical,
                           COLORREF automaticColor, UINT command, CMFCColorButton* owner)
    : m_nNumColumns(columns), m_nNumRowsHorz(rows), m_nNumColumnsVert(vertical),
      m_bIsTearOff(FALSE), m_bShowDocColorsWhenDocked(TRUE), m_nCommandID(command),
      m_ColorSelected(color), m_ColorAutomatic(automaticColor),
      m_strAutoColor(automatic ? automatic : L""), m_strOtherColor(other ? other : L""),
      m_strDocColors(docs ? docs : L""), m_pParentBtn(owner) {
    m_colors.Copy(colors);
    colors::CopyList(documentColors, m_lstDocColors);
}

CMFCColorBar::CMFCColorBar(const CMFCColorBar& source, UINT id)
    : CMFCColorBar(source.m_colors, source.m_ColorSelected, source.m_strAutoColor.GetString(),
                   source.m_strOtherColor.GetString(), source.m_strDocColors.GetString(),
                   source.m_lstDocColors, source.m_nNumColumns, source.m_nNumRowsHorz,
                   source.m_nNumColumnsVert, source.m_ColorAutomatic, id, nullptr) {
    m_bIsTearOff = TRUE;
    m_bShowDocColorsWhenDocked = source.m_bShowDocColorsWhenDocked;
    m_bStdColorDlg = source.m_bStdColorDlg;
    m_BoxSize = source.m_BoxSize;
    m_nRowHeight = source.m_nRowHeight;
    m_nVertMargin = source.m_nVertMargin;
    m_nHorzMargin = source.m_nHorzMargin;
}

CMFCColorBar::~CMFCColorBar() {
    if (m_hWnd) ::DestroyWindow(m_hWnd);
}

BOOL CMFCColorBar::Create(CWnd* parent, DWORD style, UINT id, CPalette* palette, int columns, int rows, int vertical) {
    if (!parent || !parent->GetSafeHwnd() || m_hWnd) return FALSE;
    if (m_colors.IsEmpty()) {
        m_nNumColumns = columns;
        m_nNumRowsHorz = rows;
        m_nNumColumnsVert = vertical;
        colors::LoadColors(palette, m_colors);
    }
    if (!m_nCommandID) m_nCommandID = id;
    if (!m_BoxSize.cx) m_BoxSize = CSize(17, 17);
    m_nRowHeight = 3 * m_BoxSize.cy / 2;
    const auto size = CMFCColorBar::CalcSize(FALSE);
    if (!CWnd::CreateEx(0, L"STATIC", L"", WS_CHILD | (style & 0xffff0000u), 0, 0, size.cx, size.cy,
                        parent->GetSafeHwnd(), reinterpret_cast<HMENU>(UINT_PTR(id)))) return FALSE;
    Rebuild();
    return TRUE;
}

BOOL CMFCColorBar::CreateControl(CWnd* parent, const CRect& rect, UINT id, int columns, CPalette* palette) {
    if (!parent || !parent->GetSafeHwnd() || m_hWnd || rect.IsRectEmpty()) return FALSE;
    m_bLargeIconsAreEnbaled = FALSE;
    m_nCommandID = id;
    if (palette || m_colors.IsEmpty()) colors::LoadColors(palette, m_colors);
    m_nNumColumns = columns;
    if (columns <= 0) {
        const double ratio = static_cast<double>(rect.Width()) / rect.Height();
        m_nNumColumns = (std::max)(1, static_cast<int>(std::sqrt(ratio * m_colors.GetSize())));
    }
    if (!CWnd::CreateEx(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP | SS_NOTIFY,
                        rect.left, rect.top, rect.Width(), rect.Height(), parent->GetSafeHwnd(),
                        reinterpret_cast<HMENU>(UINT_PTR(id)))) return FALSE;
    Rebuild();
    ContextToSize(TRUE, TRUE);
    return TRUE;
}

CSize CMFCColorBar::GetColorGridSize(BOOL vertical) const {
    const int count = static_cast<int>(m_colors.GetCount());
    int columns = m_nNumColumns;
    if (m_bIsTearOff) {
        if (!vertical && m_nNumRowsHorz > 0)
            return CSize(Rows(count, m_nNumRowsHorz), m_nNumRowsHorz);
        if (vertical && m_nNumColumnsVert > 0) columns = m_nNumColumnsVert;
    }
    if (columns <= 0) columns = static_cast<int>(std::sqrt(static_cast<double>(count))) + 1;
    return CSize(columns, Rows(count, columns));
}

int CMFCColorBar::GetExtraHeight(int columns) const {
    int height = !m_strAutoColor.IsEmpty() ? m_nRowHeight : !m_strOtherColor.IsEmpty() ? m_nVertMargin : 0;
    if (!m_strOtherColor.IsEmpty()) height += m_nRowHeight;
    if (HasDocuments(*this))
        height += Rows(static_cast<int>(m_lstDocColors.GetCount()), (std::max)(columns, 1)) * m_BoxSize.cy +
            4 + m_nVertMargin + m_nRowHeight;
    return height;
}

CSize CMFCColorBar::CalcSize(BOOL vertical) {
    const auto grid = GetColorGridSize(vertical);
    return CSize(grid.cx * m_BoxSize.cx + 2 * m_nHorzMargin,
                 grid.cy * m_BoxSize.cy + 2 * m_nVertMargin + GetExtraHeight(grid.cx));
}

void CMFCColorBar::ContextToSize(BOOL square, BOOL center) {
    CRect rect;
    if (!m_hWnd || !::GetClientRect(m_hWnd, rect)) return;
    auto grid = GetColorGridSize(TRUE);
    if (!grid.cx || !grid.cy) return;
    int width = (rect.Width() - 2 * m_nHorzMargin) / grid.cx;
    // Labels and document rows share the cell height, so size them together.
    int first = 0, last = (std::max)(0, rect.Height());
    while (first < last) {
        int candidate = (first + last + 1) / 2;
        m_BoxSize.cy = candidate;
        m_nRowHeight = 3 * candidate / 2;
        if (CMFCColorBar::CalcSize(TRUE).cy <= rect.Height()) first = candidate;
        else last = candidate - 1;
    }
    m_BoxSize.cx = (std::max)(1, width - 1);
    m_BoxSize.cy = (std::max)(1, first - 2);
    if (square) m_BoxSize.cx = m_BoxSize.cy = (std::min)(m_BoxSize.cx, m_BoxSize.cy);
    m_nRowHeight = 3 * m_BoxSize.cy / 2;
    const auto used = CMFCColorBar::CalcSize(TRUE);
    m_nHorzOffset = center ? (rect.Width() - used.cx) / 2 : 0;
    m_nVertOffset = center ? (rect.Height() - used.cy) / 2 : 0;
    CMFCColorBar::AdjustLocations();
}

CMFCToolBarColorButton* CMFCColorBar::Cell(int index) const {
    auto* item = GetButton(index);
    return item && item->GetRuntimeClass() == &classCMFCToolBarColorButton ? static_cast<CMFCToolBarColorButton*>(item) : nullptr;
}

void CMFCColorBar::Rebuild() {
    if (!m_hWnd) return;
    auto& state = g_toolBarStates[this];
    m_Buttons.RemoveAll();
    ClearToolBarButtons(state);
    m_iButtonCapture = m_iHighlighted = m_iSelected = -1;
    auto insert = [&](CMFCToolBarButton* item) {
        item->m_pWndParent = this;
        state.buttons.push_back(item);
        state.ownedButtons.insert(item);
        m_Buttons.AddTail(item);
    };
    auto separator = [&] {
        auto* item = new CMFCToolBarButton();
        item->m_nStyle = TBSTYLE_SEP;
        insert(item);
    };
    auto cell = [&](COLORREF color, const wchar_t* text = nullptr) {
        auto* item = new CMFCToolBarColorButton();
        item->m_color = color;
        item->m_bar = this;
        item->m_nID = m_nCommandID;
        if (text) item->m_strText = text;
        insert(item);
        return item;
    };
    if (!m_strAutoColor.IsEmpty()) cell(m_ColorAutomatic, m_strAutoColor.GetString())->m_automatic = TRUE;
    for (INT_PTR i = 0; i < m_colors.GetCount(); ++i) cell(m_colors[i]);
    if (HasDocuments(*this)) {
        separator();
        auto* header = cell(CLR_INVALID, m_strDocColors.GetString());
        header->m_document = header->m_label = TRUE;
        for (auto pos = m_lstDocColors.GetHeadPosition(); pos.pNode; )
            cell(m_lstDocColors.GetNext(pos))->m_document = TRUE;
    }
    if (!m_strOtherColor.IsEmpty()) {
        separator();
        cell(CLR_INVALID, m_strOtherColor.GetString())->m_other = TRUE;
        cell(m_ColorSelected)->m_preview = TRUE;
    }
    colors::CreatePalette(m_colors, m_Palette);
    SetColor(m_ColorSelected);
    CMFCColorBar::AdjustLocations();
}

void CMFCColorBar::AdjustLocations() {
    const auto grid = GetColorGridSize(TRUE);
    const int left = m_nHorzOffset + m_nHorzMargin;
    const int right = left + grid.cx * m_BoxSize.cx;
    int x = left, y = m_nVertOffset + m_nVertMargin;
    for (int i = 0; i < GetCount(); ++i) {
        auto* item = GetButton(i);
        auto* cell = Cell(i);
        if (!item) continue;
        if (!cell) {
            if (x != left) y += m_BoxSize.cy;
            x = left;
            y += m_nVertMargin;
            item->m_rect = CRect(left, y, right, y + 2);
            y += 4;
        } else if (cell->m_preview) {
            item->m_rect.SetRectEmpty();
        } else if (cell->m_automatic || cell->m_label || cell->m_other) {
            const int height = (std::max)(0, m_nRowHeight - 2);
            item->m_rect = CRect(left, y, right, y + height);
            if (cell->m_other) item->m_rect.DeflateRect(2, 2);
            y += height;
        } else {
            item->m_rect = CRect(x, y, x + m_BoxSize.cx, y + m_BoxSize.cy);
            x += m_BoxSize.cx;
            if (x >= right) {
                x = left;
                y += m_BoxSize.cy;
            }
        }
    }
    colors::Invalidate(this);
}

void CMFCColorBar::SetColor(COLORREF color) {
    m_ColorSelected = color;
    for (int i = 0; i < GetCount(); ++i) {
        if (auto* cell = Cell(i)) {
            if (cell->m_preview) cell->m_color = color;
            cell->m_selected = Selectable(cell) && !cell->m_other &&
                (cell->m_automatic ? color == CLR_INVALID : color == cell->m_color);
        }
    }
    colors::Invalidate(this);
}

void CMFCColorBar::SetDocumentColors(const wchar_t* label, const List& documents, BOOL show) {
    m_strDocColors = label ? label : L"";
    m_bShowDocColorsWhenDocked = show;
    colors::CopyList(documents, m_lstDocColors);
    Rebuild();
}

void CMFCColorBar::EnableAutomaticButton(const wchar_t* label, COLORREF color, BOOL enable) {
    m_ColorAutomatic = color;
    m_strAutoColor = enable && label ? label : L"";
    Rebuild();
}

void CMFCColorBar::EnableOtherButton(const wchar_t* label, BOOL alternate, BOOL enable) {
    m_bStdColorDlg = !alternate;
    m_strOtherColor = enable && label ? label : L"";
    Rebuild();
}

COLORREF CMFCColorBar::GetHighlightedColor() const {
    auto* cell = Cell(m_iHighlighted);
    return cell ? cell->m_color : CLR_INVALID;
}

int CMFCColorBar::Hit(const CPoint& point) const {
    for (int i = 0; i < GetCount(); ++i) {
        auto* cell = Cell(i);
        if (Selectable(cell) && ::PtInRect(cell->m_rect, point)) return i;
    }
    return -1;
}

void CMFCColorBar::OnChangeHot(int index) {
    if (index == m_iHighlighted) return;
    m_iHighlighted = index;
    colors::Invalidate(this);
    if (auto* cell = Cell(index)) {
        if (const auto* name = colors::NameOf(cell->m_color)) {
            if (HWND parent = ::GetParent(m_hWnd))
                ::SendMessageW(parent, 0x362, 0, reinterpret_cast<LPARAM>(name));
        } else ShowCommandMessageString(cell->m_nID);
    }
}

void CMFCColorBar::OnLButtonDown(UINT, CPoint point) {
    if (!m_bIsEnabled || !m_hWnd) return;
    m_iButtonCapture = Hit(point);
    OnChangeHot(m_iButtonCapture);
    if (m_iButtonCapture >= 0) {
        ::SetFocus(m_hWnd);
        ::SetCapture(m_hWnd);
    }
}

void CMFCColorBar::OnLButtonUp(UINT, CPoint point) {
    const int index = Hit(point);
    const int captured = m_iButtonCapture;
    m_iButtonCapture = -1;
    if (m_hWnd && ::GetCapture() == m_hWnd) ::ReleaseCapture();
    if (index >= 0 && index == captured) OnSendCommand(Cell(index));
}

void CMFCColorBar::OnLButtonDblClk(UINT flags, CPoint point) { OnLButtonDown(flags, point); }
void CMFCColorBar::OnMouseMove(UINT, CPoint point) {
    if (!m_hWnd || !m_bIsEnabled) return;
    TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, m_hWnd, 0};
    ::TrackMouseEvent(&track);
    OnChangeHot(Hit(point));
}
LRESULT CMFCColorBar::OnMouseLeave(WPARAM, LPARAM) {
    OnChangeHot(-1);
    return 0;
}

BOOL CMFCColorBar::OnKey(UINT key) {
    if (!m_bIsEnabled || !GetCount()) return FALSE;
    int delta = 1, index = m_iHighlighted;
    switch (key) {
    case VK_RETURN: case VK_SPACE: return OnSendCommand(Cell(index));
    case VK_ESCAPE:
        if (auto* popup = PopupFor(*this)) { popup->Close(); return TRUE; }
        return FALSE;
    case VK_HOME: index = -1; break;
    case VK_END: index = 0; delta = -1; break;
    case VK_TAB: delta = ::GetKeyState(VK_SHIFT) < 0 ? -1 : 1; break;
    case VK_UP: delta = -GetColorGridSize(TRUE).cx; break;
    case VK_DOWN: delta = GetColorGridSize(TRUE).cx; break;
    case VK_LEFT: delta = -1; break;
    case VK_RIGHT: break;
    default: return FALSE;
    }
    const int count = GetCount();
    if (index < 0) index = delta < 0 ? 0 : -1;
    for (int i = 0; i < count; ++i) {
        index = (index + (delta % count) + count) % count;
        if (Selectable(Cell(index))) {
            OnChangeHot(index);
            return TRUE;
        }
        delta = delta < 0 ? -1 : 1;
    }
    return FALSE;
}

BOOL CMFCColorBar::PreTranslateMessage(MSG* message) {
    if (message && message->message == WM_KEYDOWN && OnKey(static_cast<UINT>(message->wParam))) return TRUE;
    return CWnd::PreTranslateMessage(message);
}

BOOL CMFCColorBar::OpenColorDialog(COLORREF initial, COLORREF& selected) {
    return colors::Choose(m_hWnd, initial, selected, m_bStdColorDlg);
}

BOOL CMFCColorBar::OnSendCommand(const CMFCToolBarButton* item) {
    if (!item || !m_bIsEnabled) return FALSE;
    for (int i = 0; i < GetCount(); ++i) {
        auto* cell = Cell(i);
        if (cell != item || !Selectable(cell)) continue;
        COLORREF color = cell->m_automatic ? CLR_INVALID : cell->m_color;
        if (cell->m_other && !OpenColorDialog(m_ColorSelected, color)) return FALSE;
        SetColor(color);
        auto* parent = m_pParentBtn;
        auto* grid = m_pWndPropList;
        auto* ribbon = m_pParentRibbonBtn;
        UINT command = m_nCommandID;
        auto* popup = PopupFor(*this);
        HWND source = m_hWnd;
        HWND owner = source ? ::GetParent(source) : nullptr;
        if (popup) {
            auto state = g_popupMenuStates.find(popup);
            if (state != g_popupMenuStates.end()) {
                owner = state->second.commandWindow;
                source = nullptr;
                auto* item = state->second.parentButton;
                if (item && item->IsKindOf(&classCMFCColorMenuButton))
                    static_cast<CMFCColorMenuButton*>(item)->SetColor(color, TRUE);
            }
            // Closing the popup destroys its embedded color bar.
            popup->Close();
        }
        if (parent) parent->UpdateColor(color);
        else if (grid) openmfc::detail::Virtual<93>(impl__UpdateColor_CMFCPropertyGridCtrl__UEAAXK_Z)(grid, color);
        else if (ribbon) impl__UpdateColor_CMFCRibbonColorButton__QEAAXK_Z(ribbon, color);
        else if (owner && command && command != UINT(-1)) {
            colors::SetCommandColor(command, color);
            ::SendMessageW(owner, WM_COMMAND, MAKEWPARAM(command, BN_CLICKED), reinterpret_cast<LPARAM>(source));
        }
        return TRUE;
    }
    return FALSE;
}

void CMFCColorBar::ShowCommandMessageString(UINT) {
    HWND owner = m_hWnd ? ::GetParent(m_hWnd) : nullptr;
    if (owner) ::SendMessageW(owner, 0x362, m_nCommandID == UINT(-1) ? 0xe001 : m_nCommandID, 0);
}

void CMFCColorBar::OnUpdateCmdUI(CFrameWnd* frame, BOOL disable) {
    if (!frame || !m_nCommandID || m_nCommandID == UINT(-1)) return;
    ColorCommandUI state(*this);
    state.m_nID = m_nCommandID;
    state.m_pOther = this;
    state.DoUpdate(frame, disable);
}

int CMFCColorBar::OnCreate(CREATESTRUCTW*) {
    if (!m_BoxSize.cx) m_BoxSize = CSize(17, 17);
    m_nRowHeight = 3 * m_BoxSize.cy / 2;
    Rebuild();
    return 0;
}

void CMFCColorBar::OnDestroy() {
    if (m_hWnd && ::GetCapture() == m_hWnd) ::ReleaseCapture();
    m_iButtonCapture = m_iHighlighted = -1;
    m_Buttons.RemoveAll();
    ClearToolBarState(this);
    Default();
}

void CMFCColorBar::OnNcCalcSize(BOOL, NCCALCSIZE_PARAMS* params) {
    if (!params || !m_bIsTearOff) return;
    if (m_hWnd && (::GetWindowLongPtrW(m_hWnd, GWL_STYLE) & WS_BORDER))
        ::InflateRect(&params->rgrc[0], -::GetSystemMetrics(SM_CXBORDER), -::GetSystemMetrics(SM_CYBORDER));
}

void CMFCColorBar::OnNcPaint() {
    if (!m_hWnd || !m_bIsTearOff) return;
    if (HDC dc = ::GetWindowDC(m_hWnd)) {
        CRect bounds;
        ::GetWindowRect(m_hWnd, bounds);
        bounds.OffsetRect(-bounds.left, -bounds.top);
        ::FrameRect(dc, bounds, ::GetSysColorBrush(COLOR_BTNSHADOW));
        ::ReleaseDC(m_hWnd, dc);
    }
}

CPalette* CMFCColorBar::SelectPalette(CDC* dc) {
    if (!dc || !m_Palette.GetSafeHandle()) return nullptr;
    auto old = ::SelectPalette(dc->GetSafeHdc(), static_cast<HPALETTE>(m_Palette.GetSafeHandle()), FALSE);
    ::RealizePalette(dc->GetSafeHdc());
    return static_cast<CPalette*>(CGdiObject::FromHandle(old));
}

BOOL CMFCColorBar::OnQueryNewPalette() {
    if (!m_hWnd || !m_Palette.GetSafeHandle()) return FALSE;
    auto dc = ::GetDC(m_hWnd);
    if (!dc) return FALSE;
    auto old = ::SelectPalette(dc, static_cast<HPALETTE>(m_Palette.GetSafeHandle()), FALSE);
    UINT changed = ::RealizePalette(dc);
    if (old) ::SelectPalette(dc, old, TRUE);
    ::ReleaseDC(m_hWnd, dc);
    if (changed) colors::Invalidate(this);
    return changed && changed != GDI_ERROR;
}
void CMFCColorBar::OnPaletteChanged(CWnd* changed) {
    if (changed != this) OnQueryNewPalette();
}

void CMFCColorBar::DoPaint(CDC* dc) {
    if (!dc || !dc->GetSafeHdc()) return;
    HDC hdc = dc->GetSafeHdc();
    int saved = ::SaveDC(hdc);
    SelectPalette(dc);
    CRect rect;
    if (m_hWnd) ::GetClientRect(m_hWnd, rect);
    else rect = CRect(CPoint(), CMFCColorBar::CalcSize(FALSE));
    ::FillRect(hdc, rect, ::GetSysColorBrush(COLOR_BTNFACE));
    ::SelectObject(hdc, ::GetStockObject(DEFAULT_GUI_FONT));
    for (int i = 0; i < GetCount(); ++i) {
        if (auto* cell = Cell(i)) {
            if (m_bIsEnabled) cell->m_nStyle &= ~0x40000u;
            else cell->m_nStyle |= 0x40000u;
            cell->OnDraw(dc, cell->m_rect, nullptr, TRUE, FALSE, m_iHighlighted == i, TRUE, TRUE);
        } else if (auto* item = GetButton(i)) {
            ::DrawEdge(hdc, item->m_rect, EDGE_ETCHED, BF_TOP);
        }
    }
    ::RestoreDC(hdc, saved);
}

void CMFCColorBar::OnPaint() {
    PAINTSTRUCT paint{};
    if (HDC dc = ::BeginPaint(m_hWnd, &paint)) {
        DoPaint(impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(dc));
        ::EndPaint(m_hWnd, &paint);
    }
}

void CMFCColorBar::Serialize(CArchive& archive) {
    CMFCToolBar::Serialize(archive);
    m_colors.Serialize(archive);
    if (archive.IsStoring()) {
        archive << m_nNumColumns << m_nNumRowsHorz << m_nNumColumnsVert << m_ColorSelected
                << m_ColorAutomatic << m_strAutoColor << m_strOtherColor << m_strDocColors
                << m_bStdColorDlg << m_nCommandID;
    } else {
        archive >> m_nNumColumns >> m_nNumRowsHorz >> m_nNumColumnsVert >> m_ColorSelected
                >> m_ColorAutomatic >> m_strAutoColor >> m_strOtherColor >> m_strDocColors
                >> m_bStdColorDlg >> m_nCommandID;
        Rebuild();
    }
}

// SDK export adapters
// Symbol: ??0CMFCColorBar@@QEAA@XZ
extern "C" CMFCColorBar* MS_ABI impl___0CMFCColorBar__QEAA_XZ(CMFCColorBar* self) {
    return new (self) CMFCColorBar();
}
// Symbol: ??1CMFCColorBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCColorBar__UEAA_XZ(CMFCColorBar* self) {
    self->CMFCColorBar::~CMFCColorBar();
}
// Symbol: ?CreateObject@CMFCColorBar@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCColorBar__SAPEAVCObject__XZ() {
    return new CMFCColorBar();
}
// Symbol: ??0CMFCColorBar@@IEAA@AEAV0@I@Z
extern "C" CMFCColorBar* MS_ABI impl___0CMFCColorBar__IEAA_AEAV0_I_Z(
    CMFCColorBar* self, CMFCColorBar* source, UINT id) {
    return new (self) CMFCColorBar(*source, id);
}
// Symbol: ??0CMFCColorBar@@IEAA@AEBV?$CArray@KK@@KPEB_W11AEAV?$CList@KK@@HHHKIPEAVCMFCColorButton@@@Z
extern "C" CMFCColorBar* MS_ABI impl___0CMFCColorBar__IEAA_AEBV__CArray_KK__KPEB_W11AEAV__CList_KK__HHHKIPEAVCMFCColorButton___Z(
    CMFCColorBar* self, const CMFCColorBar::Array& colors, COLORREF color, const wchar_t* automatic,
    const wchar_t* other, const wchar_t* docs, const CMFCColorBar::List& documentColors,
    int columns, int rows, int vertical, COLORREF automaticColor, UINT command, CMFCColorButton* owner) {
    return new (self) CMFCColorBar(colors, color, automatic, other, docs, documentColors,
                                  columns, rows, vertical, automaticColor, command, owner);
}
// Symbol: ??0CMFCColorBar@@IEAA@AEBV?$CArray@KK@@KPEB_W11AEAV?$CList@KK@@HKIPEAVCMFCRibbonColorButton@@@Z
extern "C" CMFCColorBar* MS_ABI impl___0CMFCColorBar__IEAA_AEBV__CArray_KK__KPEB_W11AEAV__CList_KK__HKIPEAVCMFCRibbonColorButton___Z(
    CMFCColorBar* self, const CMFCColorBar::Array& colors, COLORREF color, const wchar_t* automatic,
    const wchar_t* other, const wchar_t* docs, const CMFCColorBar::List& documentColors,
    int columns, COLORREF automaticColor, UINT command, CMFCRibbonColorButton* owner) {
    new (self) CMFCColorBar(colors, color, automatic, other, docs, documentColors,
                            columns, 0, 0, automaticColor, command, nullptr);
    self->m_pParentRibbonBtn = owner;
    return self;
}
// Symbol: ?Create@CMFCColorBar@@UEAAHPEAVCWnd@@KIPEAVCPalette@@HHH@Z
extern "C" BOOL MS_ABI impl__Create_CMFCColorBar__UEAAHPEAVCWnd__KIPEAVCPalette__HHH_Z(
    CMFCColorBar* self, CWnd* parent, DWORD style, UINT id, CPalette* palette, int columns, int rows, int vertical) {
    return self->CMFCColorBar::Create(parent, style, id, palette, columns, rows, vertical);
}
// Symbol: ?CreateControl@CMFCColorBar@@UEAAHPEAVCWnd@@AEBVCRect@@IHPEAVCPalette@@@Z
extern "C" BOOL MS_ABI impl__CreateControl_CMFCColorBar__UEAAHPEAVCWnd__AEBVCRect__IHPEAVCPalette___Z(
    CMFCColorBar* self, CWnd* parent, const CRect& rect, UINT id, int columns, CPalette* palette) {
    return self->CMFCColorBar::CreateControl(parent, rect, id, columns, palette);
}
// Symbol: ?CreatePalette@CMFCColorBar@@KAHAEBV?$CArray@KK@@AEAVCPalette@@@Z
extern "C" BOOL MS_ABI impl__CreatePalette_CMFCColorBar__KAHAEBV__CArray_KK__AEAVCPalette___Z(
    const CMFCColorBar::Array& array, CPalette& palette) {
    return colors::CreatePalette(array, palette);
}
// Symbol: ?InitColors@CMFCColorBar@@KAHPEAVCPalette@@AEAV?$CArray@KK@@@Z
extern "C" int MS_ABI impl__InitColors_CMFCColorBar__KAHPEAVCPalette__AEAV__CArray_KK___Z(
    CPalette* palette, CMFCColorBar::Array& array) {
    return colors::LoadColors(palette, array);
}
// Symbol: ?AdjustLocations@CMFCColorBar@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustLocations_CMFCColorBar__MEAAXXZ(CMFCColorBar* self) {
    self->CMFCColorBar::AdjustLocations();
}
// Symbol: ?OnDestroy@CMFCColorBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCColorBar__IEAAXXZ(CMFCColorBar* self) {
    self->CMFCColorBar::OnDestroy();
}
// Symbol: ?OnNcPaint@CMFCColorBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMFCColorBar__IEAAXXZ(CMFCColorBar* self) {
    self->CMFCColorBar::OnNcPaint();
}
// Symbol: ?Rebuild@CMFCColorBar@@MEAAXXZ
extern "C" void MS_ABI impl__Rebuild_CMFCColorBar__MEAAXXZ(CMFCColorBar* self) {
    self->CMFCColorBar::Rebuild();
}
// Symbol: ?CalcSize@CMFCColorBar@@MEAA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__CalcSize_CMFCColorBar__MEAA_AVCSize__H_Z(
    CMFCColorBar* self, CSize* out, BOOL vertical) {
    if (out) *out = self->CMFCColorBar::CalcSize(vertical);
    return out;
}
// Symbol: ?GetColorGridSize@CMFCColorBar@@IEBA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__GetColorGridSize_CMFCColorBar__IEBA_AVCSize__H_Z(
    CMFCColorBar* self, CSize* out, BOOL vertical) {
    if (out) *out = self->CMFCColorBar::GetColorGridSize(vertical);
    return out;
}
// Symbol: ?ContextToSize@CMFCColorBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__ContextToSize_CMFCColorBar__QEAAXHH_Z(
    CMFCColorBar* self, BOOL square, BOOL center) {
    self->CMFCColorBar::ContextToSize(square, center);
}
// Symbol: ?GetExtraHeight@CMFCColorBar@@IEBAHH@Z
extern "C" int MS_ABI impl__GetExtraHeight_CMFCColorBar__IEBAHH_Z(CMFCColorBar* self, int columns) {
    return self->CMFCColorBar::GetExtraHeight(columns);
}
// Symbol: ?EnableAutomaticButton@CMFCColorBar@@QEAAXPEB_WKH@Z
extern "C" void MS_ABI impl__EnableAutomaticButton_CMFCColorBar__QEAAXPEB_WKH_Z(
    CMFCColorBar* self, const wchar_t* label, COLORREF color, BOOL enable) {
    self->CMFCColorBar::EnableAutomaticButton(label, color, enable);
}
// Symbol: ?EnableOtherButton@CMFCColorBar@@QEAAXPEB_WHH@Z
extern "C" void MS_ABI impl__EnableOtherButton_CMFCColorBar__QEAAXPEB_WHH_Z(
    CMFCColorBar* self, const wchar_t* label, BOOL alternate, BOOL enable) {
    self->CMFCColorBar::EnableOtherButton(label, alternate, enable);
}
// Symbol: ?DoPaint@CMFCColorBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DoPaint_CMFCColorBar__MEAAXPEAVCDC___Z(CMFCColorBar* self, CDC* dc) {
    self->CMFCColorBar::DoPaint(dc);
}
// Symbol: ?GetHighlightedColor@CMFCColorBar@@QEBAKXZ
extern "C" COLORREF MS_ABI impl__GetHighlightedColor_CMFCColorBar__QEBAKXZ(CMFCColorBar* self) {
    return self->CMFCColorBar::GetHighlightedColor();
}
// Symbol: ?OnChangeHot@CMFCColorBar@@MEAAXH@Z
extern "C" void MS_ABI impl__OnChangeHot_CMFCColorBar__MEAAXH_Z(CMFCColorBar* self, int index) {
    self->CMFCColorBar::OnChangeHot(index);
}
// Symbol: ?SetColor@CMFCColorBar@@QEAAXK@Z
extern "C" void MS_ABI impl__SetColor_CMFCColorBar__QEAAXK_Z(CMFCColorBar* self, COLORREF color) {
    self->CMFCColorBar::SetColor(color);
}
// Symbol: ?SetVertMargin@CMFCColorBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetVertMargin_CMFCColorBar__QEAAXH_Z(CMFCColorBar* self, int margin) {
    self->m_nVertMargin = margin;
    self->CMFCColorBar::AdjustLocations();
}
// Symbol: ?SetHorzMargin@CMFCColorBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetHorzMargin_CMFCColorBar__QEAAXH_Z(CMFCColorBar* self, int margin) {
    self->m_nHorzMargin = margin;
    self->CMFCColorBar::AdjustLocations();
}
// Symbol: ?SetDocumentColors@CMFCColorBar@@QEAAXPEB_WAEAV?$CList@KK@@H@Z
extern "C" void MS_ABI impl__SetDocumentColors_CMFCColorBar__QEAAXPEB_WAEAV__CList_KK__H_Z(
    CMFCColorBar* self, const wchar_t* label, const CMFCColorBar::List& colors, BOOL show) {
    self->CMFCColorBar::SetDocumentColors(label, colors, show);
}
// Symbol: ?OnCreate@CMFCColorBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCColorBar__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCColorBar* self, CREATESTRUCTW* create) {
    return self->CMFCColorBar::OnCreate(create);
}
// Symbol: ?OnKey@CMFCColorBar@@MEAAHI@Z
extern "C" BOOL MS_ABI impl__OnKey_CMFCColorBar__MEAAHI_Z(CMFCColorBar* self, UINT key) {
    return self->CMFCColorBar::OnKey(key);
}
// Symbol: ?OnLButtonDblClk@CMFCColorBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCColorBar__IEAAXIVCPoint___Z(
    CMFCColorBar* self, UINT flags, CPoint point) {
    self->CMFCColorBar::OnLButtonDblClk(flags, point);
}
// Symbol: ?OnLButtonDown@CMFCColorBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCColorBar__IEAAXIVCPoint___Z(
    CMFCColorBar* self, UINT flags, CPoint point) {
    self->CMFCColorBar::OnLButtonDown(flags, point);
}
// Symbol: ?OnLButtonUp@CMFCColorBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCColorBar__IEAAXIVCPoint___Z(
    CMFCColorBar* self, UINT flags, CPoint point) {
    self->CMFCColorBar::OnLButtonUp(flags, point);
}
// Symbol: ?OnMouseMove@CMFCColorBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCColorBar__IEAAXIVCPoint___Z(
    CMFCColorBar* self, UINT flags, CPoint point) {
    self->CMFCColorBar::OnMouseMove(flags, point);
}
// Symbol: ?OnMouseLeave@CMFCColorBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCColorBar__IEAAXXZ(CMFCColorBar* self) {
    self->OnMouseLeave(0, 0);
}
// Symbol: ?OnNcCalcSize@CMFCColorBar@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCColorBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMFCColorBar* self, BOOL valid, NCCALCSIZE_PARAMS* params) {
    self->CMFCColorBar::OnNcCalcSize(valid, params);
}
// Symbol: ?OnPaletteChanged@CMFCColorBar@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnPaletteChanged_CMFCColorBar__IEAAXPEAVCWnd___Z(
    CMFCColorBar* self, CWnd* changed) {
    self->CMFCColorBar::OnPaletteChanged(changed);
}
// Symbol: ?OnQueryNewPalette@CMFCColorBar@@IEAAHXZ
extern "C" BOOL MS_ABI impl__OnQueryNewPalette_CMFCColorBar__IEAAHXZ(CMFCColorBar* self) {
    return self->CMFCColorBar::OnQueryNewPalette();
}
// Symbol: ?OnSendCommand@CMFCColorBar@@MEAAHPEBVCMFCToolBarButton@@@Z
extern "C" BOOL MS_ABI impl__OnSendCommand_CMFCColorBar__MEAAHPEBVCMFCToolBarButton___Z(
    CMFCColorBar* self, const CMFCToolBarButton* item) {
    return self->CMFCColorBar::OnSendCommand(item);
}
// Symbol: ?OnUpdateCmdUI@CMFCColorBar@@MEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCColorBar__MEAAXPEAVCFrameWnd__H_Z(
    CMFCColorBar* self, CFrameWnd* frame, BOOL disable) {
    self->CMFCColorBar::OnUpdateCmdUI(frame, disable);
}
// Symbol: ?OpenColorDialog@CMFCColorBar@@MEAAHKAEAK@Z
extern "C" BOOL MS_ABI impl__OpenColorDialog_CMFCColorBar__MEAAHKAEAK_Z(
    CMFCColorBar* self, COLORREF initial, COLORREF& selected) {
    return self->CMFCColorBar::OpenColorDialog(initial, selected);
}
// Symbol: ?PreTranslateMessage@CMFCColorBar@@MEAAHPEAUtagMSG@@@Z
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CMFCColorBar__MEAAHPEAUtagMSG___Z(
    CMFCColorBar* self, MSG* message) {
    return self->CMFCColorBar::PreTranslateMessage(message);
}
// Symbol: ?SelectPalette@CMFCColorBar@@IEAAPEAVCPalette@@PEAVCDC@@@Z
extern "C" CPalette* MS_ABI impl__SelectPalette_CMFCColorBar__IEAAPEAVCPalette__PEAVCDC___Z(
    CMFCColorBar* self, CDC* dc) {
    return self->CMFCColorBar::SelectPalette(dc);
}
// Symbol: ?Serialize@CMFCColorBar@@MEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCColorBar__MEAAXAEAVCArchive___Z(
    CMFCColorBar* self, CArchive& archive) {
    self->CMFCColorBar::Serialize(archive);
}
// Symbol: ?ShowCommandMessageString@CMFCColorBar@@MEAAXI@Z
extern "C" void MS_ABI impl__ShowCommandMessageString_CMFCColorBar__MEAAXI_Z(CMFCColorBar* self, UINT id) {
    self->CMFCColorBar::ShowCommandMessageString(id);
}
