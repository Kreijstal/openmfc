// CReObject — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"
#include <richole.h>

extern "C" void MS_ABI impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(
    const COleClientItem*, GUID*);

// Retail constructor 0x283280 writes the SDK REOBJECT representation.
static_assert(sizeof(REOBJECT) == 0x48, "retail CReObject size");
static_assert(offsetof(REOBJECT, clsid) == 0x08, "retail class ID");
static_assert(offsetof(REOBJECT, poleobj) == 0x18, "retail object");
static_assert(offsetof(REOBJECT, pstg) == 0x20, "retail storage");
static_assert(offsetof(REOBJECT, polesite) == 0x28, "retail client site");
static_assert(offsetof(REOBJECT, sizel) == 0x30, "retail size");
static_assert(offsetof(REOBJECT, dvaspect) == 0x38, "retail aspect");
static_assert(offsetof(REOBJECT, dwFlags) == 0x3c, "retail flags");
static_assert(offsetof(REOBJECT, dwUser) == 0x40, "retail user data");

// Symbol: ??0CReObject@@QEAA@PEAVCRichEditCntrItem@@@Z
extern "C" void* MS_ABI impl___0CReObject__QEAA_PEAVCRichEditCntrItem___Z(void* pThis, void* pItem) {
    // mfc140u RVA 0x283280. cp and trailing padding are left untouched.
    auto* object = static_cast<REOBJECT*>(pThis);
    auto* item = static_cast<CRichEditCntrItem*>(pItem);
    object->cbStruct = sizeof(REOBJECT);
    impl__GetClassID_COleClientItem__QEBAXPEAU_GUID___Z(item, &object->clsid);
    object->poleobj = item->m_lpObject;
    object->pstg = item->m_lpStorage;
    object->polesite = item->m_lpClientSite;
    object->poleobj->AddRef();
    object->pstg->AddRef();
    object->polesite->AddRef();
    object->sizel = {};
    object->dvaspect = item->m_nDrawAspect;
    object->dwFlags = 1;
    object->dwUser = 0;
    return pThis;
}
// Symbol: ??0CReObject@@QEAA@XZ
extern "C" void* MS_ABI impl___0CReObject__QEAA_XZ(void* pThis) {
    // mfc140u RVA 0x283250.
    auto* object = static_cast<REOBJECT*>(pThis);
    object->cbStruct = sizeof(REOBJECT);
    memset(static_cast<char*>(pThis) + sizeof(DWORD), 0, sizeof(REOBJECT) - sizeof(DWORD));
    return pThis;
}
// Symbol: ??1CReObject@@QEAA@XZ
extern "C" void MS_ABI impl___1CReObject__QEAA_XZ(void* pThis) {
    // mfc140u RVA 0x283310: release each borrowed interface in field order.
    auto* object = static_cast<REOBJECT*>(pThis);
    if (object->poleobj) object->poleobj->Release();
    if (object->pstg) object->pstg->Release();
    if (object->polesite) object->polesite->Release();
}
