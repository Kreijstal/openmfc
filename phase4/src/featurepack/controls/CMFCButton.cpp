// Owner-drawn push, check and radio buttons.
#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCButtonSupport.h"
#include <algorithm>
#include <memory>
#include <uxtheme.h>
#include <vssym32.h>
#include "detail/MessageMapEntries.h"
extern "C" UINT impl__AFX_WM_UPDATETOOLTIPS__3IA;

extern "C" int impl__m_bWinXPTheme_CMFCButton__1HA;
extern "C" int impl__m_bWinXPThemeWasChecked_CMFCButton__1HA;
extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);
extern "C" CSize* MS_ABI impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" void MS_ABI impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC*, int, const CRect*, int, const CSize*);
extern "C" int MS_ABI impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    const char*, CString*, int);
extern "C" void* MS_ABI impl___0CTagManager__QEAA_PEB_W_Z(void*, const wchar_t*);
extern "C" void MS_ABI impl___1CTagManager__UEAA_XZ(void*);
extern "C" int MS_ABI impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(void*, const wchar_t*, int*);
extern "C" int MS_ABI impl__ReadInt_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAH_Z(
    void*, const CString*, int*);
extern "C" int MS_ABI impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
    void*, const wchar_t*, CString*, int);

using namespace openmfc::detail::button;

extern "C" LRESULT MS_ABI impl__OnUpdateToolTips_CMFCButton__IEAA_J_K_J_Z(CMFCButton* self, WPARAM, LPARAM);
OPENMFC_BEGIN_MESSAGE_MAP(CMFCButton, CWnd)
    ON_MESSAGE(BM_SETIMAGE, &CMFCButton::OnSetImage)
    ON_MESSAGE(BM_GETIMAGE, &CMFCButton::OnGetImage)
    ON_MESSAGE(BM_SETCHECK, &CMFCButton::OnSetCheck)
    ON_MESSAGE(BM_GETCHECK, &CMFCButton::OnGetCheck)
    ON_MESSAGE(WM_SETFONT, &CMFCButton::OnSetFont)
    ON_MESSAGE(WM_GETFONT, &CMFCButton::OnGetFont)
    ON_MESSAGE(WM_CANCELMODE, &CMFCButton::OnCancelMode)
    ON_MESSAGE(0x37c, &CMFCButton::OnInitControl)
    ON_WM_DESTROY()
    ON_WM_ENABLE()
    ON_WM_KILLFOCUS()
    ON_WM_TIMER()
    ON_WM_SIZE()
    ON_WM_SETCURSOR()
    ON_WM_ERASEBKGND()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONUP()
    ON_WM_LBUTTONDBLCLK()
    ON_WM_MOUSEMOVE()
    OPENMFC_EXPORTED_HANDLER(0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&impl__AFX_WM_UPDATETOOLTIPS__3IA), impl__OnUpdateToolTips_CMFCButton__IEAA_J_K_J_Z)
END_MESSAGE_MAP()

namespace {
constexpr UINT_PTR RepeatTimer = 0xec0d;

void NotifyClick(HWND hwnd) {
    if (HWND parent = ::GetParent(hwnd))
        ::SendMessageW(parent, WM_COMMAND, MAKEWPARAM(::GetDlgCtrlID(hwnd), BN_CLICKED), reinterpret_cast<LPARAM>(hwnd));
}

CMFCButton* RadioSibling(HWND hwnd) {
    auto* wnd = static_cast<CWnd*>(CWnd::FromHandlePermanent(hwnd));
    if (!wnd || !wnd->IsKindOf(CMFCButton::GetThisClass())) return nullptr;
    auto* button = static_cast<CMFCButton*>(wnd);
    return button->m_bRadioButton ? button : nullptr;
}

void ReleaseButton(CMFCButton& button) {
    const auto hwnd = button.GetSafeHwnd();
    button.m_bHighlighted = button.m_bHover = button.m_bCaptured = FALSE;
    button.m_bPushed = button.m_bClickedInside = FALSE;
    if (hwnd) {
        ::KillTimer(hwnd, RepeatTimer);
        if (::GetCapture() == hwnd) ::ReleaseCapture();
        Refresh(button);
    }
}
} // namespace

CMFCButton::CMFCButton() = default;
CMFCButton::~CMFCButton() { DestroyToolTip(*this); }

BOOL CMFCButton::Create(const wchar_t* caption, DWORD style, const RECT& rect, CWnd* parent, UINT id) {
    return CButton::Create(caption, style, rect, parent, id);
}

void CMFCButton::InitStyle(DWORD style) {
    const auto kind = style & BS_TYPEMASK;
    m_bCheckButton = kind == BS_CHECKBOX || kind == BS_AUTOCHECKBOX;
    m_bRadioButton = kind == BS_RADIOBUTTON || kind == BS_AUTORADIOBUTTON;
    m_bAutoCheck = kind == BS_AUTOCHECKBOX || kind == BS_AUTORADIOBUTTON;
    if (m_bCheckButton || m_bRadioButton) {
        switch (style & BS_CENTER) {
        case BS_LEFT: m_nAlignStyle = 0; break;
        case BS_RIGHT: m_nAlignStyle = 1; break;
        case BS_CENTER: m_nAlignStyle = 2; break;
        }
    }
    if (!impl__m_bWinXPThemeWasChecked_CMFCButton__1HA) {
        if (!impl__m_bWinXPTheme_CMFCButton__1HA) impl__m_bWinXPTheme_CMFCButton__1HA = ::IsAppThemed();
        impl__m_bWinXPThemeWasChecked_CMFCButton__1HA = TRUE;
    }
}

BOOL CMFCButton::PreCreateWindow(CREATESTRUCTW& create) {
    InitStyle(create.style);
    create.style = (create.style & ~BS_TYPEMASK) | BS_OWNERDRAW;
    return CWnd::PreCreateWindow(create);
}

void CMFCButton::PreSubclassWindow() {
    CWnd::PreSubclassWindow();
    if (!m_hWnd) return;
    auto style = ::GetWindowLongPtrW(m_hWnd, GWL_STYLE);
    if ((style & BS_TYPEMASK) != BS_OWNERDRAW) {
        InitStyle(static_cast<DWORD>(style));
        ::SetWindowLongPtrW(m_hWnd, GWL_STYLE, (style & ~BS_TYPEMASK) | BS_OWNERDRAW);
    }
}

BOOL CMFCButton::IsOwnerDraw() const { return (GetButtonStyle() & BS_TYPEMASK) == BS_OWNERDRAW; }

void CMFCButton::UncheckRadioButtonsInGroup() {
    HWND parent = ::GetParent(m_hWnd);
    if (!parent) return;
    const HWND first = ::GetNextDlgGroupItem(parent, m_hWnd, FALSE);
    for (HWND w = first; w && w != m_hWnd;) {
        if (auto* other = RadioSibling(w)) {
            other->m_bChecked = FALSE;
            ::SetWindowLongPtrW(w, GWL_STYLE, ::GetWindowLongPtrW(w, GWL_STYLE) & ~WS_TABSTOP);
            Refresh(*other);
        }
        HWND next = ::GetNextDlgGroupItem(parent, w, FALSE);
        if (next == first || next == w) break;
        w = next;
    }
    ::SetWindowLongPtrW(m_hWnd, GWL_STYLE, ::GetWindowLongPtrW(m_hWnd, GWL_STYLE) | WS_TABSTOP);
}

BOOL CMFCButton::CheckNextPrevRadioButton(BOOL next) {
    if (!m_bRadioButton || !m_hWnd) return FALSE;
    HWND parent = ::GetParent(m_hWnd);
    if (auto* other = RadioSibling(::GetNextDlgGroupItem(parent, m_hWnd, !next))) {
        if (other != this) {
            other->OnSetCheck(TRUE, 0);
            HWND hwnd = other->GetSafeHwnd();
            ::SetFocus(hwnd);
            NotifyClick(hwnd);
            return TRUE;
        }
    }
    return FALSE;
}

LRESULT CMFCButton::OnGetCheck(WPARAM, LPARAM) {
    return (m_bCheckButton || m_bRadioButton) && m_bChecked ? BST_CHECKED : BST_UNCHECKED;
}

LRESULT CMFCButton::OnSetCheck(WPARAM checked, LPARAM) {
    if ((m_bCheckButton || m_bRadioButton) && m_bChecked != (checked != 0)) {
        m_bChecked = checked != 0;
        if (m_bRadioButton && m_bChecked) UncheckRadioButtonsInGroup();
        Refresh(*this);
    }
    return 0;
}

void CMFCButton::SetImage(HICON icon, BOOL destroy, HICON hot, BOOL alpha) {
    SetIcons(*this, icon, destroy, hot, FALSE, nullptr, alpha);
}

void CMFCButton::ClearImages(BOOL checked) {
    m_sizeImage = CSize();
    m_nStdImageId = m_nStdImageDisabledId = -1;
    for (int i = 0; i < 3; ++i) m_images[(checked ? 3 : 0) + i].Clear();
}

void CMFCButton::CleanUp() {
    ClearImages(FALSE);
    ClearImages(TRUE);
}

LRESULT CMFCButton::OnSetImage(WPARAM type, LPARAM image) {
    if (type == IMAGE_BITMAP) SetBitmaps(*this, reinterpret_cast<HBITMAP>(image), FALSE, nullptr, TRUE, FALSE, nullptr);
    if (type == IMAGE_ICON) SetImage(reinterpret_cast<HICON>(image), FALSE);
    return 0;
}

LRESULT CMFCButton::OnGetImage(WPARAM type, LPARAM) {
    if (type == IMAGE_BITMAP) return reinterpret_cast<LRESULT>(m_images[0].GetImageWell());
    if (type == IMAGE_ICON && m_images[0].GetCount()) return reinterpret_cast<LRESULT>(m_images[0].ExtractIcon(0));
    return 0;
}

LRESULT CMFCButton::OnSetFont(WPARAM font, LPARAM redraw) {
    m_hFont = reinterpret_cast<HFONT>(font);
    if (redraw) Refresh(*this);
    return 0;
}

LRESULT CMFCButton::OnGetFont(WPARAM, LPARAM) { return reinterpret_cast<LRESULT>(m_hFont); }

CFont* CMFCButton::SelectFont(CDC* dc) {
    if (!dc || !dc->GetSafeHdc()) return nullptr;
    if (m_hFont && ::GetObjectType(m_hFont) != OBJ_FONT) m_hFont = nullptr;
    HGDIOBJ font = m_hFont ? static_cast<HGDIOBJ>(m_hFont) : ::GetStockObject(DEFAULT_GUI_FONT);
    return static_cast<CFont*>(CGdiObject::FromHandle(::SelectObject(dc->GetSafeHdc(), font)));
}

void CMFCButton::SetTextColor(COLORREF color) { m_clrRegular = color; }
void CMFCButton::SetTextHotColor(COLORREF color) { m_clrHover = color; }
void CMFCButton::SetFaceColor(COLORREF color, BOOL redraw) {
    m_clrFace = color;
    if (redraw) Refresh(*this);
}

void CMFCButton::SetTooltip(const wchar_t* tooltip) {
    if (!tooltip || !*tooltip) {
        if (m_pToolTip) m_pToolTip->Activate(FALSE);
        return;
    }
    if (!m_hWnd) return;
    if (!m_pToolTip) {
        auto tip = std::make_unique<CToolTipCtrl>();
        if (!tip->Create(this, TTS_ALWAYSTIP) || !tip->AddTool(this, tooltip)) return;
        m_pToolTip = tip.release();
    } else {
        m_pToolTip->UpdateTipText(tooltip, this);
    }
    m_pToolTip->Activate(TRUE);
}

void CMFCButton::EnableFullTextTooltip(BOOL enable) {
    m_bFullTextTooltip = m_bDelayFullTextTooltipSet = enable;
}

LRESULT CMFCButton::OnInitControl(WPARAM size, LPARAM data) {
    if (!data || size > INT_MAX) return 0;
    CString xml;
    impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
        reinterpret_cast<const char*>(data), &xml, static_cast<int>(size));
    alignas(CTagManager) BYTE properties[sizeof(CTagManager)]{};
    impl___0CTagManager__QEAA_PEB_W_Z(properties, xml.GetString());
    const std::unique_ptr<void, decltype(&impl___1CTagManager__UEAA_XZ)> release(properties, impl___1CTagManager__UEAA_XZ);
    CString style(L"MFCButton_Style"), tooltip;
    int value;
    if (impl__ReadInt_CTagManager__QEAAHAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAH_Z(
            properties, &style, &value) && value >= 4 && value <= 7) {
        // The dialog editor stores 3-D, flat, no borders and semi-flat.
        static constexpr int styles[] = {0, 1, 3, 2};   // CMFCButton::FlatStyle
        m_nFlatStyle = styles[value - 4];
    }
    if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(properties, L"MFCButton_Autosize", &value) && value)
        SizeToContent();
    if (impl__ReadBoolProp__YAHAEAVCTagManager__PEB_WAEAH_Z(properties, L"MFCButton_FullTextTool", &value))
        EnableFullTextTooltip(value);
    if (impl__ExcludeTag_CTagManager__QEAAHPEB_WAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(
            properties, L"MFCButton_Tooltip", &tooltip, TRUE)) SetTooltip(tooltip.GetString());
    return 0;
}

BOOL CMFCButton::PreTranslateMessage(MSG* message) {
    if (!message) return FALSE;
    if (m_pToolTip && message->message >= WM_MOUSEFIRST && message->message <= WM_MOUSELAST)
        ::SendMessageW(m_pToolTip->GetSafeHwnd(), TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(message));
    if (message->message == WM_KEYDOWN && m_hWnd) {
        if (message->wParam == VK_RETURN && !CMFCPopupMenu::GetActiveMenu()) {
            NotifyClick(m_hWnd);
            return TRUE;
        }
        if (m_bAutoCheck) {
            switch (message->wParam) {
            case VK_SPACE:
                if (m_bCheckButton) {
                    OnSetCheck(!m_bChecked, 0);
                    NotifyClick(m_hWnd);
                    return TRUE;
                }
                break;
            case VK_LEFT: case VK_UP:
                if (CheckNextPrevRadioButton(FALSE)) return TRUE;
                break;
            case VK_RIGHT: case VK_DOWN:
                if (CheckNextPrevRadioButton(TRUE)) return TRUE;
                break;
            }
        }
    }
    return CWnd::PreTranslateMessage(message);
}

void CMFCButton::OnLButtonDown(UINT, CPoint) {
    if (!m_hWnd || !::IsWindowEnabled(m_hWnd)) return;
    if (m_bResponseOnButtonDown) {
        NotifyClick(m_hWnd);
        return;
    }
    ::SetFocus(m_hWnd);
    ::SetCapture(m_hWnd);
    m_bCaptured = m_bClickedInside = m_bHighlighted = m_bPushed = TRUE;
    if (m_nAutoRepeatTimeDelay > 0) ::SetTimer(m_hWnd, RepeatTimer, m_nAutoRepeatTimeDelay, nullptr);
    Refresh(*this);
}

void CMFCButton::OnLButtonDblClk(UINT flags, CPoint point) {
    m_bWasDblClk = TRUE;
    OnLButtonDown(flags, point);
}

void CMFCButton::OnLButtonUp(UINT, CPoint point) {
    RECT bounds{};
    ::GetClientRect(m_hWnd, &bounds);
    bool click = m_bClickedInside && ::PtInRect(&bounds, point);
    ReleaseButton(*this);
    m_bWasDblClk = FALSE;
    if (click) {
        if (m_bAutoCheck) OnSetCheck(m_bRadioButton || !m_bChecked, 0);
        NotifyClick(m_hWnd);
    }
}

void CMFCButton::OnMouseMove(UINT flags, CPoint point) {
    if (!m_hWnd || !::IsWindowEnabled(m_hWnd)) return;
    RECT bounds{};
    ::GetClientRect(m_hWnd, &bounds);
    const BOOL inside = ::PtInRect(&bounds, point);
    if (!inside && !m_bClickedInside) {
        ReleaseButton(*this);
        return;
    }
    if (!m_bCaptured && inside && !(flags & MK_LBUTTON) && !::GetCapture()) {
        ::SetCapture(m_hWnd);
        m_bCaptured = TRUE;
    }
    const BOOL pushed = inside && m_bClickedInside && (flags & MK_LBUTTON);
    if (m_bHighlighted != inside || pushed != m_bPushed) {
        m_bPushed = pushed;
        m_bHover = m_bHighlighted = inside;
        Refresh(*this);
    }
}

LRESULT CMFCButton::OnCancelMode(WPARAM, LPARAM) {
    ReleaseButton(*this);
    return Default();
}

void CMFCButton::OnEnable(BOOL enable) {
    if (!enable) ReleaseButton(*this);
    Refresh(*this);
    Default();
}

void CMFCButton::OnKillFocus(CWnd*) {
    ReleaseButton(*this);
    Default();
}

void CMFCButton::OnDestroy() {
    DestroyToolTip(*this);
    Default();
}

void CMFCButton::OnSize(UINT, int, int) {
    m_bDelayFullTextTooltipSet = m_bFullTextTooltip;
    Default();
}

void CMFCButton::OnTimer(UINT_PTR id) {
    if (id == RepeatTimer && m_bPushed && m_bHighlighted) {
        NotifyClick(m_hWnd);
        return;
    }
    Default();
}

BOOL CMFCButton::OnSetCursor(CWnd*, UINT hit, UINT) {
    if (m_hCursor && hit == HTCLIENT) {
        ::SetCursor(m_hCursor);
        return TRUE;
    }
    return static_cast<BOOL>(Default());
}

HRESULT CMFCButton::get_accState(VARIANT child, VARIANT* state) {
    if (!state) return E_INVALIDARG;
    HRESULT result = CWnd::get_accState(child, state);
    if (FAILED(result) || state->vt != VT_I4) return result;
    if (m_bPushed) state->lVal |= STATE_SYSTEM_PRESSED;
    if (m_bChecked) state->lVal |= m_bRadioButton ? STATE_SYSTEM_SELECTED : STATE_SYSTEM_CHECKED;
    return result;
}

CSize CMFCButton::SizeToContent(BOOL calcOnly) {
    if (!m_hWnd) return CSize();
    auto text = Caption(*this);
    RECT bounds{};
    if (HDC hdc = ::GetDC(m_hWnd)) {
        const int saved = ::SaveDC(hdc);
        SelectFont(impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(hdc));
        ::DrawTextW(hdc, text.GetString(), text.GetLength(), &bounds, DT_CALCRECT | DT_SINGLELINE);
        ::RestoreDC(hdc, saved);
        ::ReleaseDC(m_hWnd, hdc);
    }
    const int mx = GetImageHorzMargin(), my = GetVertMargin();
    CSize size(bounds.right, bounds.bottom);
    if (m_bTopImage) {
        size.cx = (std::max)(m_sizeImage.cx, size.cx);
        size.cy += m_sizeImage.cy + (size.cy && m_sizeImage.cy ? my : 0);
    } else {
        size.cy = (std::max)(m_sizeImage.cy, size.cy);
        size.cx += m_sizeImage.cx;
    }
    size.cx += mx * (text.IsEmpty() ? 1 : 2);
    size.cy += 2 * my;
    if (!calcOnly) ::SetWindowPos(m_hWnd, nullptr, 0, 0, size.cx, size.cy, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    return size;
}

void CMFCButton::OnDrawParentBackground(CDC* dc, CRect rect) {
    HDC hdc = dc->GetSafeHdc();
    if (!m_hWnd || FAILED(::DrawThemeParentBackground(m_hWnd, hdc, rect)))
        ::FillRect(hdc, rect, ::GetSysColorBrush(COLOR_BTNFACE));
}

void CMFCButton::OnFillBackground(CDC* dc, const CRect& rect) {
    if (m_bTransparent) {
        OnDrawParentBackground(dc, rect);
        return;
    }
    HDC hdc = dc->GetSafeHdc();
    COLORREF color = m_clrFace == CLR_INVALID ? ::GetSysColor(COLOR_BTNFACE) : m_clrFace;
    if (m_bChecked && m_bHighlightChecked && !m_bHighlighted) color = ::GetSysColor(COLOR_3DLIGHT);
    COLORREF old = ::SetDCBrushColor(hdc, color);
    ::FillRect(hdc, rect, static_cast<HBRUSH>(::GetStockObject(DC_BRUSH)));
    ::SetDCBrushColor(hdc, old);
}

void CMFCButton::OnDrawBorder(CDC* dc, CRect& rect, UINT state) {
    if (m_nFlatStyle == 3) return;
    HDC hdc = dc->GetSafeHdc();
    const bool down = (state & ODS_SELECTED) || m_bPushed || m_bChecked;
    const bool highlight = down || m_bHighlighted || (state & ODS_FOCUS);
    bool drawn = false;
    if (m_nFlatStyle == 0 && !m_bDontUseWinXPTheme && impl__m_bWinXPTheme_CMFCButton__1HA) {
        if (HTHEME theme = ::OpenThemeData(m_hWnd, L"BUTTON")) {
            int value = (state & ODS_DISABLED) ? PBS_DISABLED : down ? PBS_PRESSED :
                m_bHighlighted ? PBS_HOT : (state & (ODS_DEFAULT | ODS_FOCUS)) ? PBS_DEFAULTED : PBS_NORMAL;
            drawn = SUCCEEDED(::DrawThemeBackground(theme, hdc, BP_PUSHBUTTON, value, rect, nullptr));
            ::CloseThemeData(theme);
        }
    }
    if (!drawn && (m_nFlatStyle != 1 || highlight))
        ::DrawEdge(hdc, rect, down ? EDGE_SUNKEN : EDGE_RAISED, BF_RECT | (m_nFlatStyle ? BF_SOFT : 0));
    rect.DeflateRect(2, 2);
    if (!drawn && down) rect.OffsetRect(m_sizePushOffset.cx, m_sizePushOffset.cy);
}

void CMFCButton::OnDrawFocusRect(CDC* dc, const CRect& rect) {
    CRect focus = rect;
    focus.DeflateRect(1, 1);
    ::DrawFocusRect(dc->GetSafeHdc(), focus);
}

void CMFCButton::OnDrawText(CDC* dc, const CRect& rect, const CString& text, UINT flags, UINT state) {
    auto hdc = dc->GetSafeHdc();
    COLORREF color = m_bHighlighted && m_clrHover != CLR_INVALID ? m_clrHover : m_clrRegular;
    if (color == CLR_INVALID) color = ::GetSysColor(COLOR_BTNTEXT);
    if ((state & ODS_DISABLED) && m_bGrayDisabled) color = ::GetSysColor(COLOR_GRAYTEXT);
    auto previous = ::SetTextColor(hdc, color);
    auto mode = ::SetBkMode(hdc, TRANSPARENT);
    CRect bounds = rect;
    ::DrawTextW(hdc, text.GetString(), text.GetLength(), bounds, flags);
    ::SetBkMode(hdc, mode);
    ::SetTextColor(hdc, previous);
}

void CMFCButton::OnDraw(CDC* dc, const CRect& rect, UINT state) {
    auto text = Caption(*this);
    CRect bounds = rect;
    const bool disabled = (state & ODS_DISABLED) != 0;
    if (m_sizeImage.cx && m_sizeImage.cy) {
        auto center = rect.CenterPoint();
        int x = center.x - m_sizeImage.cx / 2, y = center.y - m_sizeImage.cy / 2;
        if (!text.IsEmpty()) {
            const int gap = GetImageHorzMargin() / 2;
            if (m_bTopImage) {
                y = rect.top + GetVertMargin() / 2;
                bounds.top = y + m_sizeImage.cy + GetVertMargin();
            } else if (m_bRightImage) {
                x = rect.right - gap - m_sizeImage.cx;
                bounds.right = x - gap;
            } else {
                x = rect.left + gap;
                bounds.left = x + m_sizeImage.cx + gap;
            }
        }
        CRect icon(CPoint(x, y), m_sizeImage);
        if (m_nStdImageId >= 0) {
            int id = disabled && m_nStdImageDisabledId > 0 ? m_nStdImageDisabledId : m_nStdImageId;
            impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
                dc, id, &icon, m_stdImageState, &m_sizeImage);
        } else {
            const int first = m_bChecked && m_images[3].GetCount() ? 3 : 0;
            int index = first + (disabled ? 2 : m_bHighlighted ? 1 : 0);
            if (!m_images[index].GetCount()) index = first;
            if (m_images[index].GetCount()) {
                const BYTE alpha = disabled && m_bGrayDisabled && index == first ? 128 : 255;
                m_images[index].DrawEx(dc, icon, 0, 0, 0, CRect(), alpha);
            }
        }
    }
    if (!text.IsEmpty()) {
        HDC hdc = dc->GetSafeHdc();
        const int saved = ::SaveDC(hdc);
        SelectFont(dc);
        UINT flags = DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS;
        flags |= m_nAlignStyle == 0 ? DT_LEFT : m_nAlignStyle == 1 ? DT_RIGHT : DT_CENTER;
        if (state & ODS_NOACCEL) flags |= DT_HIDEPREFIX;
        OnDrawText(dc, bounds, text, flags, state);
        if (m_bFullTextTooltip && m_bDelayFullTextTooltipSet) {
            RECT extent{};
            ::DrawTextW(hdc, text.GetString(), text.GetLength(), &extent, DT_CALCRECT | DT_SINGLELINE);
            SetTooltip(extent.right > bounds.Width() ? text.GetString() : nullptr);
            m_bDelayFullTextTooltipSet = FALSE;
        }
        ::RestoreDC(hdc, saved);
    }
}

void CMFCButton::DrawItem(DRAWITEMSTRUCT* item) {
    if (!item || !item->hDC) return;
    auto* dc = impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(item->hDC);
    if (!dc) return;
    const int saved = ::SaveDC(item->hDC);
    CRect bounds(item->rcItem);
    OnFillBackground(dc, bounds);
    OnDrawBorder(dc, bounds, item->itemState);
    OnDraw(dc, bounds, item->itemState);
    if (m_bDrawFocus && (item->itemState & ODS_FOCUS) && !(item->itemState & ODS_NOFOCUSRECT))
        OnDrawFocusRect(dc, bounds);
    ::RestoreDC(item->hDC, saved);
}

BOOL CMFCButton::OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) {
    if (message == WM_DRAWITEM && lp) {
        DrawItem(reinterpret_cast<DRAWITEMSTRUCT*>(lp));
        if (result) *result = TRUE;
        return TRUE;
    }
    return CWnd::OnChildNotify(message, wp, lp, result);
}

// Button export adapters use qualified calls for SDK base invocations.
// Symbol: ?OnSetCursor@CMFCButton@@IEAAHPEAVCWnd@@II@Z
extern "C" BOOL MS_ABI impl__OnSetCursor_CMFCButton__IEAAHPEAVCWnd__II_Z(
    CMFCButton* self, CWnd* wnd, UINT hit, UINT message) {
    return self->CMFCButton::OnSetCursor(wnd, hit, message);
}
// Symbol: ?OnSetFont@CMFCButton@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CMFCButton__IEAAXPEAVCFont__H_Z(
    CMFCButton* self, CFont* font, BOOL redraw) {
    self->OnSetFont(font ? reinterpret_cast<WPARAM>(font->GetSafeHandle()) : 0, redraw);
}
// Symbol: ?OnSetImage@CMFCButton@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnSetImage_CMFCButton__IEAA_J_K_J_Z(CMFCButton* self, WPARAM wp, LPARAM lp) {
    return self->CMFCButton::OnSetImage(wp, lp);
}
// Symbol: ?OnGetImage@CMFCButton@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnGetImage_CMFCButton__IEAA_J_K_J_Z(CMFCButton* self, WPARAM wp, LPARAM lp) {
    return self->CMFCButton::OnGetImage(wp, lp);
}
// Symbol: ?OnGetCheck@CMFCButton@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnGetCheck_CMFCButton__IEAA_J_K_J_Z(CMFCButton* self, WPARAM wp, LPARAM lp) {
    return self->CMFCButton::OnGetCheck(wp, lp);
}
// Symbol: ?OnSetCheck@CMFCButton@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnSetCheck_CMFCButton__IEAA_J_K_J_Z(CMFCButton* self, WPARAM wp, LPARAM lp) {
    return self->CMFCButton::OnSetCheck(wp, lp);
}
// Symbol: ?OnInitControl@CMFCButton@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnInitControl_CMFCButton__IEAA_J_K_J_Z(CMFCButton* self, WPARAM wp, LPARAM lp) {
    return self->CMFCButton::OnInitControl(wp, lp);
}
// Symbol: ?OnSize@CMFCButton@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCButton__IEAAXIHH_Z(CMFCButton* self, UINT type, int cx, int cy) {
    self->CMFCButton::OnSize(type, cx, cy);
}
// Symbol: ?OnTimer@CMFCButton@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCButton__IEAAX_K_Z(CMFCButton* self, UINT_PTR id) {
    self->CMFCButton::OnTimer(id);
}
// Symbol: ?OnUpdateToolTips@CMFCButton@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnUpdateToolTips_CMFCButton__IEAA_J_K_J_Z(CMFCButton* self, WPARAM, LPARAM) {
    if (self->m_pToolTip) ::SendMessageW(self->m_pToolTip->GetSafeHwnd(), TTM_UPDATE, 0, 0);
    return 0;
}
// Symbol: ?PreCreateWindow@CMFCButton@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" BOOL MS_ABI impl__PreCreateWindow_CMFCButton__MEAAHAEAUtagCREATESTRUCTW___Z(
    CMFCButton* self, CREATESTRUCTW* create) {
    return create && self->CMFCButton::PreCreateWindow(*create);
}
// Symbol: ?PreSubclassWindow@CMFCButton@@MEAAXXZ
extern "C" void MS_ABI impl__PreSubclassWindow_CMFCButton__MEAAXXZ(CMFCButton* self) {
    self->CMFCButton::PreSubclassWindow();
}
// Symbol: ?PreTranslateMessage@CMFCButton@@UEAAHPEAUtagMSG@@@Z
extern "C" BOOL MS_ABI impl__PreTranslateMessage_CMFCButton__UEAAHPEAUtagMSG___Z(
    CMFCButton* self, MSG* message) {
    return self->CMFCButton::PreTranslateMessage(message);
}
// Symbol: ?SelectFont@CMFCButton@@MEAAPEAVCFont@@PEAVCDC@@@Z
extern "C" CFont* MS_ABI impl__SelectFont_CMFCButton__MEAAPEAVCFont__PEAVCDC___Z(CMFCButton* self, CDC* dc) {
    return self->CMFCButton::SelectFont(dc);
}
// Symbol: ?SetAutorepeatMode@CMFCButton@@QEAAXH@Z
extern "C" void MS_ABI impl__SetAutorepeatMode_CMFCButton__QEAAXH_Z(CMFCButton* self, int interval) {
    self->m_nAutoRepeatTimeDelay = interval;
}
// Symbol: ?SetImageInternal@CMFCButton@@IEAAXIIHI@Z
extern "C" void MS_ABI impl__SetImageInternal_CMFCButton__IEAAXIIHI_Z(
    CMFCButton* self, UINT image, UINT hot, BOOL checked, UINT disabled) {
    SetResources(*self, image, hot, checked, disabled);
}
// Symbol: ?SetImageInternal@CMFCButton@@IEAAXPEAUHBITMAP__@@H0HH0@Z
extern "C" void MS_ABI impl__SetImageInternal_CMFCButton__IEAAXPEAUHBITMAP____H0HH0_Z(
    CMFCButton* self, HBITMAP image, BOOL destroy, HBITMAP hot, BOOL map, BOOL checked, HBITMAP disabled) {
    SetBitmaps(*self, image, destroy, hot, map, checked, disabled);
}
// Symbol: ?SetImageInternal@CMFCButton@@IEAAXPEAUHICON__@@H0H0H@Z
extern "C" void MS_ABI impl__SetImageInternal_CMFCButton__IEAAXPEAUHICON____H0H0H_Z(
    CMFCButton* self, HICON image, BOOL destroy, HICON hot, BOOL checked, HICON disabled, BOOL alpha) {
    SetIcons(*self, image, destroy, hot, checked, disabled, alpha);
}
// Symbol: ?SetImage@CMFCButton@@QEAAXIII@Z
extern "C" void MS_ABI impl__SetImage_CMFCButton__QEAAXIII_Z(
    CMFCButton* self, UINT image, UINT hot, UINT disabled) {
    SetResources(*self, image, hot, FALSE, disabled);
}
// Symbol: ?SetImage@CMFCButton@@QEAAXPEAUHBITMAP__@@H0H0@Z
extern "C" void MS_ABI impl__SetImage_CMFCButton__QEAAXPEAUHBITMAP____H0H0_Z(
    CMFCButton* self, HBITMAP image, BOOL destroy, HBITMAP hot, BOOL map, HBITMAP disabled) {
    SetBitmaps(*self, image, destroy, hot, map, FALSE, disabled);
}
// Symbol: ?SetImage@CMFCButton@@QEAAXPEAUHICON__@@H00H@Z
extern "C" void MS_ABI impl__SetImage_CMFCButton__QEAAXPEAUHICON____H00H_Z(
    CMFCButton* self, HICON image, BOOL destroy, HICON hot, HICON disabled, BOOL alpha) {
    SetIcons(*self, image, destroy, hot, FALSE, disabled, alpha);
}
// Symbol: ?SetCheckedImage@CMFCButton@@QEAAXIII@Z
extern "C" void MS_ABI impl__SetCheckedImage_CMFCButton__QEAAXIII_Z(
    CMFCButton* self, UINT image, UINT hot, UINT disabled) {
    SetResources(*self, image, hot, TRUE, disabled);
}
// Symbol: ?SetCheckedImage@CMFCButton@@QEAAXPEAUHBITMAP__@@H0H0@Z
extern "C" void MS_ABI impl__SetCheckedImage_CMFCButton__QEAAXPEAUHBITMAP____H0H0_Z(
    CMFCButton* self, HBITMAP image, BOOL destroy, HBITMAP hot, BOOL map, HBITMAP disabled) {
    SetBitmaps(*self, image, destroy, hot, map, TRUE, disabled);
}
// Symbol: ?SetCheckedImage@CMFCButton@@QEAAXPEAUHICON__@@H00H@Z
extern "C" void MS_ABI impl__SetCheckedImage_CMFCButton__QEAAXPEAUHICON____H00H_Z(
    CMFCButton* self, HICON image, BOOL destroy, HICON hot, HICON disabled, BOOL alpha) {
    SetIcons(*self, image, destroy, hot, TRUE, disabled, alpha);
}
// Symbol: ?SetMouseCursor@CMFCButton@@QEAAXPEAUHICON__@@@Z
extern "C" void MS_ABI impl__SetMouseCursor_CMFCButton__QEAAXPEAUHICON_____Z(
    CMFCButton* self, HCURSOR cursor) {
    self->m_hCursor = cursor;
}
// Symbol: ?SetMouseCursorHand@CMFCButton@@QEAAXXZ
extern "C" void MS_ABI impl__SetMouseCursorHand_CMFCButton__QEAAXXZ(CMFCButton* self) {
    self->m_hCursor = ::LoadCursorW(nullptr, IDC_HAND);
}
// Symbol: ?SetStdImage@CMFCButton@@QEAAXW4IMAGES_IDS@CMenuImages@@W4IMAGE_STATE@3@0@Z
extern "C" void MS_ABI impl__SetStdImage_CMFCButton__QEAAXW4IMAGES_IDS_CMenuImages__W4IMAGE_STATE_3_0_Z(
    CMFCButton* self, int image, int state, int disabled) {
    self->CleanUp();
    impl__Size_CMenuImages__SA_AVCSize__XZ(&self->m_sizeImage);
    self->m_nStdImageId = image;
    self->m_stdImageState = state;
    self->m_nStdImageDisabledId = disabled;
    Refresh(*self);
}
// Symbol: ?SizeToContent@CMFCButton@@UEAA?AVCSize@@H@Z
extern "C" CSize* MS_ABI impl__SizeToContent_CMFCButton__UEAA_AVCSize__H_Z(
    CMFCButton* self, CSize* out, BOOL calcOnly) {
    if (out) *out = self->CMFCButton::SizeToContent(calcOnly);
    return out;
}
// Symbol: ?UncheckRadioButtonsInGroup@CMFCButton@@IEAAXXZ
extern "C" void MS_ABI impl__UncheckRadioButtonsInGroup_CMFCButton__IEAAXXZ(CMFCButton* self) {
    self->CMFCButton::UncheckRadioButtonsInGroup();
}
// Symbol: ?get_accState@CMFCButton@@UEAAJUtagVARIANT@@PEAU2@@Z
extern "C" HRESULT MS_ABI impl__get_accState_CMFCButton__UEAAJUtagVARIANT__PEAU2__Z(
    CMFCButton* self, VARIANT child, VARIANT* state) {
    return self->CMFCButton::get_accState(child, state);
}
// Symbol: ?OnEraseBkgnd@CMFCButton@@IEAAHPEAVCDC@@@Z
extern "C" BOOL MS_ABI impl__OnEraseBkgnd_CMFCButton__IEAAHPEAVCDC___Z(CMFCButton* self, CDC* dc) {
    return self->CMFCButton::OnEraseBkgnd(dc);
}
// Symbol: ?OnGetFont@CMFCButton@@IEAAPEAUHFONT__@@XZ
extern "C" HFONT MS_ABI impl__OnGetFont_CMFCButton__IEAAPEAUHFONT____XZ(CMFCButton* self) {
    return self->m_hFont;
}
// Symbol: ?GetImageHorzMargin@CMFCButton@@MEBAHXZ
extern "C" int MS_ABI impl__GetImageHorzMargin_CMFCButton__MEBAHXZ(CMFCButton* self) {
    return self->CMFCButton::GetImageHorzMargin();
}
// Symbol: ?GetVertMargin@CMFCButton@@MEBAHXZ
extern "C" int MS_ABI impl__GetVertMargin_CMFCButton__MEBAHXZ(CMFCButton* self) {
    return self->CMFCButton::GetVertMargin();
}
// Symbol: ?EnableWindowsTheming@CMFCButton@@SAXH@Z
extern "C" void MS_ABI impl__EnableWindowsTheming_CMFCButton__SAXH_Z(BOOL enable) {
    impl__m_bWinXPTheme_CMFCButton__1HA = enable;
}
// Symbol: ?InitStyle@CMFCButton@@IEAAXK@Z
extern "C" void MS_ABI impl__InitStyle_CMFCButton__IEAAXK_Z(CMFCButton* self, DWORD style) {
    self->CMFCButton::InitStyle(style);
}
// Symbol: ?EnableMenuFont@CMFCButton@@QEAAXHH@Z
extern "C" void MS_ABI impl__EnableMenuFont_CMFCButton__QEAAXHH_Z(
    CMFCButton* self, BOOL enable, BOOL redraw) {
    HGDIOBJ font = enable ? CMFCMenuBar::GetMenuFont(TRUE).GetSafeHandle() : nullptr;
    self->OnSetFont(reinterpret_cast<WPARAM>(font), redraw);
}
// Symbol: ?CleanUp@CMFCButton@@UEAAXXZ
extern "C" void MS_ABI impl__CleanUp_CMFCButton__UEAAXXZ(CMFCButton* self) {
    self->CMFCButton::CleanUp();
}
// Symbol: ?ClearImages@CMFCButton@@IEAAXH@Z
extern "C" void MS_ABI impl__ClearImages_CMFCButton__IEAAXH_Z(CMFCButton* self, BOOL checked) {
    self->CMFCButton::ClearImages(checked);
}
// Symbol: ?OnMouseMove@CMFCButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCButton__IEAAXIVCPoint___Z(
    CMFCButton* self, UINT flags, CPoint point) {
    self->CMFCButton::OnMouseMove(flags, point);
}
// Symbol: ?OnLButtonDown@CMFCButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCButton__IEAAXIVCPoint___Z(
    CMFCButton* self, UINT flags, CPoint point) {
    self->CMFCButton::OnLButtonDown(flags, point);
}
// Symbol: ?OnLButtonUp@CMFCButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCButton__IEAAXIVCPoint___Z(
    CMFCButton* self, UINT flags, CPoint point) {
    self->CMFCButton::OnLButtonUp(flags, point);
}
// Symbol: ?OnLButtonDblClk@CMFCButton@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCButton__IEAAXIVCPoint___Z(
    CMFCButton* self, UINT flags, CPoint point) {
    self->CMFCButton::OnLButtonDblClk(flags, point);
}
// Symbol: ?OnCancelMode@CMFCButton@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCButton__IEAAXXZ(CMFCButton* self) {
    self->CMFCButton::OnCancelMode(0, 0);
}
// Symbol: ?OnKillFocus@CMFCButton@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCButton__IEAAXPEAVCWnd___Z(CMFCButton* self, CWnd* next) {
    self->CMFCButton::OnKillFocus(next);
}
// Symbol: ?OnEnable@CMFCButton@@IEAAXH@Z
extern "C" void MS_ABI impl__OnEnable_CMFCButton__IEAAXH_Z(CMFCButton* self, BOOL enable) {
    self->CMFCButton::OnEnable(enable);
}
// Symbol: ?CheckNextPrevRadioButton@CMFCButton@@IEAAHH@Z
extern "C" BOOL MS_ABI impl__CheckNextPrevRadioButton_CMFCButton__IEAAHH_Z(CMFCButton* self, BOOL next) {
    return self->CMFCButton::CheckNextPrevRadioButton(next);
}
// Symbol: ?OnDrawFocusRect@CMFCButton@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnDrawFocusRect_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCButton* self, CDC* dc, const CRect* rect) {
    self->CMFCButton::OnDrawFocusRect(dc, *rect);
}
// Symbol: ?OnFillBackground@CMFCButton@@MEAAXPEAVCDC@@AEBVCRect@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCButton__MEAAXPEAVCDC__AEBVCRect___Z(
    CMFCButton* self, CDC* dc, const CRect* rect) {
    self->CMFCButton::OnFillBackground(dc, *rect);
}
// Symbol: ?OnDrawParentBackground@CMFCButton@@UEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnDrawParentBackground_CMFCButton__UEAAXPEAVCDC__VCRect___Z(
    CMFCButton* self, CDC* dc, CRect rect) {
    self->CMFCButton::OnDrawParentBackground(dc, rect);
}
// Symbol: ?OnDrawBorder@CMFCButton@@MEAAXPEAVCDC@@AEAVCRect@@I@Z
extern "C" void MS_ABI impl__OnDrawBorder_CMFCButton__MEAAXPEAVCDC__AEAVCRect__I_Z(
    CMFCButton* self, CDC* dc, CRect* rect, UINT state) {
    self->CMFCButton::OnDrawBorder(dc, *rect, state);
}
// Symbol: ?DrawBorder@CMFCButton@@IEAAXPEAVCDC@@AEAVCRect@@I@Z
extern "C" void MS_ABI impl__DrawBorder_CMFCButton__IEAAXPEAVCDC__AEAVCRect__I_Z(
    CMFCButton* self, CDC* dc, CRect* rect, UINT state) {
    self->CMFCButton::OnDrawBorder(dc, *rect, state);
}
// Symbol: ?OnDrawText@CMFCButton@@MEAAXPEAVCDC@@AEBVCRect@@AEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@II@Z
extern "C" void MS_ABI impl__OnDrawText_CMFCButton__MEAAXPEAVCDC__AEBVCRect__AEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__II_Z(
    CMFCButton* self, CDC* dc, const CRect* rect, const CString* text, UINT flags, UINT state) {
    self->CMFCButton::OnDrawText(dc, *rect, *text, flags, state);
}
// Symbol: ?OnDraw@CMFCButton@@MEAAXPEAVCDC@@AEBVCRect@@I@Z
extern "C" void MS_ABI impl__OnDraw_CMFCButton__MEAAXPEAVCDC__AEBVCRect__I_Z(
    CMFCButton* self, CDC* dc, const CRect* rect, UINT state) {
    self->CMFCButton::OnDraw(dc, *rect, state);
}
// Symbol: ?DrawItem@CMFCButton@@UEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CMFCButton__UEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CMFCButton* self, DRAWITEMSTRUCT* item) {
    self->CMFCButton::DrawItem(item);
}
// Symbol: ?OnDestroy@CMFCButton@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCButton__IEAAXXZ(CMFCButton* self) {
    self->CMFCButton::OnDestroy();
}
