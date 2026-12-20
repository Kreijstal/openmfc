#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCDropDownSupport.h"
#include "detail/CMFCToolBarImagesSupport.h"
#include <algorithm>
#include <cstring>

extern "C" UINT impl__m_uiShowBarDelay_CMFCDropDownToolbarButton__2IA;
extern "C" BOOL impl__m_bLargeIcons_CMFCToolBar__1HA;
extern "C" BOOL impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" void* impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA;
extern "C" int MS_ABI impl__SetHot_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(CMFCToolBar*, CMFCToolBarButton*);
extern "C" void MS_ABI impl__SetImage_CMFCToolBarButton__UEAAXH_Z(CMFCToolBarButton*, int);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern CRuntimeClass classCMFCMenuBar;
extern CRuntimeClass classCMFCPopupMenuBar;
extern CRuntimeClass classCMFCToolBar;

namespace {
thread_local CMFCDropDownToolbarButton* heldButton = nullptr;
thread_local HWND timerWindow = nullptr;
void CALLBACK HoldTimeout(HWND wnd, UINT, UINT_PTR id, DWORD) {
    if (heldButton && wnd == timerWindow && heldButton->m_uiTimer == id)
        heldButton->OnClick(CWnd::FromHandle(wnd), FALSE);
}

double RibbonScale() {
    const BYTE* global = impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    BOOL scaleImages;
    double scale;
    std::memcpy(&scaleImages, global + 0x2c0, sizeof(scaleImages));
    std::memcpy(&scale, global + 0x2b8, sizeof(scale));
    return scaleImages && scale > 0 ? scale : 1.0;
}

CMFCMenuBar* ParentMenuBar(CWnd* wnd) {
    return wnd && (wnd->IsKindOf(&classCMFCMenuBar) || wnd->IsKindOf(CMFCMenuBar::GetThisClass()))
        ? static_cast<CMFCMenuBar*>(wnd) : nullptr;
}
}

CMFCDropDownToolbarButton::CMFCDropDownToolbarButton(const wchar_t* name, CMFCDropDownToolBar* source)
    : m_pToolBar(source) {
    if (!name) AfxThrowInvalidArgException();
    m_strName = name;
    if (source) {
        if (auto* initial = source->GetButton(0)) CMFCToolBarButton::CopyFrom(*initial);
    }
}

CMFCDropDownToolbarButton::~CMFCDropDownToolbarButton() {
    StopTimer();
    if (m_pPopupMenu) {
        auto* frame = m_pPopupMenu;
        m_pPopupMenu = nullptr;
        frame->m_pParentBtn = nullptr;
        frame->DestroyWindow();
    }
}

void CMFCDropDownToolbarButton::CopyFrom(const CMFCToolBarButton& source) {
    CMFCToolBarButton::CopyFrom(source);
    if (source.IsKindOf(&classCMFCDropDownToolbarButton)) {
        const auto& item = static_cast<const CMFCDropDownToolbarButton&>(source);
        m_pToolBar = item.m_pToolBar;
        m_strName = item.m_strName;
        m_iSelectedImage = item.m_iSelectedImage;
    }
    m_bDragFromCollection = FALSE;
}

void CMFCDropDownToolbarButton::SetDefaultCommand(UINT command) {
    m_nID = command;
    m_iSelectedImage = 0;
    if (!m_pToolBar) return;
    int image = 0;
    for (int i = 0; i < m_pToolBar->GetCount(); ++i) {
        auto* button = m_pToolBar->GetButton(i);
        if (!button || (button->m_nStyle & TBSTYLE_SEP)) continue;
        if (button->m_nID == command) {
            m_bLocalUserButton = button->m_bUserButton;
            m_iSelectedImage = m_bLocalUserButton ? (std::max)(0, button->GetImage()) : image;
            break;
        }
        ++image;
    }
}

void CMFCDropDownToolbarButton::Serialize(CArchive& archive) {
    CMFCToolBarButton::Serialize(archive);
    if (archive.IsStoring()) {
        archive << (m_pToolBar ? m_pToolBar->m_uiOriginalResID : 0u) << m_strName << m_iSelectedImage;
        return;
    }
    UINT resource;
    archive >> resource >> m_strName >> m_iSelectedImage;
    m_pToolBar = nullptr;
    for (const auto& entry : g_toolBarStates) {
        auto* bar = const_cast<CMFCToolBar*>(entry.first);
        if (bar->m_uiOriginalResID == resource && bar->IsKindOf(&classCMFCDropDownToolBar) &&
            CWnd::FromHandlePermanent(bar->m_hWnd) == bar) {
            m_pToolBar = static_cast<CMFCDropDownToolBar*>(bar);
            break;
        }
    }
    SetDefaultCommand(m_nID);
}

BOOL CMFCDropDownToolbarButton::DropDownToolbar(CWnd* wnd) {
    if (!wnd) wnd = m_pWndParent;
    if (!m_pToolBar || m_pPopupMenu || !wnd || !wnd->m_hWnd) return FALSE;
    POINT position{m_rect.left - 1, m_rect.bottom};
    if (m_pWndParent && (m_pWndParent->IsKindOf(&classCMFCToolBar) ||
                         m_pWndParent->IsKindOf(CMFCToolBar::GetThisClass())) &&
        !(static_cast<CMFCToolBar*>(m_pWndParent)->m_dwStyle & 0xa000))
        position = {m_rect.right + 1, m_rect.top};
    ::ClientToScreen(wnd->m_hWnd, &position);
    auto* frame = new CMFCDropDownFrame();
    m_pPopupMenu = frame;
    frame->m_pParentBtn = this;
    if (frame->Create(wnd, position.x, position.y, m_pToolBar)) return TRUE;
    if (m_pPopupMenu == frame) {
        m_pPopupMenu = nullptr;
        delete frame;
    }
    return FALSE;
}

void CMFCDropDownToolbarButton::StopTimer() {
    if (heldButton == this) {
        if (m_uiTimer) ::KillTimer(timerWindow, m_uiTimer);
        timerWindow = nullptr;
        heldButton = nullptr;
    }
    m_uiTimer = 0;
}

void CMFCDropDownToolbarButton::ClosePopup() {
    if (!m_pPopupMenu) return;
    m_pPopupMenu->m_bAutoDestroyParent = FALSE;
    m_pPopupMenu->DestroyWindow();
    if (auto* menu = ParentMenuBar(m_pWndParent)) impl__SetHot_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(menu, nullptr);
}

BOOL CMFCDropDownToolbarButton::OnClick(CWnd* wnd, BOOL delay) {
    if (!m_uiTimer) {
        if (heldButton) heldButton->StopTimer();
        if (m_pWndParent && m_pWndParent->m_hWnd) {
            timerWindow = m_pWndParent->m_hWnd;
            m_uiTimer = static_cast<UINT>(::SetTimer(timerWindow, 0xec11,
                impl__m_uiShowBarDelay_CMFCDropDownToolbarButton__2IA, HoldTimeout));
            heldButton = this;
        }
        return FALSE;
    }
    StopTimer();
    if (m_pPopupMenu) {
        ClosePopup();
    } else {
        const bool popupBar = m_pWndParent && (m_pWndParent->IsKindOf(&classCMFCPopupMenuBar) ||
                                                m_pWndParent->IsKindOf(CMFCPopupMenuBar::GetThisClass()));
        if (!delay || !popupBar || impl__m_bCustomizeMode_CMFCToolBar__1HA) DropDownToolbar(wnd);
        if (auto* menu = ParentMenuBar(m_pWndParent)) impl__SetHot_CMFCToolBar__QEAAHPEAVCMFCToolBarButton___Z(menu, this);
    }
    if (m_pWndParent && m_pWndParent->m_hWnd) ::InvalidateRect(m_pWndParent->m_hWnd, m_rect, TRUE);
    return FALSE;
}

BOOL CMFCDropDownToolbarButton::OnClickUp() {
    if (m_uiTimer) {
        StopTimer();
        return FALSE;
    }
    ClosePopup();
    return TRUE;
}

void CMFCDropDownToolbarButton::OnChangeParentWnd(CWnd* wnd) {
    CMFCToolBarButton::OnChangeParentWnd(wnd);
    m_bText = FALSE;
    m_strText.Empty();
    m_bUserButton = FALSE;
}

void CMFCDropDownToolbarButton::OnCancelMode() {
    if (m_pWndParent && ::IsWindow(m_pWndParent->m_hWnd)) {
        ::InvalidateRect(m_pWndParent->m_hWnd, m_rect, TRUE);
        ::UpdateWindow(m_pWndParent->m_hWnd);
    }
}

SIZE CMFCDropDownToolbarButton::OnCalculateSize(CDC* dc, const CSize& size, BOOL horizontal) {
    if (!m_nID && m_pToolBar) {
        if (auto* first = m_pToolBar->GetButton(0)) SetDefaultCommand(first->m_nID);
    }
    BOOL image = m_bImage;
    m_bImage = TRUE;
    m_iImage = m_iSelectedImage;
    SIZE measured = CMFCToolBarButton::OnCalculateSize(dc, size, horizontal);
    m_bImage = image;
    m_iImage = -1;
    const int arrow = static_cast<int>(7 * RibbonScale());
    measured.cx += impl__m_bLargeIcons_CMFCToolBar__1HA ? arrow + 2 : arrow / 2 + 1;
    return measured;
}

void CMFCDropDownToolbarButton::OnDraw(CDC* dc, const CRect& rect, CMFCToolBarImages*, BOOL horizontal,
                                       BOOL customize, BOOL highlight, BOOL border, BOOL grayDisabled) {
    if (!dc || !dc->GetSafeHdc() || rect.IsRectEmpty()) return;
    const bool large = impl__m_bLargeIcons_CMFCToolBar__1HA != FALSE;
    const int width = static_cast<int>(7 * RibbonScale());
    const int arrow = large ? width : width / 2 + 1;
    CMFCToolBarImages* images = nullptr;
    if (m_pToolBar) {
        images = large && m_pToolBar->m_LargeImagesLocked.GetCount() > 0
            ? &m_pToolBar->m_LargeImagesLocked : &m_pToolBar->m_ImagesLocked;
        if (m_bLocalUserButton)
            images = static_cast<CMFCToolBarImages*>(impl__m_pUserImages_CMFCToolBar__1PEAVCMFCToolBarImages__EA);
    }
    const BOOL show = m_bImage, user = m_bUserButton;
    const int original = m_iImage, userIndex = m_iUserImage;
    const UINT style = m_nStyle;
    m_bInternalDraw = TRUE;
    m_iImage = m_iUserImage = m_iSelectedImage;
    m_bImage = m_pToolBar != nullptr;
    m_bUserButton = m_bLocalUserButton;
    if (m_pPopupMenu) m_nStyle |= 0x20000;
    tagAFXDrawState state{};
    const BOOL ready = images && images->PrepareDrawImage(state, m_pToolBar->m_sizeCurImageLocked);
    CMFCToolBarButton::OnDraw(dc, rect, images, horizontal, customize, highlight,
                              border && !customize && HaveHotBorder(), grayDisabled);
    if (ready) images->EndDrawImage(state);
    m_nStyle = style;
    m_bImage = show;
    m_bUserButton = user;
    m_iImage = original;
    m_iUserImage = userIndex;
    m_bInternalDraw = FALSE;

    HDC hdc = dc->GetSafeHdc();
    const int x = rect.right - 3, y = rect.bottom - 3;
    const POINT triangle[] = {{x - arrow, y}, {x, y - arrow}, {x, y}};
    const int color = (style & 0x40000) ? COLOR_GRAYTEXT : COLOR_BTNTEXT;
    auto oldBrush = ::SelectObject(hdc, ::GetSysColorBrush(color));
    auto oldPen = ::SelectObject(hdc, ::GetStockObject(NULL_PEN));
    ::Polygon(hdc, triangle, 3);
    ::SelectObject(hdc, oldPen);
    ::SelectObject(hdc, oldBrush);
}

int CMFCDropDownToolbarButton::OnDrawOnCustomizeList(CDC* dc, const CRect& rect, BOOL selected) {
    const CString label = m_strText;
    m_strText = m_strName;
    int width = CMFCToolBarButton::OnDrawOnCustomizeList(dc, rect, selected);
    m_strText = label;
    return width;
}

BOOL CMFCDropDownToolbarButton::ExportToMenuButton(CMFCToolBarMenuButton& button) const {
    if (!m_pToolBar) return FALSE;
    HMENU menu = ::CreatePopupMenu();
    if (!menu) return FALSE;
    for (int i = 0; i < m_pToolBar->GetCount(); ++i) {
        auto* item = m_pToolBar->GetButton(i);
        if (!item) {
            ::DestroyMenu(menu);
            AfxThrowInvalidArgException();
        }
        if (item->m_nStyle & TBSTYLE_SEP) {
            ::AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
        } else if (item->m_nID && item->m_nID != UINT(-1)) {
            CString label = item->m_strText;
            if (label.IsEmpty()) {
                CString resource;
                if (resource.LoadString(item->m_nID)) {
                    const int separator = resource.Find(L'\n');
                    if (separator != -1) label = resource.Mid(separator + 1);
                }
            }
            ::AppendMenuW(menu, MF_STRING, item->m_nID, label.GetString());
        }
    }
    button.m_nID = 0;
    button.m_strText = m_strName;
    impl__SetImage_CMFCToolBarButton__UEAAXH_Z(&button, -1);
    button.m_bImage = FALSE;
    button.CreateFromMenu(menu);
    ::DestroyMenu(menu);
    return TRUE;
}

BOOL CMFCDropDownToolbarButton::OnCustomizeMenu(CMenu* menu) {
    if (menu) {
        for (UINT id : {0x4212, 0x4213, 0x4214, 0x4211, 0x420f})
            ::EnableMenuItem(menu->m_hMenu, id, MF_BYCOMMAND | MF_GRAYED);
    }
    return TRUE;
}

// SDK export adapters
// Symbol: ??0CMFCDropDownToolbarButton@@QEAA@XZ
extern "C" CMFCDropDownToolbarButton* MS_ABI impl___0CMFCDropDownToolbarButton__QEAA_XZ(CMFCDropDownToolbarButton* self) {
    return new (self) CMFCDropDownToolbarButton();
}
// Symbol: ??1CMFCDropDownToolbarButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCDropDownToolbarButton__UEAA_XZ(CMFCDropDownToolbarButton* self) {
    self->CMFCDropDownToolbarButton::~CMFCDropDownToolbarButton();
}
// Symbol: ?CreateObject@CMFCDropDownToolbarButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCDropDownToolbarButton__SAPEAVCObject__XZ() {
    return new CMFCDropDownToolbarButton();
}
// Symbol: ??0CMFCDropDownToolbarButton@@QEAA@PEB_WPEAVCMFCDropDownToolBar@@@Z
extern "C" CMFCDropDownToolbarButton* MS_ABI impl___0CMFCDropDownToolbarButton__QEAA_PEB_WPEAVCMFCDropDownToolBar___Z(
    CMFCDropDownToolbarButton* self, const wchar_t* name, CMFCDropDownToolBar* source) {
    return new (self) CMFCDropDownToolbarButton(name, source);
}
// Symbol: ?CopyFrom@CMFCDropDownToolbarButton@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCDropDownToolbarButton__UEAAXAEBVCMFCToolBarButton___Z(
    CMFCDropDownToolbarButton* self, const CMFCToolBarButton& source) {
    self->CMFCDropDownToolbarButton::CopyFrom(source);
}
// Symbol: ?Serialize@CMFCDropDownToolbarButton@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCDropDownToolbarButton__UEAAXAEAVCArchive___Z(
    CMFCDropDownToolbarButton* self, CArchive& archive) {
    self->CMFCDropDownToolbarButton::Serialize(archive);
}
// Symbol: ?DropDownToolbar@CMFCDropDownToolbarButton@@QEAAHPEAVCWnd@@@Z
extern "C" BOOL MS_ABI impl__DropDownToolbar_CMFCDropDownToolbarButton__QEAAHPEAVCWnd___Z(
    CMFCDropDownToolbarButton* self, CWnd* wnd) {
    return self->CMFCDropDownToolbarButton::DropDownToolbar(wnd);
}
// Symbol: ?SetDefaultCommand@CMFCDropDownToolbarButton@@QEAAXI@Z
extern "C" void MS_ABI impl__SetDefaultCommand_CMFCDropDownToolbarButton__QEAAXI_Z(
    CMFCDropDownToolbarButton* self, UINT command) {
    self->CMFCDropDownToolbarButton::SetDefaultCommand(command);
}
// Symbol: ?OnClick@CMFCDropDownToolbarButton@@UEAAHPEAVCWnd@@H@Z
extern "C" BOOL MS_ABI impl__OnClick_CMFCDropDownToolbarButton__UEAAHPEAVCWnd__H_Z(
    CMFCDropDownToolbarButton* self, CWnd* wnd, BOOL delay) {
    return self->CMFCDropDownToolbarButton::OnClick(wnd, delay);
}
// Symbol: ?OnClickUp@CMFCDropDownToolbarButton@@UEAAHXZ
extern "C" BOOL MS_ABI impl__OnClickUp_CMFCDropDownToolbarButton__UEAAHXZ(CMFCDropDownToolbarButton* self) {
    return self->CMFCDropDownToolbarButton::OnClickUp();
}
// Symbol: ?OnChangeParentWnd@CMFCDropDownToolbarButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCDropDownToolbarButton__UEAAXPEAVCWnd___Z(
    CMFCDropDownToolbarButton* self, CWnd* wnd) {
    self->CMFCDropDownToolbarButton::OnChangeParentWnd(wnd);
}
// Symbol: ?OnCancelMode@CMFCDropDownToolbarButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCDropDownToolbarButton__UEAAXXZ(
    CMFCDropDownToolbarButton* self) {
    self->CMFCDropDownToolbarButton::OnCancelMode();
}
// Symbol: ?OnCalculateSize@CMFCDropDownToolbarButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCDropDownToolbarButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCDropDownToolbarButton* self, SIZE* out, CDC* dc, const CSize& size, BOOL horizontal) {
    if (out) *out = self->CMFCDropDownToolbarButton::OnCalculateSize(dc, size, horizontal);
    return out;
}
// Symbol: ?OnDraw@CMFCDropDownToolbarButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCDropDownToolbarButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCDropDownToolbarButton* self, CDC* dc, const CRect& rect, CMFCToolBarImages* images, BOOL horizontal,
    BOOL customize, BOOL highlight, BOOL border, BOOL grayDisabled) {
    self->CMFCDropDownToolbarButton::OnDraw(dc, rect, images, horizontal, customize, highlight, border, grayDisabled);
}
// Symbol: ?OnDrawOnCustomizeList@CMFCDropDownToolbarButton@@UEAAHPEAVCDC@@AEBVCRect@@H@Z
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCDropDownToolbarButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    CMFCDropDownToolbarButton* self, CDC* dc, const CRect& rect, BOOL selected) {
    return self->CMFCDropDownToolbarButton::OnDrawOnCustomizeList(dc, rect, selected);
}
// Symbol: ?ExportToMenuButton@CMFCDropDownToolbarButton@@UEBAHAEAVCMFCToolBarMenuButton@@@Z
extern "C" BOOL MS_ABI impl__ExportToMenuButton_CMFCDropDownToolbarButton__UEBAHAEAVCMFCToolBarMenuButton___Z(
    const CMFCDropDownToolbarButton* self, CMFCToolBarMenuButton& button) {
    return self->CMFCDropDownToolbarButton::ExportToMenuButton(button);
}
// Symbol: ?OnCustomizeMenu@CMFCDropDownToolbarButton@@UEAAHPEAVCMenu@@@Z
extern "C" BOOL MS_ABI impl__OnCustomizeMenu_CMFCDropDownToolbarButton__UEAAHPEAVCMenu___Z(
    CMFCDropDownToolbarButton* self, CMenu* menu) {
    return self->CMFCDropDownToolbarButton::OnCustomizeMenu(menu);
}
