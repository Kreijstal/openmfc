#include "detail/RichEditObject.h"

// Symbol: ??0CReObject@@QEAA@XZ
CReObject::CReObject() : REOBJECT{} {
    cbStruct = sizeof(REOBJECT);
}

// Symbol: ??0CReObject@@QEAA@PEAVCRichEditCntrItem@@@Z
CReObject::CReObject(CRichEditCntrItem* item) : CReObject() {
    if (!item) return;
    item->GetClassID(&clsid);
    poleobj = item->m_lpObject;
    pstg = item->m_lpStorage;
    polesite = item->m_lpClientSite;
    if (poleobj) poleobj->AddRef();
    if (pstg) pstg->AddRef();
    if (polesite) polesite->AddRef();
    dvaspect = item->m_nDrawAspect;
    dwFlags = REO_RESIZABLE;
}

// Symbol: ??1CReObject@@QEAA@XZ
CReObject::~CReObject() {
    if (poleobj) poleobj->Release();
    if (pstg) pstg->Release();
    if (polesite) polesite->Release();
}
