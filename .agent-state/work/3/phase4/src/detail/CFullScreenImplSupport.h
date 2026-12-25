#pragma once
// Shared internals of the former global_cfullscreenimpl.cpp translation unit.
// Definitions live in detail/CFullScreenImplSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace cfullscreenimpl {} } }
using namespace openmfc::detail::cfullscreenimpl;
#include "openmfc/afxframeimpl.h"
#include <cstddef>
#include <unordered_map>
#include <vector>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif


// CWnd::m_hWnd lives at offset 64 for every CWnd-derived object (CFrameWnd).
namespace openmfc { namespace detail { namespace cfullscreenimpl {
HWND FrameHwnd(void* pFrame);
} } }

namespace openmfc { namespace detail { namespace cfullscreenimpl {
LONG RcW(const RECT& r);
} } }
namespace openmfc { namespace detail { namespace cfullscreenimpl {
LONG RcH(const RECT& r);
} } }
namespace openmfc { namespace detail { namespace cfullscreenimpl {
bool IsRectMatch(RECT child, RECT whole);
} } }

// Forward decls of the exported thunks used from the vtable / cross-calls.
extern "C" void MS_ABI impl___1CFullScreenImpl__UEAA_XZ(void* pThis);

namespace openmfc { namespace detail { namespace cfullscreenimpl {
void* MS_ABI vdtor_Cfullscreenimpl(void* p, unsigned f);
} } }

namespace openmfc { namespace detail { namespace cfullscreenimpl {
extern void* const g_CFullScreenImpl_vtbl[1];
} } }

namespace openmfc { namespace detail { namespace cfullscreenimpl {
struct FullScreenPaneState
{
    HMENU menu = nullptr;
    bool menuStored = false;
    std::vector<HWND> hiddenBars;
};
} } }

namespace openmfc { namespace detail { namespace cfullscreenimpl {
extern std::unordered_map<void*, FullScreenPaneState> g_fullScreenState;
} } }

namespace openmfc { namespace detail { namespace cfullscreenimpl {
struct HidePanesContext
{
    HWND frame;
    FullScreenPaneState* state;
};
} } }

namespace openmfc { namespace detail { namespace cfullscreenimpl {
BOOL CALLBACK HidePanesEnumProc(HWND child, LPARAM lp);
} } }


// ---------------------------------------------------------------------------







