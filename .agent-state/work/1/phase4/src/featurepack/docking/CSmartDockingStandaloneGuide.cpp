// CSmartDockingStandaloneGuide: a guide at an edge of the frame window. The
// guides of the central group (CSmartDockingGroupGuide) share its images.

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "featurepack/docking/SmartDocking.h"
#include "featurepack/docking/SmartDockingThemeSupport.h"

#include <new>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

extern "C" void* MS_ABI impl___0CSmartDockingStandaloneGuideWnd__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CSmartDockingStandaloneGuideWnd__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__Create_CSmartDockingStandaloneGuideWnd__QEAAHPEAUtagRECT__PEAUHBITMAP____PEAUHRGN____PEAVCWnd__HH_Z(
    void* pThis, RECT* bounds, HBITMAP face, HRGN shape, CWnd* owner, int isDefaultImage, int isVertical);
extern "C" int MS_ABI impl__Assign_CSmartDockingStandaloneGuideWnd__QEAAHPEAUHBITMAP____H_Z(void* pThis, HBITMAP face, int redraw);
extern "C" void MS_ABI impl__Highlight_CSmartDockingStandaloneGuideWnd__QEAAXH_Z(void* pThis, int highlighted);
extern "C" void MS_ABI impl__UpdateLayered_CSmartDockingStandaloneGuideWnd__QEAAXXZ(void* pThis);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t* name, const wchar_t* type);
extern "C" void MS_ABI impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(CMFCToolBarImages* pThis);
extern "C" HRGN MS_ABI impl__CreateRegionFromImage_CMFCToolBarImages__SAPEAUHRGN____PEAUHBITMAP____K_Z(
    HBITMAP bitmap, unsigned long transparent);
extern "C" void MS_ABI impl__InitImages_CSmartDockingStandaloneGuide__MEAAXAEAVCSmartDockingInfo___Z(void* pThis, void* params);

extern "C" int impl__m_nLeftOffsetX_CSmartDockingStandaloneGuide__1HB;
extern "C" int impl__m_nRightOffsetX_CSmartDockingStandaloneGuide__1HB;
extern "C" int impl__m_nTopOffsetY_CSmartDockingStandaloneGuide__1HB;
extern "C" int impl__m_nBottomOffsetY_CSmartDockingStandaloneGuide__1HB;

namespace openmfc::detail {
namespace {
constexpr int vs2008Theme = 2;   // AFX_SDT_VS2008

// The images are in the order left, right, top, bottom, middle.
int ImageIndex(int place) {
    if (place < LeftGuide || place > CentralMiddleGuide) return -1;
    return place < CentralLeftGuide ? place : place - CentralLeftGuide;
}

// OpenMFC does not ship bitmaps for the guides. This picture of a small window
// with its target side shaded has the size of the built-in ones.
HBITMAP DefaultGuidePicture(int index, bool modern, bool hot) {
    static constexpr SIZE sizes[2][3] = {{{31, 29}, {29, 31}, {25, 26}}, {{36, 35}, {35, 36}, {31, 30}}};
    const SIZE size = sizes[modern][index / 2];

    BITMAPINFO info{};
    info.bmiHeader = {sizeof(info.bmiHeader), size.cx, size.cy, 1, static_cast<WORD>(modern ? 32 : 24), BI_RGB};
    void* bits = nullptr;
    const HBITMAP bitmap = ::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) return nullptr;

    const HDC dc = ::CreateCompatibleDC(nullptr);
    const auto previous = ::SelectObject(dc, bitmap);
    const auto fill = [dc](const RECT& area, COLORREF color) {
        const HBRUSH brush = ::CreateSolidBrush(color);
        ::FillRect(dc, &area, brush);
        ::DeleteObject(brush);
    };
    const auto inside = [](RECT area, int border) {
        ::InflateRect(&area, -border, -border);
        return area;
    };
    const COLORREF line = hot ? RGB(190, 130, 40) : RGB(80, 90, 120);
    RECT area{0, 0, size.cx, size.cy};
    if (modern) {
        fill(area, hot ? RGB(200, 150, 70) : RGB(170, 170, 170));
        area = inside(area, 1);
    }
    fill(area, hot ? RGB(253, 244, 220) : RGB(232, 232, 232));
    area = inside(area, 5);
    fill(area, line);
    area = inside(area, 1);
    fill(area, RGB(255, 255, 255));

    RECT target = area;
    switch (index) {
    case LeftGuide: target.right = (area.left + area.right) / 2; break;
    case RightGuide: target.left = (area.left + area.right) / 2; break;
    case TopGuide: target.bottom = (area.top + area.bottom) / 2; break;
    case BottomGuide: target.top = (area.top + area.bottom) / 2; break;
    }
    fill(target, hot ? RGB(250, 205, 120) : RGB(170, 195, 235));
    RECT title = target;
    title.bottom = title.top + 2;
    fill(title, line);
    ::SelectObject(dc, previous);
    ::DeleteDC(dc);

    ::GdiFlush();
    if (modern) {   // GDI leaves the opacity at zero
        auto* pixels = static_cast<DWORD*>(bits);
        for (int i = 0; i < size.cx * size.cy; ++i) pixels[i] |= 0xff000000;
    }
    return bitmap;
}

void AddDefaultPicture(GuideImage& image, int index, bool modern, bool hot) {
    if (const HBITMAP picture = DefaultGuidePicture(index, modern, hot)) {
        image.AddSingle(picture);
        ::DeleteObject(picture);
    }
}

SmartDockingGuide& Guide(void* object) { return *static_cast<SmartDockingGuide*>(object); }
} // namespace

void GuideImage::Prepare(COLORREF transparent, bool alwaysLight) {
    Clear();
    m_sizeImage = CSize(16, 15);   // The size of the previous bitmap no longer counts.
    m_bMapTo3DColors = FALSE;
    m_bAlwaysLight = alwaysLight;
    SetTransparentColor(transparent);
}

void GuideImage::LoadSingle(UINT resource) {
    const auto* name = MAKEINTRESOURCEW(resource);
    if (LoadStr(name, impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(name, RT_BITMAP))) impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(this);
}

void GuideImage::AddSingle(HBITMAP bitmap) {
    if (AddImage(bitmap, TRUE) >= 0) impl__SetSingleImage_CMFCToolBarImages__QEAAXXZ(this);
}

CSize GuideImage::BitmapSize() const {
    BITMAP bitmap{};
    if (m_hbmImageWell) ::GetObjectW(m_hbmImageWell, sizeof(bitmap), &bitmap);
    return CSize(bitmap.bmWidth, bitmap.bmHeight);
}

void GuideImage::DrawAt(CDC& dc, CPoint position, BYTE alpha) {
    if (!IsEmpty()) DrawEx(&dc, CRect(position, GetImageSize()), 0, 0, 0, CRect(0, 0, 0, 0), alpha);
}

SmartDockingGuide::SmartDockingGuide() {
    impl___0CSmartDockingStandaloneGuideWnd__QEAA_XZ(&m_wndBmp);
}

SmartDockingGuide::~SmartDockingGuide() {
    if (m_wndBmp.m_hWnd) m_wndBmp.DestroyWindow();
    impl___1CSmartDockingStandaloneGuideWnd__UEAA_XZ(&m_wndBmp);
}

void SmartDockingGuide::Create(int place, CWnd* owner) {
    m_nSideNo = place;
    Virtual<11>(impl__InitImages_CSmartDockingStandaloneGuide__MEAAXAEAVCSmartDockingInfo___Z)(
        static_cast<void*>(this), static_cast<void*>(&SdParams()));
    const CSize size = m_Image.BitmapSize();
    m_cx = size.cx;
    m_cy = size.cy;
    SetRegionFromImage();

    if (m_wndBmp.m_hWnd) m_wndBmp.DestroyWindow();
    CMFCVisualManager::GetInstance();   // It chooses the color of the frame.
    RECT bounds{0, 0, m_cx, m_cy};
    // The transparent color gives a layered window its shape.
    impl__Create_CSmartDockingStandaloneGuideWnd__QEAAHPEAUtagRECT__PEAUHBITMAP____PEAUHRGN____PEAVCWnd__HH_Z(
        &m_wndBmp, &bounds, m_Image.GetImageWell(), nullptr, owner,
        m_bIsDefaultImage, place == TopGuide || place == BottomGuide);
    if (!m_wndBmp.m_hWnd) return;

    m_bLayered = TRUE;
    ::SetWindowLongPtrW(m_wndBmp.m_hWnd, GWL_EXSTYLE, ::GetWindowLongPtrW(m_wndBmp.m_hWnd, GWL_EXSTYLE) | WS_EX_LAYERED);
    if (SdParams().m_bIsAlphaMarkers || SdTheme() == vs2008Theme)
        impl__UpdateLayered_CSmartDockingStandaloneGuideWnd__QEAAXXZ(&m_wndBmp);
    else
        ::SetLayeredWindowAttributes(m_wndBmp.m_hWnd, SdParams().m_clrTransparent, 0, LWA_COLORKEY);
}

void SmartDockingGuide::Destroy() {
    if (m_wndBmp.m_hWnd) m_wndBmp.DestroyWindow();
}

void SmartDockingGuide::Show(BOOL show) {
    if (m_wndBmp.m_hWnd) m_wndBmp.ShowWindow(show ? SW_SHOWNOACTIVATE : SW_HIDE);
}

void SmartDockingGuide::AdjustPos(const RECT& host) {
    if (!m_wndBmp.m_hWnd) return;
    POINT position{(host.left + host.right) / 2 - m_cx / 2, (host.top + host.bottom) / 2 - m_cy / 2};
    switch (m_nSideNo) {
    case LeftGuide: position.x = host.left + impl__m_nLeftOffsetX_CSmartDockingStandaloneGuide__1HB; break;
    case RightGuide: position.x = host.right - impl__m_nRightOffsetX_CSmartDockingStandaloneGuide__1HB - m_cx; break;
    case TopGuide: position.y = host.top + impl__m_nTopOffsetY_CSmartDockingStandaloneGuide__1HB; break;
    case BottomGuide: position.y = host.bottom - impl__m_nBottomOffsetY_CSmartDockingStandaloneGuide__1HB - m_cy; break;
    default: return;
    }
    ::SetWindowPos(m_wndBmp.m_hWnd, HWND_TOPMOST, position.x, position.y, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE);
}

void SmartDockingGuide::Highlight(BOOL highlighted) {
    m_bHiLited = highlighted;
    if (!m_ImageHot.IsEmpty())
        impl__Assign_CSmartDockingStandaloneGuideWnd__QEAAHPEAUHBITMAP____H_Z(
            &m_wndBmp, highlighted ? m_ImageHot.GetImageWell() : m_Image.GetImageWell(), TRUE);
    impl__Highlight_CSmartDockingStandaloneGuideWnd__QEAAXH_Z(&m_wndBmp, highlighted);
}

BOOL SmartDockingGuide::IsPtIn(CPoint point) const {
    const HWND window = m_wndBmp.m_hWnd;
    RECT bounds{};
    if (!window || !::IsWindowVisible(window) || !m_Rgn.GetSafeHandle() || !::GetWindowRect(window, &bounds)) return FALSE;
    return ::PtInRegion(static_cast<HRGN>(m_Rgn.GetSafeHandle()), point.x - bounds.left, point.y - bounds.top);
}

void SmartDockingGuide::InitImages(const S_Csmartdockinginfo& params) {
    m_Image.SetLightPercentage(-1);
    const int index = ImageIndex(m_nSideNo);
    if (index < 0) return;

    const UINT resource = params.m_uiMarkerBmpResID[index];
    const UINT hotResource = params.m_uiMarkerLightBmpResID[index];
    const bool modern = SdTheme() == vs2008Theme;
    m_bIsDefaultImage = !resource;

    const bool hasHotImage = hotResource || (m_bIsDefaultImage && modern);
    m_Image.Prepare(params.m_clrTransparent, !hasHotImage);
    m_ImageHot.Clear();
    if (hasHotImage) m_ImageHot.Prepare(params.m_clrTransparent, false);

    if (resource) {
        m_Image.LoadSingle(resource);
        if (!m_Image.IsEmpty() && params.m_clrToneSrc != CLR_INVALID && params.m_clrToneDest != CLR_INVALID)
            m_Image.AdaptColors(params.m_clrToneSrc, params.m_clrToneDest);
    } else {
        AddDefaultPicture(m_Image, index, modern, false);
    }
    if (hotResource) m_ImageHot.LoadSingle(hotResource);
    else if (hasHotImage) AddDefaultPicture(m_ImageHot, index, modern, true);
}

void SmartDockingGuide::SetRegionFromImage() {
    m_Rgn.DeleteObject();
    if (m_Image.IsEmpty()) return;
    if (const HRGN shape = impl__CreateRegionFromImage_CMFCToolBarImages__SAPEAUHRGN____PEAUHBITMAP____K_Z(
            m_Image.GetImageWell(), SdParams().m_clrTransparent))
        m_Rgn.Attach(shape);
}
} // namespace openmfc::detail

using openmfc::detail::Guide;

// Symbol: ??0CSmartDockingStandaloneGuide@@QEAA@XZ
extern "C" void* MS_ABI impl___0CSmartDockingStandaloneGuide__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CSmartDockingStandaloneGuide);
    return ::new (pThis) openmfc::detail::SmartDockingGuide;
}
// Symbol: ??1CSmartDockingStandaloneGuide@@UEAA@XZ
extern "C" void MS_ABI impl___1CSmartDockingStandaloneGuide__UEAA_XZ(void* pThis) {
    if (pThis) Guide(pThis).openmfc::detail::SmartDockingGuide::~SmartDockingGuide();
}

// Symbol: ?AdjustPos@CSmartDockingStandaloneGuide@@UEAAXVCRect@@@Z
extern "C" void MS_ABI impl__AdjustPos_CSmartDockingStandaloneGuide__UEAAXVCRect___Z(
    void* pThis, const RECT* prcHost) {
    if (pThis && prcHost) Guide(pThis).AdjustPos(*prcHost);
}

// Symbol: ?Create@CSmartDockingStandaloneGuide@@UEAAXW4SDMarkerPlace@1@PEAVCWnd@@@Z
extern "C" void MS_ABI impl__Create_CSmartDockingStandaloneGuide__UEAAXW4SDMarkerPlace_1_PEAVCWnd___Z(
    void* pThis, int nSideNo, CWnd* pwndOwner) {
    if (pThis) Guide(pThis).Create(nSideNo, pwndOwner);
}

// Symbol: ?CreateObject@CSmartDockingStandaloneGuide@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CSmartDockingStandaloneGuide__SAPEAVCObject__XZ() {
    void* storage = ::operator new(sizeof(openmfc::detail::SmartDockingGuide));
    return static_cast<CObject*>(impl___0CSmartDockingStandaloneGuide__QEAA_XZ(storage));
}

// Symbol: ?Destroy@CSmartDockingStandaloneGuide@@UEAAXXZ
extern "C" void MS_ABI impl__Destroy_CSmartDockingStandaloneGuide__UEAAXXZ(void* pThis) {
    if (pThis) Guide(pThis).Destroy();
}

// Symbol: ?Highlight@CSmartDockingStandaloneGuide@@UEAAXH@Z
extern "C" void MS_ABI impl__Highlight_CSmartDockingStandaloneGuide__UEAAXH_Z(void* pThis, int bHiLite) {
    if (pThis) Guide(pThis).Highlight(bHiLite);
}

// Symbol: ?InitImages@CSmartDockingStandaloneGuide@@MEAAXAEAVCSmartDockingInfo@@@Z
extern "C" void MS_ABI impl__InitImages_CSmartDockingStandaloneGuide__MEAAXAEAVCSmartDockingInfo___Z(
    void* pThis, void* pParams) {
    if (pThis && pParams) Guide(pThis).InitImages(*static_cast<S_Csmartdockinginfo*>(pParams));
}

// Symbol: ?IsPtIn@CSmartDockingStandaloneGuide@@UEBAHVCPoint@@@Z
extern "C" int MS_ABI impl__IsPtIn_CSmartDockingStandaloneGuide__UEBAHVCPoint___Z(
    const void* pThis, long long point) {
    return pThis && Guide(const_cast<void*>(pThis)).IsPtIn(openmfc::detail::UnpackPoint(point));
}

// Symbol: ?Show@CSmartDockingStandaloneGuide@@UEAAXH@Z
extern "C" void MS_ABI impl__Show_CSmartDockingStandaloneGuide__UEAAXH_Z(void* pThis, int bShow) {
    if (pThis) Guide(pThis).Show(bShow);
}


// Symbol: ?m_nBottomOffsetY@CSmartDockingStandaloneGuide@@1HB
extern "C" int MS_ABI impl__m_nBottomOffsetY_CSmartDockingStandaloneGuide__1HB = 16;

// Symbol: ?m_nLeftOffsetX@CSmartDockingStandaloneGuide@@1HB
extern "C" int MS_ABI impl__m_nLeftOffsetX_CSmartDockingStandaloneGuide__1HB = 16;

// Symbol: ?m_nRightOffsetX@CSmartDockingStandaloneGuide@@1HB
extern "C" int MS_ABI impl__m_nRightOffsetX_CSmartDockingStandaloneGuide__1HB = 16;

// Symbol: ?m_nTopOffsetY@CSmartDockingStandaloneGuide@@1HB
extern "C" int MS_ABI impl__m_nTopOffsetY_CSmartDockingStandaloneGuide__1HB = 16;
