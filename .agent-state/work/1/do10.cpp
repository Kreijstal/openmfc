#include "dop.h"
DOS_IMPL
App app;
int main(){ Init(); auto*S0=AfxGetModuleState(); static AFX_MODULE_STATE S1(FALSE,AfxWndProc,_MFC_VER),S2(FALSE,AfxWndProc,_MFC_VER); for(auto*s:{&S1,&S2}){ s->m_pCurrentWinApp=S0->m_pCurrentWinApp; s->m_hCurrentInstanceHandle=S0->m_hCurrentInstanceHandle; s->m_hCurrentResourceHandle=S0->m_hCurrentResourceHandle; s->m_lpszCurrentAppName=S0->m_lpszCurrentAppName; }
 Host h; h.Attach(); h.ov->SetInPlaceSite(&h.ip); g_quiet=true; h.ov->UIActivate(TRUE); g_quiet=false; h.doc->m_pModuleState=&S2; Srv::last->m_pModuleState=&S1; g_t0=[&]{ auto*s=AfxGetModuleState(); P(" {%s}",s==S0?"main":s==&S1?"srv":s==&S2?"doc":"?"); };
 LONG a,b; OLECMD c[2]={{1,0},{2,0}}; CComPtr<IStream> st; CreateStreamOnHGlobal(0,TRUE,&st); Srv::last->own=true; LARGE_INTEGER z={}; RECT r{1,2,3,4}; IOleDocumentView*v;
 auto all=[&](){ CALL(h.ct->QueryStatus(&kGroup,2,c,nullptr)); CALL(h.ct->Exec(&kGroup,1,0,0,0)); CALL(h.ov->SaveViewState(st)); st->Seek(z,0,0); CALL(h.ov->ApplyViewState(st)); CALL(h.ov->SetRect(&r)); CALL(h.ov->UIActivate(FALSE)); CALL(h.ov->UIActivate(TRUE)); CALL(h.pr->GetPageInfo(&a,&b)); Pr(h,0,Dev(L"DISPLAY",0,0),Set(1,1,{{1,1}}),nullptr,1); { Cb cb; Pr(h,16,Dev(L"DISPLAY",0,0),Set(1,1,{{1,1}}),&cb,1);} CALL(h.ov->Show(FALSE)); CALL(h.ov->Show(TRUE)); CALL(h.ov->CloseView(0)); st->Seek(z,0,0); CALL(h.od->CreateView(&h.ip,st,0,&v)); CALL(h.ov->Open()); auto*o=&Srv::last->m_xOleObject; CALL(o->DoVerb(0,nullptr,nullptr,0,nullptr,nullptr)); CALL(o->GetMoniker(1,3,(IMoniker**)&v)); };
 all(); 
 P("-- exceptions\n"); g_t0=nullptr; h.doc->m_pModuleState=S0; Srv::last->m_pModuleState=S0; h.doc->OnShowDocument(FALSE); 
 
 int code=0; auto thr=[&]{ switch(code){ case 0: AfxThrowOleException(E_ACCESSDENIED); case 1: AfxThrowMemoryException(); case 2: AfxThrowNotSupportedException(); case 3: AfxThrowUserException(); case 4: AfxThrowFileException(CFileException::diskFull); case 5: AfxThrowOleException(OLE_S_USEREG); } };
 for(code=0;code<6;code++){ P("code %d\n",code); g_t0=[&]{}; const char*where=nullptr; bool armed=true; 
   static std::function<void()> boom; boom=thr; 
   #define ARM(e) { g_quiet=true; h.ov->SetInPlaceSite(&h.ip); h.ov->UIActivate(TRUE); g_quiet=false; armed=true; g_t0=[&]{ if(armed){ armed=false; P("\n"); thr(); } }; CALL(e); armed=false; g_t0=nullptr; }
   ARM(h.ct->QueryStatus(&kGroup,2,c,nullptr)); ARM(h.ct->Exec(&kGroup,1,0,0,0)); ARM(h.ov->SaveViewState(st)); st->Seek(z,0,0); ARM(h.ov->ApplyViewState(st)); ARM(h.ov->SetRect(&r)); ARM(h.ov->UIActivate(FALSE)); ARM(h.ov->UIActivate(TRUE)); ARM(h.pr->GetPageInfo(&a,&b)); ARM(h.ov->Show(FALSE)); { g_quiet=true; h.ov->CloseView(0); g_quiet=false; armed=true; g_t0=[&]{ if(armed){ armed=false; P("\n"); thr(); } }; st->Seek(z,0,0); v=0; CALL(h.od->CreateView(&h.ip,st,0,&v)); P("v %d\n",v!=0); armed=false; g_t0=nullptr; }
 }
 DONE; }
