#include "fx.h"
bool on = false; 
struct Item : COleClientItem { Item(COleDocument* d) : COleClientItem(d) {} void OnGetItemPosition(CRect& r) override { P("  item position\n"); r = CRect(10, 10, 60, 60); } BOOL OnChangeItemPosition(const CRect& r) override { P("  item change\n"); return COleClientItem::OnChangeItemPosition(r); } };
struct Doc : COleDocument { Doc() { m_bAutoDelete = FALSE; } };
struct Frame : CFrameWndEx { void PostNcDestroy() override {} COleClientItem* it = nullptr; COleClientItem* GetInPlaceActiveItem() override { if (on) P(" GetItem\n"); return on ? it : nullptr; }
  void AdjustClientArea() override { if (on) P(" AdjustClientArea\n"); CFrameWndEx::AdjustClientArea(); } BOOL NegotiateBorderSpace(UINT n, LPRECT r) override { if (on) P(" negotiate %d\n", n); return CFrameWndEx::NegotiateBorderSpace(n, r); } void Item() { ActiveItemRecalcLayout(); } };
int main() {
    Start(L"Z2Test"); Doc d; Item i(&d); Frame f; f.it = &i; theApp.m_pMainWnd = &f; f.Create(nullptr, L"F", WS_OVERLAPPEDWINDOW, CRect(50, 60, 450, 360)); f.EnableDocking(CBRS_ALIGN_ANY); f.ShowWindow(SW_SHOW); PumpAll(); on = true;
    P("recalc\n"); f.RecalcLayout(TRUE); P("adjust\n"); f.AdjustDockingLayout(); P("size\n"); f.SetWindowPos(nullptr, 0, 0, 380, 280, SWP_NOMOVE | SWP_NOZORDER);
    on = false; P("direct\n"); f.DestroyWindow(); f.it = nullptr; End();
}
