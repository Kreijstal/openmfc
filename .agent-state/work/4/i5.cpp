#include "img.h"
struct VM:CMFCVisualManager{ DECLARE_DYNCREATE(VM) VM(){} static int fade,shadow; virtual BOOL IsFadeInactiveImage()const{return fade;} virtual BOOL IsShadowHighlightedImage()const{return shadow;} };
int VM::fade=0,VM::shadow=0; IMPLEMENT_DYNCREATE(VM,CMFCVisualManager)
int main(){ START printf("alpha dis %d fade %d\n",I::GetDisabledImageAlpha(),I::GetFadedImageAlpha()); CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM));
 for(int m=1;m<4;m++){ VM::fade=m&1; VM::shadow=m>>1; for(int d:{4,24,32}){ I a; a.SetImageSize(CSize(4,3)); HBITMAP h=Mk(8,3,d,0,3); a.AddImage(h,TRUE); a.SetTransparentColor(d==4?0xc0c0c0:0xffffff); printf("vm%d ",m); D("",a,m!=3); if(m==1)for(int lp:{-1,0,50,100,200}){a.SetLightPercentage(lp); a.UpdateInternalImage(0); D("",a,0);if(d==24)Bmp("",a.m_hbmImageLight,1);} if(m==1){a.SetAlwaysLight();a.SetLightPercentage(130);a.UpdateInternalImage(0);D("al",a);a.SetAlwaysLight(0);a.UpdateInternalImage(0);}
   if(m==3){ CAfxDrawState ds; S s(4,3); const char*n[]={"plain","hilite","disabled","indet","shadow","inactive","dis+shadow","hil+shadow","inact+dis"}; int fl[]={0,1,2,4,8,16,10,9,18}; for(int k=0;k<9;k++){int f=fl[k]; s.Fill(); a.PrepareDrawImage(ds,CSize(0,0),FALSE); int r=a.Draw(&s.dc,0,0,1,f&1,f&2,f&4,f&8,f&16); a.EndDrawImage(ds); printf("%s %d\n",n[k],r); s.Show(); }
     s.Fill(); a.PrepareDrawImage(ds,CSize(0,0),TRUE); a.Draw(&s.dc,0,0,1,0,0,0,0,1); a.EndDrawImage(ds); puts("fade");s.Show(); I::SetFadedImageAlpha(100);  s.Fill(); a.PrepareDrawImage(ds,CSize(0,0),TRUE); a.Draw(&s.dc,0,0,1,0,0,0,0,1); a.EndDrawImage(ds); puts("fade100");s.Show(); I::SetFadedImageAlpha(255);  }
 } }
 DONE }
