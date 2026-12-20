#include "detail/SockcoreSupport.h"

static_assert(sizeof(CSocket) == 40 && offsetof(CSocket, m_nTimeOut) == 16);

namespace {
bool Busy(const CSocket& socket) {
    if (!socket.IsBlocking()) return false;
    ::WSASetLastError(WSAEINPROGRESS);
    return true;
}
}

CSocket::CSocket() : m_nTimeOut(2000), m_pbBlocking(nullptr), m_nConnectError(-1) {}
CSocket::~CSocket() { Close(); }

int CSocket::Accept(CAsyncSocket& other, sockaddr* address, int* size) {
    if (Busy(*this)) return FALSE;
    while (!CAsyncSocket::Accept(other, address, size)) {
        if (WSAGetLastError() != WSAEWOULDBLOCK || !PumpMessages(FD_ACCEPT)) return FALSE;
    }
    return TRUE;
}

void CSocket::Close() {
    CancelBlockingCall();
    CAsyncSocket::Close();
}

void CSocket::CancelBlockingCall() {
    if (m_pbBlocking) {
        *m_pbBlocking = FALSE;
        m_pbBlocking = nullptr;
    }
}

// Symbol: ?ConnectHelper@CSocket@@MEAAHPEBUsockaddr@@H@Z
BOOL CSocket::ConnectHelper(const sockaddr* address, int size) {
    if (Busy(*this)) return FALSE;
    m_nConnectError = -1;
    if (::connect(m_hSocket, address, size) != SOCKET_ERROR) return TRUE;
    if (WSAGetLastError() != WSAEWOULDBLOCK) return FALSE;
    while (m_nConnectError == -1) {
        if (!PumpMessages(FD_CONNECT)) return FALSE;
    }
    WSASetLastError(m_nConnectError);
    return m_nConnectError == 0;
}

int CSocket::Receive(void* data, int length, int flags) {
    if (Busy(*this)) return 0;
    for (;;) {
        int result = ::recv(m_hSocket, static_cast<char*>(data), length, flags);
        if (result != SOCKET_ERROR || WSAGetLastError() != WSAEWOULDBLOCK) return result;
        if (!PumpMessages(FD_READ)) return SOCKET_ERROR;
    }
}

// Symbol: ?SendChunk@CSocket@@QEAAHPEBXHH@Z
int CSocket::SendChunk(const void* data, int length, int flags) {
    for (;;) {
        int result = ::send(m_hSocket, static_cast<const char*>(data), length, flags);
        if (result != SOCKET_ERROR || WSAGetLastError() != WSAEWOULDBLOCK) return result;
        if (!PumpMessages(FD_WRITE)) return SOCKET_ERROR;
    }
}

int CSocket::Send(const void* data, int length, int flags) {
    if (Busy(*this)) return 0;
    if (length <= 0) return length;
    const char* bytes = static_cast<const char*>(data);
    int sent = 0;
    while (sent < length) {
        int chunk = SendChunk(bytes + sent, length - sent, flags);
        if (chunk == SOCKET_ERROR) return SOCKET_ERROR;
        if (!chunk) break;
        sent += chunk;
    }
    return sent;
}

// Symbol: ?ReceiveFromHelper@CSocket@@MEAAHPEAXHPEAUsockaddr@@PEAHH@Z
int CSocket::ReceiveFromHelper(void* data, int length, sockaddr* address, int* size, int flags) {
    if (Busy(*this)) return 0;
    for (;;) {
        int result = CAsyncSocket::ReceiveFromHelper(data, length, address, size, flags);
        if (result != SOCKET_ERROR || WSAGetLastError() != WSAEWOULDBLOCK) return result;
        if (!PumpMessages(FD_READ)) return SOCKET_ERROR;
    }
}

// Symbol: ?SendToHelper@CSocket@@MEAAHPEBXHPEBUsockaddr@@HH@Z
int CSocket::SendToHelper(const void* data, int length, const sockaddr* address, int size, int flags) {
    if (Busy(*this)) return SOCKET_ERROR;
    for (;;) {
        int result = CAsyncSocket::SendToHelper(data, length, address, size, flags);
        if (result != SOCKET_ERROR || WSAGetLastError() != WSAEWOULDBLOCK) return result;
        if (!PumpMessages(FD_WRITE)) return SOCKET_ERROR;
    }
}

// Symbol: ?OnMessagePending@CSocket@@MEAAHXZ
BOOL CSocket::OnMessagePending() {
    MSG msg;
    if (::PeekMessageW(&msg, nullptr, WM_PAINT, WM_PAINT, PM_REMOVE)) {
        if (msg.message == WM_QUIT) ::PostQuitMessage(static_cast<int>(msg.wParam));
        else ::DispatchMessageW(&msg);
    }
    return FALSE;
}

// Symbol: ?ProcessAuxQueue@CSocket@@SAHXZ
int CSocket::ProcessAuxQueue() {
    auto& state = State();
    if (state.dispatching) return 0;
    struct Guard {
        bool& active;
        ~Guard() { active = false; }
    } guard{state.dispatching};
    state.dispatching = true;
    int count = 0;
    while (!state.pending.empty()) {
        auto item = state.pending.front();
        state.pending.pop_front();
        Dispatch(item.message, item.socket, item.lParam);
        ++count;
    }
    return count;
}

void CSocket::AuxQueueAdd(UINT message, SOCKET socket, LPARAM param) {
    State().pending.push_back({message, socket, param});
}

// Symbol: ?PumpMessages@CSocket@@MEAAHI@Z
BOOL CSocket::PumpMessages(UINT stop) {
    if (Busy(*this)) return FALSE;
    HWND window = SocketWindow();
    if (!window) {
        WSASetLastError(WSAENOBUFS);
        return FALSE;
    }
    BOOL waiting = TRUE;
    m_pbBlocking = &waiting;
    struct BlockingScope {
        BOOL*& flag;
        ~BlockingScope() { flag = nullptr; }
    } scope{m_pbBlocking};

    // Keep unrelated socket events queued until the current operation has
    // unwound. Client callbacks can start another blocking call themselves.
    int error = 0;
    while (waiting) {
        MSG msg;
        if (::PeekMessageW(&msg, window, kSocketNotifyMessage, kSocketDeadMessage, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                ::PostQuitMessage(static_cast<int>(msg.wParam));
                error = WSAEINTR;
                break;
            }
            if (msg.message == kSocketNotifyMessage && msg.wParam == m_hSocket) {
                UINT event = WSAGETSELECTEVENT(msg.lParam);
                if (event == stop || event == FD_CLOSE) {
                    if (stop == FD_CONNECT) {
                        m_nConnectError = WSAGETSELECTERROR(msg.lParam);
                        if (!m_nConnectError && event == FD_CLOSE) m_nConnectError = WSAECONNABORTED;
                    }
                    break;
                }
            }
            if (msg.wParam || msg.lParam) AuxQueueAdd(msg.message, msg.wParam, msg.lParam);
            continue;
        }
        if (::PeekMessageW(&msg, nullptr, 0, 0, PM_NOREMOVE)) {
            if (msg.message == WM_QUIT) {
                error = WSAEINTR;
                break;
            }
            OnMessagePending();
            if (!waiting) break;
        }
        DWORD result = ::MsgWaitForMultipleObjects(0, nullptr, FALSE,
            m_nTimeOut > 0 ? static_cast<DWORD>(m_nTimeOut) : 2000, QS_ALLINPUT);
        if (result == WAIT_FAILED) {
            error = WSAEINTR;
            break;
        }
        // Like MFC's window timer, this interval allows the caller to retry a
        // read or write if an application already dispatched its notification.
        if (result == WAIT_TIMEOUT) {
            if (stop == FD_CONNECT) {
                fd_set writes, errors;
                FD_ZERO(&writes);
                FD_SET(m_hSocket, &writes);
                errors = writes;
                timeval now = {};
                if (::select(0, nullptr, &writes, &errors, &now) > 0) {
                    int size = sizeof(m_nConnectError);
                    if (::getsockopt(m_hSocket, SOL_SOCKET, SO_ERROR,
                            reinterpret_cast<char*>(&m_nConnectError), &size) == SOCKET_ERROR)
                        error = WSAGetLastError();
                }
            }
            break;
        }
    }
    if (!State().pending.empty() && State().window)
        ::PostMessageW(State().window, kSocketNotifyMessage, 0, 0);
    if (!waiting) error = WSAEINTR;
    if (error) WSASetLastError(error);
    return error == 0;
}

extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CSocket__UEBAPEAUCRuntimeClass__XZ(
        const CSocket*) {
    return CSocket::GetThisClass();
}
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CSocket__SAPEAUCRuntimeClass__XZ() {
    return CSocket::GetThisClass();
}
