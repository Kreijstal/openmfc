#include "propset.h"
CWinApp app;
static const CLSID A={1,2,3,{4,5,6,7,8,9,10,11}},B={0x11,2,3,{4}},C={0x21,2,3,{4}};
static void State(const char*w,CPropertySet&s){ printf("%s: bo %x fv %x os %x n %lu list %lld cls %08lx |",w,s.GetByteOrder(),s.GetFormatVersion(),s.GetOSVersion(),s.GetCount(),s.GetList()->GetCount(),s.GetClassID().Data1);
 for(POSITION p=s.GetList()->GetHeadPosition();p;){auto*x=(CPropertySection*)s.GetList()->GetNext(p); if(x) printf(" %lx(n%lu s%lu %ls)",x->GetFormatID().Data1,x->GetCount(),x->GetSize(),x->GetSectionName()); else printf(" null");} puts("");}
struct Log:IStream{ CComPtr<IStream> s; int fail=-1; int*n; int own=0; int id; bool quiet=false; ULONG r=1; Log(IStream*q,int f,int*c,int i,bool k):s(q),fail(f),n(c),id(i),quiet(k){ if(!n)n=&own;}
 bool F(const char*w,LONGLONG a,LONGLONG b=0){ int k=(*n)++; if(!quiet)printf("  [%d] %s %lld %lld%s\n",id,w,a,b,k==fail?" FAIL":""); return k==fail; }
 STDMETHODIMP QueryInterface(REFIID,void**p){*p=nullptr;return E_NOINTERFACE;} STDMETHODIMP_(ULONG)AddRef(){return ++r;} STDMETHODIMP_(ULONG)Release(){return --r;}
 STDMETHODIMP Read(void*p,ULONG c,ULONG*g){ if(F("read",c)) {if(g)*g=0;return E_FAIL;} return s->Read(p,c,g);} STDMETHODIMP Write(const void*p,ULONG c,ULONG*g){ if(F("write",c)){if(g)*g=0;return E_FAIL;} return s->Write(p,c,g);}
 STDMETHODIMP Seek(LARGE_INTEGER m,DWORD o,ULARGE_INTEGER*g){ if(F("seek",m.QuadPart,o)) return E_FAIL; return s->Seek(m,o,g);} STDMETHODIMP SetSize(ULARGE_INTEGER z){F("size",z.QuadPart);return s->SetSize(z);}
 STDMETHODIMP CopyTo(IStream*,ULARGE_INTEGER,ULARGE_INTEGER*,ULARGE_INTEGER*){puts("copy");return E_FAIL;} STDMETHODIMP Commit(DWORD){puts("commit");return S_OK;} STDMETHODIMP Revert(){puts("revert");return S_OK;}
 STDMETHODIMP LockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD){puts("lock");return E_FAIL;} STDMETHODIMP UnlockRegion(ULARGE_INTEGER,ULARGE_INTEGER,DWORD){return E_FAIL;} STDMETHODIMP Stat(STATSTG*q,DWORD f){puts("stat");return s->Stat(q,f);}
 STDMETHODIMP Clone(IStream**o){ if(F("clone",0)) {*o=nullptr;return E_FAIL;} CComPtr<IStream> c; s->Clone(&c); *o=new Log(c,fail,n,id+1,quiet); return S_OK;} };
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxOleInit();
 { alignas(16) BYTE m[600],m2[600]; memset(m,0xcd,600);memset(m2,0x32,600); new(m)CPropertySet; new(m2)CPropertySet; int last=0; for(int i=0;i<600;i++) if(m[i]!=0xcd||m2[i]!=0x32) last=i; printf("size %d\n",last+1); ((CPropertySet*)m)->~CPropertySet(); ((CPropertySet*)m2)->~CPropertySet();}
 { CPropertySet s; State("new",s); CPropertySet t(A); State("newA",t); t.SetClassID(B); t.SetFormatVersion(7); t.SetOSVersion(9); State("set",t);
  DWORD cb=77; short v=5; printf("get missing %p cb %lu; prop %p sec %p\n",t.Get(A,1,&cb),cb,t.GetProperty(A,1),t.GetSection(A));
  printf("set untyped %d\n",t.Set(A,1,&v)); State("",t); printf("set %d\n",t.Set(A,1,&v,VT_I2)); State("",t); printf("get %d\n",t.Get(A,1)?*(short*)t.Get(A,1):-1); printf("null %d %d\n",t.Get(A,1,&cb)!=0,cb);
  printf("bad type %d\n",t.Set(A,2,&v,0x1234)); State("",t); printf("untyped2 %d\n",t.Set(A,9,&v)); v=6; printf("untyped3 %d %d\n",t.Set(A,1,&v),*(short*)t.Get(A,1)); State("",t);
  auto*x=t.AddSection(A); printf("again same %d\n",x==t.GetSection(A)); auto*y=t.AddSection(B); printf("new %d\n",y==t.GetSection(B)); State("",t);
  y->Set(3,&v,VT_I2); y->SetSectionName(L"sec"); y->SetName(3,L"three"); 
  void*mem=::operator new(4096); 
  auto*z=new CPropertySection(A); t.AddSection(z); State("dup ptr",t); printf("first wins %d\n",t.GetSection(A)==x);
  auto*p=new CProperty; p->Set(4,&v,VT_I2); t.AddProperty(C,p); State("addprop missing",t); 
  p=new CProperty; p->Set(4,&v,VT_I2); t.AddProperty(B,p); State("addprop",t); printf("%p\n",(void*)(t.GetProperty(B,4)==p?1:0));
  t.Remove(C); State("rm C",t); t.Remove(C,3); t.Remove(B,4); t.Remove(B,40); State("rm B4",t);
  t.Remove(A,2); auto st=Mem(); BYTE pre[4]={1,2,3,4}; printf("write %d pos %lld\n",t.WriteToStream(st),Pos(st)); Dump("bytes",All(st)); State("written",t);
  auto st2=Mem(); st2->Write(pre,4,nullptr); printf("write %d pos %lld\n",t.WriteToStream(st2),Pos(st2)); Dump("bytes",All(st2));
  t.Remove(A); State("rm A",t); Log l(Mem(),-1,nullptr,0,false); printf("log write %d\n",t.WriteToStream(&l)); auto by=All(l.s); Dump("b",by);
  for(int f=0;f<60;f++){ int c=0; Log g(Mem(),f,&c,0,true); int r=t.WriteToStream(&g); printf("fail %d -> %d ref %lu calls %d ",f,r,g.r,c); Dump("",All(g.s)); if(c<=f)break;} State("after",t);
  for(int f=-1;f<60;f++){ int c=0; Log g(From(by),f,&c,0,f>=0); CPropertySet q(C); q.AddSection(C); int r=q.ReadFromStream(&g); printf("rfail %d -> %d ref %lu calls %d pos %lld",f,r,g.r,c,Pos(g.s)); State("",q); if(c<=f)break;}
  for(size_t n=0;n<=by.size();n+=3){ CPropertySet q; q.AddSection(C); auto v2=by; v2.resize(n); int r=q.ReadFromStream(From(v2)); printf("cut %zu %d ",n,r); State("",q);}
  auto w=by; w[0]=0; CPropertySet q; printf("bo %d ",q.ReadFromStream(From(w))); State("",q); w=by; w[2]=5; printf("ver %d ",q.ReadFromStream(From(w))); State("",q); w=by; w[24]=0; printf("0sec %d ",q.ReadFromStream(From(w))); State("",q); w=by; w[24]=200; printf("200sec %d ",q.ReadFromStream(From(w))); State("",q);
  t.RemoveAll(); State("ra",t); auto s3=Mem(); printf("empty write %d ",t.WriteToStream(s3)); Dump("",All(s3));
  { std::vector<BYTE> pr{1,2,3,4,5,6,7,8}; pr.insert(pr.end(),by.begin(),by.end()); auto s4=From(pr); LARGE_INTEGER e; e.QuadPart=8; s4->Seek(e,0,nullptr); CPropertySet q2; printf("prefixed %d ",q2.ReadFromStream(s4)); State("",q2); }
  t.AddSection((CPropertySection*)nullptr); printf("null section count %lu\n",t.GetCount()); t.GetList()->RemoveAll();
 }
 TerminateProcess(GetCurrentProcess(),0); }
