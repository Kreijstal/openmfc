#include "CRichEditDocSupport.h"

IMPLEMENT_DYNAMIC(CRichEditDoc, COleServerDoc)
extern "C" CObject* __cdecl impl__CreateObject_CRichEditCntrItem__SAPEAVCObject__XZ();
CRuntimeClass* AFXAPI CRichEditCntrItem::_GetBaseClass() { return COleClientItem::GetThisClass(); }
CRuntimeClass CRichEditCntrItem::classCRichEditCntrItem = { "CRichEditCntrItem", sizeof(CRichEditCntrItem), 0,
    &impl__CreateObject_CRichEditCntrItem__SAPEAVCObject__XZ, &CRichEditCntrItem::_GetBaseClass, nullptr, nullptr };
