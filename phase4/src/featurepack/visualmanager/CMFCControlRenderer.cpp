// CMFCControlRenderer — OpenMFC implementation.
// Sources: collections_strings.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CollectionsStringsSupport.h"
#include <cmath>

// Symbol: ??0CMFCControlRenderer@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCControlRenderer__QEAA_XZ(void* self) { return new (self) CMFCControlRenderer(); }
// Symbol: ??1CMFCControlRenderer@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCControlRenderer__UEAA_XZ(CMFCControlRenderer* self) { if (self) self->CMFCControlRenderer::~CMFCControlRenderer(); }
// Symbol: ?Create@CMFCControlRenderer@@UEAAHAEBVCMFCControlRendererInfo@@H@Z
extern "C" int MS_ABI impl__Create_CMFCControlRenderer__UEAAHAEBVCMFCControlRendererInfo__H_Z(CMFCControlRenderer* self, const CMFCControlRendererInfo* info, int flip) { return self && info ? self->CMFCControlRenderer::Create(*info, flip) : FALSE; }
// Symbol: ?CleanUp@CMFCControlRenderer@@UEAAXXZ
extern "C" void MS_ABI impl__CleanUp_CMFCControlRenderer__UEAAXXZ(CMFCControlRenderer* self) { if (self) self->CMFCControlRenderer::CleanUp(); }
// Symbol: ?Mirror@CMFCControlRenderer@@UEAAXXZ
extern "C" void MS_ABI impl__Mirror_CMFCControlRenderer__UEAAXXZ(CMFCControlRenderer* self) { if (self) self->CMFCControlRenderer::Mirror(); }
// Symbol: ?OnSysColorChange@CMFCControlRenderer@@UEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCControlRenderer__UEAAXXZ(CMFCControlRenderer* self) { if (self) self->CMFCControlRenderer::OnSysColorChange(); }
// Symbol: ?SmoothResize@CMFCControlRenderer@@QEAAHN@Z
extern "C" int MS_ABI impl__SmoothResize_CMFCControlRenderer__QEAAHN_Z(CMFCControlRenderer* self, double scale) { return self ? self->SmoothResize(scale) : FALSE; }
// Symbol: ?Draw@CMFCControlRenderer@@UEAAXPEAVCDC@@VCRect@@IE@Z
extern "C" void MS_ABI impl__Draw_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z(CMFCControlRenderer* self, CDC* dc, CRect rect, unsigned int index, unsigned char alpha) { if (self) self->CMFCControlRenderer::Draw(dc, rect, index, alpha); }
// Symbol: ?DrawFrame@CMFCControlRenderer@@UEAAXPEAVCDC@@VCRect@@IE@Z
extern "C" void MS_ABI impl__DrawFrame_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z(CMFCControlRenderer* self, CDC* dc, CRect rect, unsigned int index, unsigned char alpha) { if (self) self->CMFCControlRenderer::DrawFrame(dc, rect, index, alpha); }
// Symbol: ?FillInterior@CMFCControlRenderer@@UEAAXPEAVCDC@@VCRect@@IE@Z
extern "C" void MS_ABI impl__FillInterior_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__IE_Z(CMFCControlRenderer* self, CDC* dc, CRect rect, unsigned int index, unsigned char alpha) { if (self) self->CMFCControlRenderer::FillInterior(dc, rect, index, alpha); }
// Symbol: ?FillInterior@CMFCControlRenderer@@UEAAXPEAVCDC@@VCRect@@W4ImageAlignHorz@CMFCToolBarImages@@W4ImageAlignVert@5@IE@Z
extern "C" void MS_ABI impl__FillInterior_CMFCControlRenderer__UEAAXPEAVCDC__VCRect__W4ImageAlignHorz_CMFCToolBarImages__W4ImageAlignVert_5_IE_Z(CMFCControlRenderer* self, CDC* dc, CRect rect, int horz, int vert, unsigned int index, unsigned char alpha) { if (self) self->CMFCControlRenderer::FillInterior(dc, rect, horz, vert, index, alpha); }
static_assert(sizeof(CMFCControlRenderer) == 0x200);

extern "C" int MS_ABI impl__MirrorBitmapVert_CMFCToolBarImages__SAHAEAPEAUHBITMAP____H_Z(HBITMAP*, int);
extern "C" int impl__m_bIsRTL_CMFCToolBarImages__1HA;

CMFCControlRenderer::CMFCControlRenderer() : m_bMirror(FALSE), m_bIsScaled(FALSE) {}
CMFCControlRenderer::~CMFCControlRenderer() = default;

int CMFCControlRenderer::GetImageCount() const {
    if (m_Bitmap.GetCount() != 1) return m_Bitmap.GetCount();
    BITMAP bitmap{};
    const int height = m_Params.m_rectImage.Height();
    if (height <= 0 || !::GetObjectW(m_Bitmap.GetImageWell(), sizeof(bitmap), &bitmap)) return 0;
    return bitmap.bmHeight / height;
}

BOOL CMFCControlRenderer::Create(const CMFCControlRendererInfo& info, BOOL flip) {
    // The caller can pass GetParams() on the same renderer.
    const auto copy = info;
    CleanUp();
    m_Params = copy;
    const auto& image = m_Params.m_rectImage;
    if (image.IsRectEmpty() || image.left < 0 || image.top < 0) return FALSE;
    auto& sides = m_Params.m_rectSides;
    if (!(sides.left || sides.right || sides.top || sides.bottom)) sides = m_Params.m_rectCorners;
    if (m_Params.m_rectInter.IsRectEmpty()) {
        m_Params.m_rectInter = CRect(0, 0, image.Width(), image.Height());
        m_Params.m_rectInter.DeflateRect(sides);
    }
    m_Bitmap.m_bAutoCheckPremlt = m_Params.m_bPreMultiplyCheck;
    m_Bitmap.m_bMapTo3DColors = FALSE;
    m_Bitmap.SetTransparentColor(m_Params.m_clrTransparent);
    if (!m_Bitmap.LoadRenderer(m_Params.GetResourceID(), CSize(image.Width(), image.Height()))) return FALSE;
    if (flip) {
        if (!impl__MirrorBitmapVert_CMFCToolBarImages__SAHAEAPEAUHBITMAP____H_Z(&m_Bitmap.m_hbmImageWell, image.Height()))
            return FALSE;
        std::swap(m_Params.m_rectCorners.top, m_Params.m_rectCorners.bottom);
        std::swap(sides.top, sides.bottom);
        const int oldTop = m_Params.m_rectInter.top;
        m_Params.m_rectInter.top = image.Height() - m_Params.m_rectInter.bottom;
        m_Params.m_rectInter.bottom = image.Height() - oldTop;
    }
    if (impl__m_bIsRTL_CMFCToolBarImages__1HA && m_Bitmap.m_nBitsPerPixel == 32 &&
        m_Params.m_clrTransparent == CLR_INVALID) Mirror();
    return TRUE;
}

void CMFCControlRenderer::CleanUp() {
    m_Bitmap.Clear();
    m_Params.CommonInit();
    m_bMirror = m_bIsScaled = FALSE;
}

void CMFCControlRenderer::Draw(CDC* dc, CRect rect, UINT index, BYTE alpha) {
    const auto& sides = m_Params.m_rectSides;
    CRect inside(rect);
    inside.DeflateRect(sides);
    FillInterior(dc, inside, index, alpha);
    DrawFrame(dc, rect, index, alpha);
}

// One horizontal strip uses a cell per state. Vertical strips have one
// toolbar cell and a source rectangle offset by the frame's height.
void CMFCControlRenderer::DrawSlice(CDC* dc, CRect dest, CRect source, UINT index, BYTE alpha, int x, int y) {
    if (!dc || dest.IsRectEmpty() || source.IsRectEmpty() || !alpha || index >= static_cast<UINT>(GetImageCount())) return;
    const auto& image = m_Params.m_rectImage;
    if (m_bMirror) {
        const int left = source.left;
        source.left = image.Width() - source.right;
        source.right = image.Width() - left;
    }
    source.OffsetRect(image.left, image.top);
    if (m_Bitmap.GetCount() == 1) {
        source.OffsetRect(0, static_cast<int>(index) * image.Height());
        index = 0;
    }
    m_Bitmap.DrawEx(dc, dest, static_cast<int>(index), x, y, source, alpha);
}

void CMFCControlRenderer::DrawFrame(CDC* dc, CRect rect, UINT index, BYTE alpha) {
    DrawFrameSlices(dc, rect, index, alpha, false);
}

void CMFCControlRenderer::DrawFrameSlices(CDC* dc, CRect rect, UINT index, BYTE alpha, bool shadow) {
    if (!dc || rect.IsRectEmpty() || !m_Bitmap.IsValid()) return;
    const auto& corners = m_Params.m_rectCorners;
    const auto& sides = m_Params.m_rectSides;
    const int w = m_Params.m_rectImage.Width(), h = m_Params.m_rectImage.Height();
    const int left = rect.left, top = rect.top, right = rect.right, bottom = rect.bottom;
    const int x1 = std::min(right, left + corners.left);
    const int x2 = std::max(x1, right - corners.right);
    const int y1 = std::min(bottom, top + corners.top);
    const int y2 = std::max(y1, bottom - corners.bottom);
    const bool rtl = impl__m_bIsRTL_CMFCToolBarImages__1HA != 0;
    const bool paintLeft = !shadow || rtl, paintRight = !shadow || !rtl;
    auto piece = [&](CRect dest, CRect source) { DrawSlice(dc, dest, source, index, alpha); };
    if (paintLeft) {
        piece({left, top, x1, y1}, {0, 0, corners.left, corners.top});
        piece({left, y1, std::min(right, left + sides.left), y2},
              {0, corners.top, sides.left, h - corners.bottom});
    }
    if (paintRight) {
        piece({x2, top, right, y1}, {w - corners.right, 0, w, corners.top});
        piece({std::max(left, right - sides.right), y1, right, y2},
              {w - sides.right, corners.top, w, h - corners.bottom});
    }
    if (!shadow) {
        piece({x1, top, x2, std::min(bottom, top + sides.top)},
              {corners.left, 0, w - corners.right, sides.top});
    }
    piece({left, y2, x1, bottom}, {0, h - corners.bottom, corners.left, h});
    piece({x2, y2, right, bottom}, {w - corners.right, h - corners.bottom, w, h});
    piece({x1, std::max(top, bottom - sides.bottom), x2, bottom},
          {corners.left, h - sides.bottom, w - corners.right, h});
}

void CMFCControlRenderer::FillInterior(CDC* dc, CRect rect, UINT index, BYTE alpha) {
    FillInterior(dc, rect, 3, 3, index, alpha);
}
void CMFCControlRenderer::FillInterior(CDC* dc, CRect rect, int x, int y, UINT index, BYTE alpha) {
    DrawSlice(dc, rect, m_Params.m_rectInter, index, alpha, x, y);
}
void CMFCControlRenderer::Mirror() {
    if (m_Bitmap.Mirror()) m_bMirror = !m_bMirror;
}
void CMFCControlRenderer::OnSysColorChange() {
    if (m_Bitmap.IsValid()) m_Bitmap.OnSysColorChange();
}

BOOL CMFCControlRenderer::SmoothResize(double scale) {
    if (!m_Bitmap.SmoothResize(scale)) return FALSE;
    auto resize = [scale](CRect& r) {
        auto round = [scale](int i) { return static_cast<int>(std::lround(i * scale)); };
        r.SetRect(round(r.left), round(r.top), round(r.right), round(r.bottom));
    };
    resize(m_Params.m_rectImage);
    resize(m_Params.m_rectCorners);
    resize(m_Params.m_rectSides);
    resize(m_Params.m_rectInter);
    m_bIsScaled = TRUE;
    return TRUE;
}
