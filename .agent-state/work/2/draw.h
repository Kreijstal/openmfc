#pragma once
#include "common.h"
#include <afxvisualmanager.h>
#include <algorithm>
struct VM : CMFCVisualManager { DECLARE_DYNCREATE(VM)
  static bool log;
  void OnDrawEditBorder(CDC* d,CRect r,BOOL dis,BOOL hot,CMFCToolBarEditBoxButton* b) override { if(log)P("  VM editborder %s dis%d hot%d btn%d",R(r),dis,hot,b!=0); CMFCVisualManager::OnDrawEditBorder(d,r,dis,hot,b);}
  void OnDrawComboBorder(CDC* d,CRect r,BOOL dis,BOOL dr,BOOL hot,CMFCToolBarComboBoxButton* b) override { if(log)P("  VM comboborder %s",R(r)); CMFCVisualManager::OnDrawComboBorder(d,r,dis,dr,hot,b);}
  void OnFillButtonInterior(CDC* d,CMFCToolBarButton* b,CRect r,AFX_BUTTON_STATE s) override { if(log)P("  VM fillbtn %s %d",R(r),s); CMFCVisualManager::OnFillButtonInterior(d,b,r,s);}
  void OnDrawButtonBorder(CDC* d,CMFCToolBarButton* b,CRect r,AFX_BUTTON_STATE s) override { if(log)P("  VM btnborder %s %d",R(r),s); CMFCVisualManager::OnDrawButtonBorder(d,b,r,s);}
  COLORREF GetToolbarButtonTextColor(CMFCToolBarButton* b,AFX_BUTTON_STATE s) override { if(log)P("  VM textcolor %d",s); return RGB(10+s,20,30);}
  COLORREF GetToolbarDisabledTextColor() override { if(log)P("  VM distextcolor"); return RGB(1,2,3);}
};
bool VM::log=false;
IMPLEMENT_DYNCREATE(VM,CMFCVisualManager)
static int CALLBACK Rec(HDC,HANDLETABLE*,const ENHMETARECORD*r,int,LPARAM){ if(r->iType==1||r->iType==14) return 1; std::printf("   %lu:",r->iType); 
  if(r->iType==EMR_EXTTEXTOUTW){ auto*t=(EMREXTTEXTOUTW*)r; std::printf(" %ld,%ld opt %lx rcl %ld,%ld,%ld,%ld '%.*ls'",t->emrtext.ptlReference.x,t->emrtext.ptlReference.y,t->emrtext.fOptions,t->emrtext.rcl.left,t->emrtext.rcl.top,t->emrtext.rcl.right,t->emrtext.rcl.bottom,(int)t->emrtext.nChars,(LPCWSTR)((BYTE*)r+t->emrtext.offString)); }
  else for(DWORD i=0;i<(r->nSize-8)/4&&i<9;++i) std::printf(" %ld",(long)r->dParm[i]); puts(""); return 1; }
template<class F> void Emf(F f){ HDC h=CreateEnhMetaFile(0,0,0,0); { CDC d; d.Attach(h); d.m_hAttribDC=h; f(&d); d.Detach(); } HENHMETAFILE m=CloseEnhMetaFile(h); EnumEnhMetaFile(0,m,(ENHMFENUMPROC)Rec,0,0); DeleteEnhMetaFile(m); }
// Draws into a bitmap: bounding box of what changed and a hash.
template<class F> void Pix(const char* t, F f){ CDC d; d.CreateCompatibleDC(nullptr); BITMAPINFO bi{}; bi.bmiHeader={sizeof(BITMAPINFOHEADER),320,-120,1,32}; DWORD* p; HBITMAP b=CreateDIBSection(0,&bi,0,(void**)&p,0,0); HGDIOBJ o=SelectObject(d.m_hDC,b); SelectObject(d.m_hDC,afxGlobalData.fontRegular.m_hObject); d.SetBkMode(TRANSPARENT); for(int i=0;i<320*120;i++)p[i]=0xC0FFC0; f(&d); GdiFlush(); CRect r(999,999,0,0); DWORD h=0; for(int i=0;i<320*120;i++) if((p[i]&0xffffff)!=0xC0FFC0){ int x=i%320,y=i/320; r.left=(std::min<int>)(r.left,x);r.right=(std::max<int>)(r.right,x+1);r.top=(std::min<int>)(r.top,y);r.bottom=(std::max<int>)(r.bottom,y+1); h=h*31+(p[i]&0xffffff)+i; } P("  pix %s: %s hash %x col %x",t,R(r),h,d.GetTextColor()); SelectObject(d.m_hDC,o); DeleteObject(b); }
