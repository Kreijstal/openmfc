// Feature-pack bitmap editor. The supplied bitmap is edited in place. The
// toolbar customization dialog passes a working copy until the user accepts.
#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCImageEditorSupport.h"
#include "detail/DialogExMembers.h"
#include "detail/DlgcoreSupport.h"
#include "detail/FeatureDialogTemplate.h"
#include "detail/MessageMapEntries.h"

extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(void*, int, void*);
extern "C" void MS_ABI impl__OnDestroy_CDialogEx__IEAAXXZ(CDialogEx*);
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT, UINT, UINT);
extern "C" void MS_ABI impl__TransparentBlt_CMFCToolBarImages__KAXPEAUHDC____HHHHPEAVCDC__HHKHH_Z(
    HDC, int, int, int, int, CDC*, int, int, COLORREF, int, int);

namespace {
enum : UINT {
    EditorDialog = 16133, PaletteToolbar = 16138, PaletteToolbar32 = 16139,
    DrawArea = 16513, Colors = 16516, Preview = 16519, Palette = 16533,
    Fill = 16901, Pen, Pick, Line, Rect, EllipseTool, Copy, Paste, Clear
};
constexpr UINT tools[] = { Pen, Fill, Pick, Line, Rect, EllipseTool, 0, Copy, Paste, Clear };
constexpr UINT modeCommands[] = { Pen, Fill, Line, Rect, EllipseTool, Pick };
constexpr COLORREF basicColors[] = {
    RGB(0,0,0), RGB(128,0,0), RGB(0,128,0), RGB(128,128,0),
    RGB(0,0,128), RGB(128,0,128), RGB(0,128,128), RGB(192,192,192),
    RGB(128,128,128), RGB(255,0,0), RGB(0,255,0), RGB(255,255,0),
    RGB(0,0,255), RGB(255,0,255), RGB(0,255,255), RGB(255,255,255)
};
const openmfc::detail::FeatureDialogTemplate& EditorTemplate() {
    static const auto dialog = [] {
        openmfc::detail::FeatureDialogTemplate t(L"Button Image Editor", 211, 206);
        t.Add(WORD(-1), L"STATIC", L"Image", 7, 7, 110, 9);
        t.Add(DrawArea, L"BUTTON", L"", 7, 17, 110, 110, BS_OWNERDRAW);
        t.Add(WORD(-1), L"STATIC", L"Colors", 138, 7, 66, 9);
        t.Add(Colors, L"STATIC", L"", 138, 18, 66, 72, SS_ETCHEDFRAME);
        t.Add(WORD(-1), L"BUTTON", L"Preview", 7, 135, 65, 36, BS_GROUPBOX);
        t.Add(Preview, L"STATIC", L"", 29, 147, 26, 16, SS_GRAYFRAME);
        t.Add(WORD(-1), L"STATIC", L"Tools", 138, 94, 66, 9);
        t.Add(Palette, L"STATIC", L"", 138, 105, 66, 58, SS_ETCHEDFRAME);
        t.Add(WORD(-1), L"STATIC", L"", 7, 178, 198, 1, SS_ETCHEDHORZ);
        t.Add(IDOK, L"BUTTON", L"OK", 99, 185, 50, 14, BS_DEFPUSHBUTTON | WS_TABSTOP);
        t.Add(IDCANCEL, L"BUTTON", L"Cancel", 154, 185, 50, 14, WS_TABSTOP);
        return t;
    }();
    return dialog;
}

CRect ChildBounds(CWnd& parent, CWnd& control) {
    CRect rect;
    ::GetWindowRect(control.GetSafeHwnd(), rect);
    ::MapWindowPoints(nullptr, parent.GetSafeHwnd(), reinterpret_cast<POINT*>(&rect), 2);
    return rect;
}

// Draw the nine monochrome tools when MFC's palette bitmap resources are
// unavailable. Each glyph occupies a 16-by-15 cell in the locked image strip.
bool CreatePaletteImages(CMFCToolBarImages& images) {
    CClientDC screen(nullptr);
    CDC dc;
    if (!dc.Attach(::CreateCompatibleDC(screen.GetSafeHdc()))) return false;
    CBitmap strip;
    if (!strip.Attach(::CreateCompatibleBitmap(screen.GetSafeHdc(), 9 * 16, 15))) return false;
    HDC hdc = dc.GetSafeHdc();
    HGDIOBJ original = ::SelectObject(hdc, strip.GetSafeHandle());
    RECT bounds{0, 0, 9 * 16, 15};
    ::FillRect(hdc, &bounds, ::GetSysColorBrush(COLOR_BTNFACE));
    ::SelectObject(hdc, ::GetStockObject(BLACK_PEN));
    ::SelectObject(hdc, ::GetStockObject(WHITE_BRUSH));
    auto line = [hdc](int x1, int y1, int x2, int y2) {
        ::MoveToEx(hdc, x1, y1, nullptr);
        ::LineTo(hdc, x2, y2);
    };
    POINT pencil[]{{2,12},{3,8},{11,1},{14,4},{6,11}};
    ::Polygon(hdc, pencil, 5);
    line(3,8,7,12);
    line(9,3,13,7);
    POINT bucket[]{{18,7},{24,1},{30,7},{24,13}};
    ::Polygon(hdc, bucket, 4);
    line(18,7,30,7);
    line(30,8,30,13);
    line(34,12,44,2);
    line(35,12,45,2);
    line(38,4,44,10);
    ::Ellipse(hdc, 42, 0, 47, 5);
    line(50,12,62,1);
    ::SelectObject(hdc, ::GetStockObject(NULL_BRUSH));
    ::Rectangle(hdc, 66, 2, 78, 13);
    ::Ellipse(hdc, 82, 2, 94, 13);
    ::SelectObject(hdc, ::GetStockObject(WHITE_BRUSH));
    ::Rectangle(hdc, 98, 1, 106, 11);
    ::Rectangle(hdc, 102, 4, 110, 14);
    line(104,7,108,7);
    line(104,9,108,9);
    ::Rectangle(hdc, 114, 2, 124, 13);
    ::Rectangle(hdc, 117, 0, 121, 4);
    ::Rectangle(hdc, 119, 5, 127, 15);
    line(121,8,125,8);
    line(121,10,125,10);
    line(130,2,142,14);
    line(130,13,142,1);
    ::SelectObject(hdc, original);
    images.SetImageSize(SIZE{16, 15});
    return images.AddImage(static_cast<HBITMAP>(strip.GetSafeHandle())) >= 0;
}
} // namespace

OPENMFC_BEGIN_MESSAGE_MAP(CMFCImageEditorDialog, CDialogEx)
    ON_WM_DESTROY()
    ON_WM_PAINT()
    ON_MESSAGE(WM_DRAWITEM, &CMFCImageEditorDialog::OnDrawArea)
    ON_MESSAGE(0x036a, &CMFCImageEditorDialog::OnKickIdle)
    ON_COMMAND(Colors, &CMFCImageEditorDialog::OnColors)
    ON_COMMAND(Pen, &CMFCImageEditorDialog::OnToolPen)
    ON_COMMAND(Fill, &CMFCImageEditorDialog::OnToolFill)
    ON_COMMAND(Pick, &CMFCImageEditorDialog::OnToolPick)
    ON_COMMAND(Line, &CMFCImageEditorDialog::OnToolLine)
    ON_COMMAND(Rect, &CMFCImageEditorDialog::OnToolRect)
    ON_COMMAND(EllipseTool, &CMFCImageEditorDialog::OnToolEllipse)
    ON_COMMAND(Clear, &CMFCImageEditorDialog::OnToolClear)
    ON_COMMAND(Copy, &CMFCImageEditorDialog::OnToolCopy)
    ON_COMMAND(Paste, &CMFCImageEditorDialog::OnToolPaste)
    ON_UPDATE_COMMAND_UI(Pen, &CMFCImageEditorDialog::OnUpdateToolPen)
    ON_UPDATE_COMMAND_UI(Fill, &CMFCImageEditorDialog::OnUpdateToolFill)
    ON_UPDATE_COMMAND_UI(Pick, &CMFCImageEditorDialog::OnUpdateToolPick)
    ON_UPDATE_COMMAND_UI(Line, &CMFCImageEditorDialog::OnUpdateToolLine)
    ON_UPDATE_COMMAND_UI(Rect, &CMFCImageEditorDialog::OnUpdateToolRect)
    ON_UPDATE_COMMAND_UI(EllipseTool, &CMFCImageEditorDialog::OnUpdateToolEllipse)
    ON_UPDATE_COMMAND_UI(Paste, &CMFCImageEditorDialog::OnUpdateToolPaste)
END_MESSAGE_MAP()

BOOL CMFCImageEditorPaletteBar::CreatePalette(CWnd* parent, const CRect& bounds) {
    if (!CMFCToolBar::CreateEx(parent, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP,
                               CRect(0, 0, 0, 0), AFX_IDW_TOOLBAR)) return FALSE;
    m_bLocked = TRUE;
    m_bLargeIconsAreEnbaled = FALSE;
    auto module = AfxGetResourceHandle();
    UINT hot = ::FindResourceW(module, MAKEINTRESOURCEW(PaletteToolbar32), RT_BITMAP) ? PaletteToolbar32 : 0;
    if (!::FindResourceW(module, MAKEINTRESOURCEW(PaletteToolbar), MAKEINTRESOURCEW(241)) ||
        !CMFCToolBar::LoadToolBar(PaletteToolbar, 0, 0, TRUE, 0, 0, hot)) {
        m_sizeImageLocked = m_sizeCurImageLocked = CSize(16, 15);
        m_sizeButtonLocked = m_sizeCurButtonLocked = CSize(22, 21);
        if (!CreatePaletteImages(m_ImagesLocked) || !CMFCToolBar::SetButtons(tools, _countof(tools), TRUE))
            return FALSE;
    }
    ::SetWindowPos(m_hWnd, HWND_TOP, bounds.left, bounds.top, bounds.Width(), bounds.Height(), SWP_NOACTIVATE);
    ::SendMessageW(m_hWnd, TB_SETBUTTONSIZE, 0, MAKELPARAM(m_sizeButtonLocked.cx, m_sizeButtonLocked.cy));
    int column = 0, row = 0;
    for (int i = 0; i < GetCount(); ++i) {
        auto* button = GetButton(i);
        const bool separator = (button->m_nStyle & TBSTYLE_SEP) != 0;
        const int x = 1 + column * m_sizeButtonLocked.cx;
        const int y = row * (m_sizeButtonLocked.cy + 5);
        button->m_rect = CRect(x, y, x + (separator ? 8 : m_sizeButtonLocked.cx), y + m_sizeButtonLocked.cy);
        button->m_bWrap = separator || (column == 2 && i + 1 < GetCount() &&
            !(GetButton(i + 1)->m_nStyle & TBSTYLE_SEP));
        TBBUTTONINFOW info{sizeof(info), TBIF_STATE | TBIF_BYINDEX};
        info.fsState = TBSTATE_ENABLED | (button->m_bWrap ? TBSTATE_WRAP : 0);
        ::SendMessageW(m_hWnd, TB_SETBUTTONINFOW, i, reinterpret_cast<LPARAM>(&info));
        if (button->m_bWrap) {
            column = 0;
            ++row;
        } else ++column;
    }
    return TRUE;
}

void CMFCImageEditorPaletteBar::UpdateTools(CMFCImagePaintArea::IMAGE_EDIT_MODE mode) {
    const UINT selected = modeCommands[mode];
    for (int i = 0; i < GetCount(); ++i) {
        auto* button = GetButton(i);
        if (!button || !button->m_nID) continue;
        const UINT old = button->m_nStyle;
        if (button->m_nID == Paste) {
            const bool available = ::IsClipboardFormatAvailable(CF_BITMAP) != FALSE;
            if (available) button->m_nStyle &= ~(UINT(TBSTATE_ENABLED) << 16);
            else button->m_nStyle |= UINT(TBSTATE_ENABLED) << 16;
            if (old != button->m_nStyle) ::SendMessageW(m_hWnd, TB_ENABLEBUTTON, Paste, available);
        } else {
            const bool checked = button->m_nID == selected;
            if (checked) button->m_nStyle |= UINT(TBSTATE_CHECKED) << 16;
            else button->m_nStyle &= ~(UINT(TBSTATE_CHECKED) << 16);
            if (old != button->m_nStyle) ::SendMessageW(m_hWnd, TB_CHECKBUTTON, button->m_nID, checked);
        }
        if (old != button->m_nStyle) ::InvalidateRect(m_hWnd, button->m_rect, FALSE);
    }
}

CMFCImageEditorDialog::CMFCImageEditorDialog(CBitmap* bitmap, CWnd* parent, int bits)
    : CDialogEx(EditorDialog, parent), m_wndLargeDrawArea(this), m_pBitmap(bitmap), m_nBitsPixel(bits) {
    BITMAP data{};
    if (!bitmap || !::GetObjectW(bitmap->GetSafeHandle(), sizeof(data), &data))
        AfxThrowInvalidArgException();
    m_sizeImage = CSize(data.bmWidth, data.bmHeight);
    if (bits == -1) m_nBitsPixel = data.bmBitsPixel;
    EditorTemplate().Fallback(*this);
}

CMFCImageEditorDialog::~CMFCImageEditorDialog() {
    if (m_hWnd) DestroyWindow();
    openmfc::detail::DestroyMembers(this);
}

void CMFCImageEditorDialog::DoDataExchange(CDataExchange* exchange) {
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, Colors, &m_wndColorPickerLocation);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, Palette, &m_wndPaletteBarLocation);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, Preview, &m_wndPreview);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(exchange, DrawArea, &m_wndLargeDrawArea);
}

BOOL CMFCImageEditorDialog::OnInitDialog() {
    CDialog::OnInitDialog();
    if (auto* main = AfxGetMainWnd(); main && main->GetSafeHwnd() &&
        (::GetWindowLongPtrW(main->GetSafeHwnd(), GWL_EXSTYLE) & WS_EX_LAYOUTRTL))
        ::SetWindowLongPtrW(m_hWnd, GWL_EXSTYLE, ::GetWindowLongPtrW(m_hWnd, GWL_EXSTYLE) | WS_EX_LAYOUTRTL);
    m_wndLargeDrawArea.SetBitmap(m_pBitmap);
    CRect palette = ChildBounds(*this, m_wndPaletteBarLocation);
    palette.DeflateRect(5, 5);
    CRect colors = ChildBounds(*this, m_wndColorPickerLocation);
    colors.DeflateRect(5, 5);
    if (m_nBitsPixel <= 8) {
        m_wndColorBar.m_colors.SetSize(_countof(basicColors));
        for (int i = 0; i < _countof(basicColors); ++i) m_wndColorBar.m_colors[i] = basicColors[i];
    } else {
        m_wndColorBar.EnableOtherButton(L"More Colors...", FALSE, TRUE);
    }
    if (!m_wndPaletteBar.CreatePalette(this, palette) ||
        !m_wndColorBar.CreateControl(this, colors, Colors, 4, nullptr)) {
        EndDialog(IDCANCEL);
        return FALSE;
    }
    m_wndColorBar.SetColor(RGB(0, 0, 0));
    const auto center = ChildBounds(*this, m_wndPreview).CenterPoint();
    ::ShowWindow(m_wndPreview.GetSafeHwnd(), SW_HIDE);
    m_rectPreviewImage = CRect(center.x - m_sizeImage.cx / 2, center.y - m_sizeImage.cy / 2, 0, 0);
    m_rectPreviewImage.right = m_rectPreviewImage.left + m_sizeImage.cx;
    m_rectPreviewImage.bottom = m_rectPreviewImage.top + m_sizeImage.cy;
    m_rectPreviewFrame = m_wndLargeDrawArea.m_rectParentPreviewArea = m_rectPreviewImage;
    m_rectPreviewFrame.InflateRect(4, 4);
    return TRUE;
}

void CMFCImageEditorDialog::OnDestroy() {
    impl__OnDestroy_CDialogEx__IEAAXXZ(this);
}

LRESULT CMFCImageEditorDialog::OnDrawArea(WPARAM id, LPARAM draw) {
    if (id != DrawArea || !draw) return FALSE;
    m_wndLargeDrawArea.DrawItem(reinterpret_cast<DRAWITEMSTRUCT*>(draw));
    return TRUE;
}

void CMFCImageEditorDialog::OnPaint() {
    CPaintDC dc(this);
    HDC hdc = dc.GetSafeHdc();
    ::FillRect(hdc, m_rectPreviewFrame, ::GetSysColorBrush(COLOR_BTNFACE));
    CDC source;
    if (source.Attach(::CreateCompatibleDC(hdc))) {
        HGDIOBJ old = ::SelectObject(source.GetSafeHdc(), m_pBitmap->GetSafeHandle());
        ::BitBlt(hdc, m_rectPreviewImage.left, m_rectPreviewImage.top, m_sizeImage.cx, m_sizeImage.cy,
                 source.GetSafeHdc(), 0, 0, SRCCOPY);
        ::SelectObject(source.GetSafeHdc(), old);
    }
    CRect frame = m_rectPreviewFrame;
    ::DrawEdge(hdc, frame, BDR_RAISEDINNER, BF_RECT);
}

void CMFCImageEditorDialog::OnColors() {
    COLORREF color = m_wndColorBar.m_ColorSelected;
    if (color == RGB(192, 192, 192)) color = ::GetSysColor(COLOR_BTNFACE);
    m_wndLargeDrawArea.SetColor(color);
}

BOOL CMFCImageEditorDialog::OnPickColor(COLORREF color) {
    m_wndColorBar.SetColor(color);
    m_wndLargeDrawArea.SetColor(color);
    SetMode(CMFCImagePaintArea::IMAGE_EDIT_MODE_PEN);
    return TRUE;
}

void CMFCImageEditorDialog::InvalidateImage() {
    ::InvalidateRect(m_hWnd, m_rectPreviewImage, TRUE);
    ::InvalidateRect(m_wndLargeDrawArea.GetSafeHwnd(), nullptr, TRUE);
}

void CMFCImageEditorDialog::OnToolClear() {
    CDC dc;
    if (!dc.Attach(::CreateCompatibleDC(nullptr))) return;
    auto old = ::SelectObject(dc.GetSafeHdc(), m_pBitmap->GetSafeHandle());
    RECT area{0, 0, m_sizeImage.cx, m_sizeImage.cy};
    ::FillRect(dc.GetSafeHdc(), &area, ::GetSysColorBrush(COLOR_BTNFACE));
    ::SelectObject(dc.GetSafeHdc(), old);
    InvalidateImage();
}

void CMFCImageEditorDialog::OnToolCopy() {
    HBITMAP image = static_cast<HBITMAP>(::CopyImage(m_pBitmap->GetSafeHandle(), IMAGE_BITMAP, 0, 0, 0));
    if (image && ::OpenClipboard(m_hWnd)) {
        if (::EmptyClipboard() && ::SetClipboardData(CF_BITMAP, image)) image = nullptr;
        ::CloseClipboard();
        if (!image) return;
    }
    if (image) ::DeleteObject(image);
    impl__AfxMessageBox__YAHIII_Z(16010, 0, UINT(-1));
}

void CMFCImageEditorDialog::OnToolPaste() {
    CBitmap copy;
    if (::OpenClipboard(m_hWnd)) {
        if (HANDLE value = ::GetClipboardData(CF_BITMAP))
            copy.Attach(::CopyImage(value, IMAGE_BITMAP, 0, 0, 0));
        ::CloseClipboard();
    }
    BITMAP bitmap{};
    CDC source, dest;
    if (!::GetObjectW(copy.GetSafeHandle(), sizeof(bitmap), &bitmap) ||
        !source.Attach(::CreateCompatibleDC(nullptr)) || !dest.Attach(::CreateCompatibleDC(nullptr))) {
        impl__AfxMessageBox__YAHIII_Z(16004, 0, UINT(-1));
        return;
    }
    const auto oldSrc = ::SelectObject(source.GetSafeHdc(), copy.GetSafeHandle());
    const auto oldDst = ::SelectObject(dest.GetSafeHdc(), m_pBitmap->GetSafeHandle());
    if (oldSrc && oldDst) {
        RECT area{0, 0, m_sizeImage.cx, m_sizeImage.cy};
        ::FillRect(dest.GetSafeHdc(), &area, ::GetSysColorBrush(COLOR_BTNFACE));
        const int x = (std::max)(0L, (m_sizeImage.cx - bitmap.bmWidth) / 2);
        const int y = (std::max)(0L, (m_sizeImage.cy - bitmap.bmHeight) / 2);
        impl__TransparentBlt_CMFCToolBarImages__KAXPEAUHDC____HHHHPEAVCDC__HHKHH_Z(
            dest.GetSafeHdc(), x, y, (std::min<LONG>)(bitmap.bmWidth, m_sizeImage.cx),
            (std::min<LONG>)(bitmap.bmHeight, m_sizeImage.cy), &source, 0, 0, RGB(192,192,192), -1, -1);
        InvalidateImage();
    } else impl__AfxMessageBox__YAHIII_Z(16004, 0, UINT(-1));
    ::SelectObject(source.GetSafeHdc(), oldSrc);
    ::SelectObject(dest.GetSafeHdc(), oldDst);
}

LRESULT CMFCImageEditorDialog::OnKickIdle(WPARAM, LPARAM) {
    m_wndPaletteBar.UpdateTools(m_wndLargeDrawArea.m_Mode);
    return 0;
}

void CMFCImageEditorDialog::SetMode(CMFCImagePaintArea::IMAGE_EDIT_MODE mode) {
    m_wndLargeDrawArea.m_Mode = mode;
    if (m_wndPaletteBar.GetSafeHwnd()) m_wndPaletteBar.UpdateTools(mode);
}

void CMFCImageEditorDialog::OnUpdateToolPaste(CCmdUI* ui) {
    if (ui) ui->Enable(::IsClipboardFormatAvailable(CF_BITMAP));
}

void CMFCImageEditorDialog::OnToolPen() { SetMode(CMFCImagePaintArea::IMAGE_EDIT_MODE_PEN); }
void CMFCImageEditorDialog::OnUpdateToolPen(CCmdUI* ui) {
    if (ui) ui->SetCheck(m_wndLargeDrawArea.m_Mode == CMFCImagePaintArea::IMAGE_EDIT_MODE_PEN);
}

void CMFCImageEditorDialog::OnToolFill() { SetMode(CMFCImagePaintArea::IMAGE_EDIT_MODE_FILL); }
void CMFCImageEditorDialog::OnUpdateToolFill(CCmdUI* ui) {
    if (ui) ui->SetCheck(m_wndLargeDrawArea.m_Mode == CMFCImagePaintArea::IMAGE_EDIT_MODE_FILL);
}

void CMFCImageEditorDialog::OnToolPick() { SetMode(CMFCImagePaintArea::IMAGE_EDIT_MODE_COLOR); }
void CMFCImageEditorDialog::OnUpdateToolPick(CCmdUI* ui) {
    if (ui) ui->SetCheck(m_wndLargeDrawArea.m_Mode == CMFCImagePaintArea::IMAGE_EDIT_MODE_COLOR);
}

void CMFCImageEditorDialog::OnToolLine() { SetMode(CMFCImagePaintArea::IMAGE_EDIT_MODE_LINE); }
void CMFCImageEditorDialog::OnUpdateToolLine(CCmdUI* ui) {
    if (ui) ui->SetCheck(m_wndLargeDrawArea.m_Mode == CMFCImagePaintArea::IMAGE_EDIT_MODE_LINE);
}

void CMFCImageEditorDialog::OnToolRect() { SetMode(CMFCImagePaintArea::IMAGE_EDIT_MODE_RECT); }
void CMFCImageEditorDialog::OnUpdateToolRect(CCmdUI* ui) {
    if (ui) ui->SetCheck(m_wndLargeDrawArea.m_Mode == CMFCImagePaintArea::IMAGE_EDIT_MODE_RECT);
}

void CMFCImageEditorDialog::OnToolEllipse() { SetMode(CMFCImagePaintArea::IMAGE_EDIT_MODE_ELLIPSE); }
void CMFCImageEditorDialog::OnUpdateToolEllipse(CCmdUI* ui) {
    if (ui) ui->SetCheck(m_wndLargeDrawArea.m_Mode == CMFCImagePaintArea::IMAGE_EDIT_MODE_ELLIPSE);
}

// SDK export adapters
// Symbol: ??0CMFCImageEditorDialog@@QEAA@PEAVCBitmap@@PEAVCWnd@@H@Z
extern "C" CMFCImageEditorDialog* MS_ABI impl___0CMFCImageEditorDialog__QEAA_PEAVCBitmap__PEAVCWnd__H_Z(
    CMFCImageEditorDialog* self, CBitmap* bitmap, CWnd* parent, int bits) {
    return new (self) CMFCImageEditorDialog(bitmap, parent, bits);
}
// Symbol: ?DoDataExchange@CMFCImageEditorDialog@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCImageEditorDialog__MEAAXPEAVCDataExchange___Z(
    CMFCImageEditorDialog* self, CDataExchange* exchange) {
    self->CMFCImageEditorDialog::DoDataExchange(exchange);
}
// Symbol: ?OnInitDialog@CMFCImageEditorDialog@@MEAAHXZ
extern "C" BOOL MS_ABI impl__OnInitDialog_CMFCImageEditorDialog__MEAAHXZ(CMFCImageEditorDialog* self) {
    return self->CMFCImageEditorDialog::OnInitDialog();
}
// Symbol: ?OnPaint@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnPaint();
}
// Symbol: ?OnKickIdle@CMFCImageEditorDialog@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnKickIdle_CMFCImageEditorDialog__IEAA_J_K_J_Z(
    CMFCImageEditorDialog* self, WPARAM wp, LPARAM lp) {
    return self->CMFCImageEditorDialog::OnKickIdle(wp, lp);
}
// Symbol: ?OnPickColor@CMFCImageEditorDialog@@IEAAHK@Z
extern "C" BOOL MS_ABI impl__OnPickColor_CMFCImageEditorDialog__IEAAHK_Z(
    CMFCImageEditorDialog* self, COLORREF color) {
    return self->CMFCImageEditorDialog::OnPickColor(color);
}
// Symbol: ?OnColors@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnColors_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnColors();
}
// Symbol: ?OnToolPen@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolPen_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnToolPen();
}
// Symbol: ?OnUpdateToolPen@CMFCImageEditorDialog@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateToolPen_CMFCImageEditorDialog__IEAAXPEAVCCmdUI___Z(
    CMFCImageEditorDialog* self, CCmdUI* ui) {
    self->CMFCImageEditorDialog::OnUpdateToolPen(ui);
}
// Symbol: ?OnToolFill@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolFill_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnToolFill();
}
// Symbol: ?OnUpdateToolFill@CMFCImageEditorDialog@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateToolFill_CMFCImageEditorDialog__IEAAXPEAVCCmdUI___Z(
    CMFCImageEditorDialog* self, CCmdUI* ui) {
    self->CMFCImageEditorDialog::OnUpdateToolFill(ui);
}
// Symbol: ?OnToolPick@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolPick_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnToolPick();
}
// Symbol: ?OnUpdateToolPick@CMFCImageEditorDialog@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateToolPick_CMFCImageEditorDialog__IEAAXPEAVCCmdUI___Z(
    CMFCImageEditorDialog* self, CCmdUI* ui) {
    self->CMFCImageEditorDialog::OnUpdateToolPick(ui);
}
// Symbol: ?OnToolLine@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolLine_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnToolLine();
}
// Symbol: ?OnUpdateToolLine@CMFCImageEditorDialog@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateToolLine_CMFCImageEditorDialog__IEAAXPEAVCCmdUI___Z(
    CMFCImageEditorDialog* self, CCmdUI* ui) {
    self->CMFCImageEditorDialog::OnUpdateToolLine(ui);
}
// Symbol: ?OnToolRect@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolRect_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnToolRect();
}
// Symbol: ?OnUpdateToolRect@CMFCImageEditorDialog@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateToolRect_CMFCImageEditorDialog__IEAAXPEAVCCmdUI___Z(
    CMFCImageEditorDialog* self, CCmdUI* ui) {
    self->CMFCImageEditorDialog::OnUpdateToolRect(ui);
}
// Symbol: ?OnToolEllipse@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolEllipse_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnToolEllipse();
}
// Symbol: ?OnUpdateToolEllipse@CMFCImageEditorDialog@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateToolEllipse_CMFCImageEditorDialog__IEAAXPEAVCCmdUI___Z(
    CMFCImageEditorDialog* self, CCmdUI* ui) {
    self->CMFCImageEditorDialog::OnUpdateToolEllipse(ui);
}
// Symbol: ?OnToolCopy@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolCopy_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnToolCopy();
}
// Symbol: ?OnToolPaste@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolPaste_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnToolPaste();
}
// Symbol: ?OnUpdateToolPaste@CMFCImageEditorDialog@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateToolPaste_CMFCImageEditorDialog__IEAAXPEAVCCmdUI___Z(
    CMFCImageEditorDialog* self, CCmdUI* ui) {
    self->CMFCImageEditorDialog::OnUpdateToolPaste(ui);
}
// Symbol: ?OnToolClear@CMFCImageEditorDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnToolClear_CMFCImageEditorDialog__IEAAXXZ(CMFCImageEditorDialog* self) {
    self->CMFCImageEditorDialog::OnToolClear();
}
