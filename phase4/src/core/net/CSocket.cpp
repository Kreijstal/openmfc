// CSocket — OpenMFC implementation.
// Sources: sockcore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/SockcoreSupport.h"
extern "C" void MS_ABI impl__Delete_CException__QEAAXXZ(CException*);

// Symbol: ?SendChunk@CSocket@@QEAAHPEBXHH@Z
extern "C" int MS_ABI impl__SendChunk_CSocket__QEAAHPEBXHH_Z(
        CSocket* pThis, const void* lpBuf, int nBufLen, int nFlags) {
    return pThis->SendChunk(lpBuf, nBufLen, nFlags);
}
// Symbol: ?ReceiveFromHelper@CSocket@@MEAAHPEAXHPEAUsockaddr@@PEAHH@Z
extern "C" int MS_ABI impl__ReceiveFromHelper_CSocket__MEAAHPEAXHPEAUsockaddr__PEAHH_Z(
        CSocket* pThis, void* lpBuf, int nBufLen,
        sockaddr* lpSockAddr, int* lpSockAddrLen, int nFlags) {
    return pThis->_OpenMfcReceiveFromHelper(lpBuf, nBufLen, lpSockAddr, lpSockAddrLen, nFlags);
}
// Symbol: ?SendToHelper@CSocket@@MEAAHPEBXHPEBUsockaddr@@HH@Z
extern "C" int MS_ABI impl__SendToHelper_CSocket__MEAAHPEBXHPEBUsockaddr__HH_Z(
        CSocket* pThis, const void* lpBuf, int nBufLen,
        const sockaddr* lpSockAddr, int nSockAddrLen, int nFlags) {
    return pThis->_OpenMfcSendToHelper(lpBuf, nBufLen, lpSockAddr, nSockAddrLen, nFlags);
}
// Symbol: ?OnMessagePending@CSocket@@MEAAHXZ
extern "C" int MS_ABI impl__OnMessagePending_CSocket__MEAAHXZ(CSocket* pThis) {
    return pThis->_OpenMfcOnMessagePending();
}
// Symbol: ?ProcessAuxQueue@CSocket@@SAHXZ
extern "C" int MS_ABI impl__ProcessAuxQueue_CSocket__SAHXZ() {
    return CSocket::ProcessAuxQueue();
}
// Symbol: ?GetRuntimeClass@CSocket@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CSocket__UEBAPEAUCRuntimeClass__XZ(
        const CSocket* pThis) {
    if (!pThis) return &CSocket::classCSocket;
    return CSocket::GetThisClass();
}
// Symbol: ?GetThisClass@CSocket@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CSocket__SAPEAUCRuntimeClass__XZ() {
    return CSocket::GetThisClass();
}
// Retail 0x272570: timeout 2000ms, no active blocking call, unknown connect result.
CSocket::CSocket() : CAsyncSocket(),m_nTimeOut(2000),m_pbBlocking(nullptr),m_nConnectError(-1) { OpenMFC_InstallRetailVft_CSocket(this); }
CSocket::~CSocket() { OpenMFC_InstallRetailVft_CSocket(this); CSocket::Close(); }
int CSocket::Accept(CAsyncSocket& socket,sockaddr* address,int* length) {
    if (m_pbBlocking) { ::WSASetLastError(WSAEINPROGRESS); return FALSE; }
    while (!CAsyncSocket::Accept(socket,address,length)) {
        if (::WSAGetLastError()!=WSAEWOULDBLOCK || !PumpMessages(FD_ACCEPT)) return FALSE;
    }
    return TRUE;
}
void CSocket::Close() {
    if (m_hSocket==INVALID_SOCKET) return;
    CancelBlockingCall(); AsyncSelect(0); CAsyncSocket::Close();m_hSocket=INVALID_SOCKET;
}
int CSocket::Send(const void* buffer,int count,int flags) {
    if (m_pbBlocking) { ::WSASetLastError(WSAEINPROGRESS); return 0; }
    int left=count;auto* data=static_cast<const char*>(buffer);
    while (left>0) { int sent=SendChunk(data,left,flags); if (sent==SOCKET_ERROR) return SOCKET_ERROR; left-=sent;data+=sent; }
    return count-left;
}
int CSocket::Receive(void* buffer,int count,int flags) {
    if (m_pbBlocking) { ::WSASetLastError(WSAEINPROGRESS); return 0; }
    for (;;) {
        int result=::recv(m_hSocket,static_cast<char*>(buffer),count,flags);
        if (result!=SOCKET_ERROR) return result;
        if (::WSAGetLastError()!=WSAEWOULDBLOCK || !PumpMessages(FD_READ)) return SOCKET_ERROR;
    }
}
int CSocket::SendTo(const void* lpBuf, int nBufLen, UINT nHostPort,
                     const wchar_t* lpszHostAddress, int nFlags) {
    sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons((u_short)nHostPort);
    if (lpszHostAddress) InetPtonW(AF_INET, lpszHostAddress, &addr.sin_addr);
    else addr.sin_addr.s_addr = INADDR_BROADCAST;
    return SendToHelper(lpBuf, nBufLen, (const sockaddr*)&addr, sizeof(addr), nFlags);
}
int CSocket::ReceiveFrom(void* lpBuf, int nBufLen, CString& rSocketAddress,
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
int CSocket::IsBlocking() const { return m_pbBlocking!=nullptr; }
int CSocket::CancelBlockingCall() { if (m_pbBlocking) { *m_pbBlocking=FALSE;m_pbBlocking=nullptr; } return TRUE; }
int CSocket::ConnectHelper(const sockaddr* address,int length) {
    // Retail 0x2728a0: wait on the FD_CONNECT result stored by PumpMessages.
    if (m_pbBlocking) { ::WSASetLastError(WSAEINPROGRESS); return FALSE; }
    m_nConnectError=-1;
    if (::connect(m_hSocket,address,length)!=SOCKET_ERROR) return TRUE;
    if (::WSAGetLastError()!=WSAEWOULDBLOCK) return FALSE;
    do { if (!PumpMessages(FD_CONNECT)) return FALSE; } while (m_nConnectError==-1);
    ::WSASetLastError(m_nConnectError);return m_nConnectError==0;
}
int CSocket::SendChunk(const void* buffer,int count,int flags) {
    for (;;) {
        int result=::send(m_hSocket,static_cast<const char*>(buffer),count,flags);
        if (result!=SOCKET_ERROR) return result;
        if (::WSAGetLastError()!=WSAEWOULDBLOCK || !PumpMessages(FD_WRITE)) return SOCKET_ERROR;
    }
}
int CSocket::ReceiveFromHelper(void* buffer,int count,sockaddr* address,int* length,int flags) {
    if (m_pbBlocking) { ::WSASetLastError(WSAEINPROGRESS);return 0; }
    for (;;) { int result=::recvfrom(m_hSocket,static_cast<char*>(buffer),count,flags,address,length);
        if (result!=SOCKET_ERROR) return result;
        if (::WSAGetLastError()!=WSAEWOULDBLOCK || !PumpMessages(FD_READ)) return SOCKET_ERROR;
    }
}
int CSocket::SendToHelper(const void* buffer,int count,const sockaddr* address,int length,int flags) {
    if (m_pbBlocking) { ::WSASetLastError(WSAEINPROGRESS);return SOCKET_ERROR; } // retail 0x2729f9
    for (;;) { int result=::sendto(m_hSocket,static_cast<const char*>(buffer),count,flags,address,length);
        if (result!=SOCKET_ERROR) return result;
        if (::WSAGetLastError()!=WSAEWOULDBLOCK || !PumpMessages(FD_WRITE)) return SOCKET_ERROR;
    }
}
int CSocket::OnMessagePending() {
    // Retail 0x2725c0 dispatches one pending paint message, returns FALSE.
    MSG message;if (::PeekMessageW(&message,nullptr,WM_PAINT,WM_PAINT,PM_REMOVE)) ::DispatchMessageW(&message);
    return FALSE;
}
int CSocket::ProcessAuxQueue() {
    // Retail 0x272a70 drains the thread's live queue, including reentrant additions.
    const BOOL hadMessages=!g_auxQueue.empty();
    while (!g_auxQueue.empty()) {
        const AuxSocketMessage item=g_auxQueue.front();
        g_auxQueue.pop_front();
        if (item.message==kSocketNotifyMessage) CAsyncSocket::DoCallBack(item.socket,item.lParam);
        else CAsyncSocket::DetachHandle(item.socket,TRUE);
    }
    return hadMessages;
}
void CSocket::AuxQueueAdd(UINT message,SOCKET socket,LPARAM event) {
    g_auxQueue.push_back({message,socket,event});
}
// Retail 0x272b40: socket-window notifications, timer, reentrant cancellation flag.
int CSocket::PumpMessages(UINT stop) {
    BOOL blocking=TRUE; m_pbBlocking=&blocking;
    HWND window=OpenMFC_SocketWindow();
    UINT_PTR timer=::SetTimer(window,1,m_nTimeOut,nullptr);
    if (!timer) { m_pbBlocking=nullptr;impl__AfxThrowResourceException__YAXXZ(); }
    bool idle=true;
    try {
        while (blocking) {
          try {
            MSG msg;
            if (::PeekMessageW(&msg,window,kSocketNotifyMessage,kSocketDeadMessage,PM_REMOVE)) {
                if (msg.message==kSocketNotifyMessage && msg.wParam==m_hSocket) {
                    UINT event=WSAGETSELECTEVENT(msg.lParam);
                    if (event==FD_CLOSE) break;
                    if (event==stop) { if (stop==FD_CONNECT) m_nConnectError=WSAGETSELECTERROR(msg.lParam); break; }
                }
                if (msg.wParam || msg.lParam) AuxQueueAdd(msg.message,static_cast<SOCKET>(msg.wParam),msg.lParam);
                idle=true;
            } else if (::PeekMessageW(&msg,window,WM_TIMER,WM_TIMER,PM_REMOVE)) break;
            else if (!idle) { ::WaitMessage();idle=true;continue; }
            if (::PeekMessageW(&msg,nullptr,0,0,PM_NOREMOVE)) {
                if (OpenMFC_RetailCoreCall<BOOL>(this,18)) {
                    if (auto* thread=AfxGetThread()) OpenMFC_RetailCoreCall<BOOL>(thread,26,LONG(-1));
                } else idle=false;
            } else { ::WaitMessage();idle=true; }
          } catch (CException* error) {
            // Retail handler 0x2c4092 and continuation 0x272cfa keep this wait alive.
            if (error) impl__Delete_CException__QEAAXXZ(error);
            idle=true;
          }
        }
    } catch (...) { ::KillTimer(window,timer);m_pbBlocking=nullptr;throw; }
    ::KillTimer(window,timer);
    if (!blocking) { ::WSASetLastError(WSAEINTR);return FALSE; }
    m_pbBlocking=nullptr;
    ::PostMessageW(window,kSocketNotifyMessage,0,0);
    return TRUE;
}
// Symbol: ?ConnectHelper@CSocket@@MEAAHPEBUsockaddr@@H@Z
extern "C" int MS_ABI impl__ConnectHelper_CSocket__MEAAHPEBUsockaddr__H_Z(CSocket* pThis,const sockaddr* address,int length) { return pThis->_OpenMfcConnectHelper(address,length); }
// Symbol: ?PumpMessages@CSocket@@MEAAHI@Z
extern "C" int MS_ABI impl__PumpMessages_CSocket__MEAAHI_Z(CSocket* pThis,UINT stop) { return pThis->_OpenMfcPumpMessages(stop); }
