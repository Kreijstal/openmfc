#pragma once
// Shared internals of the former sockcore.cpp translation unit.
// Definitions live in detail/SockcoreSupport.cpp, so file-scope state keeps a
// single instance across the classes this unit was split into.
namespace openmfc { namespace detail { namespace sockcore {} } }
using namespace openmfc::detail::sockcore;
// Socket Implementation
// Provides MFC wrappers around WinSock2 API
//
// All exports use MSVC ABI via extern "C" + .def aliasing.
// impl_xxx functions are the exported names as mapped in openmfc.def.

#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"
#include "openmfc/afxsock.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <cstring>
#include <deque>
#include <map>
#include <mutex>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

namespace openmfc::detail::sockcore {
constexpr UINT kSocketNotifyMessage = 0x0373;
constexpr UINT kSocketDeadMessage = 0x0374;
struct AuxSocketMessage {
    UINT message;
    SOCKET socket;
    LPARAM lParam;
};
struct SocketState {
    HWND window = nullptr;
    std::map<SOCKET, CAsyncSocket*> live;
    std::map<SOCKET, CAsyncSocket*> dead;
    std::deque<AuxSocketMessage> pending;
    bool dispatching = false;
};
SocketState& State();
HWND SocketWindow();
void ReleaseWindow();
void Dispatch(UINT message, SOCKET socket, LPARAM param);
}
