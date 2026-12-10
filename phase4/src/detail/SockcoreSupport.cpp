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
std::map<SOCKET, CAsyncSocket*> g_socketMap;
std::mutex g_socketMapMutex;
std::deque<AuxSocketMessage> g_auxQueue;
std::mutex g_auxQueueMutex;
} } }  // namespace openmfc::detail::sockcore

namespace {
LRESULT CALLBACK CoreSocketWindowProc(HWND window,UINT message,WPARAM socket,LPARAM event) {
    if (message==kSocketNotifyMessage) {
        if (socket || event) CAsyncSocket::DoCallBack(static_cast<SOCKET>(socket),static_cast<long>(event));
        else CSocket::ProcessAuxQueue();
        return 0;
    }
    if (message==kSocketDeadMessage) { CAsyncSocket::DetachHandle(static_cast<SOCKET>(socket),TRUE); return 0; }
    return ::DefWindowProcW(window,message,socket,event);
}
}
HWND OpenMFC_SocketWindow() {
    static thread_local HWND window=nullptr;
    if (!window) {
        WNDCLASSW cls={};cls.lpfnWndProc=CoreSocketWindowProc;cls.hInstance=::GetModuleHandleW(nullptr);cls.lpszClassName=L"OpenMFC.Socket";
        ::RegisterClassW(&cls);
        window=::CreateWindowExW(0,cls.lpszClassName,L"",0,0,0,0,0,HWND_MESSAGE,nullptr,cls.hInstance,nullptr);
    }
    return window;
}
