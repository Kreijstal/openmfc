#pragma once
// Shared popup-menu thunks and native object type.
namespace openmfc { namespace detail { namespace cmfcpopupmenu {} } }
using namespace openmfc::detail::cmfcpopupmenu;
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <windows.h>

#include <cstddef>
#include <cstdint>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

// CFrameWnd::OnCmdMsg (frame_font_exports.cpp / global_core-frames-1_impl.cpp);
// the sibling declaration uses void* for the trailing pointers, which is the
// same MS x64 ABI as the AFX_CMDHANDLERINFO* definition.
extern "C" int MS_ABI impl__OnCmdMsg_CFrameWnd__UEAAHIHPEAXPEAUAFX_CMDHANDLERINFO___Z(
    void* pThis, unsigned int nID, int nCode, void* pExtra, void* pHandlerInfo);
// CFrameWnd::OnCreateHelper (thunks.cpp -> wincore.cpp member).
extern "C" int MS_ABI impl__OnCreateHelper_CFrameWnd__IEAAHPEAUtagCREATESTRUCTW__PEAUCCreateContext___Z(
    CFrameWnd* pThis, CREATESTRUCTW* pCreateStruct, CCreateContext* pContext);
// CMFCPopupMenu::m_bForceMenuFocus class static (feature_static_data.cpp,
// retail 0x1803be35c).
extern "C" std::int32_t impl__m_bForceMenuFocus_CMFCPopupMenu__1HA;


namespace openmfc::detail::cmfcpopupmenu {
using PopupMenu = CMFCPopupMenu;
using OnCmdMsgFn = int (MS_ABI *)(void*, unsigned int, int, void*, void*);
enum { VT_ONCMDMSG_SLOT = 5 };
}
