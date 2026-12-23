// CD2DGeometrySink: writes the figures of a path geometry.
#include "detail/D2DResourceSupport.h"
#include <cstring>
#include <new>

extern "C" ID2D1GeometrySink* MS_ABI impl__Open_CD2DPathGeometry__QEAAPEAUID2D1GeometrySink__XZ(void* pPathGeometry);

// afxrendertarget.h
class CD2DGeometrySink {
public:
    explicit CD2DGeometrySink(ID2D1GeometrySink* sink) : m_pSink(sink) {}
    virtual ~CD2DGeometrySink();
    CD2DGeometrySink(const CD2DGeometrySink&) = delete;
    CD2DGeometrySink& operator=(const CD2DGeometrySink&) = delete;

    ID2D1GeometrySink* m_pSink;
};
static_assert(sizeof(CD2DGeometrySink) == 16, "layout");

CD2DGeometrySink::~CD2DGeometrySink() {
    if (!m_pSink) return;
    // The path is unusable until its sink is closed. Closing it again is harmless.
    m_pSink->Close();
    m_pSink->Release();
    m_pSink = nullptr;
}

namespace {

ID2D1GeometrySink* SinkOf(void* pThis) {
    return pThis ? static_cast<CD2DGeometrySink*>(pThis)->m_pSink : nullptr;
}

// CD2DPointF arguments arrive in one integer register.
D2D1_POINT_2F PointFromBits(unsigned long long bits) {
    D2D1_POINT_2F point;
    static_assert(sizeof(point) == sizeof(bits), "point argument");
    std::memcpy(&point, &bits, sizeof(point));
    return point;
}

} // namespace

// Symbol: ??0CD2DGeometrySink@@QEAA@AEAVCD2DPathGeometry@@@Z
extern "C" void* MS_ABI impl___0CD2DGeometrySink__QEAA_AEAVCD2DPathGeometry___Z(void* pThis, void* pPathGeometry) {
    return pThis ? new (pThis) CD2DGeometrySink(
        pPathGeometry ? impl__Open_CD2DPathGeometry__QEAAPEAUID2D1GeometrySink__XZ(pPathGeometry) : nullptr) : nullptr;
}
// Symbol: ??1CD2DGeometrySink@@UEAA@XZ
extern "C" void MS_ABI impl___1CD2DGeometrySink__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CD2DGeometrySink*>(pThis)->CD2DGeometrySink::~CD2DGeometrySink();
}
// Symbol: ?AddArc@CD2DGeometrySink@@QEAAXAEBUD2D1_ARC_SEGMENT@@@Z
extern "C" void MS_ABI impl__AddArc_CD2DGeometrySink__QEAAXAEBUD2D1_ARC_SEGMENT___Z(void* pThis, const D2D1_ARC_SEGMENT* pArc) {
    if (ID2D1GeometrySink* sink = SinkOf(pThis)) sink->AddArc(pArc);
}

// Symbol: ?AddBezier@CD2DGeometrySink@@QEAAXAEBUD2D1_BEZIER_SEGMENT@@@Z
extern "C" void MS_ABI impl__AddBezier_CD2DGeometrySink__QEAAXAEBUD2D1_BEZIER_SEGMENT___Z(void* pThis, const D2D1_BEZIER_SEGMENT* pBezier) {
    if (ID2D1GeometrySink* sink = SinkOf(pThis)) sink->AddBezier(pBezier);
}

// Symbol: ?AddBeziers@CD2DGeometrySink@@QEAAXAEBV?$CArray@UD2D1_BEZIER_SEGMENT@@U1@@@@Z
extern "C" void MS_ABI impl__AddBeziers_CD2DGeometrySink__QEAAXAEBV__CArray_UD2D1_BEZIER_SEGMENT__U1____Z(void* pThis, const void* pBeziers) {
    ID2D1GeometrySink* sink = SinkOf(pThis);
    if (!sink || !pBeziers) return;
    const auto& array = *static_cast<const CArray<D2D1_BEZIER_SEGMENT, D2D1_BEZIER_SEGMENT>*>(pBeziers);
    sink->AddBeziers(array.GetData(), static_cast<UINT32>(array.GetSize()));
}

// Symbol: ?AddLine@CD2DGeometrySink@@QEAAXVCD2DPointF@@@Z
extern "C" void MS_ABI impl__AddLine_CD2DGeometrySink__QEAAXVCD2DPointF___Z(void* pThis, unsigned long long pointBits) {
    if (ID2D1GeometrySink* sink = SinkOf(pThis)) sink->AddLine(PointFromBits(pointBits));
}

// Symbol: ?AddLines@CD2DGeometrySink@@QEAAXAEBV?$CArray@VCD2DPointF@@V1@@@@Z
extern "C" void MS_ABI impl__AddLines_CD2DGeometrySink__QEAAXAEBV__CArray_VCD2DPointF__V1____Z(void* pThis, const void* pPoints) {
    ID2D1GeometrySink* sink = SinkOf(pThis);
    if (!sink || !pPoints) return;
    const auto& array = *static_cast<const CArray<D2D1_POINT_2F, D2D1_POINT_2F>*>(pPoints);
    sink->AddLines(array.GetData(), static_cast<UINT32>(array.GetSize()));
}

// Symbol: ?AddQuadraticBezier@CD2DGeometrySink@@QEAAXAEBUD2D1_QUADRATIC_BEZIER_SEGMENT@@@Z
extern "C" void MS_ABI impl__AddQuadraticBezier_CD2DGeometrySink__QEAAXAEBUD2D1_QUADRATIC_BEZIER_SEGMENT___Z(void* pThis, const D2D1_QUADRATIC_BEZIER_SEGMENT* pBezier) {
    if (ID2D1GeometrySink* sink = SinkOf(pThis)) sink->AddQuadraticBezier(pBezier);
}

// Symbol: ?AddQuadraticBeziers@CD2DGeometrySink@@QEAAXAEBV?$CArray@UD2D1_QUADRATIC_BEZIER_SEGMENT@@U1@@@@Z
extern "C" void MS_ABI impl__AddQuadraticBeziers_CD2DGeometrySink__QEAAXAEBV__CArray_UD2D1_QUADRATIC_BEZIER_SEGMENT__U1____Z(void* pThis, const void* pBeziers) {
    ID2D1GeometrySink* sink = SinkOf(pThis);
    if (!sink || !pBeziers) return;
    const auto& array = *static_cast<const CArray<D2D1_QUADRATIC_BEZIER_SEGMENT, D2D1_QUADRATIC_BEZIER_SEGMENT>*>(pBeziers);
    sink->AddQuadraticBeziers(array.GetData(), static_cast<UINT32>(array.GetSize()));
}

// Symbol: ?BeginFigure@CD2DGeometrySink@@QEAAXVCD2DPointF@@W4D2D1_FIGURE_BEGIN@@@Z
extern "C" void MS_ABI impl__BeginFigure_CD2DGeometrySink__QEAAXVCD2DPointF__W4D2D1_FIGURE_BEGIN___Z(void* pThis, unsigned long long startPointBits, D2D1_FIGURE_BEGIN figureBegin) {
    if (ID2D1GeometrySink* sink = SinkOf(pThis)) sink->BeginFigure(PointFromBits(startPointBits), figureBegin);
}

// Symbol: ?Close@CD2DGeometrySink@@QEAAHXZ
extern "C" int MS_ABI impl__Close_CD2DGeometrySink__QEAAHXZ(void* pThis) {
    ID2D1GeometrySink* sink = SinkOf(pThis);
    return sink && SUCCEEDED(sink->Close());
}

// Symbol: ?EndFigure@CD2DGeometrySink@@QEAAXW4D2D1_FIGURE_END@@@Z
extern "C" void MS_ABI impl__EndFigure_CD2DGeometrySink__QEAAXW4D2D1_FIGURE_END___Z(void* pThis, D2D1_FIGURE_END figureEnd) {
    if (ID2D1GeometrySink* sink = SinkOf(pThis)) sink->EndFigure(figureEnd);
}

// Symbol: ?SetFillMode@CD2DGeometrySink@@QEAAXW4D2D1_FILL_MODE@@@Z
extern "C" void MS_ABI impl__SetFillMode_CD2DGeometrySink__QEAAXW4D2D1_FILL_MODE___Z(void* pThis, D2D1_FILL_MODE fillMode) {
    if (ID2D1GeometrySink* sink = SinkOf(pThis)) sink->SetFillMode(fillMode);
}

// Symbol: ?SetSegmentFlags@CD2DGeometrySink@@QEAAXW4D2D1_PATH_SEGMENT@@@Z
extern "C" void MS_ABI impl__SetSegmentFlags_CD2DGeometrySink__QEAAXW4D2D1_PATH_SEGMENT___Z(void* pThis, D2D1_PATH_SEGMENT vertexFlags) {
    if (ID2D1GeometrySink* sink = SinkOf(pThis)) sink->SetSegmentFlags(vertexFlags);
}
