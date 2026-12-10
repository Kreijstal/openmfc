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
// Retail 0x271510 initializes only the invalid socket handle and vptr.
CAsyncSocket::CAsyncSocket() : m_hSocket(INVALID_SOCKET) { OpenMFC_InstallRetailVft_CAsyncSocket(this); }
CAsyncSocket::~CAsyncSocket() {
    OpenMFC_InstallRetailVft_CAsyncSocket(this);
    CAsyncSocket::Close();
}
int CAsyncSocket::Create(UINT port,int type,long event,const wchar_t* address) {
    // Retail 0x271530 always binds, including an ephemeral port zero.
    if (!Socket(type,event,0,AF_INET)) return FALSE;
    if (Bind(port,address)) return TRUE;
    int error=::WSAGetLastError();Close();::WSASetLastError(error);return FALSE;
}
SOCKET CAsyncSocket::Detach() {
    SOCKET h = m_hSocket;
    if (!AsyncSelect(0)) return INVALID_SOCKET; // retail 0x27161a preserves ownership on failure
    KillSocket(h, this);
    m_hSocket = INVALID_SOCKET;

    return h;
}
int CAsyncSocket::Attach(SOCKET socket,long event) {
    if (socket==INVALID_SOCKET) { ::WSASetLastError(ERROR_INVALID_HANDLE);return FALSE; }
    m_hSocket=socket;AttachHandle(socket,this,FALSE);return AsyncSelect(event);
}
int CAsyncSocket::Bind(UINT nSocketPort, const wchar_t* lpszSocketAddress) {
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons((u_short)nSocketPort);

    if (lpszSocketAddress && lpszSocketAddress[0]) {
        InetPtonW(AF_INET, lpszSocketAddress, &addr.sin_addr);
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
int CAsyncSocket::Accept(CAsyncSocket& socket,sockaddr* address,int* length) {
    // Retail 0x271790 reserves -1 so callbacks during accept can bind the new handle.
    AttachHandle(INVALID_SOCKET,&socket,FALSE);
    if (!LookupHandle(INVALID_SOCKET,FALSE)) return FALSE;
    const SOCKET accepted=::accept(m_hSocket,address,length);
    if (accepted==INVALID_SOCKET) {
        const int error=::WSAGetLastError();
        DetachHandle(socket.m_hSocket,FALSE);
        socket.m_hSocket=INVALID_SOCKET;
        ::SetLastError(error);
    } else if (LookupHandle(INVALID_SOCKET,FALSE)) {
        socket.m_hSocket=accepted;
        DetachHandle(INVALID_SOCKET,FALSE);
        AttachHandle(accepted,&socket,FALSE);
    }
    return accepted!=INVALID_SOCKET;
}
int CAsyncSocket::Connect(const wchar_t* lpszHostAddress, UINT nHostPort) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;

    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons((u_short)nHostPort);

    if (lpszHostAddress && lpszHostAddress[0]) {
        InetPtonW(AF_INET, lpszHostAddress, &addr.sin_addr);
    }

    return ConnectHelper((const sockaddr*)&addr, sizeof(addr));
}
int CAsyncSocket::Connect(const sockaddr* lpSockAddr, int nSockAddrLen) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;
    return ConnectHelper(lpSockAddr, nSockAddrLen);
}
int CAsyncSocket::ConnectHelper(const sockaddr* lpSockAddr, int nSockAddrLen) {
    if (m_hSocket == INVALID_SOCKET) return FALSE;

    int result = ::connect(m_hSocket, lpSockAddr, nSockAddrLen);
    if (result == SOCKET_ERROR) {
        if (WSAGetLastError() == WSAEWOULDBLOCK) {
            return TRUE;
        }
        return FALSE;
    }

    return TRUE;
}
void CAsyncSocket::Close() {
    if (m_hSocket != INVALID_SOCKET) {
        AsyncSelect(0);
        KillSocket(m_hSocket, this);
        closesocket(m_hSocket);
        m_hSocket = INVALID_SOCKET;
    }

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
    if (lpszHostAddress) InetPtonW(AF_INET, lpszHostAddress, &addr.sin_addr);
    else addr.sin_addr.s_addr = INADDR_BROADCAST;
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
int CAsyncSocket::AsyncSelect(long event) {
    return ::WSAAsyncSelect(m_hSocket,OpenMFC_SocketWindow(),kSocketNotifyMessage,event)!=SOCKET_ERROR;
}
int CAsyncSocket::IOCtl(long lCommand, DWORD* lpArgument) {
    if (m_hSocket == INVALID_SOCKET) return SOCKET_ERROR;
    return ioctlsocket(m_hSocket, lCommand, lpArgument);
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
    // Retail 0x27233a / 0x272350 suppress stale notifications, including reused handles.
    if ((!hSocket && !lParam) || LookupHandle(hSocket,TRUE)) return;
    CAsyncSocket* pSocket=LookupHandle(hSocket,FALSE);
    if (!pSocket) {
        pSocket=LookupHandle(INVALID_SOCKET,FALSE);
        if (!pSocket) return;
        // Retail 0x272383 associates the accepted socket before dispatching its event.
        pSocket->m_hSocket=hSocket;
        DetachHandle(INVALID_SOCKET,FALSE);
        AttachHandle(hSocket,pSocket,FALSE);
    }

    int nErrorCode = WSAGETSELECTERROR(lParam);
    switch (WSAGETSELECTEVENT(lParam)) {
    case FD_READ: {
        // Retail 0x272416 rechecks readiness before dispatching a queued read event.
        fd_set readSet; FD_ZERO(&readSet); FD_SET(pSocket->m_hSocket,&readSet);
        timeval timeout={};
        const int ready=::select(0,&readSet,nullptr,nullptr,&timeout);
        if (ready==SOCKET_ERROR) nErrorCode=::WSAGetLastError();
        if (ready==1 || nErrorCode) pSocket->OnReceive(nErrorCode);
        break;
    }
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
SOCKET CAsyncSocket::DetachHandle(SOCKET socket,int dead) {
    // Retail 0x27224c decrements the dead reference count without touching live entries.
    if (dead) {
        auto it=g_deadSocketMap.find(socket);
        if (it!=g_deadSocketMap.end() && !--it->second) g_deadSocketMap.erase(it);
    } else {
        g_socketMap.erase(socket);
        // Retail 0x2721d0 destroys the sink and drains state when the last live entry goes.
        if (g_socketMap.empty()) {
            if (g_socketWindow) ::DestroyWindow(g_socketWindow);
            g_socketWindow=nullptr;
            g_deadSocketMap.clear();
            g_auxQueue.clear();
        }
    }
    return socket;
}
void CAsyncSocket::AttachHandle(SOCKET socket,CAsyncSocket* object,int dead) {
    // Retail 0x272129 stores counts in the dead map and object pointers in the live map.
    if (dead) ++g_deadSocketMap[socket];
    else {
        if (g_socketMap.empty() && !OpenMFC_SocketWindow()) impl__AfxThrowResourceException__YAXXZ();
        g_socketMap[socket]=object;
    }
}
CAsyncSocket* CAsyncSocket::LookupHandle(SOCKET socket,int dead) {
    if (dead) {
        auto it=g_deadSocketMap.find(socket);
        return it==g_deadSocketMap.end() ? nullptr : reinterpret_cast<CAsyncSocket*>(it->second);
    }
    auto it=g_socketMap.find(socket);
    return it==g_socketMap.end() ? nullptr : it->second;
}
void CAsyncSocket::KillSocket(SOCKET socket,CAsyncSocket* object) {
    // Retail 0x2722a0 defers retirement until older notifications have been consumed.
    DetachHandle(socket,FALSE);
    if (g_socketWindow) {
        ::PostMessageW(g_socketWindow,kSocketDeadMessage,socket,0);
        AttachHandle(socket,object,TRUE);
    }
}
int CAsyncSocket::Socket(int type,long event,int protocol,int family) {
    m_hSocket=::socket(family,type,protocol);
    if (m_hSocket==INVALID_SOCKET) return FALSE;
    AttachHandle(m_hSocket,this,FALSE);return AsyncSelect(event);
}
void CAsyncSocket::OnAccept(int nErrorCode) { (void)nErrorCode; }
void CAsyncSocket::OnClose(int nErrorCode) { (void)nErrorCode; }
void CAsyncSocket::OnConnect(int nErrorCode) { (void)nErrorCode; }
void CAsyncSocket::OnOutOfBandData(int nErrorCode) { (void)nErrorCode; }
void CAsyncSocket::OnReceive(int nErrorCode) { (void)nErrorCode; }
void CAsyncSocket::OnSend(int nErrorCode) { (void)nErrorCode; }

// === Moved from ManualThunks.cpp ===
// Symbol: ?Accept@CAsyncSocket@@UEAAHAEAV1@PEAUsockaddr@@PEAH@Z
// Retail RVA 0x271790 (mfc140u) also uses per-module thread-state socket maps and a
// notification window. Delegate to the local Accept implementation, which accepts and
// attaches through OpenMFC's global socket map but does not reproduce that retail setup.
extern "C" int MS_ABI impl__Accept_CAsyncSocket__UEAAHAEAV1_PEAUsockaddr__PEAH_Z(
        CAsyncSocket* pThis, CAsyncSocket& rConnectedSocket,
        sockaddr* lpSockAddr, int* lpSockAddrLen) {
    return pThis ? pThis->CAsyncSocket::Accept(rConnectedSocket, lpSockAddr, lpSockAddrLen) : FALSE;
}

// Symbol: ?AttachHandle@CAsyncSocket@@SAX_KPEAV1@H@Z
// Retail RVA 0x272030 (mfc140u) additionally updates per-module thread-state maps and
// initializes the notification window. Keep this OpenMFC map in sync with its CSocketWnd
// callbacks; it does not reproduce retail's per-module notification association.
extern "C" void MS_ABI impl__AttachHandle_CAsyncSocket__SAX_KPEAV1_H_Z(
        SOCKET hSocket, CAsyncSocket* pSocket, int bDeadSocket) {
    CAsyncSocket::AttachHandle(hSocket, pSocket, bDeadSocket);
}

