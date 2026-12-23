// CD2DLayer: an off-screen layer of a render target.

#include "detail/D2DResourceSupport.h"
#include <new>

// Symbol: ??0CD2DLayer@@QEAA@PEAVCRenderTarget@@H@Z
extern "C" void* MS_ABI impl___0CD2DLayer__QEAA_PEAVCRenderTarget__H_Z(void* pThis, void* pRenderTarget, int bAutoDestroy) {
    return pThis ? new (pThis) CD2DLayer(static_cast<CRenderTarget*>(pRenderTarget), bAutoDestroy) : nullptr;
}
// Symbol: ??1CD2DLayer@@UEAA@XZ
extern "C" void MS_ABI impl___1CD2DLayer__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CD2DLayer*>(pThis)->CD2DLayer::~CD2DLayer();
}
// Symbol: ?Attach@CD2DLayer@@QEAAXPEAUID2D1Layer@@@Z
extern "C" void MS_ABI impl__Attach_CD2DLayer__QEAAXPEAUID2D1Layer___Z(void* pThis, void* pResource) {
    if (pThis) static_cast<CD2DLayer*>(pThis)->m_pLayer = static_cast<ID2D1Layer*>(pResource);
}

// Symbol: ?Create@CD2DLayer@@UEAAJPEAVCRenderTarget@@@Z
extern "C" long MS_ABI impl__Create_CD2DLayer__UEAAJPEAVCRenderTarget___Z(void* pThis, void* pRenderTarget) {
    return pThis ? static_cast<CD2DLayer*>(pThis)->CD2DLayer::Create(static_cast<CRenderTarget*>(pRenderTarget)) : E_FAIL;
}

// Symbol: ?Destroy@CD2DLayer@@UEAAXXZ
extern "C" void MS_ABI impl__Destroy_CD2DLayer__UEAAXXZ(void* pThis) {
    if (pThis) static_cast<CD2DLayer*>(pThis)->CD2DLayer::Destroy();
}

// Symbol: ?Detach@CD2DLayer@@QEAAPEAUID2D1Layer@@XZ
extern "C" void* MS_ABI impl__Detach_CD2DLayer__QEAAPEAUID2D1Layer__XZ(void* pThis) {
    if (!pThis) return nullptr;
    auto* object = static_cast<CD2DLayer*>(pThis);
    ID2D1Layer* detached = object->m_pLayer;
    object->m_pLayer = nullptr;
    return detached;
}

// Symbol: ?GetSize@CD2DLayer@@QEBA?AVCD2DSizeF@@XZ
extern "C" void* MS_ABI impl__GetSize_CD2DLayer__QEBA_AVCD2DSizeF__XZ(const void* pThis, void* pRet) {
    auto* layer = pThis ? static_cast<const CD2DLayer*>(pThis)->m_pLayer : nullptr;
    return new (pRet) D2D1_SIZE_F(layer ? layer->GetSize() : D2D1_SIZE_F{});
}

CD2DLayer::CD2DLayer(CRenderTarget* parent, BOOL autoDestroy)
    : CD2DResource(parent, autoDestroy), m_pLayer(nullptr) {}
CD2DLayer::~CD2DLayer() { CD2DLayer::Destroy(); }
HRESULT CD2DLayer::Create(CRenderTarget* parent) {
    if (!parent || !parent->IsValid() || m_pLayer) return E_FAIL;
    ID2D1Layer* layer = nullptr;
    const HRESULT result = parent->GetRenderTarget()->CreateLayer(&layer);
    if (SUCCEEDED(result)) m_pLayer = layer;
    return result;
}
void CD2DLayer::Destroy() {
    auto* released = m_pLayer;
    m_pLayer = nullptr;
    if (released) released->Release();
}
