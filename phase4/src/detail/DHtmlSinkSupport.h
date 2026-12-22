#pragma once

#include <windows.h>
#include <oaidl.h>

class CDHtmlEventSink;

namespace openmfc::dhtml {
HRESULT AdviseElement(CDHtmlEventSink* handler, IDispatch* element, void** sink);
void DestroyElementSink(void* sink);
IUnknown* ElementIdentity(void* sink);
void* AdviseControl(CDHtmlEventSink* handler, IDispatch* control, LPCWSTR name, UINT_PTR adjust);
void DestroyControlSink(void* sink);
LPCWSTR ControlName(void* sink);
}
