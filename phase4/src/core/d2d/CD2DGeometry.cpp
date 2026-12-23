// CD2DGeometry: queries and operations of an ID2D1Geometry.

#include "detail/D2DResourceSupport.h"
#include <atomic>
#include <cstdlib>
#include <cstring>

extern "C" void* MS_ABI impl___0CD2DResource__IEAA_PEAVCRenderTarget__H_Z(void* self, void* pParentTarget, int bAutoDestroy);

namespace {

ID2D1Geometry* GeometryOf(const void* wrapper) {
    return wrapper ? static_cast<const CD2DGeometry*>(wrapper)->m_pGeometry : nullptr;
}

// CD2DPointF arguments arrive in one integer register.
D2D1_POINT_2F PointFromBits(unsigned long long bits) {
    D2D1_POINT_2F point;
    static_assert(sizeof(point) == sizeof(bits), "point argument");
    std::memcpy(&point, &bits, sizeof(point));
    return point;
}

} // namespace

// Symbol: ??0CD2DGeometry@@QEAA@PEAVCRenderTarget@@H@Z
extern "C" void* MS_ABI impl___0CD2DGeometry__QEAA_PEAVCRenderTarget__H_Z(void* pThis, void* pRenderTarget, int bAutoDestroy) {
    if (!pThis) return nullptr;
    // The class is abstract. The storage gets the table that its C++ constructor uses.
    void* table = CD2DGeometry::ConstructorVtable();
    impl___0CD2DResource__IEAA_PEAVCRenderTarget__H_Z(pThis, pRenderTarget, bAutoDestroy);
    std::memcpy(pThis, &table, sizeof(table));
    static_cast<CD2DGeometry*>(pThis)->m_pGeometry = nullptr;
    return pThis;
}
// Symbol: ??1CD2DGeometry@@UEAA@XZ
extern "C" void MS_ABI impl___1CD2DGeometry__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CD2DGeometry*>(pThis)->CD2DGeometry::~CD2DGeometry();
}
// Symbol: ?Attach@CD2DGeometry@@QEAAXPEAUID2D1Geometry@@@Z
extern "C" void MS_ABI impl__Attach_CD2DGeometry__QEAAXPEAUID2D1Geometry___Z(void* pThis, ID2D1Geometry* pResource) {
    if (pThis) static_cast<CD2DGeometry*>(pThis)->m_pGeometry = pResource;
}

// Symbol: ?CombineWithGeometry@CD2DGeometry@@QEBAHAEAV1@W4D2D1_COMBINE_MODE@@AEBUD2D_MATRIX_3X2_F@@PEAUID2D1SimplifiedGeometrySink@@M@Z
extern "C" int MS_ABI impl__CombineWithGeometry_CD2DGeometry__QEBAHAEAV1_W4D2D1_COMBINE_MODE__AEBUD2D_MATRIX_3X2_F__PEAUID2D1SimplifiedGeometrySink__M_Z(
    const void* pThis, void* pInputGeometry, D2D1_COMBINE_MODE combineMode,
    const D2D1_MATRIX_3X2_F* pInputGeometryTransform, ID2D1SimplifiedGeometrySink* pGeometrySink,
    float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    ID2D1Geometry* input = GeometryOf(pInputGeometry);
    return geometry && input && SUCCEEDED(geometry->CombineWithGeometry(
        input, combineMode, pInputGeometryTransform, flatteningTolerance, pGeometrySink));
}

// Symbol: ?CompareWithGeometry@CD2DGeometry@@QEBA?AW4D2D1_GEOMETRY_RELATION@@AEAV1@AEBUD2D_MATRIX_3X2_F@@M@Z
extern "C" D2D1_GEOMETRY_RELATION MS_ABI impl__CompareWithGeometry_CD2DGeometry__QEBA_AW4D2D1_GEOMETRY_RELATION__AEAV1_AEBUD2D_MATRIX_3X2_F__M_Z(
    const void* pThis, void* pInputGeometry, const D2D1_MATRIX_3X2_F* pInputGeometryTransform,
    float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    ID2D1Geometry* input = GeometryOf(pInputGeometry);
    D2D1_GEOMETRY_RELATION relation = D2D1_GEOMETRY_RELATION_UNKNOWN;
    if (!geometry || !input || FAILED(geometry->CompareWithGeometry(
            input, pInputGeometryTransform, flatteningTolerance, &relation))) return D2D1_GEOMETRY_RELATION_UNKNOWN;
    return relation;
}

// Symbol: ?ComputeArea@CD2DGeometry@@QEBAHAEBUD2D_MATRIX_3X2_F@@AEAMM@Z
extern "C" int MS_ABI impl__ComputeArea_CD2DGeometry__QEBAHAEBUD2D_MATRIX_3X2_F__AEAMM_Z(
    const void* pThis, const D2D1_MATRIX_3X2_F* pWorldTransform, float* pArea, float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->ComputeArea(pWorldTransform, flatteningTolerance, pArea));
}

// Symbol: ?ComputeLength@CD2DGeometry@@QEBAHAEBUD2D_MATRIX_3X2_F@@AEAMM@Z
extern "C" int MS_ABI impl__ComputeLength_CD2DGeometry__QEBAHAEBUD2D_MATRIX_3X2_F__AEAMM_Z(
    const void* pThis, const D2D1_MATRIX_3X2_F* pWorldTransform, float* pLength, float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->ComputeLength(pWorldTransform, flatteningTolerance, pLength));
}

// Symbol: ?ComputePointAtLength@CD2DGeometry@@QEBAHMAEBUD2D_MATRIX_3X2_F@@AEAVCD2DPointF@@1M@Z
extern "C" int MS_ABI impl__ComputePointAtLength_CD2DGeometry__QEBAHMAEBUD2D_MATRIX_3X2_F__AEAVCD2DPointF__1M_Z(
    const void* pThis, float length, const D2D1_MATRIX_3X2_F* pWorldTransform, void* pPoint,
    void* pUnitTangentVector, float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->ComputePointAtLength(
        length, pWorldTransform, flatteningTolerance, static_cast<D2D1_POINT_2F*>(pPoint),
        static_cast<D2D1_POINT_2F*>(pUnitTangentVector)));
}

// Symbol: ?Destroy@CD2DGeometry@@UEAAXXZ
extern "C" void MS_ABI impl__Destroy_CD2DGeometry__UEAAXXZ(void* pThis) {
    if (pThis) static_cast<CD2DGeometry*>(pThis)->CD2DGeometry::Destroy();
}

// Symbol: ?Detach@CD2DGeometry@@QEAAPEAUID2D1Geometry@@XZ
extern "C" ID2D1Geometry* MS_ABI impl__Detach_CD2DGeometry__QEAAPEAUID2D1Geometry__XZ(void* pThis) {
    if (!pThis) return nullptr;
    auto* object = static_cast<CD2DGeometry*>(pThis);
    ID2D1Geometry* detached = object->m_pGeometry;
    object->m_pGeometry = nullptr;
    return detached;
}

// Symbol: ?FillContainsPoint@CD2DGeometry@@QEBAHVCD2DPointF@@AEBUD2D_MATRIX_3X2_F@@PEAHM@Z
extern "C" int MS_ABI impl__FillContainsPoint_CD2DGeometry__QEBAHVCD2DPointF__AEBUD2D_MATRIX_3X2_F__PEAHM_Z(
    const void* pThis, unsigned long long point, const D2D1_MATRIX_3X2_F* pWorldTransform, BOOL* pContains,
    float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->FillContainsPoint(
        PointFromBits(point), pWorldTransform, flatteningTolerance, pContains));
}

// Symbol: ?GetBounds@CD2DGeometry@@QEBAHAEBUD2D_MATRIX_3X2_F@@AEAVCD2DRectF@@@Z
extern "C" int MS_ABI impl__GetBounds_CD2DGeometry__QEBAHAEBUD2D_MATRIX_3X2_F__AEAVCD2DRectF___Z(
    const void* pThis, const D2D1_MATRIX_3X2_F* pWorldTransform, void* pBounds) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->GetBounds(pWorldTransform, static_cast<D2D1_RECT_F*>(pBounds)));
}

// Symbol: ?GetWidenedBounds@CD2DGeometry@@QEBAHMPEAUID2D1StrokeStyle@@AEBUD2D_MATRIX_3X2_F@@AEAVCD2DRectF@@M@Z
extern "C" int MS_ABI impl__GetWidenedBounds_CD2DGeometry__QEBAHMPEAUID2D1StrokeStyle__AEBUD2D_MATRIX_3X2_F__AEAVCD2DRectF__M_Z(
    const void* pThis, float strokeWidth, ID2D1StrokeStyle* pStrokeStyle, const D2D1_MATRIX_3X2_F* pWorldTransform,
    void* pBounds, float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->GetWidenedBounds(
        strokeWidth, pStrokeStyle, pWorldTransform, flatteningTolerance, static_cast<D2D1_RECT_F*>(pBounds)));
}

// Symbol: ?Outline@CD2DGeometry@@QEBAHAEBUD2D_MATRIX_3X2_F@@PEAUID2D1SimplifiedGeometrySink@@M@Z
extern "C" int MS_ABI impl__Outline_CD2DGeometry__QEBAHAEBUD2D_MATRIX_3X2_F__PEAUID2D1SimplifiedGeometrySink__M_Z(
    const void* pThis, const D2D1_MATRIX_3X2_F* pWorldTransform, ID2D1SimplifiedGeometrySink* pGeometrySink,
    float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->Outline(pWorldTransform, flatteningTolerance, pGeometrySink));
}

// Symbol: ?Simplify@CD2DGeometry@@QEBAHW4D2D1_GEOMETRY_SIMPLIFICATION_OPTION@@AEBUD2D_MATRIX_3X2_F@@PEAUID2D1SimplifiedGeometrySink@@M@Z
extern "C" int MS_ABI impl__Simplify_CD2DGeometry__QEBAHW4D2D1_GEOMETRY_SIMPLIFICATION_OPTION__AEBUD2D_MATRIX_3X2_F__PEAUID2D1SimplifiedGeometrySink__M_Z(
    const void* pThis, D2D1_GEOMETRY_SIMPLIFICATION_OPTION simplificationOption,
    const D2D1_MATRIX_3X2_F* pWorldTransform, ID2D1SimplifiedGeometrySink* pGeometrySink,
    float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->Simplify(
        simplificationOption, pWorldTransform, flatteningTolerance, pGeometrySink));
}

// Symbol: ?StrokeContainsPoint@CD2DGeometry@@QEBAHVCD2DPointF@@MPEAUID2D1StrokeStyle@@AEBUD2D_MATRIX_3X2_F@@PEAHM@Z
extern "C" int MS_ABI impl__StrokeContainsPoint_CD2DGeometry__QEBAHVCD2DPointF__MPEAUID2D1StrokeStyle__AEBUD2D_MATRIX_3X2_F__PEAHM_Z(
    const void* pThis, unsigned long long point, float strokeWidth, ID2D1StrokeStyle* pStrokeStyle,
    const D2D1_MATRIX_3X2_F* pWorldTransform, BOOL* pContains, float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->StrokeContainsPoint(
        PointFromBits(point), strokeWidth, pStrokeStyle, pWorldTransform, flatteningTolerance, pContains));
}

// Symbol: ?Tessellate@CD2DGeometry@@QEBAHAEBUD2D_MATRIX_3X2_F@@PEAUID2D1TessellationSink@@M@Z
extern "C" int MS_ABI impl__Tessellate_CD2DGeometry__QEBAHAEBUD2D_MATRIX_3X2_F__PEAUID2D1TessellationSink__M_Z(
    const void* pThis, const D2D1_MATRIX_3X2_F* pWorldTransform, ID2D1TessellationSink* pTessellationSink,
    float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->Tessellate(pWorldTransform, flatteningTolerance, pTessellationSink));
}

// Symbol: ?Widen@CD2DGeometry@@QEBAHMPEAUID2D1StrokeStyle@@AEBUD2D_MATRIX_3X2_F@@PEAUID2D1SimplifiedGeometrySink@@M@Z
extern "C" int MS_ABI impl__Widen_CD2DGeometry__QEBAHMPEAUID2D1StrokeStyle__AEBUD2D_MATRIX_3X2_F__PEAUID2D1SimplifiedGeometrySink__M_Z(
    const void* pThis, float strokeWidth, ID2D1StrokeStyle* pStrokeStyle, const D2D1_MATRIX_3X2_F* pWorldTransform,
    ID2D1SimplifiedGeometrySink* pGeometrySink, float flatteningTolerance) {
    ID2D1Geometry* geometry = GeometryOf(pThis);
    return geometry && SUCCEEDED(geometry->Widen(
        strokeWidth, pStrokeStyle, pWorldTransform, flatteningTolerance, pGeometrySink));
}

namespace {
std::atomic<void*> geometryConstructorVtable{nullptr};
struct GeometryVtableProbe : CD2DGeometry {
    GeometryVtableProbe() : CD2DGeometry(nullptr, FALSE) {}
    HRESULT Create(CRenderTarget*) override { std::abort(); }
};
}
CD2DGeometry::CD2DGeometry(CRenderTarget* parent, BOOL autoDestroy)
    : CD2DResource(parent, autoDestroy), m_pGeometry(nullptr) {
    geometryConstructorVtable.store(*reinterpret_cast<void**>(this), std::memory_order_relaxed);
}
CD2DGeometry::~CD2DGeometry() { CD2DGeometry::Destroy(); }
void CD2DGeometry::Destroy() {
    auto* released = m_pGeometry;
    m_pGeometry = nullptr;
    if (released) released->Release();
}
void* CD2DGeometry::ConstructorVtable() {
    static void* const table = [] {
        GeometryVtableProbe probe;
        return geometryConstructorVtable.load(std::memory_order_relaxed);
    }();
    return table;
}
