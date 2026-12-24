// CMenuImages: the pictures of menus, arrows and caption buttons.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <cstdio>

static int checks, failures;
#define CHECK(condition) (++checks, (condition) ? (void)0 : (void)(++failures, printf("line %d: %s\n", __LINE__, #condition)))

static CWinApp application;

// A white square with 32 bits per pixel.
class Canvas {
public:
    static const int kSize = 100;
    Canvas() {
        BITMAPINFO info = {};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = kSize;
        info.bmiHeader.biHeight = -kSize;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        bitmap_.Attach(::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, reinterpret_cast<void**>(&pixels_), nullptr, 0));
        dc.CreateCompatibleDC(nullptr);
        old_ = dc.SelectObject(&bitmap_);
        Clear();
    }
    ~Canvas() { dc.SelectObject(old_); }
    void Clear() {
        ::GdiFlush();
        for (int i = 0; i < kSize * kSize; ++i) pixels_[i] = kBackground;
    }
    // The bounds of everything that was drawn.
    CRect Drawn() const {
        ::GdiFlush();
        CRect bounds(kSize, kSize, 0, 0);
        for (int y = 0; y < kSize; ++y) {
            for (int x = 0; x < kSize; ++x) {
                if ((pixels_[y * kSize + x] & 0xffffff) == kBackground) continue;
                if (x < bounds.left) bounds.left = x;
                if (y < bounds.top) bounds.top = y;
                if (x >= bounds.right) bounds.right = x + 1;
                if (y >= bounds.bottom) bounds.bottom = y + 1;
            }
        }
        return bounds.left < bounds.right ? bounds : CRect(0, 0, 0, 0);
    }
    bool IsOnly(COLORREF color) const {
        ::GdiFlush();
        const DWORD wanted = RGB(GetBValue(color), GetGValue(color), GetRValue(color));
        bool any = false;
        for (int i = 0; i < kSize * kSize; ++i) {
            const DWORD pixel = pixels_[i] & 0xffffff;
            if (pixel == kBackground) continue;
            if (pixel != wanted) return false;
            any = true;
        }
        return any;
    }

    CDC dc;

private:
    static const DWORD kBackground = 0x00ff00;
    DWORD* pixels_ = nullptr;
    CBitmap bitmap_;
    CBitmap* old_;
};

struct GlobalData : AFX_GLOBAL_DATA {
    using AFX_GLOBAL_DATA::m_dblRibbonImageScale;
};

struct Images : CMenuImages {
    using CMenuImages::CreateCopy;
    using CMenuImages::Initialize;
    using CMenuImages::m_ImagesBlack;
};

static const int kCount = CMenuImages::IdLaunchArrow + 1;
static const CMenuImages::IMAGE_STATE kStates[] = {CMenuImages::ImageBlack, CMenuImages::ImageGray, CMenuImages::ImageLtGray,
                                                   CMenuImages::ImageWhite, CMenuImages::ImageDkGray, CMenuImages::ImageBlack2};

static CRect DrawAt(Canvas& canvas, int id, CPoint point, CMenuImages::IMAGE_STATE state = CMenuImages::ImageBlack,
                    CSize size = CSize(0, 0)) {
    canvas.Clear();
    CMenuImages::Draw(&canvas.dc, static_cast<CMenuImages::IMAGES_IDS>(id), point, state, size);
    return canvas.Drawn();
}

static CRect DrawIn(Canvas& canvas, int id, CRect rect, CSize size = CSize(0, 0)) {
    canvas.Clear();
    CMenuImages::Draw(&canvas.dc, static_cast<CMenuImages::IMAGES_IDS>(id), rect, CMenuImages::ImageBlack, size);
    return canvas.Drawn();
}

static bool Inside(const CRect& inner, const CRect& outer) {
    return !inner.IsRectEmpty() && inner.left >= outer.left && inner.top >= outer.top && inner.right <= outer.right && inner.bottom <= outer.bottom;
}

static void TestPictures(Canvas& canvas) {
    CHECK(Images::Initialize());
    CHECK(CMenuImages::Size() == CSize(9, 9));
    CHECK(Images::m_ImagesBlack.GetCount() == kCount);
    for (int id = 0; id < kCount; ++id) {
        const CRect drawn = DrawAt(canvas, id, CPoint(20, 30));
        if (!Inside(drawn, CRect(20, 30, 29, 39))) printf("picture %d: %d %d %d %d\n", id, drawn.left, drawn.top, drawn.right, drawn.bottom);
        CHECK(Inside(drawn, CRect(20, 30, 29, 39)));
        CHECK(canvas.IsOnly(RGB(0, 0, 0)));
    }
    CHECK(DrawAt(canvas, -1, CPoint(20, 30)).IsRectEmpty());
    CHECK(DrawAt(canvas, kCount, CPoint(20, 30)).IsRectEmpty());
    // The frame of a window fills the picture.
    CHECK(DrawAt(canvas, CMenuImages::IdMaximize, CPoint(20, 30)) == CRect(20, 30, 29, 39));
}

static void TestColors(Canvas& canvas) {
    const COLORREF colors[] = {RGB(0, 0, 0), RGB(128, 128, 128), RGB(192, 192, 192), RGB(255, 255, 255), RGB(72, 72, 72), RGB(0, 0, 0)};
    for (int i = 0; i < 6; ++i) {
        DrawAt(canvas, CMenuImages::IdMaximize, CPoint(20, 30), kStates[i]);
        CHECK(canvas.IsOnly(colors[i]));
    }

    CMenuImages::SetColor(CMenuImages::ImageGray, RGB(10, 20, 30));
    DrawAt(canvas, CMenuImages::IdClose, CPoint(20, 30), CMenuImages::ImageGray);
    CHECK(canvas.IsOnly(RGB(10, 20, 30)));
    CMenuImages::SetColor(CMenuImages::ImageGray, RGB(40, 50, 60));
    DrawAt(canvas, CMenuImages::IdClose, CPoint(20, 30), CMenuImages::ImageGray);
    CHECK(canvas.IsOnly(RGB(40, 50, 60)));
    DrawAt(canvas, CMenuImages::IdClose, CPoint(20, 30), CMenuImages::ImageLtGray);
    CHECK(canvas.IsOnly(RGB(192, 192, 192)));
    // Without a color the pictures are black, also those of this list.
    CMenuImages::SetColor(CMenuImages::ImageGray, static_cast<COLORREF>(-1));
    DrawAt(canvas, CMenuImages::IdClose, CPoint(20, 30), CMenuImages::ImageGray);
    CHECK(canvas.IsOnly(RGB(0, 0, 0)));

    CMenuImages::CleanUp();
    CHECK(!Images::m_ImagesBlack.IsValid());
    DrawAt(canvas, CMenuImages::IdClose, CPoint(20, 30), CMenuImages::ImageGray);
    CHECK(canvas.IsOnly(RGB(128, 128, 128)));

    CMFCToolBarImages copy;
    Images::CreateCopy(copy, RGB(7, 8, 9));
    CHECK(copy.GetCount() == kCount && CSize(copy.GetImageSize()) == CSize(9, 9));
    canvas.Clear();
    CAfxDrawState state;
    CHECK(copy.PrepareDrawImage(state));
    CHECK(copy.Draw(&canvas.dc, 50, 60, CMenuImages::IdMaximize));
    copy.EndDrawImage(state);
    CHECK(canvas.Drawn() == CRect(50, 60, 59, 69) && canvas.IsOnly(RGB(7, 8, 9)));
}

static void TestPositions(Canvas& canvas) {
    const int frame = CMenuImages::IdMaximize;
    // A picture is centered; half a pixel counts as a whole one, away from the middle.
    CHECK(DrawIn(canvas, frame, CRect(20, 20, 29, 29)) == CRect(20, 20, 29, 29));
    CHECK(DrawIn(canvas, frame, CRect(20, 20, 40, 41)) == CRect(26, 26, 35, 35));
    CHECK(DrawIn(canvas, frame, CRect(20, 20, 31, 32)) == CRect(21, 22, 30, 31));
    CHECK(DrawIn(canvas, frame, CRect(20, 20, 26, 28)) == CRect(18, 19, 27, 28));
    // Stretched pictures.
    CHECK(DrawAt(canvas, frame, CPoint(20, 30), CMenuImages::ImageBlack, CSize(18, 27)) == CRect(20, 30, 38, 57));
    CHECK(DrawIn(canvas, frame, CRect(20, 20, 60, 51), CSize(18, 18)) == CRect(31, 27, 49, 45));
    // A size needs both of its parts to stretch the picture, but either moves it.
    CHECK(DrawAt(canvas, frame, CPoint(20, 30), CMenuImages::ImageBlack, CSize(18, 0)) == CRect(20, 30, 29, 39));
    CHECK(DrawIn(canvas, frame, CRect(20, 20, 60, 51), CSize(18, 0)) == CRect(31, 36, 40, 45));
}

static void TestLargePictures(Canvas& canvas, GlobalData& global) {
    const double scale = global.m_dblRibbonImageScale;
    const BOOL enabled = global.IsRibbonImageScaleEnabled();
    global.EnableRibbonImageScale(TRUE);
    global.m_dblRibbonImageScale = 2;
    CMenuImages::CleanUp();
    CHECK(CMenuImages::Size() == CSize(18, 18));
    CHECK(Images::m_ImagesBlack.GetBitsPerPixel() == 32 && Images::m_ImagesBlack.GetCount() == kCount);
    for (int id = 0; id < kCount; ++id) CHECK(Inside(DrawAt(canvas, id, CPoint(20, 30)), CRect(20, 30, 38, 48)));
    CHECK(DrawIn(canvas, CMenuImages::IdMaximize, CRect(20, 20, 50, 50)) == CRect(26, 26, 44, 44));

    // Only pictures with all colors are enlarged.
    global.m_bUseBuiltIn32BitIcons = FALSE;
    CMenuImages::CleanUp();
    CHECK(CMenuImages::Size() == CSize(9, 9) && Images::m_ImagesBlack.GetBitsPerPixel() == 4);
    DrawAt(canvas, CMenuImages::IdMaximize, CPoint(20, 30));
    CHECK(canvas.IsOnly(RGB(0, 0, 0)));

    global.m_bUseBuiltIn32BitIcons = TRUE;
    global.m_dblRibbonImageScale = scale;
    global.EnableRibbonImageScale(enabled);
    CMenuImages::CleanUp();
}

static void TestRightToLeft(Canvas& canvas) {
    const int ids[] = {CMenuImages::IdArrowLeft, CMenuImages::IdMoreButtons, CMenuImages::IdArrowBack, CMenuImages::IdCheck};
    const BOOL previous = CMFCToolBarImages::IsRTL();
    for (int id : ids) {
        CMFCToolBarImages::EnableRTL(FALSE);
        CMenuImages::CleanUp();
        const CRect normal = DrawAt(canvas, id, CPoint(20, 30));
        CMFCToolBarImages::EnableRTL(TRUE);
        CMenuImages::CleanUp();
        const CRect mirrored = DrawAt(canvas, id, CPoint(20, 30));
        CHECK(mirrored == CRect(49 - normal.right, normal.top, 49 - normal.left, normal.bottom));
        CMenuImages::SetColor(CMenuImages::ImageWhite, RGB(1, 1, 1));
        CHECK(DrawAt(canvas, id, CPoint(20, 30), CMenuImages::ImageWhite) == mirrored);
    }
    CMFCToolBarImages::EnableRTL(previous);
    CMenuImages::CleanUp();
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0)) return 1;
    GlobalData& global = static_cast<GlobalData&>(*GetGlobalData());
    global.m_bUseBuiltIn32BitIcons = TRUE;
    global.m_bIsBlackHighContrast = global.m_bIsWhiteHighContrast = FALSE;
    global.m_nBitsPerPixel = 32;
    const double scale = global.m_dblRibbonImageScale;
    global.m_dblRibbonImageScale = 1;
    CMenuImages::CleanUp();
    {
        Canvas canvas;
        TestPictures(canvas);
        TestColors(canvas);
        TestPositions(canvas);
        TestLargePictures(canvas, global);
        TestRightToLeft(canvas);
    }
    global.m_dblRibbonImageScale = scale;
    CMenuImages::CleanUp();
    if (failures) printf("menu images: %d of %d checks failed\n", failures, checks);
    else printf("Menu image tests passed\n");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
