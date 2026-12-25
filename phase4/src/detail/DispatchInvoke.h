#pragma once
// IDispatch::Invoke with C++ arguments, for COleDispatchDriver and the controls in a container.
#include "openmfc/afxdisp.h"

namespace openmfc::detail {
// The bytes of types are the variant types of the arguments (VTS_ macros of afxdisp.h). The result is
// converted to the type and stored as the C++ type that belongs to it, a string as CString. Throws
// COleException or COleDispatchException.
void InvokeDispatch(IDispatch* object, DISPID id, WORD flags, VARTYPE type, void* value,
                    const BYTE* types, va_list list);
}
