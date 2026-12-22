// Exercise CMFCCaptionBar creation, layout, drawing, mouse handling and tooltips.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>
#include <cstdlib>
#include <vector>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
constexpr COLORREF barColor = RGB(250, 250, 250), infoColor = RGB(200, 220, 240), borderColor = RGB(0, 200, 0);
constexpr COLORREF buttonColor = RGB(220, 220, 220), hotColor = RGB(200, 255, 200), pressedColor = RGB(255, 200, 200);
constexpr COLORREF textColor = RGB(18, 52, 86), messageButtonText = RGB(170, 0, 0);

struct ButtonCall {
    CRect rect;
    BOOL pressed, highlighted, disabled, arrow, system;
};
std::vector<ButtonCall> fills, borders;
std::vector<CRect> infoAreas, edges;
COLORREF edgeColor;
BOOL edgeFlat;

} // namespace

class PlainManager : public CMFCVisualManager {
    DECLARE_DYNCREATE(PlainManager)
public:
    COLORREF GetCaptionBarTextColor(CMFCCaptionBar*) override { return textColor; }
    void OnDrawCaptionBarInfoArea(CDC* dc, CMFCCaptionBar*, CRect rect) override {
        infoAreas.push_back(rect);
        dc->FillSolidRect(rect, infoColor);
    }
    void OnDrawCaptionBarBorder(CDC* dc, CMFCCaptionBar*, CRect rect, COLORREF color, BOOL flat) override {
        edges.push_back(rect);
        edgeColor = color;
        edgeFlat = flat;
        dc->FillSolidRect(rect, borderColor);
    }
    COLORREF OnFillCaptionBarButton(CDC* dc, CMFCCaptionBar* bar, CRect rect, BOOL pressed, BOOL highlighted,
                                    BOOL disabled, BOOL arrow, BOOL system) override {
        fills.push_back({rect, pressed, highlighted, disabled, arrow, system});
        dc->FillSolidRect(rect, pressed ? pressedColor : highlighted ? hotColor : buttonColor);
        return bar->IsMessageBarMode() ? messageButtonText : COLORREF(-1);
    }
    void OnDrawCaptionBarButtonBorder(CDC*, CMFCCaptionBar*, CRect rect, BOOL pressed, BOOL highlighted,
                                      BOOL disabled, BOOL arrow, BOOL system) override {
        borders.push_back({rect, pressed, highlighted, disabled, arrow, system});
    }
    void OnFillBarBackground(CDC* dc, CBasePane*, CRect rect, CRect, BOOL) override { dc->FillSolidRect(rect, barColor); }
};
IMPLEMENT_DYNCREATE(PlainManager, CMFCVisualManager)

namespace {
WNDPROC tooltipProc;
int relays;
LRESULT CALLBACK CountRelays(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    relays += message == TTM_RELAYEVENT;
    return ::CallWindowProc(tooltipProc, window, message, wp, lp);
}

struct Frame : CFrameWndEx {
    int commands = 0, layouts = 0;
    BOOL OnCommand(WPARAM wp, LPARAM lp) override {
        CHECK(wp == 1234 && !lp);
        ++commands;
        return TRUE;
    }
    void RecalcLayout(BOOL notify) override {
        ++layouts;
        CFrameWndEx::RecalcLayout(notify);
    }
};

// The message map names the inherited handlers, which are part of the class interface.
struct Bar : CMFCCaptionBar {
    int adjusted = 0, recalculated = 0, shown = 0, menus = 0;
    CSize synthetic{0, 0};
    CPoint menu;

    using CMFCCaptionBar::m_hIcon;
    using CMFCCaptionBar::GetImageSize;

    void AdjustLayout() override { ++adjusted; CMFCCaptionBar::AdjustLayout(); }
    void RecalcLayout() override { ++recalculated; CMFCCaptionBar::RecalcLayout(); }
    void ShowPane(BOOL show, BOOL delay, BOOL activate) override {
        CHECK(!show && !delay && !activate);
        ++shown;
        CMFCCaptionBar::ShowPane(show, delay, activate);
    }
    void OnPaneContextMenu(CWnd* frame, CPoint point) override {
        CHECK(frame == AfxGetMainWnd());
        ++menus;
        menu = point;
    }
    CSize GetTextSize(CDC* dc, const CString& text) override {
        return synthetic.cx ? synthetic : CMFCCaptionBar::GetTextSize(dc, text);
    }

    void fit(int width) {
        const CSize size = CalcFixedLayout(FALSE, TRUE);
        CHECK(size.cx == 32767 && size.cy == m_nCurrentHeight);
        CHECK(CWnd::SetWindowPos(nullptr, 0, 0, width, size.cy, SWP_NOZORDER | SWP_NOACTIVATE));
        RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME | RDW_UPDATENOW);
        fills.clear(); borders.clear(); infoAreas.clear(); edges.clear();
        RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_FRAME | RDW_UPDATENOW);
    }
    void send(UINT message, CPoint point, WPARAM flags = 0) {
        SendMessage(message, flags, MAKELPARAM(point.x, point.y));
        CHECK(!GetUpdateRect(nullptr));   // every change is drawn at once
    }
    int count(COLORREF color, const CRect& area) {
        CClientDC dc(this);
        int total = 0;
        for (int y = area.top; y < area.bottom; ++y)
            for (int x = area.left; x < area.right; ++x) total += dc.GetPixel(x, y) == color;
        return total;
    }

    void checkDefaults() {
        CHECK(m_clrBarText == COLORREF(-1) && m_clrBarBackground == COLORREF(-1) && m_clrBarBorder == COLORREF(-1));
        CHECK(!IsMessageBarMode() && !m_pToolTip && !IsImageSet() && !m_hFont && m_bBtnEnabled && m_bBtnHasDropDownArrow);
        CHECK(GetBorderSize() == 4 && GetMargin() == 4 && m_nHorzElementOffset == 4 && m_nDefaultHeight == -1);
        for (auto element : {ELEM_BUTTON, ELEM_TEXT, ELEM_ICON}) CHECK(GetAlignment(element) == ALIGN_LEFT);
        CHECK(GetAlignment(static_cast<BarElement>(7)) == ALIGN_INVALID);
        CHECK(!GetImageSize().cx && !GetImageSize().cy);
        // Elements can be set before the window exists.
        SetText(L"one\btwo\bthree", ALIGN_CENTER);
        CHECK(adjusted == 1 && m_arTextParts.GetSize() == 3 && m_arTextParts[1] == L"two" && m_arTextParts[2] == L"three");
        SetText(L"\bx", ALIGN_RIGHT);
        CHECK(m_arTextParts.GetSize() == 2 && m_arTextParts[0].IsEmpty() && GetAlignment(ELEM_TEXT) == ALIGN_RIGHT);
        SetText(L"");
        CHECK(m_arTextParts.GetSize() == 1);
        CHECK(CalcFixedLayout(FALSE, TRUE) == CSize(32767, m_nCurrentHeight) && m_nCurrentHeight > 0);
    }

    void checkRectangles() {
        const CRect other(10, 2, 30, 12);   // blocks 6..34
        const struct { int left, right, first[2], second[2]; } cases[] = {
            {-7, 3, {3, 3}, {-7, 3}}, {-7, 10, {6, 6}, {-7, 6}}, {-7, 50, {34, 50}, {-7, 6}},
            {10, 20, {34, 34}, {34, 34}}, {20, 50, {34, 50}, {50, 50}}, {35, 50, {35, 50}, {50, 50}},
        };
        for (const auto& item : cases) {
            CRect rightOf(item.left, 1, item.right, 9), leftOf = rightOf;
            CHECK(!CheckRectangle(rightOf, other, FALSE) && !CheckRectangle(leftOf, other, TRUE));
            CHECK(rightOf == CRect(item.first[0], 1, item.first[1], 9));
            CHECK(leftOf == CRect(item.second[0], 1, item.second[1], 9));
        }
        CRect rect(-7, 1, 35, 9);
        AdjustRectToMargin(rect, CRect(0, 2, 30, 12), 5);
        CHECK(rect == CRect(5, 1, 25, 9));
        rect = CRect(10, 1, 35, 9);
        AdjustRectToMargin(rect, CRect(0, 2, 30, 12), 5, TRUE);
        CHECK(rect == CRect(0, 1, 25, 9));
        rect = CRect(-7, 1, 50, 9);
        AdjustRectToMargin(rect, CRect(0, 2, 30, 12), 5, TRUE);
        CHECK(rect == CRect(5, 1, 62, 9));
    }

    void checkCreated(BOOL messageBar) {
        CString title;
        GetWindowText(title);
        CHECK(title == L"Caption Bar" && GetDlgCtrlID() == 777 && IsMessageBarMode() == messageBar);
        CHECK((GetPaneStyle() & CBRS_ALIGN_ANY) == CBRS_ALIGN_TOP);
        const DWORD clip = WS_CHILD | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
        CHECK((GetStyle() & clip) == clip && GetBorderSize() == (messageBar ? 0 : 4));
        CHECK(m_pToolTip && m_pToolTip->GetToolCount() == 4 && m_pToolTip->GetMaxTipWidth() == 640);
        CHECK(!DoesAllowDynInsertBefore() && SendMessage(WM_ERASEBKGND) == TRUE);
    }

    // Uses a fixed text size, so the expected positions do not depend on fonts.
    void checkLayout() {
        synthetic = CSize(100, 13);
        m_nDefaultHeight = 51 + 2 * GetBorderSize();
        HICON icon = static_cast<HICON>(CopyImage(LoadIcon(nullptr, IDI_INFORMATION), IMAGE_ICON, 20, 20, 0));
        ICONINFO info;
        CHECK(icon && GetIconInfo(icon, &info) && DeleteObject(info.hbmColor) && DeleteObject(info.hbmMask));
        const auto place = [&](int width, BarElementAlignment image, BarElementAlignment text) {
            SetIcon(icon, image);
            SetText(L"text", text);
            fit(width);
        };
        place(400, ALIGN_LEFT, ALIGN_LEFT);
        CHECK(GetImageSize() == CSize(20, 20) && IsImageSet() && GetAlignment(ELEM_ICON) == ALIGN_LEFT);
        CHECK(m_rectImage == CRect(4, 15, 24, 35) && m_rectText == CRect(28, 19, 128, 32) && !m_bTextIsTruncated);
        place(400, ALIGN_RIGHT, ALIGN_RIGHT);
        CHECK(m_rectImage == CRect(376, 15, 396, 35) && m_rectText == CRect(272, 19, 372, 32));
        place(400, ALIGN_CENTER, ALIGN_CENTER);
        CHECK(m_rectImage == CRect(140, 15, 160, 35) && m_rectText == CRect(164, 19, 264, 32));
        // Text that reaches into the image is cut on the side of the image.
        place(120, ALIGN_CENTER, ALIGN_LEFT);
        CHECK(m_rectImage == CRect(50, 15, 70, 35) && m_rectText == CRect(4, 19, 104, 32));
        CHECK(m_rectDrawText == CRect(4, 19, 46, 32) && m_bTextIsTruncated);
        place(120, ALIGN_CENTER, ALIGN_RIGHT);
        CHECK(m_rectText == CRect(16, 19, 116, 32) && m_rectDrawText == CRect(74, 19, 116, 32));
        // An image that is as high as the bar starts at the margin.
        m_nDefaultHeight = 20 + 2 * GetBorderSize();
        place(400, ALIGN_LEFT, ALIGN_LEFT);
        CHECK(m_rectImage == CRect(4, 4, 24, 24));
        // Without an explicit height the tallest element counts.
        m_nDefaultHeight = -1;
        SetMargin(20);
        fit(400);
        CHECK(m_nCurrentHeight == 20 + 40 + GetBorderSize() && m_rectImage.left == 20 && m_rectText.left == 44);
        SetMargin(4);
        SetText(L"");
        m_nDefaultHeight = 51 + 2 * GetBorderSize();
        CClientDC dc(this);
        CBitmap bitmap;
        CHECK(bitmap.CreateCompatibleBitmap(&dc, 24, 16));
        SetBitmap(bitmap, CLR_INVALID, TRUE, ALIGN_RIGHT);
        fit(400);
        CHECK(!m_hIcon && IsImageSet() && GetImageSize() == CSize(24, 16) && bitmap.GetSafeHandle());
        CHECK(m_rectImage == CRect(372, 17, 396, 47));   // stretched to the lower margin
        SetIcon(icon);
        CHECK(m_hIcon == icon && m_Bitmap.GetCount() == 0 && GetAlignment(ELEM_ICON) == ALIGN_RIGHT);
        RemoveIcon();
        CHECK(!IsImageSet());
        SetBitmap(bitmap, CLR_INVALID);
        RemoveBitmap();
        CHECK(!IsImageSet());
        SetBitmap(9999u, 0);   // no such resource
        CHECK(!IsImageSet());
        m_rectImage.SetRectEmpty();
        m_bStretchImage = FALSE;
        m_nDefaultHeight = -1;
        synthetic = CSize(0, 0);
        CHECK(DestroyIcon(icon));
    }

    void checkButtonLayout() {
        SetButton(L"Options", 1234, ALIGN_RIGHT, FALSE);
        fit(400);
        CClientDC dc(this);
        CFont* old = dc.SelectObject(&GetGlobalData()->fontRegular);
        const CSize label = dc.GetTextExtent(L"Options", 7);
        TEXTMETRIC metrics;
        CHECK(dc.GetTextMetrics(&metrics));
        dc.SelectObject(old);
        CRect client;
        GetClientRect(client);
        CHECK(m_nCurrentHeight == metrics.tmHeight + 14 && client.Height() == m_nCurrentHeight - 8);
        CHECK(GetButtonRect() == CRect(396 - label.cx - 8, 0, 396, client.bottom));
        SetButton(L"Options", 1234, ALIGN_LEFT, TRUE);
        fit(400);
        CHECK(GetButtonRect() == CRect(4, 0, 4 + label.cx + 18, client.bottom) && GetAlignment(ELEM_BUTTON) == ALIGN_LEFT);
        EnableButton(FALSE);
        CHECK(GetButtonRect().Width() == label.cx + 8);   // a disabled button has no arrow
        EnableButton();
        fit(GetButtonRect().Width() + 7);
        CHECK(GetButtonRect().IsRectEmpty());             // too narrow for the button
    }

    void checkText() {
        CClientDC dc(this);
        SetText(L"one\btwo", ALIGN_LEFT);
        CFont* old = dc.SelectObject(&GetGlobalData()->fontBold);
        const CSize bold = dc.GetTextExtent(L"two", 3);
        dc.SelectObject(old);
        const CSize regular = dc.GetTextExtent(L"one", 3);
        CHECK(GetTextSize(&dc, L"ignored") == CSize(regular.cx + bold.cx, __max(regular.cy, bold.cy)));
        SetText(L"one", ALIGN_LEFT);
        CHECK(GetTextSize(&dc, L"other") == dc.GetTextExtent(L"other", 5));

        CFont large;
        CHECK(large.CreateFont(-30, 0, 0, 0, 400, 0, 0, 0, 0, 0, 0, 0, 0, L"Tahoma"));
        const int height = m_nCurrentHeight;
        SetFont(&large);
        fit(400);
        CHECK(reinterpret_cast<HFONT>(SendMessage(WM_GETFONT)) == large.GetSafeHandle() && m_nCurrentHeight > height + 10);
        SetFont(nullptr);
        fit(400);
        CHECK(!SendMessage(WM_GETFONT) && m_nCurrentHeight == height);
    }

    void checkUpdates(Frame& frame) {
        // Replacing a text changes only the bar; adding or removing one can change its height.
        const auto calls = [&](int expected, auto change) {
            adjusted = recalculated = frame.layouts = 0;
            change();
            CHECK(!adjusted == !expected && !frame.layouts == !expected && recalculated > 0);
        };
        calls(0, [&] { SetText(L"longer text", ALIGN_LEFT); });
        CHECK(!GetUpdateRect(nullptr));
        calls(1, [&] { RemoveText(); });
        calls(1, [&] { SetText(L"text", ALIGN_LEFT); });
        calls(1, [&] { SetButton(L"Options", 1234); });
        calls(0, [&] { EnableButton(); });
        calls(1, [&] { SetIcon(nullptr); });
        calls(1, [&] { RemoveBitmap(); });
        calls(0, [&] { SendMessage(WM_SIZE, 0, MAKELPARAM(400, 20)); });
        CHECK(GetUpdateRect(nullptr));
        SendMessage(WM_SYSCOLORCHANGE);
        bool thrown = false;
        try { SetButton(nullptr, 1); } catch (CInvalidArgException* error) { error->Delete(); thrown = true; }
        CHECK(thrown);
        thrown = false;
        try { SetBitmap(static_cast<HBITMAP>(nullptr), 0); } catch (CInvalidArgException* error) { error->Delete(); thrown = true; }
        CHECK(thrown);
    }

    void checkDrawing() {
        SetText(L"MMMM", ALIGN_LEFT);
        SetButton(L"Options", 1234, ALIGN_LEFT, TRUE);
        m_clrBarBorder = RGB(1, 2, 3);
        SetFlatBorder();
        fit(300);
        CRect client;
        GetClientRect(client);
        const int bottom = m_nCurrentHeight;
        CHECK(edges.size() == 2 && edges[0] == CRect(-2, bottom - 4, 302, bottom) && edges[1] == CRect(-2, 0, 302, 4));
        CHECK(edgeColor == RGB(1, 2, 3) && edgeFlat);
        const CRect button = GetButtonRect();
        CHECK(fills.size() == 1 && fills[0].rect == button && borders.size() == 1 && borders[0].rect == button);
        CHECK(!fills[0].pressed && !fills[0].highlighted && !fills[0].disabled && fills[0].arrow && !fills[0].system);
        CHECK(count(barColor, CRect(200, 0, 300, client.bottom)) == 100 * client.bottom);
        // Smooth text has pixels of its own colors.
        CHECK(m_rectDrawText.Width() * m_rectDrawText.Height() - count(barColor, m_rectDrawText) > 20 && count(textColor, CRect(m_rectDrawText.right + 1, 0, 300, client.bottom)) == 0);
        // The drop-down arrow has twelve pixels in the lower right corner.
        const CRect arrow(button.right - 10, button.bottom - 10, button.right - 4, button.bottom - 7);
        CHECK(count(textColor, arrow) == 12);
        m_clrBarText = RGB(99, 0, 99);
        SetButtonPressed();
        CHECK(count(pressedColor, button) > 100 && count(RGB(99, 0, 99), arrow) == 12);
        SetButtonPressed(FALSE);
        CHECK(count(pressedColor, button) == 0);
        m_clrBarText = COLORREF(-1);
        EnableButton(FALSE);
        fit(300);
        CHECK(fills.size() == 1 && fills[0].disabled && borders.empty());
        EnableButton();
        fit(300);

        // The transparent color of a bitmap is not drawn.
        CClientDC screen(this);
        CDC memory;
        CBitmap bitmap;
        CHECK(memory.CreateCompatibleDC(&screen) && bitmap.CreateCompatibleBitmap(&screen, 24, 16));
        CBitmap* old = memory.SelectObject(&bitmap);
        memory.FillSolidRect(0, 0, 24, 16, RGB(255, 0, 255));
        memory.FillSolidRect(3, 3, 8, 9, RGB(255, 0, 0));
        memory.SelectObject(old);
        SetBitmap(bitmap, RGB(255, 0, 255), FALSE, ALIGN_RIGHT);
        fit(300);
        CHECK(count(RGB(255, 0, 0), m_rectImage) == 72 && count(barColor, m_rectImage) == 24 * 16 - 72);
        RemoveBitmap();
        SetIcon(LoadIcon(nullptr, IDI_ERROR), ALIGN_RIGHT);
        fit(300);
        CHECK(m_rectImage.Width() == 32 && count(barColor, m_rectImage) < 32 * 32 - 300);
        RemoveIcon();
        fit(300);
    }

    void checkMouse(Frame& frame) {
        RemoveText();
        SetButton(L"Options", 1234, ALIGN_LEFT, TRUE);
        fit(300);
        frame.commands = 0;
        const CPoint inside = GetButtonRect().CenterPoint(), outside(250, 5);
        const auto state = [&](BOOL highlighted, BOOL pressed) {
            return m_bIsBtnHighlighted == highlighted && m_bIsBtnPressed == pressed;
        };
        send(WM_MOUSEMOVE, inside);
        CHECK(state(TRUE, FALSE) && m_bTracked && count(hotColor, GetButtonRect()) > 100);
        send(WM_LBUTTONDOWN, inside, MK_LBUTTON);
        CHECK(state(TRUE, TRUE) && frame.commands == 1 && count(pressedColor, GetButtonRect()) > 100);
        send(WM_MOUSEMOVE, outside, MK_LBUTTON);
        CHECK(state(FALSE, FALSE));
        send(WM_MOUSEMOVE, inside, MK_LBUTTON);
        CHECK(state(TRUE, TRUE));
        send(WM_LBUTTONUP, inside);
        CHECK(state(TRUE, FALSE) && frame.commands == 1);
        send(WM_MOUSELEAVE, CPoint(0, 0));
        CHECK(state(FALSE, FALSE) && !m_bTracked);
        // A plain button sends its command when it is released.
        SetButton(L"Options", 1234, ALIGN_LEFT, FALSE);
        fit(300);
        send(WM_MOUSEMOVE, inside);
        send(WM_LBUTTONDOWN, inside, MK_LBUTTON);
        CHECK(frame.commands == 1);
        send(WM_LBUTTONUP, inside);
        CHECK(state(TRUE, FALSE) && frame.commands == 2);
        send(WM_LBUTTONDOWN, inside, MK_LBUTTON);
        send(WM_MOUSEMOVE, outside, MK_LBUTTON);
        send(WM_LBUTTONUP, outside);
        CHECK(frame.commands == 2);
        EnableButton(FALSE);
        send(WM_MOUSEMOVE, inside);
        send(WM_LBUTTONDOWN, inside, MK_LBUTTON);
        send(WM_LBUTTONUP, inside);
        CHECK(state(FALSE, FALSE) && frame.commands == 2);
        EnableButton();
        send(WM_RBUTTONUP, CPoint(5, 6));
        CPoint screen(5, 6);
        ClientToScreen(&screen);
        CHECK(menus == 1 && menu == screen);
    }

    CString tip(UINT_PTR id) {
        NMTTDISPINFO info{};
        info.hdr = {m_pToolTip->m_hWnd, id, TTN_NEEDTEXT};
        LRESULT result = 0;
        CHECK(OnNeedTipText(static_cast<UINT>(id), &info.hdr, &result));
        const CString text = info.lpszText;
        info.hdr.hwndFrom = m_hWnd;
        CHECK(!OnNeedTipText(static_cast<UINT>(id), &info.hdr, &result));
        return text;
    }
    CRect area(UINT_PTR id) {
        TOOLINFO info{};
        info.cbSize = sizeof info;
        info.hwnd = m_hWnd;
        info.uId = id;
        CHECK(m_pToolTip->SendMessage(TTM_GETTOOLINFO, 0, reinterpret_cast<LPARAM>(&info)));
        return info.rect;
    }
    void checkTooltips() {
        SetText(L"some\blong\btext", ALIGN_LEFT);
        SetButton(L"Options", 1234, ALIGN_LEFT);
        SetIcon(LoadIcon(nullptr, IDI_ERROR), ALIGN_RIGHT);
        fit(400);
        CHECK(!m_bTextIsTruncated && area(1).IsRectEmpty() && area(2).IsRectEmpty());
        CHECK(area(3).IsRectEmpty() && area(4).IsRectEmpty());
        SetButtonToolTip(L"Button tip", L"Description");
        SetImageToolTip(L"Image tip");
        CHECK(area(3) == m_rectImage && area(4) == GetButtonRect());
        CHECK(tip(1) == L"Close" && tip(2) == L"somelongtext" && tip(3) == L"Image tip" && tip(4) == L"Button tip");
        fit(150);
        CHECK(m_bTextIsTruncated && area(2) == m_rectDrawText && area(4) == GetButtonRect());
        SetButtonToolTip(nullptr);
        CHECK(area(4).IsRectEmpty());
        CToolTipCtrl* before = m_pToolTip;
        const HWND window = before->m_hWnd;
        CHECK(!OnUpdateToolTips(1, 0) && m_pToolTip->m_hWnd == window);
        CHECK(!OnUpdateToolTips(AFX_TOOLTIP_TYPE_CAPTIONBAR, 0) && !::IsWindow(window) && m_pToolTip->GetToolCount() == 4);
        tooltipProc = reinterpret_cast<WNDPROC>(::SetWindowLongPtr(
            m_pToolTip->m_hWnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&CountRelays)));
        MSG message{m_hWnd, WM_NULL};
        CHECK(!CMFCCaptionBar::PreTranslateMessage(&message) && relays == 0);
        message.message = WM_MOUSEMOVE;
        CMFCCaptionBar::PreTranslateMessage(&message);
        CHECK(relays == 1);
        RemoveIcon();
        fit(400);
    }

    void checkMessageBar() {
        SetText(L"Message", ALIGN_LEFT);
        fit(400);
        CRect client;
        GetClientRect(client);
        const int size = m_rectClose.Width();
        CHECK(size > 0 && m_rectClose == CRect(400, 4, 400 + size, 4 + size));
        CHECK(m_rectText.left == 8 && client.Height() == m_nCurrentHeight);
        CHECK(infoAreas.size() == 1 && infoAreas[0] == CRect(4, 4, 396 - size, client.bottom - 4));
        SetButton(L"Options", 1234, ALIGN_LEFT);
        SetIcon(LoadIcon(nullptr, IDI_ERROR), ALIGN_LEFT);
        fit(400);
        GetClientRect(client);
        // The button follows the text, and the close button is within the bar.
        CHECK(m_rectImage.left == 8 && m_rectText.left == 44 && GetButtonRect().left == m_rectText.right + 8);
        CHECK(GetButtonRect().top == 9 && GetButtonRect().bottom == client.bottom - 9);
        CHECK(m_rectClose.TopLeft() == CPoint(368, 4) && area(1) == m_rectClose);
        CHECK(fills.size() == 2 && !fills[0].system && fills[1].system && !fills[1].arrow && fills[1].rect == m_rectClose);
        CHECK(borders.size() == 2 && borders[1].rect == m_rectClose);
        { CClientDC dc(this); printf("@button %d black %d close %d,%d,%d,%d visible %d\n", count(messageButtonText, GetButtonRect()), count(0, m_rectClose), m_rectClose.left, m_rectClose.top, m_rectClose.right, m_rectClose.bottom, IsWindowVisible());
          for (int y = m_rectClose.top; y < m_rectClose.bottom; ++y) { for (int x = m_rectClose.left; x < m_rectClose.right; ++x) printf("%06lx ", dc.GetPixel(x, y)); puts(""); }
          const CRect b = GetButtonRect(); for (int y = b.top; y < b.bottom; y += 1) { for (int x = b.left; x < b.left + 30; ++x) printf("%06lx ", dc.GetPixel(x, y)); puts(""); } }

        const CPoint close = m_rectClose.CenterPoint();
        send(WM_MOUSEMOVE, close);
        CHECK(m_bIsCloseBtnHighlighted && count(hotColor, m_rectClose) > 50);
        send(WM_LBUTTONDOWN, close, MK_LBUTTON);
        CHECK(m_bIsCloseBtnPressed && !shown);
        send(WM_MOUSEMOVE, CPoint(1, 1), MK_LBUTTON);
        send(WM_LBUTTONUP, CPoint(1, 1));
        CHECK(!m_bIsCloseBtnPressed && !m_bIsCloseBtnHighlighted && !shown);
        send(WM_MOUSEMOVE, close);
        send(WM_LBUTTONDOWN, close, MK_LBUTTON);
        send(WM_LBUTTONUP, close);
        CHECK(shown == 1 && !IsVisible());
    }

    void checkDestroyed() {
        CHECK(DestroyWindow() && !m_pToolTip && !m_hWnd);
    }

    DECLARE_MESSAGE_MAP()
};

BEGIN_MESSAGE_MAP(Bar, CMFCCaptionBar)
END_MESSAGE_MAP()

// Objects of the class itself use the handlers without any help.
void checkPlainObject(Frame& frame) {
    CObject* object = RUNTIME_CLASS(CMFCCaptionBar)->CreateObject();
    CHECK(object && object->IsKindOf(RUNTIME_CLASS(CMFCCaptionBar)) && object->IsKindOf(RUNTIME_CLASS(CPane)));
    auto* bar = static_cast<CMFCCaptionBar*>(object);
    CHECK(bar->Create(WS_CHILD | WS_VISIBLE, &frame, 779, 40, FALSE));
    bar->SetButton(L"Plain", 1234, CMFCCaptionBar::ALIGN_RIGHT, FALSE);
    CHECK(bar->CWnd::SetWindowPos(nullptr, 0, 0, 250, 48, SWP_NOZORDER | SWP_NOACTIVATE));
    CRect client;
    bar->GetClientRect(client);
    CHECK(client.Size() == CSize(250, 40) && bar->GetButtonRect().right == 246 && bar->GetButtonRect().bottom == 40);
    const CPoint point = bar->GetButtonRect().CenterPoint();
    frame.commands = 0;
    bar->SendMessage(WM_MOUSEMOVE, 0, MAKELPARAM(point.x, point.y));
    bar->SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(point.x, point.y));
    bar->SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(point.x, point.y));
    CHECK(frame.commands == 1);
    fills.clear();
    bar->RedrawWindow(nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
    CHECK(fills.size() == 1 && fills[0].rect == bar->GetButtonRect() && fills[0].highlighted);
    CHECK(bar->DestroyWindow());
    delete bar;
}

// Frames keep the bars they contain, so each bar gets its own.
struct Host {
    Frame frame;
    Host() {
        AfxGetApp()->m_pMainWnd = &frame;
        CHECK(frame.Create(nullptr, L"Host", WS_OVERLAPPEDWINDOW, CRect(0, 0, 600, 400)));
        frame.ShowWindow(SW_SHOW);
    }
};

// The frame gives the bar a full-width strip above the view.
void checkFrameLayout(Frame& frame) {
    struct Strip : CMFCCaptionBar { using CMFCCaptionBar::CalcFixedLayout; };
    CHECK(frame.EnableDocking(CBRS_ALIGN_ANY));
    auto& view = *new CWnd;
    CHECK(view.Create(L"STATIC", L"", WS_CHILD | WS_VISIBLE, CRect(0, 0, 10, 10), &frame, AFX_IDW_PANE_FIRST));
    auto& bar = *new Strip;
    CHECK(bar.Create(WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS, &frame, 780));
    bar.SetText(L"Strip", CMFCCaptionBar::ALIGN_LEFT);
    const auto check = [&](bool shown) {
        CRect client, strip, content;
        frame.GetClientRect(client);
        bar.GetWindowRect(strip);
        view.GetWindowRect(content);
        frame.ScreenToClient(strip);
        frame.ScreenToClient(content);
        const int height = shown ? bar.CalcFixedLayout(FALSE, TRUE).cy : 0;
        if (shown) CHECK(height > 0 && strip == CRect(0, 0, client.right, height));
        CHECK(content == CRect(0, height, client.right, client.bottom));
    };
    frame.RecalcLayout(TRUE);
    check(true);
    frame.SetWindowPos(nullptr, 0, 0, 500, 300, SWP_NOMOVE | SWP_NOZORDER);
    check(true);
    frame.ShowPane(&bar, FALSE, FALSE, FALSE);
    check(false);
    frame.ShowPane(&bar, TRUE, FALSE, FALSE);
    check(true);
}

void checkParent() {
    CFrameWnd plain;
    Bar bar;
    bool thrown = false;
    try { bar.Create(WS_CHILD, &plain, 777); } catch (CInvalidArgException* error) { error->Delete(); thrown = true; }
    CHECK(thrown && !bar.m_hWnd);
}
} // namespace

int main() {
    struct App : CWinAppEx {
        using CWinApp::SetRegistryKey;
        using CWinAppEx::m_bSaveState;
    } app;
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    app.SetRegistryKey(L"OpenMFC-CaptionBar");
    app.m_bSaveState = FALSE;
    CHECK(app.InitTooltipManager());
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(PlainManager));
    ::SetCursorPos(590, 390);
    checkParent();

    // Kept for the whole run, because their frames refer to them.
    auto& host = *new Host;
    auto& bar = *new Bar;
    bar.checkDefaults();
    bar.checkRectangles();
    CHECK(bar.Create(WS_CHILD | WS_VISIBLE, &host.frame, 777) && host.frame.GetPane(777) == &bar);
    bar.checkCreated(FALSE);
    bar.checkLayout();
    bar.checkButtonLayout();
    bar.checkText();
    bar.checkUpdates(host.frame);
    bar.checkDrawing();
    bar.checkMouse(host.frame);
    bar.checkTooltips();
    bar.checkDestroyed();

    auto& messageHost = *new Host;
    auto& message = *new Bar;
    CHECK(message.Create(WS_CHILD | WS_VISIBLE, &messageHost.frame, 777, -1, TRUE));
    message.checkCreated(TRUE);
    message.checkMessageBar();

    auto& plainHost = *new Host;
    checkPlainObject(plainHost.frame);
    checkFrameLayout((new Host)->frame);

    std::puts("Caption bar tests passed");
    std::fflush(stdout);
    // The frames stay open; their teardown is not part of this test.
    ::ExitProcess(0);
}
