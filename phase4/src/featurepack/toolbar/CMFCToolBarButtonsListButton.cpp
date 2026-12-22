// The owner-drawn image list used by toolbar customization pages.
#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCToolBarButtonCustomizeSupport.h"
#include <openmfc/afxole.h>
#include <algorithm>
#include "detail/MessageMapEntries.h"

extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);
extern "C" LRESULT MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
extern "C" BOOL MS_ABI impl__SendChildNotifyLastMsg_CWnd__QEAAHPEA_J_Z(CWnd*, LRESULT*);

OPENMFC_BEGIN_MESSAGE_MAP(CMFCToolBarButtonsListButton, CWnd)
    ON_WM_SIZE()
    ON_WM_ENABLE()
    OPENMFC_MAP_ENTRY(WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, &CMFCToolBarButtonsListButton::OnSysColorChange)
    ON_WM_ERASEBKGND()
    ON_WM_GETDLGCODE()
    ON_WM_VSCROLL()
    ON_WM_LBUTTONDOWN()
    ON_WM_CTLCOLOR()
    ON_WM_KEYDOWN()
END_MESSAGE_MAP()

void CMFCToolBarButtonsListButton::SetImages(CMFCToolBarImages* images) {
    if (!images) return;
    m_pImages = images;
    const auto size = images->GetImageSize();
    m_sizeButton = CSize(size.cx + 6, size.cy + 7);
    RemoveButtons();
}

void CMFCToolBarButtonsListButton::AddButton(CMFCToolBarButton* button) {
    if (!button || !m_pImages) return;
    m_Buttons.AddTail(button);
    button->OnChangeParentWnd(this);
    RebuildLocations();
}

void CMFCToolBarButtonsListButton::RemoveButtons() {
    SelectButton(nullptr);
    while (!m_Buttons.IsEmpty()) {
        auto* button = static_cast<CMFCToolBarButton*>(m_Buttons.RemoveHead());
        button->OnChangeParentWnd(nullptr);
    }
    m_iScrollOffset = m_iScrollTotal = m_iScrollPage = 0;
    if (m_wndScrollBar.m_hWnd) {
        ::EnableWindow(m_wndScrollBar.m_hWnd, FALSE);
        ::SetScrollRange(m_wndScrollBar.m_hWnd, SB_CTL, 0, 0, TRUE);
    }
}

CMFCToolBarButton* CMFCToolBarButtonsListButton::HitTest(POINT point) const {
    point.y += m_iScrollOffset;
    for (auto pos = m_Buttons.GetHeadPosition(); pos != nullptr;) {
        auto* button = static_cast<CMFCToolBarButton*>(m_Buttons.GetNext(pos));
        if (::PtInRect(button->m_rect, point)) return button;
    }
    return nullptr;
}

void CMFCToolBarButtonsListButton::RedrawSelection() {
    if (!m_pSelButton || !m_hWnd) return;
    CRect rect = m_pSelButton->m_rect;
    rect.OffsetRect(0, -m_iScrollOffset);
    rect.InflateRect(2, 2);
    ::RedrawWindow(m_hWnd, rect, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

void CMFCToolBarButtonsListButton::SelectButton(CMFCToolBarButton* button) {
    CMFCToolBarButton* old = m_pSelButton;
    if (old == button) {
        RedrawSelection();
        return;
    }
    m_pSelButton = button;
    if (!m_hWnd) return;
    CRect client;
    ::GetClientRect(m_hWnd, client);
    for (auto* item : {old, button}) {
        if (!item) continue;
        CRect rect = item->m_rect;
        rect.OffsetRect(0, -m_iScrollOffset);
        if (item == button && !rect.IsRectEmpty() &&
            (rect.top >= client.bottom || rect.bottom <= client.top)) {
            m_iScrollOffset = std::clamp<int>(rect.bottom - client.bottom - m_iScrollOffset, 0, m_iScrollTotal);
            if (m_wndScrollBar.m_hWnd)
                ::SetScrollPos(m_wndScrollBar.m_hWnd, SB_CTL, m_iScrollOffset, TRUE);
            ::InvalidateRect(m_hWnd, nullptr, TRUE);
            break;
        }
        rect.InflateRect(2, 2);
        ::InvalidateRect(m_hWnd, rect, TRUE);
    }
    ::UpdateWindow(m_hWnd);
    if (HWND parent = ::GetParent(m_hWnd))
        ::SendMessageW(parent, WM_COMMAND, MAKEWPARAM(::GetDlgCtrlID(m_hWnd), BN_CLICKED),
                       reinterpret_cast<LPARAM>(m_hWnd));
}

BOOL CMFCToolBarButtonsListButton::SelectButton(int image) {
    if (image < 0) {
        SelectButton(nullptr);
        return TRUE;
    }
    for (auto pos = m_Buttons.GetHeadPosition(); pos != nullptr;) {
        auto* button = static_cast<CMFCToolBarButton*>(m_Buttons.GetNext(pos));
        if (button->GetImage() == image) {
            SelectButton(button);
            return TRUE;
        }
    }
    return FALSE;
}

void CMFCToolBarButtonsListButton::RebuildLocations() {
    if (!m_hWnd || m_Buttons.IsEmpty()) return;
    CRect client;
    ::GetClientRect(m_hWnd, client);
    CRect bounds = client;
    bounds.right -= ::GetSystemMetrics(SM_CXVSCROLL) + 1;
    bounds.DeflateRect(4, 5);
    int x = bounds.left, y = bounds.top - m_iScrollOffset;
    CClientDC dc(this);
    for (auto pos = m_Buttons.GetHeadPosition(); pos != nullptr;) {
        auto* button = static_cast<CMFCToolBarButton*>(m_Buttons.GetNext(pos));
        SIZE size = button->OnCalculateSize(&dc, m_sizeButton, TRUE);
        if (x + size.cx > bounds.right) {
            if (x == bounds.left) size.cx = bounds.Width();
            else {
                x = bounds.left;
                y += size.cy + 5;
            }
        }
        button->m_rect.SetRect(x, y, x + size.cx, y + m_sizeButton.cy);
        x += size.cx + 4;
    }
    const int row = m_sizeButton.cy + 5;
    const int page = row > 0 ? bounds.Height() / row : 0;
    const int overflow = row > 0 ? (y + m_sizeButton.cy) / row - page : 0;
    if (overflow > 0) {
        client.DeflateRect(1, 1);
        client.left = client.right - ::GetSystemMetrics(SM_CXVSCROLL) - 1;
        if (!m_wndScrollBar.m_hWnd)
            m_wndScrollBar.Create(WS_VISIBLE | WS_CHILD | SBS_VERT, *static_cast<RECT*>(client), this, 1);
        else
            ::MoveWindow(m_wndScrollBar.m_hWnd, client.left, client.top, client.Width(), client.Height(), TRUE);
        m_iScrollTotal = overflow * row;
        m_iScrollPage = page;
        ::EnableWindow(m_wndScrollBar.m_hWnd, TRUE);
        ::SetScrollRange(m_wndScrollBar.m_hWnd, SB_CTL, 0, m_iScrollTotal, TRUE);
    }
    m_bInited = TRUE;
}

CScrollBar* CMFCToolBarButtonsListButton::GetScrollBarCtrl(int bar) const {
    return bar != SB_HORZ && m_wndScrollBar.m_hWnd ? const_cast<CScrollBar*>(&m_wndScrollBar) : nullptr;
}

BOOL CMFCToolBarButtonsListButton::OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) {
    if (message != WM_DRAWITEM) return CButton::OnChildNotify(message, wp, lp, result);
    DrawItem(reinterpret_cast<DRAWITEMSTRUCT*>(lp));
    if (result) *result = TRUE;
    return TRUE;
}

void CMFCToolBarButtonsListButton::DrawItem(DRAWITEMSTRUCT* item) {
    if (!item || !item->hDC) return;
    if (!m_bInited) RebuildLocations();
    CDC* dc = impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(item->hDC);
    CRect bounds(item->rcItem);
    const BOOL enabled = ::IsWindowEnabled(m_hWnd);
    ::FillRect(item->hDC, bounds, ::GetSysColorBrush(enabled ? COLOR_WINDOW : COLOR_BTNFACE));
    if (m_pImages) {
        const auto transparent = m_pImages->SetTransparentColor(::GetSysColor(COLOR_BTNFACE));
        tagAFXDrawState state{};
        if (m_pImages->PrepareDrawImage(state)) {
            for (auto pos = m_Buttons.GetHeadPosition(); pos != nullptr;) {
                auto* button = static_cast<CMFCToolBarButton*>(m_Buttons.GetNext(pos));
                CRect rect = button->m_rect;
                rect.OffsetRect(0, -m_iScrollOffset);
                if (rect.top >= bounds.bottom) break;
                if (rect.bottom <= bounds.top) continue;
                UINT style = button->m_nStyle;
                BOOL locked = button->m_bLocked;
                if (!enabled) button->m_nStyle |= 0x40000; // TBBS_DISABLED
                button->m_bLocked = TRUE;
                button->OnDraw(dc, rect, m_pImages, TRUE, FALSE, enabled && button == m_pSelButton, TRUE, TRUE);
                button->m_nStyle = style;
                button->m_bLocked = locked;
            }
            m_pImages->EndDrawImage(state);
        }
        m_pImages->SetTransparentColor(transparent);
    }
    if (auto* manager = CMFCVisualManager::GetInstance()) {
        bounds.InflateRect(1, 1);
        manager->OnDrawComboBorder(dc, bounds, !enabled, FALSE, TRUE, nullptr);
    }
}

void CMFCToolBarButtonsListButton::OnSize(UINT, int, int) {
    impl__Default_CWnd__IEAA_JXZ(this);
    RebuildLocations();
}

void CMFCToolBarButtonsListButton::OnEnable(BOOL) {
    impl__Default_CWnd__IEAA_JXZ(this);
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

void CMFCToolBarButtonsListButton::OnSysColorChange() {
    if (!m_pImages) return;
    m_pImages->OnSysColorChange();
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_UPDATENOW);
}

BOOL CMFCToolBarButtonsListButton::OnEraseBkgnd(CDC* dc) {
    CRect client;
    ::GetClientRect(m_hWnd, client);
    ::FillRect(dc->GetSafeHdc(), client, ::GetSysColorBrush(::IsWindowEnabled(m_hWnd) ? COLOR_WINDOW : COLOR_BTNFACE));
    return TRUE;
}

void CMFCToolBarButtonsListButton::OnVScroll(UINT code, UINT position, CScrollBar*) {
    const int row = m_sizeButton.cy + 5;
    if (row <= 0) return;
    int offset = m_iScrollOffset;
    switch (code) {
        case SB_LINEUP: offset -= row; break;
        case SB_LINEDOWN: offset += row; break;
        case SB_PAGEUP: offset -= row * m_iScrollPage; break;
        case SB_PAGEDOWN: offset += row * m_iScrollPage; break;
        case SB_THUMBPOSITION: offset = (position + row / 2) / row * row; break;
        case SB_TOP: offset = 0; break;
        case SB_BOTTOM: offset = m_iScrollTotal; break;
        default: return;
    }
    offset = std::clamp(offset, 0, m_iScrollTotal);
    if (offset == m_iScrollOffset) return;
    m_iScrollOffset = offset;
    if (m_wndScrollBar.m_hWnd) ::SetScrollPos(m_wndScrollBar.m_hWnd, SB_CTL, offset, TRUE);
    CRect client;
    ::GetClientRect(m_hWnd, client);
    client.right -= ::GetSystemMetrics(SM_CXVSCROLL) + 2;
    client.DeflateRect(1, 1);
    ::InvalidateRect(m_hWnd, client, TRUE);
}

void CMFCToolBarButtonsListButton::OnLButtonDown(UINT, CPoint point) {
    ::SetFocus(m_hWnd);
    auto* button = HitTest(point);
    if (!button) return;
    SelectButton(button);
    if (m_bEnableDragFromList) {
        COleDataSource source;
        button->m_bDragFromCollection = TRUE;
        if (button->PrepareDrag(source)) {
            button->m_bDragFromCollection = TRUE;
            source.DoDragDrop(DROPEFFECT_COPY | DROPEFFECT_MOVE | DROPEFFECT_LINK);
        }
    }
}

HBRUSH CMFCToolBarButtonsListButton::OnCtlColor(CDC* dc, CWnd* window, UINT type) {
    if (window) {
        for (auto pos = m_Buttons.GetHeadPosition(); pos != nullptr;) {
            auto* button = static_cast<CMFCToolBarButton*>(m_Buttons.GetNext(pos));
            if (button->GetHwnd() == window->m_hWnd)
                if (HBRUSH brush = button->OnCtlColor(dc, type)) return brush;
        }
        LRESULT result = 0;
        if (impl__SendChildNotifyLastMsg_CWnd__QEAAHPEA_J_Z(window, &result)) return reinterpret_cast<HBRUSH>(result);
    }
    return reinterpret_cast<HBRUSH>(impl__Default_CWnd__IEAA_JXZ(this));
}

void CMFCToolBarButtonsListButton::OnKeyDown(UINT key, UINT, UINT) {
    if (key == VK_END) return; // The native handler leaves an existing list's selection unchanged.
    if (key != VK_LEFT && key != VK_RIGHT && key != VK_UP && key != VK_DOWN && key != VK_HOME) {
        impl__Default_CWnd__IEAA_JXZ(this);
        return;
    }
    auto pos = m_Buttons.GetHeadPosition();
    if (m_pSelButton && key != VK_HOME) {
        pos = m_Buttons.Find(m_pSelButton);
        if (pos == nullptr) return;
        if (key == VK_RIGHT || key == VK_DOWN) m_Buttons.GetNext(pos);
        else m_Buttons.GetPrev(pos);
    }
    if (pos != nullptr) SelectButton(static_cast<CMFCToolBarButton*>(m_Buttons.GetAt(pos)));
}

// SDK export adapters
// Symbol: ??0CMFCToolBarButtonsListButton@@QEAA@XZ
extern "C" CMFCToolBarButtonsListButton* MS_ABI impl___0CMFCToolBarButtonsListButton__QEAA_XZ(CMFCToolBarButtonsListButton* self) {
    return new (self) CMFCToolBarButtonsListButton();
}
// Symbol: ??1CMFCToolBarButtonsListButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarButtonsListButton__UEAA_XZ(CMFCToolBarButtonsListButton* self) {
    self->CMFCToolBarButtonsListButton::~CMFCToolBarButtonsListButton();
}
// Symbol: ?SetImages@CMFCToolBarButtonsListButton@@QEAAXPEAVCMFCToolBarImages@@@Z
extern "C" void MS_ABI impl__SetImages_CMFCToolBarButtonsListButton__QEAAXPEAVCMFCToolBarImages___Z(
    CMFCToolBarButtonsListButton* self, CMFCToolBarImages* images) {
    self->CMFCToolBarButtonsListButton::SetImages(images);
}
// Symbol: ?AddButton@CMFCToolBarButtonsListButton@@QEAAXPEAVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__AddButton_CMFCToolBarButtonsListButton__QEAAXPEAVCMFCToolBarButton___Z(
    CMFCToolBarButtonsListButton* self, CMFCToolBarButton* button) {
    self->CMFCToolBarButtonsListButton::AddButton(button);
}
// Symbol: ?RemoveButtons@CMFCToolBarButtonsListButton@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveButtons_CMFCToolBarButtonsListButton__QEAAXXZ(
    CMFCToolBarButtonsListButton* self) {
    self->CMFCToolBarButtonsListButton::RemoveButtons();
}
// Symbol: ?HitTest@CMFCToolBarButtonsListButton@@IEBAPEAVCMFCToolBarButton@@UtagPOINT@@@Z
extern "C" CMFCToolBarButton* MS_ABI impl__HitTest_CMFCToolBarButtonsListButton__IEBAPEAVCMFCToolBarButton__UtagPOINT___Z(
    const CMFCToolBarButtonsListButton* self, POINT point) {
    return self->CMFCToolBarButtonsListButton::HitTest(point);
}
// Symbol: ?RedrawSelection@CMFCToolBarButtonsListButton@@IEAAXXZ
extern "C" void MS_ABI impl__RedrawSelection_CMFCToolBarButtonsListButton__IEAAXXZ(
    CMFCToolBarButtonsListButton* self) {
    self->CMFCToolBarButtonsListButton::RedrawSelection();
}
// Symbol: ?SelectButton@CMFCToolBarButtonsListButton@@IEAAXPEAVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__SelectButton_CMFCToolBarButtonsListButton__IEAAXPEAVCMFCToolBarButton___Z(
    CMFCToolBarButtonsListButton* self, CMFCToolBarButton* button) {
    self->CMFCToolBarButtonsListButton::SelectButton(button);
}
// Symbol: ?SelectButton@CMFCToolBarButtonsListButton@@QEAAHH@Z
extern "C" BOOL MS_ABI impl__SelectButton_CMFCToolBarButtonsListButton__QEAAHH_Z(
    CMFCToolBarButtonsListButton* self, int image) {
    return self->CMFCToolBarButtonsListButton::SelectButton(image);
}
// Symbol: ?RebuildLocations@CMFCToolBarButtonsListButton@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildLocations_CMFCToolBarButtonsListButton__IEAAXXZ(
    CMFCToolBarButtonsListButton* self) {
    self->CMFCToolBarButtonsListButton::RebuildLocations();
}
// Symbol: ?GetScrollBarCtrl@CMFCToolBarButtonsListButton@@UEBAPEAVCScrollBar@@H@Z
extern "C" CScrollBar* MS_ABI impl__GetScrollBarCtrl_CMFCToolBarButtonsListButton__UEBAPEAVCScrollBar__H_Z(
    const CMFCToolBarButtonsListButton* self, int bar) {
    return self->CMFCToolBarButtonsListButton::GetScrollBarCtrl(bar);
}
// Symbol: ?DrawItem@CMFCToolBarButtonsListButton@@UEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CMFCToolBarButtonsListButton__UEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CMFCToolBarButtonsListButton* self, DRAWITEMSTRUCT* item) {
    self->CMFCToolBarButtonsListButton::DrawItem(item);
}
// Symbol: ?OnSize@CMFCToolBarButtonsListButton@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCToolBarButtonsListButton__IEAAXIHH_Z(
    CMFCToolBarButtonsListButton* self, UINT type, int cx, int cy) {
    self->CMFCToolBarButtonsListButton::OnSize(type, cx, cy);
}
// Symbol: ?OnEnable@CMFCToolBarButtonsListButton@@IEAAXH@Z
extern "C" void MS_ABI impl__OnEnable_CMFCToolBarButtonsListButton__IEAAXH_Z(
    CMFCToolBarButtonsListButton* self, BOOL enable) {
    self->CMFCToolBarButtonsListButton::OnEnable(enable);
}
// Symbol: ?OnSysColorChange@CMFCToolBarButtonsListButton@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCToolBarButtonsListButton__IEAAXXZ(
    CMFCToolBarButtonsListButton* self) {
    self->CMFCToolBarButtonsListButton::OnSysColorChange();
}
// Symbol: ?OnEraseBkgnd@CMFCToolBarButtonsListButton@@IEAAHPEAVCDC@@@Z
extern "C" BOOL MS_ABI impl__OnEraseBkgnd_CMFCToolBarButtonsListButton__IEAAHPEAVCDC___Z(
    CMFCToolBarButtonsListButton* self, CDC* dc) {
    return self->CMFCToolBarButtonsListButton::OnEraseBkgnd(dc);
}
// Symbol: ?OnGetDlgCode@CMFCToolBarButtonsListButton@@IEAAIXZ
extern "C" UINT MS_ABI impl__OnGetDlgCode_CMFCToolBarButtonsListButton__IEAAIXZ(
    CMFCToolBarButtonsListButton* self) {
    return self->CMFCToolBarButtonsListButton::OnGetDlgCode();
}
// Symbol: ?OnVScroll@CMFCToolBarButtonsListButton@@IEAAXIIPEAVCScrollBar@@@Z
extern "C" void MS_ABI impl__OnVScroll_CMFCToolBarButtonsListButton__IEAAXIIPEAVCScrollBar___Z(
    CMFCToolBarButtonsListButton* self, UINT code, UINT position, CScrollBar* scroll) {
    self->CMFCToolBarButtonsListButton::OnVScroll(code, position, scroll);
}
// Symbol: ?OnLButtonDown@CMFCToolBarButtonsListButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCToolBarButtonsListButton__IEAAXIVCPoint___Z(
    CMFCToolBarButtonsListButton* self, UINT flags, CPoint point) {
    self->CMFCToolBarButtonsListButton::OnLButtonDown(flags, point);
}
// Symbol: ?OnCtlColor@CMFCToolBarButtonsListButton@@IEAAPEAUHBRUSH__@@PEAVCDC@@PEAVCWnd@@I@Z
extern "C" HBRUSH MS_ABI impl__OnCtlColor_CMFCToolBarButtonsListButton__IEAAPEAUHBRUSH____PEAVCDC__PEAVCWnd__I_Z(
    CMFCToolBarButtonsListButton* self, CDC* dc, CWnd* window, UINT type) {
    return self->CMFCToolBarButtonsListButton::OnCtlColor(dc, window, type);
}
// Symbol: ?OnKeyDown@CMFCToolBarButtonsListButton@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CMFCToolBarButtonsListButton__IEAAXIII_Z(
    CMFCToolBarButtonsListButton* self, UINT key, UINT repeat, UINT flags) {
    self->CMFCToolBarButtonsListButton::OnKeyDown(key, repeat, flags);
}
