// CPreviewViewEx: the print preview of frames with a ribbon or the toolbars of
// the feature pack.
#define OPENMFC_APPCORE_IMPL
#include "detail/PreviewViewEx.h"
#include <algorithm>

extern "C" {
CRuntimeClass* MS_ABI impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPrintPreviewToolBar__SAPEAUCRuntimeClass__XZ();
const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CPreviewViewEx__KAPEBUAFX_MSGMAP__XZ();
const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCPrintPreviewToolBar__KAPEBUAFX_MSGMAP__XZ();
HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(LPCWSTR, LPCWSTR);
void MS_ABI impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(CMFCToolBar*, SIZE button, SIZE image, int dontScale);
UINT MS_ABI impl__GetPaneStyle_CMFCStatusBar__QEBAIH_Z(const CMFCStatusBar*, int);
void MS_ABI impl__SetPrintPreviewMode_CMFCRibbonBar__IEAAXH_Z(CMFCRibbonBar*, int);
}

// Symbol: ?m_bScaleLargeImages@CPreviewViewEx@@1HA
extern "C" int MS_ABI impl__m_bScaleLargeImages_CPreviewViewEx__1HA = 1;

namespace {
// Identifiers of afxres.h and afxribbonres.h.
constexpr UINT closeCommand = 0xe300, pagesCommand = 0xe301, nextCommand = 0xe302, previousCommand = 0xe303,
               printCommand = 0xe304, zoomInCommand = 0xe305, zoomOutCommand = 0xe306;   // AFX_ID_PREVIEW_*
constexpr UINT statusBarID = 0xe801, ribbonID = 0xe806;   // AFX_IDW_STATUS_BAR, AFX_IDW_RIBBON_BAR
constexpr UINT toolBarResource = 16960;                   // IDR_AFXRES_PRINT_PREVIEW
constexpr UINT stretchPane = 0x08000000;                  // SBPS_STRETCH
constexpr DWORD toolBarStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_TOOLTIPS | CBRS_FLYBY;

// The commands in the order of the toolbar. Each has the picture of the same
// index; the picture for two pages follows them.
constexpr UINT commands[] = {printCommand, nextCommand, previousCommand, pagesCommand,
                             zoomInCommand, zoomOutCommand, closeCommand};
constexpr int commandCount = static_cast<int>(sizeof(commands) / sizeof(*commands));
constexpr int onePagePicture = 3, twoPagesPicture = commandCount, pictureCount = commandCount + 1;
constexpr SIZE pictureSize{16, 15}, buttonSize{22, 22};

template<class Window> Window* ChildOf(CWnd* parent, UINT id) {
    HWND child = parent ? ::GetDlgItem(parent->m_hWnd, static_cast<int>(id)) : nullptr;
    auto* window = child ? static_cast<CWnd*>(CWnd::FromHandlePermanent(child)) : nullptr;
    return window && window->IsKindOf(RUNTIME_CLASS(Window)) ? static_cast<Window*>(window) : nullptr;
}

// Draws the pictures of the toolbar side by side, so that they are sharp at
// every size. The coordinates are those of a 16x15 picture.
class PictureStrip {
public:
    explicit PictureStrip(SIZE size) : size_(size), dc_(::CreateCompatibleDC(nullptr)) {
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), size.cx * pictureCount, size.cy, 1, 32, BI_RGB};
        DWORD* pixels = nullptr;
        bitmap_ = ::CreateDIBSection(dc_, &info, DIB_RGB_COLORS, reinterpret_cast<void**>(&pixels), nullptr, 0);
        if (!bitmap_) return;
        oldBitmap_ = ::SelectObject(dc_, bitmap_);
        // GDI draws without the opacity, so unused pixels get a color of their own first.
        constexpr DWORD unused = 0xff00ff;
        DWORD* const end = pixels + static_cast<size_t>(size.cx) * pictureCount * size.cy;
        std::fill(pixels, end, unused);
        pen_ = ::CreatePen(PS_SOLID, size.cy > pictureSize.cy ? size.cy / pictureSize.cy : 1, RGB(64, 64, 64));
        oldPen_ = ::SelectObject(dc_, pen_);
        DrawAll();
        ::GdiFlush();
        for (DWORD* pixel = pixels; pixel != end; ++pixel)
            *pixel = (*pixel & 0xffffff) == unused ? 0 : *pixel | 0xff000000;
        ::SelectObject(dc_, oldPen_);
        ::SelectObject(dc_, oldBitmap_);
    }
    ~PictureStrip() {
        if (pen_) ::DeleteObject(pen_);
        if (bitmap_) ::DeleteObject(bitmap_);
        ::DeleteDC(dc_);
    }
    PictureStrip(const PictureStrip&) = delete;
    PictureStrip& operator=(const PictureStrip&) = delete;
    HBITMAP Bitmap() const { return bitmap_; }

private:
    POINT Place(int x, int y) const {
        return {picture_ * size_.cx + ::MulDiv(x, size_.cx, pictureSize.cx), ::MulDiv(y, size_.cy, pictureSize.cy)};
    }
    void Box(int left, int top, int right, int bottom, COLORREF fill) {
        const POINT from = Place(left, top), to = Place(right, bottom);
        HBRUSH brush = ::CreateSolidBrush(fill);
        HGDIOBJ old = ::SelectObject(dc_, brush);
        ::Rectangle(dc_, from.x, from.y, to.x, to.y);
        ::SelectObject(dc_, old);
        ::DeleteObject(brush);
    }
    void Line(int x1, int y1, int x2, int y2) {
        const POINT from = Place(x1, y1), to = Place(x2, y2);
        ::MoveToEx(dc_, from.x, from.y, nullptr);
        ::LineTo(dc_, to.x, to.y);
    }
    void Sheet(int left, int right) {
        Box(left, 1, right, 14, RGB(255, 255, 255));
        for (int y = 4; y < 12; y += 2) Line(left + 2, y, right - 2, y);
    }
    void Arrow(int tip, int back) {
        const POINT points[] = {Place(tip, 7), Place(back, 3), Place(back, 11)};
        HBRUSH brush = ::CreateSolidBrush(RGB(0, 102, 204));
        HGDIOBJ old = ::SelectObject(dc_, brush);
        ::Polygon(dc_, points, 3);
        ::SelectObject(dc_, old);
        ::DeleteObject(brush);
    }
    void Magnifier(bool enlarge) {
        const POINT from = Place(1, 1), to = Place(11, 11);
        HGDIOBJ old = ::SelectObject(dc_, ::GetStockObject(WHITE_BRUSH));
        ::Ellipse(dc_, from.x, from.y, to.x, to.y);
        ::SelectObject(dc_, old);
        Line(9, 9, 14, 14);
        Line(10, 9, 15, 14);
        Line(3, 5, 9, 5);
        if (enlarge) Line(6, 3, 6, 9);
    }
    void DrawAll() {
        Box(4, 1, 12, 7, RGB(255, 255, 255));   // the printer: paper, case, output
        Box(1, 6, 15, 12, RGB(192, 192, 192));
        Box(4, 9, 12, 14, RGB(255, 255, 255));
        picture_ = 1;
        Sheet(1, 9);
        Arrow(15, 11);
        picture_ = 2;
        Sheet(7, 15);
        Arrow(1, 5);
        picture_ = onePagePicture;
        Sheet(4, 12);
        picture_ = 4;
        Magnifier(true);
        picture_ = 5;
        Magnifier(false);
        picture_ = 6;
        Line(4, 3, 12, 11);
        Line(11, 3, 3, 11);
        picture_ = twoPagesPicture;
        Sheet(0, 8);
        Sheet(8, 16);
    }

    SIZE size_;
    HDC dc_;
    HBITMAP bitmap_ = nullptr;
    HPEN pen_ = nullptr;
    HGDIOBJ oldBitmap_ = nullptr, oldPen_ = nullptr;
    int picture_ = 0;
};

// The toolbar has pictures of its own, unless the program brings the resource.
BOOL LoadCommands(CMFCToolBar& toolBar) {
    const LPCWSTR name = MAKEINTRESOURCEW(toolBarResource), type = MAKEINTRESOURCEW(241);   // RT_TOOLBAR
    HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, type);
    if (::FindResourceW(module, name, type)) return toolBar.LoadToolBar(toolBarResource, 0, 0, TRUE);

    toolBar.m_bLocked = TRUE;
    impl__SetLockedSizes_CMFCToolBar__QEAAXUtagSIZE__0H_Z(&toolBar, buttonSize, pictureSize,
                                                          !impl__m_bScaleLargeImages_CPreviewViewEx__1HA);
    const CSize size = toolBar.m_sizeCurImageLocked;
    const PictureStrip strip(size.cx > 0 && size.cy > 0 ? SIZE{size.cx, size.cy} : pictureSize);
    toolBar.m_ImagesLocked.SetImageSize(size);
    if (strip.Bitmap()) toolBar.m_ImagesLocked.AddImage(strip.Bitmap(), TRUE);
    for (int i = 0; i < commandCount; ++i) {
        if (toolBar.InsertButton(CMFCToolBarButton(commands[i], i), -1) < 0) return FALSE;
    }
    return TRUE;
}

int IndexOf(const CMFCToolBar& toolBar, UINT command) {
    for (int i = 0; i < toolBar.GetCount(); ++i)
        if (toolBar.GetButton(i)->m_nID == command) return i;
    return -1;
}
}

CRuntimeClass* CMFCPrintPreviewToolBar::GetRuntimeClass() const {
    return impl__GetThisClass_CMFCPrintPreviewToolBar__SAPEAUCRuntimeClass__XZ();
}
const AFX_MSGMAP* CMFCPrintPreviewToolBar::GetMessageMap() const {
    return impl__GetThisMessageMap_CMFCPrintPreviewToolBar__KAPEBUAFX_MSGMAP__XZ();
}
CRuntimeClass* CPreviewViewEx::GetRuntimeClass() const { return impl__GetThisClass_CPreviewViewEx__SAPEAUCRuntimeClass__XZ(); }
const AFX_MSGMAP* CPreviewViewEx::GetMessageMap() const { return impl__GetThisMessageMap_CPreviewViewEx__KAPEBUAFX_MSGMAP__XZ(); }

CPreviewViewEx::~CPreviewViewEx() {
    if (m_pWndRibbonBar) impl__SetPrintPreviewMode_CMFCRibbonBar__IEAAXH_Z(m_pWndRibbonBar, FALSE);
}

int CPreviewViewEx::OnCreate(CREATESTRUCTW* create) {
    if (CPreviewView::OnCreate(create) == -1) return -1;
    CWnd* frame = GetTopLevelFrame();
    m_pWndStatusBar = ChildOf<CMFCStatusBar>(frame, statusBarID);
    m_pWndRibbonBar = ChildOf<CMFCRibbonBar>(frame, ribbonID);
    if (m_pWndRibbonBar) {
        impl__SetPrintPreviewMode_CMFCRibbonBar__IEAAXH_Z(m_pWndRibbonBar, TRUE);
        if (m_pToolBar) {
            m_pToolBar->m_sizeDefault = CSize(0, 0);
            ::MoveWindow(m_pToolBar->m_hWnd, 0, 0, 0, 0, FALSE);
        }
        return 0;
    }
    return !m_pToolBar || CreateToolBar() ? 0 : -1;
}

BOOL CPreviewViewEx::CreateToolBar() {
    if (!m_wndToolBar.Create(m_pToolBar, toolBarStyle, AFX_IDW_TOOLBAR) || !LoadCommands(m_wndToolBar)) return FALSE;
    m_wndToolBar.m_hWndOwner = m_hWnd;
    m_iPagesBtnIndex = IndexOf(m_wndToolBar, pagesCommand);
    m_iOnePageImageIndex = onePagePicture;
    m_iTwoPageImageIndex = twoPagesPicture;

    CString text;
    if (const int print = IndexOf(m_wndToolBar, printCommand); print >= 0) {
        if (!text.LoadString(17092)) text = L"Print";   // IDS_AFXBARRES_PRINT
        m_wndToolBar.GetButton(print)->m_strText = L"&" + text;
        m_wndToolBar.GetButton(print)->m_bText = TRUE;
    }
    if (const int close = IndexOf(m_wndToolBar, closeCommand); close >= 0) {
        if (!text.LoadString(16105)) text = L"Close";   // IDS_AFXBARRES_CLOSE
        m_wndToolBar.GetButton(close)->m_strText = L"&" + text;
        m_wndToolBar.GetButton(close)->m_bText = TRUE;
        m_wndToolBar.GetButton(close)->m_bImage = FALSE;
    }
    SetToolbarSize();
    return TRUE;
}

// The toolbar is as wide as the dialog bar, which is as high as the toolbar.
void CPreviewViewEx::SetToolbarSize() {
    if (!m_wndToolBar.m_hWnd || !m_pToolBar || !m_pToolBar->m_hWnd) return;
    RECT bar{};
    ::GetClientRect(m_pToolBar->m_hWnd, &bar);
    const CSize size(bar.right, m_wndToolBar.CalcFixedLayout(FALSE, TRUE).cy);
    if (size.cx == m_recentToolbarSize.cx && size.cy == m_recentToolbarSize.cy) return;
    m_recentToolbarSize = size;
    m_pToolBar->m_sizeDefault.cy = size.cy;
    ::SetWindowPos(m_wndToolBar.m_hWnd, nullptr, 0, 0, size.cx, size.cy, SWP_NOZORDER | SWP_NOACTIVATE);
    m_wndToolBar.AdjustLocations();
}

void CPreviewViewEx::OnSize(UINT type, int cx, int cy) {
    CPreviewView::OnSize(type, cx, cy);
    SetToolbarSize();
}

void CPreviewViewEx::OnUpdatePreviewNumPage(CCmdUI* ui) {
    CPreviewView::OnUpdateNumPageChange(ui);
    if (!m_wndToolBar.m_hWnd || m_iPagesBtnIndex < 0) return;
    // The picture shows what the button does.
    CMFCToolBarButton* button = m_wndToolBar.GetButton(m_iPagesBtnIndex);
    const int picture = m_nZoomOutPages == 1 ? m_iTwoPageImageIndex : m_iOnePageImageIndex;
    if (!button || button->GetImage() == picture) return;
    button->SetImage(picture);
    ::InvalidateRect(m_wndToolBar.m_hWnd, nullptr, TRUE);
}

void CPreviewViewEx::OnDisplayPageNumber(UINT page, UINT displayed) {
    if (!m_pWndStatusBar) {
        CPreviewView::OnDisplayPageNumber(page, displayed);
        return;
    }
    // Only a pane that takes all of the free space has room for the text.
    const CString text = PageNumberText(page, displayed);
    if (!text.IsEmpty() && (impl__GetPaneStyle_CMFCStatusBar__QEBAIH_Z(m_pWndStatusBar, 0) & stretchPane)) m_pWndStatusBar->SetPaneText(0, text.GetString());
}

namespace {
CPreviewViewEx* View(void* object) { return static_cast<CPreviewViewEx*>(object); }
}

// Symbol: ??0CPreviewViewEx@@IEAA@XZ
extern "C" void* MS_ABI impl___0CPreviewViewEx__IEAA_XZ(void* pThis) { return ::new (pThis) CPreviewViewEx; }
// Symbol: ??1CPreviewViewEx@@MEAA@XZ
extern "C" void MS_ABI impl___1CPreviewViewEx__MEAA_XZ(void* pThis) { View(pThis)->CPreviewViewEx::~CPreviewViewEx(); }
// Symbol: ?CreateObject@CPreviewViewEx@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CPreviewViewEx__SAPEAVCObject__XZ() { return new CPreviewViewEx; }
// Symbol: ?OnCreate@CPreviewViewEx@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CPreviewViewEx__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* lpCreateStruct) {
    return View(pThis)->OnCreate(lpCreateStruct);
}
// Symbol: ?OnDisplayPageNumber@CPreviewViewEx@@MEAAXII@Z
extern "C" void MS_ABI impl__OnDisplayPageNumber_CPreviewViewEx__MEAAXII_Z(
    void* pThis, unsigned int nCurrent, unsigned int nLast) {
    View(pThis)->CPreviewViewEx::OnDisplayPageNumber(nCurrent, nLast);
}
// Symbol: ?OnEraseBkgnd@CPreviewViewEx@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CPreviewViewEx__IEAAHPEAVCDC___Z(void* pThis, CDC* pDC) {
    return View(pThis)->OnEraseBkgnd(pDC);
}
// Symbol: ?OnSize@CPreviewViewEx@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CPreviewViewEx__IEAAXIHH_Z(void* pThis, unsigned int nType, int cx, int cy) {
    View(pThis)->OnSize(nType, cx, cy);
}
// Symbol: ?OnUpdatePreviewNumPage@CPreviewViewEx@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdatePreviewNumPage_CPreviewViewEx__IEAAXPEAVCCmdUI___Z(void* pThis, CCmdUI* ui) {
    View(pThis)->OnUpdatePreviewNumPage(ui);
}
// Symbol: ?SetToolbarSize@CPreviewViewEx@@IEAAXXZ
extern "C" void MS_ABI impl__SetToolbarSize_CPreviewViewEx__IEAAXXZ(void* pThis) { View(pThis)->SetToolbarSize(); }
