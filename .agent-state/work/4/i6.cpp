#include "img.h"
struct VM:CMFCVisualManager{ DECLARE_DYNCREATE(VM) VM(){} static int fade,shadow; virtual BOOL IsFadeInactiveImage()const{return fade;} virtual BOOL IsShadowHighlightedImage()const{return shadow;} };
int VM::fade=0,VM::shadow=0; IMPLEMENT_DYNCREATE(VM,CMFCVisualManager)
int main(){ START CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM));
 for(int m:{0,3}){ VM::fade=m&1; VM::shadow=m>>1; for(int d:{4,24,32}){ I a; a.SetImageSize(CSize(4,3)); HBITMAP h=Mk(8,3,d,0,3); a.AddImage(h,TRUE); a.SetTransparentColor(d==4?0xc0c0c0:0xffffff); printf("--- vm%d bpp%d\n",m,d); a.m_hbmImageLight=Mk(8,3,24,0,77); a.m_hbmImageShadow=Mk(8,3,24,0,78); D("",a,m==0&&d==24);
   { CAfxDrawState ds; S s(4,3); const char*n[]={"plain","hilite","disabled","indet","shadow","inactive","dis+shadow","hil+shadow","inact+dis"}; int fl[]={0,1,2,4,8,16,10,9,18}; for(int fd=0;fd<2;fd++)for(int k=0;k<9;k++){int f=fl[k]; s.Fill(); a.PrepareDrawImage(ds,CSize(0,0),fd); int r=a.Draw(&s.dc,0,0,1,f&1,f&2,f&4,f&8,f&16);  if(!k)D("in",a);a.EndDrawImage(ds); printf("%s fade%d %d\n",n[k],fd,r); if(m==0)s.Show(); else printf("%x\n",s.H());} }
   a.UpdateInternalImage(0); D("upd0",a); a.UpdateInternalImage(1); D("upd1",a);a.SetTransparentColor(0x112233);D("tr",a);
 } }
 DONE }
