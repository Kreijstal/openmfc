#include "fx.h"
// message maps: which messages go to which handler signature
template<class C> struct Map : C { static const AFX_MSGMAP* Get() { return C::GetThisMessageMap(); } };
struct Proxy : CMDITabProxyWnd { static const AFX_MSGMAP* Get() { return CMDITabProxyWnd::GetThisMessageMap(); } };
struct Ch : CMDIChildWndEx { static const AFX_MSGMAP* Get() { return CMDIChildWndEx::GetThisMessageMap(); } };
struct Fr : CFrameWndEx { static const AFX_MSGMAP* Get() { return CFrameWndEx::GetThisMessageMap(); } };
void Show(const char* n, const AFX_MSGMAP* m, const AFX_MSGMAP* base) {
    P("%s base %d\n", n, m->pfnGetBaseMap() == base);
    for (auto* e = m->lpEntries; e->nSig != AfxSig_end; ++e) {
        if (e->nMessage == 0xC000) { UINT id = *(UINT*)e->nSig; wchar_t b[100]{}; ::GetClipboardFormatNameW(id, b, 99); P("  registered %ls\n", b); }
        else P("  %04x code %x id %u-%u sig %u\n", e->nMessage, e->nCode, e->nID, e->nLastID, (unsigned)e->nSig);
    }
}
int main() {
    Start(L"A2Test");
    struct W : CWnd { static const AFX_MSGMAP* Get() { return CWnd::GetThisMessageMap(); } };
    struct FW : CFrameWnd { static const AFX_MSGMAP* Get() { return CFrameWnd::GetThisMessageMap(); } };
    struct MC : CMDIChildWnd { static const AFX_MSGMAP* Get() { return CMDIChildWnd::GetThisMessageMap(); } };
    Show("proxy", Proxy::Get(), W::Get()); Show("child", Ch::Get(), MC::Get()); Show("frame", Fr::Get(), FW::Get());
    End();
}
