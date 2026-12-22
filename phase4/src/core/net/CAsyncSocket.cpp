// CAsyncSocket — OpenMFC implementation.
// Sources: sockcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/SockcoreSupport.h"

// Symbol: ?Socket@CAsyncSocket@@QEAAHHJHH@Z
extern "C" int MS_ABI impl__Socket_CAsyncSocket__QEAAHHJHH_Z(
        CAsyncSocket* pThis, int nSocketType, long lEvent, int nProtocolType, int nAddressFormat) {
    return pThis->Socket(nSocketType, lEvent, nProtocolType, nAddressFormat);
}
// Symbol: ?LookupHandle@CAsyncSocket@@SAPEAV1@_KH@Z
extern "C" CAsyncSocket* MS_ABI impl__LookupHandle_CAsyncSocket__SAPEAV1__KH_Z(
        SOCKET hSocket, int bDeadSocket) {
    return CAsyncSocket::LookupHandle(hSocket, bDeadSocket);
}
// Symbol: ?KillSocket@CAsyncSocket@@SAX_KPEAV1@@Z
extern "C" void MS_ABI impl__KillSocket_CAsyncSocket__SAX_KPEAV1__Z(
        SOCKET hSocket, CAsyncSocket* pSocket) {
    CAsyncSocket::KillSocket(hSocket, pSocket);
}
// Symbol: ?OnAccept@CAsyncSocket@@MEAAXH@Z
extern "C" void MS_ABI impl__OnAccept_CAsyncSocket__MEAAXH_Z(
        CAsyncSocket* pThis, int nErrorCode) {
    pThis->CAsyncSocket::OnAccept(nErrorCode);
}
// Symbol: ?OnClose@CAsyncSocket@@MEAAXH@Z
extern "C" void MS_ABI impl__OnClose_CAsyncSocket__MEAAXH_Z(
        CAsyncSocket* pThis, int nErrorCode) {
    pThis->CAsyncSocket::OnClose(nErrorCode);
}
// Symbol: ?OnConnect@CAsyncSocket@@MEAAXH@Z
extern "C" void MS_ABI impl__OnConnect_CAsyncSocket__MEAAXH_Z(
        CAsyncSocket* pThis, int nErrorCode) {
    pThis->CAsyncSocket::OnConnect(nErrorCode);
}
// Symbol: ?OnOutOfBandData@CAsyncSocket@@MEAAXH@Z
extern "C" void MS_ABI impl__OnOutOfBandData_CAsyncSocket__MEAAXH_Z(
        CAsyncSocket* pThis, int nErrorCode) {
    pThis->CAsyncSocket::OnOutOfBandData(nErrorCode);
}
// Symbol: ?OnReceive@CAsyncSocket@@MEAAXH@Z
extern "C" void MS_ABI impl__OnReceive_CAsyncSocket__MEAAXH_Z(
        CAsyncSocket* pThis, int nErrorCode) {
    pThis->CAsyncSocket::OnReceive(nErrorCode);
}
// Symbol: ?OnSend@CAsyncSocket@@MEAAXH@Z
extern "C" void MS_ABI impl__OnSend_CAsyncSocket__MEAAXH_Z(
        CAsyncSocket* pThis, int nErrorCode) {
    pThis->CAsyncSocket::OnSend(nErrorCode);
}
// Symbol: ?ReceiveFromHelper@CAsyncSocket@@MEAAHPEAXHPEAUsockaddr@@PEAHH@Z
extern "C" int MS_ABI impl__ReceiveFromHelper_CAsyncSocket__MEAAHPEAXHPEAUsockaddr__PEAHH_Z(
        CAsyncSocket* pThis, void* lpBuf, int nBufLen,
        sockaddr* lpSockAddr, int* lpSockAddrLen, int nFlags) {
    return pThis->CAsyncSocket::ReceiveFromHelper(lpBuf, nBufLen, lpSockAddr, lpSockAddrLen, nFlags);
}
// Symbol: ?SendToHelper@CAsyncSocket@@MEAAHPEBXHPEBUsockaddr@@HH@Z
extern "C" int MS_ABI impl__SendToHelper_CAsyncSocket__MEAAHPEBXHPEBUsockaddr__HH_Z(
        CAsyncSocket* pThis, const void* lpBuf, int nBufLen,
        const sockaddr* lpSockAddr, int nSockAddrLen, int nFlags) {
    return pThis->CAsyncSocket::SendToHelper(lpBuf, nBufLen, lpSockAddr, nSockAddrLen, nFlags);
}
// Symbol: ?GetRuntimeClass@CAsyncSocket@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CAsyncSocket__UEBAPEAUCRuntimeClass__XZ(
        const CAsyncSocket* pThis) {
    if (!pThis) return &CAsyncSocket::classCAsyncSocket;
    return CAsyncSocket::GetThisClass();
}
// Symbol: ?GetThisClass@CAsyncSocket@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CAsyncSocket__SAPEAUCRuntimeClass__XZ() {
    return CAsyncSocket::GetThisClass();
}
// Symbol: ?GetPeerName@CAsyncSocket@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAI@Z
extern "C" int MS_ABI impl__GetPeerName_CAsyncSocket__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAI_Z(
        CAsyncSocket* pThis, CString* rPeerAddress, UINT* rPeerPort) {
    if (!pThis || !rPeerAddress || !rPeerPort) return FALSE;
    return pThis->GetPeerName(*rPeerAddress, *rPeerPort);
}
// Symbol: ?GetSockName@CAsyncSocket@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAI@Z
extern "C" int MS_ABI impl__GetSockName_CAsyncSocket__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAI_Z(
        CAsyncSocket* pThis, CString* rSocketAddress, UINT* rSocketPort) {
    if (!pThis || !rSocketAddress || !rSocketPort) return FALSE;
    return pThis->GetSockName(*rSocketAddress, *rSocketPort);
}
// Symbol: ?ReceiveFrom@CAsyncSocket@@QEAAHPEAXHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAIH@Z
extern "C" int MS_ABI impl__ReceiveFrom_CAsyncSocket__QEAAHPEAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAIH_Z(
        CAsyncSocket* pThis, void* lpBuf, int nBufLen,
        CString* rSocketAddress, UINT* rSocketPort, int nFlags) {
    if (!pThis || !rSocketAddress || !rSocketPort) return SOCKET_ERROR;
    return pThis->ReceiveFrom(lpBuf, nBufLen, *rSocketAddress, *rSocketPort, nFlags);
}
static_assert(sizeof(CAsyncSocket) == 16 && offsetof(CAsyncSocket, m_hSocket) == 8);

namespace {
bool ResolveAddress(const wchar_t* name, IN_ADDR& address) {
    if (!name || !*name) {
        WSASetLastError(WSAEINVAL);
        return false;
    }
    if (::InetPtonW(AF_INET, name, &address) == 1) return true;
    ADDRINFOW hints = {};
    hints.ai_family = AF_INET;
    PADDRINFOW info = nullptr;
    int error = ::GetAddrInfoW(name, nullptr, &hints, &info);
    if (error || !info) {
        WSASetLastError(error ? error : WSAHOST_NOT_FOUND);
        return false;
    }
    address = reinterpret_cast<sockaddr_in*>(info->ai_addr)->sin_addr;
    ::FreeAddrInfoW(info);
    return true;
}
}

CAsyncSocket::CAsyncSocket() : m_hSocket(INVALID_SOCKET) {
    AfxSocketInit(nullptr);
}
CAsyncSocket::~CAsyncSocket() { Close(); }

int CAsyncSocket::Create(UINT port, int type, long events, const wchar_t* address) {
    if (!Socket(type, events)) return FALSE;
    if (Bind(port, address)) return TRUE;
    int error = WSAGetLastError();
    Close();
    WSASetLastError(error);
    return FALSE;
}

SOCKET CAsyncSocket::Detach() {
    SOCKET handle = m_hSocket;
    if (handle != INVALID_SOCKET) {
        AsyncSelect(0);
        KillSocket(handle, this);
        m_hSocket = INVALID_SOCKET;
    }
    return handle;
}

int CAsyncSocket::Attach(SOCKET handle, long events) {
    if (m_hSocket != INVALID_SOCKET || handle == INVALID_SOCKET || LookupHandle(handle)) {
        WSASetLastError(WSAEINVAL);
        return FALSE;
    }
    m_hSocket = handle;
    AttachHandle(handle, this, FALSE);
    if (!events || AsyncSelect(events)) return TRUE;
    int error = WSAGetLastError();
    DetachHandle(handle);
    m_hSocket = INVALID_SOCKET;
    WSASetLastError(error);
    return FALSE;
}
int CAsyncSocket::Bind(UINT nSocketPort, const wchar_t* lpszSocketAddress) {
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons((u_short)nSocketPort);

    if (lpszSocketAddress && lpszSocketAddress[0]) {
        if (::InetPtonW(AF_INET, lpszSocketAddress, &addr.sin_addr) != 1) {
            WSASetLastError(WSAEINVAL);
            return FALSE;
        }
    } else {
        addr.sin_addr.s_addr = INADDR_ANY;
    }

    return Bind((const sockaddr*)&addr, sizeof(addr));
}
int CAsyncSocket::Bind(const sockaddr* lpSockAddr, int nSockAddrLen) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;
    return ::bind(m_hSocket, lpSockAddr, nSockAddrLen) != SOCKET_ERROR;
}
int CAsyncSocket::Listen(int nConnectionBacklog) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;
    return ::listen(m_hSocket, nConnectionBacklog) != SOCKET_ERROR;
}
int CAsyncSocket::Accept(CAsyncSocket& rConnectedSocket,
                          sockaddr* lpSockAddr, int* lpSockAddrLen) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;

    SOCKET hNew = ::accept(m_hSocket, lpSockAddr, lpSockAddrLen);
    if (hNew == INVALID_SOCKET) return FALSE;

    if (rConnectedSocket.Attach(hNew)) return TRUE;
    int error = WSAGetLastError();
    ::closesocket(hNew);
    WSASetLastError(error);
    return FALSE;
}
int CAsyncSocket::Connect(const wchar_t* lpszHostAddress, UINT nHostPort) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons((u_short)nHostPort);

    if (!ResolveAddress(lpszHostAddress, addr.sin_addr)) return FALSE;

    return ConnectHelper((const sockaddr*)&addr, sizeof(addr));
}
int CAsyncSocket::Connect(const sockaddr* lpSockAddr, int nSockAddrLen) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;
    return ConnectHelper(lpSockAddr, nSockAddrLen);
}
int CAsyncSocket::ConnectHelper(const sockaddr* lpSockAddr, int nSockAddrLen) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;

    return ::connect(m_hSocket, lpSockAddr, nSockAddrLen) != SOCKET_ERROR;
}
void CAsyncSocket::Close() {
    SOCKET handle = Detach();
    if (handle != INVALID_SOCKET) ::closesocket(handle);
}
int CAsyncSocket::Send(const void* lpBuf, int nBufLen, int nFlags) {
    if (m_hSocket == INVALID_SOCKET) return SOCKET_ERROR;
    return ::send(m_hSocket, (const char*)lpBuf, nBufLen, nFlags);
}
int CAsyncSocket::Receive(void* lpBuf, int nBufLen, int nFlags) {
    if (m_hSocket == INVALID_SOCKET) return SOCKET_ERROR;
    return ::recv(m_hSocket, (char*)lpBuf, nBufLen, nFlags);
}
int CAsyncSocket::SendTo(const void* lpBuf, int nBufLen, UINT nHostPort,
                          const wchar_t* lpszHostAddress, int nFlags) {
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons((u_short)nHostPort);
    if (!lpszHostAddress) addr.sin_addr.s_addr = INADDR_BROADCAST;
    else if (!ResolveAddress(lpszHostAddress, addr.sin_addr)) return SOCKET_ERROR;
    return SendToHelper(lpBuf, nBufLen, (const sockaddr*)&addr, sizeof(addr), nFlags);
}
int CAsyncSocket::SendTo(const void* lpBuf, int nBufLen, const sockaddr* lpSockAddr,
                          int nSockAddrLen, int nFlags) {
    return SendToHelper(lpBuf, nBufLen, lpSockAddr, nSockAddrLen, nFlags);
}
int CAsyncSocket::SendToHelper(const void* lpBuf, int nBufLen, const sockaddr* lpSockAddr,
                                int nSockAddrLen, int nFlags) {
    if (m_hSocket == INVALID_SOCKET) return SOCKET_ERROR;
    return ::sendto(m_hSocket, (const char*)lpBuf, nBufLen, nFlags, lpSockAddr, nSockAddrLen);
}
int CAsyncSocket::ReceiveFrom(void* lpBuf, int nBufLen, CString& rSocketAddress,
                               UINT& rSocketPort, int nFlags) {
    sockaddr_in addr = {};
    int addrLen = sizeof(addr);
    int result = ReceiveFromHelper(lpBuf, nBufLen, (sockaddr*)&addr, &addrLen, nFlags);
    if (result != SOCKET_ERROR) {
        wchar_t buf[64];
        InetNtopW(AF_INET, &addr.sin_addr, buf, 64);
        rSocketAddress = buf;
        rSocketPort = ntohs(addr.sin_port);
    }
    return result;
}
int CAsyncSocket::ReceiveFrom(void* lpBuf, int nBufLen, sockaddr* lpSockAddr,
                               int* lpSockAddrLen, int nFlags) {
    return ReceiveFromHelper(lpBuf, nBufLen, lpSockAddr, lpSockAddrLen, nFlags);
}
int CAsyncSocket::ReceiveFromHelper(void* lpBuf, int nBufLen, sockaddr* lpSockAddr,
                                     int* lpSockAddrLen, int nFlags) {
    if (m_hSocket == INVALID_SOCKET) return SOCKET_ERROR;
    return ::recvfrom(m_hSocket, (char*)lpBuf, nBufLen, nFlags, lpSockAddr, lpSockAddrLen);
}
int CAsyncSocket::AsyncSelect(long lEvent) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;
    HWND window = lEvent ? SocketWindow() : State().window;
    if (lEvent && !window) {
        WSASetLastError(WSAENOBUFS);
        return FALSE;
    }
    return ::WSAAsyncSelect(m_hSocket, window, kSocketNotifyMessage, lEvent) != SOCKET_ERROR;
}
int CAsyncSocket::IOCtl(long lCommand, DWORD* lpArgument) {
    return ::ioctlsocket(m_hSocket, lCommand, lpArgument) != SOCKET_ERROR;
}
int CAsyncSocket::GetPeerName(CString& rPeerAddress, UINT& rPeerPort) {
    sockaddr_in addr = {};
    int addrLen = sizeof(addr);
    int result = GetPeerName((sockaddr*)&addr, &addrLen);
    if (result) {
        wchar_t buf[64];
        InetNtopW(AF_INET, &addr.sin_addr, buf, 64);
        rPeerAddress = buf;
        rPeerPort = ntohs(addr.sin_port);
    }
    return result;
}
int CAsyncSocket::GetPeerName(sockaddr* lpSockAddr, int* lpSockAddrLen) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;
    return ::getpeername(m_hSocket, lpSockAddr, lpSockAddrLen) != SOCKET_ERROR;
}
int CAsyncSocket::GetSockName(CString& rSocketAddress, UINT& rSocketPort) {
    sockaddr_in addr = {};
    int addrLen = sizeof(addr);
    int result = GetSockName((sockaddr*)&addr, &addrLen);
    if (result) {
        wchar_t buf[64];
        InetNtopW(AF_INET, &addr.sin_addr, buf, 64);
        rSocketAddress = buf;
        rSocketPort = ntohs(addr.sin_port);
    }
    return result;
}
int CAsyncSocket::GetSockName(sockaddr* lpSockAddr, int* lpSockAddrLen) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;
    return ::getsockname(m_hSocket, lpSockAddr, lpSockAddrLen) != SOCKET_ERROR;
}
int CAsyncSocket::GetSockOpt(int nOptionName, void* lpOptionValue, int* lpOptionLen, int nLevel) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;
    return ::getsockopt(m_hSocket, nLevel, nOptionName, (char*)lpOptionValue, lpOptionLen) != SOCKET_ERROR;
}
int CAsyncSocket::SetSockOpt(int nOptionName, const void* lpOptionValue, int nOptionLen, int nLevel) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;
    return ::setsockopt(m_hSocket, nLevel, nOptionName, (const char*)lpOptionValue, nOptionLen) != SOCKET_ERROR;
}
int CAsyncSocket::GetLastError() {
    return WSAGetLastError();
}
int CAsyncSocket::GetLastError(int* pnErrorCode) {
    if (pnErrorCode) *pnErrorCode = WSAGetLastError();
    return 0;
}
void CAsyncSocket::SetLastError(int nErrorCode) {
    WSASetLastError(nErrorCode);
}
void CAsyncSocket::DoCallBack(SOCKET hSocket, LPARAM lParam) {
    if (LookupHandle(hSocket, TRUE)) return;
    CAsyncSocket* pSocket = LookupHandle(hSocket, FALSE);
    if (!pSocket) return;

    const int nErrorCode = WSAGETSELECTERROR(lParam);
    switch (WSAGETSELECTEVENT(lParam)) {
    case FD_READ:
        pSocket->OnReceive(nErrorCode);
        break;
    case FD_WRITE:
        pSocket->OnSend(nErrorCode);
        break;
    case FD_OOB:
        pSocket->OnOutOfBandData(nErrorCode);
        break;
    case FD_ACCEPT:
        pSocket->OnAccept(nErrorCode);
        break;
    case FD_CONNECT:
        pSocket->OnConnect(nErrorCode);
        break;
    case FD_CLOSE:
        pSocket->OnClose(nErrorCode);
        break;
    default:
        break;
    }
}
void CAsyncSocket::DetachHandle(SOCKET handle, int dead) {
    auto& state = State();
    (dead ? state.dead : state.live).erase(handle);
    if (state.live.empty()) ReleaseWindow();
}

void CAsyncSocket::AttachHandle(SOCKET handle, CAsyncSocket* socket, int dead) {
    if (!socket) {
        DetachHandle(handle, dead);
        return;
    }
    auto& state = State();
    (dead ? state.dead : state.live)[handle] = socket;
    if (!dead) SocketWindow();
}

CAsyncSocket* CAsyncSocket::LookupHandle(SOCKET handle, int dead) {
    auto& state = State();
    auto& map = dead ? state.dead : state.live;
    auto it = map.find(handle);
    return it == map.end() ? nullptr : it->second;
}

void CAsyncSocket::KillSocket(SOCKET handle, CAsyncSocket* socket) {
    auto& state = State();
    if (LookupHandle(handle) != socket) return;
    state.live.erase(handle);
    if (state.live.empty()) {
        ReleaseWindow();
        return;
    }
    // Discard pending notifications for the old owner, even if WinSock
    // recycles the handle before the queue is drained.
    if (state.window && ::PostMessageW(state.window, kSocketDeadMessage, handle, 0))
        state.dead[handle] = socket;
}

int CAsyncSocket::Socket(int type, long events, int protocol, int family) {
    if (m_hSocket != INVALID_SOCKET) {
        WSASetLastError(WSAEISCONN);
        return FALSE;
    }
    SOCKET handle = ::socket(family, type, protocol);
    if (handle == INVALID_SOCKET) return FALSE;
    if (Attach(handle, events)) return TRUE;
    int error = WSAGetLastError();
    ::closesocket(handle);
    WSASetLastError(error);
    return FALSE;
}

// Default MFC notification hooks have no action until a client overrides them.
void CAsyncSocket::OnAccept(int nErrorCode) { (void)nErrorCode; }
void CAsyncSocket::OnClose(int nErrorCode) { (void)nErrorCode; }
void CAsyncSocket::OnConnect(int nErrorCode) { (void)nErrorCode; }
void CAsyncSocket::OnOutOfBandData(int nErrorCode) { (void)nErrorCode; }
void CAsyncSocket::OnReceive(int nErrorCode) { (void)nErrorCode; }
void CAsyncSocket::OnSend(int nErrorCode) { (void)nErrorCode; }

// === Moved from ManualThunks.cpp ===
// Symbol: ?Accept@CAsyncSocket@@UEAAHAEAV1@PEAUsockaddr@@PEAH@Z
extern "C" int MS_ABI impl__Accept_CAsyncSocket__UEAAHAEAV1_PEAUsockaddr__PEAH_Z(
        CAsyncSocket* pThis, CAsyncSocket& rConnectedSocket,
        sockaddr* lpSockAddr, int* lpSockAddrLen) {
    return pThis ? pThis->CAsyncSocket::Accept(rConnectedSocket, lpSockAddr, lpSockAddrLen) : FALSE;
}

// Symbol: ?AttachHandle@CAsyncSocket@@SAX_KPEAV1@H@Z
extern "C" void MS_ABI impl__AttachHandle_CAsyncSocket__SAX_KPEAV1_H_Z(
        SOCKET hSocket, CAsyncSocket* pSocket, int bDeadSocket) {
    CAsyncSocket::AttachHandle(hSocket, pSocket, bDeadSocket);
}

