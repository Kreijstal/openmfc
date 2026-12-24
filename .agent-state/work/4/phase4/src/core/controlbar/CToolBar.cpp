// CToolBar: a control bar with the toolbar of the common controls.
//
// The bar keeps the sizes of its buttons and wraps them into rows itself. A
// separator with a command reserves space for a child window with that id. Its
// width, like that of other separators, is stored as the image of the button.

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/ClassicDockingSupport.h"
#include "detail/MessageMapEntries.h"
#include "openmfc/afxpriv.h"

#include <vector>

extern "C" void MS_ABI impl__EraseNonClient_CControlBar__QEAAXXZ(CControlBar* pThis);
extern "C" void MS_ABI impl__OnWindowPosChanging_CControlBar__QEAAXPEAUtagWINDOWPOS___Z(CControlBar*, WINDOWPOS*);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t* lpszName, const wchar_t* lpszType);
extern "C" HBITMAP MS_ABI impl__AfxLoadSysColorBitmap__YAPEAUHBITMAP____PEAUHINSTANCE____PEAUHRSRC____H_Z(
    HINSTANCE module, HRSRC resource, BOOL monochrome);
extern "C" int MS_ABI impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(
    CString& part, const wchar_t* text, int index, wchar_t separator);
extern "C" long MS_ABI impl__GetCommCtrlVersion__YAJPEAK0_Z(unsigned long* pdwMajor, unsigned long* pdwMinor);

namespace {

using Button = ::TBBUTTON;    // CToolBar has a type with this name, too.
using Buttons = std::vector<Button>;

constexpr DWORD layoutStretch = 0x01;
constexpr DWORD layoutHorizontal = 0x02;
constexpr DWORD layoutMruWidth = 0x04;
constexpr DWORD layoutHorizontalDock = 0x08;
constexpr DWORD layoutVerticalDock = 0x10;
constexpr DWORD layoutLengthIsHeight = 0x20;
constexpr DWORD layoutCommit = 0x40;

constexpr int unlimited = 32767;
constexpr int flatSeparatorWidth = 6;
constexpr int separatorWidth = 8;
constexpr int borderWidth = 2;

// The space around an image in a button.
constexpr int imageMarginX = 7;
constexpr int imageMarginY = 7;

constexpr DWORD borderless = TBSTYLE_FLAT | TBSTYLE_TRANSPARENT;

// Asks every window that is not derived from a command target of its own.
constexpr int reflectedUpdate = MAKELONG(CN_UPDATE_COMMAND_UI, WM_COMMAND + WM_REFLECT_BASE);

// A toolbar resource.
struct ToolBarData {
    WORD version;
    WORD width;     // of an image
    WORD height;
    WORD count;     // of the command ids that follow

    const WORD* Items() const { return reinterpret_cast<const WORD*>(this + 1); }
};

// Protected members of the base classes.
struct ToolBarAccess : CToolBar {
    static LRESULT Control(const CToolBar* bar, UINT message, WPARAM wParam, LPARAM lParam) {
        return (const_cast<CToolBar*>(bar)->*&ToolBarAccess::DefWindowProcW)(message, wParam, lParam);
    }
};

// Sends a message to the common control, not to the message map of the bar.
LRESULT Control(const CToolBar* bar, UINT message, WPARAM wParam = 0, LPARAM lParam = 0) {
    return ToolBarAccess::Control(bar, message, wParam, lParam);
}

bool HasNewControls() {
    static const bool isNew = [] {
        unsigned long major = 0, minor = 0;
        return SUCCEEDED(impl__GetCommCtrlVersion__YAJPEAK0_Z(&major, &minor)) && major >= 6;
    }();
    return isNew;
}

// The arrow of a drop-down button is as wide as the check mark of a menu.
int DropDownArrowWidth() {
    static const int width = ::GetSystemMetrics(SM_CXMENUCHECK);
    return width;
}

// ---------------------------------------------------------------------------
// Buttons

bool IsHidden(const Button& button) { return (button.fsState & TBSTATE_HIDDEN) != 0; }
bool IsWrapped(const Button& button) { return (button.fsState & TBSTATE_WRAP) != 0; }
bool IsSeparator(const Button& button) { return (button.fsStyle & TBSTYLE_SEP) != 0; }
bool IsPlaceOfControl(const Button& button) { return IsSeparator(button) && button.idCommand != 0; }

bool Equal(const Button& a, const Button& b) {
    return a.iBitmap == b.iBitmap && a.idCommand == b.idCommand && a.fsState == b.fsState &&
           a.fsStyle == b.fsStyle && a.dwData == b.dwData && a.iString == b.iString;
}

Button NewButton() {
    Button button{};
    button.fsState = TBSTATE_ENABLED;
    button.iString = -1;
    return button;
}

// Without such a button, the result is FALSE and the button is empty.
bool GetButton(const CToolBar* bar, int index, Button& button) {
    button = {};
    return Control(bar, TB_GETBUTTON, index, reinterpret_cast<LPARAM>(&button)) != 0;
}

int CountButtons(const CToolBar* bar) {
    return static_cast<int>(Control(bar, TB_BUTTONCOUNT));
}

Buttons GetButtons(const CToolBar* bar) {
    Buttons buttons(std::max(CountButtons(bar), 0));
    for (size_t i = 0; i < buttons.size(); ++i) GetButton(bar, static_cast<int>(i), buttons[i]);
    return buttons;
}

// The control notices the new height of the text only if the number of its lines changes.
void MeasureText(CToolBar* bar) {
    const auto lines = bar->SendMessageW(TB_GETTEXTROWS);
    bar->SendMessageW(WM_SETREDRAW, FALSE);
    bar->SendMessageW(TB_SETMAXTEXTROWS, lines + 1);
    bar->SendMessageW(TB_SETMAXTEXTROWS, lines);
    bar->SendMessageW(WM_SETREDRAW, TRUE);
}

// The control cannot change all properties of a button, so it gets a new one.
void SetButton(CToolBar* bar, int index, const Button& button) {
    Button old;
    if (!GetButton(bar, index, old) || Equal(old, button)) return;

    const bool visible = (bar->GetStyle() & WS_VISIBLE) != 0;
    if (visible) CWnd::ModifyStyle(bar->m_hWnd, WS_VISIBLE, 0, 0);
    Control(bar, TB_DELETEBUTTON, index);
    if (button.iString != old.iString) MeasureText(bar);
    Control(bar, TB_INSERTBUTTONA, index, reinterpret_cast<LPARAM>(&button));
    if (visible) CWnd::ModifyStyle(bar->m_hWnd, 0, WS_VISIBLE, 0);

    const bool moved = IsSeparator(old) != IsSeparator(button) ||
                       (IsSeparator(button) && old.iBitmap != button.iBitmap);
    if (moved) {
        bar->Invalidate();
    } else {
        RECT rect{};
        if (Control(bar, TB_GETITEMRECT, index, reinterpret_cast<LPARAM>(&rect))) bar->InvalidateRect(&rect);
    }
}

// The program sees whether a button is disabled, the control whether it is enabled.
UINT StyleOf(const Button& button) {
    return MAKELONG(button.fsStyle, button.fsState ^ TBSTATE_ENABLED);
}

void SetStyle(Button& button, UINT style) {
    button.fsStyle = LOBYTE(LOWORD(style));
    button.fsState = static_cast<BYTE>(LOBYTE(HIWORD(style)) ^ TBSTATE_ENABLED);
}

// ---------------------------------------------------------------------------
// Sizes

// A separator at the end of a row lies between the rows. The control makes it
// smaller there if it has no line.
int SpaceBetweenRows(const CToolBar* bar, const Button& separator) {
    return bar->GetStyle() & TBSTYLE_FLAT ? separator.iBitmap : separator.iBitmap * 2 / 3;
}

CSize MeasureButtons(const CToolBar* bar, const Button* buttons, int count) {
    const bool arrows = (Control(bar, TB_GETEXTENDEDSTYLE) & TBSTYLE_EX_DRAWDDARROWS) != 0;
    int x = 0, y = 0;
    CSize size(0, 0);
    for (int i = 0; i < count; ++i) {
        const Button& button = buttons[i];
        if (IsHidden(button)) continue;
        if (!IsSeparator(button)) {
            x += bar->m_sizeButton.cx;
            if (arrows && (button.fsStyle & TBSTYLE_DROPDOWN)) x += DropDownArrowWidth();
            size.cy = std::max<LONG>(size.cy, y + bar->m_sizeButton.cy);
        } else if (!IsWrapped(button)) {
            x += button.iBitmap;
        }
        size.cx = std::max<LONG>(size.cx, x);
        if (IsWrapped(button)) {
            x = 0;
            y += bar->m_sizeButton.cy + (IsSeparator(button) ? SpaceBetweenRows(bar, button) : 0);
        }
        size.cy = std::max<LONG>(size.cy, y);
    }
    return size;
}

// The place where a row ends that begins at the first button and has no space
// for the last one. Separators are better places than buttons, but a place for
// a control stays with the button after it.
int FindRowEnd(const Button* buttons, int first, int last) {
    if (IsSeparator(buttons[last]) && !IsPlaceOfControl(buttons[last])) return last;
    int end = -1;
    for (int i = last - 1; i >= first; --i) {
        if (IsHidden(buttons[i]) || IsPlaceOfControl(buttons[i])) continue;
        if (IsSeparator(buttons[i])) return i;
        if (end < 0) end = i;
    }
    return end;
}

// Wraps the buttons into rows of the width, and returns the number of rows.
int WrapButtons(const CToolBar* bar, Button* buttons, int count, int width) {
    int rows = 1;
    int first = 0;
    int x = 0;
    for (int i = 0; i < count; ++i) {
        buttons[i].fsState &= ~TBSTATE_WRAP;
        if (IsHidden(buttons[i])) continue;
        const int next = x + (IsSeparator(buttons[i]) ? buttons[i].iBitmap : bar->m_sizeButton.cx);
        const int end = next > width ? FindRowEnd(buttons, first, i) : -1;
        if (end < 0) {
            x = next;
            continue;
        }
        buttons[end].fsState |= TBSTATE_WRAP;
        ++rows;
        x = 0;
        i = end;
        first = end + 1;
    }
    return rows;
}

// Finds the narrowest rows for the number of rows that the width needs.
void FitWidth(const CToolBar* bar, Button* buttons, int count, int width) {
    const int rows = WrapButtons(bar, buttons, count, width);
    int widest = MeasureButtons(bar, buttons, count).cx;
    if (widest <= width) {
        for (int low = 0; low < widest;) {
            const int middle = (low + widest) / 2;
            if (WrapButtons(bar, buttons, count, middle) == rows &&
                MeasureButtons(bar, buttons, count).cx <= middle)
                widest = middle;
            else
                low = middle + 1;
        }
    }
    WrapButtons(bar, buttons, count, widest);
}

// Looks for the width at which the rows have the height, or a little less.
void FitHeight(const CToolBar* bar, Button* buttons, int count, int height) {
    const auto wrap = [&](int width) {
        WrapButtons(bar, buttons, count, width);
        return MeasureButtons(bar, buttons, count);
    };
    CSize narrow = wrap(0);
    CSize wide = wrap(unlimited);
    while (narrow.cx < wide.cx) {
        const CSize size = wrap((narrow.cx + wide.cx) / 2);
        if (size.cy == height) return;
        const auto is = [size](CSize other) { return size.cx == other.cx && size.cy == other.cy; };
        if (is(narrow) && size.cy < height) return;
        if (is(narrow) || is(wide)) break;
        (size.cy > height ? narrow : wide) = size;
    }
    WrapButtons(bar, buttons, count, wide.cx);
}

void SizeButtons(const CToolBar* bar, Button* buttons, int count, int length, BOOL vertical) {
    if (vertical) FitHeight(bar, buttons, count, length);
    else FitWidth(bar, buttons, count, length);
}

CRect BordersOf(const CToolBar* bar, bool horizontal) {
    CRect rect(0, 0, 0, 0);
    bar->CalcInsideRect(rect, horizontal ? layoutHorizontal : 0);
    return rect;
}

// ---------------------------------------------------------------------------
// Layout

// A child window in the place that a separator reserves.
struct EmbeddedControl {
    int index;
    int id;
    CRect place;
};

std::vector<EmbeddedControl> FindControls(const CToolBar* bar, const Buttons& buttons) {
    std::vector<EmbeddedControl> controls;
    for (size_t i = 0; i < buttons.size(); ++i) {
        if (!IsPlaceOfControl(buttons[i])) continue;
        EmbeddedControl control{static_cast<int>(i), buttons[i].idCommand, CRect(0, 0, 0, 0)};
        bar->GetItemRect(control.index, control.place);
        controls.push_back(control);
    }
    return controls;
}

// Keeps the distance of a control to the corner of its place.
void MoveControls(const CToolBar* bar, const std::vector<EmbeddedControl>& controls) {
    for (const EmbeddedControl& control : controls) {
        const HWND window = ::GetDlgItem(bar->m_hWnd, control.id);
        if (!window) continue;
        RECT rect{};
        ::GetWindowRect(window, &rect);
        ::MapWindowPoints(nullptr, bar->m_hWnd, reinterpret_cast<POINT*>(&rect), 2);
        CRect place(0, 0, 0, 0);
        bar->GetItemRect(control.index, place);
        ::SetWindowPos(window, nullptr, place.left + rect.left - control.place.left,
                       place.top + rect.top - control.place.top, 0, 0,
                       SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void WrapForLayout(CToolBar* bar, Buttons& buttons, DWORD mode, int length) {
    const DWORD style = bar->m_dwStyle;
    if (style & CBRS_SIZE_FIXED) return;

    const int count = static_cast<int>(buttons.size());
    const bool dynamic = (style & CBRS_SIZE_DYNAMIC) != 0;
    int width;
    if (dynamic && (mode & layoutMruWidth)) {
        width = bar->m_nMRUWidth;
    } else if (dynamic && (mode & layoutHorizontalDock)) {
        width = unlimited;
    } else if (dynamic && (mode & layoutVerticalDock)) {
        width = 0;
    } else if (dynamic && length != -1) {
        const CRect borders = BordersOf(bar, (mode & layoutHorizontal) != 0);
        const bool vertical = (mode & layoutLengthIsHeight) != 0;
        SizeButtons(bar, buttons.data(), count,
                    length + (vertical ? borders.Height() : borders.Width()), vertical);
        return;
    } else if (dynamic && (style & CBRS_FLOATING)) {
        width = bar->m_nMRUWidth;
    } else {
        width = mode & layoutHorizontal ? unlimited : 0;
    }
    SizeButtons(bar, buttons.data(), count, width, FALSE);
}

CSize CalculateLayout(CToolBar* bar, DWORD mode, int length) {
    CSize size(0, 0);
    Buttons buttons = GetButtons(bar);
    if (!buttons.empty()) {
        const int count = static_cast<int>(buttons.size());
        WrapForLayout(bar, buttons, mode, length);
        size = MeasureButtons(bar, buttons.data(), count);

        if (mode & layoutCommit) {
            // GetItemRect must not begin another layout.
            const BOOL delayed = std::exchange(bar->m_bDelayedButtonLayout, FALSE);
            const auto controls = FindControls(bar, buttons);
            if ((bar->m_dwStyle & (CBRS_FLOATING | CBRS_SIZE_DYNAMIC)) == (CBRS_FLOATING | CBRS_SIZE_DYNAMIC))
                bar->m_nMRUWidth = size.cx;
            for (int i = 0; i < count; ++i) SetButton(bar, i, buttons[i]);
            MoveControls(bar, controls);
            bar->m_bDelayedButtonLayout = delayed;
        }
    }

    const CRect borders = BordersOf(bar, (mode & layoutHorizontal) != 0);
    size -= borders.Size();
    const CSize least = bar->CControlBar::CalcFixedLayout(mode & layoutStretch, mode & layoutHorizontal);
    return CSize(std::max(size.cx, least.cx), std::max(size.cy, least.cy));
}

void LayoutNow(CToolBar* bar) {
    bar->m_bDelayedButtonLayout = FALSE;
    const DWORD style = bar->m_dwStyle;
    DWORD mode = layoutCommit;
    if (style & CBRS_ORIENT_HORZ) mode |= layoutHorizontal;
    if ((style & (CBRS_SIZE_DYNAMIC | CBRS_FLOATING)) == (CBRS_SIZE_DYNAMIC | CBRS_FLOATING)) mode |= layoutMruWidth;
    else if (style & CBRS_ORIENT_HORZ) mode |= layoutHorizontalDock;
    else mode |= layoutVerticalDock;
    bar->CalcDynamicLayout(0, mode);
}

// ---------------------------------------------------------------------------
// Settings of the control while it calculates sizes

// The control adds a border to the buttons of an ordinary toolbar, and version 6
// also makes space for the arrows of drop-down buttons. The bar wants neither.
LRESULT CalculateWithoutBorders(CToolBar* bar) {
    const HWND window = bar->m_hWnd;
    const DWORD added = borderless & ~bar->GetStyle();
    if (added) CWnd::ModifyStyle(window, 0, added, 0);
    DWORD extended = 0;
    if (HasNewControls()) {
        extended = static_cast<DWORD>(::SendMessageW(window, TB_GETEXTENDEDSTYLE, 0, 0));
        ::SendMessageW(window, TB_SETEXTENDEDSTYLE, 0, extended & ~TBSTYLE_EX_DRAWDDARROWS);
    }

    const LRESULT result = bar->Default();

    if (added) CWnd::ModifyStyle(window, added, 0, 0);
    if (extended & TBSTYLE_EX_DRAWDDARROWS) ::SendMessageW(window, TB_SETEXTENDEDSTYLE, 0, extended);
    return result;
}

template<class Size> LRESULT SetControlSize(CToolBar* bar, Size& size, LPARAM value) {
    const LRESULT result = CalculateWithoutBorders(bar);
    if (result) {
        size.cx = static_cast<short>(LOWORD(value));
        size.cy = static_cast<short>(HIWORD(value));
    }
    return result;
}

// ---------------------------------------------------------------------------
// Images

int CountImages(const CToolBar* bar, HBITMAP bitmap) {
    BITMAP info{};
    if (!::GetObjectW(bitmap, sizeof(info), &info) || bar->m_sizeImage.cx <= 0) return 0;
    return info.bmWidth / bar->m_sizeImage.cx;
}

// The bar owns the bitmap if the control takes it.
bool ReplaceImages(CToolBar* bar, HBITMAP bitmap) {
    const int count = CountImages(bar, bitmap);
    bool done;
    if (!bar->m_hbmImageWell) {
        TBADDBITMAP images{nullptr, reinterpret_cast<UINT_PTR>(bitmap)};
        done = Control(bar, TB_ADDBITMAP, count, reinterpret_cast<LPARAM>(&images)) == 0;
    } else {
        TBREPLACEBITMAP images{nullptr, reinterpret_cast<UINT_PTR>(bar->m_hbmImageWell),
                               nullptr, reinterpret_cast<UINT_PTR>(bitmap), count};
        done = Control(bar, TB_REPLACEBITMAP, 0, reinterpret_cast<LPARAM>(&images)) != 0;
    }
    if (done) {
        if (bar->m_hbmImageWell && bar->m_hbmImageWell != bitmap) ::DeleteObject(bar->m_hbmImageWell);
        bar->m_hbmImageWell = bitmap;
    }
    return done;
}

HBITMAP LoadImages(HINSTANCE instance, HRSRC resource) {
    return impl__AfxLoadSysColorBitmap__YAPEAUHBITMAP____PEAUHINSTANCE____PEAUHRSRC____H_Z(instance, resource, FALSE);
}

} // namespace

// ---------------------------------------------------------------------------
// Construction

CToolBar::CToolBar()
    : m_hRsrcImageWell(nullptr), m_hInstImageWell(nullptr), m_hbmImageWell(nullptr),
      m_bDelayedButtonLayout(TRUE), m_pStringMap(nullptr) {
    m_sizeImage = {16, 15};
    m_sizeButton = {23, 22};
    m_cyTopBorder = 3;
    m_cyBottomBorder = 3;
}

CToolBar::~CToolBar() {
    if (m_hbmImageWell) ::DeleteObject(m_hbmImageWell);
    delete static_cast<CMapStringToPtr*>(m_pStringMap);
    m_nCount = 0;
}

// Symbol: ?GetRuntimeClass@CToolBar@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CToolBar__UEBAPEAUCRuntimeClass__XZ(const CToolBar* pThis) {
    return pThis ? pThis->CToolBar::GetRuntimeClass() : CToolBar::GetThisClass();
}

// Symbol: ?GetThisClass@CToolBar@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CToolBar__SAPEAUCRuntimeClass__XZ() {
    return CToolBar::GetThisClass();
}

// Symbol: ?OnNcCreate@CToolBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnNcCreate_CToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(CToolBar* pThis, CREATESTRUCTW* lpCreateStruct) {
    if (!pThis->Default()) return FALSE;
    Control(pThis, TB_BUTTONSTRUCTSIZE, sizeof(Button));
    DropDownArrowWidth();    // Later changes of the metrics have no effect.
    return TRUE;
}

// Symbol: ?SetOwner@CToolBar@@QEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__SetOwner_CToolBar__QEAAXPEAVCWnd___Z(CToolBar* pThis, CWnd* pOwner) {
    const HWND owner = pOwner ? pOwner->m_hWnd : nullptr;
    if (pThis->m_hWnd) Control(pThis, TB_SETPARENT, reinterpret_cast<WPARAM>(owner));
    pThis->m_hWndOwner = owner;
}

// ---------------------------------------------------------------------------
// Sizes

void CToolBar::SetSizes(SIZE button, SIZE image) {
    if (m_hWnd) {
        SendMessageW(TB_SETBITMAPSIZE, 0, MAKELONG(image.cx, image.cy));
        SendMessageW(TB_SETBUTTONSIZE, 0, MAKELONG(button.cx, button.cy));
        Invalidate();
    } else {
        m_sizeButton = button;
        m_sizeImage = image;
    }
}

void CToolBar::SetHeight(int height) {
    if (m_dwStyle & CBRS_BORDER_TOP) height -= borderWidth;
    if (m_dwStyle & CBRS_BORDER_BOTTOM) height -= borderWidth;
    // A small height cuts off the buttons at the bottom.
    const int space = height - m_sizeButton.cy;
    m_cyBottomBorder = space < 0 ? space : space / 2;
    m_cyTopBorder = space - m_cyBottomBorder;
    if (m_hWnd) {
        ::SetWindowPos(m_hWnd, nullptr, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
        Invalidate();
    }
}

CSize CToolBar::GetButtonSize() const {
    return CSize(m_sizeButton.cx, m_sizeButton.cy);
}

int CToolBar::GetHeight() const {
    return m_sizeButton.cy;
}

SIZE CToolBar::GetToolBarCtrlSize() const {
    SIZE size{};
    if (m_hWnd) Control(this, TB_GETMAXSIZE, 0, reinterpret_cast<LPARAM>(&size));
    return size;
}

// Symbol: ?OnSetSizeHelper@CToolBar@@IEAA_JAEAVCSize@@_J@Z
extern "C" __int64 MS_ABI impl__OnSetSizeHelper_CToolBar__IEAA_JAEAVCSize___J_Z(CToolBar* pThis, CSize* pSize, __int64 lParam)
{
    return SetControlSize(pThis, *pSize, lParam);
}

// Symbol: ?OnSetButtonSize@CToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnSetButtonSize_CToolBar__IEAA_J_K_J_Z(CToolBar* pThis, unsigned __int64, __int64 lParam)
{
    return SetControlSize(pThis, pThis->m_sizeButton, lParam);
}

// Symbol: ?OnSetBitmapSize@CToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnSetBitmapSize_CToolBar__IEAA_J_K_J_Z(CToolBar* pThis, unsigned __int64 /*wParam*/, __int64 lParam)
{
    return SetControlSize(pThis, pThis->m_sizeImage, lParam);
}

// The control takes a new font or new settings.
// Symbol: ?OnPreserveZeroBorderHelper@CToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnPreserveZeroBorderHelper_CToolBar__IEAA_J_K_J_Z(
    CToolBar* pThis, unsigned __int64, __int64)
{
    return CalculateWithoutBorders(pThis);
}

// The control takes a new image list. The buttons must not grow for their arrows.
// Symbol: ?OnPreserveSizingPolicyHelper@CToolBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnPreserveSizingPolicyHelper_CToolBar__IEAA_J_K_J_Z(CToolBar* pThis, unsigned __int64, __int64)
{
    if (!HasNewControls()) return pThis->Default();

    std::vector<UINT> styles(std::max<int>(static_cast<int>(pThis->SendMessageW(TB_BUTTONCOUNT)), 0));
    for (size_t i = 0; i < styles.size(); ++i) {
        const int index = static_cast<int>(i);
        styles[i] = pThis->GetButtonStyle(index);
        pThis->SetButtonStyle(index, styles[i] & ~TBSTYLE_DROPDOWN);
    }
    const LRESULT result = pThis->Default();
    for (size_t i = 0; i < styles.size(); ++i) pThis->SetButtonStyle(static_cast<int>(i), styles[i]);
    return result;
}

// ---------------------------------------------------------------------------
// Resources and images

BOOL CToolBar::LoadToolBar(UINT id) {
    return LoadToolBar(MAKEINTRESOURCEW(id));
}

BOOL CToolBar::LoadToolBar(const wchar_t* name) {
    if (!name) return FALSE;
    const HINSTANCE instance = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_TOOLBAR);
    const HRSRC resource = ::FindResourceW(instance, name, RT_TOOLBAR);
    const HGLOBAL global = resource ? ::LoadResource(instance, resource) : nullptr;
    const auto* data = global ? static_cast<const ToolBarData*>(::LockResource(global)) : nullptr;
    const DWORD size = data ? ::SizeofResource(instance, resource) : 0;
    if (size < sizeof(ToolBarData) || (size - sizeof(ToolBarData)) / sizeof(WORD) < data->count) return FALSE;

    const std::vector<UINT> ids(data->Items(), data->Items() + data->count);
    if (!SetButtons(ids.data(), data->count)) return FALSE;
    SetSizes({data->width + imageMarginX, data->height + imageMarginY}, {data->width, data->height});
    return LoadBitmap(name);
}

// Symbol: ?LoadBitmapW@CToolBar@@QEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadBitmapW_CToolBar__QEAAHPEB_W_Z(CToolBar* bar, const wchar_t* name) {
    return bar && bar->LoadBitmap(name);
}

BOOL CToolBar::LoadBitmap(UINT id) {
    return LoadBitmap(MAKEINTRESOURCEW(id));
}

BOOL CToolBar::LoadBitmap(const wchar_t* name) {
    if (!name) return FALSE;
    const HINSTANCE instance = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_BITMAP);
    const HRSRC resource = ::FindResourceW(instance, name, RT_BITMAP);
    const HBITMAP bitmap = resource ? LoadImages(instance, resource) : nullptr;
    if (!bitmap) return FALSE;
    if (!ReplaceImages(this, bitmap)) {
        ::DeleteObject(bitmap);
        return FALSE;
    }
    m_hInstImageWell = instance;    // For new system colors.
    m_hRsrcImageWell = resource;
    return TRUE;
}

BOOL CToolBar::SetBitmap(HBITMAP bitmap) {
    m_hInstImageWell = nullptr;
    m_hRsrcImageWell = nullptr;
    return ReplaceImages(this, bitmap);
}

// Symbol: ?AddReplaceBitmap@CToolBar@@QEAAHPEAUHBITMAP__@@@Z
extern "C" int MS_ABI impl__AddReplaceBitmap_CToolBar__QEAAHPEAUHBITMAP_____Z(
    CToolBar* bar, HBITMAP bitmap) {
    return ReplaceImages(bar, bitmap);
}

// Symbol: ?OnSysColorChange@CToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CToolBar__IEAAXXZ(CToolBar* bar) {
    if (!bar->m_hInstImageWell || !bar->m_hbmImageWell) return;
    const HBITMAP bitmap = LoadImages(static_cast<HINSTANCE>(bar->m_hInstImageWell),
                                      static_cast<HRSRC>(bar->m_hRsrcImageWell));
    if (bitmap && !ReplaceImages(bar, bitmap)) ::DeleteObject(bitmap);
}

// ---------------------------------------------------------------------------
// Buttons

BOOL CToolBar::SetButtons(const UINT* ids, int count) {
    for (int i = CountButtons(this); i > 0; --i) Control(this, TB_DELETEBUTTON);

    int image = 0;
    const int separator = GetStyle() & TBSTYLE_FLAT ? flatSeparatorWidth : separatorWidth;
    for (int i = 0; i < count; ++i) {
        Button button = NewButton();
        if (ids) {
            button.idCommand = ids[i];
            if (ids[i] == ID_SEPARATOR) {
                button.fsStyle = TBSTYLE_SEP;
                button.iBitmap = separator;
            } else {
                button.iBitmap = image++;
            }
        }
        if (!Control(this, TB_ADDBUTTONSA, 1, reinterpret_cast<LPARAM>(&button))) return FALSE;
    }
    m_nCount = CountButtons(this);
    m_bDelayedButtonLayout = TRUE;
    return TRUE;
}

int CToolBar::CommandToIndex(UINT id) const {
    return m_hWnd ? static_cast<int>(Control(this, TB_COMMANDTOINDEX, id)) : -1;
}

UINT CToolBar::GetItemID(int index) const {
    Button button;
    GetButton(this, index, button);
    return button.idCommand;
}

void CToolBar::GetItemRect(int index, LPRECT rect) const {
    if (m_bDelayedButtonLayout) LayoutNow(const_cast<CToolBar*>(this));
    if (!Control(this, TB_GETITEMRECT, index, reinterpret_cast<LPARAM>(rect))) ::SetRectEmpty(rect);
}

UINT CToolBar::GetButtonStyle(int index) const {
    Button button;
    return GetButton(this, index, button) ? StyleOf(button) : 0;
}

void CToolBar::SetButtonStyle(int index, UINT style) {
    Button button;
    if (!GetButton(this, index, button) || StyleOf(button) == style) return;
    SetStyle(button, style);
    SetButton(this, index, button);
    m_bDelayedButtonLayout = TRUE;
}

void CToolBar::GetButtonInfo(int index, UINT& id, UINT& style, int& image) const {
    Button button;
    const bool found = GetButton(this, index, button);
    id = button.idCommand;
    style = found ? StyleOf(button) : 0;
    image = button.iBitmap;
}

// Symbol: ?GetButtonInfo@CToolBar@@QEBAXHAEAI0AEAH@Z
extern "C" void MS_ABI impl__GetButtonInfo_CToolBar__QEBAXHAEAI0AEAH_Z(
    const CToolBar* pThis, int nIndex, UINT* pnID, UINT* pnStyle, int* piImage) {
    pThis->GetButtonInfo(nIndex, *pnID, *pnStyle, *piImage);
}

BOOL CToolBar::SetButtonInfo(int index, UINT id, UINT style, int image) {
    Button old;
    if (!GetButton(this, index, old)) return FALSE;
    Button button = old;
    button.idCommand = id;
    button.iBitmap = image;
    SetStyle(button, style);
    if (!Equal(old, button)) {
        SetButton(this, index, button);
        m_bDelayedButtonLayout = TRUE;
    }
    return TRUE;
}

// The control has a list of strings. Each text is in it once.
BOOL CToolBar::SetButtonText(int index, const wchar_t* text) {
    if (!m_pStringMap) m_pStringMap = new CMapStringToPtr;
    auto& strings = *static_cast<CMapStringToPtr*>(m_pStringMap);
    void* number = nullptr;
    if (!strings.Lookup(text, number)) {
        std::vector<wchar_t> list(text, text + std::wcslen(text));
        list.resize(list.size() + 2);    // An empty string ends the list.
        const LRESULT added = Control(this, TB_ADDSTRINGW, 0, reinterpret_cast<LPARAM>(list.data()));
        if (added == -1) return FALSE;
        number = reinterpret_cast<void*>(added);
        strings.SetAt(text, number);
    }

    Button button;
    if (!GetButton(this, index, button)) return FALSE;
    button.iString = reinterpret_cast<INT_PTR>(number);
    SetButton(this, index, button);
    m_bDelayedButtonLayout = TRUE;
    return TRUE;
}

CString CToolBar::GetButtonText(int index) const {
    CString text;
    GetButtonText(index, text);
    return text;
}

void CToolBar::GetButtonText(int index, CString& text) const {
    text.Empty();
    Button button;
    if (!m_pStringMap || !GetButton(this, index, button)) return;
    auto& strings = *static_cast<CMapStringToPtr*>(m_pStringMap);
    for (auto position = strings.GetStartPosition(); position;) {
        CString string;
        void* number;
        strings.GetNextAssoc(position, string, number);
        if (reinterpret_cast<INT_PTR>(number) == button.iString) {
            text = string;
            return;
        }
    }
}

// Symbol: ?GetButtonText@CToolBar@@QEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" CString* MS_ABI impl__GetButtonText_CToolBar__QEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const CToolBar* pThis, CString* pRet, int nIndex) {
    return new (pRet) CString(pThis->GetButtonText(nIndex));
}

// Symbol: ?GetButtonText@CToolBar@@QEBAXHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetButtonText_CToolBar__QEBAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CToolBar* pThis, int nIndex, CString* pStr) {
    pThis->GetButtonText(nIndex, *pStr);
}

// Symbol: ?get_accName@CToolBar@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accName_CToolBar__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CToolBar* pThis, VARIANT varChild, wchar_t** pszName)
{
    return pThis->CToolBar::get_accName(varChild, pszName);
}

// The name of a button is the text of its tool tip, the second line of the
// string of the command.
HRESULT CToolBar::get_accName(VARIANT child, BSTR* name) {
    if (!name) return E_INVALIDARG;
    *name = nullptr;
    if (child.vt != VT_I4) return E_INVALIDARG;
    if (child.lVal == CHILDID_SELF) {
        std::vector<wchar_t> title(GetWindowTextLengthW() + 1);
        GetWindowTextW(title.data(), static_cast<int>(title.size()));
        *name = ::SysAllocString(title.data());
        return *name ? S_OK : E_OUTOFMEMORY;
    }

    Button button;
    if (child.lVal < 1 || !GetButton(this, child.lVal - 1, button)) return E_INVALIDARG;
    CString text, tip;
    if (text.LoadStringW(button.idCommand)) impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(tip, text, 1, L'\n');
    else tip = GetButtonText(child.lVal - 1);
    *name = ::SysAllocString(tip);
    return *name ? S_OK : E_OUTOFMEMORY;
}

// ---------------------------------------------------------------------------
// Layout

CSize CToolBar::CalcFixedLayout(BOOL stretch, BOOL horizontal) {
    return CalculateLayout(this, (stretch ? layoutStretch : 0) | (horizontal ? layoutHorizontal : 0), -1);
}

// Symbol: ?CalcFixedLayout@CToolBar@@UEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CToolBar__UEAA_AVCSize__HH_Z(
    CToolBar* pThis, CSize* result, BOOL stretch, BOOL horizontal) {
    return new (result) CSize(pThis->CToolBar::CalcFixedLayout(stretch, horizontal));
}

CSize CToolBar::CalcDynamicLayout(int length, DWORD mode) {
    // The size in a dock bar is a fixed one, which a program can override.
    if (length == -1 && !(mode & (layoutMruWidth | layoutCommit)) &&
        (mode & (layoutHorizontalDock | layoutVerticalDock)))
        return CalcFixedLayout(mode & layoutStretch, mode & layoutHorizontalDock);
    return CalculateLayout(this, mode, length);
}

// Symbol: ?CalcDynamicLayout@CToolBar@@UEAA?AVCSize@@HK@Z
extern "C" CSize* MS_ABI impl__CalcDynamicLayout_CToolBar__UEAA_AVCSize__HK_Z(
    CToolBar* pThis, CSize* result, int length, DWORD mode) {
    return new (result) CSize(pThis->CToolBar::CalcDynamicLayout(length, mode));
}

// Symbol: ?CalcLayout@CToolBar@@IEAA?AVCSize@@KH@Z
extern "C" CSize* MS_ABI impl__CalcLayout_CToolBar__IEAA_AVCSize__KH_Z(
    CToolBar* pThis, CSize* result, DWORD mode, int length) {
    return new (result) CSize(CalculateLayout(pThis, mode, length));
}

// Symbol: ?CalcSize@CToolBar@@IEAA?AVCSize@@PEAU_TBBUTTON@@H@Z
extern "C" CSize* MS_ABI impl__CalcSize_CToolBar__IEAA_AVCSize__PEAU_TBBUTTON__H_Z(
    CToolBar* pThis, CSize* result, TBBUTTON* buttons, int count) {
    return new (result) CSize(MeasureButtons(pThis, buttons, count));
}

// Symbol: ?SizeToolBar@CToolBar@@IEAAXPEAU_TBBUTTON@@HHH@Z
extern "C" void MS_ABI impl__SizeToolBar_CToolBar__IEAAXPEAU_TBBUTTON__HHH_Z(
    CToolBar* bar, TBBUTTON* buttons, int count, int length, BOOL vertical) {
    SizeButtons(bar, buttons, count, length, vertical);
}

// Symbol: ?WrapToolBar@CToolBar@@IEAAHPEAU_TBBUTTON@@HH@Z
extern "C" int MS_ABI impl__WrapToolBar_CToolBar__IEAAHPEAU_TBBUTTON__HH_Z(
    CToolBar* bar, TBBUTTON* buttons, int count, int width) {
    return WrapButtons(bar, buttons, count, width);
}

// Symbol: ?Layout@CToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__Layout_CToolBar__IEAAXXZ(CToolBar* bar) {
    LayoutNow(bar);
}

void CToolBar::OnBarStyleChange(DWORD oldStyle, DWORD newStyle) {
    if (m_hWnd && (oldStyle ^ newStyle) & CBRS_BORDER_ANY)
        ::SetWindowPos(m_hWnd, nullptr, 0, 0, 0, 0,
            SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    m_bDelayedButtonLayout = TRUE;
}

// Symbol: ?OnBarStyleChange@CToolBar@@UEAAXKK@Z
extern "C" void MS_ABI impl__OnBarStyleChange_CToolBar__UEAAXKK_Z(
    CToolBar* pThis, DWORD oldStyle, DWORD newStyle) {
    if (pThis) pThis->CToolBar::OnBarStyleChange(oldStyle, newStyle);
}

// Symbol: ?OnNcCalcSize@CToolBar@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CToolBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    CToolBar* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    CRect borders(0, 0, 0, 0);
    pThis->CControlBar::CalcInsideRect(borders, (pThis->m_dwStyle & CBRS_ORIENT_HORZ) != 0);
    RECT& client = lpncsp->rgrc[0];
    client.left += borders.left;
    client.top += borders.top;
    client.right += borders.right;
    client.bottom += borders.bottom;
}

// Symbol: ?OnWindowPosChanging@CToolBar@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CToolBar__IEAAXPEAUtagWINDOWPOS___Z(CToolBar* pThis, WINDOWPOS* lpWndPos) {
    impl__OnWindowPosChanging_CControlBar__QEAAXPEAUtagWINDOWPOS___Z(pThis, lpWndPos);
}

// ---------------------------------------------------------------------------
// Painting

// Symbol: ?OnEraseBkgnd@CToolBar@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CToolBar__IEAAHPEAVCDC___Z(CToolBar* pThis, CDC* pDC) {
    return static_cast<int>(pThis->Default());
}

// Symbol: ?OnNcPaint@CToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CToolBar__IEAAXXZ(CToolBar* pThis) {
    impl__EraseNonClient_CControlBar__QEAAXXZ(pThis);
}

// Symbol: ?OnPaint@CToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CToolBar__IEAAXXZ(CToolBar* pThis) {
    if (pThis->m_bDelayedButtonLayout) LayoutNow(pThis);
    pThis->Default();
}

// ---------------------------------------------------------------------------
// Mouse

// Symbol: ?OnNcHitTest@CToolBar@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CToolBar__IEAA_JVCPoint___Z(CToolBar* pThis, CPoint point) {
    return HTCLIENT;
}

INT_PTR CToolBar::OnToolHitTest(CPoint point, TOOLINFOW* info) const {
    // A child window comes first.
    const INT_PTR child = CWnd::OnToolHitTest(point, info);
    if (child != -1) return child;

    const int count = CountButtons(this);
    for (int i = 0; i < count; ++i) {
        RECT rect{};
        if (!Control(this, TB_GETITEMRECT, i, reinterpret_cast<LPARAM>(&rect))) continue;
        // The edges belong to the button, too.
        ++rect.right;
        ++rect.bottom;
        Button button;
        if (!::PtInRect(&rect, point) || !GetButton(this, i, button) || IsSeparator(button)) continue;
        if (info) {
            info->hwnd = m_hWnd;
            info->rect = rect;
            info->uId = button.idCommand;
            info->lpszText = LPSTR_TEXTCALLBACKW;
        }
        return button.idCommand ? button.idCommand : -1;
    }
    return -1;
}

// Symbol: ?OnToolHitTest@CToolBar@@UEBA_JVCPoint@@PEAUtagTOOLINFOW@@@Z
extern "C" __int64 MS_ABI impl__OnToolHitTest_CToolBar__UEBA_JVCPoint__PEAUtagTOOLINFOW___Z(
    const CToolBar* pThis, CPoint point, TOOLINFOW* pTI) {
    return pThis->CToolBar::OnToolHitTest(point, pTI);
}

// ---------------------------------------------------------------------------
// Updating while the program is idle

void CToolBar::OnUpdateCmdUI(CFrameWnd* target, BOOL disableIfNoHandler) {
    CToolCmdUI state;
    state.m_pOther = this;
    state.m_nIndexMax = CountButtons(this);
    for (state.m_nIndex = 0; state.m_nIndex < state.m_nIndexMax; ++state.m_nIndex) {
        Button button;
        if (!GetButton(this, state.m_nIndex, button) || IsSeparator(button)) continue;
        state.m_nID = button.idCommand;
        // The bar itself is asked first.
        if (CWnd::OnCmdMsg(0, reflectedUpdate, &state, nullptr)) continue;
        if (CWnd::OnCmdMsg(state.m_nID, CN_UPDATE_COMMAND_UI, &state, nullptr)) continue;
        state.DoUpdate(target, disableIfNoHandler);
    }
    UpdateDialogControls(target, disableIfNoHandler);
}

// Symbol: ?OnUpdateCmdUI@CToolBar@@UEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CToolBar__UEAAXPEAVCFrameWnd__H_Z(CToolBar* pThis, CFrameWnd* pTarget, int bDisableIfNoHndler) {
    pThis->CToolBar::OnUpdateCmdUI(pTarget, bDisableIfNoHndler);
}

// ---------------------------------------------------------------------------
// Functions that the class of Microsoft does not have

void CToolBar::SetToolTips(CToolTipCtrl* tips) {
    if (m_hWnd) Control(this, TB_SETTOOLTIPS, reinterpret_cast<WPARAM>(tips ? tips->m_hWnd : nullptr));
}

CToolTipCtrl* CToolBar::GetToolTips() const {
    if (!m_hWnd) return nullptr;
    return static_cast<CToolTipCtrl*>(CWnd::FromHandle(reinterpret_cast<HWND>(Control(this, TB_GETTOOLTIPS))));
}

void CToolBar::EnableDocking(DWORD dwDockStyle) {
    impl__EnableDocking_CControlBar__QEAAXK_Z(this, dwDockStyle);
}

BOOL CToolBar::IsFloating() const {
    return impl__IsFloating_CControlBar__QEBAHXZ(this);
}

// ---------------------------------------------------------------------------
// Message map

LRESULT CToolBar::OnNcCreateMessage(WPARAM, LPARAM create) {
    return impl__OnNcCreate_CToolBar__IEAAHPEAUtagCREATESTRUCTW___Z(this, reinterpret_cast<CREATESTRUCTW*>(create));
}

LRESULT CToolBar::OnSetButtonSize(WPARAM wParam, LPARAM lParam) {
    return impl__OnSetButtonSize_CToolBar__IEAA_J_K_J_Z(this, wParam, lParam);
}

LRESULT CToolBar::OnSetBitmapSize(WPARAM wParam, LPARAM lParam) {
    return impl__OnSetBitmapSize_CToolBar__IEAA_J_K_J_Z(this, wParam, lParam);
}

void CToolBar::OnPaint() {
    impl__OnPaint_CToolBar__IEAAXXZ(this);
}

void CToolBar::OnNcPaint() {
    impl__OnNcPaint_CToolBar__IEAAXXZ(this);
}

void CToolBar::OnSysColorChange() {
    impl__OnSysColorChange_CToolBar__IEAAXXZ(this);
}

OPENMFC_BEGIN_MESSAGE_MAP(CToolBar, CControlBar)
    ON_MESSAGE(WM_NCCREATE, &ThisClass::OnNcCreateMessage)
    ON_MESSAGE(TB_SETBUTTONSIZE, &ThisClass::OnSetButtonSize)
    ON_MESSAGE(TB_SETBITMAPSIZE, &ThisClass::OnSetBitmapSize)
    ON_WM_PAINT()
    OPENMFC_MAP_ENTRY(WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_v_v_v, &ThisClass::OnSysColorChange)
    OPENMFC_MAP_ENTRY(WM_NCPAINT, 0, 0, 0, AfxSig_v_v_v, &ThisClass::OnNcPaint)
    OPENMFC_EXPORTED_HANDLER(WM_NCHITTEST, 0, 0, 0, AfxSig_l_p, impl__OnNcHitTest_CToolBar__IEAA_JVCPoint___Z)
    OPENMFC_EXPORTED_HANDLER(WM_ERASEBKGND, 0, 0, 0, AfxSig_b_D_v, impl__OnEraseBkgnd_CToolBar__IEAAHPEAVCDC___Z)
    OPENMFC_EXPORTED_HANDLER(WM_NCCALCSIZE, 0, 0, 0, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CToolBar__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z)
    OPENMFC_EXPORTED_HANDLER(WM_WINDOWPOSCHANGING, 0, 0, 0, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanging_CToolBar__IEAAXPEAUtagWINDOWPOS___Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETTINGCHANGE, 0, 0, 0, AfxSig_l_w_l, impl__OnPreserveZeroBorderHelper_CToolBar__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_SETFONT, 0, 0, 0, AfxSig_l_w_l, impl__OnPreserveZeroBorderHelper_CToolBar__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(TB_SETDISABLEDIMAGELIST, 0, 0, 0, AfxSig_l_w_l, impl__OnPreserveSizingPolicyHelper_CToolBar__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(TB_SETHOTIMAGELIST, 0, 0, 0, AfxSig_l_w_l, impl__OnPreserveSizingPolicyHelper_CToolBar__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(TB_SETIMAGELIST, 0, 0, 0, AfxSig_l_w_l, impl__OnPreserveSizingPolicyHelper_CToolBar__IEAA_J_K_J_Z)
END_MESSAGE_MAP()

// Symbol: ?GetMessageMap@CToolBar@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* impl__GetMessageMap_CToolBar__MEBAPEBUAFX_MSGMAP__XZ(const void*) {
    return CToolBar::GetThisMessageMap();
}

// Symbol: ?GetThisMessageMap@CToolBar@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* impl__GetThisMessageMap_CToolBar__KAPEBUAFX_MSGMAP__XZ() {
    return CToolBar::GetThisMessageMap();
}
