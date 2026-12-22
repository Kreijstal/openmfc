#pragma once

#include "openmfc/afxole.h"
#include <cstring>

extern "C" void AFXAPI impl__AfxEnableControlContainer__YAXPEAVCOccManager___Z(void*);

namespace openmfc::dhtml {
// The map dispatcher passes the target in RCX to these x64 member thunks.
template<class Function> AFX_PMSG Handler(Function method) {
    static_assert(sizeof(method) == sizeof(AFX_PMSG));
    AFX_PMSG value;
    std::memcpy(&value, &method, sizeof(value));
    return value;
}

void Navigate(IWebBrowser2* browser, LPCWSTR url, DWORD flags, LPCWSTR target, LPCWSTR headers,
              const void* data, DWORD size, bool secondVersion = false);
COleControlSite* NewViewSite(COleControlContainer* container);
COleControlSite* NewDialogSite(COleControlContainer* container, CDHtmlDialog* dialog);
}
