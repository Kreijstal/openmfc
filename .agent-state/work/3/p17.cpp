#include "tt.h"
#include <afxpropertysheet.h>
App app;
extern "C" void Ensure(void*, int) __asm__("?EnsureVisible@CMFCOutlookBarPaneList@@AEAAXH@Z");
extern "C" int Send(void*, const void*) __asm__("?OnSendCommand@CMFCOutlookBarPaneList@@EEAAHPEBVCMFCToolBarButton@@@Z");
struct List : CMFCOutlookBarPane { CPropertySheet* m_pParent; using CMFCOutlookBarPane::m_iFirstVisibleButton; using CMFCOutlookBarPane::m_iScrollOffset; };
int main() {
    Init(); static Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500)); auto* l = new List; l->Create(&f); 
    for (int i = 0; i < 9; ++i) l->AddButton(::LoadIcon(0, IDI_APPLICATION), i % 2 ? L"text" : L"", 700 + i);
    CPropertySheet s(L"x"); CPropertyPage pg[9]; for (auto& p : pg) s.AddPage(&p); l->m_pParent = &s;
    for (int h : {60, 0, 1, 10, 200, 20, 40, 41, 42, 43, 44, 84, 85, 300, 30}) { l->CWnd::SetWindowPos(0, 0, 0, 100, h, SWP_NOZORDER | SWP_NOACTIVATE); P("== %d\n", h); srand(4); for (int k = 0; k < 14; ++k) { int i = k < 2 ? 8 * k : rand() % 9; Ensure(l, i); CRect c; l->GetClientRect(c); CRect b = l->GetButton(i)->Rect(); P(" %d: first %d off %d rect %s in %d\n", i, l->m_iFirstVisibleButton, l->m_iScrollOffset, R(b).c_str(), (int)c.bottom); } }
    for (int i : {3, 8, 0}) P("send %d active %d\n", Send(l, l->GetButton(i)), s.GetActiveIndex());
    DONE;
}
