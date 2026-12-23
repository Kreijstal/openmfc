// CMFCRibbonButton — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-22_impl.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/RibbonSerialization.h"
#include "detail/CMFCRibbonBaseElementSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/RibbonPanelSupport.h"
#include "detail/RibbonDrawSupport.h"
#include "detail/RibbonInput.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" void MS_ABI impl__OnDrawImage_CMFCRibbonButtonsGroup__UEAAXPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButtonsGroup*, CDC*, const RECT*, CMFCRibbonBaseElement*, int);


extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonBaseElement* pThis, CString* pResult);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBaseElement__UEAAPEAV1_I_Z(
    CMFCRibbonBaseElement* pThis, unsigned int nID);
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBaseElement__UEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBaseElement* pThis, unsigned int nID,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements);

extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(
    CMFCRibbonBaseElement*, CDC*);
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(
    CMFCRibbonBaseElement*, long long);
extern "C" int MS_ABI impl__OnKey_CMFCRibbonBaseElement__UEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(CMFCRibbonBaseElement*);
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ(CMFCRibbonButton*);
extern "C" void MS_ABI impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(CMFCRibbonButton*, POINT);
extern "C" void MS_ABI impl__OnClickButton_CMFCRibbonPanelMenuBar__UEAAXPEAVCMFCRibbonButton__VCPoint___Z(
    void*, CMFCRibbonButton*, long long);
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(CMFCRibbonButton*, HMENU, int, int);
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButton*, CMFCRibbonBaseElement*, int);
extern "C" void MS_ABI impl__FillWindowList_CMFCRibbonButton__IEAAXXZ(CMFCRibbonButton*);
extern "C" int MS_ABI impl__GetDropDownImageWidth_CMFCRibbonBaseElement__MEBAHXZ(const CMFCRibbonBaseElement*);

namespace {
// The popup that a button opened. The button's m_pPopupMenu refers to it. The map
// is never destroyed: at the end of the process the menu states are already gone.
auto& ButtonPopups() {
    static auto& popups = *new std::unordered_map<const CMFCRibbonButton*, std::unique_ptr<CMFCPopupMenu>>;
    return popups;
}

// The menu settings of a button, under short names.
struct ButtonState {
    BOOL& defaultCommand;
    BOOL& rightAlign;
    BOOL& windowList;
    BOOL& menuHot;
    CRect& command;
    CRect& menu;
    std::unique_ptr<CMFCPopupMenu>& popup;
};

ButtonState Details(const CMFCRibbonButton* source) {
    auto* button = const_cast<CMFCRibbonButton*>(source);
    return {button->m_bIsDefaultCommand, button->m_bRightAlignMenu, button->m_bIsWindowsMenu,
            button->m_bIsMenuHighlighted, button->m_rectCommand, button->m_rectMenu, ButtonPopups()[button]};
}

POINT ButtonPoint(long long value) {
    POINT pt;
    std::memcpy(&pt, &value, sizeof pt);
    return pt;
}

void SplitButton(CMFCRibbonButton* button) {
    auto& flags = rs::State(button);
    auto state = Details(button);
    state.command = flags.rect;
    state.menu.SetRectEmpty();
    if (rs::Items(button).empty() && !state.windowList) return;
    state.menu = flags.rect;
    if (!state.defaultCommand) {
        state.command.SetRectEmpty();
        return;
    }
    const int width = openmfc::detail::Virtual<146>(impl__GetDropDownImageWidth_CMFCRibbonBaseElement__MEBAHXZ)(button) + 6;
    if (button->IsLargeImage() && !flags.bCompactMode && !flags.bIntermediateMode) {
        state.menu.top = std::max(state.menu.top, state.menu.bottom - width);
        state.command.bottom = state.menu.top;
    } else {
        state.menu.left = std::max(state.menu.left, state.menu.right - width);
        state.command.right = state.menu.left;
    }
}

CSize ButtonSize(const CMFCRibbonButton* button, CDC* dc, bool compact, bool large) {
    if (!button) return CSize();
    auto* item = const_cast<CMFCRibbonButton*>(button);
    const auto& flags = rs::State(item);
    const auto icon = item->GetImageSize(large ? CMFCRibbonBaseElement::RibbonImageLarge :
                                                CMFCRibbonBaseElement::RibbonImageSmall);
    auto size = rs::MeasureContent(item, dc);
    if (compact && icon.cx) size = CSize(icon.cx + 6, icon.cy + 6);
    if (large && icon.cx) {
        size.cx = std::max(icon.cx + 8, size.cx);
        size.cy += icon.cy + 4;
    }
    if (compact && icon.cx && !rs::Items(item).empty())
        size.cx += openmfc::detail::Virtual<146>(impl__GetDropDownImageWidth_CMFCRibbonBaseElement__MEBAHXZ)(item) + 6;
    return size;
}

void AppendMenu(CMFCRibbonButton* button, HMENU menu) {
    const int count = ::GetMenuItemCount(menu);
    for (int i = 0; i < count; ++i) {
        MENUITEMINFOW info{sizeof(MENUITEMINFOW)};
        info.fMask = MIIM_ID | MIIM_FTYPE | MIIM_STATE | MIIM_SUBMENU | MIIM_DATA | MIIM_STRING;
        if (!::GetMenuItemInfoW(menu, i, TRUE, &info)) continue;
        std::vector<wchar_t> text(static_cast<size_t>(info.cch) + 1);
        info.dwTypeData = text.data();
        ++info.cch;
        if (!::GetMenuItemInfoW(menu, i, TRUE, &info)) continue;
        std::unique_ptr<CMFCRibbonBaseElement> child;
        if (info.fType & MFT_SEPARATOR) {
            child = std::make_unique<CMFCRibbonSeparator>();
        } else {
            if (info.wID >= 0xff00 && info.wID < 0xff10 && !info.hSubMenu) {
                button->m_bIsWindowsMenu = TRUE;
                continue;
            }
            if (auto* tab = std::wcschr(text.data(), L'\t')) *tab = 0;
            auto item = std::make_unique<CMFCRibbonButton>(info.hSubMenu ? UINT(-1) : info.wID, text.data());
            if (info.hSubMenu) AppendMenu(item.get(), info.hSubMenu);
            auto& flags = rs::State(item.get());
            flags.bIsDisabled = (info.fState & MFS_DISABLED) != 0;
            flags.bIsChecked = (info.fState & MFS_CHECKED) != 0;
            flags.bIsRadio = (info.fType & MFT_RADIOCHECK) != 0;
            flags.dwData = info.dwItemData;
            child = std::move(item);
        }
        impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(button, child.release(), -1);
    }
}
}

// Symbol: ??0CMFCRibbonButton@@QEAA@IPEB_WPEAUHICON__@@H1HH@Z
extern "C" void* MS_ABI impl___0CMFCRibbonButton__QEAA_IPEB_WPEAUHICON____H1HH_Z(
    void* pThis, UINT nID, const wchar_t* lpszText, HICON hIcon, int bAlwaysShowDescription,
    HICON hIconSmall, int bAutoDestroyIcon, int bAlphaBlendIcon) {
    if (!pThis) return nullptr;
    return new(pThis) CMFCRibbonButton(nID, lpszText, hIcon, bAlwaysShowDescription, hIconSmall, bAutoDestroyIcon, bAlphaBlendIcon);
}
// Symbol: ?SetText@CMFCRibbonButton@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetText_CMFCRibbonButton__UEAAXPEB_W_Z(CMFCRibbonButton* pThis, const wchar_t* lpszText) {
    if (!pThis) return;
    pThis->CMFCRibbonBaseElement::SetText(lpszText);
}
// Symbol: ?CanBeStretched@CMFCRibbonButton@@UEAAHXZ
extern "C" int MS_ABI impl__CanBeStretched_CMFCRibbonButton__UEAAHXZ(CMFCRibbonButton* pThis) {
    if (!pThis) return FALSE;
    const CSize large = pThis->GetImageSize(CMFCRibbonBaseElement::RibbonImageLarge);
    return large.cx != 0 || large.cy != 0;
}
// Symbol: ?GetRegularSize@CMFCRibbonButton@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonButton* pThis, CSize* pRet, CDC* pDC) {
    if (pRet) *pRet = ButtonSize(pThis, pDC, false, true);
    return pRet;
}
// Symbol: ?GetCompactSize@CMFCRibbonButton@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetCompactSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonButton* pThis, CSize* pRet, CDC* pDC) {
    if (pRet) *pRet = ButtonSize(pThis, pDC, true, false);
    return pRet;
}
// Symbol: ?GetIntermediateSize@CMFCRibbonButton@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetIntermediateSize_CMFCRibbonButton__UEAA_AVCSize__PEAVCDC___Z(
    const CMFCRibbonButton* pThis, CSize* pRet, CDC* pDC) {
    if (pRet) *pRet = ButtonSize(pThis, pDC, false, false);
    return pRet;
}
CSize CMFCRibbonButton::MeasureButtonText(CDC* dc, bool bottom) {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    auto font = hdc ? static_cast<HFONT>(::GetCurrentObject(hdc, OBJ_FONT)) : nullptr;
    // The font that the sizes were measured with, for elements drawn on several devices.
    static std::unordered_map<const CMFCRibbonButton*, HFONT> fonts;
    auto& measured = fonts[this];
    if (!m_sizeTextRight.cy || measured != font) {
        measured = font;
        m_sizeTextRight = m_sizeTextBottom = MeasureRibbonText(this, dc);
        if (m_bAlwaysShowDescription && !Description().IsEmpty()) {
            const auto& text = Description();
            SIZE extra{7 * text.GetLength(), 16};
            if (hdc) ::GetTextExtentPoint32W(hdc, text, text.GetLength(), &extra);
            m_sizeTextRight.cx = std::max<int>(m_sizeTextRight.cx, extra.cx + 6);
            m_sizeTextRight.cy += extra.cy + 2;
        }
    }
    return bottom ? m_sizeTextBottom : m_sizeTextRight;
}


// Symbol: ?OnCalcTextSize@CMFCRibbonButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnCalcTextSize_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton* pThis, CDC* pDC) {
    if (!pThis) return;
    pThis->CleanUpSizes();
    pThis->MeasureButtonText(pDC);
}
// Symbol: ?OnDraw@CMFCRibbonButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton* pThis, CDC* pDC) {
    if (!pThis || !pDC || !pDC->GetSafeHdc()) return;
    rs::DrawContent(pThis, pDC);
}

extern "C" COLORREF MS_ABI impl__OnFillRibbonButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z(
    CMFCVisualManager*, CDC*, CMFCRibbonButton*);

namespace {
// A split button can open its menu while the primary command is disabled.
struct MenuButtonAppearance {
    BOOL& disabled;
    BOOL saved;
    explicit MenuButtonAppearance(CMFCRibbonButton* button)
        : disabled(rs::State(button).bIsDisabled), saved(disabled) {
        if (saved && rs::HasMenu(button)) disabled = FALSE;
    }
    ~MenuButtonAppearance() { disabled = saved; }
};
} // namespace

// Symbol: ?OnDrawBorder@CMFCRibbonButton@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCRibbonButton__UEAAXPEAVCDC___Z(CMFCRibbonButton* pThis, CDC* pDC) {
    if (!pThis || !pDC) return;
    MenuButtonAppearance appearance(pThis);
    auto* manager = CMFCVisualManager::GetInstance();
    if (!manager) return;
    if (rs::IsOwnObject(manager)) manager->OnDrawRibbonButtonBorder(pDC, pThis);
    else rs::VSlot<void (*)(void*, CDC*, CMFCRibbonButton*)>(manager, 0x490)(manager, pDC, pThis);
}
// Symbol: ?OnFillBackground@CMFCRibbonButton@@UEAAKPEAVCDC@@@Z
extern "C" unsigned long MS_ABI impl__OnFillBackground_CMFCRibbonButton__UEAAKPEAVCDC___Z(CMFCRibbonButton* pThis, CDC* pDC) {
    if (!pThis || !pDC) return CLR_INVALID;
    MenuButtonAppearance appearance(pThis);
    auto* manager = CMFCVisualManager::GetInstance();
    if (!manager) return CLR_INVALID;
    if (rs::IsOwnObject(manager))
        return openmfc::detail::Virtual<144>(impl__OnFillRibbonButton_CMFCVisualManager__UEAAKPEAVCDC__PEAVCMFCRibbonButton___Z)(manager, pDC, pThis);
    return rs::VSlot<COLORREF (*)(void*, CDC*, CMFCRibbonButton*)>(manager, 0x480)(manager, pDC, pThis);
}
// Symbol: ?OnLButtonDown@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonButton__MEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long point) {
    if (!pThis || rs::State(pThis).bIsDisabled) return;
    SplitButton(pThis);
    auto state = Details(pThis);
    auto& flags = rs::State(pThis);
    if (::PtInRect(state.menu, ButtonPoint(point))) {
        if (flags.bIsDroppedDown) rs::CallClosePopupMenu(pThis);
        else openmfc::detail::Virtual<81>(impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ)(pThis);
        return;
    }
    impl__OnLButtonDown_CMFCRibbonBaseElement__MEAAXVCPoint___Z(pThis, point);
}
// Symbol: ?OnLButtonUp@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonButton__MEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long point) {
    if (!pThis) return;
    auto& flags = rs::State(pThis);
    const bool click = flags.bIsPressed && !flags.bIsDisabled && !flags.bIsDroppedDown;
    flags.bIsPressed = FALSE;
    if (!click) return;
    SplitButton(pThis);
    const auto pt = ButtonPoint(point);
    if (!::PtInRect(pThis->m_rectCommand, pt)) return;
    if (flags.pParentMenu)
        openmfc::detail::Virtual<278>(impl__OnClickButton_CMFCRibbonPanelMenuBar__UEAAXPEAVCMFCRibbonButton__VCPoint___Z)(flags.pParentMenu, pThis, point);
    else openmfc::detail::Virtual<155>(impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z)(pThis, pt);
}
// Symbol: ?OnMouseMove@CMFCRibbonButton@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonButton__MEAAXVCPoint___Z(
    CMFCRibbonButton* pThis, long long point) {
    if (!pThis) return;
    SplitButton(pThis);
    auto& flags = rs::State(pThis);
    auto state = Details(pThis);
    const auto pt = ButtonPoint(point);
    const bool hot = ::PtInRect(state.menu, pt) != FALSE;
    const bool highlighted = hot || ::PtInRect(state.command, pt);
    if (flags.bIsHighlighted == highlighted && state.menuHot == hot) return;
    flags.bIsHighlighted = highlighted;
    state.menuHot = hot;
    rs::CallRedraw(pThis);
}
void OpenMfcTrackButtonPopup(CMFCRibbonButton* button, CMFCPopupMenu* popup) {
    auto& flags = rs::State(button);
    ButtonPopups()[button].reset(popup);
    flags.pPopupMenu = popup;
    flags.bIsDroppedDown = popup != nullptr;
    flags.bIsPressed = FALSE;
    if (!popup) flags.bOnBeforeShowItemMenuIsSent = FALSE;
    rs::CallRedraw(button);
}

// Symbol: ?OnShowPopupMenu@CMFCRibbonButton@@MEAAXXZ
extern "C" void MS_ABI impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ(
    CMFCRibbonButton* pThis) {
    if (!pThis || rs::State(pThis).bIsDisabled) return;
    auto state = Details(pThis);
    if (state.popup && ::IsWindow(state.popup->GetSafeHwnd())) return;
    impl__OnShowPopupMenu_CMFCRibbonBaseElement__UEAAXXZ(pThis);
    if (state.windowList) impl__FillWindowList_CMFCRibbonButton__IEAAXXZ(pThis);
    RibbonElementArray items;
    auto& flags = rs::State(pThis);
    for (auto* item : rs::Items(pThis)) items.Add(item);
    OpenMfcTrackButtonPopup(pThis, OpenMfcShowRibbonButtonPopup(pThis, items, state.rightAlign));
}
// Symbol: ?RemoveAllSubItems@CMFCRibbonButton@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(
    CMFCRibbonButton* pThis)
{
    if (!pThis || !rs::Find(pThis)) return;
    for (auto* item : rs::Items(pThis).release()) delete item;
}
// Symbol: ?RemoveSubItem@CMFCRibbonButton@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveSubItem_CMFCRibbonButton__QEAAHH_Z(
    CMFCRibbonButton* pThis, int nIndex)
{
    if (!pThis || nIndex < 0) return FALSE;
    const auto items = rs::Items(pThis);
    if (static_cast<size_t>(nIndex) >= items.size()) return FALSE;
    auto* item = items[nIndex];
    items.erase(items.begin() + nIndex);
    delete item;
    return TRUE;
}
// Symbol: ?SetACCData@CMFCRibbonButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonButton* pThis, CWnd* pWndParent, CAccessibilityData& data)
{
    if (!impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(pThis, pWndParent, data))
        return FALSE;
    if (!rs::Items(pThis).empty()) {
        data.m_nAccRole = 0x38; // ROLE_SYSTEM_BUTTONDROPDOWN
        data.m_bAccState |= STATE_SYSTEM_HASPOPUP;
        data.m_strAccDefAction = L"Open";
    }
    return TRUE;
}
// Symbol: ?SetDescription@CMFCRibbonButton@@UEAAXPEB_W@Z
extern "C" void MS_ABI impl__SetDescription_CMFCRibbonButton__UEAAXPEB_W_Z(
    CMFCRibbonButton* pThis, const wchar_t* lpszText) {
    if (!pThis) return;
    impl__SetDescription_CMFCRibbonBaseElement__UEAAXPEB_W_Z(pThis, lpszText);
    if (pThis->ShowsDescription()) pThis->CleanUpSizes();
}
// Symbol: ?SetMenu@CMFCRibbonButton@@QEAAXIHH@Z
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXIHH_Z(
    CMFCRibbonButton* pThis, UINT resource, int defaultCommand, int rightAlign) {
    if (!pThis) return;
    auto menu = resource ? ::LoadMenuW(AfxGetResourceHandle(), MAKEINTRESOURCEW(resource)) : nullptr;
    impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(
        pThis, menu ? ::GetSubMenu(menu, 0) : nullptr, defaultCommand, rightAlign);
    if (menu) ::DestroyMenu(menu);
}
// Symbol: ?SetMenu@CMFCRibbonButton@@QEAAXPEAUHMENU__@@HH@Z
extern "C" void MS_ABI impl__SetMenu_CMFCRibbonButton__QEAAXPEAUHMENU____HH_Z(
    CMFCRibbonButton* pThis, HMENU menu, int defaultCommand, int rightAlign) {
    if (!pThis) return;
    auto state = Details(pThis);
    if (state.popup) rs::CallClosePopupMenu(pThis);
    impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(pThis);
    state.defaultCommand = defaultCommand && pThis->GetID() && pThis->GetID() != UINT(-1);
    state.rightAlign = rightAlign != FALSE;
    state.windowList = false;
    if (menu && ::IsMenu(menu)) AppendMenu(pThis, menu);
    SplitButton(pThis);
}
// Symbol: ?SetOriginal@CMFCRibbonButton@@MEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__SetOriginal_CMFCRibbonButton__MEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton* button, CMFCRibbonBaseElement* original)
{
    if (button) button->CMFCRibbonBaseElement::SetOriginal(original);
}
// Symbol: ?SetParentCategory@CMFCRibbonButton@@UEAAXPEAVCMFCRibbonCategory@@@Z
extern "C" void MS_ABI impl__SetParentCategory_CMFCRibbonButton__UEAAXPEAVCMFCRibbonCategory___Z(
    CMFCRibbonButton* button, CMFCRibbonCategory* category)
{
    if (!button) return;
    button->CMFCRibbonBaseElement::SetParentCategory(category);
    for (auto* item : rs::Items(button)) rs::CallSetParentCategory(item, category);
}
// Symbol: ?SetParentRibbonBar@CMFCRibbonButton@@MEAAXPEAVCMFCRibbonBar@@@Z
extern "C" void MS_ABI impl__SetParentRibbonBar_CMFCRibbonButton__MEAAXPEAVCMFCRibbonBar___Z(
    CMFCRibbonButton* button, CMFCRibbonBar* bar)
{
    if (!button) return;
    button->CMFCRibbonBaseElement::SetParentRibbonBar(bar);
    for (auto* item : rs::Items(button)) rs::CallSetParentRibbonBar(item, bar);
}

CMFCRibbonButton::CMFCRibbonButton() = default;

CMFCRibbonButton::CMFCRibbonButton(UINT id, const wchar_t* text, int smallImage, int large, BOOL description)
    {
    m_nSmallImageIndex = smallImage;
    m_nLargeImageIndex = large;
    SetID(id);
    SetText(text);
    m_bAlwaysShowDescription = description;
}

CMFCRibbonButton::CMFCRibbonButton(UINT id, const wchar_t* text, HICON large, BOOL description, HICON smallImage,
                                   BOOL autoDestroy, BOOL)
    {
    m_hIcon = large;
    m_hIconSmall = smallImage;
    m_bAutoDestroyIcon = autoDestroy;
    SetID(id);
    SetText(text);
    m_bAlwaysShowDescription = description;
}

CMFCRibbonButton::~CMFCRibbonButton() {
    ButtonPopups().erase(this);
    impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(this);
    if (!m_bAutoDestroyIcon) return;
    if (m_hIcon) ::DestroyIcon(m_hIcon);
    if (m_hIconSmall && m_hIconSmall != m_hIcon) ::DestroyIcon(m_hIconSmall);
}

void CMFCRibbonButton::SetImageIndex(int index, BOOL large) {
    (large ? m_nLargeImageIndex : m_nSmallImageIndex) = index;
}

BOOL CMFCRibbonButton::IsLargeImage() const {
    return bIsAlwaysLarge || (m_nSmallImageIndex < 0 && m_nLargeImageIndex >= 0);
}

CSize CMFCRibbonButton::GetImageSize(RibbonImageType type) const {
    if (auto* original = GetOriginal(); original && original->IsKindOf(RUNTIME_CLASS(CMFCRibbonButton)))
        return original->GetImageSize(type);
    const BOOL large = type == RibbonImageLarge;
    if (m_hIcon || (!large && m_hIconSmall)) {
        const int size = large ? 32 : 16;
        return CSize(size, size);
    }
    const int index = GetImageIndex(large);
    if (!large && index >= 0) {
        if (pParentGroup && index < pParentGroup->m_Images.GetCount()) return pParentGroup->m_Images.GetImageSize();
    }
    const auto* category = GetParentCategory();
    return category && index >= 0 && index < category->GetImageCount(large)
        ? category->GetImageSize(large) : CSize(0, 0);
}

void CMFCRibbonButton::DrawImage(CDC* dc, RibbonImageType type, CRect bounds) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || bounds.IsRectEmpty()) return;
    if (auto* original = GetOriginal(); original && original->IsKindOf(RUNTIME_CLASS(CMFCRibbonButton))) {
        original->DrawImage(dc, type, bounds);
        return;
    }
    const BOOL large = type == RibbonImageLarge;
    const HICON icon = !large && m_hIconSmall ? m_hIconSmall : m_hIcon;
    if (icon) {
        const CSize size = GetImageSize(type);
        ::DrawIconEx(hdc, bounds.left, bounds.top, icon,
            (std::min)(size.cx, bounds.Width()), (std::min)(size.cy, bounds.Height()),
            0, nullptr, DI_NORMAL);
        return;
    }
    if (!large && m_nSmallImageIndex >= 0) {
        if (pParentGroup && m_nSmallImageIndex < pParentGroup->m_Images.GetCount()) {
            const RECT rect{bounds.left, bounds.top, bounds.right, bounds.bottom};
            openmfc::detail::Virtual<149>(impl__OnDrawImage_CMFCRibbonButtonsGroup__UEAAXPEAVCDC__VCRect__PEAVCMFCRibbonBaseElement__H_Z)(
                pParentGroup, dc, &rect, this, m_nSmallImageIndex);
            return;
        }
    }
    if (auto* category = GetParentCategory())
        category->OnDrawImage(dc, bounds, this, large, GetImageIndex(large), FALSE);
}

// Symbol: ?AddSubItem@CMFCRibbonButton@@QEAAXPEAVCMFCRibbonBaseElement@@H@Z
extern "C" void MS_ABI impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(
    CMFCRibbonButton* pThis, CMFCRibbonBaseElement* pSubItem, int nIndex)
{
    if (!pThis || !pSubItem || pSubItem == pThis) return;
    auto& state = rs::State(pThis);
    const auto items = rs::Items(pThis);
    if (std::find(items.begin(), items.end(), pSubItem) != items.end()) return;
    rs::CallSetParentCategory(pSubItem, state.pParent);
    rs::CallSetParentRibbonBar(pSubItem, state.pRibbonBar);
    const auto at = nIndex < 0 || static_cast<size_t>(nIndex) >= items.size() ? items.end() : items.begin() + nIndex;
    items.insert(at, pSubItem);
}

// Symbol: ?AddToListBox@CMFCRibbonButton@@MEAAHPEAVCMFCRibbonCommandsListBox@@H@Z
extern "C" int MS_ABI impl__AddToListBox_CMFCRibbonButton__MEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
    CMFCRibbonButton* pThis, CMFCRibbonCommandsListBox* pWndListBox, int bDeep)
{
    if (!pThis || !pWndListBox) return -1;
    int index = impl__AddToListBox_CMFCRibbonBaseElement__UEAAHPEAVCMFCRibbonCommandsListBox__H_Z(
        pThis, pWndListBox, bDeep);
    if (bDeep) for (auto* item : rs::Items(pThis))
        index = rs::CallAddToListBox(item, pWndListBox, bDeep);
    return index;
}

// Symbol: ?ClosePopupMenu@CMFCRibbonButton@@UEAAXXZ
extern "C" void MS_ABI impl__ClosePopupMenu_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton* pThis)
{
    if (!pThis) return;
    for (auto* item : rs::Items(pThis)) rs::CallClosePopupMenu(item);
    impl__ClosePopupMenu_CMFCRibbonBaseElement__UEAAXXZ(pThis);
    ButtonPopups().erase(pThis);
}

// Symbol: ?CommonInit@CMFCRibbonButton@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCRibbonButton__IEAAXXZ(CMFCRibbonButton* pThis) {
    if (!pThis) return;
    impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(pThis);
    ButtonPopups().erase(pThis);
    pThis->m_bIsDefaultCommand = TRUE;
    pThis->m_bRightAlignMenu = pThis->m_bIsWindowsMenu = pThis->m_bIsMenuHighlighted = FALSE;
    pThis->m_rectCommand.SetRectEmpty();
    pThis->m_rectMenu.SetRectEmpty();
    pThis->SetImageIndex(-1, FALSE);
    pThis->SetImageIndex(-1, TRUE);
    pThis->SetAlwaysLargeImage(FALSE);
    auto& flags = rs::State(pThis);
    flags.bIsDroppedDown = FALSE;
    flags.pPopupMenu = nullptr;
    flags.bDrawDefaultIcon = TRUE;
}

// Symbol: ?CopyFrom@CMFCRibbonButton@@MEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonButton__MEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonButton* pThis, const CMFCRibbonBaseElement& src)
{
    if (!pThis || &src == pThis) return;
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    if (rs::KindOf(&src) != rs::OwnKind::Button) return;
    const auto& button = static_cast<const CMFCRibbonButton&>(src);
    pThis->m_bIsDefaultCommand = button.m_bIsDefaultCommand;
    pThis->m_bRightAlignMenu = button.m_bRightAlignMenu;
    pThis->m_bIsWindowsMenu = button.m_bIsWindowsMenu;
    pThis->SetAlwaysShowDescription(button.ShowsDescription());
    pThis->SetImageIndex(button.GetImageIndex(TRUE), TRUE);
    pThis->SetImageIndex(button.GetImageIndex(FALSE), FALSE);
    impl__RemoveAllSubItems_CMFCRibbonButton__QEAAXXZ(pThis);
    const auto items = rs::Items(pThis);
    const auto source = rs::Items(&src);
    items.reserve(source.size());
    for (auto* child : source) {
        auto copy = rs::CloneElement(child);
        if (copy) items.push_back(copy.release());
    }
}

// Symbol: ?DrawBottomText@CMFCRibbonButton@@QEAA?AVCSize@@PEAVCDC@@H@Z
extern "C" CSize* MS_ABI impl__DrawBottomText_CMFCRibbonButton__QEAA_AVCSize__PEAVCDC__H_Z(
    CMFCRibbonButton* pThis, CSize* pResult, CDC* pDC, int bCalcOnly) {
    if (!pResult) return nullptr;
    *pResult = CSize();
    if (!pThis) return pResult;
    const auto label = pThis->GetText();
    RECT rect = rs::Rect(pThis);
    if (label.IsEmpty()) return pResult;
    if (!pDC || !pDC->GetSafeHdc()) {
        *pResult = CSize(label.GetLength() * 7, 16);
        return pResult;
    }
    HDC hdc = pDC->GetSafeHdc();
    const UINT format = DT_CENTER | DT_WORDBREAK | DT_NOPREFIX;
    RECT measured{0, 0, std::max<LONG>(32, rect.right - rect.left - 4), 0};
    ::DrawTextW(hdc, label.GetString(), label.GetLength(), &measured, format | DT_CALCRECT);
    *pResult = CSize(measured.right - measured.left, measured.bottom - measured.top);
    if (!bCalcOnly && !::IsRectEmpty(&rect)) {
        rect.top = std::max<LONG>(rect.top, rect.bottom - pResult->cy - 2);
        const int old = ::SetBkMode(hdc, TRANSPARENT);
        ::DrawTextW(hdc, label.GetString(), label.GetLength(), &rect, format);
        ::SetBkMode(hdc, old);
    }
    return pResult;
}

// Symbol: ?DrawImage@CMFCRibbonButton@@UEAAXPEAVCDC@@W4RibbonImageType@CMFCRibbonBaseElement@@VCRect@@@Z
extern "C" void MS_ABI impl__DrawImage_CMFCRibbonButton__UEAAXPEAVCDC__W4RibbonImageType_CMFCRibbonBaseElement__VCRect___Z(
    CMFCRibbonButton* button, CDC* dc, int type, const CRect* bounds) {
    if (button && bounds)
        button->CMFCRibbonButton::DrawImage(dc, static_cast<CMFCRibbonBaseElement::RibbonImageType>(type), *bounds);
}

// Symbol: ?DrawRibbonText@CMFCRibbonButton@@UEAAHPEAVCDC@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCRect@@IK@Z
extern "C" int MS_ABI impl__DrawRibbonText_CMFCRibbonButton__UEAAHPEAVCDC__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCRect__IK_Z(
    CMFCRibbonButton* pThis, CDC* pDC, const CString* strText,
    const CRect* rectText, unsigned int uiDTFlags, unsigned long clrText) {
    if (!pThis || !pDC || !pDC->GetSafeHdc() || !strText || !rectText) return 0;
    HDC hdc = pDC->GetSafeHdc();
    const int mode = ::SetBkMode(hdc, TRANSPARENT);
    const auto previous = ::GetTextColor(hdc);
    if (clrText != CLR_INVALID) ::SetTextColor(hdc, clrText);
    RECT bounds{rectText->left, rectText->top, rectText->right, rectText->bottom};
    const int height = ::DrawTextW(hdc, strText->GetString(), strText->GetLength(), &bounds, uiDTFlags);
    ::SetTextColor(hdc, previous);
    ::SetBkMode(hdc, mode);
    return height;
}

// Symbol: ?FillWindowList@CMFCRibbonButton@@IEAAXXZ
extern "C" void MS_ABI impl__FillWindowList_CMFCRibbonButton__IEAAXXZ(CMFCRibbonButton* pThis) {
    if (!pThis) return;
    auto* bar = pThis->GetTopLevelRibbonBar();
    const auto frame = bar && bar->GetSafeHwnd() ? ::GetAncestor(bar->GetSafeHwnd(), GA_ROOT) : nullptr;
    if (!frame) return;
    const auto client = ::FindWindowExW(frame, nullptr, L"MDIClient", nullptr);
    if (!client) return;
    const auto entries = rs::Items(pThis);
    for (auto it = entries.begin(); it != entries.end();) {
        auto* item = *it;
        if (item->GetID() >= 0xff00 && item->GetID() < 0xff10) {
            it = entries.erase(it);
            delete item;
        } else ++it;
    }
    const auto active = reinterpret_cast<HWND>(::SendMessageW(client, WM_MDIGETACTIVE, 0, 0));
    int count = 0;
    for (HWND window = ::GetWindow(client, GW_CHILD); window && count < 9;
         window = ::GetWindow(window, GW_HWNDNEXT)) {
        if (!(::GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_MDICHILD)) continue;
        wchar_t title[512]{};
        if (!::GetWindowTextW(window, title, _countof(title))) continue;
        CString label;
        label.Format(L"&%d %s", ++count, title);
        auto* entry = new CMFCRibbonButton(::GetDlgCtrlID(window), label);
        rs::State(entry).bIsChecked = active == window;
        impl__AddSubItem_CMFCRibbonButton__QEAAXPEAVCMFCRibbonBaseElement__H_Z(pThis, entry, -1);
    }
}

// Symbol: ?FindByData@CMFCRibbonButton@@MEAAPEAVCMFCRibbonBaseElement@@_K@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonButton__MEAAPEAVCMFCRibbonBaseElement___K_Z(
    CMFCRibbonButton* pThis, unsigned __int64 dwData)
{
    if (!pThis) return nullptr;
    auto& state = rs::State(pThis);
    if (state.dwData == dwData) return pThis;
    for (auto* item : rs::Items(pThis))
        if (auto* match = rs::CallFindByData(item, dwData)) return match;
    return nullptr;
}

// Symbol: ?FindByID@CMFCRibbonButton@@MEAAPEAVCMFCRibbonBaseElement@@I@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonButton__MEAAPEAVCMFCRibbonBaseElement__I_Z(
    CMFCRibbonButton* pThis, unsigned int uiCmdID)
{
    if (!pThis || pThis->GetID() == uiCmdID) return pThis;
    for (auto* item : rs::Items(pThis))
        if (auto* match = rs::CallFindByID(item, uiCmdID)) return match;
    return nullptr;
}

// Symbol: ?FindSubItemIndexByID@CMFCRibbonButton@@QEBAHI@Z
extern "C" int MS_ABI impl__FindSubItemIndexByID_CMFCRibbonButton__QEBAHI_Z(
    const CMFCRibbonButton* pThis, unsigned int uiID)
{
    if (!pThis) return -1;
    const auto items = rs::Items(pThis);
    for (size_t i = 0; i < items.size(); ++i)
        if (items[i]->GetID() == uiID) return static_cast<int>(i);
    return -1;
}

// Symbol: ?GetElements@CMFCRibbonButton@@MEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElements_CMFCRibbonButton__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButton* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements)
{
    if (!pThis) return;
    elements.Add(pThis);
    for (auto* item : rs::Items(pThis)) {
        if (rs::KindOf(item) == rs::OwnKind::Button)
            openmfc::detail::Virtual<125>(impl__GetElements_CMFCRibbonButton__MEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z)(
                static_cast<CMFCRibbonButton*>(item), elements);
        else elements.Add(item);
    }
}

// Symbol: ?GetElementsByID@CMFCRibbonButton@@MEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonButton__MEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonButton* pThis, unsigned int uiCmdID,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& elements)
{
    if (!pThis) return;
    if (pThis->GetID() == uiCmdID) elements.Add(pThis);
    for (auto* item : rs::Items(pThis)) rs::CallGetElementsByID(item, uiCmdID, elements);
}

// Symbol: ?GetGroupButtonExtraWidth@CMFCRibbonButton@@IEAAHXZ
extern "C" int MS_ABI impl__GetGroupButtonExtraWidth_CMFCRibbonButton__IEAAHXZ(CMFCRibbonButton* pThis) {
    if (!pThis) return 0;
    auto& flags = rs::State(pThis);
    if (!flags.pParentGroup) return 0;
    auto count = rs::Items(flags.pParentGroup).size();
    if (count == 1) return 2;
    if (count == 2 && flags.location != 2) return 0;
    return (flags.location == 2 || flags.location == 3) ? 1 : 2;
}

// Symbol: ?GetImageSize@CMFCRibbonButton@@UEBA?AVCSize@@W4RibbonImageType@CMFCRibbonBaseElement@@@Z
extern "C" CSize* MS_ABI impl__GetImageSize_CMFCRibbonButton__UEBA_AVCSize__W4RibbonImageType_CMFCRibbonBaseElement___Z(
    const CMFCRibbonButton* button, CSize* result, int type) {
    if (result) *result = button ? button->CMFCRibbonButton::GetImageSize(
        static_cast<CMFCRibbonBaseElement::RibbonImageType>(type)) : CSize(0, 0);
    return result;
}

// Symbol: ?GetKeyTipRect@CMFCRibbonButton@@MEAA?AVCRect@@PEAVCDC@@H@Z
extern "C" CRect* MS_ABI impl__GetKeyTipRect_CMFCRibbonButton__MEAA_AVCRect__PEAVCDC__H_Z(
    CMFCRibbonButton* pThis, CRect* pResult, CDC* pDC, int bIsMenu)
{
    if (pResult) *pResult = rs::KeyTipRect(pThis, pDC, bIsMenu);
    return pResult;
}

// A button that already shows its description on the ribbon has no tooltip. The
// quick access toolbar shows no description, so the tooltip stays there.
// Symbol: ?GetToolTipText@CMFCRibbonButton@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonButton__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonButton* pThis, CString* pResult) {
    if (!pResult) return nullptr;
    if (pThis && pThis->ShowsDescription() && !pThis->Description().IsEmpty() && !rs::State(pThis).bQuickAccessMode)
        return new (pResult) CString();
    return impl__GetToolTipText_CMFCRibbonBaseElement__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
        pThis, pResult);
}

extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);

// Symbol: ?OnAccDefaultAction@CMFCRibbonButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonButton__UEAAXXZ(CMFCRibbonButton* button) {
    if (!button || impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(button, TRUE)) return;
    if (rs::IsOwnObject(button)) {
        if (!rs::Items(button).empty()) openmfc::detail::Virtual<81>(impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ)(button);
    } else if (rs::VSlot<BOOL (*)(void*)>(button, 0x280)(button))
        rs::VSlot<void (*)(void*)>(button, 0x288)(button);
}

// Symbol: ?OnAfterChangeRect@CMFCRibbonButton@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonButton__MEAAXPEAVCDC___Z(
    CMFCRibbonButton* pThis, CDC* pDC) {
    if (!pThis) return;
    impl__OnAfterChangeRect_CMFCRibbonBaseElement__UEAAXPEAVCDC___Z(pThis, pDC);
    SplitButton(pThis);
}

// Symbol: ?OnClick@CMFCRibbonButton@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnClick_CMFCRibbonButton__UEAAXVCPoint___Z(
    CMFCRibbonButton* button, POINT point) {
    if (!button) return;
    const auto* state = rs::Find(button);
    if (state && !rs::RectIsEmpty(state->rect) && !::PtInRect(&state->rect, point)) return;
    impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(button, TRUE);
}

// Symbol: ?OnDrawOnList@CMFCRibbonButton@@MEAAXPEAVCDC@@V?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@HVCRect@@HH@Z
extern "C" void MS_ABI impl__OnDrawOnList_CMFCRibbonButton__MEAAXPEAVCDC__V__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HVCRect__HH_Z(
    CMFCRibbonButton* pThis, CDC* pDC, CString* strText, int nTextOffset,
    const CRect* rect, int bIsSelected, int bHighlighted) {
    rs::DrawListItem(pThis, pDC, strText, nTextOffset, rect, bIsSelected, bHighlighted);
}

// Symbol: ?OnKey@CMFCRibbonButton@@MEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonButton__MEAAHH_Z(
    CMFCRibbonButton* pThis, int bIsMenuKey) {
    if (!pThis) return FALSE;
    auto& flags = rs::State(pThis);
    if (flags.bIsDisabled) return FALSE;
    if (rs::RectIsEmpty(flags.rect))
        return impl__OnKey_CMFCRibbonBaseElement__UEAAHH_Z(pThis, bIsMenuKey);
    if (!rs::Items(pThis).empty() && (bIsMenuKey || pThis->m_strMenuKeys.IsEmpty())) {
        openmfc::detail::Virtual<81>(impl__OnShowPopupMenu_CMFCRibbonButton__MEAAXXZ)(pThis);
        auto* popup = flags.pPopupMenu;
        if (popup && popup->GetSafeHwnd()) ::SendMessageW(popup->GetSafeHwnd(), WM_KEYDOWN, VK_DOWN, 0);
        return FALSE;
    }
    return impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(pThis, TRUE);
}

namespace openmfc::ribbon_info {
void SetButtonFlags(CMFCRibbonButton& button, const RI_XElementButton& info) {
    button.m_bIsDefaultCommand = info.m_bIsDefaultCommand;
    button.SetAlwaysShowDescription(info.m_bIsAlwaysShowDescription);
}

void GetButtonFlags(const CMFCRibbonButton& button, RI_XElementButton& info) {
    info.m_bIsDefaultCommand = button.m_bIsDefaultCommand;
    info.m_bIsAlwaysShowDescription = button.ShowsDescription();
}
} // namespace openmfc::ribbon_info
