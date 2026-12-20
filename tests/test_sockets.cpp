// MSVC SDK socket client. All network traffic stays on the loopback interface.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxsock.h>
#include <cstdio>

BOOL AFXAPI _AfxSocketInit(WSADATA*);

namespace {
int failures;
void Check(bool ok, const char* text) {
    if (!ok) {
        ++failures;
        std::fprintf(stderr, "FAILED %s (WSA %d)\n", text, WSAGetLastError());
    }
}

struct BlockingSocket : CSocket {
    bool cancel = false;
    bool sawPending = false;
    int waits = 0;
    BOOL PumpMessages(UINT event) override {
        ++waits;
        return CSocket::PumpMessages(event);
    }
    BOOL OnMessagePending() override {
        if (!cancel) return CSocket::OnMessagePending();
        sawPending = IsBlocking() != FALSE;
        char c;
        Check(Receive(&c, 1) == 0 && WSAGetLastError() == WSAEINPROGRESS,
              "reentrant receive");
        CancelBlockingCall();
        return FALSE;
    }
};

struct AsyncSocket : CAsyncSocket {
    bool connected = false;
    bool readable = false;
    int error = -1;
    void OnConnect(int status) override { connected = true; error = status; }
    void OnReceive(int status) override { readable = true; error = status; }
};

bool PumpUntil(const bool& flag) {
    const auto start = GetTickCount64();
    while (!flag && GetTickCount64() - start < 3000) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        MsgWaitForMultipleObjects(0, nullptr, FALSE, 10, QS_ALLINPUT);
    }
    return flag;
}

void TestStream() {
    BlockingSocket listener, peer, client;
    Check(client.m_nTimeOut == 2000 && !client.IsBlocking(), "initial socket state");
    if (!listener.Create(0, SOCK_STREAM, L"127.0.0.1") || !listener.Listen()) {
        Check(false, "loopback listener");
        return;
    }
    CString address;
    UINT port = 0;
    Check(listener.GetSockName(address, port) && port && address == L"127.0.0.1", "listen address");
    if (!client.Create() || !client.Connect(L"127.0.0.1", port) || !listener.Accept(peer)) {
        Check(false, "blocking connect and accept");
        return;
    }
    Check(CSocket::FromHandle(client) == &client && CSocket::FromHandle(peer) == &peer,
          "created and accepted sockets registered");
    char bytes[16] = {};
    CSocketFile file(&client);
    Check(file.GetBufferPtr(CFile::bufferCheck, 0, nullptr, nullptr) == CFile::bufferBlocking,
          "archive blocking flag");
    file.Write("hello", 5);
    Check(peer.Receive(bytes, sizeof(bytes)) == 5 && !memcmp(bytes, "hello", 5), "stream write");
    Check(peer.Send("ok", 2) == 2 && file.Read(bytes, sizeof(bytes)) == 2 &&
          !memcmp(bytes, "ok", 2), "short archive read");
    try {
        file.GetLength();
        Check(false, "socket length must throw");
    } catch (CNotSupportedException* error) {
        error->Delete();
    }
    file.Close();
    Check(!file.m_pSocket && CSocket::FromHandle(client) == &client, "socket file borrows handle");

    client.cancel = true;
    PostThreadMessageW(GetCurrentThreadId(), WM_APP + 2, 0, 0);
    int status = client.Receive(bytes, 1);
    Check(status == SOCKET_ERROR && WSAGetLastError() == WSAEINTR &&
          client.sawPending && !client.IsBlocking() && client.waits > 0, "blocking cancellation");
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_APP + 2, WM_APP + 2, PM_REMOVE);
    client.cancel = false;
    SOCKET handle = client.Detach();
    Check(handle != INVALID_SOCKET && !CSocket::FromHandle(handle), "detach unregisters");
    Check(client.Attach(handle) && CSocket::FromHandle(handle) == &client, "reattach");
    Check(peer.Send("x", 1) == 1 && client.Receive(bytes, 1) == 1 && bytes[0] == 'x',
          "socket remains usable");
    client.Close();
    peer.Close();
    listener.Close();

    BlockingSocket refused;
    Check(refused.Create() && !refused.Connect(L"127.0.0.1", port) &&
          WSAGetLastError() == WSAECONNREFUSED && !refused.IsBlocking(), "refused connection");
}

void TestAsync() {
    CSocket listener, peer;
    AsyncSocket client;
    CString address;
    UINT port = 0;
    if (!listener.Create(0, SOCK_STREAM, L"127.0.0.1") || !listener.Listen() ||
        !listener.GetSockName(address, port) || !client.Create()) {
        Check(false, "async sockets");
        return;
    }
    BOOL result = client.Connect(L"127.0.0.1", port);
    Check(result || WSAGetLastError() == WSAEWOULDBLOCK, "async connect initiated");
    if (!PumpUntil(client.connected) || client.error || !listener.Accept(peer)) {
        Check(false, "async connect notification");
        return;
    }
    Check(peer.Send("a", 1) == 1 && PumpUntil(client.readable) &&
          client.error == 0, "async read notification");
    char data;
    Check(client.Receive(&data, 1) == 1 && data == 'a', "async receive");
}

void TestDatagrams() {
    CSocket receiver, sender;
    CString address;
    UINT port = 0;
    if (!receiver.Create(0, SOCK_DGRAM, L"127.0.0.1") || !sender.Create(0, SOCK_DGRAM) ||
        !receiver.GetSockName(address, port)) {
        Check(false, "datagram sockets");
        return;
    }
    char data[5] = {};
    Check(sender.SendTo("ping", 4, port, L"127.0.0.1") == 4 &&
          receiver.ReceiveFrom(data, sizeof(data), address, port) == 4 &&
          address == L"127.0.0.1" && port && !strcmp(data, "ping"), "datagram transfer");
}
}

int main() {
    static_assert(sizeof(CAsyncSocket) == 16 && sizeof(CSocket) == 40 && sizeof(CSocketFile) == 56);
    WSADATA data = {};
    if (!_AfxSocketInit(&data)) return 1;
    // Keep the notification window alive across the independent test cases.
    CSocket anchor;
    if (!anchor.Create(0, SOCK_DGRAM, L"127.0.0.1")) return 1;
    TestStream();
    TestAsync();
    TestDatagrams();
    anchor.Close();
    AfxSocketTerm();
    if (failures) return 1;
    std::puts("Socket tests passed");
}
