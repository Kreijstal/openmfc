// CMFCPopupMenuBar: the toolbar that shows the items of a popup menu.

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/VirtualCall.h"
#include <cstdint>
#include <cstdlib>
#include <cwctype>
#include <memory>
#include <oleacc.h>
#include <utility>

extern "C" {
extern std::uint32_t impl__m_uiPopupTimerDelay_CMFCPopupMenuBar__1IA;
extern std::int32_t impl__m_nLastCommandIndex_CMFCPopupMenuBar__1HA;
extern std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern std::int32_t impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA;
extern unsigned char impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A[80];
extern void* impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA;
extern void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern CMenuHash impl__afxMenuHash__3VCMenuHash__A;
extern openmfc::detail::ButtonIndexMap impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A;

LRESULT MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd*);
CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
void MS_ABI impl__AFXPlaySystemSound__YAXH_Z(int);
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCShowAllButton__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ();
BOOL MS_ABI impl__InvokeCommand_CMFCCustomizeButton__UEAAHPEAVCMFCPopupMenuBar__PEBVCMFCToolBarButton___Z(
    CMFCToolBarButton*, CMFCPopupMenuBar*, const CMFCToolBarButton*);
void MS_ABI impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(CMFCRibbonBaseElement*, CMFCPopupMenu*);
void* MS_ABI impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
int MS_ABI impl__GetCmdImage_CCommandManager__QEBAHIH_Z(const void*, UINT, BOOL);
void MS_ABI impl__EnableMenuItemImage_CCommandManager__QEAAXIHH_Z(void*, UINT, BOOL, int);
void MS_ABI impl__AddCmd_CMFCCmdUsageCount__QEAAXI_Z(void*, UINT);

CMFCPopupMenu* MS_ABI impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(const void*);
CMFCToolBar* MS_ABI impl__GetParentToolBar_CMFCPopupMenu__QEBAPEAVCMFCToolBar__XZ(const void*);

int MS_ABI impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCToolBar*, LPCREATESTRUCTW);
void MS_ABI impl__OnDestroy_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
void MS_ABI impl__OnLButtonDblClk_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar*, UINT, CPoint);
void MS_ABI impl__OnLButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar*, UINT, CPoint);
void MS_ABI impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar*, UINT, CPoint);
void MS_ABI impl__OnMouseMove_CMFCToolBar__IEAAXIVCPoint___Z(CMFCToolBar*, UINT, CPoint);
void MS_ABI impl__OnToolbarAppearance_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
void MS_ABI impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
CMFCToolBarButton* MS_ABI impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(CMFCToolBar*, int);
CMFCToolBarMenuButton* MS_ABI impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(const CMFCToolBar*, int*);
int MS_ABI impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(const CMFCToolBar*, const CMFCToolBarButton*);
CSize* MS_ABI impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(CSize*);
int MS_ABI impl__IsCommandRarelyUsed_CMFCToolBar__SAHI_Z(UINT);

void MS_ABI impl__StartPopupMenuTimer_CMFCPopupMenuBar__QEAAXPEAVCMFCToolBarMenuButton__H_Z(
    CMFCPopupMenuBar*, CMFCToolBarMenuButton*, int);
}

BOOL OpenMfcMenuItemWithoutImage(UINT command);

namespace {
constexpr UINT_PTR OpenSubmenuTimer = 0xec17;
constexpr UINT_PTR CloseSubmenuTimer = 0xec18;
constexpr UINT_PTR ReportHotItemTimer = 0xec07;
constexpr UINT ReportHotItemDelay = 500;

constexpr UINT SetMessageString = 0x0362;   // WM_SETMESSAGESTRING of afxpriv.h
constexpr UINT IdleMessage = 0xe001;        // AFX_IDS_IDLEMESSAGE
constexpr UINT FirstSystemCommand = 0xf000;
constexpr UINT ToolbarImage = 0x4212;       // ID_AFXBARRES_TOOLBAR_...
constexpr UINT ToolbarText = 0x4213;
constexpr UINT ToolbarImageAndText = 0x4214;

constexpr UINT NoCommand = UINT(-1);
constexpr UINT ColumnBreak = 0x20000000;    // AFX_TBBS_BREAK
constexpr UINT DisabledItem = UINT(TBSTATE_ENABLED) << 16;   // TBBS_DISABLED
constexpr int SeparatorHeight = 8;
constexpr int SeparatorMargin = 9;
constexpr int DropMarkerHeight = 6;

bool IsSeparatorItem(const CMFCToolBarButton& button) { return button.m_nStyle & TBSTYLE_SEP; }
bool IsCustomizing() { return impl__m_bCustomizeMode_CMFCToolBar__1HA != FALSE; }

CSize MenuImageSize() {
    CSize size;
    impl__GetMenuImageSize_CMFCToolBar__SA_AVCSize__XZ(&size);
    return size;
}

CMFCToolBarMenuButton* AsMenuItem(CMFCToolBarButton* button) {
    return button && button->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))
        ? static_cast<CMFCToolBarMenuButton*>(button) : nullptr;
}

bool OpensSubmenu(const CMFCToolBarMenuButton& item) {
    return !item.m_nID || item.m_nID == NoCommand || !item.m_listCommands.IsEmpty();
}

CMFCPopupMenu* PopupOf(const CMFCPopupMenuBar& bar) {
    auto* parent = bar.m_hWnd ? static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(bar.m_hWnd))) : nullptr;
    return parent && parent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu)) ? static_cast<CMFCPopupMenu*>(parent) : nullptr;
}

CMFCPopupMenu* ParentOf(const CMFCPopupMenu& popup) {
    return impl__GetParentPopupMenu_CMFCPopupMenu__QEBAPEAV1_XZ(&popup);
}

int IndexOf(const CMFCPopupMenuBar& bar, const CMFCToolBarButton* button) {
    return button ? impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(&bar, button) : -1;
}

CPoint CursorIn(const CMFCPopupMenuBar& bar) {
    POINT cursor{};
    ::GetCursorPos(&cursor);
    ::ScreenToClient(bar.m_hWnd, &cursor);
    return CPoint(cursor);
}

bool ContainsPoint(const CMFCPopupMenuBar& bar, CPoint client) {
    RECT bounds{};
    return ::GetClientRect(bar.m_hWnd, &bounds) && ::PtInRect(&bounds, client);
}

void Highlight(CMFCPopupMenuBar& bar, int index) {
    const int previous = bar.m_iHighlighted;
    if (previous == index) return;
    bar.m_iHighlighted = index;
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(&bar, previous);
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(&bar, index);
    if (bar.m_hWnd) ::UpdateWindow(bar.m_hWnd);
}

UINT Mnemonic(const CString& label) {
    for (const wchar_t* c = label.GetString(); *c; ++c) {
        if (*c != L'&') continue;
        ++c;
        if (!*c) break;
        if (*c != L'&') return static_cast<UINT>(std::towupper(*c));
    }
    return 0;
}

CMFCToolBarButton* FindMnemonic(const CMFCPopupMenuBar& bar, UINT key) {
    using Keys = openmfc::detail::MenuMap<UINT, CMFCToolBarButton*>;
    static_assert(sizeof(Keys) == sizeof(bar.m_AccelKeys));
    CMFCToolBarButton* found = nullptr;
    reinterpret_cast<const Keys&>(bar.m_AccelKeys).ForEach([&](UINT candidate, CMFCToolBarButton* button) {
        if (candidate == key) found = button;
    });
    return found;
}

UINT SubmenuDelay() {
    auto& delay = impl__m_uiPopupTimerDelay_CMFCPopupMenuBar__1IA;
    if (delay == UINT(-1)) {
        DWORD system = 0;
        delay = ::SystemParametersInfoW(SPI_GETMENUSHOWDELAY, 0, &system, 0) ? system : 400;
    }
    return delay;
}
}

// Contents

CMFCPopupMenuBar::CMFCPopupMenuBar() {
    m_bMenuMode = TRUE;
}
CMFCPopupMenuBar::~CMFCPopupMenuBar() = default;

BOOL CMFCPopupMenuBar::ImportFromMenu(HMENU menu, BOOL showAll) {
    m_pDelayedPopupMenuButton = m_pDelayedClosePopupMenuButton = nullptr;
    RemoveAllButtons();
    m_HiddenItemsAccel.Clear();
    m_bAreAllCommandsShown = TRUE;
    if (!::IsMenu(menu)) return FALSE;

    // The window that opens a menu brings its items up to date, as before any other menu.
    // The menu of a menu bar asks its frame.
    const auto* popup = PopupOf(*this);
    const auto state = popup && !popup->m_pParentBtn ? g_popupMenuStates.find(popup) : g_popupMenuStates.end();
    const auto* opener = state != g_popupMenuStates.end() ? state->second.parent : nullptr;
    auto* frame = static_cast<CFrameWnd*>(impl__g_pTopLevelFrame__3PEAVCFrameWnd__EA);
    if (!frame && m_hWnd) frame = impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(this);
    if (auto* window = frame ? nullptr : AfxGetMainWnd(); window && window->IsKindOf(RUNTIME_CLASS(CFrameWnd)))
        frame = static_cast<CFrameWnd*>(window);
    if (const HWND window = opener && opener->m_hWnd ? opener->m_hWnd : frame ? frame->GetSafeHwnd() : nullptr)
        ::SendMessageW(window, WM_INITMENUPOPUP, reinterpret_cast<WPARAM>(menu), 0);

    m_uiDefaultMenuCmdId = ::GetMenuDefaultItem(menu, FALSE, GMDI_USEDISABLED);
    const bool hideRare = !showAll && !IsCustomizing() && impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA;
    bool separator = false;
    const int count = ::GetMenuItemCount(menu);
    for (int i = 0; i < count; ++i) {
        const UINT state = ::GetMenuState(menu, i, MF_BYPOSITION);
        if (state == UINT(-1)) continue;
        // The state of a submenu has its number of items in the high byte.
        if (!::GetSubMenu(menu, i) && (state & MF_SEPARATOR) && !(state & (MF_MENUBREAK | MF_MENUBARBREAK))) {
            separator = true;
            continue;
        }
        std::unique_ptr<CMFCToolBarMenuButton> item(
            CreateMenuButtonFromMenu(menu, i, RUNTIME_CLASS(CMFCToolBarMenuButton)));
        if (!item) return FALSE;
        const UINT command = item->m_nID;
        const bool isCommand = command && command != NoCommand;
        if (hideRare && isCommand && impl__IsCommandRarelyUsed_CMFCToolBar__SAHI_Z(command)) {
            m_bAreAllCommandsShown = FALSE;
            if (const UINT key = Mnemonic(item->m_strText)) m_HiddenItemsAccel.Add(key, command);
            continue;
        }
        item->m_bText = TRUE;
        if (isCommand) {
            int image = impl__GetCmdImage_CCommandManager__QEBAHIH_Z(
                impl__GetCmdMgr__YAPEAVCCommandManager__XZ(), command, FALSE);
            if (image < 0) image = impl__m_DefaultImages_CMFCToolBar__1V__CMap_IIHH__A.Lookup(command);
            if (image >= 0) item->SetImage(image);
        }
        // Separators at the start, at the end and after another one are left out.
        if (separator) InsertSeparator(-1);
        separator = false;
        InsertButton(*item, INT_PTR(-1));
    }
    if (m_hWnd) impl__RebuildAccelerationKeys_CMFCToolBar__IEAAXXZ(this);
    return TRUE;
}

HMENU CMFCPopupMenuBar::ExportToMenu() const {
    openmfc::detail::TearOffMenuHandle menu(::CreatePopupMenu());
    if (!menu) return nullptr;
    for (int i = 0; i < GetCount(); ++i) {
        auto* button = GetButton(i);
        if (!button) continue;
        if (IsSeparatorItem(*button)) {
            if (!::AppendMenuW(menu.get(), MF_SEPARATOR, 0, nullptr)) return nullptr;
            continue;
        }
        const auto* item = AsMenuItem(button);
        if (!item) continue;
        if (!OpensSubmenu(*item)) {
            if (!::AppendMenuW(menu.get(), MF_STRING, item->m_nID, item->m_strText)) return nullptr;
            continue;
        }
        openmfc::detail::TearOffMenuHandle submenu(item->CreateMenu());
        if (!submenu) return nullptr;
        CString label = item->m_strText;
        if (const UINT tearOff = item->GetTearOff()) label = openmfc::detail::EncodeTearOffTitle(tearOff, label);
        const UINT flags = MF_POPUP | (item->m_nStyle & ColumnBreak ? MF_MENUBREAK : 0);
        if (!::AppendMenuW(menu.get(), flags, reinterpret_cast<UINT_PTR>(submenu.get()), label)) return nullptr;
        submenu.release();
    }
    if (m_uiDefaultMenuCmdId != NoCommand) ::SetMenuDefaultItem(menu.get(), m_uiDefaultMenuCmdId, FALSE);
    return menu.release();
}

// The original items are only compared by their commands, so they have no labels.
BOOL CMFCPopupMenuBar::BuildOrigItems(UINT resource) {
    while (!m_OrigButtons.IsEmpty()) delete m_OrigButtons.RemoveHead();
    CMenu menu;
    if (!menu.LoadMenu(resource)) return FALSE;
    const HMENU popup = ::GetSubMenu(menu.GetSafeHmenu(), 0);
    if (!popup) return FALSE;
    const int count = ::GetMenuItemCount(popup);
    for (int i = 0; i < count; ++i) {
        const UINT command = ::GetMenuItemID(popup, i);
        std::unique_ptr<CMFCToolBarButton> item;
        if (command == NoCommand) {
            item = std::make_unique<CMFCToolBarMenuButton>(0, ::GetSubMenu(popup, i), -1);
        } else {
            item = std::make_unique<CMFCToolBarButton>(command, -1);
            if (!command) item->m_nStyle = TBSTYLE_SEP;
        }
        item->m_bText = !IsSeparatorItem(*item);
        item->m_bImage = !item->m_bText;
        m_OrigButtons.AddTail(item.get());
        item.release();
    }
    return TRUE;
}

CMFCToolBarMenuButton* CMFCPopupMenuBar::GetMenuItem(int index) const { return AsMenuItem(GetButton(index)); }

// Layout

int CMFCPopupMenuBar::GetGutterWidth() const {
    if (m_bDisableSideBarInXPMode) return 0;
    const auto* manager = CMFCVisualManager::GetInstance();
    const int width = MenuImageSize().cx + 2 * (manager ? manager->GetMenuImageMargin() : 2) + 2;
    const auto* popup = PopupOf(*this);
    constexpr int quickCustomizePane = 0;   // CMFCPopupMenu::QUICK_CUSTOMIZE_PANE
    return popup && popup->m_QuickType == quickCustomizePane ? 2 * width : width;
}

namespace {
// A device context with the font of menus.
class MenuItemDC {
public:
    explicit MenuItemDC(CMFCPopupMenuBar& bar)
        : dc_(bar.m_hWnd ? static_cast<CWnd*>(&bar) : nullptr), normal_(GlobalMenuFont(TRUE).GetSafeHandle()) {
        if (!normal_) normal_ = ::GetStockObject(DEFAULT_GUI_FONT);
        previous_ = ::SelectObject(dc_.GetSafeHdc(), normal_);
    }
    ~MenuItemDC() {
        ::SelectObject(dc_.GetSafeHdc(), previous_);
        if (bold_) ::DeleteObject(bold_);
    }
    MenuItemDC(const MenuItemDC&) = delete;
    MenuItemDC& operator=(const MenuItemDC&) = delete;

    CSize Measure(CMFCToolBarButton& item, bool bold = false) {
        if (bold) ::SelectObject(dc_.GetSafeHdc(), Bold());
        const CSize image = MenuImageSize();
        const SIZE size = item.OnCalculateSize(&dc_, CSize(image.cx + 2, image.cy + 2), TRUE);
        if (bold) ::SelectObject(dc_.GetSafeHdc(), normal_);
        return CSize(size.cx, size.cy);
    }

private:
    HGDIOBJ Bold() {
        LOGFONTW font{};
        if (!bold_ && ::GetObjectW(normal_, sizeof(font), &font)) {
            font.lfWeight = FW_BOLD;
            bold_ = ::CreateFontIndirectW(&font);
        }
        return bold_ ? bold_ : normal_;
    }

    CClientDC dc_;
    HGDIOBJ normal_;
    HGDIOBJ previous_ = nullptr;
    HFONT bold_ = nullptr;
};

bool StartsColumn(const CMFCToolBarButton& item, int index) {
    return index > 0 && (item.m_nStyle & ColumnBreak) && !IsCustomizing();
}
}

// Records the right edges of the columns. One pixel lies between two columns and
// one at each side of the menu.
CSize CMFCPopupMenuBar::CalcSize(BOOL vertical) {
    if (m_bPaletteMode) return CMFCToolBar::CalcSize(vertical);

    MenuItemDC dc(*this);
    m_arColumns.RemoveAll();
    int right = 1, width = 0, height = 0, tallest = 0;
    const int count = GetCount();
    if (!count) {
        width = 50;
        tallest = 20;
    }
    for (int i = 0; i < count; ++i) {
        auto* item = GetButton(i);
        if (!item) continue;
        if (StartsColumn(*item, i)) {
            right += width;
            m_arColumns.Add(right);
            ++right;
            width = height = 0;
        }
        if (IsSeparatorItem(*item)) {
            height += SeparatorHeight;
        } else {
            const CSize size = dc.Measure(*item, item->m_nID && item->m_nID == m_uiDefaultMenuCmdId);
            item->m_bWholeText = m_iMaxWidth <= 0 || size.cx + 2 <= m_iMaxWidth;
            width = (std::max)(width, int(size.cx));
            height += size.cy;
        }
        tallest = (std::max)(tallest, height);
    }
    right += width + 1;
    if (m_iMaxWidth > 0) right = (std::min)(right, m_iMaxWidth);
    right = (std::max)(right, m_iMinWidth);
    m_arColumns.Add(right);
    return CSize(right, tallest + 2);
}

void CMFCPopupMenuBar::AdjustLocations() {
    if (!m_hWnd) return;
    if (m_bPaletteMode) {
        CMFCToolBar::AdjustLocations();
        return;
    }
    RECT client{};
    ::GetClientRect(m_hWnd, &client);
    const int top = 1 - m_iOffset * GetRowHeight();
    const auto columnRight = [&](INT_PTR column) {
        return !IsCustomizing() && column < m_arColumns.GetSize() ? int(m_arColumns[column]) : int(client.right);
    };
    {
        MenuItemDC dc(*this);
        INT_PTR column = 0;
        int left = 0, right = columnRight(0), y = top;
        for (int i = 0; i < GetCount(); ++i) {
            auto* item = GetButton(i);
            if (!item) continue;
            if (StartsColumn(*item, i)) {
                left = right + 1;
                right = columnRight(++column);
                y = top;
            }
            CRect bounds(left, y, right, y + SeparatorHeight);
            if (IsSeparatorItem(*item)) {
                bounds.left += m_xSeparatorOffsetLeft;
                bounds.right -= m_xSeparatorOffsetRight;
            } else {
                bounds.bottom = y + dc.Measure(*item).cy;
            }
            item->m_rect = bounds;
            item->OnMove();
            y = bounds.bottom;
        }
    }
    // A menu that opened below the pointer ignores the release of the button that opened it.
    m_bIsClickOutsideItem = HitTest(CursorIn(*this)) < 0;
}

void CMFCPopupMenuBar::AdjustLayout() {
    if (!m_hWnd) return;
    AdjustLocations();
    if (IsCustomizing())
        if (auto* popup = PopupOf(*this)) popup->RecalcLayout(TRUE);
    ::RedrawWindow(m_hWnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
}

void CMFCPopupMenuBar::OnCalcSeparatorRect(CMFCToolBarButton* button, CRect& bounds, BOOL) {
    if (button) bounds = button->m_rect;
}

// Painting

void CMFCPopupMenuBar::DrawSeparator(CDC* dc, const CRect& bounds, BOOL) {
    if (auto* manager = CMFCVisualManager::GetInstance()) manager->OnDrawSeparator(dc, this, bounds, FALSE);
}

// Marks neighbouring commands that a menu normally hides as one block.
void CMFCPopupMenuBar::OnFillBackground(CDC* dc) {
    const auto* popup = PopupOf(*this);
    auto* manager = CMFCVisualManager::GetInstance();
    if (!manager || !impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA || !popup || !popup->HideRarelyUsedCommands()) return;

    CRect block;
    bool open = false;
    const auto finish = [&] {
        if (open) manager->OnHighlightRarelyUsedMenuItems(dc, block);
        open = false;
    };
    for (int i = 0; i < GetCount(); ++i) {
        const auto* item = GetButton(i);
        if (!item || IsSeparatorItem(*item)) continue;
        if (!item->m_nID || item->m_nID == NoCommand || !impl__IsCommandRarelyUsed_CMFCToolBar__SAHI_Z(item->m_nID)) {
            finish();
        } else if (open) {
            block.bottom = item->m_rect.bottom;
        } else {
            block = item->m_rect;
            open = true;
        }
    }
    finish();
}

// A horizontal bar of two lines with a small serif at both ends.
void CMFCPopupMenuBar::DrawDragCursor(CDC* dc) {
    const HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || m_rectDrag.IsRectEmpty()) return;
    const HGDIOBJ pen = m_penDrag.GetSafeHandle();
    const HGDIOBJ previous = ::SelectObject(hdc, pen ? pen : ::GetStockObject(BLACK_PEN));
    const auto line = [hdc](int x1, int y1, int x2, int y2) {
        ::MoveToEx(hdc, x1, y1, nullptr);
        ::LineTo(hdc, x2, y2);
    };
    const CRect& mark = m_rectDrag;
    const int middle = mark.CenterPoint().y;
    for (int inset = 0; inset < 2; ++inset) {
        line(mark.left, middle - inset, mark.right, middle - inset);
        line(mark.left + inset, mark.top + inset, mark.left + inset, mark.bottom - inset);
        line(mark.right - 1 - inset, mark.top + inset, mark.right - 1 - inset, mark.bottom - inset);
    }
    ::SelectObject(hdc, previous);
}

// Submenus

void CMFCPopupMenuBar::CloseDelayedSubMenu() {
    auto* closing = std::exchange(m_pDelayedClosePopupMenuButton, nullptr);
    if (!closing) return;
    if (m_hWnd) ::KillTimer(m_hWnd, CloseSubmenuTimer);
    if (IndexOf(*this, closing) >= 0) closing->OnCancelMode();
}

void CMFCPopupMenuBar::RestoreDelayedSubMenu() {
    auto* closing = std::exchange(m_pDelayedClosePopupMenuButton, nullptr);
    if (!closing) return;
    if (m_hWnd) ::KillTimer(m_hWnd, CloseSubmenuTimer);
    const int index = IndexOf(*this, closing);
    if (index < 0 || index == m_iHighlighted) return;
    Highlight(*this, index);
    OnChangeHot(index);
}

// A submenu opens and closes with a delay while the pointer moves over the items.
// While the menu is being edited it happens at once.
void CMFCPopupMenuBar::OnChangeHot(int hot) {
    if (hot < 0 && m_iHot >= 0 && m_hWnd && HitTest(CursorIn(*this)) == m_iHot) {
        m_iHighlighted = m_iHot;
        return;
    }
    if (hot < 0 && m_iHot < 0 && m_hWnd) HitTest(CursorIn(*this));
    m_iHot = hot;

    auto* item = GetMenuItem(hot);
    auto* open = impl__GetDroppedDownMenu_CMFCToolBar__QEBAPEAVCMFCToolBarMenuButton__PEAH_Z(this, nullptr);
    if (open && open == item) {
        m_pDelayedClosePopupMenuButton = nullptr;
        if (m_hWnd) ::KillTimer(m_hWnd, CloseSubmenuTimer);
    } else if (open && IsCustomizing()) {
        open->OnCancelMode();
    } else if (open && open != m_pDelayedClosePopupMenuButton) {
        m_pDelayedClosePopupMenuButton = open;
        if (m_hWnd) ::SetTimer(m_hWnd, CloseSubmenuTimer, SubmenuDelay(), nullptr);
    }
    if (item && item != open && OpensSubmenu(*item)) item->OnClick(this, TRUE);
    if (m_bDropDownListMode)
        if (auto* popup = PopupOf(*this)) popup->OnChangeHot(hot);
}

namespace {
bool PointsAtClosingItem(const CMFCPopupMenuBar& bar) {
    const auto* item = bar.m_pDelayedClosePopupMenuButton;
    return IndexOf(bar, item) >= 0 && item->m_rect.PtInRect(CursorIn(bar));
}

void ShowDelayedSubmenu(CMFCPopupMenuBar& bar) {
    // Back above the item of the open submenu, that one stays.
    if (PointsAtClosingItem(bar)) return;
    auto* item = std::exchange(bar.m_pDelayedPopupMenuButton, nullptr);
    if (!item) return;
    bar.CloseDelayedSubMenu();
    const int index = IndexOf(bar, item);
    if (index >= 0 && index == bar.m_iHighlighted) item->OpenPopupMenu(&bar);
}

void HideDelayedSubmenu(CMFCPopupMenuBar& bar) {
    if (PointsAtClosingItem(bar)) return;
    auto* item = std::exchange(bar.m_pDelayedClosePopupMenuButton, nullptr);
    if (IndexOf(bar, item) >= 0) item->OnCancelMode();
}

void ReportHotItem(CMFCPopupMenuBar& bar) {
    const int index = bar.HitTest(CursorIn(bar));
    if (index >= 0 && index == bar.m_iAccHotItem) bar.AccNotifyObjectFocusEvent(index);
}
}

// Commands

namespace {
HWND CommandWindow(const CMFCPopupMenuBar& bar) {
    const CMFCPopupMenu* popup = PopupOf(bar);
    if (!popup) return bar.m_hWndOwner ? bar.m_hWndOwner : ::GetParent(bar.m_hWnd);
    if (popup->m_pMessageWnd) return popup->m_pMessageWnd->GetSafeHwnd();
    while (const auto* parent = ParentOf(*popup)) popup = parent;
    // The menu of a button sends to the owner of its toolbar, other menus to the window that owns the popup.
    const auto state = g_popupMenuStates.find(popup);
    const HWND window = popup->m_pParentBtn && state != g_popupMenuStates.end() ? state->second.commandWindow : nullptr;
    return window ? window : ::GetParent(popup->GetSafeHwnd());
}

void ShowIdleMessage(HWND window) {
    if (window) ::SendMessageW(window, SetMessageString, IdleMessage, 0);
}

// Closes the menu with the menus it was opened from. Usually this deletes the popup and its bar.
// A bar without a popup is the menu of its frame, which closes instead.
void CloseMenuOf(CMFCPopupMenuBar& bar) {
    auto* popup = PopupOf(bar);
    if (!popup) {
        if (auto* frame = bar.m_hWnd ? bar.GetParentFrame() : nullptr) frame->DestroyWindow();
        return;
    }
    auto* parent = popup->m_bAutoDestroyParent ? ParentOf(*popup) : nullptr;
    const HWND parentWindow = parent ? parent->GetSafeHwnd() : nullptr;
    popup->DestroyWindow();
    if (::IsWindow(parentWindow)) ::SendMessageW(parentWindow, WM_CLOSE, 0, 0);
}

struct ContextMenuResult : CContextMenuManager {
    using CContextMenuManager::m_nLastCommandID;
};

void StoreTrackedCommand(CMFCPopupMenu* popup, UINT command) {
    if (popup) popup->m_nLastCommandID = static_cast<int>(command);
    while (auto* parent = popup ? ParentOf(*popup) : nullptr) popup = parent;
    const auto state = g_popupMenuStates.find(popup);
    if (state != g_popupMenuStates.end() && state->second.trackedCommand) {
        *state->second.trackedCommand = command;
        return;
    }
    auto* app = AfxGetApp();
    if (app && app->IsKindOf(RUNTIME_CLASS(CWinAppEx)))
        if (auto* manager = static_cast<CWinAppEx*>(app)->GetContextMenuManager())
            static_cast<ContextMenuResult*>(manager)->m_nLastCommandID = command;
}

void SendMenuCommand(HWND window, UINT command) {
    const bool isSystemCommand = command >= FirstSystemCommand && command != NoCommand;
    if (!isSystemCommand && command != NoCommand)
        impl__AddCmd_CMFCCmdUsageCount__QEAAXI_Z(impl__m_UsageCount_CMFCToolBar__1VCMFCCmdUsageCount__A, command);
    auto* tools = static_cast<CUserToolsManager*>(impl__afxUserToolsManager__3PEAVCUserToolsManager__EA);
    if (tools && tools->IsUserToolCmd(command) && tools->InvokeTool(command)) return;
    if (::IsWindow(window)) ::PostMessageW(window, isSystemCommand ? WM_SYSCOMMAND : WM_COMMAND, command, 0);
}

// The button of a palette shows the command chosen last.
void UpdatePaletteButton(CMFCToolBarMenuButton& button, UINT command) {
    button.m_nID = command;
    button.SetImage(impl__GetCmdImage_CCommandManager__QEBAHIH_Z(
        impl__GetCmdMgr__YAPEAVCCommandManager__XZ(), command, FALSE));
    if (button.m_pWndParent && button.m_pWndParent->GetSafeHwnd())
        ::InvalidateRect(button.m_pWndParent->GetSafeHwnd(), button.m_rect, TRUE);
}

bool InvokeCustomizeButton(CMFCPopupMenuBar& bar, CMFCToolBarMenuButton* button, const CMFCToolBarButton* item) {
    return button && button->IsKindOf(impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ()) &&
        openmfc::detail::Virtual<65>(
            impl__InvokeCommand_CMFCCustomizeButton__UEAAHPEAVCMFCPopupMenuBar__PEBVCMFCToolBarButton___Z)(
            button, &bar, item);
}

void InvokeCommand(CMFCPopupMenuBar& bar, UINT command, const CMFCToolBarButton* item) {
    impl__m_nLastCommandIndex_CMFCPopupMenuBar__1HA = IndexOf(bar, item);
    const HWND window = CommandWindow(bar);
    ShowIdleMessage(window);

    auto* popup = PopupOf(bar);
    auto* parentButton = popup ? popup->m_pParentBtn : nullptr;
    bool send = false;
    if (bar.m_bDropDownListMode) {
        if (popup) popup->OnChooseItem(command);
    } else if (!InvokeCustomizeButton(bar, parentButton, item)) {
        if (parentButton && bar.m_bPaletteMode) UpdatePaletteButton(*parentButton, command);
        if (command) impl__AFXPlaySystemSound__YAXH_Z(1 /* AFX_SOUND_MENU_COMMAND */);
        if (command && popup && popup->m_pParentRibbonElement)
            impl__SetDroppedDown_CMFCRibbonBaseElement__IEAAXPEAVCMFCPopupMenu___Z(popup->m_pParentRibbonElement, nullptr);
        if (bar.m_bTrackMode) StoreTrackedCommand(popup, command);
        else send = command != 0;
    }
    // Nothing uses the bar after its popup is gone.
    CloseMenuOf(bar);
    if (send) SendMenuCommand(window, command);
}
}

BOOL CMFCPopupMenuBar::OnSendCommand(const CMFCToolBarButton* button) {
    if (!button || button->m_nID == NoCommand || (button->m_nStyle & DisabledItem)) return FALSE;
    if (auto* item = AsMenuItem(const_cast<CMFCToolBarButton*>(button)); item && item->OnClickMenuItem()) return TRUE;
    InvokeCommand(*this, button->m_nID, button);
    return TRUE;
}

// The command of a tracked menu is returned to the caller instead of being sent.
CWnd* CMFCPopupMenuBar::GetCommandTarget() const {
    if (m_bTrackMode) return nullptr;
    auto* popup = PopupOf(*this);
    return popup && popup->m_pMessageWnd ? popup : CMFCToolBar::GetCommandTarget();
}

void CMFCPopupMenuBar::ShowCommandMessageString(UINT command) {
    CMFCToolBar::ShowCommandMessageString(m_bDropDownListMode ? NoCommand : command);
}

BOOL CMFCPopupMenuBar::OnSetDefaultButtonText(CMFCToolBarButton* button) {
    return CMFCToolBar::OnSetDefaultButtonText(button);
}

void CMFCPopupMenuBar::SetButtonStyle(int index, UINT style) {
    auto* button = GetButton(index);
    if (!button || button->m_nStyle == style) return;
    button->m_nStyle = style;
    impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(this, index);
}

// Keyboard

namespace {
// Set while Page Up or Page Down moves over several items. Only the last one is announced.
bool g_pagingItems = false;

void SelectItem(CMFCPopupMenuBar& bar, int index) {
    Highlight(bar, index);
    if (!g_pagingItems) bar.AccNotifyObjectFocusEvent(index);
    const auto* item = bar.GetButton(index);
    if (item && item->m_nID != NoCommand) bar.ShowCommandMessageString(item->m_nID);
}

// Goes to the next item that is not a separator. Menus wrap around, lists stop at the ends.
void StepSelection(CMFCPopupMenuBar& bar, int start, int step) {
    const int count = bar.GetCount();
    int index = start;
    for (int i = 0; i < count; ++i) {
        index += step;
        if (index < 0 || index >= count) {
            if (bar.m_bDropDownListMode) return;
            index = step > 0 ? 0 : count - 1;
        }
        const auto* item = bar.GetButton(index);
        if (!item || IsSeparatorItem(*item)) continue;
        SelectItem(bar, index);
        return;
    }
}

void PageSelection(CMFCPopupMenuBar& bar, UINT key) {
    const int previous = bar.m_iHighlighted;
    g_pagingItems = true;
    for (int i = 0; i < bar.m_nDropDownPageSize; ++i) bar.OnKey(key);
    g_pagingItems = false;
    if (bar.m_iHighlighted != previous) bar.AccNotifyObjectFocusEvent(bar.m_iHighlighted);
}

BOOL ActivateMnemonic(CMFCPopupMenuBar& bar, UINT key) {
    if (IsCustomizing()) return FALSE;
    key = static_cast<UINT>(std::towupper(static_cast<wint_t>(key)));
    auto* button = FindMnemonic(bar, key);
    const int index = IndexOf(bar, button);
    if (index < 0) {
        const bool hides = impl__m_bRecentlyUsedMenus_CMFCMenuBar__1HA && !bar.m_bAreAllCommandsShown;
        const int hidden = hides ? bar.m_HiddenItemsAccel.Lookup(key, 0) : 0;
        if (!hidden) return FALSE;
        InvokeCommand(bar, hidden, nullptr);
        return TRUE;
    }
    if (auto* item = AsMenuItem(button)) {
        if (item->OpenPopupMenu(&bar)) {
            if (const auto* popup = item->GetPopupMenu())
                ::SendMessageW(popup->GetSafeHwnd(), WM_KEYDOWN, VK_HOME, 0);
        } else if (item->m_nStyle & DisabledItem) {
            ShowIdleMessage(CommandWindow(bar));
            CloseMenuOf(bar);
            return TRUE;
        } else if (bar.OnSendCommand(item)) {
            return TRUE;
        }
    }
    Highlight(bar, index);
    if (button->m_nID != NoCommand) bar.ShowCommandMessageString(button->m_nID);
    return FALSE;
}
}

BOOL CMFCPopupMenuBar::OnKey(UINT key) {
    switch (key) {
    case VK_DOWN:
    case VK_UP:
    case VK_TAB: {
        const bool back = key == VK_UP || (key == VK_TAB && ::GetKeyState(VK_SHIFT) < 0);
        StepSelection(*this, back && m_iHighlighted < 0 ? GetCount() : m_iHighlighted, back ? -1 : 1);
        return TRUE;
    }
    case VK_HOME: StepSelection(*this, -1, 1); return TRUE;
    case VK_END: StepSelection(*this, GetCount(), -1); return TRUE;
    case VK_NEXT:
    case VK_PRIOR:
        if (!m_bDropDownListMode) return FALSE;
        PageSelection(*this, key == VK_NEXT ? VK_DOWN : VK_UP);
        return TRUE;
    case VK_RETURN: {
        auto* item = GetMenuItem(m_iHighlighted);
        if (item && !item->OpenPopupMenu(this)) {
            ShowIdleMessage(CommandWindow(*this));
            OnSendCommand(item);
        }
        return TRUE;
    }
    default: return ActivateMnemonic(*this, key);
    }
}

// Customizing

BOOL CMFCPopupMenuBar::EnableContextMenuItems(CMFCToolBarButton* button, CMenu* menu) {
    if (!button || !menu || !IsCustomizing()) return FALSE;
    button->m_bText = TRUE;   // Items always show their label.
    if (!CMFCToolBar::EnableContextMenuItems(button, menu)) return FALSE;
    const HMENU items = menu->GetSafeHmenu();
    const bool hasImage = button->GetImage() >= 0;
    const bool showsImage = hasImage && !OpenMfcMenuItemWithoutImage(button->m_nID);
    ::EnableMenuItem(items, ToolbarImage, MF_GRAYED);
    ::EnableMenuItem(items, ToolbarText, MF_ENABLED);
    ::EnableMenuItem(items, ToolbarImageAndText, hasImage ? MF_ENABLED : MF_GRAYED);
    ::CheckMenuItem(items, ToolbarText, showsImage ? MF_UNCHECKED : MF_CHECKED);
    ::CheckMenuItem(items, ToolbarImageAndText, showsImage ? MF_CHECKED : MF_UNCHECKED);
    return TRUE;
}

void CMFCPopupMenuBar::OnAfterButtonDelete() { AdjustLayout(); }

int CMFCPopupMenuBar::FindDropIndex(const CPoint point, CRect& marker) const {
    if (m_bPaletteMode) return CMFCToolBar::FindDropIndex(point, marker);
    RECT client{};
    marker.SetRectEmpty();
    if (!::GetClientRect(m_hWnd, &client)) return -1;
    const auto mark = [&marker](int left, int right, int top) {
        marker.SetRect(left, top, right, top + DropMarkerHeight);
    };
    const int count = GetCount();
    if (!count) {
        mark(client.left, client.right, client.top);
        return 0;
    }
    constexpr int half = DropMarkerHeight / 2;
    for (int i = 0; i < count; ++i) {
        const auto* item = GetButton(i);
        if (!item) continue;
        const CRect& bounds = item->m_rect;
        if (i == 0 && point.y < bounds.top) {
            mark(client.left, client.right, client.top + 1 - half);
            return 0;
        }
        if (point.y < bounds.top || point.y > bounds.bottom) continue;
        const bool after = point.y > bounds.CenterPoint().y;
        mark(bounds.left, bounds.right, (after ? bounds.bottom : bounds.top) - half);
        return i + after;
    }
    mark(client.left, client.right, client.bottom - DropMarkerHeight - half);
    return count;
}

// A menu cannot be dropped into itself.
DROPEFFECT CMFCPopupMenuBar::OnDragOver(COleDataObject* data, DWORD keys, CPoint point) {
    for (auto* popup = PopupOf(*this); popup; popup = ParentOf(*popup)) {
        const auto* button = popup->m_pParentBtn;
        auto* parent = button ? button->m_pWndParent : nullptr;
        if (parent && parent->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) &&
            static_cast<CMFCToolBar*>(parent)->m_pDragButton == button) return DROPEFFECT_NONE;
    }
    return CMFCToolBar::OnDragOver(data, keys, point);
}

// Menus only contain menu buttons.
CMFCToolBarButton* CMFCPopupMenuBar::CreateDroppedButton(COleDataObject* data) {
    std::unique_ptr<CMFCToolBarButton> dropped(CMFCToolBar::CreateDroppedButton(data));
    if (!dropped || AsMenuItem(dropped.get())) return dropped.release();
    auto item = std::make_unique<CMFCToolBarMenuButton>(
        dropped->m_nID, nullptr, dropped->GetImage(), dropped->m_strText, dropped->m_bUserButton);
    item->m_bText = TRUE;
    item->m_bImage = dropped->GetImage() >= 0;
    return dropped->ExportToMenuButton(*item) ? item.release() : nullptr;
}

// Accessibility

HRESULT CMFCPopupMenuBar::get_accRole(VARIANT child, VARIANT* role) {
    const HRESULT result = CMFCToolBar::get_accRole(child, role);
    if (SUCCEEDED(result) && child.vt == VT_I4 && child.lVal == CHILDID_SELF) role->lVal = ROLE_SYSTEM_TOOLBAR;
    return result;
}
HRESULT CMFCPopupMenuBar::get_accState(VARIANT child, VARIANT* state) { return CMFCToolBar::get_accState(child, state); }

INT_PTR CMFCPopupMenuBar::OnToolHitTest(CPoint point, TOOLINFOW* info) const {
    if (m_bPaletteMode) return CMFCToolBar::OnToolHitTest(point, info);
    const int hit = const_cast<CMFCPopupMenuBar*>(this)->HitTest(point);
    if (hit < 0) return -1;
    auto* button = GetButton(hit);
    if (!button) return hit;
    if (info) {
        info->uId = button->m_nID;
        info->hwnd = m_hWnd;
        info->rect = *static_cast<LPCRECT>(button->m_rect);
    }
    if (!button->OnToolHitTest(this, info)) return static_cast<int>(button->m_nID);
    if (info && m_pToolTip && info->lpszText != LPSTR_TEXTCALLBACKW && !IS_INTRESOURCE(info->lpszText)) {
        CString text(info->lpszText);
        std::free(info->lpszText);
        info->lpszText = nullptr;
        CString description;
        auto* frame = GetParentFrame();
        if (frame && frame->GetSafeHwnd() &&
            !button->IsKindOf(impl__GetThisClass_CMFCShowAllButton__SAPEAUCRuntimeClass__XZ()))
            frame->GetMessageString(button->m_nID, description);
        CTooltipManager::SetTooltipText(info, m_pToolTip, 2, text, description.GetString());
    }
    return hit;
}

// Exports of functions with a definition above

// Symbol: ?ImportFromMenu@CMFCPopupMenuBar@@UEAAHPEAUHMENU__@@H@Z
extern "C" int MS_ABI impl__ImportFromMenu_CMFCPopupMenuBar__UEAAHPEAUHMENU____H_Z(CMFCPopupMenuBar* pThis, HMENU hMenu, int bShowAllCommands) {
    return pThis ? pThis->CMFCPopupMenuBar::ImportFromMenu(hMenu, bShowAllCommands) : FALSE;
}
// Symbol: ?ExportToMenu@CMFCPopupMenuBar@@UEBAPEAUHMENU__@@XZ
extern "C" HMENU MS_ABI impl__ExportToMenu_CMFCPopupMenuBar__UEBAPEAUHMENU____XZ(const CMFCPopupMenuBar* pThis) {
    return pThis ? pThis->CMFCPopupMenuBar::ExportToMenu() : nullptr;
}
// Symbol: ?BuildOrigItems@CMFCPopupMenuBar@@QEAAHI@Z
extern "C" int MS_ABI impl__BuildOrigItems_CMFCPopupMenuBar__QEAAHI_Z(CMFCPopupMenuBar* pThis, unsigned int uiMenuResID) {
    return pThis ? pThis->BuildOrigItems(uiMenuResID) : FALSE;
}
// Symbol: ?GetGutterWidth@CMFCPopupMenuBar@@QEAAHXZ
extern "C" int MS_ABI impl__GetGutterWidth_CMFCPopupMenuBar__QEAAHXZ(CMFCPopupMenuBar* pThis) {
    return pThis ? pThis->GetGutterWidth() : 0;
}
// Symbol: ?CalcSize@CMFCPopupMenuBar@@MEAA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__CalcSize_CMFCPopupMenuBar__MEAA_AVCSize__H_Z(CMFCPopupMenuBar* pThis, CSize* pRet, int bVertDock) {
    return pRet ? new (pRet) CSize(pThis ? pThis->CMFCPopupMenuBar::CalcSize(bVertDock) : CSize(0, 0)) : nullptr;
}
// Symbol: ?AdjustLayout@CMFCPopupMenuBar@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustLayout_CMFCPopupMenuBar__MEAAXXZ(CMFCPopupMenuBar* pThis) {
    if (pThis) pThis->CMFCPopupMenuBar::AdjustLayout();
}
// Symbol: ?AdjustLocations@CMFCPopupMenuBar@@MEAAXXZ
extern "C" void MS_ABI impl__AdjustLocations_CMFCPopupMenuBar__MEAAXXZ(CMFCPopupMenuBar* pThis) {
    if (pThis) pThis->CMFCPopupMenuBar::AdjustLocations();
}
// Symbol: ?CloseDelayedSubMenu@CMFCPopupMenuBar@@UEAAXXZ
extern "C" void MS_ABI impl__CloseDelayedSubMenu_CMFCPopupMenuBar__UEAAXXZ(CMFCPopupMenuBar* pThis) {
    if (pThis) pThis->CMFCPopupMenuBar::CloseDelayedSubMenu();
}
// Symbol: ?RestoreDelayedSubMenu@CMFCPopupMenuBar@@UEAAXXZ
extern "C" void MS_ABI impl__RestoreDelayedSubMenu_CMFCPopupMenuBar__UEAAXXZ(CMFCPopupMenuBar* pThis) {
    if (pThis) pThis->CMFCPopupMenuBar::RestoreDelayedSubMenu();
}
// Symbol: ?CreateDroppedButton@CMFCPopupMenuBar@@MEAAPEAVCMFCToolBarButton@@PEAVCOleDataObject@@@Z
extern "C" CMFCToolBarButton* MS_ABI impl__CreateDroppedButton_CMFCPopupMenuBar__MEAAPEAVCMFCToolBarButton__PEAVCOleDataObject___Z(
    CMFCPopupMenuBar* pThis, COleDataObject* pDataObject) {
    return pThis ? pThis->CMFCPopupMenuBar::CreateDroppedButton(pDataObject) : nullptr;
}
// Symbol: ?DrawDragCursor@CMFCPopupMenuBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__DrawDragCursor_CMFCPopupMenuBar__MEAAXPEAVCDC___Z(CMFCPopupMenuBar* pThis, CDC* pDC) {
    if (pThis) pThis->CMFCPopupMenuBar::DrawDragCursor(pDC);
}
// Symbol: ?DrawSeparator@CMFCPopupMenuBar@@MEAAXPEAVCDC@@AEBVCRect@@H@Z
extern "C" void MS_ABI impl__DrawSeparator_CMFCPopupMenuBar__MEAAXPEAVCDC__AEBVCRect__H_Z(
    CMFCPopupMenuBar* pThis, CDC* pDC, const CRect* pRect, int bHorz) {
    if (pThis && pRect) pThis->CMFCPopupMenuBar::DrawSeparator(pDC, *pRect, bHorz);
}
// Symbol: ?EnableContextMenuItems@CMFCPopupMenuBar@@MEAAHPEAVCMFCToolBarButton@@PEAVCMenu@@@Z
extern "C" int MS_ABI impl__EnableContextMenuItems_CMFCPopupMenuBar__MEAAHPEAVCMFCToolBarButton__PEAVCMenu___Z(
    CMFCPopupMenuBar* pThis, CMFCToolBarButton* pButton, CMenu* pPopup) {
    return pThis ? pThis->CMFCPopupMenuBar::EnableContextMenuItems(pButton, pPopup) : FALSE;
}
// Symbol: ?FindDropIndex@CMFCPopupMenuBar@@MEBAHVCPoint@@AEAVCRect@@@Z
extern "C" int MS_ABI impl__FindDropIndex_CMFCPopupMenuBar__MEBAHVCPoint__AEAVCRect___Z(
    const CMFCPopupMenuBar* pThis, CPoint point, CRect* pRectDrag) {
    return pThis && pRectDrag ? pThis->CMFCPopupMenuBar::FindDropIndex(point, *pRectDrag) : -1;
}
// Symbol: ?get_accRole@CMFCPopupMenuBar@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accRole_CMFCPopupMenuBar__UEAAJUtagVARIANT__PEAU2__Z(
    CMFCPopupMenuBar* pThis, const VARIANT* pvarChild, VARIANT* pvarRole) {
    return pThis && pvarChild ? pThis->CMFCPopupMenuBar::get_accRole(*pvarChild, pvarRole) : E_INVALIDARG;
}
// Symbol: ?get_accState@CMFCPopupMenuBar@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__get_accState_CMFCPopupMenuBar__UEAAJUtagVARIANT__PEAU2__Z(
    CMFCPopupMenuBar* pThis, const VARIANT* pvarChild, VARIANT* pvarState) {
    return pThis && pvarChild ? pThis->CMFCPopupMenuBar::get_accState(*pvarChild, pvarState) : E_INVALIDARG;
}
// Symbol: ?GetCommandTarget@CMFCPopupMenuBar@@MEBAPEAVCWnd@@XZ
extern "C" CWnd* MS_ABI impl__GetCommandTarget_CMFCPopupMenuBar__MEBAPEAVCWnd__XZ(const CMFCPopupMenuBar* pThis) {
    return pThis ? pThis->CMFCPopupMenuBar::GetCommandTarget() : nullptr;
}
// Symbol: ?OnAfterButtonDelete@CMFCPopupMenuBar@@MEAAXXZ
extern "C" void MS_ABI impl__OnAfterButtonDelete_CMFCPopupMenuBar__MEAAXXZ(CMFCPopupMenuBar* pThis) {
    if (pThis) pThis->CMFCPopupMenuBar::OnAfterButtonDelete();
}
// Symbol: ?OnCalcSeparatorRect@CMFCPopupMenuBar@@MEAAXPEAVCMFCToolBarButton@@AEAVCRect@@H@Z
extern "C" void MS_ABI impl__OnCalcSeparatorRect_CMFCPopupMenuBar__MEAAXPEAVCMFCToolBarButton__AEAVCRect__H_Z(
    CMFCPopupMenuBar* pThis, CMFCToolBarButton* pButton, CRect* pRectSeparator, int bHorz) {
    if (pThis && pRectSeparator) pThis->CMFCPopupMenuBar::OnCalcSeparatorRect(pButton, *pRectSeparator, bHorz);
}
// Symbol: ?OnChangeHot@CMFCPopupMenuBar@@MEAAXH@Z
extern "C" void MS_ABI impl__OnChangeHot_CMFCPopupMenuBar__MEAAXH_Z(CMFCPopupMenuBar* pThis, int iHot) {
    if (pThis) pThis->CMFCPopupMenuBar::OnChangeHot(iHot);
}
// Symbol: ?OnDragOver@CMFCPopupMenuBar@@MEAAKPEAVCOleDataObject@@KVCPoint@@@Z
extern "C" unsigned long MS_ABI impl__OnDragOver_CMFCPopupMenuBar__MEAAKPEAVCOleDataObject__KVCPoint___Z(
    CMFCPopupMenuBar* pThis, COleDataObject* pDataObject, unsigned long dwKeyState, CPoint point) {
    return pThis ? pThis->CMFCPopupMenuBar::OnDragOver(pDataObject, dwKeyState, point) : DROPEFFECT_NONE;
}
// Symbol: ?OnFillBackground@CMFCPopupMenuBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCPopupMenuBar__MEAAXPEAVCDC___Z(CMFCPopupMenuBar* pThis, CDC* pDC) {
    if (pThis) pThis->CMFCPopupMenuBar::OnFillBackground(pDC);
}
// Symbol: ?OnKey@CMFCPopupMenuBar@@MEAAHI@Z
extern "C" int MS_ABI impl__OnKey_CMFCPopupMenuBar__MEAAHI_Z(CMFCPopupMenuBar* pThis, unsigned int nChar) {
    return pThis ? pThis->CMFCPopupMenuBar::OnKey(nChar) : FALSE;
}
// Symbol: ?OnSendCommand@CMFCPopupMenuBar@@MEAAHPEBVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__OnSendCommand_CMFCPopupMenuBar__MEAAHPEBVCMFCToolBarButton___Z(
    CMFCPopupMenuBar* pThis, const CMFCToolBarButton* pButton) {
    return pThis ? pThis->CMFCPopupMenuBar::OnSendCommand(pButton) : FALSE;
}
// Symbol: ?OnSetDefaultButtonText@CMFCPopupMenuBar@@MEAAHPEAVCMFCToolBarButton@@@Z
extern "C" int MS_ABI impl__OnSetDefaultButtonText_CMFCPopupMenuBar__MEAAHPEAVCMFCToolBarButton___Z(
    CMFCPopupMenuBar* pThis, CMFCToolBarButton* pButton) {
    return pThis ? pThis->CMFCPopupMenuBar::OnSetDefaultButtonText(pButton) : FALSE;
}
// Symbol: ?OnToolHitTest@CMFCPopupMenuBar@@MEBA_JVCPoint@@PEAUtagTOOLINFOW@@@Z
extern "C" __int64 MS_ABI impl__OnToolHitTest_CMFCPopupMenuBar__MEBA_JVCPoint__PEAUtagTOOLINFOW___Z(
    const CMFCPopupMenuBar* pThis, CPoint point, TOOLINFOW* pTI) {
    return pThis ? pThis->CMFCPopupMenuBar::OnToolHitTest(point, pTI) : -1;
}
// Symbol: ?SetButtonStyle@CMFCPopupMenuBar@@UEAAXHI@Z
extern "C" void MS_ABI impl__SetButtonStyle_CMFCPopupMenuBar__UEAAXHI_Z(CMFCPopupMenuBar* pThis, int nIndex, unsigned int nStyle) {
    if (pThis) pThis->CMFCPopupMenuBar::SetButtonStyle(nIndex, nStyle);
}
// Symbol: ?ShowCommandMessageString@CMFCPopupMenuBar@@MEAAXI@Z
extern "C" void MS_ABI impl__ShowCommandMessageString_CMFCPopupMenuBar__MEAAXI_Z(CMFCPopupMenuBar* pThis, unsigned int uiCmdId) {
    if (pThis) pThis->CMFCPopupMenuBar::ShowCommandMessageString(uiCmdId);
}

// Exports without a declaration in the class

// Finds the toolbar below a point of the screen among those that the menu was opened from.
// Symbol: ?FindDestintationToolBar@CMFCPopupMenuBar@@QEAAPEAVCMFCToolBar@@VCPoint@@@Z
extern "C" CMFCToolBar* MS_ABI impl__FindDestintationToolBar_CMFCPopupMenuBar__QEAAPEAVCMFCToolBar__VCPoint___Z(
    CMFCPopupMenuBar* pThis, CPoint point) {
    while (pThis) {
        const auto* popup = PopupOf(*pThis);
        auto* toolbar = popup ? impl__GetParentToolBar_CMFCPopupMenu__QEBAPEAVCMFCToolBar__XZ(popup) : nullptr;
        if (!toolbar) return nullptr;
        RECT client{};
        POINT position = point;
        if (::GetClientRect(toolbar->m_hWnd, &client) && ::ScreenToClient(toolbar->m_hWnd, &position) &&
            ::PtInRect(&client, position)) return toolbar;
        pThis = toolbar->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar)) ? static_cast<CMFCPopupMenuBar*>(toolbar) : nullptr;
    }
    return nullptr;
}

// Symbol: ?InvokeMenuCommand@CMFCPopupMenuBar@@IEAAXIPEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__InvokeMenuCommand_CMFCPopupMenuBar__IEAAXIPEBVCMFCToolBarButton___Z(
    CMFCPopupMenuBar* pThis, unsigned int uiCmdId, const CMFCToolBarButton* pMenuItem) {
    if (pThis) InvokeCommand(*pThis, uiCmdId, pMenuItem);
}

// Symbol: ?LoadFromHash@CMFCPopupMenuBar@@QEAAHPEAUHMENU__@@@Z
extern "C" int MS_ABI impl__LoadFromHash_CMFCPopupMenuBar__QEAAHPEAUHMENU_____Z(CMFCPopupMenuBar* pThis, HMENU hMenu) {
    return pThis ? impl__afxMenuHash__3VCMenuHash__A.LoadMenuBar(hMenu, pThis) : FALSE;
}

// Symbol: ?SetInCommand@CMFCPopupMenuBar@@IEAAXH@Z
extern "C" void MS_ABI impl__SetInCommand_CMFCPopupMenuBar__IEAAXH_Z(CMFCPopupMenuBar* pThis, int bInCommand) {
    if (!pThis) return;
    pThis->m_bInCommand = bInCommand;
    auto* popup = PopupOf(*pThis);
    while (popup && (popup = ParentOf(*popup)) != nullptr)
        if (auto* bar = popup->GetMenuBar()) bar->m_bInCommand = bInCommand;
}

// Symbol: ?StartPopupMenuTimer@CMFCPopupMenuBar@@QEAAXPEAVCMFCToolBarMenuButton@@H@Z
extern "C" void MS_ABI impl__StartPopupMenuTimer_CMFCPopupMenuBar__QEAAXPEAVCMFCToolBarMenuButton__H_Z(
    CMFCPopupMenuBar* pThis, CMFCToolBarMenuButton* pMenuButton, int nDelayFactor) {
    if (!pThis) return;
    pThis->m_pDelayedPopupMenuButton = pMenuButton;
    if (!pThis->m_hWnd) return;
    if (pMenuButton) ::SetTimer(pThis->m_hWnd, OpenSubmenuTimer, SubmenuDelay() * nDelayFactor, nullptr);
    else ::KillTimer(pThis->m_hWnd, OpenSubmenuTimer);
}

// Symbol: ?OnToolbarImageAndText@CMFCPopupMenuBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarImageAndText_CMFCPopupMenuBar__IEAAXXZ(CMFCPopupMenuBar* pThis) {
    const auto* button = pThis ? pThis->GetButton(pThis->m_iSelected) : nullptr;
    if (!button) return;
    // Without an image the user has to choose one.
    if (button->GetImage() < 0) impl__OnToolbarAppearance_CMFCToolBar__IEAAXXZ(pThis);
    else impl__EnableMenuItemImage_CCommandManager__QEAAXIHH_Z(
        impl__GetCmdMgr__YAPEAVCCommandManager__XZ(), button->m_nID, TRUE, button->m_bUserButton ? button->GetImage() : -1);
    pThis->AdjustLayout();
}

// Symbol: ?OnToolbarText@CMFCPopupMenuBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolbarText_CMFCPopupMenuBar__IEAAXXZ(CMFCPopupMenuBar* pThis) {
    const auto* button = pThis ? pThis->GetButton(pThis->m_iSelected) : nullptr;
    if (!button) return;
    impl__EnableMenuItemImage_CCommandManager__QEAAXIHH_Z(
        impl__GetCmdMgr__YAPEAVCCommandManager__XZ(), button->m_nID, FALSE, -1);
    pThis->AdjustLayout();
}

// Messages

// Symbol: ?OnCreate@CMFCPopupMenuBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCPopupMenuBar__IEAAHPEAUtagCREATESTRUCTW___Z(CMFCPopupMenuBar* pThis, LPCREATESTRUCTW lpCreateStruct) {
    if (!pThis || impl__OnCreate_CMFCToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(pThis, lpCreateStruct) == -1) return -1;
    // The pointer has to leave this position before it selects an item.
    POINT cursor{};
    if (::GetCursorPos(&cursor)) pThis->m_ptCursor = CPoint(cursor);
    // Separators start below the middle of the images.
    pThis->m_xSeparatorOffsetLeft = MenuImageSize().cx / 2 + 3;
    pThis->m_xSeparatorOffsetRight = SeparatorMargin;
    return 0;
}

// Symbol: ?OnDestroy@CMFCPopupMenuBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCPopupMenuBar__IEAAXXZ(CMFCPopupMenuBar* pThis) {
    if (!pThis) return;
    for (const UINT_PTR timer : {OpenSubmenuTimer, CloseSubmenuTimer, ReportHotItemTimer})
        ::KillTimer(pThis->m_hWnd, timer);
    pThis->m_pDelayedPopupMenuButton = pThis->m_pDelayedClosePopupMenuButton = nullptr;
    impl__OnDestroy_CMFCToolBar__IEAAXXZ(pThis);
}

// The popup draws the border, the bar has none.
// Symbol: ?OnNcCalcSize@CMFCPopupMenuBar@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CMFCPopupMenuBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CMFCPopupMenuBar*, int, NCCALCSIZE_PARAMS*) {}

// Symbol: ?OnNcPaint@CMFCPopupMenuBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CMFCPopupMenuBar__IEAAXXZ(CMFCPopupMenuBar*) {}

// Symbol: ?OnIdleUpdateCmdUI@CMFCPopupMenuBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CMFCPopupMenuBar__IEAA_J_K_J_Z(CMFCPopupMenuBar* pThis, unsigned __int64, __int64) {
    if (!pThis || pThis->m_bTrackMode) return 0;
    if (auto* target = pThis->GetCommandTarget()) pThis->OnUpdateCmdUI(static_cast<CFrameWnd*>(target), TRUE);
    return 0;
}

// Symbol: ?OnTimer@CMFCPopupMenuBar@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCPopupMenuBar__IEAAX_K_Z(CMFCPopupMenuBar* pThis, unsigned __int64 nIDEvent) {
    if (!pThis) return;
    if (nIDEvent != OpenSubmenuTimer && nIDEvent != CloseSubmenuTimer && nIDEvent != ReportHotItemTimer) {
        impl__Default_CWnd__IEAA_JXZ(pThis);
        return;
    }
    ::KillTimer(pThis->m_hWnd, nIDEvent);
    if (nIDEvent == OpenSubmenuTimer) ShowDelayedSubmenu(*pThis);
    else if (nIDEvent == CloseSubmenuTimer) HideDelayedSubmenu(*pThis);
    else ReportHotItem(*pThis);
}

// Symbol: ?OnMouseMove@CMFCPopupMenuBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCPopupMenuBar__IEAAXIVCPoint___Z(CMFCPopupMenuBar* pThis, unsigned int nFlags, CPoint point) {
    if (!pThis) return;
    // Windows reports the pointer to a new window although it did not move.
    if (pThis->m_bFirstMove) {
        pThis->m_bFirstMove = FALSE;
        return;
    }
    POINT cursor{};
    ::GetCursorPos(&cursor);
    if (cursor.x == pThis->m_ptCursor.x && cursor.y == pThis->m_ptCursor.y) return;
    pThis->m_ptCursor = CPoint(-1, -1);
    if (!ContainsPoint(*pThis, point)) return;

    const HWND window = pThis->m_hWnd;
    impl__OnMouseMove_CMFCToolBar__IEAAXIVCPoint___Z(pThis, nFlags, point);
    if (IsCustomizing() || CWnd::FromHandlePermanent(window) != pThis) return;
    const int hit = pThis->HitTest(point);
    if (hit == pThis->m_iAccHotItem) return;
    pThis->m_iAccHotItem = hit;
    if (hit >= 0) ::SetTimer(window, ReportHotItemTimer, ReportHotItemDelay, nullptr);
    else ::KillTimer(window, ReportHotItemTimer);
}

// Symbol: ?OnLButtonDown@CMFCPopupMenuBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCPopupMenuBar__IEAAXIVCPoint___Z(CMFCPopupMenuBar* pThis, unsigned int nFlags, CPoint point) {
    if (!pThis) return;
    pThis->m_bFirstClick = FALSE;
    pThis->m_bIsClickOutsideItem = TRUE;
    impl__OnLButtonDown_CMFCToolBar__IEAAXIVCPoint___Z(pThis, nFlags, point);
}

// The button can go down on the item that opens the menu and up on the chosen one.
// Symbol: ?OnLButtonUp@CMFCPopupMenuBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCPopupMenuBar__IEAAXIVCPoint___Z(CMFCPopupMenuBar* pThis, unsigned int nFlags, CPoint point) {
    if (!pThis) return;
    if (!IsCustomizing()) {
        const bool first = pThis->m_bFirstClick != FALSE;
        pThis->m_bFirstClick = FALSE;
        if (!first && !ContainsPoint(*pThis, point)) {
            CloseMenuOf(*pThis);
            return;
        }
        if (pThis->m_iHighlighted >= 0) pThis->m_iButtonCapture = pThis->m_iHighlighted;
        if (!pThis->m_bIsClickOutsideItem) return;
    }
    impl__OnLButtonUp_CMFCToolBar__IEAAXIVCPoint___Z(pThis, nFlags, point);
}

// Symbol: ?OnLButtonDblClk@CMFCPopupMenuBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCPopupMenuBar__IEAAXIVCPoint___Z(CMFCPopupMenuBar* pThis, unsigned int nFlags, CPoint point) {
    if (!pThis) return;
    const auto* item = pThis->GetMenuItem(pThis->HitTest(point));
    if (item && item->m_nID == NoCommand) return;
    impl__OnLButtonDblClk_CMFCToolBar__IEAAXIVCPoint___Z(pThis, nFlags, point);
}
