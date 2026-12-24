#include <afxwin.h>
#include <afxext.h>
#include <afxdatarecovery.h>
#include <cstdio>
#include <initializer_list>
bool idle=false, shut=false, ret=true;
struct H:CDataRecoveryHandler{ H():CDataRecoveryHandler(0x3f,60000){} 
 BOOL GetSaveDocumentInfoOnIdle()const override{ printf("  GetSaveOnIdle\n"); return idle;} void SetSaveDocumentInfoOnIdle(BOOL b)override{printf("  SetSaveOnIdle %d\n",b);idle=b;}
 BOOL GetShutdownByRestartManager()const override{ printf("  GetShutdown\n"); return shut;}
 BOOL AutosaveDocumentInfo(CDocument*d,BOOL b)override{ printf("  Autosave mod %d reset %d\n",d->IsModified(),b); return ret;} BOOL AutosaveAllDocumentInfo()override{puts("  AutosaveAll");return ret;}
 BOOL CreateDocumentInfo(CDocument*d)override{ printf("  Create path '%ls' mod %d\n",(LPCWSTR)d->GetPathName().Right(8),d->IsModified()); return ret;} BOOL UpdateDocumentInfo(CDocument*d)override{ printf("  Update path '%ls' mod %d\n",(LPCWSTR)d->GetPathName().Right(8),d->IsModified()); return ret;} BOOL RemoveDocumentInfo(CDocument*d)override{ printf("  Remove path '%ls'\n",(LPCWSTR)d->GetPathName().Right(8)); return ret;} };
struct A:CWinApp{ H*h=0; CDataRecoveryHandler*GetDataRecoveryHandler()override{ return h;} } app;
bool failsave=false;
struct D:CDocument{ using CDocument::m_bAutoDelete; void SetTitle(LPCTSTR t)override{ printf("  title %ls\n",t); CDocument::SetTitle(t);} void SetPathName(LPCTSTR p,BOOL b)override{ puts("  setpath"); CDocument::SetPathName(p,b); puts("  setpath end"); } void DeleteContents()override{puts("  delcontents");} void OnDocumentEvent(DocumentEvent e)override{ printf("  event %d\n",e); CDocument::OnDocumentEvent(e);} BOOL OnSaveDocument(LPCTSTR p)override{ puts("  onsave"); return failsave?FALSE:CDocument::OnSaveDocument(p);} BOOL DoFileSave()override{puts("  dofilesave");return CDocument::DoFileSave();} void SetModifiedFlag(BOOL b)override{ printf("  modified %d\n",b); CDocument::SetModifiedFlag(b);} void Serialize(CArchive&)override{puts("  serialize");} };
struct VW:CView{ void OnDraw(CDC*)override{} void OnUpdate(CView*,LPARAM h,CObject*o)override{ printf("  view update %d\n",(int)h);} }; HHOOK hh; LRESULT CALLBACK box(int c,WPARAM w,LPARAM l){ if(c==HCBT_ACTIVATE){ WCHAR k[40]; GetClassNameW((HWND)w,k,40); if(!wcscmp(k,L"#32770")){ puts("  BOX"); ::PostMessage((HWND)w,WM_COMMAND,IDNO,0);} } return CallNextHookEx(hh,c,w,l); }
struct DT:D{ DECLARE_DYNCREATE(DT) }; IMPLEMENT_DYNCREATE(DT,CDocument)
struct Fr:CFrameWnd{ DECLARE_DYNCREATE(Fr) }; IMPLEMENT_DYNCREATE(Fr,CFrameWnd)
struct Vt:CView{ void OnDraw(CDC*)override{} DECLARE_DYNCREATE(Vt) }; IMPLEMENT_DYNCREATE(Vt,CView)
struct ST:CSingleDocTemplate{ ST():CSingleDocTemplate(1,RUNTIME_CLASS(DT),RUNTIME_CLASS(Fr),RUNTIME_CLASS(Vt)){} CFrameWnd*CreateNewFrame(CDocument*d,CFrameWnd*)override{ Fr*f=new Fr; f->Create(0,L"x",WS_OVERLAPPEDWINDOW); return f;} };
struct MT:CMultiDocTemplate{ MT():CMultiDocTemplate(1,RUNTIME_CLASS(DT),RUNTIME_CLASS(Fr),RUNTIME_CLASS(Vt)){} CFrameWnd*CreateNewFrame(CDocument*d,CFrameWnd*)override{ Fr*f=new Fr; f->Create(0,L"x",WS_OVERLAPPEDWINDOW); return f;} };
int main(){ setvbuf(stdout,0,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); hh=SetWindowsHookEx(WH_CBT,box,0,GetCurrentThreadId()); H h; WCHAR p1[]=L"doc1.tst",p2[]=L"doc2.tst"; DeleteFile(p1);DeleteFile(p2);
 for(int k=0;k<3;++k){ app.h=k==1?0:&h; ret=k!=2; printf("==== %d\n",k); D*d=new D; d->m_bAutoDelete=TRUE; puts("new"); printf(" %d\n",d->OnNewDocument());
 for(int m=0;m<2;++m) for(int i=0;i<2;++i){ d->CDocument::SetModifiedFlag(m); idle=i; printf("idle mod %d on %d\n",m,i); d->OnIdle(); printf(" now %d flag %d\n",d->IsModified(),idle); }
 for(int m=0;m<2;++m) for(int i=0;i<2;++i){ d->CDocument::SetModifiedFlag(m); shut=i; printf("savemodified mod %d shut %d\n",m,i); printf(" ret %d mod %d\n",d->SaveModified(),d->IsModified()); } 
 d->CDocument::SetModifiedFlag(TRUE); puts("dosave 1"); printf(" %d\n",d->DoSave(p1)); puts("dosave copy"); printf(" %d\n",d->DoSave(p2,FALSE)); puts("dosave same"); printf(" %d\n",d->DoSave(d->GetPathName())); puts("filesave"); d->CDocument::DoFileSave(); puts("dosave fail"); failsave=true; printf(" %d\n",d->DoSave(p1)); failsave=false; puts("same noreplace"); d->DoSave(d->GetPathName(),FALSE);
 puts("setpath"); d->CDocument::SetPathName(p2,FALSE); puts("clear"); d->ClearPathName(); puts("title"); d->CDocument::SetTitle(L"x"); puts("open"); printf(" %d\n",d->OnOpenDocument(p2)); puts("new"); d->OnNewDocument(); puts("events"); VW vw; d->AddView(&vw);  for(int e=0;e<8;++e){ printf(" ev %d\n",e); d->CDocument::OnDocumentEvent((CDocument::DocumentEvent)e);} d->m_bAutoDelete=FALSE; d->RemoveView(&vw); d->m_bAutoDelete=TRUE; shut=0; puts("ev 3 noshut"); d->CDocument::OnDocumentEvent((CDocument::DocumentEvent)3); puts("close"); d->OnCloseDocument(); puts("closed"); { puts("dtor"); D x; x.m_bAutoDelete=FALSE; x.OnNewDocument(); puts("leave"); } puts("left"); }
 app.h=&h; ret=true; { FILE*f=_wfopen(p1,L"wb"); fputs("x",f); fclose(f);} for(int k=0;k<2;++k){ printf("== template %d\n",k); CDocTemplate*t=k?(CDocTemplate*)new MT:(CDocTemplate*)new ST; CDocument*d=t->OpenDocumentFile(p1,FALSE); printf("%d\n",d!=0); puts("new"); CDocument*e=t->OpenDocumentFile(0,FALSE); puts("idle"); idle=true; t->OnIdle(); idle=false; puts("bad"); t->OpenDocumentFile(L"nofile.tst",FALSE); puts("close"); t->CloseAllDocuments(FALSE); puts("closed"); }
 DeleteFile(p1);DeleteFile(p2); TerminateProcess(GetCurrentProcess(),0); }
