#include "dos.h"
DOS_IMPL
App app;
int main(){ Init(); 
 { Host h; h.State(); h.Attach(); h.State(); P("ifs %d %d %d %d\n",h.od!=0,h.ov!=0,h.ct!=0,h.pr!=0);
  DWORD st=99; CALL(h.od->GetDocMiscStatus(&st)); P(" %lx\n",st);  IEnumOleDocumentViews*en=(IEnumOleDocumentViews*)1; IOleDocumentView*v=0; CALL(h.od->EnumViews(&en,&v)); P(" %d %d\n",en!=0,v==h.ov); if(v)v->Release();  
  IOleInPlaceSite*s=(IOleInPlaceSite*)1; CALL(h.ov->GetInPlaceSite(&s)); P(" %p\n",s);  IUnknown*u=0; CALL(h.ov->GetDocument(&u)); P(" same obj %d od %d\n",u==h.obj,u==h.od); if(u)u->Release();  RECT r{1,2,3,4}; CALL(h.ov->GetRect(&r)); P(" %S\n",R(&r).GetString()); 
  CALL(h.ov->Clone(&h.ip,&v));  CALL(h.ov->SetRect(&r));  CALL(h.ov->SetRectComplex(&r,&r,&r,&r));  h.State();
  CALL(h.ov->Show(TRUE)); h.State(); CALL(h.ov->Show(FALSE)); CALL(h.ov->UIActivate(TRUE)); CALL(h.ov->UIActivate(FALSE)); CALL(h.ov->Open()); CALL(h.ov->CloseView(0)); h.State();
  v=0; CALL(h.od->CreateView(nullptr,nullptr,0,&v)); P(" v %d\n",v==h.ov); if(v)v->Release(); h.State(); v=0; CALL(h.od->CreateView(&h.ip,nullptr,0,&v)); P(" v %d\n",v==h.ov); h.State(); if(v)v->Release();  h.State(); v=(IOleDocumentView*)1; CALL(h.od->CreateView(&h.ip2,nullptr,5,&v)); P(" v %d\n",v==h.ov); if(v&&v==h.ov)v->Release(); h.State();
  CALL(h.ov->GetInPlaceSite(&s)); P(" ip %d ip2 %d\n",s==&h.ip,s==&h.ip2); if(s)s->Release(); CALL(h.ov->SetInPlaceSite(&h.ip)); h.State(); CALL(h.ov->SetInPlaceSite(&h.ip)); h.State(); CALL(h.ov->SetInPlaceSite(nullptr)); h.State(); CALL(h.ov->SetInPlaceSite(&h.ip)); 
  CALL(h.ov->Show(TRUE)); h.State(); CALL(h.ov->Show(TRUE)); h.State(); CALL(h.ov->UIActivate(TRUE)); h.State(); CALL(h.ov->UIActivate(TRUE)); h.State(); CALL(h.ov->GetRect(&r)); P(" %S\n",R(&r).GetString()); r={5,6,305,206}; CALL(h.ov->SetRect(&r)); h.State(); CALL(h.ov->GetRect(&r)); P(" %S\n",R(&r).GetString()); 
  RECT hs{0,200,300,215},vs{300,0,315,200},sb{300,200,315,215},rv{0,0,315,215}; CALL(h.ov->SetRectComplex(&rv,&hs,&vs,&sb)); h.State(); CALL(h.ov->Show(FALSE)); h.State(); CALL(h.ov->Show(TRUE)); h.State(); CALL(h.ov->UIActivate(TRUE)); h.State(); CALL(h.ov->UIActivate(FALSE)); h.State(); CALL(h.ov->UIActivate(TRUE)); h.State(); CALL(h.ov->SetInPlaceSite(&h.ip2)); h.State(); CALL(h.ov->UIActivate(TRUE)); h.State(); CALL(h.ov->CloseView(0)); h.State(); CALL(h.ov->CloseView(0)); h.State(); 
  CALL(h.ov->SetInPlaceSite(&h.ip)); CALL(h.ov->UIActivate(TRUE)); h.State(); CALL(h.ov->Open()); h.State(); CALL(h.obj->Close(OLECLOSE_NOSAVE)); h.State(); P("alive doc %d view %d srv %d\n",Doc::alive,View::alive,Srv::alive); CALL(h.obj->SetClientSite(nullptr)); h.State(); P("alive doc %d view %d srv %d\n",Doc::alive,View::alive,Srv::alive); }
 DONE; }
