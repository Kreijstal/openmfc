#include "tabs.h"
int main() {
    Start(); auto* f = MakeParent(); f->ShowWindow(SW_HIDE); quiet = true;
    for (int flags = 0; flags < 4; ++flags) for (int mask : {0x3f, 0x2d, 0x1e, 0x21}) for (int act = 0; act < 5; ++act) {
        printf("%s%s mask %02x act%d:", flags & 1 ? "lastactive " : "", flags & 2 ? "lastvis " : "", mask, act);
        for (int i = 0; i < 6; ++i) { if (act == 5) { continue; }
            P& t = *new P; t.Create(CMFCTabCtrl::STYLE_3D, CRect(0, 0, 200, 150), f, 1); t.EnableActivateLastActive(flags & 1); t.m_bActivateLastVisibleTab = flags >> 1;
            for (int k = 0; k < 6; ++k) t.AddTab(NewPage(t, 10 + k), L"M"); for (int k = 0; k < 6; ++k) if (!(mask >> k & 1)) t.ShowTab(k, FALSE); t.SetActiveTab(act); if (flags & 1) t.m_iLastActiveTab = 4;
            t.RemoveTab(i); int vis = -1, cnt = 0; for (int k = 0; k < t.GetTabsNum(); ++k) if (t.GetTabWnd(k)->GetStyle() & WS_VISIBLE) vis = k, ++cnt; printf(" %d->%d(%d%s)", i, t.GetActiveTab(), t.m_iLastActiveTab, cnt == 1 && vis == t.GetActiveTab() ? "" : "!"); t.DestroyWindow(); }
        puts("");
    }
    puts("hide");
    for (int activate = 0; activate < 2; ++activate) for (int mask : {0x3f, 0x2d, 0x1e, 0x04}) for (int act = 0; act < 5; ++act) {
        printf("activate%d mask %02x act%d:", activate, mask, act);
        for (int i = 0; i < 6; ++i) { 
            P& t = *new P; t.Create(CMFCTabCtrl::STYLE_3D, CRect(0, 0, 200, 150), f, 1); 
            for (int k = 0; k < 6; ++k) t.AddTab(NewPage(t, 10 + k), L"M"); for (int k = 0; k < 6; ++k) if (!(mask >> k & 1)) t.ShowTab(k, FALSE); t.SetActiveTab(act);
            BOOL s = !(mask >> i & 1); BOOL r = t.ShowTab(i, s, TRUE, activate); int vis = -1, cnt = 0; for (int k = 0; k < t.GetTabsNum(); ++k) if (t.GetTabWnd(k)->GetStyle() & WS_VISIBLE) vis = k, ++cnt; printf(" %d%c->%d%s", i, s ? '+' : '-', t.GetActiveTab(), cnt == 1 && vis == t.GetActiveTab() ? "" : "!"); if (r != TRUE) printf("r%d", r); t.DestroyWindow(); }
        puts("");
    }
    End();
}
