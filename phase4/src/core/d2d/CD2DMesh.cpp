// CD2DMesh: a triangle mesh of a render target.

#include "detail/D2DResourceSupport.h"
#include <new>

// Symbol: ??0CD2DMesh@@QEAA@PEAVCRenderTarget@@H@Z
extern "C" void* MS_ABI impl___0CD2DMesh__QEAA_PEAVCRenderTarget__H_Z(void* pThis, void* pRenderTarget, int bAutoDestroy) {
    return pThis ? new (pThis) CD2DMesh(static_cast<CRenderTarget*>(pRenderTarget), bAutoDestroy) : nullptr;
}
// Symbol: ??1CD2DMesh@@UEAA@XZ
extern "C" void MS_ABI impl___1CD2DMesh__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CD2DMesh*>(pThis)->CD2DMesh::~CD2DMesh();
}
// Symbol: ?Attach@CD2DMesh@@QEAAXPEAUID2D1Mesh@@@Z
extern "C" void MS_ABI impl__Attach_CD2DMesh__QEAAXPEAUID2D1Mesh___Z(void* pThis, ID2D1Mesh* pResource) {
    if (pThis) static_cast<CD2DMesh*>(pThis)->m_pMesh = pResource;
}

// Symbol: ?Create@CD2DMesh@@UEAAJPEAVCRenderTarget@@@Z
extern "C" long MS_ABI impl__Create_CD2DMesh__UEAAJPEAVCRenderTarget___Z(void* pThis, void* pRenderTarget) {
    return pThis ? static_cast<CD2DMesh*>(pThis)->CD2DMesh::Create(static_cast<CRenderTarget*>(pRenderTarget)) : E_FAIL;
}

// Symbol: ?Destroy@CD2DMesh@@UEAAXXZ
extern "C" void MS_ABI impl__Destroy_CD2DMesh__UEAAXXZ(void* pThis) {
    if (pThis) static_cast<CD2DMesh*>(pThis)->CD2DMesh::Destroy();
}

// Symbol: ?Detach@CD2DMesh@@QEAAPEAUID2D1Mesh@@XZ
extern "C" ID2D1Mesh* MS_ABI impl__Detach_CD2DMesh__QEAAPEAUID2D1Mesh__XZ(void* pThis) {
    if (!pThis) return nullptr;
    auto* object = static_cast<CD2DMesh*>(pThis);
    ID2D1Mesh* detached = object->m_pMesh;
    object->m_pMesh = nullptr;
    return detached;
}

// Symbol: ?Open@CD2DMesh@@QEAAPEAUID2D1TessellationSink@@XZ
extern "C" ID2D1TessellationSink* MS_ABI impl__Open_CD2DMesh__QEAAPEAUID2D1TessellationSink__XZ(void* pThis) {
    auto* mesh = pThis ? static_cast<CD2DMesh*>(pThis)->m_pMesh : nullptr;
    ID2D1TessellationSink* sink = nullptr;
    return mesh && SUCCEEDED(mesh->Open(&sink)) ? sink : nullptr;
}

CD2DMesh::CD2DMesh(CRenderTarget* parent, BOOL autoDestroy)
    : CD2DResource(parent, autoDestroy), m_pMesh(nullptr) {}
CD2DMesh::~CD2DMesh() { CD2DMesh::Destroy(); }
HRESULT CD2DMesh::Create(CRenderTarget* parent) {
    if (!parent || !parent->IsValid() || m_pMesh) return E_FAIL;
    ID2D1Mesh* mesh = nullptr;
    const HRESULT result = parent->GetRenderTarget()->CreateMesh(&mesh);
    if (SUCCEEDED(result)) m_pMesh = mesh;
    return result;
}
void CD2DMesh::Destroy() {
    auto* released = m_pMesh;
    m_pMesh = nullptr;
    if (released) released->Release();
}
