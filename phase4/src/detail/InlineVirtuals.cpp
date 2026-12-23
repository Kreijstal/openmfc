// Virtual functions that the public headers define inline. The import library
// has no symbol for them, so nothing exports them; objects built by this DLL
// need them for their vtables.
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"
#include "detail/CMFCColorButtonSupport.h"
#include "detail/CMFCDropDownSupport.h"
#include "detail/CMFCImageEditorSupport.h"
#include "detail/CMFCOutlookBarPaneSupport.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/PaneContainerLayout.h"
#include "detail/RibbonGallery.h"
#include "detail/RibbonTextControls.h"
#include "detail/VirtualCall.h"

namespace {

bool Shown(HWND window) { return window && (::GetWindowLongW(window, GWL_STYLE) & WS_VISIBLE); }
constexpr DWORD orientHorizontal = CBRS_ALIGN_TOP | CBRS_ALIGN_BOTTOM;
constexpr DWORD canClose = 0x8, canResize = 0x4, canAutoHide = 0x2;   // AFX_CBRS_*
}

// ---- windows and the application object ---------------------------------------

BOOL CWinApp::SupportsRestartManager() const { return (m_dwRestartManagerSupportFlags & 0x01) != 0; }
BOOL CWinApp::SupportsApplicationRecovery() const { return (m_dwRestartManagerSupportFlags & 0x02) != 0; }
BOOL CWinApp::SupportsAutosaveAtRestart() const { return (m_dwRestartManagerSupportFlags & 0x04) != 0; }
BOOL CWinApp::SupportsAutosaveAtInterval() const { return (m_dwRestartManagerSupportFlags & 0x08) != 0; }
BOOL CWinApp::ReopenPreviousFilesAtRestart() const { return (m_dwRestartManagerSupportFlags & 0x10) != 0; }
BOOL CWinApp::RestoreAutosavedFilesAtRestart() const { return (m_dwRestartManagerSupportFlags & 0x20) != 0; }
DWORD CWinApp::GetApplicationRecoveryPingInterval() { return RECOVERY_DEFAULT_PING_INTERVAL; }


// ---- panes -------------------------------------------------------------------
BOOL CBasePane::IsHorizontal() const { return (GetCurrentAlignment() & orientHorizontal) != 0; }
BOOL CBasePane::IsFloating() const { return !IsDocked(); }
BOOL CBasePane::DoesAllowDynInsertBefore() const { return CanFloat(); }
DWORD CBasePane::GetEnabledAlignment() const { return m_dwEnabledAlignment; }
CDockSite* CBasePane::GetParentDockSite() const { return reinterpret_cast<CDockSite*>(m_pParentDockBar); }
BOOL CBasePane::GetRecentVisibleState() const { return m_bRecentVisibleState; }
BOOL CBasePane::IsRestoredFromRegistry() const { return m_bIsRestoredFromRegistry; }
void CBasePane::SetRestoredFromRegistry(BOOL state) { m_bIsRestoredFromRegistry = state; }
HICON CBasePane::GetPaneIcon(BOOL bigIcon) { return reinterpret_cast<HICON>(::SendMessageW(m_hWnd, WM_GETICON, bigIcon, 0)); }
DWORD CBasePane::GetPaneStyle() const { return m_dwStyle; }
DWORD CBasePane::GetControlBarStyle() const { return m_dwControlBarStyle; }
void CBasePane::SetPaneStyle(DWORD style) { m_dwStyle = style; }
void CBasePane::SetControlBarStyle(DWORD style) { m_dwControlBarStyle = style; }
void CBasePane::EnableDocking(DWORD alignment) { m_dwEnabledAlignment = alignment; }

BOOL CPane::CanBeDocked(CBasePane* dockBar) const {
    return dockBar && (GetEnabledAlignment() & dockBar->GetCurrentAlignment()) != 0;
}
BOOL CPane::IsDragMode() const { return m_bDragMode; }
BOOL CPane::DoesAllowSiblingBars() const { return !m_bExclusiveRow; }
void CPane::SetExclusiveRowMode(BOOL exclusive) { m_bExclusiveRow = exclusive; }
BOOL CPane::GetExclusiveRowMode() const { return m_bExclusiveRow; }
CPane* CPane::DockPaneStandard(BOOL& wasDocked) { wasDocked = FALSE; return this; }

BOOL CDockablePane::CanAcceptPane(const CBasePane* bar) const {
    return bar && bar->IsKindOf(RUNTIME_CLASS(CDockablePane)) && (IsDocked() || IsInFloatingMultiPaneFrameWnd());
}
void CDockablePane::GetTabArea(CRect& top, CRect& bottom) const { top.SetRectEmpty(); bottom.SetRectEmpty(); }
BOOL CDockablePane::IsAutohideAllEnabled() const { return m_bEnableAutoHideAll; }
void CDockablePane::OnAfterDockFromMiniFrame() { OnAfterDock(this, nullptr, static_cast<AFX_DOCK_METHOD>(0)); }   // DM_UNKNOWN
BOOL CDockablePane::DockToRecentPos() { return Dock(nullptr, nullptr, static_cast<AFX_DOCK_METHOD>(3)); }   // DM_SHOW
UINT CDockablePane::GetAHSlideMode() const { return m_ahSlideMode; }

CMFCBaseTabCtrl* CBaseTabbedPane::GetUnderlyingWindow() { return GetTabs(); }
int CBaseTabbedPane::GetTabsNum() const {
    const auto* tabs = const_cast<CBaseTabbedPane*>(this)->GetTabs();
    return tabs ? tabs->GetTabsNum() : 0;
}
int CBaseTabbedPane::GetVisibleTabsNum() const {
    const auto* tabs = const_cast<CBaseTabbedPane*>(this)->GetTabs();
    return tabs ? tabs->GetVisibleTabsNum() : 0;
}
BOOL CBaseTabbedPane::IsHideSingleTab() const {
    const auto* tabs = const_cast<CBaseTabbedPane*>(this)->GetTabs();
    return tabs && tabs->IsHideSingleTab();
}
void CBaseTabbedPane::EnableSetCaptionTextToTabName(BOOL enable) { m_bSetCaptionTextToTabName = enable; }
BOOL CBaseTabbedPane::CanSetCaptionTextToTabName() const { return m_bSetCaptionTextToTabName; }

BOOL CPaneDivider::IsHorizontal() const { return (m_dividerData.dwDividerStyle & 0x1) != 0; }   // SS_HORZ
BOOL CPaneDivider::IsAutoHideMode() const { return m_dividerData.bAutoHideMode; }

BOOL CPaneFrameWnd::CanBeAttached() const {
    auto* pane = GetPane();
    return pane && pane->IsKindOf(RUNTIME_CLASS(CPane)) && static_cast<CPane*>(pane)->CanBeAttached();
}
int CPaneFrameWnd::GetPaneCount() const { return GetPane() ? 1 : 0; }
int CPaneFrameWnd::GetVisiblePaneCount() const {
    const auto* pane = GetPane();
    return pane && Shown(pane->m_hWnd) ? 1 : 0;
}
void CPaneFrameWnd::CalcExpectedDockedRect(CWnd*, CPoint, CRect& result, BOOL& drawTab, CDockablePane**) {
    drawTab = FALSE;
    result.SetRectEmpty();
}

// ---- toolbars ----------------------------------------------------------------
AFX_DOCK_TYPE CMFCBaseToolBar::GetDockingMode() const { return static_cast<AFX_DOCK_TYPE>(1); }   // DT_IMMEDIATE
void CMFCBaseToolBar::GetMinSize(CSize& size) const { size = IsHorizontal() ? CSize(40, 16) : CSize(16, 40); }

BOOL CMFCToolBar::IsFloating() const { return m_bFloating; }
BOOL CMFCToolBar::CanBeClosed() const { return !m_bPermament; }
int CMFCToolBar::GetColumnWidth() const { return GetButtonSize().cx; }
BOOL CMFCToolBar::IsResourceChanged() const { return m_bResourceWasChanged; }
BOOL CMFCToolBar::IsPureMenuButton(CMFCToolBarButton*) const { return m_bMenuMode; }
CWnd* CMFCToolBar::GetCommandTarget() const {
    auto* target = m_hWndOwner ? CWnd::FromHandle(m_hWndOwner) : GetParent();
    return target && !(m_bRouteCommandsViaFrame && !target->IsFrameWnd()) ? target : GetParentFrame();
}
int CMFCMenuBar::GetAvailableExpandSize() const {
    return m_bExclusiveRow ? 0xffff : CMFCToolBar::GetAvailableExpandSize();
}
int CMFCMenuBar::GetColumnWidth() const { return GetButtonSize().cx - (m_bHaveButtons ? 0 : 2); }

BOOL CMFCToolBarDateTimeCtrl::HaveHotBorder() const { return !m_pWndDateTime || !Shown(m_pWndDateTime->m_hWnd); }

int CMFCRibbonBar::GetCaptionHeight() const { return m_nCaptionHeight; }

// ---- popup menus -------------------------------------------------------------
CMFCPopupMenuBar* CMFCPopupMenu::GetMenuBar() { return &m_wndMenuBar; }
BOOL CMFCPopupMenu::InCommand() {
    const auto* bar = GetMenuBar();
    return bar && bar->m_bInCommand;
}
BOOL CMFCPopupMenu::IsIdle() const { return m_bAnimationIsDone && m_iScrollMode == 0; }

// ---- tab controls ------------------------------------------------------------
int CMFCBaseTabCtrl::GetTabsHeight() const { return m_nTabsHeight; }
void CMFCBaseTabCtrl::GetTabsRect(CRect& rect) const { rect.SetRectEmpty(); }
int CMFCBaseTabCtrl::GetTabsNum() const { return m_iTabsNum; }
int CMFCBaseTabCtrl::GetTabBorderSize() const { return GetTabsHeight() > 0 ? m_nTabBorderSize : 0; }
BOOL CMFCBaseTabCtrl::IsInPlaceEdit() const { return m_bIsInPlaceEdit; }
BOOL CMFCBaseTabCtrl::IsHideSingleTab() const { return m_bHideSingleTab; }
BOOL CMFCBaseTabCtrl::ActivateOnBtnUp() const { return m_bActivateOnBtnUp; }
void CMFCTabCtrl::CalcRectEdit(CRect& rect) { rect.DeflateRect(m_nTabsHeight / 2, 1); }

// ---- visual managers ---------------------------------------------------------
void CMFCVisualManager::OnFillMenuImageRect(CDC* dc, CMFCToolBarButton* button, CRect rect, AFX_BUTTON_STATE state) {
    OnFillButtonInterior(dc, button, rect, state);
}
AFX_SMARTDOCK_THEME CMFCVisualManager::GetSmartDockingTheme() { return static_cast<AFX_SMARTDOCK_THEME>(1); }   // AFX_SDT_VS2005
COLORREF CMFCVisualManager::GetRibbonQuickAccessToolBarTextColor(BOOL disabled) {
    return disabled ? GetToolbarDisabledTextColor() : CLR_INVALID;
}
int CMFCVisualManager::GetRibbonPopupBorderSize(const CMFCRibbonPanelMenu*) const { return m_nMenuBorderSize; }
CRect CMFCVisualManager::GetMenuImageFrameOffset() const { return CRect(2, 1, 0, 2); }
BOOL CMFCVisualManager::IsOfficeXPStyleMenus() const { return m_bOfficeXPStyleMenus; }
int CMFCVisualManager::GetPopupMenuBorderSize() const { return m_nMenuBorderSize; }
COLORREF CMFCVisualManagerOfficeXP::GetToolbarHighlightColor() { return m_clrHighlight; }
CRect CMFCVisualManagerVS2008::GetMenuImageFrameOffset() const { return CRect(4, 2, 0, 2); }
int CMFCVisualManagerWindows::GetPopupMenuGap() const { return m_bOfficeStyleMenus ? 0 : 1; }
BOOL CMFCVisualManagerWindows::IsOfficeXPStyleMenus() const { return m_bOfficeStyleMenus; }

// The *WinXP names are the older spelling of the themed drawing functions.
#define OPENMFC_WINXP_DRAWING(Class) \
BOOL Class::DrawPushButtonWinXP(CDC* dc, CRect rect, CMFCButton* button, UINT state) { return DrawPushButton(dc, rect, button, state); } \
BOOL Class::DrawComboDropButtonWinXP(CDC* dc, CRect rect, BOOL disabled, BOOL dropped, BOOL hot) { return DrawComboDropButton(dc, rect, disabled, dropped, hot); } \
BOOL Class::DrawComboBorderWinXP(CDC* dc, CRect rect, BOOL disabled, BOOL dropped, BOOL hot) { return DrawComboBorder(dc, rect, disabled, dropped, hot); }
OPENMFC_WINXP_DRAWING(CMFCVisualManagerOffice2003)
OPENMFC_WINXP_DRAWING(CMFCVisualManagerWindows)

// ---- functions that are pure virtual in the public headers ---------------------
// OpenMFC creates objects of these classes, so the entries need a neutral body.
BOOL CMFCBaseTabCtrl::IsPtInTabArea(CPoint) const { return FALSE; }
void CMFCBaseTabCtrl::GetTabArea(CRect& top, CRect& bottom) const { top.SetRectEmpty(); bottom.SetRectEmpty(); }
void CMFCBaseTabCtrl::RecalcLayout() {}
void CMFCBaseTabCtrl::CalcRectEdit(CRect&) {}
CWnd* CMFCBaseTabCtrl::FindTargetWnd(const CPoint&) { return nullptr; }
void CBaseTabbedPane::GetTabArea(CRect& top, CRect& bottom) const { top.SetRectEmpty(); bottom.SetRectEmpty(); }
CRichEditCntrItem* CRichEditDoc::CreateClientItem(_reobject*) const { return nullptr; }
HRESULT COleControl::GetClassID(CLSID* classId) { return classId ? *classId = CLSID_NULL, E_NOTIMPL : E_POINTER; }
UINT COleControl::GetUserTypeNameID() { return 0; }
DWORD COleControl::GetMiscStatus() { return 0; }

// ---- form view accessibility ---------------------------------------------------
extern "C" long MS_ABI impl__GetAccessibleChildCount_CWnd__QEAAJXZ(CWnd*);
extern "C" HRESULT MS_ABI impl__GetAccessibleChild_CWnd__QEAAJUtagVARIANT__PEAPEAUIDispatch___Z(CWnd*, VARIANT, IDispatch**);
extern "C" HRESULT MS_ABI impl__GetAccessibleName_CWnd__QEAAJUtagVARIANT__PEAPEA_W_Z(CWnd*, VARIANT, wchar_t**);
extern "C" HRESULT MS_ABI impl__GetAccessibilityLocation_CWnd__QEAAJUtagVARIANT__PEAJ111_Z(CWnd*, VARIANT, long*, long*, long*, long*);
extern "C" HRESULT MS_ABI impl__GetAccessibilityHitTest_CWnd__QEAAJJJPEAUtagVARIANT___Z(CWnd*, long, long, VARIANT*);
HRESULT CFormView::get_accChildCount(LONG* count) {
    if (!count) return E_POINTER;
    *count = impl__GetAccessibleChildCount_CWnd__QEAAJXZ(this);
    return S_OK;
}
HRESULT CFormView::get_accChild(VARIANT child, IDispatch** result) {
    return impl__GetAccessibleChild_CWnd__QEAAJUtagVARIANT__PEAPEAUIDispatch___Z(this, child, result);
}
HRESULT CFormView::get_accName(VARIANT child, BSTR* name) {
    return impl__GetAccessibleName_CWnd__QEAAJUtagVARIANT__PEAPEA_W_Z(this, child, name);
}
HRESULT CFormView::accLocation(LONG* left, LONG* top, LONG* width, LONG* height, VARIANT child) {
    return impl__GetAccessibilityLocation_CWnd__QEAAJUtagVARIANT__PEAJ111_Z(this, child, left, top, width, height);
}
HRESULT CFormView::accHitTest(LONG left, LONG top, VARIANT* child) {
    return impl__GetAccessibilityHitTest_CWnd__QEAAJJJPEAUtagVARIANT___Z(this, left, top, child);
}

// ---- state shared with other files ---------------------------------------------
extern "C" std::int32_t impl__m_bHighlightDisabledItems_CMFCMenuBar__1HA;
extern "C" int impl__m_bHideInAutoHideMode_CDockablePane__2HA;
extern "C" std::int32_t impl__m_bRoundedAutohideButtons_CMFCVisualManagerVS2005__2HA;
extern "C" CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize*);
extern "C" int MS_ABI impl__CanBeAttached_CPaneContainerManager__UEBAHXZ(const void*);
extern "C" int MS_ABI impl__GetVisiblePaneCount_CPaneContainerManager__UEBAHXZ(const void*);

BOOL CDockablePane::IsHideInAutoHideMode() const { return impl__m_bHideInAutoHideMode_CDockablePane__2HA; }
BOOL CMultiPaneFrameWnd::CanBeAttached() const { return openmfc::detail::Virtual<33>(impl__CanBeAttached_CPaneContainerManager__UEBAHXZ)(GetContainerManager()); }
int CMultiPaneFrameWnd::GetPaneCount() const {
    return static_cast<int>(openmfc::detail::ContainerPanes(GetContainerManager()).size());
}
int CMultiPaneFrameWnd::GetVisiblePaneCount() const { return openmfc::detail::Virtual<23>(impl__GetVisiblePaneCount_CPaneContainerManager__UEBAHXZ)(GetContainerManager()); }

BOOL CMFCPopupMenuBar::AllowSelectDisabled() const { return impl__m_bHighlightDisabledItems_CMFCMenuBar__1HA; }
CSize CMFCPopupMenuBar::GetCurrentMenuImageSize() const {
    CSize size;
    if (m_pRelatedToolbar && m_pRelatedToolbar->m_bLocked) return m_pRelatedToolbar->m_sizeImageLocked;
    impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&size);
    return size;
}
CMFCPopupMenuBar* CMFCColorPopupMenu::GetMenuBar() { return &m_wndColorBar; }

BOOL CMFCDropDownToolBar::LoadBitmapW(UINT bitmap, UINT cold, UINT menu, BOOL, UINT disabled, UINT menuDisabled) {
    return CMFCToolBar::LoadBitmapW(bitmap, cold, menu, TRUE, disabled, menuDisabled);
}
BOOL CMFCDropDownToolBar::LoadToolBar(UINT toolbar, UINT cold, UINT menu, BOOL, UINT disabled, UINT menuDisabled, UINT hot) {
    return CMFCToolBar::LoadToolBar(toolbar, cold, menu, TRUE, disabled, menuDisabled, hot);
}
BOOL CMFCDropDownToolbarButton::IsExtraSize() const { return m_bExtraSize && !m_bInternalDraw; }
int CMFCImageEditorPaletteBar::GetRowHeight() const { return GetButtonSize().cy; }
DWORD CMFCOutlookBarPane::GetCurrentAlignment() const { return m_dwStyle & CBRS_ALIGN_ANY & ~orientHorizontal; }
BOOL CMFCOutlookBarPane::CanBeRestored() const { return !m_OrigButtons.IsEmpty(); }

BOOL CMFCVisualManagerVS2005::HasOverlappedAutoHideButtons() const { return impl__m_bRoundedAutohideButtons_CMFCVisualManagerVS2005__2HA; }


// ---- ribbon elements ---------------------------------------------------------
BOOL CMFCRibbonBaseElement::IsHighlighted() const { return bIsHighlighted; }
BOOL CMFCRibbonBaseElement::IsFocused() const { return bIsFocused; }
BOOL CMFCRibbonBaseElement::IsPressed() const { return bIsPressed; }
BOOL CMFCRibbonBaseElement::IsDisabled() const { return bIsDisabled; }
BOOL CMFCRibbonBaseElement::IsChecked() const { return bIsChecked; }
BOOL CMFCRibbonBaseElement::IsDroppedDown() const { return bIsDroppedDown; }
BOOL CMFCRibbonBaseElement::IsAlwaysLargeImage() const { return bIsAlwaysLarge; }
UINT CMFCRibbonBaseElement::GetNotifyID() { return m_nID; }
UINT CMFCRibbonBaseElement::GetQuickAccessToolBarID() const { return m_nID; }
BOOL CMFCRibbonBaseElement::IsShowTooltipOnBottom() const { return pRibbonBar == nullptr; }

// An element is regular, intermediate or compact; each call moves one step.
void CMFCRibbonBaseElement::SetCompactMode(BOOL compact) {
    if (!compact) {
        if (!bCompactMode) return;
        bIntermediateMode = HasIntermediateMode() != FALSE;
        bCompactMode = FALSE;
    } else if (!bCompactMode) {
        if (bIntermediateMode) {
            if (HasCompactMode()) {
                bCompactMode = TRUE;
                bIntermediateMode = FALSE;
            }
        } else if (HasIntermediateMode()) {
            bIntermediateMode = TRUE;
        }
    }
}
BOOL CMFCRibbonBaseElement::CanBeCompacted() const {
    if (IsAlwaysLargeImage() || bCompactMode) return FALSE;
    return bIntermediateMode ? HasCompactMode() : HasIntermediateMode();
}
void CMFCRibbonBaseElement::SetInitialMode(BOOL oneRow) {
    bIntermediateMode = bCompactMode = FALSE;
    if (pParentGroup || oneRow) {
        if (HasCompactMode()) bCompactMode = TRUE;
        else if (HasIntermediateMode()) bIntermediateMode = TRUE;
    } else if (!HasLargeMode() && HasIntermediateMode()) {
        bIntermediateMode = TRUE;
    }
}
CSize CMFCRibbonBaseElement::GetSize(CDC* dc) {
    return bIntermediateMode ? GetIntermediateSize(dc) : bCompactMode ? GetCompactSize(dc) : GetRegularSize(dc);
}
CSize CMFCRibbonBaseElement::GetCompactSize(CDC* dc) { return GetRegularSize(dc); }
CSize CMFCRibbonBaseElement::GetIntermediateSize(CDC* dc) { return GetRegularSize(dc); }
BOOL CMFCRibbonBaseElement::OnDrawMenuImage(CDC* dc, CRect bounds) {
    DrawImage(dc, RibbonImageSmall, bounds);
    return TRUE;
}
CRect CMFCRibbonBaseElement::GetKeyTipRect(CDC*, BOOL) { return CRect(0, 0, 0, 0); }
void CMFCRibbonBaseElement::GetElements(CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements) {
    elements.Add(this);
}
CMFCRibbonBaseElement* CMFCRibbonBaseElement::GetFirstTabStop() {
    return IsTabStop() && !::IsRectEmpty(&rect) ? this : nullptr;
}
CMFCRibbonBaseElement* CMFCRibbonBaseElement::GetLastTabStop() {
    return IsTabStop() && !::IsRectEmpty(&rect) ? this : nullptr;
}

BOOL CMFCRibbonButton::IsAlwaysLargeImage() const {
    return bIsAlwaysLarge || (m_nLargeImageIndex >= 0 && m_nSmallImageIndex < 0);
}
BOOL CMFCRibbonButton::HasLargeMode() const {
    const CSize size = GetImageSize(RibbonImageLarge);
    return size.cx != 0 || size.cy != 0;
}
BOOL CMFCRibbonButton::HasIntermediateMode() const { return !m_strText.IsEmpty(); }
BOOL CMFCRibbonButton::HasCompactMode() const {
    const CSize size = GetImageSize(RibbonImageSmall);
    return size.cx != 0 || size.cy != 0;
}
BOOL CMFCRibbonButton::HasMenu() const { return m_hMenu != nullptr || m_arSubItems.GetSize() > 0; }
BOOL CMFCRibbonButton::IsCommandAreaHighlighted() const { return m_bIsCommandHighlighted && IsHighlighted(); }
BOOL CMFCRibbonButton::IsMenuAreaHighlighted() const { return m_bIsMenuHighlighted && IsHighlighted(); }
BOOL CMFCRibbonButton::IsAlwaysDrawBorder() const { return m_bForceDrawBorder; }
int CMFCRibbonButton::GetTextOffset() const { return m_szMargin.cx; }
void CMFCRibbonButton::SetMargin(const CSize& margin) { m_szMargin = margin; }

CSize CMFCRibbonCaptionButton::GetCompactSize(CDC* dc) { return GetRegularSize(dc); }
CWnd* CMFCRibbonCategory::GetParentWnd() const { return m_parentRibbonBar; }

BOOL CMFCRibbonCheckBox::SetACCData(CWnd* parent, CAccessibilityData& data) {
    CMFCRibbonButton::SetACCData(parent, data);
    data.m_strAccDefAction = IsChecked() ? L"Uncheck" : L"Check";
    data.m_nAccRole = ROLE_SYSTEM_CHECKBUTTON;
    return TRUE;
}
CSize CMFCRibbonCheckBox::GetRegularSize(CDC* dc) { return GetIntermediateSize(dc); }
CSize CMFCRibbonCheckBox::GetCompactSize(CDC* dc) { return GetIntermediateSize(dc); }
CSize CMFCRibbonLabel::GetRegularSize(CDC* dc) { return GetIntermediateSize(dc); }
CSize CMFCRibbonLabel::GetCompactSize(CDC* dc) { return GetIntermediateSize(dc); }

BOOL CMFCRibbonEdit::IsHighlighted() const { return bIsHighlighted || m_bIsEditFocused; }
BOOL CMFCRibbonEdit::HasFocus() const { return m_bIsEditFocused; }
BOOL CMFCRibbonEdit::HasSpinButtons() const { return m_bHasSpinButtons; }
int CMFCRibbonEdit::GetRangeMin() const { return m_nMin; }
int CMFCRibbonEdit::GetRangeMax() const { return m_nMax; }

BOOL CMFCRibbonGallery::SetACCData(CWnd* parent, CAccessibilityData& data) {
    CMFCRibbonButton::SetACCData(parent, data);
    data.m_nAccRole = ROLE_SYSTEM_BUTTONDROPDOWNGRID;
    return TRUE;
}
BOOL CMFCRibbonGallery::HasLargeMode() const { return !buttonMode || CMFCRibbonButton::HasLargeMode(); }
void CMFCRibbonGallery::SetInitialMode(BOOL oneRow) {
    CMFCRibbonButton::SetInitialMode(oneRow);
    resetColumns = TRUE;
    collapsed = FALSE;
}
BOOL CMFCRibbonGallery::HasMenu() const { return icons > 0; }
UINT CMFCRibbonGallery::GetNotifyID() {
    if (!notifyPaletteID) return m_nID;
    notifyPaletteID = FALSE;
    return paletteID;
}
BOOL CMFCRibbonGallery::CanBeStretchedHorizontally() { return !buttonMode && !collapsed; }
void CMFCRibbonGallery::StretchHorizontally() {
    if (smallIcons || panelColumns <= 3) collapsed = TRUE;
    else --panelColumns;
}
CWnd* CMFCRibbonGalleryIcon::GetParentWnd() const {
    return owner ? owner->GetParentWnd() : CMFCRibbonButton::GetParentWnd();
}
UINT CMFCRibbonGalleryIcon::GetQuickAccessToolBarID() const { return owner ? owner->GetID() : m_nID; }
BOOL CMFCRibbonGalleryIcon::IsGalleryIcon() const { return !owner || !owner->IsItemMenuLook(); }
BOOL CMFCRibbonColorButton::IsSimpleButtonLook() const { return simple; }

CString CMFCRibbonLinkCtrl::GetToolTipText() const { return link; }

int CMFCRibbonStatusBarPane::GetTextOffset() const { return m_szMargin.cx / 2; }
void CMFCRibbonStatusBarPane::SetMargin(const CSize&) { m_szMargin = CSize(9, 0); }
