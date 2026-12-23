#include "tt.h"
#include <afxvisualmanageroffice2007.h>
#include <afxvisualmanagerwindows7.h>
App app;
struct G : AFX_GLOBAL_DATA { using AFX_GLOBAL_DATA::m_dblRibbonImageScale; using AFX_GLOBAL_DATA::m_nTextHeightHorz; };
struct Acc : CMFCToolBar { using CMFCToolBar::m_sizeButtonLocked; using CMFCToolBar::m_sizeImageLocked; };
static HBITMAP Bmp(int w, int h) { CClientDC dc(0); return ::CreateCompatibleBitmap(dc, w, h); }
int main() {
    Init(); static Frame f; f.Create(nullptr, L"f", WS_POPUP | WS_VISIBLE, CRect(0, 0, 600, 500)); f.EnableDocking(CBRS_ALIGN_ANY);
    for (int vm = 0; vm < 3; ++vm) for (double sc : {0.0, 1.5}) for (int cx : {0, 4, 8, 12, 20}) { 
        if (vm && (cx == 4 || cx == 12)) continue; CMFCVisualManager::SetDefaultManager(vm == 0 ? RUNTIME_CLASS(CMFCVisualManager) : vm == 1 ? RUNTIME_CLASS(CMFCVisualManagerOffice2007) : RUNTIME_CLASS(CMFCVisualManagerOfficeXP));
        double old = ((G*)GetGlobalData())->m_dblRibbonImageScale; if (sc) { GetGlobalData()->EnableRibbonImageScale(TRUE); ((G*)GetGlobalData())->m_dblRibbonImageScale = sc; }
        P("== vm %d scale %d/10 image %d on %d extra %d,%d\n", vm, (int)(GetGlobalData()->GetRibbonImageScale() * 10), cx, GetGlobalData()->IsRibbonImageScaleEnabled(), (int)CMFCVisualManager::GetInstance()->GetButtonExtraBorder().cx, (int)CMFCVisualManager::GetInstance()->GetButtonExtraBorder().cy);
        BarTabs b; b.SetMode2003(TRUE); auto* t = new TTabs; b.Create(L"S", &f, CRect(0, 0, 200, 400), 900, WS_CHILD | WS_VISIBLE); b.Swap(t); b.CWnd::SetWindowPos(0, 0, 0, 120, 220, SWP_NOZORDER | SWP_NOACTIVATE);
        CButton w[5]; for (int i = 0; i < 5; ++i) { wchar_t s[9]; wsprintf(s, L"W%d", i); w[i].Create(s, WS_CHILD, CRect(0,0,10,10), t, 300 + i); t->AddControl(&w[i], s, 4 - i, 1); }
        CImageList il; if (cx) { il.Create(cx, cx + 2, ILC_COLOR24 | ILC_MASK, 5, 1); for (int i = 0; i < 5; ++i) il.Add(CBitmap::FromHandle(Bmp(cx, cx + 2)), RGB(255, 0, 255)); t->SetImageList(il.GetSafeHandle()); }
        t->SetVisiblePageButtons(1); t->RecalcLayout(); auto* a = (Acc*)(CMFCToolBar*)&t->m_wndToolBar; P(" btn %d,%d img %d,%d get %d,%d\n", (int)a->m_sizeButtonLocked.cx, (int)a->m_sizeButtonLocked.cy, (int)a->m_sizeImageLocked.cx, (int)a->m_sizeImageLocked.cy, (int)a->GetButtonSize().cx, (int)a->GetButtonSize().cy); DumpTabs(t); b.DestroyWindow(); if (sc) { GetGlobalData()->EnableRibbonImageScale(FALSE); ((G*)GetGlobalData())->m_dblRibbonImageScale = old; } }
    ((G*)GetGlobalData())->m_nTextHeightHorz = 25; { BarTabs b; b.SetMode2003(TRUE); auto* t = new TTabs; b.Create(L"S", &f, CRect(0, 0, 200, 400), 900, WS_CHILD | WS_VISIBLE); b.Swap(t); b.CWnd::SetWindowPos(0, 0, 0, 120, 220, SWP_NOZORDER | SWP_NOACTIVATE); P("text 25\n"); DumpTabs(t); }
    DONE;
}
