// SDK-level tests of CMFCOutlookBarPane and its buttons: images, layout,
// painting, scrolling, saved state, drag and drop, and docking decisions.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <algorithm>
#include <initializer_list>
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxoutlookbar.h>
#include <afxoutlookbarpane.h>
#include <afxoutlookbarpanebutton.h>
#include <cstdio>
#include <cstring>

namespace {
struct App : CWinAppEx {
    App() : CWinAppEx(TRUE) {}
    using CWinAppEx::SetRegistryKey;
} app;
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

constexpr COLORREF Red = RGB(200, 30, 30), Yellow = RGB(255, 220, 60), Key = RGB(255, 0, 255);
constexpr UINT BitmapId = 300, LabelId = 404;

struct Button : CMFCOutlookBarPaneButton {
    using CMFCOutlookBarPaneButton::m_bIsWholeText;
    using CMFCOutlookBarPaneButton::m_pWndParentBar;
    using CMFCOutlookBarPaneButton::m_sizeImage;
    using CMFCToolBarButton::m_iImage;
};

struct Pane : CMFCOutlookBarPane {
    int layouts = 0, sent = 0;
    void PostNcDestroy() override {}
    void AdjustLocations() override { ++layouts; CMFCOutlookBarPane::AdjustLocations(); }
    BOOL OnSendCommand(const CMFCToolBarButton* button) override { sent = button->m_nID; return FALSE; }
    Button* At(int i) { return static_cast<Button*>(GetButton(i)); }
    using CMFCOutlookBarPane::AddBitmapImage;
    using CMFCOutlookBarPane::CalcFixedLayout;
    using CMFCOutlookBarPane::CopyButtonsList;
    using CMFCOutlookBarPane::CreateDroppedButton;
    using CMFCOutlookBarPane::DoPaint;
    using CMFCOutlookBarPane::EnableContextMenuItems;
    using CMFCOutlookBarPane::InternalAddButton;
    using CMFCOutlookBarPane::OnDragOver;
    using CMFCOutlookBarPane::OnEraseBkgnd;
    using CMFCOutlookBarPane::OnEraseWorkArea;
    using CMFCOutlookBarPane::PreTranslateMessage;
    using CMFCOutlookBarPane::ScrollDown;
    using CMFCOutlookBarPane::ScrollPageDown;
    using CMFCOutlookBarPane::ScrollPageUp;
    using CMFCOutlookBarPane::ScrollUp;
    using CMFCOutlookBarPane::m_bDontAdjustLayout;
    using CMFCOutlookBarPane::m_bDrawShadedHighlight;
    using CMFCOutlookBarPane::m_bScrollDown;
    using CMFCOutlookBarPane::m_bLocked;
    using CMFCOutlookBarPane::m_bmpBack;
    using CMFCOutlookBarPane::m_btnDown;
    using CMFCOutlookBarPane::m_btnUp;
    using CMFCOutlookBarPane::m_Buttons;
    using CMFCOutlookBarPane::m_clrBackColor;
    using CMFCOutlookBarPane::m_clrRegText;
    using CMFCOutlookBarPane::m_clrTransparentColor;
    using CMFCOutlookBarPane::m_csImage;
    using CMFCOutlookBarPane::m_cxLeftBorder;
    using CMFCOutlookBarPane::m_cxRightBorder;
    using CMFCOutlookBarPane::m_cyBottomBorder;
    using CMFCOutlookBarPane::m_cyTopBorder;
    using CMFCOutlookBarPane::m_dwControlBarStyle;
    using CMFCOutlookBarPane::m_dwStyle;
    using CMFCOutlookBarPane::m_hRecentOutlookWnd;
    using CMFCOutlookBarPane::m_iButtonCapture;
    using CMFCOutlookBarPane::m_iDragIndex;
    using CMFCOutlookBarPane::m_iFirstVisibleButton;
    using CMFCOutlookBarPane::m_iHighlighted;
    using CMFCOutlookBarPane::m_iScrollOffset;
    using CMFCOutlookBarPane::m_Images;
    using CMFCOutlookBarPane::m_OrigButtons;
    using CMFCOutlookBarPane::m_uiBackImageId;
};

struct Frame : CFrameWnd {
    UINT command = 0;
    void PostNcDestroy() override {}
    BOOL OnCmdMsg(UINT, int, void*, AFX_CMDHANDLERINFO*) override { return TRUE; }
    BOOL OnCommand(WPARAM wp, LPARAM) override { command = LOWORD(wp); return TRUE; }
};

// A 32-bit surface whose pixels can be read back as COLORREFs.
struct Surface {
    CDC dc;
    DWORD* bits = nullptr;
    int width;
    HBITMAP bitmap;
    HGDIOBJ old;
    Surface(int cx, int cy, COLORREF color) : width(cx) {
        CHECK(dc.CreateCompatibleDC(nullptr));
        BITMAPINFO info{{sizeof(BITMAPINFOHEADER), cx, -cy, 1, 32, BI_RGB}};
        bitmap = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, reinterpret_cast<void**>(&bits), nullptr, 0);
        old = ::SelectObject(dc, bitmap);
        dc.FillSolidRect(CRect(0, 0, cx, cy), color);
        dc.SetBkMode(TRANSPARENT);
        dc.SelectObject(&afxGlobalData.fontRegular);
    }
    ~Surface() {
        ::SelectObject(dc, old);
        ::DeleteObject(bitmap);
    }
    COLORREF At(int x, int y) const {
        ::GdiFlush();
        const DWORD pixel = bits[y * width + x];
        return RGB(pixel >> 16 & 255, pixel >> 8 & 255, pixel & 255);
    }
    bool Has(COLORREF color, const CRect& area) const {
        for (int y = area.top; y < area.bottom; ++y)
            for (int x = area.left; x < area.right; ++x)
                if (At(x, y) == color) return true;
        return false;
    }
};

// Red left half, yellow right half, on the transparent color.
HBITMAP MakeBitmap(int cx, int cy) {
    const HDC screen = ::GetDC(nullptr);
    CDC dc;
    dc.CreateCompatibleDC(nullptr);
    const HBITMAP bitmap = ::CreateCompatibleBitmap(screen, cx, cy);
    ::ReleaseDC(nullptr, screen);
    const auto old = ::SelectObject(dc, bitmap);
    dc.FillSolidRect(0, 0, cx, cy, Key);
    dc.FillSolidRect(CRect(3, 3, cx / 2, cy - 3), Red);
    dc.FillSolidRect(CRect(cx / 2, 3, cx - 2, cy - 3), Yellow);
    ::SelectObject(dc, old);
    return bitmap;
}

// A resource module with one bitmap and one string.
struct Resources {
    wchar_t path[MAX_PATH]{};
    HMODULE module = nullptr;
    HINSTANCE old = AfxGetResourceHandle();
    Resources() {
        wchar_t folder[MAX_PATH], self[MAX_PATH];
        ::GetTempPathW(MAX_PATH, folder);
        ::GetTempFileNameW(folder, L"olp", 0, path);
        ::GetModuleFileNameW(nullptr, self, MAX_PATH);
        CHECK(::CopyFileW(self, path, FALSE));
        HANDLE update = ::BeginUpdateResourceW(path, FALSE);
        static struct { BITMAPINFOHEADER header; DWORD pixels[24 * 20]; } image =
            {{sizeof(BITMAPINFOHEADER), 24, 20, 1, 32, BI_RGB}};
        for (auto& pixel : image.pixels) pixel = 0x336699;
        CHECK(::UpdateResourceW(update, RT_BITMAP, MAKEINTRESOURCEW(BitmapId), 0, &image, sizeof(image)));
        const wchar_t label[] = L"Resource label";
        WORD strings[40]{};
        int at = LabelId % 16;
        strings[at++] = static_cast<WORD>(wcslen(label));
        for (const wchar_t* c = label; *c; ++c) strings[at++] = *c;
        const int length = at + 15 - LabelId % 16;
        CHECK(::UpdateResourceW(update, RT_STRING, MAKEINTRESOURCEW(LabelId / 16 + 1), 0, strings, length * sizeof(WORD)));
        CHECK(::EndUpdateResourceW(update, FALSE));
        module = ::LoadLibraryExW(path, nullptr, LOAD_LIBRARY_AS_DATAFILE);
        CHECK(module);
        AfxSetResourceHandle(module);
    }
    ~Resources() {
        AfxSetResourceHandle(old);
        ::FreeLibrary(module);
        ::DeleteFileW(path);
    }
};

void Resize(Pane& pane, int cx, int cy) { ::SetWindowPos(pane, nullptr, 0, 0, cx, cy, SWP_NOZORDER); }

void AddButtons(Pane& pane, HBITMAP bitmap, int count) {
    pane.RemoveAllButtons();
    for (int i = 1; i <= count; ++i) {
        CString label;
        label.Format(L"b%d", i);
        CHECK(pane.AddButton(bitmap, label, i));
    }
}

void CheckCreation(Frame& frame) {
    static_assert(sizeof(CMFCOutlookBarPane) == 0x2b68 && sizeof(CMFCOutlookBarPaneButton) == 0xa0);
    for (auto* type : {RUNTIME_CLASS(CMFCOutlookBarPane), RUNTIME_CLASS(CMFCOutlookBarPaneButton)}) {
        CObject* object = type->CreateObject();
        CHECK(object && object->GetRuntimeClass() == type);
        delete object;
    }
    Button button;
    CHECK(button.m_bIsWholeText && !button.m_pWndParentBar && button.m_sizeImage == CSize(0, 0));
    CHECK(button.GetImage() == -1 && button.m_bImage && !button.m_bText);

    Pane pane;
    CHECK(pane.m_clrRegText == COLORREF(-1) && pane.m_clrTransparentColor == Key);
    CHECK(pane.m_clrBackColor == ::GetSysColor(COLOR_BTNSHADOW));
    CHECK(pane.m_bLocked && !pane.m_uiBackImageId && !pane.m_bmpBack.GetCount());
    CHECK(pane.m_cxLeftBorder == 6 && pane.m_cyTopBorder == 1);
    CHECK(pane.InternalAddButton(3, L"early", 55) && pane.GetCount() == 1);
    CHECK(pane.At(0)->m_nID == 55 && pane.At(0)->GetImage() == 3 && pane.At(0)->m_pWndParentBar == &pane);
    CHECK(pane.RemoveButton(55) && !pane.GetCount());

    CHECK(pane.Create(&frame, AFX_DEFAULT_TOOLBAR_STYLE, 77, 5));
    CHECK(pane.GetSafeHwnd() && pane.GetDlgCtrlID() == 77 && pane.m_dwControlBarStyle == 5);
    CHECK((pane.m_dwStyle & CBRS_ALIGN_ANY) == CBRS_ALIGN_TOP);
    CHECK(!(pane.m_dwStyle & (CBRS_GRIPPER | CBRS_BORDER_ANY)));
    CHECK(!pane.m_cxLeftBorder && !pane.m_cyTopBorder && !pane.m_cxRightBorder && !pane.m_cyBottomBorder);
    for (auto* scroll : {&pane.m_btnUp, &pane.m_btnDown}) {
        CHECK(scroll->GetSafeHwnd() && scroll->GetParent() == &pane);
        CHECK(!(scroll->GetStyle() & WS_VISIBLE));
    }
    Resize(pane, 120, 90);
    CHECK(pane.CalcFixedLayout(FALSE, TRUE) == CSize(120, 90));
    CDC* none = nullptr;
    CHECK(pane.OnEraseBkgnd(none));
    CHECK(pane.DestroyWindow());
}

void CheckImagesAndButtons(Pane& pane, HBITMAP bitmap) {
    pane.ClearAll();
    CHECK(!pane.m_Images.GetCount());
    CHECK(pane.AddBitmapImage(bitmap) == 0 && pane.m_csImage == CSize(20, 18));
    CHECK(pane.AddBitmapImage(bitmap) == 1 && pane.m_Images.GetCount() == 2);
    CHECK(pane.m_Images.GetTransparentColor() == Key && CSize(pane.m_Images.GetImageSize()) == CSize(20, 18));
    CHECK(::GetObjectType(bitmap) == OBJ_BITMAP);

    CHECK(pane.AddButton(bitmap, L"first", 100));
    CHECK(pane.GetCount() == 1 && pane.At(0)->GetImage() == 2 && pane.At(0)->m_strText == L"first");
    CHECK(pane.At(0)->IsExtraSize() && !pane.At(0)->m_bTextBelow);
    CHECK(pane.AddButton(bitmap, static_cast<LPCWSTR>(nullptr), 101, 0));
    CHECK(pane.GetCount() == 2 && pane.At(0)->m_nID == 101 && pane.At(0)->m_strText.IsEmpty());
    CHECK(pane.AddButton(bitmap, L"far", 102, 99) && pane.GetCount() == 2);   // out of range: nothing is added
    CHECK(pane.AddButton(::LoadIconW(nullptr, IDI_APPLICATION), L"icon", 103) && pane.GetCount() == 3);
    CHECK(!pane.AddButton(L"no such file.bmp", L"file", 104) && !pane.AddButton(9999u, L"none", 105));
    {
        Resources resources;
        CHECK(pane.AddButton(BitmapId, L"bitmap", 106) && pane.GetCount() == 4);
        CHECK(pane.AddButton(BitmapId, LabelId, 107) && pane.At(4)->m_strText == L"Resource label");
        bool thrown = false;
        try {
            pane.AddButton(BitmapId, 9998u, 108);
        } catch (CInvalidArgException* error) {
            thrown = true;
            error->Delete();
        }
        CHECK(thrown && pane.GetCount() == 5);
    }
    pane.At(0)->SetImage(1);
    CHECK(pane.At(0)->GetImage() == 1);
    CHECK(!pane.RemoveButton(999) && pane.RemoveButton(100) && pane.GetCount() == 4);
    CHECK(!pane.RemoveButtonByIndex(-1) && !pane.RemoveButtonByIndex(4) && pane.RemoveButtonByIndex(0));
    CHECK(pane.GetCount() == 3 && pane.At(0)->m_nID == 103);
}

void CheckLayout(Pane& pane, HBITMAP bitmap) {
    Resize(pane, 120, 200);
    AddButtons(pane, bitmap, 2);
    // Without labels a button is the image plus a margin of five pixels.
    CHECK(pane.At(0)->Rect() == CRect(5, 0, 114, 28) && pane.At(1)->Rect() == CRect(5, 28, 114, 56));
    CHECK(pane.At(0)->m_sizeImage == CSize(20, 18));
    pane.SetExtraSpace(4);
    Resize(pane, 100, 200);
    CHECK(pane.At(0)->Rect() == CRect(5, 4, 94, 32) && pane.At(1)->Rect() == CRect(5, 36, 94, 64));
    pane.SetExtraSpace(0);
    Resize(pane, 120, 200);

    CClientDC dc(&pane);
    CFont* old = dc.SelectObject(&afxGlobalData.fontRegular);
    Button button;
    button.m_sizeImage = CSize(16, 12);
    CHECK(CSize(button.OnCalculateSize(&dc, CSize(60, 30), FALSE)) == CSize(51, 40));
    CHECK(CSize(button.OnCalculateSize(&dc, CSize(0, 30), FALSE)) == CSize(20, 40));
    CHECK(CSize(button.OnCalculateSize(&dc, CSize(60, 0), TRUE)) == CSize(70, 12));
    button.m_bTextBelow = TRUE;
    button.m_strText = L"Hello world of words";
    for (int width : {30, 60, 90, 200}) {
        CRect text(0, 0, width - 9, 0);
        const int height = dc.DrawText(button.m_strText, text, DT_CALCRECT | DT_WORDBREAK);
        const CSize size(button.OnCalculateSize(&dc, CSize(width, 18), FALSE));
        CHECK(size.cy == 18 + 10 + height && size.cx == (std::max)(20, (std::min)(width, text.Width())));
        CHECK(button.m_bIsWholeText == (text.Width() <= width));
    }
    // The text takes the width of its longest word.
    int longest = 0;
    for (const wchar_t* word : {L"Hello", L"world", L"of", L"words"})
        longest = (std::max)(longest, static_cast<int>(dc.GetTextExtent(word, static_cast<int>(wcslen(word))).cx));
    CHECK(CSize(button.OnCalculateSize(&dc, CSize(60, 20), TRUE)) == CSize(60 + 10 + longest, 20));
    button.m_strText = L"Oneverylongwordthatdoesnotfit";
    CHECK(CSize(button.OnCalculateSize(&dc, CSize(40, 18), FALSE)).cx == 40 && !button.m_bIsWholeText);
    dc.SelectObject(old);

    button.OnChangeParentWnd(&pane);
    CHECK(button.m_pWndParentBar == &pane && button.IsExtraSize());
    button.OnChangeParentWnd(nullptr);
    CHECK(!button.m_pWndParentBar);
    CMFCToolBar toolbar;
    CHECK(!button.CanBeDropped(&toolbar) && button.CanBeDropped(&pane));
    button.OnChangeParentWnd(&toolbar);
    CHECK(!button.m_pWndParentBar);
}

void DrawButton(Pane& pane, Surface& surface, Button& button, BOOL hot, BOOL customize = FALSE) {
    CAfxDrawState state;
    CHECK(pane.m_Images.PrepareDrawImage(state));
    button.OnDraw(&surface.dc, CRect(5, 5, 72, 72), &pane.m_Images, FALSE, customize, hot);
    pane.m_Images.EndDrawImage(state);
}

void CheckDrawing(Pane& pane, HBITMAP bitmap) {
    const COLORREF back = RGB(192, 200, 208), light = afxGlobalData.clrBarHilite, dark = afxGlobalData.clrBarDkShadow;
    pane.RemoveAllButtons();
    pane.ClearAll();
    CHECK(pane.AddBitmapImage(bitmap) == 0);
    Button button;
    button.m_iImage = 0;
    button.m_strText = L"Label";
    button.OnChangeParentWnd(&pane);

    // The image is centered five pixels below the top; the highlight frame
    // lies two pixels outside it.
    const CRect image(28, 10, 48, 28), label(5, 30, 72, 72);
    {
        Surface plain(80, 80, back);
        DrawButton(pane, plain, button, FALSE);
        CHECK(plain.At(image.left + 5, image.top + 5) == Red && plain.At(image.right - 5, image.top + 5) == Yellow);
        CHECK(plain.At(image.left, image.top) == back && plain.At(26, 8) == back);
    }
    const struct { UINT style; BOOL hot, customize; COLORREF topLeft, bottomRight; int shift; } cases[] = {
        {0, TRUE, FALSE, light, dark, 0},
        {TBBS_PRESSED, FALSE, FALSE, light, dark, 0},
        {TBBS_PRESSED, TRUE, FALSE, dark, light, 1},
        {TBBS_CHECKED, FALSE, FALSE, dark, light, 0},
        {TBBS_CHECKED, TRUE, TRUE, back, back, 0},
        {TBBS_PRESSED, TRUE, TRUE, back, back, 0}};
    for (const auto& item : cases) {
        Surface surface(80, 80, back);
        button.m_nStyle = item.style;
        DrawButton(pane, surface, button, item.hot, item.customize);
        CHECK(surface.At(26, 8) == item.topLeft && surface.At(49, 29) == item.bottomRight);
        CHECK(surface.At(image.left + 3 + item.shift, image.top + 3 + item.shift) == Red);
        if (item.shift) CHECK(surface.At(image.left + 3, image.top + 3) == back);
    }
    button.m_nStyle = TBBS_DISABLED;
    {
        Surface surface(80, 80, back);
        DrawButton(pane, surface, button, FALSE);
        CHECK(!surface.Has(Red, image) && !surface.Has(Yellow, image));
    }

    // Labels.
    button.m_nStyle = 0;
    button.m_bTextBelow = TRUE;
    pane.SetTextColor(RGB(0, 100, 0));
    CHECK(pane.GetRegularColor() == RGB(0, 100, 0));
    {
        Surface surface(80, 80, back), expected(80, 80, back);
        DrawButton(pane, surface, button, FALSE);
        CHECK(surface.dc.GetTextColor() == RGB(0, 100, 0));
        expected.dc.SetTextColor(RGB(0, 100, 0));
        expected.dc.DrawText(button.m_strText, CRect(label), DT_CENTER | DT_WORDBREAK);
        bool same = true;
        for (int y = label.top; y < label.bottom; ++y)
            for (int x = label.left; x < label.right; ++x) same = same && surface.At(x, y) == expected.At(x, y);
        CHECK(same);
        button.m_nStyle = TBBS_DISABLED;
        DrawButton(pane, surface, button, FALSE);
        CHECK(surface.dc.GetTextColor() == afxGlobalData.clrBtnFace);
        button.m_nStyle = 0;
    }
    pane.SetTextColor(COLORREF(-1));
    {
        Surface surface(80, 80, back);
        DrawButton(pane, surface, button, FALSE);
        CHECK(surface.dc.GetTextColor() == afxGlobalData.clrWindow);
        CHECK(pane.m_bmpBack.AddImage(bitmap, TRUE) >= 0);
        DrawButton(pane, surface, button, FALSE);
        CHECK(surface.dc.GetTextColor() == afxGlobalData.clrWindowText);
        button.m_nStyle = TBBS_DISABLED;
        DrawButton(pane, surface, button, FALSE);
        CHECK(surface.dc.GetTextColor() == afxGlobalData.clrGrayedText);
        button.m_nStyle = 0;
        pane.m_bmpBack.Clear();
    }
    pane.m_bDrawShadedHighlight = TRUE;
    {
        Surface surface(80, 80, back);
        DrawButton(pane, surface, button, TRUE);
        const COLORREF shade = surface.At(27, 9);
        CHECK(GetRValue(shade) < GetRValue(back) && GetBValue(shade) < GetBValue(back) && surface.At(25, 9) == back);
    }
    pane.m_bDrawShadedHighlight = FALSE;
}

void CheckPainting(Pane& pane, HBITMAP bitmap) {
    Resize(pane, 120, 100);
    AddButtons(pane, bitmap, 5);
    const COLORREF green = RGB(10, 200, 100), outside = RGB(1, 2, 3);
    pane.SetBackColor(green);
    CHECK(pane.m_clrBackColor == green);
    {
        Surface surface(130, 110, outside);
        surface.dc.SetTextColor(RGB(18, 52, 86));
        pane.DoPaint(&surface.dc);
        CHECK(surface.At(1, 1) == green && surface.At(119, 99) == green);
        CHECK(surface.At(120, 50) == outside && surface.At(50, 100) == outside);
        for (int top : {0, 28, 56}) CHECK(surface.At(54, top + 10) == Red && surface.At(64, top + 10) == Yellow);
        CHECK(surface.dc.GetTextColor() == RGB(18, 52, 86));
    }
    pane.m_iHighlighted = 1;
    {
        Surface surface(130, 110, outside);
        pane.DoPaint(&surface.dc);
        CHECK(surface.At(47, 31) == afxGlobalData.clrBarHilite && surface.At(47, 3) == green);
        pane.m_iButtonCapture = 0;   // the captured button takes precedence
        pane.DoPaint(&surface.dc);
        CHECK(surface.At(47, 3) == afxGlobalData.clrBarHilite && surface.At(47, 31) == green);
    }
    pane.m_iHighlighted = pane.m_iButtonCapture = -1;

    pane.SetTransparentColor(Red);
    CHECK(pane.m_Images.GetTransparentColor() == Red);
    {
        Surface surface(130, 110, outside);
        pane.DoPaint(&surface.dc);
        CHECK(surface.At(54, 10) == green && surface.At(64, 10) == Yellow && surface.At(49, 5) == Key);
    }
    pane.SetTransparentColor(Key);

    {
        Surface surface(130, 110, outside);
        pane.OnEraseWorkArea(&surface.dc, CRect(10, 20, 70, 60));
        CHECK(surface.At(10, 20) == green && surface.At(69, 59) == green);
        CHECK(surface.At(9, 20) == outside && surface.At(70, 59) == outside);
    }
    {
        Resources resources;
        pane.SetBackImage(BitmapId);
        CHECK(pane.m_uiBackImageId == BitmapId && pane.IsBackgroundTexture() && pane.IsDrawShadedHighlight());
        CHECK(CSize(pane.m_bmpBack.GetImageSize()) == CSize(24, 20));
        Surface surface(130, 110, outside);
        pane.OnEraseWorkArea(&surface.dc, CRect(10, 20, 70, 60));
        CHECK(surface.At(10, 20) == RGB(0x33, 0x66, 0x99) && surface.At(69, 59) == RGB(0x33, 0x66, 0x99));
        CHECK(surface.At(9, 20) == outside);
        pane.SendMessage(WM_SYSCOLORCHANGE);
        CHECK(pane.m_uiBackImageId == BitmapId && pane.m_bmpBack.GetCount() == 1);
        pane.SetBackImage(BitmapId + 1);   // missing
        CHECK(!pane.m_uiBackImageId && !pane.IsBackgroundTexture() && pane.IsDrawShadedHighlight());
        pane.SetBackImage(BitmapId);
        pane.SetBackImage(0);
        CHECK(!pane.m_uiBackImageId && !pane.IsBackgroundTexture() && !pane.IsDrawShadedHighlight());
    }
    pane.SetBackColor(green);
    pane.SendMessage(WM_SYSCOLORCHANGE);
    CHECK(pane.m_clrBackColor == afxGlobalData.clrBtnShadow);
}

void CheckScrolling(Pane& pane, HBITMAP bitmap) {
    Resize(pane, 120, 100);
    AddButtons(pane, bitmap, 6);
    const auto visible = [](CWnd& wnd) { return (wnd.GetStyle() & WS_VISIBLE) != 0; };
    CHECK(pane.m_bScrollDown && visible(pane.m_btnDown) && !visible(pane.m_btnUp));
    pane.ScrollUp();
    CHECK(pane.m_iScrollOffset == 0 && pane.m_iFirstVisibleButton == 0);
    pane.ScrollDown();
    CHECK(pane.m_iScrollOffset == 28 && pane.m_iFirstVisibleButton == 1 && pane.At(1)->Rect().top == 0);
    CHECK(visible(pane.m_btnUp));
    CRect bounds;
    pane.m_btnDown.GetWindowRect(&bounds);
    pane.ScreenToClient(&bounds);
    CHECK(bounds.right == 115 && bounds.bottom == 95);
    pane.m_btnUp.GetWindowRect(&bounds);
    pane.ScreenToClient(&bounds);
    CHECK(bounds.right == 115 && bounds.top == 5);
    for (int i = 0; i < 9; ++i) pane.ScrollDown();
    CHECK(!pane.m_bScrollDown && !visible(pane.m_btnDown) && pane.m_iFirstVisibleButton == 3);
    pane.ScrollPageUp();
    CHECK(pane.m_iFirstVisibleButton == 0 && pane.m_iScrollOffset == 0);
    pane.ScrollPageDown();
    CHECK(pane.m_iFirstVisibleButton == 3 && pane.m_iScrollOffset == 84);
    Resize(pane, 120, 400);
    CHECK(pane.m_iScrollOffset == 0 && pane.m_iFirstVisibleButton == 0 && !visible(pane.m_btnUp));
    Resize(pane, 120, 14);   // no room for the scroll button
    CHECK(pane.m_bScrollDown && !visible(pane.m_btnDown));
    pane.m_bDontAdjustLayout = TRUE;
    pane.layouts = 0;
    Resize(pane, 110, 100);
    CHECK(pane.layouts > 0 && pane.At(0)->Rect() == CRect(5, 0, 104, 28));
    pane.m_bDontAdjustLayout = FALSE;
    Resize(pane, 120, 100);

    // A press on the scroll button scrolls at once and again while it is held.
    CPoint point(107, 87);
    pane.ClientToScreen(&point);
    ::SetCursorPos(point.x, point.y);
    MSG message{pane.m_hWnd, WM_LBUTTONDOWN, MK_LBUTTON, 0};
    pane.PreTranslateMessage(&message);
    CHECK(pane.m_iFirstVisibleButton == 1 && pane.m_btnDown.IsPushed());
    pane.SendMessage(WM_TIMER, 0xec14);
    CHECK(pane.m_iFirstVisibleButton == 2);
    message.message = WM_LBUTTONUP;
    message.wParam = 0;
    pane.PreTranslateMessage(&message);
    pane.SendMessage(WM_TIMER, 0xec14);
    CHECK(pane.m_iFirstVisibleButton == 2);
    pane.RemoveAllButtons();
    CHECK(!pane.GetCount() && !pane.m_iScrollOffset && !pane.m_iFirstVisibleButton && !pane.m_bScrollDown);
}

void CheckMouse(Frame& frame, Pane& pane, HBITMAP bitmap) {
    AddButtons(pane, bitmap, 3);
    pane.SetOwner(&frame);
    frame.SetFocus();
    const auto send = [&](UINT message, int x, int y, WPARAM keys = 0) {
        CPoint point(x, y);
        pane.ClientToScreen(&point);
        ::SetCursorPos(point.x, point.y);
        pane.SendMessage(message, keys, MAKELPARAM(x, y));
    };
    send(WM_MOUSEMOVE, 30, 35);
    CHECK(pane.m_iHighlighted == 1);
    send(WM_LBUTTONDOWN, 30, 35, MK_LBUTTON);
    CHECK(pane.m_iButtonCapture == 1 && (pane.At(1)->m_nStyle & TBBS_PRESSED) && ::GetCapture() == pane.m_hWnd);
    send(WM_MOUSEMOVE, 30, 10, MK_LBUTTON);
    CHECK(!(pane.At(1)->m_nStyle & TBBS_PRESSED));
    send(WM_MOUSEMOVE, 30, 35, MK_LBUTTON);
    CHECK(pane.At(1)->m_nStyle & TBBS_PRESSED);
    send(WM_LBUTTONUP, 30, 35);
    CHECK(pane.sent == 2 && frame.command == 2 && pane.m_iButtonCapture == -1 && pane.m_iHighlighted == -1);
    CHECK(!(pane.At(1)->m_nStyle & TBBS_PRESSED) && ::GetCapture() != pane.m_hWnd);
    frame.command = 0;
    send(WM_MOUSEMOVE, 30, 35);
    send(WM_LBUTTONDOWN, 30, 35, MK_LBUTTON);
    send(WM_LBUTTONUP, 30, 10);
    CHECK(frame.command == 0 && pane.m_iButtonCapture == -1);

    NCCALCSIZE_PARAMS params{};
    params.rgrc[0] = {10, 20, 200, 300};
    pane.m_cxLeftBorder = 3;
    pane.m_cyTopBorder = 4;
    pane.m_cxRightBorder = 5;
    pane.m_cyBottomBorder = 6;
    pane.SendMessage(WM_NCCALCSIZE, 0, reinterpret_cast<LPARAM>(&params));
    CHECK(CRect(params.rgrc[0]) == CRect(14, 23, 194, 295));
    pane.m_cxLeftBorder = pane.m_cyTopBorder = pane.m_cxRightBorder = pane.m_cyBottomBorder = 0;
}

void FillList(CObList& list, std::initializer_list<UINT> ids) {
    while (!list.IsEmpty()) delete list.RemoveHead();
    for (UINT id : ids) {
        auto* button = new Button;
        button->m_nID = id;
        list.AddTail(button);
    }
}

void CheckState(Pane& pane, HBITMAP bitmap) {
    CHECK(!pane.RestoreOriginalState() && !pane.CanBeRestored());
    AddButtons(pane, bitmap, 4);
    pane.At(1)->m_nStyle = TBBS_CHECKED;
    pane.At(1)->m_dwdItemData = 77;
    pane.SetDefaultState();
    CHECK(pane.m_OrigButtons.GetCount() == 4 && pane.CanBeRestored());
    auto* saved = static_cast<Button*>(pane.m_OrigButtons.GetHead());
    CHECK(saved != pane.At(0) && saved->m_nID == 1 && saved->m_strText == L"b1" && saved->m_pWndParentBar == &pane);
    CHECK(pane.RemoveButton(2) && pane.GetCount() == 3);
    CHECK(pane.RestoreOriginalState() && pane.GetCount() == 4 && pane.m_Buttons.GetCount() == 4);
    CHECK(pane.At(1)->m_nID == 2 && pane.At(1)->m_nStyle == TBBS_CHECKED && pane.At(1)->m_dwdItemData == 77);
    CHECK(pane.At(1)->Rect() == CRect(5, 28, 114, 56));

    CObList list;
    FillList(list, {9});
    pane.CopyButtonsList(pane.m_Buttons, list);
    CHECK(list.GetCount() == 4 && static_cast<Button*>(list.GetTail())->m_nID == 4);

    // The saved layout survives only while the original buttons are the same.
    const auto update = [&](std::initializer_list<UINT> previous) {
        CHECK(pane.RestoreOriginalState() && pane.RemoveButton(3));
        FillList(list, previous);
        return pane.SmartUpdate(list);
    };
    CHECK(!update({1, 2, 3, 4}) && pane.GetCount() == 3);
    CHECK(!update({}) && pane.GetCount() == 3);
    CHECK(update({1, 2, 3}) && pane.GetCount() == 4);
    CHECK(update({1, 2, 3, 4, 9}) && pane.GetCount() == 4);
    CHECK(update({2, 3, 4, 1}) && pane.GetCount() == 4);
    FillList(list, {});
}

void CheckContextMenu(Pane& pane, HBITMAP bitmap) {
    AddButtons(pane, bitmap, 2);
    for (BOOL customize : {FALSE, TRUE}) {
        if (customize) CMFCToolBar::SetCustomizeMode(TRUE);
        CMenu menu;
        CHECK(menu.CreatePopupMenu());
        for (UINT id = 0x420e; id <= 0x4216; ++id) menu.AppendMenu(MF_STRING, id, L"item");
        CHECK(pane.EnableContextMenuItems(pane.At(1), &menu));
        for (UINT id : {0x420e, 0x420f, 0x4211, 0x4212, 0x4213, 0x4214, 0x4215})
            CHECK(((menu.GetMenuState(id, MF_BYCOMMAND) & MF_GRAYED) != 0) == (customize != FALSE));
        CHECK(!(menu.GetMenuState(0x4216, MF_BYCOMMAND) & MF_GRAYED));
        CHECK(menu.GetMenuState(0x4212, MF_BYCOMMAND) & MF_CHECKED);
        if (customize) CMFCToolBar::SetCustomizeMode(FALSE);
    }
}

void CheckDragAndDrop(Pane& pane, HBITMAP bitmap) {
    Resize(pane, 120, 100);
    AddButtons(pane, bitmap, 5);
    COleDataSource paneSource, barSource;
    CHECK(pane.At(0)->PrepareDrag(paneSource));
    CMFCToolBarButton plain(555, 2, L"plain");
    CHECK(plain.PrepareDrag(barSource));
    COleDataObject paneData, barData;
    paneData.Attach(static_cast<LPDATAOBJECT>(paneSource.GetInterface(&IID_IDataObject)), FALSE);
    barData.Attach(static_cast<LPDATAOBJECT>(barSource.GetInterface(&IID_IDataObject)), FALSE);

    CMFCToolBarButton* dropped = pane.CreateDroppedButton(&paneData);
    CHECK(dropped && dropped->IsKindOf(RUNTIME_CLASS(CMFCOutlookBarPaneButton)) && dropped->m_nID == 1);
    delete dropped;
    CHECK(!pane.CreateDroppedButton(&barData));

    const CPoint middle(30, 35), down(107, 88), up(107, 12);
    CHECK(pane.OnDragOver(&paneData, 0, middle) == DROPEFFECT_NONE);   // locked
    pane.m_bLocked = FALSE;
    CHECK(pane.OnDragOver(&paneData, 0, middle) == DROPEFFECT_MOVE && pane.m_iDragIndex == 1);
    CHECK(pane.OnDragOver(&paneData, MK_CONTROL, middle) == DROPEFFECT_COPY);
    CHECK(pane.OnDragOver(&barData, 0, middle) == DROPEFFECT_NONE);
    CHECK(pane.OnDragOver(&barData, 0, down) == DROPEFFECT_NONE && pane.m_iFirstVisibleButton == 0);
    CHECK(pane.OnDragOver(&paneData, 0, down) == DROPEFFECT_NONE && pane.m_iFirstVisibleButton == 1);
    CHECK(pane.OnDragOver(&paneData, 0, up) == DROPEFFECT_NONE && pane.m_iFirstVisibleButton == 0);
    pane.m_bLocked = TRUE;
    pane.m_iDragIndex = -1;
}

struct DockFrame : CFrameWndEx {
    void PostNcDestroy() override {}
};
struct Bar : CMFCOutlookBar {
    int added = 0;
    CString title;
    void PostNcDestroy() override {}
    BOOL AddTab(CWnd* page, BOOL visible, BOOL active, BOOL detachable) override {
        CHECK(page && visible && active && detachable);
        page->GetWindowText(title);
        ++added;
        return TRUE;
    }
};

// The pointer of a shared desktop can be moved by others, so check its place.
void PlaceCursor(int x, int y) {
    for (int attempt = 0; attempt < 50; ++attempt) {
        CPoint place;
        if (::SetCursorPos(x, y) && ::GetCursorPos(&place) && place == CPoint(x, y)) return;
        ::Sleep(20);
    }
}

void CheckDocking() {
    DockFrame frame;
    CHECK(frame.Create(nullptr, L"dock", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500)));
    // Another window must not cover the points that are tested.
    frame.SetWindowPos(&CWnd::wndTopMost, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    frame.EnableDocking(CBRS_ALIGN_ANY);
    Bar bar;
    CHECK(bar.Create(L"bar", &frame, CRect(0, 0, 150, 300), 900, WS_CHILD | WS_VISIBLE | CBRS_LEFT));
    bar.EnableDocking(CBRS_ALIGN_LEFT);
    frame.DockPane(&bar);
    frame.RecalcLayout();
    CRect bounds;
    bar.GetWindowRect(&bounds);

    Pane pane;
    CHECK(pane.Create(&frame));
    CBasePane* target = &pane;
    PlaceCursor(bounds.left + 10, bounds.top + 30);
    CHECK(pane.IsChangeState(5, &target) == CS_DOCK_IMMEDIATELY && target == &bar);
    PlaceCursor(bounds.right + 100, bounds.top + 50);
    CHECK(pane.IsChangeState(5, &target) == CS_NOTHING && !target);

    CRect floating(0, 0, 50, 50);
    CHECK(!pane.OnBeforeFloat(floating, DM_MOUSE) && pane.OnBeforeFloat(floating, DM_DBL_CLICK));
    CHECK(!pane.m_hRecentOutlookWnd);
    {
        CWnd page;
        CHECK(page.Create(AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE, CRect(200, 100, 300, 300), &frame, 901));
        Pane child;
        CHECK(child.Create(&page));
        page.GetWindowRect(&bounds);
        PlaceCursor(bounds.left + 5, bounds.top + 5);
        CHECK(!child.OnBeforeFloat(floating, DM_MOUSE) && !child.m_hRecentOutlookWnd);
        PlaceCursor(bounds.right + 20, bounds.top + 5);
        CHECK(child.OnBeforeFloat(floating, DM_MOUSE) && child.m_hRecentOutlookWnd == frame.m_hWnd);
        CHECK(child.DestroyWindow());
    }

    CMFCToolBar toolbar;
    CHECK(toolbar.Create(&frame));
    pane.SetWindowText(L"Page");
    CHECK(!pane.Dock(nullptr, nullptr, DM_MOUSE) && !pane.Dock(&toolbar, nullptr, DM_MOUSE));
    CHECK(!pane.Dock(&bar, nullptr, DM_DBL_CLICK) && !bar.added);
    CHECK(pane.Dock(&bar, nullptr, DM_MOUSE) && bar.added == 1 && bar.title == L"Page");
}
} // namespace

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    CHECK(AfxOleInit());
    app.SetRegistryKey(L"OpenMFC outlook pane test");
    {
        Frame frame;
        CHECK(frame.Create(nullptr, L"Outlook pane", WS_POPUP | WS_VISIBLE, CRect(0, 0, 400, 400)));
        CheckCreation(frame);
        Pane pane;
        CHECK(pane.Create(&frame));
        const HBITMAP bitmap = MakeBitmap(20, 18);
        CheckImagesAndButtons(pane, bitmap);
        CheckLayout(pane, bitmap);
        CheckDrawing(pane, bitmap);
        CheckPainting(pane, bitmap);
        CheckScrolling(pane, bitmap);
        CheckMouse(frame, pane, bitmap);
        CheckState(pane, bitmap);
        CheckContextMenu(pane, bitmap);
        CheckDragAndDrop(pane, bitmap);
        ::DeleteObject(bitmap);
        CHECK(pane.DestroyWindow() && !pane.m_hWnd && !pane.m_btnUp.m_hWnd);
    }
    CheckDocking();
    if (failures) {
        std::printf("%d outlook pane checks failed\n", failures);
        return 1;
    }
    std::puts("Outlook pane tests passed");
    return 0;
}
