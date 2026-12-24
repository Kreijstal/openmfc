#include "pf.h"
#include <afxmenuimages.h>
int cnt(CDC&m){ int n=0; for(int x=0;x<20;++x)for(int y=0;y<20;++y) n+=GetPixel(m,x,y)!=0x808080; return n; }
int main(){ MakeMain(); CClientDC s(0); CDC m; m.CreateCompatibleDC(&s); CBitmap b; b.CreateCompatibleBitmap(&s,40,40); m.SelectObject(&b); auto clr=[&]{ m.FillSolidRect(0,0,40,40,0x808080); };
 clr(); CMenuImages::Draw(&m,CMenuImages::IdPinVert,CRect(0,0,15,17),CMenuImages::ImageWhite); printf("menuimage %d\n",cnt(m)); clr(); CMFCCaptionButton cb(9); cb.Move(CPoint(0,0)); for(int i:{-1,15}) { clr(); CMFCVisualManager::GetInstance()->OnDrawCaptionButton(&m,&cb,TRUE,FALSE,TRUE,FALSE,i); printf("vm %d: %d\n",i,cnt(m)); } clr(); cb.OnDraw(&m,TRUE,FALSE,TRUE,FALSE); printf("ondraw %d\n",cnt(m)); clr(); cb.SetMiniFrameButton(); cb.OnDraw(&m,TRUE,FALSE,TRUE,FALSE); printf("mini %d\n",cnt(m)); 
 END; }
