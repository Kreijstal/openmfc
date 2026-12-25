#pragma once
// The exported class CWindowlessDC, which the public headers do not declare: a DC lent by the site of
// a windowless control. Its origin is at the control until the DC is given back.
#include "openmfc/afxwin.h"

extern "C" CRuntimeClass* AFXAPI impl__GetThisClass_CWindowlessDC__SAPEAUCRuntimeClass__XZ();

namespace openmfc::detail {
class WindowlessDC : public CDC {
public:
    WindowlessDC(HDC dc, POINT origin) {
        // Not in the map of handles: the site may have an object for the DC itself.
        SetOutputDC(dc);
        SetAttribDC(dc);
        ::OffsetViewportOrgEx(dc, origin.x, origin.y, &siteOrigin_);
    }
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CWindowlessDC__SAPEAUCRuntimeClass__XZ(); }

    HDC Detach() {
        const HDC dc = CDC::Detach();
        ::SetViewportOrgEx(dc, siteOrigin_.x, siteOrigin_.y, nullptr);
        return dc;
    }

private:
    POINT siteOrigin_{};
};
}
