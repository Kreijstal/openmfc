// CMFCToolBarMenuButton: a toolbar button or menu item that opens a popup menu.

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/MenuFrame.h"
#include "detail/MfccoreSupport.h"
#include "detail/CMFCCustomizeButtonSupport.h"
#include "detail/CMFCColorButtonSupport.h"
#include "detail/MenuTearOffSupport.h"
#include "detail/VirtualCall.h"

#include <cwchar>

extern "C" {
extern int impl__m_bAlwaysCallOwnerDraw_CMFCToolBarMenuButton__2HA;
extern void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;

CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
int MS_ABI impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCToolBarButton*, CWnd*, CAccessibilityData*);
CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize*);
CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC*, int, const CRect*, int, const CSize*);
void MS_ABI impl__FillInterior_CMFCToolBarButton__IEAAXPEAVCDC__AEBVCRect__HH_Z(void*, CDC*, const CRect*, int, int);
void MS_ABI impl__StartPopupMenuTimer_CMFCPopupMenuBar__QEAAXPEAVCMFCToolBarMenuButton__H_Z(
    CMFCPopupMenuBar*, CMFCToolBarMenuButton*, int);
void MS_ABI impl__CollapseSubmenus_CMFCPopupMenu__IEAAXXZ(void*);
int MS_ABI impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z(
    unsigned int, CString*, CFrameWnd*, int);
}

// Symbol: ?Initialize@CMFCToolBarMenuButton@@IEAAXIPEAUHMENU__@@HPEB_WH@Z
extern "C" void MS_ABI impl__Initialize_CMFCToolBarMenuButton__IEAAXIPEAUHMENU____HPEB_WH_Z(
    CMFCToolBarMenuButton* button, UINT id, HMENU menu, int image, const wchar_t* text, BOOL user) {
    if (button) button->Initialize(id, menu, image, text, user);
}
// Symbol: ??0CMFCToolBarMenuButton@@QEAA@AEBV0@@Z
extern "C" void* MS_ABI impl___0CMFCToolBarMenuButton__QEAA_AEBV0__Z(void* pThis, const CMFCToolBarMenuButton* pSrc) {
    return new (pThis) CMFCToolBarMenuButton(*pSrc);
}
// Symbol: ?Initialize@CMFCToolBarMenuButton@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCToolBarMenuButton__IEAAXXZ(CMFCToolBarMenuButton* pThis) {
    if (pThis) pThis->Initialize();
}
// Symbol: ?CreateFromMenu@CMFCToolBarMenuButton@@UEAAXPEAUHMENU__@@@Z
extern "C" void MS_ABI impl__CreateFromMenu_CMFCToolBarMenuButton__UEAAXPEAUHMENU_____Z(CMFCToolBarMenuButton* pThis, HMENU hMenu) {
    if (pThis) pThis->CMFCToolBarMenuButton::CreateFromMenu(hMenu);
}
// Symbol: ?CreateMenu@CMFCToolBarMenuButton@@UEBAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__CreateMenu_CMFCToolBarMenuButton__UEBAPEAUHMENU____XZ(const CMFCToolBarMenuButton* pThis) {
    return pThis ? pThis->CMFCToolBarMenuButton::CreateMenu() : nullptr;
}
// Symbol: ?CopyFrom@CMFCToolBarMenuButton@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCToolBarMenuButton__UEAAXAEBVCMFCToolBarButton___Z(CMFCToolBarMenuButton* pThis, const CMFCToolBarButton* pSrc) {
    if (pThis && pSrc) pThis->CMFCToolBarMenuButton::CopyFrom(*pSrc);
}
// Symbol: ?CompareWith@CMFCToolBarMenuButton@@UEBAHAEBVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__CompareWith_CMFCToolBarMenuButton__UEBAHAEBVCMFCToolBarButton___Z(const CMFCToolBarMenuButton* pThis, const CMFCToolBarButton* pOther) {
    return (pThis && pOther) ? pThis->CMFCToolBarMenuButton::CompareWith(*pOther) : 0;
}
IMPLEMENT_SERIAL(CMFCToolBarMenuButton, CMFCToolBarButton, VERSIONABLE_SCHEMA | 1)

namespace {
using MenuCommand = std::unique_ptr<CMFCToolBarButton>;

void ReleaseCommands(CMFCToolBarMenuButton& button) {
    while (!button.m_listCommands.IsEmpty()) delete button.m_listCommands.RemoveHead();
    auto state = g_menuButtonStates.find(&button);
    if (state != g_menuButtonStates.end()) state->second.ownedMenu.reset();
}

void ReplaceCommands(CMFCToolBarMenuButton& button, std::vector<MenuCommand>& commands) {
    ReleaseCommands(button);
    for (auto& command : commands) {
        button.m_listCommands.AddTail(command.get());
        command.release();
    }
}
} // namespace

CMFCToolBarMenuButton::CMFCToolBarMenuButton() {
    Initialize();
}

CMFCToolBarMenuButton::CMFCToolBarMenuButton(UINT id, HMENU menu, int image, const wchar_t* text, BOOL user)
    : CMFCToolBarMenuButton() {
    Initialize(id, menu, image, text, user);
}

CMFCToolBarMenuButton::CMFCToolBarMenuButton(const CMFCToolBarMenuButton& src)
    : CMFCToolBarMenuButton() {
    CopyFrom(src);
}

CMFCToolBarMenuButton::~CMFCToolBarMenuButton() {
    if (auto* popup = GetOpenPopup()) popup->CloseMenu();
    SetTearOff(0);
    ReleaseCommands(*this);
    g_menuButtonStates.erase(this);
}

void CMFCToolBarMenuButton::Initialize() {
    m_pPopupMenu = nullptr;
    m_bDrawDownArrow = m_bMenuMode = m_bDefault = m_bClickedOnMenu = FALSE;
    m_bHorz = TRUE;
    m_bToBeClosed = m_bMenuOnly = m_bIsRadio = m_bMenuPaletteMode = FALSE;
    m_bQuickCustomMode = m_bShowAtRightSide = FALSE;
    m_uiTearOffBarID = 0;
    m_nPaletteRows = 1;
    m_pWndMessage = nullptr;
    m_rectArrow.SetRectEmpty();
    m_rectButton.SetRectEmpty();
}

void CMFCToolBarMenuButton::Initialize(UINT id, HMENU menu, int image, const wchar_t* text, BOOL user) {
    if (auto* popup = GetOpenPopup()) popup->CloseMenu();
    SetTearOff(0);
    Initialize();
    m_nID = id;
    m_bUserButton = user;
    SetImage(image);
    m_strText = text ? text : L"";
    CreateFromMenu(menu);
}

void CMFCToolBarMenuButton::CreateFromMenu(HMENU menu) {
    std::vector<MenuCommand> commands;
    const int count = menu ? ::GetMenuItemCount(menu) : 0;
    for (int i = 0; i < count; ++i) {
        MenuCommand command(CreateMenuButtonFromMenu(menu, i, GetRuntimeClass()));
        if (command) commands.push_back(std::move(command));
    }
    ReplaceCommands(*this, commands);
}

HMENU CMFCToolBarMenuButton::CreateMenu() const {
    if (!HasMenu() && m_nID != 0) return nullptr;
    openmfc::detail::TearOffMenuHandle menu(::CreatePopupMenu());
    if (!menu) return nullptr;
    auto pos = m_listCommands.GetHeadPosition();
    while (pos != nullptr) {
        auto* command = static_cast<CMFCToolBarButton*>(m_listCommands.GetNext(pos));
        if (!command || !AppendPopupMenuButton(menu.get(), *command)) return nullptr;
    }
    return menu.release();
}

HMENU CMFCToolBarMenuButton::RefreshMenuHandle() {
    openmfc::detail::TearOffMenuHandle generated(CreateMenu());
    auto& menu = g_menuButtonStates[this].ownedMenu;
    menu = std::move(generated);
    return menu.get();
}

void CMFCToolBarMenuButton::CopyFrom(const CMFCToolBarButton& src) {
    if (&src == this) return;
    if (auto* popup = GetOpenPopup()) popup->CloseMenu();
    CMFCToolBarButton::CopyFrom(src);
    if (!src.IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) {
        ReleaseCommands(*this);
        return;
    }
    const auto& menu = static_cast<const CMFCToolBarMenuButton&>(src);
    std::vector<MenuCommand> commands;
    auto pos = menu.m_listCommands.GetHeadPosition();
    while (pos != nullptr) {
        auto* command = static_cast<CMFCToolBarButton*>(menu.m_listCommands.GetNext(pos));
        MenuCommand copy(CloneToolBarButton(*command));
        if (!copy) AfxThrowMemoryException();
        commands.push_back(std::move(copy));
    }
    ReplaceCommands(*this, commands);
    CopyMenuButtonState(this, &menu);
    m_bDefault = menu.m_bDefault;
    m_bMenuOnly = menu.m_bMenuOnly;
    m_bIsRadio = menu.m_bIsRadio;
    m_pWndMessage = menu.m_pWndMessage;
    m_bMenuPaletteMode = menu.m_bMenuPaletteMode;
    m_nPaletteRows = menu.m_nPaletteRows;
    m_bQuickCustomMode = menu.m_bQuickCustomMode;
    m_bShowAtRightSide = menu.m_bShowAtRightSide;
    SetTearOff(menu.GetTearOff());
}

BOOL CMFCToolBarMenuButton::CompareWith(const CMFCToolBarButton& other) const {
    if (m_nID != other.m_nID || !other.IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) return FALSE;
    const auto& commands = static_cast<const CMFCToolBarMenuButton&>(other).m_listCommands;
    if (m_listCommands.GetCount() != commands.GetCount()) return FALSE;
    auto left = m_listCommands.GetHeadPosition();
    auto right = commands.GetHeadPosition();
    while (left != nullptr) {
        auto* a = static_cast<CMFCToolBarButton*>(m_listCommands.GetNext(left));
        auto* b = static_cast<CMFCToolBarButton*>(commands.GetNext(right));
        if (!a->CompareWith(*b)) return FALSE;
    }
    return TRUE;
}

// Symbol: ?DrawDocumentIcon@CMFCToolBarMenuButton@@IEAAXPEAVCDC@@AEBVCRect@@PEAUHICON__@@@Z
extern "C" void MS_ABI impl__DrawDocumentIcon_CMFCToolBarMenuButton__IEAAXPEAVCDC__AEBVCRect__PEAUHICON_____Z(
    CMFCToolBarMenuButton*, CDC* pDC, const CRect* pRectImage, HICON hIcon) {
    const HDC dc = pDC ? pDC->GetSafeHdc() : nullptr;
    if (!dc || !pRectImage || !hIcon) return;
    const CSize icon(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON));
    ::DrawIconEx(dc, pRectImage->left + (pRectImage->Width() - icon.cx) / 2,
                 pRectImage->top + (pRectImage->Height() - icon.cy) / 2, hIcon, icon.cx, icon.cy, 0, nullptr, DI_NORMAL);
}

namespace {
constexpr UINT NoCommand = UINT(-1);
constexpr UINT CheckedItem = UINT(TBSTATE_CHECKED) << 16;    // TBBS_CHECKED
constexpr UINT DisabledItem = UINT(TBSTATE_ENABLED) << 16;   // TBBS_DISABLED

// The space before and after the label of a menu item, next to the image.
constexpr int LabelOffsetLeft = 11;
constexpr int LabelOffsetRight = 9;
constexpr int LabelMargin = 8;
constexpr int ImageMargin = 2;   // AFX_MENU_IMAGE_MARGIN

int ManagerImageMargin() {
    const auto* manager = CMFCVisualManager::GetInstance();
    return manager ? manager->GetMenuImageMargin() : ImageMargin;
}

int ToolbarArrowWidth() {
    CSize image;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&image);
    return image.cx - 2;
}

// The column for the arrow of a submenu.
int SubmenuArrowWidth() { return ::GetSystemMetrics(SM_CXMENUCHECK) - 1; }

CSize MenuImageSize(const CMFCToolBarImages* images = nullptr) {
    CSize size;
    if (images) size = images->GetImageSize();
    else impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&size);
    return size;
}

bool OpensMenu(const CMFCToolBarMenuButton& button) {
    return !button.m_nID || button.m_nID == NoCommand || !button.m_listCommands.IsEmpty();
}

CMFCPopupMenuBar* MenuBarAround(const CMFCToolBarMenuButton& button) {
    auto* window = button.m_pWndParent;
    return window && window->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar)) ? static_cast<CMFCPopupMenuBar*>(window) : nullptr;
}

CMFCPopupMenu* MenuAround(const CMFCToolBarMenuButton& button) {
    const auto* bar = MenuBarAround(button);
    auto* window = bar && bar->m_hWnd ? static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(bar->m_hWnd))) : nullptr;
    return window && window->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu)) ? static_cast<CMFCPopupMenu*>(window) : nullptr;
}

// The keys of a command are those of the accelerator table, whatever the menu resource says.
CString ShortcutOf(const CMFCToolBarMenuButton& button) {
    CString keys;
    if (!button.m_nID || button.m_nID == NoCommand) return keys;
    CFrameWnd* frame = nullptr;
    if (button.m_pWndParent) {
        if (button.m_pWndParent->GetSafeHwnd()) frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(button.m_pWndParent);
    } else if (auto* window = AfxGetMainWnd(); window && window->IsFrameWnd()) {
        frame = static_cast<CFrameWnd*>(window);
    }
    if (!frame) return keys;
    const auto find = &impl__FindDefaultAccelerator_CKeyboardManager__SAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCFrameWnd__H_Z;
    if (!find(button.m_nID, &keys, frame, TRUE) && !find(button.m_nID, &keys, frame->GetActiveFrame(), FALSE)) keys.Empty();
    return keys;
}

int TextWidth(HDC dc, const wchar_t* text) {
    CRect bounds(0, 0, 0, 0);
    if (dc && *text) ::DrawTextW(dc, text, -1, bounds, DT_CALCRECT | DT_SINGLELINE);
    return bounds.Width();
}

// Selects a font derived from the current one until the end of the block.
class DerivedFont {
public:
    DerivedFont(HDC dc, const LOGFONTW& font) : dc_(dc), font_(::CreateFontIndirectW(&font)) {
        previous_ = font_ ? ::SelectObject(dc, font_) : nullptr;
    }
    ~DerivedFont() {
        if (previous_) ::SelectObject(dc_, previous_);
        if (font_) ::DeleteObject(font_);
    }
    DerivedFont(const DerivedFont&) = delete;
    DerivedFont& operator=(const DerivedFont&) = delete;

private:
    HDC dc_;
    HFONT font_;
    HGDIOBJ previous_;
};

void PaintSubmenuArrow(HDC dc, const CRect& item, int width) {
    LOGFONTW font{};
    font.lfHeight = width;
    font.lfCharSet = SYMBOL_CHARSET;
    wcscpy_s(font.lfFaceName, L"Marlett");
    const DerivedFont marlett(dc, font);
    const bool mirrored = ::GetLayout(dc) & LAYOUT_RTL;
    CRect arrow = item;
    arrow.left = item.right - width;
    ::DrawTextW(dc, mirrored ? L"3" : L"4", 1, arrow, DT_SINGLELINE | DT_VCENTER);
}

void PaintLabel(HDC dc, const CString& label, const CRect& text, int arrowWidth, UINT prefix) {
    const wchar_t* caption = label.GetString();
    const wchar_t* tab = std::wcschr(caption, L'\t');
    const int length = tab ? static_cast<int>(tab - caption) : label.GetLength();
    CRect bounds = text;
    ::DrawTextW(dc, caption, length, bounds, DT_SINGLELINE | DT_VCENTER | prefix);
    if (!tab) return;
    bounds.right = text.right - arrowWidth;
    ::DrawTextW(dc, tab + 1, -1, bounds, DT_SINGLELINE | DT_VCENTER | DT_RIGHT);
}
}

// The label is a column of its own right of the column for the images. Its shortcut ends before the
// column for the arrows of submenus.
void CMFCToolBarMenuButton::DrawMenuItem(CDC* dc, const CRect& bounds, CMFCToolBarImages* images,
                                        BOOL customize, BOOL hot, BOOL grayDisabled, BOOL contentOnly) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    auto* manager = CMFCVisualManager::GetInstance();
    if (!hdc || !manager || !m_bVisible || m_bIsHidden || (m_nStyle & TBSTYLE_SEP)) return;

    const bool disabled = !customize && (m_nStyle & DisabledItem);
    const bool checked = m_nStyle & CheckedItem;
    const bool wholeItem = manager->IsHighlightWholeMenuItem() != FALSE;
    COLORREF color = manager->GetMenuItemTextColor(this, hot, disabled);
    if (hot && wholeItem && !contentOnly) {
        color = manager->GetHighlightedMenuItemTextColor(this);
        manager->OnHighlightMenuItem(dc, this, bounds, color);
    }

    const int margin = manager->GetMenuImageMargin();
    const CSize cell = MenuImageSize(images);
    const int left = bounds.left + margin - 1;
    const CRect frame(left, bounds.top + 1, left + cell.cx + 2 * ImageMargin, bounds.bottom - margin + 1);
    const CSize imageArea(cell.cx, (std::min)(int(cell.cy), frame.Height()));
    CRect glyph(CPoint(frame.left + ImageMargin, frame.top + (frame.Height() - imageArea.cy) / 2), imageArea);

    if (!contentOnly && (checked || !wholeItem)) {
        const auto state = hot ? CMFCVisualManager::ButtonsIsHighlighted
                               : checked ? CMFCVisualManager::ButtonsIsPressed : CMFCVisualManager::ButtonsIsRegular;
        manager->OnFillButtonInterior(dc, this, frame, state);
        if (checked) manager->OnDrawButtonBorder(dc, this, frame, CMFCVisualManager::ButtonsIsPressed);
    }
    const int index = GetImage();
    const bool hasImage = images && index >= 0 && index < images->GetCount();
    const bool drawnByFrame = m_pWndParent && m_pWndParent->GetSafeHwnd() &&
        (!hasImage || impl__m_bAlwaysCallOwnerDraw_CMFCToolBarMenuButton__2HA) &&
        openmfc::detail::menu::Frame(*m_pWndParent).DrawImage(dc, *this, glyph);
    if (!drawnByFrame && hasImage) {
        if (disabled && grayDisabled) images->Draw(dc, glyph.left, glyph.top, index, FALSE, TRUE);
        else images->DrawEx(dc, glyph, index, 1, 1);
    } else if (!drawnByFrame && checked && !contentOnly) {
        manager->OnDrawMenuCheck(dc, this, frame, hot, m_bIsRadio);
    }
    if (hot && !wholeItem && !contentOnly) {
        CRect highlight(bounds.left + 1, bounds.top + 1, bounds.right - 1, bounds.bottom - 1);
        if (hasImage || drawnByFrame || checked) highlight.left = frame.right + ImageMargin + 1;
        manager->OnHighlightMenuItem(dc, this, highlight, color);
    }

    const int saved = ::SaveDC(hdc);
    ::SetBkMode(hdc, TRANSPARENT);
    CRect text = bounds;
    text.left += cell.cx + 2 * margin + LabelMargin;
    const int arrowWidth = SubmenuArrowWidth();
    const UINT prefix = m_nStyle & TBSTYLE_NOPREFIX ? DT_NOPREFIX : 0;
    const auto paint = [&] {
        if (!m_strText.IsEmpty()) PaintLabel(hdc, m_strText, text, arrowWidth, prefix);
        if (OpensMenu(*this)) PaintSubmenuArrow(hdc, bounds, arrowWidth);
    };
    const auto* bar = MenuBarAround(*this);
    LOGFONTW font{};
    ::GetObjectW(::GetCurrentObject(hdc, OBJ_FONT), sizeof(font), &font);
    if (m_bDefault || (bar && m_nID && bar->m_uiDefaultMenuCmdId == m_nID)) font.lfWeight = FW_BOLD;
    const DerivedFont labelFont(hdc, font);
    if (disabled && !hot && !wholeItem) {
        // Disabled labels are engraved.
        ::SetTextColor(hdc, ::GetSysColor(COLOR_BTNHILIGHT));
        text.OffsetRect(1, 1);
        if (!m_strText.IsEmpty()) PaintLabel(hdc, m_strText, text, arrowWidth, prefix);
        text.OffsetRect(-1, -1);
    }
    ::SetTextColor(hdc, color);
    paint();
    ::RestoreDC(hdc, saved);
}

// Symbol: ?DrawMenuItem@CMFCToolBarMenuButton@@IEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHH@Z
extern "C" void MS_ABI impl__DrawMenuItem_CMFCToolBarMenuButton__IEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHH_Z(
    CMFCToolBarMenuButton* button, CDC* dc, const CRect* bounds, CMFCToolBarImages* images,
    BOOL customize, BOOL hot, BOOL grayDisabled, BOOL contentOnly)
{
    if (button && bounds) button->DrawMenuItem(dc, *bounds, images, customize, hot, grayDisabled, contentOnly);
}

// Symbol: ?GetImageRect@CMFCToolBarMenuButton@@QEAAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetImageRect_CMFCToolBarMenuButton__QEAAXAEAVCRect___Z(CMFCToolBarMenuButton* pThis, CRect* pRectImage) {
    if (!pThis || !pRectImage) return;
    *pRectImage = pThis->m_rect;
    pRectImage->left += ImageMargin;
    pRectImage->right = pRectImage->left + MenuImageSize().cx + ImageMargin;
}

// Symbol: ?GetTextHorzOffsets@CMFCToolBarMenuButton@@KAXAEAH0@Z
extern "C" void MS_ABI impl__GetTextHorzOffsets_CMFCToolBarMenuButton__KAXAEAH0_Z(int* pxOffsetLeft, int* pxOffsetRight) {
    if (pxOffsetLeft) *pxOffsetLeft = LabelOffsetLeft;
    if (pxOffsetRight) *pxOffsetRight = LabelOffsetRight;
}

// Symbol: ?OnBeforeDrag@CMFCToolBarMenuButton@@UEBAHXZ
extern "C" int MS_ABI impl__OnBeforeDrag_CMFCToolBarMenuButton__UEBAHXZ(const CMFCToolBarMenuButton* button)
{
    if (button) {
        if (auto* popup = button->GetOpenPopup()) ::SendMessageW(popup->GetSafeHwnd(), WM_CLOSE, 0, 0);
    }
    return TRUE;
}

SIZE CMFCToolBarMenuButton::OnCalculateSize(CDC* dc, const CSize& defaultSize, BOOL horizontal) {
    m_bHorz = horizontal;
    if (!m_bVisible || m_bIsHidden || (m_nStyle & TBSTYLE_SEP))
        return CMFCToolBarButton::OnCalculateSize(dc, defaultSize, horizontal);

    if (!m_bMenuMode) {
        SIZE size = CMFCToolBarButton::OnCalculateSize(dc, defaultSize, horizontal);
        const int extra = 2 * ManagerImageMargin() + (m_bDrawDownArrow ? ToolbarArrowWidth() : 0);
        (horizontal ? size.cx : size.cy) += extra;
        return size;
    }

    if (const int tab = m_strText.Find(L'\t'); tab >= 0) m_strText = m_strText.Left(tab);
    const CString shortcut = ShortcutOf(*this);
    if (!shortcut.IsEmpty()) m_strText += CString(L"\t") + shortcut;
    SIZE size = CMFCToolBarButton::OnCalculateSize(dc, defaultSize, horizontal);
    size.cx += defaultSize.cx + LabelOffsetLeft + LabelOffsetRight + ImageMargin;
    if (!shortcut.IsEmpty()) size.cx += LabelOffsetLeft + TextWidth(dc ? dc->GetSafeHdc() : nullptr, shortcut);
    // All items of a menu have the same height.
    if (const auto* bar = MenuBarAround(*this)) size.cy = bar->GetRowHeight();
    return size;
}

// Symbol: ?OnCalculateSize@CMFCToolBarMenuButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCToolBarMenuButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CMFCToolBarMenuButton* button, SIZE* result, CDC* dc, const CSize* defaultSize, BOOL horizontal)
{
    if (result) *result = button && defaultSize ? button->CMFCToolBarMenuButton::OnCalculateSize(dc, *defaultSize, horizontal) : SIZE{};
    return result;
}

CMFCPopupMenu* CMFCToolBarMenuButton::GetOpenPopup() const {
    auto* popup = m_pPopupMenu;
    return popup && ::IsWindow(popup->GetSafeHwnd()) ? popup : nullptr;
}

void CMFCToolBarMenuButton::OnPopupClosed(const CMFCPopupMenu* popup, HWND parent) {
    if (m_pPopupMenu != popup) return;
    m_pPopupMenu = nullptr;
    m_bToBeClosed = FALSE;
    if (parent) ::InvalidateRect(parent, m_rect, FALSE);
}

// Symbol: ?OnCancelMode@CMFCToolBarMenuButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ(CMFCToolBarMenuButton* button) {
    auto* popup = button ? button->GetOpenPopup() : nullptr;
    if (!popup || button->m_bToBeClosed || popup->InCommand()) return;
    button->m_bToBeClosed = TRUE;
    impl__CollapseSubmenus_CMFCPopupMenu__IEAAXXZ(popup);
    popup->SaveState();
    popup->CloseMenu(FALSE);
}

// Symbol: ?OnChangeParentWnd@CMFCToolBarMenuButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarMenuButton__UEAAXPEAVCWnd___Z(CMFCToolBarMenuButton* pThis, CWnd* pWndParent) {
    if (!pThis) return;
    pThis->CMFCToolBarButton::OnChangeParentWnd(pWndParent);
    if (pWndParent) {
        pThis->m_bMenuMode = pWndParent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar));
        pThis->m_bDrawDownArrow = !pThis->m_bMenuMode && (!pThis->m_nID || !pThis->m_listCommands.IsEmpty());
        if (pWndParent->IsKindOf(RUNTIME_CLASS(CMFCMenuBar))) {
            pThis->m_bText = TRUE;
            pThis->m_bImage = FALSE;
        } else if (pThis->m_bMenuMode) {
            pThis->m_bText = TRUE;
        }
    }
    pThis->m_pWndParent = pWndParent;
}

// A click on the button of an open menu closes it.
BOOL CMFCToolBarMenuButton::ClickMenu(CWnd* parent, const POINT* clientPoint) {
    if (!parent || !m_bVisible || m_bIsHidden || (m_nStyle & TBSTYLE_SEP)) return FALSE;
    if (!OpensMenu(*this) && !HasButton()) return FALSE;
    if (HasButton() && !m_bMenuOnly && clientPoint && !m_rectArrow.IsRectEmpty() && !m_rectArrow.PtInRect(*clientPoint) &&
        m_rect.PtInRect(*clientPoint)) {
        m_bClickedOnMenu = FALSE;
        return FALSE;
    }
    if (auto* popup = GetOpenPopup()) {
        ::SendMessageW(popup->GetSafeHwnd(), WM_CLOSE, 0, 0);
        return TRUE;
    }
    if (!OpenPopupMenu(parent)) return FALSE;
    m_bClickedOnMenu = clientPoint != nullptr;
    return TRUE;
}

// Symbol: ?OnClick@CMFCToolBarMenuButton@@UEAAHPEAVCWnd@@H@Z
extern "C" int MS_ABI impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z(
    CMFCToolBarMenuButton* button, CWnd* parent, int delay) {
    if (!button || !parent) return FALSE;
    if (!OpensMenu(*button) && !button->HasButton()) return FALSE;
    if (delay && parent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar)) && !button->GetOpenPopup()) {
        impl__StartPopupMenuTimer_CMFCPopupMenuBar__QEAAXPEAVCMFCToolBarMenuButton__H_Z(
            static_cast<CMFCPopupMenuBar*>(parent), button, 1);
        return TRUE;
    }
    POINT point{};
    ::GetCursorPos(&point);
    ::ScreenToClient(parent->GetSafeHwnd(), &point);
    return button->ClickMenu(parent, delay ? nullptr : &point);
}

void CMFCToolBarMenuButton::OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images,
                                  BOOL horizontal, BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled) {
    if (m_bMenuMode) {
        DrawMenuItem(dc, bounds, images, customize, hot, grayDisabled, FALSE);
        return;
    }
    auto* manager = CMFCVisualManager::GetInstance();
    if (!dc || !dc->GetSafeHdc() || !manager || !m_bVisible || m_bIsHidden || bounds.IsRectEmpty()) return;
    hot = hot || GetOpenPopup();

    CRect button = bounds;
    m_rectArrow = bounds;
    if (m_bDrawDownArrow) {
        const int margin = manager->GetMenuImageMargin();
        if (horizontal) button.right = m_rectArrow.left = bounds.right - ToolbarArrowWidth() - margin - 1;
        else button.bottom = m_rectArrow.top = bounds.bottom - ToolbarArrowWidth() - margin - ImageMargin - 1;
    }
    CMFCToolBarButton::OnDraw(dc, button, images, horizontal, customize, hot, FALSE, grayDisabled);
    if (!m_bDrawDownArrow) button = bounds;

    const bool disabled = !customize && (m_nStyle & DisabledItem);
    if (m_bDrawDownArrow) {
        enum { ArrowDown = 0, ArrowRight = 1 };   // CMenuImages::IdArrowDown, IdArrowRight
        enum { Black = 0, Gray = 1 };             // CMenuImages::ImageBlack, ImageGray
        const CSize original(0, 0);
        const bool sideways = horizontal && m_bShowAtRightSide;
        impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
            dc, sideways ? ArrowRight : ArrowDown, &m_rectArrow, disabled ? Gray : Black, &original);
    }
    if (drawBorder && !disabled) {
        const bool pressed = m_nStyle & CheckedItem;
        if (hot || pressed)
            manager->OnDrawButtonBorder(dc, this, bounds, pressed ? CMFCVisualManager::ButtonsIsPressed
                                                                  : CMFCVisualManager::ButtonsIsHighlighted);
    }
}

// Symbol: ?OnDraw@CMFCToolBarMenuButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCToolBarMenuButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCToolBarMenuButton* button, CDC* dc, const CRect* bounds, CMFCToolBarImages* images,
    BOOL horizontal, BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled)
{
    if (button && bounds) button->CMFCToolBarMenuButton::OnDraw(dc, *bounds, images, horizontal, customize, hot, drawBorder, grayDisabled);
}

// Symbol: ?OnDrawOnCustomizeList@CMFCToolBarMenuButton@@UEAAHPEAVCDC@@AEBVCRect@@H@Z
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBarMenuButton* button, CDC* dc, const CRect* bounds, BOOL selected) {
    if (!button || !dc || !dc->GetSafeHdc() || !bounds || bounds->IsRectEmpty()) return 0;
    if (!OpensMenu(*button) && !button->HasButton())
        return button->CMFCToolBarButton::OnDrawOnCustomizeList(dc, *bounds, selected);
    CRect content = *bounds, arrow = *bounds;
    content.right = arrow.left = bounds->right - bounds->Height();
    button->CMFCToolBarButton::OnDrawOnCustomizeList(dc, content, selected);
    CMFCVisualManager::GetInstance()->OnDrawMenuArrowOnCustomizeList(dc, arrow, selected);
    return bounds->Width();
}

BOOL CMFCToolBarMenuButton::OpenPopupMenu(CWnd* parent) {
    if (!parent) parent = m_pWndParent;
    if (!parent) AfxThrowInvalidArgException();
    const HWND window = parent->GetSafeHwnd();
    if (!window || GetOpenPopup()) return FALSE;
    auto* customize = openmfc::detail::cmfccustomizebutton::AsCustomizeButton(this);
    auto* color = IsKindOf(&classCMFCColorMenuButton) ? static_cast<CMFCColorMenuButton*>(this) : nullptr;
    if (!customize && !color && !HasButton() && !OpensMenu(*this) && !IsEmptyMenuAllowed()) return FALSE;
    CRect anchor = m_rect;
    if (anchor.IsRectEmpty()) ::GetClientRect(window, anchor);
    ::MapWindowPoints(window, nullptr, reinterpret_cast<POINT*>(&anchor), 2);

    if (color) {
        auto popup = std::unique_ptr<CMFCColorPopupMenu>(static_cast<CMFCColorPopupMenu*>(color->CreatePopupMenu()));
        if (!popup || !popup->Open(*parent, CPoint(anchor.left, anchor.bottom))) return FALSE;
        auto* bar = &popup->m_wndColorBar;
        m_pPopupMenu = popup.release();
        ::InvalidateRect(window, m_rect, FALSE);
        ::SetFocus(bar->GetSafeHwnd());
        return TRUE;
    }

    openmfc::detail::TearOffMenuHandle menu(customize ? nullptr : CreateMenu());
    auto* popup = CreatePopupMenu();
    if (!popup) return FALSE;
    const bool sideways = parent->IsKindOf(RUNTIME_CLASS(CMFCMenuBar)) && !static_cast<CMFCMenuBar*>(parent)->IsHorizontal();
    m_pPopupMenu = popup;
    // The popup owns its menu. It deletes itself with its window.
    if (!popup->CreateForButton(parent, anchor, menu.release(), this, !sideways)) {
        if (g_popupMenuStates.count(popup)) delete popup;
        m_pPopupMenu = nullptr;
        return FALSE;
    }
    m_bToBeClosed = FALSE;
    OnAfterCreatePopupMenu();
    ::InvalidateRect(window, m_rect, FALSE);
    return TRUE;
}

// Symbol: ?OpenPopupMenu@CMFCToolBarMenuButton@@UEAAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__OpenPopupMenu_CMFCToolBarMenuButton__UEAAHPEAVCWnd___Z(
    CMFCToolBarMenuButton* button, CWnd* parent)
{
    return button ? button->CMFCToolBarMenuButton::OpenPopupMenu(parent) : FALSE;
}

// Commands get back their label, which a toolbar shows without an image.
// Symbol: ?ResetImageToDefault@CMFCToolBarMenuButton@@UEAAXXZ
extern "C" void MS_ABI impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ(CMFCToolBarMenuButton* pThis) {
    if (!pThis || !pThis->m_nID || pThis->m_nID == NoCommand) return;
    pThis->m_bText = TRUE;
    pThis->m_bImage = FALSE;
}

// Symbol: ?SaveBarState@CMFCToolBarMenuButton@@UEAAXXZ
extern "C" void MS_ABI impl__SaveBarState_CMFCToolBarMenuButton__UEAAXXZ(CMFCToolBarMenuButton* pThis) {
    if (auto* popup = pThis ? MenuAround(*pThis) : nullptr) popup->SaveState();
}

// Command objects follow the three scalar menu attributes in the archive.
void CMFCToolBarMenuButton::Serialize(CArchive& archive) {
    if (archive.IsStoring()) {
        CMFCToolBarButton::Serialize(archive);
        archive << GetTearOff() << m_bMenuPaletteMode << m_nPaletteRows;
        archive.WriteCount(m_listCommands.GetCount());
        auto pos = m_listCommands.GetHeadPosition();
        while (pos != nullptr) archive.WriteObjectValue(*m_listCommands.GetNext(pos));
        return;
    }

    CMFCToolBarButton base;
    base.CopyFrom(*this);
    base.Serialize(archive);
    UINT tearOff = 0;
    BOOL palette = FALSE;
    int paletteRows = 0;
    archive >> tearOff >> palette >> paletteRows;
    const auto count = archive.ReadCount();
    if (count > 65535) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
    std::vector<MenuCommand> commands;
    commands.reserve(static_cast<size_t>(count));
    for (ULONGLONG i = 0; i < count; ++i) {
        MenuCommand command(static_cast<CMFCToolBarButton*>(archive.ReadObjectValue(RUNTIME_CLASS(CMFCToolBarButton))));
        if (!command) AfxThrowArchiveException(CArchiveException::badIndex, nullptr);
        commands.push_back(std::move(command));
    }
    ReplaceCommands(*this, commands);
    CMFCToolBarButton::CopyFrom(base);
    SetTearOff(tearOff);
    m_bMenuPaletteMode = palette;
    m_nPaletteRows = paletteRows;
}

// Symbol: ?Serialize@CMFCToolBarMenuButton@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCToolBarMenuButton__UEAAXAEAVCArchive___Z(
    CMFCToolBarMenuButton* button, CArchive* archive)
{
    if (button && archive) button->CMFCToolBarMenuButton::Serialize(*archive);
}

// Symbol: ?SetACCData@CMFCToolBarMenuButton@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCToolBarMenuButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCToolBarMenuButton* pThis, CWnd* pParent, CAccessibilityData* pData) {
    if (!pThis || !pData ||
        !impl__SetACCData_CMFCToolBarButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(pThis, pParent, pData)) return FALSE;
    pData->m_nAccRole = ROLE_SYSTEM_MENUITEM;
    pData->m_strAccHelp = L"CMFCToolBarMenuButton";
    pData->m_strAccDefAction = pThis->m_bMenuMode ? L"Execute" : L"Open";
    return TRUE;
}

// Symbol: ?SetMenuPaletteMode@CMFCToolBarMenuButton@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetMenuPaletteMode_CMFCToolBarMenuButton__QEAAXHH_Z(CMFCToolBarMenuButton* pThis, int bMenuPaletteMode, int nPaletteRows) {
    if (!pThis) return;
    pThis->m_bMenuPaletteMode = bMenuPaletteMode;
    pThis->m_nPaletteRows = nPaletteRows;
}

// Symbol: ?SetRadio@CMFCToolBarMenuButton@@UEAAXXZ
extern "C" void MS_ABI impl__SetRadio_CMFCToolBarMenuButton__UEAAXXZ(CMFCToolBarMenuButton* pThis) {
    if (!pThis) return;
    pThis->m_bIsRadio = TRUE;
    if (pThis->m_pWndParent && pThis->m_pWndParent->GetSafeHwnd())
        ::InvalidateRect(pThis->m_pWndParent->GetSafeHwnd(), pThis->m_rect, FALSE);
}

bool CMFCToolBarMenuButton::IsMenuPaletteMode() const { return m_bMenuPaletteMode != FALSE; }
UINT CMFCToolBarMenuButton::GetTearOff() const {
    return m_uiTearOffBarID;
}
void CMFCToolBarMenuButton::SetTearOff(UINT id) {
    const UINT oldID = GetTearOff();
    if (oldID == id) return;
    openmfc::detail::RetainTearOffID(oldID, false);
    m_uiTearOffBarID = id;
    openmfc::detail::RetainTearOffID(id, true);
}
// Symbol: ?SetTearOff@CMFCToolBarMenuButton@@UEAAXI@Z
extern "C" void MS_ABI impl__SetTearOff_CMFCToolBarMenuButton__UEAAXI_Z(CMFCToolBarMenuButton* button, UINT id) {
    if (button) button->CMFCToolBarMenuButton::SetTearOff(id);
}

BOOL CMFCToolBarMenuButton::OnClick(CWnd* parent, BOOL delay) {
    return impl__OnClick_CMFCToolBarMenuButton__UEAAHPEAVCWnd__H_Z(this, parent, delay);
}
void CMFCToolBarMenuButton::OnChangeParentWnd(CWnd* parent) {
    impl__OnChangeParentWnd_CMFCToolBarMenuButton__UEAAXPEAVCWnd___Z(this, parent);
}
void CMFCToolBarMenuButton::OnCancelMode() {
    impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ(this);
}
int CMFCToolBarMenuButton::OnDrawOnCustomizeList(CDC* dc, const CRect& bounds, BOOL selected) {
    return impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z(this, dc, &bounds, selected);
}
CMFCPopupMenu* CMFCToolBarMenuButton::CreatePopupMenu() {
    return new CMFCPopupMenu;
}
BOOL CMFCToolBarMenuButton::OnBeforeDrag() const {
    return impl__OnBeforeDrag_CMFCToolBarMenuButton__UEBAHXZ(this);
}
void CMFCToolBarMenuButton::SaveBarState() {
    impl__SaveBarState_CMFCToolBarMenuButton__UEAAXXZ(this);
}
void CMFCToolBarMenuButton::SetRadio() {
    impl__SetRadio_CMFCToolBarMenuButton__UEAAXXZ(this);
}
void CMFCToolBarMenuButton::ResetImageToDefault() {
    impl__ResetImageToDefault_CMFCToolBarMenuButton__UEAAXXZ(this);
}
BOOL CMFCToolBarMenuButton::SetACCData(CWnd* parent, CAccessibilityData& data) {
    return impl__SetACCData_CMFCToolBarMenuButton__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, &data);
}
