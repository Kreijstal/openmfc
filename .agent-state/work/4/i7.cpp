#include "img.h"
struct VM:CMFCVisualManager{ DECLARE_DYNCREATE(VM) VM(){} static int fade,shadow; virtual BOOL IsFadeInactiveImage()const{return fade;} virtual BOOL IsShadowHighlightedImage()const{return shadow;} };
int VM::fade=0,VM::shadow=0; IMPLEMENT_DYNCREATE(VM,CMFCVisualManager)
int main(){ START CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(VM)); printf("depth %d %d\n",afxGlobalData.m_nBitsPerPixel,(int)afxGlobalData.IsHighContrastMode());
 VM::fade=VM::shadow=1; for(int gd:{8,16,24,32}) { afxGlobalData.m_nBitsPerPixel=gd; for(int al:{0,1}) for(int d:{4,24,32}){ I a; a.SetAlwaysLight(al); a.SetImageSize(CSize(4,3)); HBITMAP h=Mk(8,3,d,0,3); a.AddImage(h,TRUE); a.SetTransparentColor(d==4?0xc0c0c0:0xffffff); printf("depth %d al%d ",gd,al); a.UpdateInternalImage(0);a.UpdateInternalImage(1); D("",a);
   CAfxDrawState ds; S s(4,3); for(int f:{0,1,2,8,16,24}){ s.Fill(); a.PrepareDrawImage(ds,CSize(0,0),1); a.m_bFadeInactive=1; a.Draw(&s.dc,0,0,1,f&1,f&2,f&4,f&8,f&16); if(!f)printf("  mfade=%d ",a.m_bFadeInactive); a.EndDrawImage(ds); if(!f)printf("after %d ",a.m_bFadeInactive); printf(" %d:%x",f,s.H());} puts(""); 
  } }
 DONE }
