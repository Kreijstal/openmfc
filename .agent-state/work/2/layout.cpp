#include "tabs.h"
int main() {
    Start(); auto* f = MakeParent();
    const wchar_t* names[] = {L"One", L"A longer label", L"X", L"Fo&ur", L"Number five", L"6", L"Seventh tab", L"Eight"};
    for (int style = 0; style < 8; ++style) for (int loc = 0; loc < 2; ++loc) for (int n : {0, 1, 3, 8}) for (int close = 0; close < 2; ++close) {
        if (close && n != 8 && n != 3) continue;
        P t; printf("style%d loc%d n%d close%d\n", style, loc, n, close);
        t.Create((CMFCTabCtrl::Style)style, CRect(0, 0, 250, 150), f, 1, (CMFCBaseTabCtrl::Location)loc, close);
        for (int i = 0; i < n; ++i) t.AddTab(NewPage(t, 10 + i), names[i]);
        t.RecalcLayout(); Dump(t);
        if (n == 8) { t.SetActiveTab(6); Dump(t); }
        t.DestroyWindow();
    }
    End();
}
