// CObject — OpenMFC implementation.
// Sources: cobject_impl.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CRuntimeClassSupport.h"

// Native runtime metadata access lives in CObjectMetadata.cpp.
// Symbol: ?IsSerializable@CObject@@QEBAHXZ
extern "C" int MS_ABI impl__IsSerializable_CObject__QEBAHXZ(
    const CObject* pThis
) {
    return pThis->GetRuntimeClass()->m_wSchema != 0xFFFF;
}
