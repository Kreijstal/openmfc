#define ITEMBASE COleDocObjectItem
#define DOCITEM
#define OLEMAPS
#include "ipm.h"
// Which functions run with the module state of the hook?
#include "ipmap.h"
AFX_MODULE_STATE* own; std::string seen;
struct Fr : FrameT<CFrameWnd> {};
int main(int, char**) {
    Init(); own = AfxGetModuleState();
    Kinds([](Setup& s) { VARS logFrames = false; AFX_MODULE_STATE* other = new AFX_MODULE_STATE(FALSE, AfxWndProc, _MFC_VER); other->m_pCurrentWinApp = own->m_pCurrentWinApp;
        printf("hook state own %d\n", hook->State() == own); hook->State() = other;
        stateLog = [&] { return AfxGetModuleState() == other ? "O" : "-"; }; CMenu m; m.CreateMenu(); RECT r{}, b{1, 2, 3, 4}; OLEMENUGROUPWIDTHS w{}; MSG k{main->m_hWnd, WM_KEYDOWN, 'Z'}; HWND h;
        CALL(f->GetWindow(&h)); CALL(f->GetBorder(&r)); CALL(f->RequestBorderSpace(&b)); CALL(f->SetBorderSpace(&b)); CALL(f->SetActiveObject(&v, L"n")); HMENU raw = CreateMenu(); CALL(f->InsertMenus(raw, &w)); CALL(f->RemoveMenus(raw)); CALL(f->SetMenu(0, 0, 0)); CALL(f->SetStatusText(L"x")); CALL(f->EnableModeless(0)); CALL(f->EnableModeless(1)); CALL(f->TranslateAccelerator(&k, 1)); CALL(f->ContextSensitiveHelp(1)); CALL(f->ContextSensitiveHelp(0));
        VCALL(hook->OnRecalcLayout()); VCALL(hook->OnActivate(1)); ICALL(hook->OnDocActivate(0)); ICALL(hook->OnDocActivate(1)); ICALL(hook->OnPreTranslateMessage(&k)); VCALL(hook->OnEnableModeless(0)); VCALL(hook->OnEnableModeless(1)); ICALL(hook->OnContextHelp(1)); ICALL(hook->OnUpdateFrameTitle()); s.item->InHelp() = 1; VCALL(hook->OnPaletteChanged(main)); 
        CComQIPtr<IOleCommandTarget> t(f); viewCmd = [&](UINT, int, void*, AFX_CMDHANDLERINFO*) { Log("cmd"); return -1; }; OLECMD c{2, 0}; CALL(t->QueryStatus(0, 1, &c, 0)); CALL(t->Exec(0, 2, 0, 0, 0));
        hook->State() = own; stateLog = nullptr;
    }, {0});
    Done();
}
