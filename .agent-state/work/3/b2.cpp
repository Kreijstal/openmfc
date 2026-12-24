#include "mi.h"
typedef CMenuImages C; typedef C::IMAGES_IDS I; typedef C::IMAGE_STATE S;
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0);
 Cv c; CDC d; d.Attach(c.d); char t[80]; const I Mx=C::IdMaximize;
 auto dr=[&](const char*n,S st=C::ImageBlack){ c.fill(0x00ff00); C::Draw(&d,Mx,CPoint(20,20),st); c.show(n); };
 puts("setcolor before init"); C::SetColor(C::ImageGray,RGB(1,2,3)); dr("gray",C::ImageGray); St("a");
 for(int st=0;st<7;++st){ C::SetColor((S)st,RGB(10,20,30)); sprintf(t,"setcolor %d",st); dr(t,(S)st); C::SetColor((S)st,RGB(50,60,70)); dr(" again",(S)st); C::SetColor((S)st,(COLORREF)-1); dr(" default",(S)st); }
 C::SetColor(C::ImageBlack,RGB(200,20,30)); for(int st=0;st<6;++st)dr("after black red",(S)st); C::SetColor(C::ImageGray,RGB(9,9,9)); dr("gray 9",C::ImageGray); dr("black",C::ImageBlack); dr("black2",C::ImageBlack2); C::SetColor(C::ImageBlack,-1); dr("black def",C::ImageBlack); C::SetColor(C::ImageGray,-1); dr("gray def",C::ImageGray);
 C::SetColor(C::ImageWhite,RGB(255,0,255)); dr("white magenta",C::ImageWhite); C::SetColor(C::ImageWhite,RGB(0,0,0)); dr("white black",C::ImageWhite); C::SetColor(C::ImageWhite,-1); dr("white def",C::ImageWhite);
 puts("cleanup"); C::CleanUp(); C::SetColor(C::ImageBlack,RGB(200,20,30)); dr("b"); C::CleanUp(); dr("b after cleanup");
 puts("createcopy"); { CMFCToolBarImages im; im.SetImageSize(CSize(5,5)); M::CreateCopy(im,RGB(7,8,9)); CSize s=im.GetImageSize(); printf("n %d %d %d trans %lx bits %d map %d\n",im.GetCount(),s.cx,s.cy,im.GetTransparentColor(),im.GetBitsPerPixel(),im.GetMapTo3DColors()); c.fill(0xff00); CAfxDrawState ds; im.PrepareDrawImage(ds); im.Draw(&d,20,20,6); im.EndDrawImage(ds); c.show("copy"); }
 { CMFCToolBarImages im; im.SetMapTo3DColors(FALSE); C::CleanUp(); M::CreateCopy(im,RGB(7,8,9)); CSize s=im.GetImageSize(); printf("uninit n %d %d %d trans %lx bits %d\n",im.GetCount(),s.cx,s.cy,im.GetTransparentColor(),im.GetBitsPerPixel()); }
 puts("point/size"); C::Size();
 for(int w:{-3,0,1,5,8,9,10,13,14,18,20,27,40}) for(int h:{0,9,18}){ c.fill(0xff00); C::Draw(&d,Mx,CPoint(20,20),C::ImageBlack,CSize(w,h)); sprintf(t,"p size %d %d",w,h); c.show(t); c.fill(0xff00); C::Draw(&d,Mx,CRect(20,20,60,51),C::ImageBlack,CSize(w,h)); sprintf(t,"r size %d %d",w,h); c.show(t);}
 for(int w=5;w<14;++w){ c.fill(0xff00); C::Draw(&d,Mx,CRect(20,20,20+w,20+w+1)); sprintf(t,"rect %d %d",w,w+1); c.show(t);}
 { c.fill(0xff00); C::Draw(&d,Mx,CRect(40,40,20,20)); c.show("inverted"); C::Draw(&d,Mx,CRect(0,0,0,0)); c.show("empty"); }
 for(int cx=8;cx<13;++cx){ c.fill(0xff00); C::Draw(&d,Mx,CRect(20,20,40,41),C::ImageBlack,CSize(cx,cx)); sprintf(t,"rs %d",cx); c.show(t); }
 fflush(stdout); TerminateProcess(GetCurrentProcess(),0);}
