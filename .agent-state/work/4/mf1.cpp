#include "mf.h"
void All(M&m,HDC a){
 State("attr",a);
 int tabs[]={40,90}; int dx[]={5,6,7,8,9,10,11,12}; CRect r(1,2,60,40), x(3,3,9,9); DRAWTEXTPARAMS tp={sizeof tp,4,2,3,0}; wchar_t buf[64]=L"ab\tcd\nef ghij klmnop";
 P(m.m_hDC!=0);P(m.m_hAttribDC==a); P(m.m_bPrinting);
 PT(m.SetViewportOrg(5,6)); PT(m.OffsetViewportOrg(2,3)); SZ(m.SetViewportExt(10,20)); SZ(m.ScaleViewportExt(2,1,3,1)); SZ(m.ScaleViewportExt(2,0,3,1)); State("attr",a);
 P(m.SetMapMode(MM_ANISOTROPIC)); SZ(m.SetWindowExt(100,100)); SZ(m.SetViewportExt(200,300)); SZ(m.ScaleViewportExt(1,2,1,3)); State("attr",a); P(m.SetMapMode(MM_TEXT)); PT(m.SetViewportOrg(0,0));
 CRect c(7,7,7,7); P(m.GetClipBox(c)); R("clip",c); P(m.PtVisible(1,1)); P(m.PtVisible(-10,1)); P(m.RectVisible(CRect(0,0,5,5))); P(m.RectVisible(CRect(-10,-10,-5,-5)));P(m.RectVisible(0));
 P(m.TextOut(3,4,L"hello",5)); P(m.TextOut(3,4,L"hello",0));P(m.TextOut(3,4,L"hello",-1));P(m.TextOut(3,4,0,0)); State("attr",a);
 P(m.ExtTextOut(3,4,0,0,L"hello",5,0));P(m.ExtTextOut(3,4,ETO_OPAQUE,x,L"hello",5,dx));P(m.ExtTextOut(3,4,ETO_CLIPPED,x,L"hello",3,0));P(m.ExtTextOut(3,4,ETO_OPAQUE,x,0,0,0)); State("attr",a);
 SZ(m.TabbedTextOut(3,4,L"a\tb\tc",5,0,0,0));SZ(m.TabbedTextOut(3,4,L"a\tb\tc",5,1,tabs,3));SZ(m.TabbedTextOut(3,4,L"a\tb\tc",5,2,tabs,3));SZ(m.TabbedTextOut(3,4,L"abc",3,2,tabs,3)); State("attr",a);
 r=CRect(1,2,60,40); P(m.DrawText(L"hello world",11,r,DT_LEFT)); R("r",r);P(m.DrawText(L"hello world",-1,r,DT_CALCRECT|DT_WORDBREAK)); R("r",r); r=CRect(1,2,60,40);P(m.DrawText(L"hello",5,r,DT_CENTER|DT_VCENTER|DT_SINGLELINE));P(m.DrawText(L"hello",5,r,DT_RIGHT|DT_NOCLIP));P(m.DrawText(L"",0,r,DT_RIGHT)); P(m.DrawText(L"a&b\tc",5,r,DT_EXPANDTABS));
 P(m.DrawTextEx(buf,-1,r,DT_WORDBREAK,&tp)); R("r",r); printf("  drawn %u\n",tp.uiLengthDrawn);P(m.DrawTextEx(buf,5,r,DT_EXPANDTABS|DT_TABSTOP,&tp));P(m.DrawTextEx(buf,5,r,DT_CALCRECT,&tp));R("r",r); P(m.DrawTextEx(buf,5,r,0,0)); State("attr",a);
 V(m.AdjustCP(17)); State("attr",a);
 for(UINT al:{TA_UPDATECP,TA_UPDATECP|TA_RIGHT,TA_UPDATECP|TA_CENTER,TA_UPDATECP|TA_BOTTOM,TA_UPDATECP|TA_BASELINE,TA_CENTER,TA_RIGHT}){ printf("align %x\n",al); P(m.SetTextAlign(al)); PT(m.MoveTo(100,50)); State("attr",a); V(m.AdjustCP(17)); State("attr",a);
  P(m.TextOut(3,4,L"hello",5));State("attr",a);P(m.ExtTextOut(3,4,0,0,L"hello",5,0));State("attr",a);P(m.ExtTextOut(3,4,0,0,L"hello",5,dx));State("attr",a);SZ(m.TabbedTextOut(3,4,L"a\tb\tc",5,1,tabs,3));State("attr",a); r=CRect(1,2,60,40);P(m.DrawText(L"hello",5,r,0));State("attr",a);P(m.DrawTextEx(buf,5,r,0,0));State("attr",a);}
 P(m.SetTextAlign(0));
 int q=NEWFRAME; P(m.Escape(QUERYESCSUPPORT,4,(LPCSTR)&q,0)); P(m.Escape(MFCOMMENT,4,"abcd",0)); int o=77; P(m.Escape(GETSCALINGFACTOR,0,0,&o)); P(m.Escape(9999,4,"abcd",&o));P(m.Escape(9999,0,0,0)); P(m.Escape(GETPHYSPAGESIZE,0,0,&o)); printf(" o %d\n",o);
 P(m.SaveDC()); P(m.RestoreDC(-1)); V(m.SetTextColor(255)); V(m.SetBkColor(65280)); P(m.SetBkMode(TRANSPARENT)); CFont f; f.CreateFontW(20,0,0,0,400,0,0,0,0,0,0,0,0,L"Arial"); P(m.SelectObject(&f)!=0); State("attr",a); P(a&&GetCurrentObject(a,OBJ_FONT)==f.m_hObject); P(m.SelectStockObject(SYSTEM_FONT)!=0);
}
int main(int c,char**v){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 for(int enh=0;enh<2;++enh)for(int at=0;at<2;++at){ printf("######## enh %d attr %d\n",enh,at); M m; printf("new %p %p %d\n",m.m_hDC,m.m_hAttribDC,m.m_bPrinting); if(enh)P(m.CreateEnhanced(0,0,0,0)); else P(m.Create()); printf("attr is hdc %d null %d\n",m.m_hAttribDC==m.m_hDC,m.m_hAttribDC==0);
  HDC a=0; if(at){ a=CreateCompatibleDC(0); SelectObject(a,CreateBitmap(300,200,1,1,0)); IntersectClipRect(a,0,0,150,100);} V(m.SetAttribDC(a)); All(m,a);
  if(enh)DumpE(m.CloseEnhanced()); else DumpW(m.Close()); printf("closed %p %p\n",m.m_hDC,m.m_hAttribDC); P(m.Close()==0); }
 puts("### no dc"); { M m; All(m,0);} END; }
