#pragma once

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxole.h"
#include <commctrl.h>

#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif

class CToolInfo : public TOOLINFOW {
public:
    wchar_t szText[256];
};

namespace openmfc::detail::ctooltipctrl {
constexpr UINT ToolInfoSize = offsetof(TOOLINFOW, lpReserved);
void FillToolInfo(TOOLINFOW* info, CWnd* window, UINT_PTR id);
extern CRuntimeClass g_classCToolTipCtrl;
}
