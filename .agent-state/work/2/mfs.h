#include "dock.h"
static void Show(MF*f,std::initializer_list<Pane*> ps){ if(f)printf("  [%s] first=%s pane=%s count=%d vis=%d cap=%ls last=%s\n",WR(f).c_str(),W(f->GetFirstVisiblePane()).c_str(),W(f->GetPane()).c_str(),f->GetPaneCount(),f->GetVisiblePaneCount(),(LPCWSTR)f->GetCaptionText(),H(f->m_hWndLastFocused).c_str()); for(auto*p:ps) printf("  %s %s parent=%s grip=%d style=%lx\n",p->n,WR(p).c_str(),H(::GetParent(p->m_hWnd)).c_str(),p->Grip(),p->GetPaneStyle()&(CBRS_FLOATING|CBRS_ALIGN_ANY)); }
struct World{ Frame&fr=*new Frame; Pane a{"a"},b{"b"},c{"c"},d{"d"}; MF*f=0,*g=0;
 World(){ Start(); Quiet q; fr.Open(); fr.EnableDocking(CBRS_ALIGN_ANY); fr.Hook(); fr.EnableAutoHidePanes(CBRS_ALIGN_ANY);
  for(auto*p:{&a,&b,&c,&d}){ p->Make(&fr,100+(p-&a)); p->EnableDocking(CBRS_ALIGN_ANY); p->SetMiniFrameRTC(RUNTIME_CLASS(MF)); }
  fr.DockPane(&a); fr.DockPane(&b);fr.DockPane(&c); fr.DockPane(&d); Pump(); }
 MF*Float(Pane&p,CRect r){ Quiet q; p.FloatPane(r); Pump(); return MF::last; }
};
static LONG WINAPI Crash(EXCEPTION_POINTERS*e){ puts("CRASH"); { HMODULE h=GetModuleHandleA("openmfc.dll"); if(!h)h=GetModuleHandleA("mfc140u.dll"); printf("%x %llx at +%llx\n",e->ExceptionRecord->ExceptionCode,(long long)e->ExceptionRecord->ExceptionInformation[1],(long long)e->ExceptionRecord->ExceptionAddress-(long long)h); CONTEXT c=*e->ContextRecord; if(GetModuleHandleA("openmfc.dll"))for(int i=0;i<26&&c.Rip;++i){ printf(" +%llx",(long long)c.Rip-(long long)h); DWORD64 b; auto*f=RtlLookupFunctionEntry(c.Rip,&b,0); if(!f){c.Rip=*(DWORD64*)c.Rsp;c.Rsp+=8;continue;} void*hd;DWORD64 ef; RtlVirtualUnwind(0,b,c.Rip,f,&c,&hd,&ef,0);} puts(""); } TerminateProcess(GetCurrentProcess(),0); return 0; }
static bool Alive(MF*h){ return Names().count(h)!=0; }
struct Multi:World{ // a over b in one floating frame, c alone in another, d docked
 Multi(){ SetUnhandledExceptionFilter(Crash); f=Float(a,CRect(300,100,600,400)); { Quiet q; Join(b,CPoint(450,390)); } }
 void Join(Pane&p,CPoint at){ Float(p,CRect(820,100,950,300)); SetCursorPos(at.x,at.y); f->DockPane(&p); Pump(); SetCursorPos(5,5); Pump(); }
 void Show(){ ::Show(Alive(f)?f:0,{&a,&b,&c,&d}); }
};
