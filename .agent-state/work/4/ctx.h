// A container window: a frame, in mode 1 with a document frame inside like an MDI child.
#pragma once
struct ChildFrame : Frame { BOOL IsFrameWnd() const override { return TRUE; } };
inline HMENU MakeMenu(const wchar_t* text) { HMENU m = CreateMenu(); std::wstring t(text); size_t a = 0; UINT id = 200; while (a < t.size()) { size_t b = t.find(L'|', a); if (b == std::wstring::npos) b = t.size(); std::wstring s = t.substr(a, b - a); if (s == L"-") AppendMenuW(m, MF_SEPARATOR, 0, nullptr); else { HMENU p = CreatePopupMenu(); AppendMenuW(p, MF_STRING, id++, s.c_str()); AppendMenuW(m, MF_POPUP, (UINT_PTR)p, s.c_str()); } a = b + 1; } return m; }
inline void DumpMenu(HMENU m, const char* n) { std::string s; for (int i = 0; i < GetMenuItemCount(m); ++i) { wchar_t b[60]{}; GetMenuStringW(m, i, b, 60, MF_BYPOSITION); char c[100]; sprintf(c, "[%S%s%s]", b, GetSubMenu(m, i) ? ">" : "", GetMenuState(m, i, MF_BYPOSITION) & MF_SEPARATOR ? "sep" : ""); s += c; } L("menu %s: %s", n, s.c_str()); }
struct Ctx {
    Doc* doc; Item* it; Frame* main; Frame* frame; View* view;
    Ctx(int mode, bool compound = false) { bool on = g_on; g_on = false; doc = new Doc(compound); main = new Frame; main->Create(nullptr, L"Main", WS_OVERLAPPEDWINDOW, CRect(0, 0, 500, 400)); CMenu m; m.CreateMenu(); CMenu p; p.CreatePopupMenu(); p.AppendMenu(MF_STRING, 100, L"New"); m.AppendMenu(MF_POPUP, (UINT_PTR)p.Detach(), L"File"); p.CreatePopupMenu(); p.AppendMenu(MF_STRING, 101, L"X"); m.AppendMenu(MF_POPUP, (UINT_PTR)p.Detach(), L"View"); main->SetMenu(&m); m.Detach();
        frame = main; if (mode) { frame = new ChildFrame; frame->name = "child"; frame->Create(nullptr, L"Child", WS_CHILD | WS_VISIBLE | WS_CAPTION, CRect(10, 10, 400, 300), main); }
        view = new View; CCreateContext cc{}; cc.m_pCurrentDoc = doc; view->Create(nullptr, nullptr, WS_CHILD | WS_VISIBLE, CRect(0, 0, 300, 200), frame, AFX_IDW_PANE_FIRST, &cc); frame->SetActiveView(view); main->ShowWindow(SW_SHOWNOACTIVATE); it = new Item(doc); auto* t = new CMultiDocTemplate(0, RUNTIME_CLASS(COleDocument), RUNTIME_CLASS(CFrameWnd), RUNTIME_CLASS(View)); t->m_hMenuInPlace = MakeMenu(L"File|-|View|-|Window"); t->AddDocument(doc); g_on = on; }
    void Title() { CString s; main->GetWindowText(s); L("title %S", s.GetString()); if (frame != main) { frame->GetWindowText(s); L("child %S", s.GetString()); } }
};
