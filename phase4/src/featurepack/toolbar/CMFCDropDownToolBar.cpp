#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCDropDownSupport.h"
#include "detail/MessageMapEntries.h"
#include "detail/VirtualCall.h"

extern "C" BOOL impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void MS_ABI impl__OnChangeHot_CMFCToolBar__UEAAXH_Z(CMFCToolBar*, int);
extern "C" void MS_ABI impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar*, UINT, CPoint);
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCToolBar__UEAAXPEAVCFrameWnd__H_Z(CMFCToolBar*, CFrameWnd*, BOOL);

namespace {
constexpr UINT disabled = 0x40000, pressed = 0x20000;
CMFCDropDownFrame* Popup(CMFCDropDownToolBar& bar) {
    auto* parent = bar.GetParent();
    return parent && parent->IsKindOf(&classCMFCDropDownFrame) ? static_cast<CMFCDropDownFrame*>(parent) : nullptr;
}
}

OPENMFC_BEGIN_MESSAGE_MAP(CMFCDropDownToolBar, CMFCToolBar)
    ON_WM_LBUTTONUP()
    ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()

void CMFCDropDownToolBar::OnMouseMove(UINT, CPoint point) {
    if (m_ptLastMouse.x == point.x && m_ptLastMouse.y == point.y && m_bTracked) return;
    m_ptLastMouse = point;
    if (!m_bTracked) {
        TRACKMOUSEEVENT tracking{sizeof(tracking), TME_LEAVE, m_hWnd};
        m_bTracked = ::TrackMouseEvent(&tracking);
    }
    int index = -1;
    for (int i = 0; i < GetCount(); ++i) {
        auto* button = GetButton(i);
        if (button && button->m_bVisible && !button->m_bIsHidden &&
            !(button->m_nStyle & (TBSTYLE_SEP | disabled)) && button->m_rect.PtInRect(point)) {
            index = i;
            break;
        }
    }
    if (index == m_iHighlighted) return;
    if (auto* previous = GetButton(m_iHighlighted)) {
        previous->m_nStyle &= ~pressed;
        ::InvalidateRect(m_hWnd, previous->m_rect, TRUE);
    }
    m_iButtonCapture = m_iHighlighted = index;
    if (auto* next = GetButton(index)) {
        next->m_nStyle |= pressed;
        ::InvalidateRect(m_hWnd, next->m_rect, TRUE);
    }
    ::UpdateWindow(m_hWnd);
    openmfc::detail::Virtual<238>(impl__OnChangeHot_CMFCToolBar__UEAAXH_Z)(this, index);
}

void CMFCDropDownToolBar::OnLButtonUp(UINT flags, CPoint point) {
    if (impl__m_bCustomizeMode_CMFCToolBar__1HA) {
        impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(this, flags, point);
        return;
    }
    CRect bounds;
    ::GetClientRect(m_hWnd, bounds);
    if (!bounds.PtInRect(point)) {
        if (auto* popup = Popup(*this)) popup->DestroyWindow();
        return;
    }
    if (auto* button = GetButton(m_iHighlighted)) {
        m_iButtonCapture = m_iHighlighted;
        button->m_nStyle &= ~pressed;
        OnSendCommand(button);
    }
}

BOOL CMFCDropDownToolBar::OnSendCommand(const CMFCToolBarButton* button) {
    if (!button || (button->m_nStyle & disabled) || !button->m_nID || button->m_nID == UINT(-1)) return FALSE;
    auto* popup = Popup(*this);
    if (popup && popup->m_pParentBtn) popup->m_pParentBtn->SetDefaultCommand(button->m_nID);
    HWND owner = m_hWndOwner ? m_hWndOwner : ::GetParent(m_hWnd);
    if (owner) ::PostMessageW(owner, WM_COMMAND, button->m_nID, 0);
    if (popup) popup->DestroyWindow();
    return TRUE;
}

void CMFCDropDownToolBar::OnUpdateCmdUI(CFrameWnd* frame, BOOL disable) {
    CWnd* owner = m_hWndOwner ? CWnd::FromHandle(m_hWndOwner) : nullptr;
    if (owner && owner->IsKindOf(CFrameWnd::GetThisClass())) frame = static_cast<CFrameWnd*>(owner);
    impl__OnUpdateCmdUI_CMFCToolBar__UEAAXPEAVCFrameWnd__H_Z(this, frame, disable);
}

// SDK export adapters
// Symbol: ?GetMessageMap@CMFCDropDownToolBar@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMFCDropDownToolBar__MEBAPEBUAFX_MSGMAP__XZ(const void*) {
    return CMFCDropDownToolBar::GetThisMessageMap();
}
// Symbol: ?GetThisMessageMap@CMFCDropDownToolBar@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCDropDownToolBar__KAPEBUAFX_MSGMAP__XZ() {
    return CMFCDropDownToolBar::GetThisMessageMap();
}
// Symbol: ?CreateObject@CMFCDropDownToolBar@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCDropDownToolBar__SAPEAVCObject__XZ() {
    return new CMFCDropDownToolBar();
}
// Symbol: ?OnMouseMove@CMFCDropDownToolBar@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCDropDownToolBar__QEAAXIVCPoint___Z(
    CMFCDropDownToolBar* self, UINT flags, CPoint point) {
    self->CMFCDropDownToolBar::OnMouseMove(flags, point);
}
// Symbol: ?OnLButtonUp@CMFCDropDownToolBar@@QEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCDropDownToolBar__QEAAXIVCPoint___Z(
    CMFCDropDownToolBar* self, UINT flags, CPoint point) {
    self->CMFCDropDownToolBar::OnLButtonUp(flags, point);
}
// Symbol: ?OnSendCommand@CMFCDropDownToolBar@@UEAAHPEBVCMFCToolBarButton@@@Z
extern "C" BOOL MS_ABI impl__OnSendCommand_CMFCDropDownToolBar__UEAAHPEBVCMFCToolBarButton___Z(
    CMFCDropDownToolBar* self, const CMFCToolBarButton* button) {
    return self->CMFCDropDownToolBar::OnSendCommand(button);
}
// Symbol: ?OnUpdateCmdUI@CMFCDropDownToolBar@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCDropDownToolBar__UEAAXPEAVCFrameWnd__H_Z(
    CMFCDropDownToolBar* self, CFrameWnd* frame, BOOL disable) {
    self->CMFCDropDownToolBar::OnUpdateCmdUI(frame, disable);
}
