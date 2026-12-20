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
} // namespace

int main() {
    CWinApp app;
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), SW_SHOW));
    CHECK(SUCCEEDED(::OleInitialize(nullptr)));
    CheckEditor();
    ::OleUninitialize();
    std::puts("Feature pack image editor tests passed");
}
