#include "dos.h"
#include <random>
DOS_IMPL
App app;
int main(){ Init(); std::mt19937 r(77); 
 for(int run=0;run<30;run++){ P("=== run %d\n",run); auto*hp=new Host; Host&h=*hp; h.Attach(); Srv::last->own=true; const char*pts[]={"CanInPlaceActivate","OnInPlaceActivate","OnUIActivate","GetWindowContext","ActivateMe","OnUIDeactivate","OnInPlaceDeactivate"}; const HRESULT hrs[]={E_FAIL,S_FALSE,E_ACCESSDENIED};
  for(int k=0;k<30;k++){ g_hr.clear(); if(r()%4==0){ int a=r()%7,b=r()%3; g_hr[pts[a]]=hrs[b]; P("[%s %lx] ",pts[a],hrs[b]); } IOleInPlaceSite*sites[]={&h.ip,&h.ip2,nullptr}; IOleInPlaceSite*s=sites[r()%3]; RECT q{(LONG)(r()%20),(LONG)(r()%20),(LONG)(100+r()%200),(LONG)(50+r()%150)}; IOleDocumentView*v=0; OLECMD c[2]={{1,0},{2,0}};
   switch(r()%13){ case 0: CALL(h.ov->SetInPlaceSite(s)); break; case 1: CALL(h.ov->Show(TRUE)); break; case 2: CALL(h.ov->Show(FALSE)); break; case 3: case 4: CALL(h.ov->UIActivate(TRUE)); break; case 5: CALL(h.ov->UIActivate(FALSE)); break; case 6: CALL(h.ov->SetRect(&q)); break; case 7: CALL(h.od->CreateView(s,nullptr,r()%6==0,&v)); P("v %d\n",v!=0); if(v)v->Release(); break; case 8: CALL(h.ov->CloseView(0)); break; case 9: CALL(h.ov->Open()); break; case 10: CALL(h.ct->QueryStatus(&kGroup,2,c,nullptr)); P("%lx %lx\n",c[0].cmdf,c[1].cmdf); break; case 11: CALL(h.ct->Exec(&kGroup,1+r()%3,0,nullptr,nullptr)); break; case 12: CALL(h.obj->DoVerb(r()%2?-1:-3,nullptr,nullptr,0,nullptr,nullptr)); break; }
   if(h.doc->IP()){ RECT z{}; h.ov->GetRect(&z); P("rect %S\n",R(&z).GetString()); } h.State(); }
  g_hr.clear(); CALL(h.obj->Close(OLECLOSE_NOSAVE)); h.State(); CALL(h.obj->SetClientSite(nullptr)); }
 DONE; }
