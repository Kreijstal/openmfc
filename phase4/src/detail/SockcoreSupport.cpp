#include "SockcoreSupport.h"

int AfxSocketInit(WSADATA* lpwsaData) {
    if (g_bSocketsInitialized) {
        if (lpwsaData) {
            *lpwsaData = g_wsaData;
        }
        return TRUE;
    }

    int result = WSAStartup(MAKEWORD(2, 2), &g_wsaData);
    if (result != 0) {
        return FALSE;
    }

    g_bSocketsInitialized = TRUE;

    if (lpwsaData) {
        *lpwsaData = g_wsaData;
    }
    return TRUE;
}
IMPLEMENT_DYNAMIC(CAsyncSocket, CObject)
IMPLEMENT_DYNAMIC(CSocket, CAsyncSocket)
BEGIN_MESSAGE_MAP(CSocketWnd, CWnd)
END_MESSAGE_MAP()
namespace openmfc { namespace detail { namespace sockcore {
int g_bSocketsInitialized = FALSE;
WSADATA g_wsaData;
thread_local std::map<SOCKET, CAsyncSocket*> g_socketMap;
thread_local std::map<SOCKET, UINT_PTR> g_deadSocketMap;
thread_local std::deque<AuxSocketMessage> g_auxQueue;
thread_local HWND g_socketWindow=nullptr;
} } }  // namespace openmfc::detail::sockcore

namespace {
LRESULT CALLBACK CoreSocketWindowProc(HWND window,UINT message,WPARAM socket,LPARAM event) {
    // Retail 0x272f50 / 0x272f70 enqueue before draining older notifications.
    if (message==kSocketNotifyMessage || message==kSocketDeadMessage) {
        CSocket::AuxQueueAdd(message,static_cast<SOCKET>(socket),event);
        CSocket::ProcessAuxQueue();
        return 0;
    }
    return ::DefWindowProcW(window,message,socket,event);
}
}
HWND OpenMFC_SocketWindow() {
    if (!g_socketWindow) {
        WNDCLASSW cls={};cls.lpfnWndProc=CoreSocketWindowProc;cls.hInstance=::GetModuleHandleW(nullptr);cls.lpszClassName=L"OpenMFC.Socket";
        ::RegisterClassW(&cls);
        g_socketWindow=::CreateWindowExW(0,cls.lpszClassName,L"",0,0,0,0,0,HWND_MESSAGE,nullptr,cls.hInstance,nullptr);
    }
    return g_socketWindow;
}
