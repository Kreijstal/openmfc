// Build against the Microsoft headers. The tests drive the same dialogs under
// the system MFC DLL and the OpenMFC replacement.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afximageeditordialog.h>
#include <afxtoolbarbuttoncustomizedialog.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
COLORREF Pixel(CBitmap& bitmap, int x, int y) {
    HDC dc = ::CreateCompatibleDC(nullptr);
    CHECK(dc);
    HGDIOBJ old = ::SelectObject(dc, bitmap.GetSafeHandle());
    CHECK(old);
    COLORREF color = ::GetPixel(dc, x, y);
    ::SelectObject(dc, old);
    ::DeleteDC(dc);
    return color;
}

struct Editor : CMFCImageEditorDialog {
    using CMFCImageEditorDialog::CMFCImageEditorDialog;
    using CMFCImageEditorDialog::m_nBitsPixel;
    using CMFCImageEditorDialog::GetMode;
    using CMFCImageEditorDialog::m_sizeImage;
    bool initialized = false;

    BOOL OnInitDialog() override {
        CHECK(CMFCImageEditorDialog::OnInitDialog());
        CHECK(m_wndLargeDrawArea.GetSafeHwnd() == ::GetDlgItem(m_hWnd, IDC_AFXBARRES_DRAW_AREA));
        CHECK(m_wndPaletteBar.GetDlgCtrlID() == AFX_IDW_TOOLBAR);
        CHECK(m_wndColorBar.GetDlgCtrlID() == IDC_AFXBARRES_COLORS);
        CHECK(m_wndPaletteBar.GetCount() == 10);
        CHECK(m_wndPaletteBar.GetButton(0)->m_nID == ID_AFX_TOOL_PEN);
        CHECK(m_wndPaletteBar.GetButton(3)->Rect().top > m_wndPaletteBar.GetButton(2)->Rect().top);
        CHECK(m_wndColorBar.GetCount() == (m_nBitsPixel > 8 ? 23 : 16));
        CHECK(m_wndColorBar.GetColor() == RGB(0, 0, 0));
        CHECK(m_rectPreviewImage.Size() == m_sizeImage);
        CHECK(m_rectPreviewFrame.Size() == m_sizeImage + CSize(8, 8));
        CHECK(m_wndLargeDrawArea.m_rectParentPreviewArea == m_rectPreviewImage);

        const UINT commands[] = {ID_AFX_TOOL_PEN, ID_AFX_TOOL_FILL, ID_AFX_TOOL_LINE, ID_AFX_TOOL_RECT,
                                 ID_AFX_TOOL_ELLIPSE, ID_AFX_TOOL_PICK};
        for (int i = 0; i < _countof(commands); ++i) {
            SendMessage(WM_COMMAND, commands[i]);
            CHECK(static_cast<int>(GetMode()) == i);
        }
        SendMessage(WM_COMMAND, ID_AFX_TOOL_CLEAR);
        CHECK(Pixel(*m_pBitmap, 0, 0) == ::GetSysColor(COLOR_BTNFACE));
        const COLORREF ink = RGB(33, 99, 201);
        CHECK(OnPickColor(ink));
        CHECK(m_wndColorBar.GetColor() == ink && GetMode() == CMFCImagePaintArea::IMAGE_EDIT_MODE_PEN);
        m_wndLargeDrawArea.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(4, 4));
        m_wndLargeDrawArea.SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(4, 4));
        CHECK(Pixel(*m_pBitmap, 0, 0) == ink);
        if (m_nBitsPixel > 8) {
            SendMessage(WM_COMMAND, ID_AFX_TOOL_COPY);
            CHECK(::IsClipboardFormatAvailable(CF_BITMAP));
            SendMessage(WM_COMMAND, ID_AFX_TOOL_CLEAR);
            CHECK(Pixel(*m_pBitmap, 0, 0) != ink);
            SendMessage(WM_COMMAND, ID_AFX_TOOL_PASTE);
            CHECK(Pixel(*m_pBitmap, 0, 0) == ink);
            SendMessage(WM_COMMAND, ID_AFX_TOOL_FILL);
            CRect bounds;
            m_wndLargeDrawArea.GetClientRect(bounds);
            const auto click = MAKELPARAM(bounds.CenterPoint().x, bounds.CenterPoint().y);
            m_wndLargeDrawArea.SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, click);
            m_wndLargeDrawArea.SendMessage(WM_LBUTTONUP, 0, click);
            CHECK(Pixel(*m_pBitmap, 9, 8) == ink);
        }
        initialized = true;
        PostMessage(WM_COMMAND, IDOK);
        return TRUE;
    }
};

void CheckEditor() {
    CClientDC screen(nullptr);
    CBitmap image;
    CHECK(image.CreateCompatibleBitmap(&screen, 16, 15));
    BITMAP data{};
    CHECK(image.GetBitmap(&data));
    Editor editor(&image);
    CHECK(editor.m_sizeImage == CSize(16, 15));
    CHECK(editor.m_nBitsPixel == data.bmBitsPixel);
    CHECK(editor.GetMode() == CMFCImagePaintArea::IMAGE_EDIT_MODE_PEN);
    CHECK(editor.DoModal() == IDOK && editor.initialized);
    Editor palette(&image, nullptr, 4);
    CHECK(palette.m_nBitsPixel == 4);
    CHECK(palette.DoModal() == IDOK && palette.initialized);
}

struct UserImages : CMFCToolBarImages {
    UserImages() {
        SetImageSize(CSize(16, 15));
        m_bUserImagesList = TRUE;
        CClientDC screen(nullptr);
        CBitmap image;
        CHECK(image.CreateCompatibleBitmap(&screen, 16, 15));
        HDC dc = ::CreateCompatibleDC(nullptr);
        HGDIOBJ old = ::SelectObject(dc, image.GetSafeHandle());
        CHECK(::PatBlt(dc, 0, 0, 16, 15, WHITENESS));
        ::SelectObject(dc, old);
        ::DeleteDC(dc);
        for (int i = 0; i < 4; ++i)
            CHECK(AddImage(static_cast<HBITMAP>(image.GetSafeHandle())) == i);
    }
    COLORREF PixelAt(int index) const {
        HDC dc = ::CreateCompatibleDC(nullptr);
        HGDIOBJ old = ::SelectObject(dc, GetImageWell());
        CHECK(old);
        COLORREF result = ::GetPixel(dc, 16 * index + 10, 10);
        ::SelectObject(dc, old);
        ::DeleteDC(dc);
        return result;
    }
};

struct ImageList : CMFCToolBarButtonsListButton {
    void Check(CWnd& parent, CMFCToolBarImages& images) {
        CHECK(Create(L"", WS_CHILD | WS_VISIBLE | BS_OWNERDRAW, CRect(0, 0, 64, 50), &parent, 123));
        CHECK(SendMessage(WM_GETDLGCODE) & DLGC_WANTARROWS);
        SetImages(&images);
        CHECK(m_sizeButton == CSize(22, 22));
        CMFCToolBarButton buttons[4];
        for (int i = 0; i < 4; ++i) {
            buttons[i].SetImage(i);
            AddButton(&buttons[i]);
        }
        CHECK(m_Buttons.GetCount() == 4 && m_bInited);
        CHECK(GetScrollBarCtrl(SB_VERT) && !GetScrollBarCtrl(SB_HORZ));
        CHECK(m_iScrollTotal == 81 && m_iScrollPage == 1);
        CHECK(HitTest(CPoint(6, 8)) == &buttons[0]);
        CHECK(!SelectButton(9) && SelectButton(0));
        CHECK(GetSelectedButton() == &buttons[0]);
        SendMessage(WM_KEYDOWN, VK_RIGHT);
        CHECK(GetSelectedButton() == &buttons[1]);
        SendMessage(WM_VSCROLL, SB_LINEDOWN, reinterpret_cast<LPARAM>(m_wndScrollBar.GetSafeHwnd()));
        CHECK(m_iScrollOffset == 27);
        CHECK(HitTest(CPoint(6, 8)) == &buttons[1]);
        SendMessage(WM_VSCROLL, SB_BOTTOM, reinterpret_cast<LPARAM>(m_wndScrollBar.GetSafeHwnd()));
        SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(6, 8));
        CHECK(GetSelectedButton() == &buttons[3]);
        SendMessage(WM_KEYDOWN, VK_HOME);
        CHECK(GetSelectedButton() == &buttons[0]);
        RemoveButtons();
        CHECK(m_Buttons.IsEmpty() && !GetSelectedButton() && !m_iScrollTotal && !m_iScrollOffset);
        CHECK(DestroyWindow());
    }
};

UINT editorResult;
int editorVisits;
void CALLBACK CloseImageEditor(HWND, UINT, UINT_PTR timer, DWORD) {
    HWND editor = ::GetActiveWindow();
    CHECK(editor && ::GetDlgItem(editor, IDC_AFXBARRES_DRAW_AREA));
    ::KillTimer(nullptr, timer);
    ++editorVisits;
    ::SendMessageW(editor, WM_COMMAND, ID_AFX_TOOL_CLEAR, 0);
    ::PostMessageW(editor, WM_COMMAND, editorResult, 0);
}

struct Properties : CMFCToolBarButtonCustomizeDialog {
    using CMFCToolBarButtonCustomizeDialog::CMFCToolBarButtonCustomizeDialog;
    void Edit(UINT command, UINT result) {
        int prior = editorVisits;
        editorResult = result;
        CHECK(::SetTimer(nullptr, 0, 120, CloseImageEditor));
        SendMessage(WM_COMMAND, command);
        CHECK(editorVisits == prior + 1);
    }
    BOOL OnInitDialog() override {
        CHECK(CMFCToolBarButtonCustomizeDialog::OnInitDialog());
        CHECK(m_strButtonText == L"Build" && m_strAccel == L"Ctrl+B");
        CHECK(m_wndButtonList.GetSelectedButton() && m_iSelImage == 1);
        CHECK(m_wndEditImage.IsWindowEnabled() && m_wndAddImage.IsWindowEnabled());
        SendMessage(WM_COMMAND, IDC_AFXBARRES_TEXT);
        CHECK(!m_bImage && m_bText && !m_wndButtonList.IsWindowEnabled());
        SendMessage(WM_COMMAND, IDC_AFXBARRES_IMAGE_TEXT);
        CHECK(m_bImage && m_bText && m_wndButtonList.IsWindowEnabled());
        CHECK(!m_wndButtonList.SelectButton(0));
        CHECK(m_wndButtonList.SelectButton(2) && m_iSelImage == 2);
        auto& user = *static_cast<UserImages*>(m_pImages);
        CHECK(user.PixelAt(2) == RGB(255,255,255));
        Edit(IDC_AFXBARRES_EDIT_IMAGE, IDCANCEL);
        CHECK(user.PixelAt(2) == RGB(255,255,255));
        Edit(IDC_AFXBARRES_EDIT_IMAGE, IDOK);
        CHECK(user.PixelAt(2) == ::GetSysColor(COLOR_BTNFACE));
        Edit(IDC_AFXBARRES_ADD_IMAGE, IDCANCEL);
        CHECK(user.GetCount() == 4 && m_iSelImage == 2);
        Edit(IDC_AFXBARRES_ADD_IMAGE, IDOK);
        CHECK(user.GetCount() == 5 && m_iSelImage == 4);
        CHECK(m_wndButtonList.GetSelectedButton()->GetImage() == 4);
        m_wndButtonText.SetWindowText(L"Compile");
        PostMessage(WM_COMMAND, IDOK);
        return TRUE;
    }
};

struct CustomizeBar : CMFCToolBar {
    void CheckMenu(int index, UINT checked, UINT disabled) {
        CMenu popup;
        CHECK(popup.CreatePopupMenu());
        for (UINT id = ID_AFXBARRES_TOOLBAR_RESET; id <= ID_AFXBARRES_TOOLBAR_NEW_MENU; ++id)
            CHECK(popup.AppendMenu(MF_STRING, id, L"Command"));
        auto* button = GetButton(index);
        CHECK(CMFCToolBar::EnableContextMenuItems(button, &popup));
        CHECK(popup.GetMenuState(checked, MF_BYCOMMAND) & MF_CHECKED);
        CHECK(popup.GetMenuState(disabled, MF_BYCOMMAND) & MF_GRAYED);
    }

    void Check(CWnd& parent, UserImages& images) {
        CMFCToolBarImages empty;
        CHECK(!CMFCToolBar::SetUserImages(&empty));
        CHECK(CMFCToolBar::SetUserImages(&images));
        CHECK(CMFCToolBar::GetUserImages() == &images);
        CHECK(CMFCToolBar::Create(&parent, WS_CHILD | WS_VISIBLE | CBRS_TOP, 234));
        const UINT commands[] = {405, 406, 0, 407};
        CHECK(CMFCToolBar::SetButtons(commands, 4, TRUE));
        m_iSelected = 0;
        CheckMenu(0, ID_AFXBARRES_TOOLBAR_IMAGE, ID_AFXBARRES_TOOLBAR_START_GROUP);
        GetButton(0)->m_strText = L"Label";
        OnToolbarText();
        CHECK(GetButton(0)->m_bText && !GetButton(0)->m_bImage);
        CheckMenu(0, ID_AFXBARRES_TOOLBAR_TEXT, ID_AFXBARRES_COPY_IMAGE);
        OnToolbarImageAndText();
        CHECK(GetButton(0)->m_bText && GetButton(0)->m_bImage);
        CheckMenu(0, ID_AFXBARRES_TOOLBAR_IMAGE_AND_TEXT, ID_AFXBARRES_TOOLBAR_START_GROUP);
        CHECK(OnCmdMsg(ID_AFXBARRES_TOOLBAR_IMAGE, CN_COMMAND, nullptr, nullptr));
        CHECK(!GetButton(0)->m_bText && GetButton(0)->m_bImage);
        GetButton(3)->m_bImage = FALSE;
        CheckMenu(3, ID_AFXBARRES_TOOLBAR_START_GROUP, ID_AFXBARRES_COPY_IMAGE);
        m_iSelected = 1;
        OnToolbarStartGroup();
        CHECK(GetCount() == 5 && m_iSelected == 2 && GetButton(1)->m_nID == 0);
        OnToolbarStartGroup();
        CHECK(GetCount() == 4 && GetButton(1)->m_nID == 406);
        m_iSelected = 1;
        GetButton(1)->m_nID = 416;
        GetButton(1)->m_bUserButton = TRUE;
        GetButton(1)->SetImage(3);
        CHECK(GetCmdMgr()->GetCmdImage(416, TRUE) == 3);
        OnToolbarReset();
        CHECK(GetCmdMgr()->GetCmdImage(416, TRUE) == -1);
        CHECK(DestroyWindow());
    }
};

void CheckButtonProperties() {
    UserImages images;
    CWnd parent;
    CHECK(parent.CreateEx(0, L"STATIC", L"", WS_POPUP, 0, 0, 120, 110, nullptr, nullptr));
    ImageList().Check(parent, images);
    CustomizeBar().Check(parent, images);
    CHECK(parent.DestroyWindow());
    CMFCToolBarButton button(354, 1, L"Build\tCtrl+B", TRUE);
    Properties properties(&button, &images, nullptr, 1, FALSE);
    CHECK(properties.DoModal() == IDOK);
    CHECK(button.m_strText == L"Compile\tCtrl+B");
    CHECK(button.GetImage() == 4 && button.m_bText && button.m_bImage);
}
} // namespace

int main() {
    CWinApp app;
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    CHECK(SUCCEEDED(::OleInitialize(nullptr)));
    CheckEditor();
    CheckButtonProperties();
    ::OleUninitialize();
    std::puts("Feature pack image editor tests passed");
}
