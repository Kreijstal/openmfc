#define ITEMBASE COleDocObjectItem
#define DOCITEM
#define OLEMAPS
#include "ipm.h"
#include "ipmap.h"
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS logFrames = false; CComQIPtr<IOleCommandTarget> t(f);
        v.logQI = true; ICALL(hook->DoContextSensitiveHelp(1)); v.logQI = false;
        for (LRESULT r : {0, 1, 5}) { paletteResult = r; ICALL(hook->OnQueryNewPalette()); }
        viewCmd = [&](UINT id, int c, void* e, AFX_CMDHANDLERINFO* i) { if (id != 402) return -1; if (c == CN_UPDATE_COMMAND_UI && !i) { ((CCmdUI*)e)->Enable(TRUE); Log("flag%lx", ((COleCmdUI*)e)->m_nCmdTextFlag); return 1; } return 0; }; CALL(t->Exec(0, 2, 0, 0, 0)); OLECMD c{2, 0}; CALL(t->QueryStatus(0, 1, &c, 0)); struct { OLECMDTEXT t; WCHAR m[20]; } x{}; x.t.cmdtextf = 2; x.t.cwBuf = 10; CALL(t->QueryStatus(0, 1, &c, &x.t));
        viewCmd = [&](UINT id, int c, void* e, AFX_CMDHANDLERINFO* i) { if (c == CN_UPDATE_COMMAND_UI && !i) { ((CCmdUI*)e)->Enable(TRUE); if (id == 402) ((CCmdUI*)e)->SetText(L"0123456789"); return 1; } return 1; }; OLECMD two[3] = {{2, 0}, {1, 0}, {77, 0}}; CALL(t->QueryStatus(0, 3, two, &x.t)); printf("%lu %s\n", x.t.cwActual, Narrow(x.t.rgwz).c_str()); std::swap(two[0], two[1]); CALL(t->QueryStatus(0, 3, two, &x.t)); printf("%lu %s\n", x.t.cwActual, Narrow(x.t.rgwz).c_str()); viewCmd = nullptr;
        // no window of the server
        HWND w = s.item->m_hWndServer; s.item->m_hWndServer = 0; s.item->InHelp() = 1; ICALL(hook->OnMenuSelect(1, 0, 0)); CMenu pop; pop.CreatePopupMenu(); ICALL(hook->OnInitMenuPopup(&pop, 1, 0)); VCALL(hook->OnPaletteChanged(main)); ICALL(hook->OnQueryNewPalette()); s.item->m_hWndServer = w; s.item->InHelp() = 0;
        // no active object
        f->SetActiveObject(0, 0); trace.clear(); s.item->InHelp() = 1; ICALL(hook->OnMenuSelect(1, 0, 0)); ICALL(hook->OnInitMenuPopup(&pop, 1, 0)); VCALL(hook->OnPaletteChanged(main)); ICALL(hook->OnQueryNewPalette()); VCALL(hook->OnInitMenu(0)); printf("in %d\n", s.item->InHelp()); CALL(t->Exec(0, 2, 0, 0, 0)); f->SetActiveObject(&v, L"n"); trace.clear();
        // view gone
        CView* view = s.item->m_pView; s.item->m_pView = 0; printf("window %d\n", s.item->GetInPlaceWindow() != 0); VCALL(hook->OnPaletteChanged(main)); s.item->m_pView = view; puts("ok");
    }, {0});
    Done();
}
