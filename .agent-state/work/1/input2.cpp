#include "mdi.h"
struct Bar : CMFCMenuBar { void PostNcDestroy() override {} };
struct Tool : CMFCToolBar { void PostNcDestroy() override {} };
struct Ed : CEdit { };
struct F : Frame { Bar bar; Tool tool; void OnRange(UINT id) { L("command %x", id); } void OnUp(CCmdUI* u) { u->Enable(); }
  BOOL PreTranslateMessage(MSG* m) override { return CMDIFrameWndEx::PreTranslateMessage(m); }
  BOOL OnCmdMsg(UINT id, int c, void* e, AFX_CMDHANDLERINFO* h) override { return CMDIFrameWndEx::OnCmdMsg(id, c, e, h); }
  DECLARE_MESSAGE_MAP() };
BEGIN_MESSAGE_MAP(F, CMDIFrameWndEx) ON_COMMAND_RANGE(0x7200, 0x720f, &F::OnRange) ON_COMMAND_RANGE(ID_FILE_NEW, ID_FILE_NEW, &F::OnRange) ON_UPDATE_COMMAND_UI_RANGE(0x7200, 0x720f, &F::OnUp) END_MESSAGE_MAP()
BYTE keys[256];
void Key(F& f, HWND to, UINT msg, UINT vk, const char* w, bool ctrl = false, bool shift = false, bool alt = false) {
    GetKeyboardState(keys); keys[VK_CONTROL] = ctrl ? 0x80 : 0; keys[VK_SHIFT] = shift ? 0x80 : 0; keys[VK_MENU] = alt ? 0x80 : 0; SetKeyboardState(keys);
    MSG m{to, msg, vk, 1}; L("%s msg %x vk %x", w, msg, vk); In i; BOOL r = f.PreTranslateMessage(&m); L("= %d focus %s popup %d", r, GetFocus() == f.m_hWnd ? "frame" : GetFocus() == f.bar.m_hWnd ? "bar" : GetFocus() == to ? "target" : GetFocus() ? "other" : "none", CMFCPopupMenu::GetActiveMenu() != 0);
    if (CMFCPopupMenu::GetActiveMenu()) { bool l = g_log; g_log = false; CMFCPopupMenu::GetActiveMenu()->SendMessage(WM_CLOSE); Pump(); g_log = l; }
    if (GetFocus() == f.bar.m_hWnd) { bool l = g_log; g_log = false; SetFocus(f); g_log = l; } }
int main() {
    Start(); F f; app.m_pMainWnd = &f; f.logMessages = false; g_log = false; app.InitKeyboardManager(); app.InitContextMenuManager(); f.LoadFrame(IDR); f.bar.Create(&f); f.EnableDocking(CBRS_ALIGN_ANY); f.bar.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&f.bar); f.tool.CreateEx(&f, TBSTYLE_FLAT, WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_GRIPPER | CBRS_SIZE_DYNAMIC, CRect(1,1,1,1), 0xe800); f.tool.InsertButton(CMFCToolBarButton(0x7205, -1, L"B")); { CMFCToolBarComboBoxButton cb(0x7208, -1, CBS_DROPDOWN, 80); cb.AddItem(L"one"); cb.AddItem(L"two"); f.tool.InsertButton(cb); f.tool.InsertButton(CMFCToolBarEditBoxButton(0x7209, -1, ES_AUTOHSCROLL, 80)); } f.tool.EnableDocking(CBRS_ALIGN_ANY); f.DockPane(&f.tool);
    CEdit onTool, onChild; onTool.Create(WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_WANTRETURN, CRect(0, 0, 40, 20), &f.tool, 900); f.ShowWindow(SW_SHOW); Child c; c.Open(f, L"one"); onChild.Create(WS_CHILD | WS_VISIBLE | ES_MULTILINE, CRect(0, 0, 40, 20), &c, 901); Pump(); g_log = true; L("accel %d", f.m_hAccelTable != 0);
    auto* combo = (CMFCToolBarComboBoxButton*)f.tool.GetButton(1); auto* edit = (CMFCToolBarEditBoxButton*)f.tool.GetButton(2); f.RecalcLayout(); Pump();
    HWND ce = combo->GetComboBox() ? ::GetWindow(combo->GetComboBox()->m_hWnd, GW_CHILD) : 0; HWND cx = combo->GetEditCtrl() ? combo->GetEditCtrl()->m_hWnd : 0; HWND eb = edit->GetEditBox() ? edit->GetEditBox()->m_hWnd : 0; L("combo %d edit %d box %d", combo->GetComboBox() != 0, cx != 0, eb != 0);
    struct { const char* n; HWND h; } t[] = {{"combo", combo->GetComboBox() ? combo->GetComboBox()->m_hWnd : 0}, {"combo child", ce}, {"combo edit", cx}, {"edit box", eb}};
    for (auto& x : t) { if (!x.h) continue; for (int own = 0; own < 2; ++own) { g_log = false; f.SetActiveWindow(); SetFocus(x.h); Pump(); SetFocus(x.h); g_log = true; L("==== %s focus ok %d", x.n, GetFocus() == x.h);
        auto k = [&](UINT m, UINT v, bool ct = false, bool sh = false, bool al = false) { g_log = false; SetFocus(x.h); g_log = true; Key(f, own ? f.m_hWnd : x.h, m, v, x.n, ct, sh, al); };
        k(WM_KEYDOWN, 'A', true); k(WM_KEYDOWN, 'N', true); k(WM_KEYDOWN, 'Q'); k(WM_KEYDOWN, VK_F5); k(WM_KEYDOWN, VK_LEFT); k(WM_KEYDOWN, 'Z'); k(WM_CHAR, 'q'); k(WM_SYSKEYDOWN, 'F', false, false, true); k(WM_KEYDOWN, VK_RETURN); k(WM_KEYDOWN, VK_ESCAPE); } }
    g_log = false; Done();
}
