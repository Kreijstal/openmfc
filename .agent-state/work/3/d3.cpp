#include "combo.h"
int main(){ Start(); Host h; h.CreateEx(0,AfxRegisterWndClass(0),L"h",WS_POPUP|WS_VISIBLE,0,0,500,300,0,0); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM)); Colors(); 
 for(LPCWSTR t:{L"",L"a",L"Label text",L"A much longer label for the page",L"A much longer label for the page and even longer than that one is"}) for(int w:{10,20,40,60,80,100,140,200,300}){ Combo c(9,-1,3,120); c.m_strText=t; Combo d(9,-1,3,120); d.m_strText=t; int a=0,b=0,left=0,right=0; CRect r(10,10,10+w,30); CClientDC dc(&h); dc.SelectObject(&afxGlobalData.fontRegular); 
  a=((CMFCToolBarButton&)c).CMFCToolBarButton::OnDrawOnCustomizeList(&dc,r,0); CSize e=dc.GetTextExtent(t); CDC m; m.CreateCompatibleDC(&dc); CBitmap bm; bm.CreateCompatibleBitmap(&dc,400,50); m.SelectObject(&bm); m.SelectObject(&afxGlobalData.fontRegular); m.FillSolidRect(0,0,400,50,0xff00ff); b=c.B::OnDrawOnCustomizeList(&m,r,0); 
  left=right=-1; for(int x=0;x<400;++x) if(m.GetPixel(x,11)==(afxGlobalData.clrBarShadow)){ if(left<0)left=x; right=x; } P("w%d ext%d base%d combo%d box %d..%d\n",w,e.cx,a,b,left,right); }
 Done(); }
