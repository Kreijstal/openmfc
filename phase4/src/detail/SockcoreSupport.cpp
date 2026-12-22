#include "SockcoreSupport.h"
#include "openmfc/afxmsg_.h"
#include "detail/MessageMapEntries.h"

namespace {
std::mutex startupMutex;
bool initialized;
WSADATA startupData;

LRESULT CALLBACK SocketProcedure(HWND window, UINT message, WPARAM socket, LPARAM param) {
    if (message == kSocketNotifyMessage || message == kSocketDeadMessage) {
        CSocket::ProcessAuxQueue();
        Dispatch(message, socket, param);
        return 0;
    }
    return ::DefWindowProcW(window, message, socket, param);
}
}

int AfxSocketInit(WSADATA* data) {
    std::lock_guard<std::mutex> guard(startupMutex);
    if (!initialized) {
        int error = ::WSAStartup(MAKEWORD(2, 2), &startupData);
        if (error) {
            ::WSASetLastError(error);
            return FALSE;
        }
        initialized = true;
    }
    if (data) *data = startupData;
    return TRUE;
}

void AfxSocketTerm() {
    ReleaseWindow();
    std::lock_guard<std::mutex> guard(startupMutex);
    if (initialized) {
        ::WSACleanup();
        initialized = false;
    }
}

IMPLEMENT_DYNAMIC(CAsyncSocket, CObject)
IMPLEMENT_DYNAMIC(CSocket, CAsyncSocket)
OPENMFC_BEGIN_MESSAGE_MAP(CSocketWnd, CWnd)
    ON_MESSAGE(kSocketNotifyMessage, &CSocketWnd::OnSocketNotify)
    ON_MESSAGE(kSocketDeadMessage, &CSocketWnd::OnSocketDead)
END_MESSAGE_MAP()

namespace openmfc::detail::sockcore {
SocketState& State() {
    static thread_local SocketState state;
    return state;
}

HWND SocketWindow() {
    auto& state = State();
    if (state.window) return state.window;
    // The thread that owns the sockets also owns their WinSock message queue.
    HWND window = ::CreateWindowExW(0, L"STATIC", nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE,
                                    nullptr, nullptr, nullptr);
    if (window && !::SetWindowLongPtrW(window, GWLP_WNDPROC,
                                        reinterpret_cast<LONG_PTR>(&SocketProcedure))) {
        ::DestroyWindow(window);
        return nullptr;
    }
    return state.window = window;
}

void ReleaseWindow() {
    auto& state = State();
    if (!state.live.empty()) return;
    if (state.window) ::DestroyWindow(state.window);
    state.window = nullptr;
    state.pending.clear();
    state.dead.clear();
}

void Dispatch(UINT message, SOCKET socket, LPARAM param) {
    if (message == kSocketDeadMessage) {
        CAsyncSocket::DetachHandle(socket, TRUE);
    } else if (message == kSocketNotifyMessage && (socket || param)) {
        CAsyncSocket::DoCallBack(socket, param);
    }
}
}
