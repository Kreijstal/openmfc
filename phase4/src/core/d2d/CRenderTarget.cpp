// CRenderTarget — OpenMFC implementation.
// Sources: gdicore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/GdicoreSupport.h"
#include "detail/D2DTextSupport.h"
#include <cstdlib>
#include <cstring>
#include <new>
#include <vector>

extern "C" int MS_ABI impl__VerifyResource_CRenderTarget__IEAAHPEAVCD2DResource___Z(void* self, void* pResource);

namespace {

ID2D1RenderTarget* RenderTargetOf(const CRenderTarget* pThis) {
    return pThis ? pThis->m_pRenderTarget : nullptr;
}

bool VerifyResourceOf(CRenderTarget* pThis, void* pResource) {
    return impl__VerifyResource_CRenderTarget__IEAAHPEAVCD2DResource___Z(pThis, pResource) != FALSE;
}

ID2D1Brush* BrushOf(void* brush) { return static_cast<CD2DBrush*>(brush)->m_pBrush; }
ID2D1Bitmap* BitmapOf(void* bitmap) { return static_cast<CD2DBitmap*>(bitmap)->m_pBitmap; }
ID2D1Geometry* GeometryOf(void* geometry) { return static_cast<CD2DGeometry*>(geometry)->m_pGeometry; }
D2D1_POINT_2F PointOf(const CD2DPointF& point) { return {point.x, point.y}; }
D2D1_RECT_F RectOf(const CD2DRectF& rect) { return {rect.left, rect.top, rect.right, rect.bottom}; }
D2D1_ELLIPSE EllipseOf(const CD2DEllipse& ellipse) {
    return {PointOf(ellipse.point), ellipse.radius.width, ellipse.radius.height};
}
D2D1_ROUNDED_RECT RoundedRectOf(const CD2DRoundedRect& rounded) {
    return {RectOf(rounded.rect), rounded.radius.width, rounded.radius.height};
}

// Text without a format uses the face and size of the system's menu font. The
// format is one of the target's resources and is destroyed with them.
CD2DTextFormat* DefaultTextFormatOf(CRenderTarget* render) {
    if (!render->m_pTextFormatDefault) {
        NONCLIENTMETRICSW metrics{};
        metrics.cbSize = sizeof(metrics);
        if (!::SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0)) return nullptr;
        render->m_pTextFormatDefault = new CD2DTextFormat(render, CString(metrics.lfMenuFont.lfFaceName),
            static_cast<FLOAT>(std::abs(metrics.lfMenuFont.lfHeight)), DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, CString(), nullptr, TRUE);
    }
    return render->m_pTextFormatDefault;
}

} // namespace

ID2D1RenderTarget* OpenMfcD2DRenderTarget(const void* self) {
    return RenderTargetOf(static_cast<const CRenderTarget*>(self));
}

void OpenMfcRegisterD2DResource(CRenderTarget* parent, void* resource) {
    auto* object = static_cast<CObject*>(resource);
    if (!parent->m_lstResources.Find(object).pNode) parent->m_lstResources.AddTail(object);
}
void OpenMfcUnregisterD2DResource(CRenderTarget* parent, void* resource) {
    auto position = parent->m_lstResources.Find(static_cast<CObject*>(resource));
    if (position.pNode) parent->m_lstResources.RemoveAt(position);
}

// Symbol: ?GetRuntimeClass@CRenderTarget@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CRenderTarget__UEBAPEAUCRuntimeClass__XZ(const CRenderTarget* pThis) {
    (void)pThis;
    return CRenderTarget::GetThisClass();
}
// Symbol: ?GetThisClass@CRenderTarget@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CRenderTarget__SAPEAUCRuntimeClass__XZ() {
    return CRenderTarget::GetThisClass();
}
// Symbol: ??0CRenderTarget@@QEAA@XZ
extern "C" CRenderTarget* MS_ABI impl___0CRenderTarget__QEAA_XZ(CRenderTarget* pThis) {
    if (!pThis) return nullptr;
    return new(pThis) CRenderTarget();
}
static void DestroyOwnedResources(CRenderTarget* render) {
    while (!render->m_lstResources.IsEmpty()) {
        CObject* object = render->m_lstResources.RemoveHead();
        if (!object || !object->IsKindOf(impl__GetThisClass_CD2DResource__SAPEAUCRuntimeClass__XZ())) continue;
        auto* child = static_cast<CD2DResource*>(object);
        // Borrowed children may outlive the target, so detach them too.
        child->m_pParentTarget = nullptr;
        if (child == render->m_pTextFormatDefault) render->m_pTextFormatDefault = nullptr;
        if (child->m_bIsAutoDestroy) delete object;
    }
}
// Symbol: ??1CRenderTarget@@UEAA@XZ
extern "C" void MS_ABI impl___1CRenderTarget__UEAA_XZ(CRenderTarget* self) {
    if (self) self->CRenderTarget::~CRenderTarget();
}
// Symbol: ?Attach@CRenderTarget@@QEAAXPEAUID2D1RenderTarget@@@Z
extern "C" void MS_ABI impl__Attach_CRenderTarget__QEAAXPEAUID2D1RenderTarget___Z(CRenderTarget* pThis, void* pRenderTarget) {
    if (pThis && !pThis->m_pRenderTarget) pThis->m_pRenderTarget = static_cast<ID2D1RenderTarget*>(pRenderTarget);
}
// Symbol: ?Detach@CRenderTarget@@QEAAPEAUID2D1RenderTarget@@XZ
extern "C" void* MS_ABI impl__Detach_CRenderTarget__QEAAPEAUID2D1RenderTarget__XZ(CRenderTarget* pThis) {
    if (!pThis) return nullptr;
    ID2D1RenderTarget* target = pThis->m_pRenderTarget;
    pThis->m_pRenderTarget = nullptr;
    return target;
}
// Symbol: ?BeginDraw@CRenderTarget@@QEAAXXZ
extern "C" void MS_ABI impl__BeginDraw_CRenderTarget__QEAAXXZ(CRenderTarget* pThis) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->BeginDraw();
}
// Symbol: ?EndDraw@CRenderTarget@@QEAAJXZ
extern "C" long MS_ABI impl__EndDraw_CRenderTarget__QEAAJXZ(CRenderTarget* pThis) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    return target ? target->EndDraw() : E_FAIL;
}
// Symbol: ?Destroy@CRenderTarget@@QEAAHH@Z
extern "C" int MS_ABI impl__Destroy_CRenderTarget__QEAAHH_Z(CRenderTarget* self, int deleteResources) {
    if (!self) return FALSE;
    if (deleteResources) DestroyOwnedResources(self);
    ID2D1RenderTarget* target = self->m_pRenderTarget;
    if (!target) return FALSE;
    self->m_pRenderTarget = nullptr;
    target->Release();
    return TRUE;
}
// Symbol: ?Clear@CRenderTarget@@QEAAXU_D3DCOLORVALUE@@@Z
extern "C" void MS_ABI impl__Clear_CRenderTarget__QEAAXU_D3DCOLORVALUE___Z(CRenderTarget* pThis, CD2DColorF color) {
    const D2D1_COLOR_F value = {color.r, color.g, color.b, color.a};
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->Clear(&value);
}
// Symbol: ?DrawLine@CRenderTarget@@QEAAXAEBVCD2DPointF@@0PEAVCD2DBrush@@MPEAUID2D1StrokeStyle@@@Z
extern "C" void MS_ABI impl__DrawLine_CRenderTarget__QEAAXAEBVCD2DPointF__0PEAVCD2DBrush__MPEAUID2D1StrokeStyle___Z(
    CRenderTarget* pThis, const CD2DPointF* p0, const CD2DPointF* p1, void* pBrush, float strokeWidth, void* pStrokeStyle) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !p0 || !p1 || !VerifyResourceOf(pThis, pBrush)) return;
    target->DrawLine(PointOf(*p0), PointOf(*p1), BrushOf(pBrush), strokeWidth,
                     static_cast<ID2D1StrokeStyle*>(pStrokeStyle));
}
// Symbol: ?DrawRectangle@CRenderTarget@@QEAAXAEBVCD2DRectF@@PEAVCD2DBrush@@MPEAUID2D1StrokeStyle@@@Z
extern "C" void MS_ABI impl__DrawRectangle_CRenderTarget__QEAAXAEBVCD2DRectF__PEAVCD2DBrush__MPEAUID2D1StrokeStyle___Z(
    CRenderTarget* pThis, const CD2DRectF* pRect, void* pBrush, float strokeWidth, void* pStrokeStyle) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pRect || !VerifyResourceOf(pThis, pBrush)) return;
    const D2D1_RECT_F shape = RectOf(*pRect);
    target->DrawRectangle(&shape, BrushOf(pBrush), strokeWidth, static_cast<ID2D1StrokeStyle*>(pStrokeStyle));
}
// Symbol: ?DrawEllipse@CRenderTarget@@QEAAXAEBVCD2DEllipse@@PEAVCD2DBrush@@MPEAUID2D1StrokeStyle@@@Z
extern "C" void MS_ABI impl__DrawEllipse_CRenderTarget__QEAAXAEBVCD2DEllipse__PEAVCD2DBrush__MPEAUID2D1StrokeStyle___Z(
    CRenderTarget* pThis, const CD2DEllipse* pEllipse, void* pBrush, float strokeWidth, void* pStrokeStyle) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pEllipse || !VerifyResourceOf(pThis, pBrush)) return;
    const D2D1_ELLIPSE shape = EllipseOf(*pEllipse);
    target->DrawEllipse(&shape, BrushOf(pBrush), strokeWidth, static_cast<ID2D1StrokeStyle*>(pStrokeStyle));
}
// Symbol: ?DrawRoundedRectangle@CRenderTarget@@QEAAXAEBVCD2DRoundedRect@@PEAVCD2DBrush@@MPEAUID2D1StrokeStyle@@@Z
extern "C" void MS_ABI impl__DrawRoundedRectangle_CRenderTarget__QEAAXAEBVCD2DRoundedRect__PEAVCD2DBrush__MPEAUID2D1StrokeStyle___Z(
    CRenderTarget* pThis, const CD2DRoundedRect* pRect, void* pBrush, float strokeWidth, void* pStrokeStyle) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pRect || !VerifyResourceOf(pThis, pBrush)) return;
    const D2D1_ROUNDED_RECT shape = RoundedRectOf(*pRect);
    target->DrawRoundedRectangle(&shape, BrushOf(pBrush), strokeWidth, static_cast<ID2D1StrokeStyle*>(pStrokeStyle));
}
// Symbol: ?FillRectangle@CRenderTarget@@QEAAXAEBVCD2DRectF@@PEAVCD2DBrush@@@Z
extern "C" void MS_ABI impl__FillRectangle_CRenderTarget__QEAAXAEBVCD2DRectF__PEAVCD2DBrush___Z(
    CRenderTarget* pThis, const CD2DRectF* pRect, void* pBrush) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pRect || !VerifyResourceOf(pThis, pBrush)) return;
    const D2D1_RECT_F shape = RectOf(*pRect);
    target->FillRectangle(&shape, BrushOf(pBrush));
}
// Symbol: ?FillEllipse@CRenderTarget@@QEAAXAEBVCD2DEllipse@@PEAVCD2DBrush@@@Z
extern "C" void MS_ABI impl__FillEllipse_CRenderTarget__QEAAXAEBVCD2DEllipse__PEAVCD2DBrush___Z(
    CRenderTarget* pThis, const CD2DEllipse* pEllipse, void* pBrush) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pEllipse || !VerifyResourceOf(pThis, pBrush)) return;
    const D2D1_ELLIPSE shape = EllipseOf(*pEllipse);
    target->FillEllipse(&shape, BrushOf(pBrush));
}
// Symbol: ?FillRoundedRectangle@CRenderTarget@@QEAAXAEBVCD2DRoundedRect@@PEAVCD2DBrush@@@Z
extern "C" void MS_ABI impl__FillRoundedRectangle_CRenderTarget__QEAAXAEBVCD2DRoundedRect__PEAVCD2DBrush___Z(
    CRenderTarget* pThis, const CD2DRoundedRect* pRect, void* pBrush) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pRect || !VerifyResourceOf(pThis, pBrush)) return;
    const D2D1_ROUNDED_RECT shape = RoundedRectOf(*pRect);
    target->FillRoundedRectangle(&shape, BrushOf(pBrush));
}
// Symbol: ?DrawTextW@CRenderTarget@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEBVCD2DRectF@@PEAVCD2DBrush@@PEAVCD2DTextFormat@@W4D2D1_DRAW_TEXT_OPTIONS@@W4DWRITE_MEASURING_MODE@@@Z
extern "C" void MS_ABI impl__DrawTextW_CRenderTarget__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___VCD2DRectF__PEAVCD2DBrush__PEAVCD2DTextFormat__W4D2D1_DRAW_TEXT_OPTIONS__W4DWRITE_MEASURING_MODE___Z(
    CRenderTarget* pThis, const CString* text, const CD2DRectF* rect, void* brush, void* textFormat, int drawOptions, int measuringMode) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !text || !rect || !VerifyResourceOf(pThis, brush)) return;
    auto* format = textFormat ? static_cast<CD2DTextFormat*>(textFormat) : DefaultTextFormatOf(pThis);
    if (!format || !format->IsValid()) return;
    const D2D1_RECT_F bounds = RectOf(*rect);
    target->DrawText(text->GetString(), static_cast<UINT32>(text->GetLength()), format->m_pTextFormat,
                     &bounds, BrushOf(brush), static_cast<D2D1_DRAW_TEXT_OPTIONS>(drawOptions),
                     static_cast<DWRITE_MEASURING_MODE>(measuringMode));
}
// Symbol: ?DrawTextW@CRenderTarget@@QEAAXAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@VCD2DRectF@@PEAVCD2DBrush@@PEAVCD2DTextFormat@@W4D2D1_DRAW_TEXT_OPTIONS@@W4DWRITE_MEASURING_MODE@@@Z
extern "C" void MS_ABI impl__DrawTextW_CRenderTarget__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__VCD2DRectF__PEAVCD2DBrush__PEAVCD2DTextFormat__W4D2D1_DRAW_TEXT_OPTIONS__W4DWRITE_MEASURING_MODE___Z(
    CRenderTarget* pThis, const CString* text, CD2DRectF rect, void* brush, void* textFormat, int drawOptions, int measuringMode) {
    impl__DrawTextW_CRenderTarget__QEAAXAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___VCD2DRectF__PEAVCD2DBrush__PEAVCD2DTextFormat__W4D2D1_DRAW_TEXT_OPTIONS__W4DWRITE_MEASURING_MODE___Z(
        pThis, text, &rect, brush, textFormat, drawOptions, measuringMode);
}
// Symbol: ?COLORREF_TO_D2DCOLOR@CRenderTarget@@SA?AU_D3DCOLORVALUE@@KH@Z
extern "C" CD2DColorF MS_ABI impl__COLORREF_TO_D2DCOLOR_CRenderTarget__SA_AU_D3DCOLORVALUE__KH_Z(
    unsigned long color, int alpha) {
    CD2DColorF result = {};
    result.r = GetRValue(color) / 255.0f;
    result.g = GetGValue(color) / 255.0f;
    result.b = GetBValue(color) / 255.0f;
    result.a = alpha / 255.0f;
    return result;
}
// Symbol: ?GetDpi@CRenderTarget@@QEBA?AVCD2DSizeF@@XZ
extern "C" CD2DSizeF* MS_ABI impl__GetDpi_CRenderTarget__QEBA_AVCD2DSizeF__XZ(const CRenderTarget* pThis, CD2DSizeF* storage) {
    CD2DSizeF dpi(0.0f, 0.0f);
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->GetDpi(&dpi.width, &dpi.height);
    return new (storage) CD2DSizeF(dpi);
}
// Symbol: ?SetDpi@CRenderTarget@@QEAAXAEBVCD2DSizeF@@@Z
extern "C" void MS_ABI impl__SetDpi_CRenderTarget__QEAAXAEBVCD2DSizeF___Z(CRenderTarget* pThis, const CD2DSizeF* pDpi) {
    if (!pDpi) return;
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->SetDpi(pDpi->width, pDpi->height);
}
// Symbol: ?GetSize@CRenderTarget@@QEBA?AVCD2DSizeF@@XZ
extern "C" CD2DSizeF* MS_ABI impl__GetSize_CRenderTarget__QEBA_AVCD2DSizeF__XZ(const CRenderTarget* pThis, CD2DSizeF* storage) {
    D2D1_SIZE_F size{};
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) size = target->GetSize();
    return new (storage) CD2DSizeF(size.width, size.height);
}
// Symbol: ?GetTags@CRenderTarget@@QEBAXPEA_K0@Z
extern "C" void MS_ABI impl__GetTags_CRenderTarget__QEBAXPEA_K0_Z(
    const CRenderTarget* pThis, unsigned __int64* pTag1, unsigned __int64* pTag2) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->GetTags(pTag1, pTag2);
}
// Symbol: ?SetTags@CRenderTarget@@QEAAX_K0@Z
extern "C" void MS_ABI impl__SetTags_CRenderTarget__QEAAX_K0_Z(CRenderTarget* pThis, unsigned __int64 tag1, unsigned __int64 tag2) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->SetTags(tag1, tag2);
}
CRenderTarget::CRenderTarget() : m_pRenderTarget(nullptr), m_lstResources(10), m_pTextFormatDefault(nullptr) {}
CRenderTarget::~CRenderTarget() {
    Destroy(TRUE);
    // CDCRenderTarget::BindDC adds an entry.
    std::lock_guard<std::mutex> lock(g_wave2StateMutex);
    g_renderTargetState.erase(this);
}
void CRenderTarget::ReCreateResources() {
    std::vector<CD2DResource*> resources;
    for (auto position = m_lstResources.GetHeadPosition(); position.pNode; ) {
        auto* object = m_lstResources.GetNext(position);
        if (object && object->IsKindOf(impl__GetThisClass_CD2DResource__SAPEAUCRuntimeClass__XZ()))
            resources.push_back(static_cast<CD2DResource*>(object));
    }
    for (auto* resource : resources) resource->ReCreate(this);
}
void CRenderTarget::Attach(void* pRenderTarget) {
    impl__Attach_CRenderTarget__QEAAXPEAUID2D1RenderTarget___Z(this, pRenderTarget);
}
void* CRenderTarget::Detach() {
    return impl__Detach_CRenderTarget__QEAAPEAUID2D1RenderTarget__XZ(this);
}
void CRenderTarget::BeginDraw() {
    impl__BeginDraw_CRenderTarget__QEAAXXZ(this);
}
long CRenderTarget::EndDraw() {
    return impl__EndDraw_CRenderTarget__QEAAJXZ(this);
}
int CRenderTarget::Destroy(int deleteResources) {
    return impl__Destroy_CRenderTarget__QEAAHH_Z(this, deleteResources);
}
void CRenderTarget::Clear(CD2DColorF color) {
    impl__Clear_CRenderTarget__QEAAXU_D3DCOLORVALUE___Z(this, color);
}
void CRenderTarget::DrawLine(const CD2DPointF& p0, const CD2DPointF& p1) {
    impl__DrawLine_CRenderTarget__QEAAXAEBVCD2DPointF__0PEAVCD2DBrush__MPEAUID2D1StrokeStyle___Z(
        this, &p0, &p1, nullptr, 1.0f, nullptr);
}
void CRenderTarget::DrawRectangle(const CD2DRectF& rect) {
    impl__DrawRectangle_CRenderTarget__QEAAXAEBVCD2DRectF__PEAVCD2DBrush__MPEAUID2D1StrokeStyle___Z(
        this, &rect, nullptr, 1.0f, nullptr);
}
void CRenderTarget::DrawEllipse(const CD2DEllipse& ellipse) {
    impl__DrawEllipse_CRenderTarget__QEAAXAEBVCD2DEllipse__PEAVCD2DBrush__MPEAUID2D1StrokeStyle___Z(
        this, &ellipse, nullptr, 1.0f, nullptr);
}
void CRenderTarget::DrawRoundedRectangle(const CD2DRoundedRect& rect) {
    impl__DrawRoundedRectangle_CRenderTarget__QEAAXAEBVCD2DRoundedRect__PEAVCD2DBrush__MPEAUID2D1StrokeStyle___Z(
        this, &rect, nullptr, 1.0f, nullptr);
}
void CRenderTarget::FillRectangle(const CD2DRectF& rect) {
    impl__FillRectangle_CRenderTarget__QEAAXAEBVCD2DRectF__PEAVCD2DBrush___Z(this, &rect, nullptr);
}
void CRenderTarget::FillEllipse(const CD2DEllipse& ellipse) {
    impl__FillEllipse_CRenderTarget__QEAAXAEBVCD2DEllipse__PEAVCD2DBrush___Z(this, &ellipse, nullptr);
}
void CRenderTarget::FillRoundedRectangle(const CD2DRoundedRect& rect) {
    impl__FillRoundedRectangle_CRenderTarget__QEAAXAEBVCD2DRoundedRect__PEAVCD2DBrush___Z(this, &rect, nullptr);
}
CD2DColorF CRenderTarget::COLORREF_TO_D2DCOLOR(COLORREF color, int alpha) {
    return impl__COLORREF_TO_D2DCOLOR_CRenderTarget__SA_AU_D3DCOLORVALUE__KH_Z(color, alpha);
}
CD2DSizeF CRenderTarget::GetDpi() const {
    CD2DSizeF dpi;
    return *impl__GetDpi_CRenderTarget__QEBA_AVCD2DSizeF__XZ(this, &dpi);
}
void CRenderTarget::SetDpi(const CD2DSizeF& dpi) {
    impl__SetDpi_CRenderTarget__QEAAXAEBVCD2DSizeF___Z(this, &dpi);
}
CD2DSizeF CRenderTarget::GetSize() const {
    CD2DSizeF size;
    return *impl__GetSize_CRenderTarget__QEBA_AVCD2DSizeF__XZ(this, &size);
}
void CRenderTarget::GetTags(unsigned __int64* pTag1, unsigned __int64* pTag2) const {
    impl__GetTags_CRenderTarget__QEBAXPEA_K0_Z(this, pTag1, pTag2);
}
void CRenderTarget::SetTags(unsigned __int64 tag1, unsigned __int64 tag2) {
    impl__SetTags_CRenderTarget__QEAAX_K0_Z(this, tag1, tag2);
}
// Symbol: ?CreateCompatibleRenderTarget@CRenderTarget@@QEAAHAEAVCBitmapRenderTarget@@VCD2DSizeF@@VCD2DSizeU@@PEAUD2D1_PIXEL_FORMAT@@W4D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS@@@Z
extern "C" int MS_ABI impl__CreateCompatibleRenderTarget_CRenderTarget__QEAAHAEAVCBitmapRenderTarget__VCD2DSizeF__VCD2DSizeU__PEAUD2D1_PIXEL_FORMAT__W4D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS___Z(
    CRenderTarget* pThis, void* pBitmapTarget, unsigned long long sizeDesiredBits,
    unsigned long long sizePixelDesiredBits, ::D2D1_PIXEL_FORMAT* pDesiredFormat, int options) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pBitmapTarget) return FALSE;
    D2D1_SIZE_F size;
    D2D1_SIZE_U pixelSize;
    static_assert(sizeof(size) == sizeof(sizeDesiredBits) && sizeof(pixelSize) == sizeof(sizePixelDesiredBits), "size arguments");
    std::memcpy(&size, &sizeDesiredBits, sizeof(size));
    std::memcpy(&pixelSize, &sizePixelDesiredBits, sizeof(pixelSize));
    // An empty size leaves the choice to Direct2D.
    const bool hasSize = size.width != 0 || size.height != 0;
    const bool hasPixelSize = pixelSize.width != 0 || pixelSize.height != 0;
    ID2D1BitmapRenderTarget* created = nullptr;
    if (FAILED(target->CreateCompatibleRenderTarget(hasSize ? &size : nullptr, hasPixelSize ? &pixelSize : nullptr,
            pDesiredFormat, static_cast<D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS>(options), &created))) return FALSE;
    auto* bitmapTarget = static_cast<CBitmapRenderTarget*>(pBitmapTarget);
    bitmapTarget->m_pBitmapRenderTarget = created;
    bitmapTarget->m_pRenderTarget = created;
    return TRUE;
}

// Symbol: ?DrawBitmap@CRenderTarget@@QEAAXPEAVCD2DBitmap@@AEBVCD2DRectF@@MW4D2D1_BITMAP_INTERPOLATION_MODE@@PEBV3@@Z
extern "C" void MS_ABI impl__DrawBitmap_CRenderTarget__QEAAXPEAVCD2DBitmap__AEBVCD2DRectF__MW4D2D1_BITMAP_INTERPOLATION_MODE__PEBV3__Z(
    CRenderTarget* pThis, void* pBitmap, const CD2DRectF* pRectDest, float fOpacity,
    int interpolationMode, const CD2DRectF* pRectSrc) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pRectDest || !VerifyResourceOf(pThis, pBitmap)) return;
    const D2D1_RECT_F destination = RectOf(*pRectDest);
    const D2D1_RECT_F source = pRectSrc ? RectOf(*pRectSrc) : D2D1_RECT_F{};
    target->DrawBitmap(BitmapOf(pBitmap), &destination, fOpacity,
                       static_cast<D2D1_BITMAP_INTERPOLATION_MODE>(interpolationMode), pRectSrc ? &source : nullptr);
}

// Symbol: ?DrawGeometry@CRenderTarget@@QEAAXPEAVCD2DGeometry@@PEAVCD2DBrush@@MPEAUID2D1StrokeStyle@@@Z
extern "C" void MS_ABI impl__DrawGeometry_CRenderTarget__QEAAXPEAVCD2DGeometry__PEAVCD2DBrush__MPEAUID2D1StrokeStyle___Z(
    CRenderTarget* pThis, void* pGeometry, void* pBrush, float fStrokeWidth, void* pStrokeStyle) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pGeometry || !VerifyResourceOf(pThis, pBrush)) return;
    target->DrawGeometry(GeometryOf(pGeometry), BrushOf(pBrush), fStrokeWidth, static_cast<ID2D1StrokeStyle*>(pStrokeStyle));
}

// Symbol: ?DrawGlyphRun@CRenderTarget@@QEAAXAEBVCD2DPointF@@AEBUDWRITE_GLYPH_RUN@@PEAVCD2DBrush@@W4DWRITE_MEASURING_MODE@@@Z
extern "C" void MS_ABI impl__DrawGlyphRun_CRenderTarget__QEAAXAEBVCD2DPointF__AEBUDWRITE_GLYPH_RUN__PEAVCD2DBrush__W4DWRITE_MEASURING_MODE___Z(
    CRenderTarget* pThis, const ::CD2DPointF* pBaselineOrigin, const DWRITE_GLYPH_RUN* pGlyphRun,
    void* pForegroundBrush, int measuringMode) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pBaselineOrigin || !VerifyResourceOf(pThis, pForegroundBrush)) return;
    target->DrawGlyphRun(PointOf(*pBaselineOrigin), pGlyphRun, BrushOf(pForegroundBrush),
                         static_cast<DWRITE_MEASURING_MODE>(measuringMode));
}

// Symbol: ?DrawTextLayout@CRenderTarget@@QEAAXAEBVCD2DPointF@@PEAVCD2DTextLayout@@PEAVCD2DBrush@@W4D2D1_DRAW_TEXT_OPTIONS@@@Z
extern "C" void MS_ABI impl__DrawTextLayout_CRenderTarget__QEAAXAEBVCD2DPointF__PEAVCD2DTextLayout__PEAVCD2DBrush__W4D2D1_DRAW_TEXT_OPTIONS___Z(
    CRenderTarget* pThis, const ::CD2DPointF* pOrigin, void* pTextLayout, void* pDefaultFillBrush, int options) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pOrigin || !VerifyResourceOf(pThis, pTextLayout) ||
        !VerifyResourceOf(pThis, pDefaultFillBrush)) return;
    target->DrawTextLayout(PointOf(*pOrigin), static_cast<CD2DTextLayout*>(pTextLayout)->m_pTextLayout,
                           BrushOf(pDefaultFillBrush), static_cast<D2D1_DRAW_TEXT_OPTIONS>(options));
}

// Symbol: ?FillGeometry@CRenderTarget@@QEAAXPEAVCD2DGeometry@@PEAVCD2DBrush@@1@Z
extern "C" void MS_ABI impl__FillGeometry_CRenderTarget__QEAAXPEAVCD2DGeometry__PEAVCD2DBrush__1_Z(
    CRenderTarget* pThis, void* pGeometry, void* pBrush, void* pOpacityBrush) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pGeometry || !VerifyResourceOf(pThis, pBrush)) return;
    // Without a usable opacity brush the geometry is filled opaquely.
    ID2D1Brush* opacity = VerifyResourceOf(pThis, pOpacityBrush) ? BrushOf(pOpacityBrush) : nullptr;
    target->FillGeometry(GeometryOf(pGeometry), BrushOf(pBrush), opacity);
}

// Symbol: ?FillMesh@CRenderTarget@@QEAAXPEAVCD2DMesh@@PEAVCD2DBrush@@@Z
extern "C" void MS_ABI impl__FillMesh_CRenderTarget__QEAAXPEAVCD2DMesh__PEAVCD2DBrush___Z(
    CRenderTarget* pThis, void* pMesh, void* pBrush) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !VerifyResourceOf(pThis, pMesh) || !VerifyResourceOf(pThis, pBrush)) return;
    target->FillMesh(static_cast<CD2DMesh*>(pMesh)->m_pMesh, BrushOf(pBrush));
}

// Symbol: ?FillOpacityMask@CRenderTarget@@QEAAXPEAVCD2DBitmap@@PEAVCD2DBrush@@W4D2D1_OPACITY_MASK_CONTENT@@AEBVCD2DRectF@@3@Z
extern "C" void MS_ABI impl__FillOpacityMask_CRenderTarget__QEAAXPEAVCD2DBitmap__PEAVCD2DBrush__W4D2D1_OPACITY_MASK_CONTENT__AEBVCD2DRectF__3_Z(
    CRenderTarget* pThis, void* pOpacityMask, void* pBrush, int content,
    const CD2DRectF* pRectDest, const CD2DRectF* pRectSrc) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    if (!target || !pRectDest || !pRectSrc || !VerifyResourceOf(pThis, pBrush) ||
        !VerifyResourceOf(pThis, pOpacityMask)) return;
    const D2D1_RECT_F destination = RectOf(*pRectDest);
    const D2D1_RECT_F source = RectOf(*pRectSrc);
    target->FillOpacityMask(BitmapOf(pOpacityMask), BrushOf(pBrush),
                            static_cast<D2D1_OPACITY_MASK_CONTENT>(content), &destination, &source);
}

// Symbol: ?Flush@CRenderTarget@@QEAAXPEA_K0@Z
extern "C" void MS_ABI impl__Flush_CRenderTarget__QEAAXPEA_K0_Z(
    CRenderTarget* pThis, unsigned __int64* pTag1, unsigned __int64* pTag2) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->Flush(pTag1, pTag2);
}

// Symbol: ?GetAntialiasMode@CRenderTarget@@QEBA?AW4D2D1_ANTIALIAS_MODE@@XZ
extern "C" D2D1_ANTIALIAS_MODE MS_ABI impl__GetAntialiasMode_CRenderTarget__QEBA_AW4D2D1_ANTIALIAS_MODE__XZ(
    const CRenderTarget* pThis) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    return target ? target->GetAntialiasMode() : static_cast<D2D1_ANTIALIAS_MODE>(-1);
}

// Symbol: ?GetMaximumBitmapSize@CRenderTarget@@QEBAIXZ
extern "C" unsigned int MS_ABI impl__GetMaximumBitmapSize_CRenderTarget__QEBAIXZ(const CRenderTarget* pThis) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    return target ? target->GetMaximumBitmapSize() : 0;
}

// Symbol: ?GetPixelFormat@CRenderTarget@@QEBA?AUD2D1_PIXEL_FORMAT@@XZ
extern "C" ::D2D1_PIXEL_FORMAT* MS_ABI impl__GetPixelFormat_CRenderTarget__QEBA_AUD2D1_PIXEL_FORMAT__XZ(
    const CRenderTarget* pThis, ::D2D1_PIXEL_FORMAT* pResult) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    return new (pResult) ::D2D1_PIXEL_FORMAT(target ? target->GetPixelFormat() : ::D2D1_PIXEL_FORMAT{});
}

// Symbol: ?GetPixelSize@CRenderTarget@@QEBA?AVCD2DSizeU@@XZ
extern "C" D2D1_SIZE_U* MS_ABI impl__GetPixelSize_CRenderTarget__QEBA_AVCD2DSizeU__XZ(
    const CRenderTarget* pThis, D2D1_SIZE_U* pResult) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    return new (pResult) D2D1_SIZE_U(target ? target->GetPixelSize() : D2D1_SIZE_U{});
}

// Symbol: ?GetTextAntialiasMode@CRenderTarget@@QEBA?AW4D2D1_TEXT_ANTIALIAS_MODE@@XZ
extern "C" D2D1_TEXT_ANTIALIAS_MODE MS_ABI impl__GetTextAntialiasMode_CRenderTarget__QEBA_AW4D2D1_TEXT_ANTIALIAS_MODE__XZ(
    const CRenderTarget* pThis) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    return target ? target->GetTextAntialiasMode() : static_cast<D2D1_TEXT_ANTIALIAS_MODE>(-1);
}

// Symbol: ?GetTextRenderingParams@CRenderTarget@@QEAAXPEAPEAUIDWriteRenderingParams@@@Z
extern "C" void MS_ABI impl__GetTextRenderingParams_CRenderTarget__QEAAXPEAPEAUIDWriteRenderingParams___Z(
    CRenderTarget* pThis, IDWriteRenderingParams** ppParams) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->GetTextRenderingParams(ppParams);
}

// Symbol: ?GetTransform@CRenderTarget@@QEAAXPEAUD2D_MATRIX_3X2_F@@@Z
extern "C" void MS_ABI impl__GetTransform_CRenderTarget__QEAAXPEAUD2D_MATRIX_3X2_F___Z(
    CRenderTarget* pThis, D2D1_MATRIX_3X2_F* pTransform) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->GetTransform(pTransform);
}

// Symbol: ?IsSupported@CRenderTarget@@QEBAHAEBUD2D1_RENDER_TARGET_PROPERTIES@@@Z
extern "C" int MS_ABI impl__IsSupported_CRenderTarget__QEBAHAEBUD2D1_RENDER_TARGET_PROPERTIES___Z(
    const CRenderTarget* pThis, const D2D1_RENDER_TARGET_PROPERTIES* pProperties) {
    ID2D1RenderTarget* target = RenderTargetOf(pThis);
    return target ? target->IsSupported(pProperties) : FALSE;
}


// Symbol: ?PopAxisAlignedClip@CRenderTarget@@QEAAXXZ
extern "C" void MS_ABI impl__PopAxisAlignedClip_CRenderTarget__QEAAXXZ(CRenderTarget* pThis) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->PopAxisAlignedClip();
}

// Symbol: ?PopLayer@CRenderTarget@@QEAAXXZ
extern "C" void MS_ABI impl__PopLayer_CRenderTarget__QEAAXXZ(CRenderTarget* pThis) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->PopLayer();
}

// Symbol: ?PushAxisAlignedClip@CRenderTarget@@QEAAXAEBVCD2DRectF@@W4D2D1_ANTIALIAS_MODE@@@Z
extern "C" void MS_ABI impl__PushAxisAlignedClip_CRenderTarget__QEAAXAEBVCD2DRectF__W4D2D1_ANTIALIAS_MODE___Z(
    CRenderTarget* pThis, const CD2DRectF* pRectClip, int mode) {
    if (!pRectClip) return;
    const D2D1_RECT_F clip = RectOf(*pRectClip);
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->PushAxisAlignedClip(&clip, static_cast<D2D1_ANTIALIAS_MODE>(mode));
}

// Symbol: ?PushLayer@CRenderTarget@@QEAAXAEBUD2D1_LAYER_PARAMETERS@@AEAVCD2DLayer@@@Z
extern "C" void MS_ABI impl__PushLayer_CRenderTarget__QEAAXAEBUD2D1_LAYER_PARAMETERS__AEAVCD2DLayer___Z(
    CRenderTarget* pThis, const D2D1_LAYER_PARAMETERS* pLayerParameters, void* pLayer) {
    if (!pLayer) return;
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->PushLayer(pLayerParameters, static_cast<CD2DLayer*>(pLayer)->m_pLayer);
}

// Symbol: ?RestoreDrawingState@CRenderTarget@@QEAAXAEAUID2D1DrawingStateBlock@@@Z
extern "C" void MS_ABI impl__RestoreDrawingState_CRenderTarget__QEAAXAEAUID2D1DrawingStateBlock___Z(
    CRenderTarget* pThis, ID2D1DrawingStateBlock* pDrawingStateBlock) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->RestoreDrawingState(pDrawingStateBlock);
}

// Symbol: ?SaveDrawingState@CRenderTarget@@QEBAXAEAUID2D1DrawingStateBlock@@@Z
extern "C" void MS_ABI impl__SaveDrawingState_CRenderTarget__QEBAXAEAUID2D1DrawingStateBlock___Z(
    const CRenderTarget* pThis, ID2D1DrawingStateBlock* pDrawingStateBlock) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->SaveDrawingState(pDrawingStateBlock);
}

// Symbol: ?SetAntialiasMode@CRenderTarget@@QEAAXW4D2D1_ANTIALIAS_MODE@@@Z
extern "C" void MS_ABI impl__SetAntialiasMode_CRenderTarget__QEAAXW4D2D1_ANTIALIAS_MODE___Z(
    CRenderTarget* pThis, int mode) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->SetAntialiasMode(static_cast<D2D1_ANTIALIAS_MODE>(mode));
}

// Symbol: ?SetTextAntialiasMode@CRenderTarget@@QEAAXW4D2D1_TEXT_ANTIALIAS_MODE@@@Z
extern "C" void MS_ABI impl__SetTextAntialiasMode_CRenderTarget__QEAAXW4D2D1_TEXT_ANTIALIAS_MODE___Z(
    CRenderTarget* pThis, int mode) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->SetTextAntialiasMode(static_cast<D2D1_TEXT_ANTIALIAS_MODE>(mode));
}

// Symbol: ?SetTextRenderingParams@CRenderTarget@@QEAAXPEAUIDWriteRenderingParams@@@Z
extern "C" void MS_ABI impl__SetTextRenderingParams_CRenderTarget__QEAAXPEAUIDWriteRenderingParams___Z(
    CRenderTarget* pThis, IDWriteRenderingParams* pParams) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->SetTextRenderingParams(pParams);
}

// Symbol: ?SetTransform@CRenderTarget@@QEAAXAEBUD2D_MATRIX_3X2_F@@@Z
extern "C" void MS_ABI impl__SetTransform_CRenderTarget__QEAAXAEBUD2D_MATRIX_3X2_F___Z(
    CRenderTarget* pThis, const D2D1_MATRIX_3X2_F* pTransform) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->SetTransform(pTransform);
}

// Symbol: ?SetTransform@CRenderTarget@@QEAAXPEBUD2D_MATRIX_3X2_F@@@Z
extern "C" void MS_ABI impl__SetTransform_CRenderTarget__QEAAXPEBUD2D_MATRIX_3X2_F___Z(
    CRenderTarget* pThis, const D2D1_MATRIX_3X2_F* pTransform) {
    if (ID2D1RenderTarget* target = RenderTargetOf(pThis)) target->SetTransform(pTransform);
}
