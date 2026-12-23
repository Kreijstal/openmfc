// CD2DPathGeometry: a geometry that a sink describes.

#include "detail/D2DResourceSupport.h"
#include "detail/D2DFactorySupport.h"
#include <new>

namespace {

ID2D1PathGeometry* PathOf(const void* wrapper) {
    return wrapper ? static_cast<const CD2DPathGeometry*>(wrapper)->m_pPathGeometry : nullptr;
}

} // namespace

// Symbol: ??0CD2DPathGeometry@@QEAA@PEAVCRenderTarget@@H@Z
extern "C" void* MS_ABI impl___0CD2DPathGeometry__QEAA_PEAVCRenderTarget__H_Z(void* pThis, void* pRenderTarget, int bAutoDestroy) {
    return pThis ? new (pThis) CD2DPathGeometry(static_cast<CRenderTarget*>(pRenderTarget), bAutoDestroy) : nullptr;
}
// Symbol: ?Attach@CD2DPathGeometry@@QEAAXPEAUID2D1PathGeometry@@@Z
extern "C" void MS_ABI impl__Attach_CD2DPathGeometry__QEAAXPEAUID2D1PathGeometry___Z(void* pThis, ID2D1PathGeometry* pResource) {
    if (!pThis) return;
    auto* object = static_cast<CD2DPathGeometry*>(pThis);
    object->m_pPathGeometry = pResource;
    object->m_pGeometry = pResource;
}

// Symbol: ?Create@CD2DPathGeometry@@UEAAJPEAVCRenderTarget@@@Z
extern "C" long MS_ABI impl__Create_CD2DPathGeometry__UEAAJPEAVCRenderTarget___Z(void* pThis, void* pRenderTarget) {
    return pThis ? static_cast<CD2DPathGeometry*>(pThis)->CD2DPathGeometry::Create(static_cast<CRenderTarget*>(pRenderTarget)) : E_FAIL;
}

// Symbol: ?Destroy@CD2DPathGeometry@@UEAAXXZ
extern "C" void MS_ABI impl__Destroy_CD2DPathGeometry__UEAAXXZ(void* pThis) {
    if (pThis) static_cast<CD2DPathGeometry*>(pThis)->CD2DPathGeometry::Destroy();
}

// Symbol: ?Detach@CD2DPathGeometry@@QEAAPEAUID2D1PathGeometry@@XZ
extern "C" ID2D1PathGeometry* MS_ABI impl__Detach_CD2DPathGeometry__QEAAPEAUID2D1PathGeometry__XZ(void* pThis) {
    if (!pThis) return nullptr;
    auto* object = static_cast<CD2DPathGeometry*>(pThis);
    ID2D1PathGeometry* detached = object->m_pPathGeometry;
    object->m_pPathGeometry = nullptr;
    object->m_pGeometry = nullptr;
    return detached;
}

// Symbol: ?GetFigureCount@CD2DPathGeometry@@QEBAHXZ
extern "C" int MS_ABI impl__GetFigureCount_CD2DPathGeometry__QEBAHXZ(const void* pThis) {
    ID2D1PathGeometry* path = PathOf(pThis);
    UINT32 count = static_cast<UINT32>(-1);
    if (path) path->GetFigureCount(&count);
    return static_cast<int>(count);
}

// Symbol: ?GetSegmentCount@CD2DPathGeometry@@QEBAHXZ
extern "C" int MS_ABI impl__GetSegmentCount_CD2DPathGeometry__QEBAHXZ(const void* pThis) {
    ID2D1PathGeometry* path = PathOf(pThis);
    UINT32 count = static_cast<UINT32>(-1);
    if (path) path->GetSegmentCount(&count);
    return static_cast<int>(count);
}

// Symbol: ?Open@CD2DPathGeometry@@QEAAPEAUID2D1GeometrySink@@XZ
extern "C" ID2D1GeometrySink* MS_ABI impl__Open_CD2DPathGeometry__QEAAPEAUID2D1GeometrySink__XZ(void* pThis) {
    ID2D1PathGeometry* path = PathOf(pThis);
    ID2D1GeometrySink* sink = nullptr;
    return path && SUCCEEDED(path->Open(&sink)) ? sink : nullptr;
}

// Symbol: ?Stream@CD2DPathGeometry@@QEAAHPEAUID2D1GeometrySink@@@Z
extern "C" int MS_ABI impl__Stream_CD2DPathGeometry__QEAAHPEAUID2D1GeometrySink___Z(void* pThis, ID2D1GeometrySink* pGeometrySink) {
    ID2D1PathGeometry* path = PathOf(pThis);
    return path && SUCCEEDED(path->Stream(pGeometrySink));
}

CD2DPathGeometry::CD2DPathGeometry(CRenderTarget* parent, BOOL autoDestroy)
    : CD2DGeometry(parent, autoDestroy), m_pPathGeometry(nullptr) {}
HRESULT CD2DPathGeometry::Create(CRenderTarget*) {
    // Geometries belong to the factory, so no render target is necessary.
    if (m_pPathGeometry) return E_FAIL;
    ID2D1Factory* factory = OpenMfcD2DState().GetDirect2dFactory();
    if (!factory) return E_FAIL;
    ID2D1PathGeometry* path = nullptr;
    const HRESULT result = factory->CreatePathGeometry(&path);
    if (FAILED(result)) return result;
    m_pPathGeometry = path;
    m_pGeometry = path;
    return result;
}
void CD2DPathGeometry::Destroy() {
    // Both fields alias one owned reference. Clearing the base alias also
    // prevents a failed recreation from leaving a dangling geometry pointer.
    auto* path = m_pPathGeometry;
    m_pPathGeometry = nullptr;
    m_pGeometry = nullptr;
    if (path) path->Release();
}
