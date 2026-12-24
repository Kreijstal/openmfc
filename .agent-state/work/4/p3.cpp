#include "dp.h"
static F* f1;
static void Offsets(P& a) {
    for (DWORD al : {CBRS_ALIGN_LEFT, CBRS_ALIGN_TOP, CBRS_ALIGN_RIGHT, CBRS_ALIGN_BOTTOM}) { ++quiet; a.SetPaneAlignment(al); --quiet;
        std::string s; for (CRect r : {CRect(500, 400, 600, 507), CRect(-50, -60, 10, 11), CRect(-50, -60, 700, 540), CRect(19, 19, 768, 541), CRect(20, 20, 769, 542), CRect(30, 40, 780, 551)}) { CPoint p = a.CalcCorrectOffset(r, 0); char b[50]; sprintf(b, "%d,%d  ", p.x, p.y); s += b; } Log(" %x %s", al, s.c_str());
    }
}
static void Slides(P& a, UINT mode, const char* t) {
    a.m_ahSlideMode = mode; puts(t); a.Slide(TRUE, FALSE); a.Dump("out"); a.Place("out"); Pump(); a.Dump("out later"); Log("cond %d stop %d %d", a.CheckAutoHideCondition(), a.CheckStopSlideCondition(0), a.CheckStopSlideCondition(1));
    a.Slide(FALSE, FALSE); a.Dump("in"); a.Place("in"); Pump(); 
    a.Slide(TRUE, TRUE); a.Dump("out t"); a.Place("out"); PumpFor(250); a.Dump("out t later"); a.Place("out"); CRect d; a.GetDefaultPaneDivider()->GetWindowRect(d); f1->ScreenToClient(d); Log("divider %s vis %d", R(d).c_str(), a.GetDefaultPaneDivider()->IsWindowVisible());
    a.Slide(TRUE, TRUE); a.Dump("out again"); PumpFor(250);
    a.Slide(FALSE, TRUE); a.Dump("in t"); a.Place("in"); PumpFor(250); a.Dump("in t later"); a.Place("in");
}
int main() {
    F* f = Start(); f1 = f; f->EnableDocking(CBRS_ALIGN_ANY); f->EnableAutoHidePanes(CBRS_ALIGN_ANY); f->ShowWindow(SW_SHOWNOACTIVATE); ++quiet;
    P b[4]; int i = 0; for (DWORD al : {CBRS_ALIGN_LEFT, CBRS_ALIGN_TOP, CBRS_ALIGN_RIGHT, CBRS_ALIGN_BOTTOM}) { b[i].Create(L"q", f, CSize(100, 90), TRUE, 200 + i, WS_CHILD | WS_VISIBLE | al); b[i].EnableDocking(CBRS_ALIGN_ANY); f->DockPane(&b[i]); ++i; }
    --quiet; Log("docked cond %d stop %d %d", b[0].CheckAutoHideCondition(), b[0].CheckStopSlideCondition(0), b[0].CheckStopSlideCondition(1)); ++quiet; b[0].Dump(""); --quiet; puts("docked slide"); b[0].Slide(FALSE, FALSE); b[0].Dump(""); b[0].Place("");b[0].Slide(TRUE, TRUE); PumpFor(100); b[0].Dump(""); b[0].Place("");
    CRect r(10, 20, 110, 220), s(110, 20, 114, 220); b[0].m_nSlideDelta = 16; b[0].CalcRectForSliding(r, s, 0); Log("%s %s", R(r).c_str(), R(s).c_str());b[0].OffsetRectForSliding(r, 0, 0); Log("%s %s", R(r).c_str(), R(s).c_str());
    for (i = 0; i < 4; ++i) { ++quiet; DWORD al = CBRS_ALIGN_LEFT << i; b[i].SetAutoHideMode(TRUE, al); PumpFor(400); Offsets(b[i]); --quiet; if (i<2) Offsets(b[i]);  r.SetRect(10, 20, 15, 27); b[i].SetPaneAlignment(al);  b[i].m_nSlideDelta = 16; b[i].CalcRectForSliding(r, s, 0); Log("%s %s", R(r).c_str(), R(s).c_str()); ++quiet; b[i].Dump(""); --quiet; if (!i || i == 3) { Slides(b[i], 1, "mode 1"); Slides(b[i], 2, "mode 2"); } }
    Done();
}
