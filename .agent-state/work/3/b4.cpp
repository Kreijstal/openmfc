#include "mi.h"
typedef CMenuImages C; typedef C::IMAGES_IDS I; typedef C::IMAGE_STATE S;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 { CMFCToolBarImages im; M::CreateCopy(im,RGB(7,8,9)); CSize s=im.GetImageSize(); printf("fresh copy n %d %d %d trans %lx\n",im.GetCount(),s.cx,s.cy,im.GetTransparentColor()); }
 C::Size(); C::CleanUp(); 
 for(int st=0;st<7;++st){ C::SetColor((S)st,RGB(1,2,3)); printf("after cleanup setcolor %d\n",st); St("x"); C::CleanUp(); C::SetColor((S)st,(COLORREF)-1); St("y"); C::CleanUp();}
 { C::Size(); CMFCToolBarImages im; im.SetMapTo3DColors(FALSE); im.SetTransparentColor(RGB(1,1,1)); im.SetLightPercentage(77); im.SetImageSize(CSize(3,3)); M::CreateCopy(im,RGB(0,0,0)); T&t=*(T*)&im; printf("copy black: n %d trans %lx map %d light %d valid %d user %d ro %d\n",im.GetCount(),im.GetTransparentColor(),im.GetMapTo3DColors(),im.GetLightPercentage(),im.IsValid(),im.IsUserImagesList(),im.IsReadOnly());
  M::CreateCopy(im,RGB(255,0,255)); printf("copy magenta: n %d\n",im.GetCount()); M::CreateCopy(im,(COLORREF)-1); printf("copy -1: n %d valid %d\n",im.GetCount(),im.IsValid());
  Cv c; CDC d; d.Attach(c.d); CAfxDrawState ds; im.PrepareDrawImage(ds); im.Draw(&d,20,20,6); im.EndDrawImage(ds); c.show("copy -1"); 
  C::SetColor(C::ImageBlack,RGB(200,0,0)); M::CreateCopy(im,RGB(1,2,3)); c.fill(0xff00); im.PrepareDrawImage(ds); im.Draw(&d,20,20,6); im.EndDrawImage(ds); c.show("copy of red");
  C::CleanUp(); C::SetColor(C::ImageBlack,RGB(200,0,0)); for(int s=0;s<6;++s){c.fill(0xff00); C::Draw(&d,C::IdMaximize,CPoint(20,20),(S)s); c.show("others after red black");}
 // clipped/other dc
 }
 fflush(stdout); TerminateProcess(GetCurrentProcess(),0);}
