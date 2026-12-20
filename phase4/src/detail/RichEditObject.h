#pragma once
#include "openmfc/afxole.h"
#include <richedit.h>
#include <richole.h>

// REOBJECT owns the three interface references returned by GetObject.
// This wrapper is also used on the stack by the insertion and cache paths.
class CReObject : public REOBJECT {
public:
    CReObject();
    explicit CReObject(CRichEditCntrItem*);
    ~CReObject();
    CReObject(const CReObject&) = delete;
    CReObject& operator=(const CReObject&) = delete;
};
static_assert(sizeof(CReObject) == 0x48);
