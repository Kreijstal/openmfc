#include "tt.h"
App app;
struct Acc : CMFCToolBar { using CMFCToolBar::m_ImagesLocked; };
static HBITMAP Bmp(int w, int h, COLORREF c) { CClientDC dc(0); HBITMAP b = ::CreateCompatibleBitmap(dc, w, h); CDC m; m.CreateCompatibleDC(&dc); HGDIOBJ o = ::SelectObject(m, b); m.FillSolidRect(0, 0, w, h, c); ::SelectObject(m, o); return b; }
static HICON Ico(int w, COLORREF c) { ICONINFO ii{TRUE, 0, 0, 0, 0}; ii.hbmColor = Bmp(w, w, c); std::vector<BYTE> z(w * w); ii.hbmMask = ::CreateBitmap(w, w, 1, 1, z.data()); return ::CreateIconIndirect(&ii); }
static void Px(TTabs* t) { auto& im = ((Acc*)(CMFCToolBar*)&t->m_wndToolBar)->m_ImagesLocked; CSize s = im.GetImageSize(); P(" locked n%d %dx%d alpha %d transp %lx:", im.GetCount(), (int)s.cx, (int)s.cy, im.GetBitsPerPixel(), im.GetTransparentColor()); if (im.GetCount()) { CClientDC dc(0); CDC m; m.CreateCompatibleDC(&dc); CBitmap b; b.Attach(Bmp(100, 100, RGB(9, 9, 9))); auto* o = m.SelectObject(&b); for (int i = 0; i < im.GetCount(); ++i) { m.FillSolidRect(0, 0, 100, 100, RGB(9, 9, 9)); CAfxDrawState ds; im.PrepareDrawImage(ds); im.Draw(&m, 0, 0, i); im.EndDrawImage(ds); P(" %06lx", m.GetPixel(s.cx / 2, s.cy / 2)); } m.SelectObject(o); } P("\n"); auto& tb = (CMFCToolBar&)t->m_wndToolBar; for (int i = 0; i < tb.GetCount(); ++i) P("  %d '%S' img %d id %x st %x\n", i, (LPCWSTR)tb.GetButton(i)->m_strText, tb.GetButton(i)->GetImage(), tb.GetButton(i)->m_nID, tb.GetButton(i)->m_nStyle); }
int main() {
    Init(); static Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500)); f.EnableDocking(CBRS_ALIGN_ANY);
    for (int k = 0; k < 8; ++k) { P("==== lists: images %d icons %d toolbar %d\n", k & 1, (k & 2) / 2, (k & 4) / 4);
        BarTabs b; b.SetMode2003(TRUE); auto* t = new TTabs; b.Create(L"S", &f, CRect(0, 0, 200, 400), 900, WS_CHILD | WS_VISIBLE); b.Swap(t); b.CWnd::SetWindowPos(0, 0, 0, 220, 420, SWP_NOZORDER | SWP_NOACTIVATE);
        CButton w[4]; int ic[4] = {2, 3, -1, 0}; for (int i = 0; i < 4; ++i) { wchar_t s[9]; wsprintf(s, L"W%d", i); w[i].Create(s, WS_CHILD, CRect(0,0,10,10), t, 300 + i); t->AddControl(&w[i], s, ic[i], 1); }
        CImageList il, tl; il.Create(20, 20, ILC_COLOR24 | ILC_MASK, 4, 1); tl.Create(18, 18, ILC_COLOR24 | ILC_MASK, 4, 1); for (int i = 0; i < 4; ++i) { il.Add(CBitmap::FromHandle(Bmp(20, 20, 0x100000 + i)), RGB(255, 0, 255)); tl.Add(CBitmap::FromHandle(Bmp(18, 18, 0x200000 + i)), RGB(255, 0, 255)); }
        if (k & 1) t->SetImageList(il.GetSafeHandle()); if (k & 2) { t->SetTabHicon(1, Ico(24, 0x300001)); t->SetTabHicon(2, Ico(24, 0x300002)); } if (k & 4) { t->m_imagesToolbar.Create(&tl); t->m_sizeToolbarImage = CSize(18, 18); }
        t->SetVisiblePageButtons(1); TR(t->RecalcLayout()); Px(t); t->ShowTab(2, FALSE, TRUE, FALSE); t->SetActiveTab(3); Px(t); (CMFCToolBar&)t->m_wndToolBar; t->m_wndToolBar.CMFCToolBar::OnUpdateCmdUI(&f, FALSE); ((CMFCToolBar&)t->m_wndToolBar).OnUpdateCmdUI(&f, FALSE); Px(t); b.DestroyWindow(); }
    DONE;
}
