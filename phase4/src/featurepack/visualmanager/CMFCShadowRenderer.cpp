// CMFCShadowRenderer uses a square Gaussian alpha mask. The outer strips
// draw the trailing and bottom edges, and Draw adds the junction inside.
#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"
#include <memory>

extern "C" HBITMAP MS_ABI impl__PrepareShadowMask_CDrawingManager__SAPEAUHBITMAP____HKHH_Z(int, COLORREF, int, int);
extern "C" int impl__m_bIsRTL_CMFCToolBarImages__1HA;

static_assert(sizeof(CMFCShadowRenderer) == 0x200);
IMPLEMENT_DYNCREATE(CMFCShadowRenderer, CMFCControlRenderer)

// Symbol: ??0CMFCShadowRenderer@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCShadowRenderer__QEAA_XZ(void* self) {
    return new(self) CMFCShadowRenderer;
}
// Symbol: ??1CMFCShadowRenderer@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCShadowRenderer__UEAA_XZ(CMFCShadowRenderer* self) {
    if (self) self->CMFCShadowRenderer::~CMFCShadowRenderer();
}
// Symbol: ?CreateObject@CMFCShadowRenderer@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCShadowRenderer__SAPEAVCObject__XZ() {
    return CMFCShadowRenderer::CreateObject();
}

// Resource creation is explicitly disabled in this class (ordinal 3119,
// mfc140u RVA 0x71e0). Only Create(depth, ...) builds a shadow image.
BOOL CMFCShadowRenderer::Create(const CMFCControlRendererInfo&, BOOL) { return FALSE; }
// Symbol: ?Create@CMFCShadowRenderer@@MEAAHAEBVCMFCControlRendererInfo@@H@Z
extern "C" int MS_ABI impl__Create_CMFCShadowRenderer__MEAAHAEBVCMFCControlRendererInfo__H_Z(
    void*, const CMFCControlRendererInfo*, int) {
    return FALSE;
}

// The native override leaves the mask unchanged (ordinal 11316, RVA 0x27d0).
void CMFCShadowRenderer::OnSysColorChange() {}
// Symbol: ?OnSysColorChange@CMFCShadowRenderer@@UEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCShadowRenderer__UEAAXXZ(CMFCShadowRenderer* self) {
    if (self) self->CMFCShadowRenderer::OnSysColorChange();
}

BOOL CMFCShadowRenderer::Create(int depth, COLORREF base, int minBrightness, int maxBrightness) {
    CleanUp();
    // PrepareShadowMask uses a signed 32-bit pixel count.
    if (depth <= 0 || depth > 23169) return FALSE;
    const auto mask = impl__PrepareShadowMask_CDrawingManager__SAPEAUHBITMAP____HKHH_Z(
        depth, base, minBrightness, maxBrightness);
    if (!mask) return FALSE;
    const std::unique_ptr<std::remove_pointer_t<HBITMAP>, decltype(&::DeleteObject)> bitmap(mask, &::DeleteObject);
    const int d = std::max(3, depth), extent = 2 * d + 1;
    m_Params.m_rectImage.SetRect(0, 0, extent, extent);
    m_Params.m_rectCorners.SetRect(d, d, d, d);
    m_Params.m_rectSides = m_Params.m_rectCorners;
    m_Params.m_rectInter.SetRect(d, d, d + 1, d + 1);
    m_Bitmap.SetImageSize(CSize(extent, extent));
    m_Bitmap.m_bAutoCheckPremlt = m_Params.m_bPreMultiplyCheck;
    m_Bitmap.m_bMapTo3DColors = FALSE;
    return m_Bitmap.AddImage(mask, TRUE) == 0 && m_Bitmap.GetCount() == 1;
}
// Symbol: ?Create@CMFCShadowRenderer@@UEAAHHKHH@Z
extern "C" int MS_ABI impl__Create_CMFCShadowRenderer__UEAAHHKHH_Z(
    CMFCShadowRenderer* self, int depth, COLORREF base, int minBrightness, int maxBrightness) {
    return self && self->CMFCShadowRenderer::Create(depth, base, minBrightness, maxBrightness);
}

void CMFCShadowRenderer::Draw(CDC* dc, CRect rect, UINT index, BYTE alpha) {
    const auto& d = m_Params.m_rectSides;
    const int left = impl__m_bIsRTL_CMFCToolBarImages__1HA ? rect.left + d.left : rect.right - 2 * d.right;
    CRect inside(left, rect.bottom - 2 * d.bottom, left + d.right, rect.bottom - d.bottom);
    if (inside.IntersectRect(inside, rect)) FillInterior(dc, inside, index, alpha);
    DrawFrame(dc, rect, index, alpha);
}
// Symbol: ?Draw@CMFCShadowRenderer@@UEAAXPEAVCDC@@VCRect@@IE@Z
extern "C" void MS_ABI impl__Draw_CMFCShadowRenderer__UEAAXPEAVCDC__VCRect__IE_Z(
    CMFCShadowRenderer* self, CDC* dc, CRect rect, UINT index, BYTE alpha) {
    if (self) self->CMFCShadowRenderer::Draw(dc, rect, index, alpha);
}

void CMFCShadowRenderer::DrawFrame(CDC* dc, CRect rect, UINT index, BYTE alpha) {
    DrawFrameSlices(dc, rect, index, alpha, true);
}
// Symbol: ?DrawFrame@CMFCShadowRenderer@@UEAAXPEAVCDC@@VCRect@@IE@Z
extern "C" void MS_ABI impl__DrawFrame_CMFCShadowRenderer__UEAAXPEAVCDC__VCRect__IE_Z(
    CMFCShadowRenderer* self, CDC* dc, CRect rect, UINT index, BYTE alpha) {
    if (self) self->CMFCShadowRenderer::DrawFrame(dc, rect, index, alpha);
}
