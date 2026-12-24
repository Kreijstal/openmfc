#include "dock.h"
App app;
static LogSite* S(DWORD al, const char* nm) { auto* s = new LogSite; g_names[s] = nm; s->Create(al | WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), g_frame, 0, 0); s->ResizeDockSite(600, 400); return s; }
static Bar* B(int id, int cx, int cy) { auto* b = new Bar; b->Make(g_frame, id, cx, cy); return b; }
static CDockingPanesRow* Rw(Bar* b) { return (CDockingPanesRow*)X(b)->m_pDockBarRow; }
static void Dock(CDockSite* s, Bar* b, AFX_DOCK_METHOD m, CDockingPanesRow* into, int x) { CRect r; into->GetWindowRect(r); SetCursorPos(r.left + 3, r.top + 3); b->PrepareToDock(s, m); CRect q(r.left + x, r.top, r.left + x + 50, r.top + 20); if (r.Height() > r.Width()) q = CRect(r.left, r.top + x, r.left + 20, r.top + x + 50); DO(s->DockPane(b, m, q)); }
int main() { Start(); MakeFrame(); int id = 1;
  for (DWORD al : {CBRS_ALIGN_TOP, CBRS_ALIGN_LEFT, CBRS_ALIGN_BOTTOM, CBRS_ALIGN_RIGHT}) for (int a : {0, 1}) {
    printf("== extra al %x a %d\n", al, a); auto* s = S(al, "s"); auto *b = B(id++, 60, 20), *c = B(id++, 50, 30), *d = B(id++, 40, 25), *e = B(id++, 40, 25);
    b->PrepareToDock(s, DM_STANDARD); s->DockPane(b, DM_STANDARD, 0); d->PrepareToDock(s, DM_STANDARD); s->DockPane(d, DM_STANDARD, 0); Rw(b)->SetExtra(40, (AFX_ROW_ALIGNMENT)a); Dump(s, "start");
    Dock(s, c, DM_MOUSE, Rw(b), 100); Dump(s, "c"); Dock(s, e, DM_MOUSE, Rw(b), 200); Dump(s, "e"); DO(c->UndockPane(FALSE)); Dump(s, "undock"); DO(Rw(e)->Resize(5)); Dump(s, "resize"); DO(s->ShowPane(e, 0, 0, 0)); Dump(s, "hide"); DO(s->ShowPane(e, 1, 0, 0)); Dump(s, "show"); s->DestroyWindow(); }
  for (int hid = 0; hid < 4; ++hid) { printf("== swap hid %d\n", hid); auto* s = S(CBRS_ALIGN_TOP, "s"); Bar* b[3]; for (auto& q : b) { q = B(id++, 50, 20 + id % 7); q->PrepareToDock(s, DM_STANDARD); s->DockPane(q, DM_STANDARD, 0); }
    if (hid < 3) s->ShowPane(b[hid], 0, 0, 0); Dump(s, "start"); auto ro = [&](int i) { auto& l = X(s)->m_lstDockBarRows; return (CDockingPanesRow*)l.GetAt(l.FindIndex(i)); };
    for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) { printf("%d %d\n", i, j); DO(s->SwapRows(ro(i), ro(j))); Dump(s, "after"); }
    if (hid < 3) { DO(b[hid]->UndockPane(FALSE)); Dump(s, "undock hidden"); auto* q = b[(hid + 1) % 3]; s->ShowPane(q, 0, 1, 0); Dump(s, "hide delay"); DO(q->UndockPane(TRUE)); Dump(s, "undock delay"); }
    s->DestroyWindow(); }
  { puts("== hidden row"); auto* s = S(CBRS_ALIGN_TOP, "s"); auto *b = B(id++, 60, 20), *c = B(id++, 50, 30), *d = B(id++, 40, 25); for (auto* q : {b, d}) { q->PrepareToDock(s, DM_STANDARD); s->DockPane(q, DM_STANDARD, 0); } Dock(s, c, DM_MOUSE, Rw(b), 100); s->ShowPane(b, 0, 0, 0); s->ShowPane(c, 0, 0, 0); Dump(s, "hidden"); DO(printf("%d\n", s->ResizeRow(Rw(b), 50, TRUE))); Dump(s, "50"); DO(printf("%d\n", s->ResizeRow(Rw(b), 40, FALSE))); Dump(s, "40"); DO(s->RemovePane(c, DM_STANDARD)); Dump(s, "removed"); DO(s->ShowPane(b, 1, 0, 0)); Dump(s, "shown"); s->DestroyWindow(); }
  { puts("== direct"); for (DWORD al : {CBRS_ALIGN_TOP, CBRS_ALIGN_LEFT}) for (int a : {0, 1}) for (int k = 0; k < 6; ++k) { auto* s = S(al, "s"); auto *b0 = B(id++, 60, 20), *b = B(id++, 60, 20), *c = B(id++, 50, 15); b0->PrepareToDock(s, DM_STANDARD); s->DockPane(b0, DM_STANDARD, 0); b->PrepareToDock(s, DM_STANDARD); s->DockPane(b, DM_STANDARD, 0); auto* r = Rw(b); r->SetExtra(40, (AFX_ROW_ALIGNMENT)a);
    CRect qs[] = {{0, 0, 0, 0}, {5, 5, 5, 5}, {120, 33, 170, 60}, {-10, -10, 60, 90}, {80, 90, 70, 20}}; c->PrepareToDock(s, DM_STANDARD); printf("al %x a %d k %d\n", al, a, k); DO(r->AddPane(c, DM_STANDARD, k < 5 ? (LPCRECT)qs[k] : 0, 0)); Dump(s, "s"); s->DestroyWindow(); } }
  DONE; }
