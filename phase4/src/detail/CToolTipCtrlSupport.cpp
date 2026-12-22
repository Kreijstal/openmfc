#include "CToolTipCtrlSupport.h"

namespace openmfc::detail::ctooltipctrl {

void FillToolInfo(TOOLINFOW* info, CWnd* window, UINT_PTR id) {
    // MFC receives both the V2 and full SDK structs. Only write the V2 portion.
    static_assert(ToolInfoSize == 0x40);
    ZeroMemory(info, ToolInfoSize);
    info->cbSize = ToolInfoSize;
    HWND handle = window ? window->GetSafeHwnd() : nullptr;
    info->hwnd = id ? handle : ::GetParent(handle);
    info->uFlags = id ? 0 : TTF_IDISHWND;
    info->uId = id ? id : reinterpret_cast<UINT_PTR>(handle);
}

CRuntimeClass g_classCToolTipCtrl = {
    "CToolTipCtrl",
    sizeof(CToolTipCtrl),
    0xFFFF,
    nullptr,
    CWnd::GetThisClass,   // m_pfnGetBaseClass
    nullptr,              // m_pNextClass
    nullptr               // m_pClassInit
};
}  // namespace openmfc::detail::ctooltipctrl
