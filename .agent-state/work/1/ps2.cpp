#include "propset.h"
#include <string>
CWinApp app;
static const CLSID F[4]={{1,2,3,{4,5}},{0x11,2,3,{4}},{0x21,2,3,{4}},{0,0,0,{0}}};
static unsigned seed=1; static unsigned R(unsigned n){ seed=seed*1103515245+12345; return (seed>>16)%n; }
static std::string St(CPropertySet&s,bool vals){ char b[200]; std::string r; sprintf(b,"%x %x %x n%lu c%lx:",s.GetByteOrder(),s.GetFormatVersion(),s.GetOSVersion(),s.GetCount(),s.GetClassID().Data1); r=b;
 for(POSITION p=s.GetList()->GetHeadPosition();p;){auto*x=(CPropertySection*)s.GetList()->GetNext(p); CLSID f=x->GetFormatID(); sprintf(b," [%lx.%x n%lu s%lu %ls",f.Data1,f.Data4[0],x->GetCount(),x->GetSize(),(LPCTSTR)CString(x->GetSectionName()).Left(20)); r+=b;
  for(POSITION q=x->GetList()->GetHeadPosition();q;){ auto*y=(CProperty*)x->GetList()->GetNext(q); sprintf(b," %lx:%lx",y->GetID(),y->GetType()); r+=b; if(vals){ DWORD n=0; auto*v=(BYTE*)y->Get(&n); if(!v) r+="-"; else {r+="="; for(DWORD i=0;i<n&&i<24;i++){sprintf(b,"%02x",v[i]); r+=b;}} } } r+="]"; } return r; }
static BOOL Rd(CPropertySet*s,IStream*t){ __try{ return s->ReadFromStream(t);}__except(1){ return 99; } }
static void Val(VARTYPE&t,std::vector<BYTE>&v){ static VARTYPE T[]={VT_I2,VT_I4,VT_R4,VT_R8,VT_CY,VT_DATE,VT_BSTR,VT_ERROR,VT_BOOL,VT_I8,VT_LPSTR,VT_LPWSTR,VT_FILETIME,VT_BLOB,VT_CLSID,VT_CF,VT_VECTOR|VT_I4,VT_VECTOR|VT_LPSTR,VT_VECTOR|VT_LPWSTR,VT_VECTOR|VT_VARIANT,VT_VECTOR|VT_CLSID,VT_EMPTY}; t=T[R(_countof(T))]; v.assign(64,0); auto D=[&](DWORD x,int o){memcpy(&v[o],&x,4);};
 switch(t){ case VT_LPSTR: strcpy((char*)v.data(),R(2)?"abcde":""); break; case VT_LPWSTR: wcscpy((wchar_t*)v.data(),R(2)?L"wide":L"x"); break; case VT_BSTR: wcscpy((wchar_t*)v.data(),L"b\x00e4z"); break; case VT_BLOB: D(R(9),0); for(int i=4;i<20;i++)v[i]=i; break; case VT_CF: D(8,0); D((DWORD)-1,4); D(8,8); D(5,12); break;
 case VT_VECTOR|VT_I4: D(3,0); D(1,4);D(2,8);D(3,12);break; case VT_VECTOR|VT_LPSTR: D(2,0); strcpy((char*)&v[4],"ab"); strcpy((char*)&v[7],"cdef"); break; case VT_VECTOR|VT_LPWSTR: D(1,0); wcscpy((wchar_t*)&v[4],L"qq"); break; case VT_VECTOR|VT_VARIANT: D(1,0); D(VT_I4,4); D(77,8); break; case VT_VECTOR|VT_CLSID: D(1,0); break; default: for(int i=0;i<16;i++) v[i]=R(256); } }
int main(int c,char**){ setvbuf(stdout,nullptr,_IONBF,0); AfxOleInit();
 for(int it=0;it<700;it++){ seed=it+1; CPropertySet s(F[R(4)]); s.SetFormatVersion(R(3)); s.SetOSVersion(R(99)); std::string log;
  for(int k=R(14);k>0;k--){ int op=R(12); const CLSID&f=F[R(4)]; DWORD id=R(6); char b[80]; int res=0;
   if(op<6){ VARTYPE t; std::vector<BYTE> v; Val(t,v); res=s.Set(f,id?id:7,v.data(),t);} else if(op==6){long v[8]={(long)R(1000)}; auto*g=s.GetProperty(f,id); if(g&&g->GetType()<=VT_R8) res=s.Set(f,id,v)+2; else res=g!=0;} else if(op==7) s.Remove(f,id); else if(op==8) s.Remove(f); else if(op==9) {auto*x=s.AddSection(f); x->SetSectionName(L"n\x00e4me"); x->SetName(id,L"One");} else if(op==10) res=s.Get(f,id)!=nullptr; else {auto*x=new CPropertySection(f); s.AddSection(x);} sprintf(b,"%d/%d ",op,res); log+=b; }
  printf("%d %s\n   %s\n",it,log.c_str(),St(s,true).c_str());
  auto m=Mem(); int skip=R(4)?0:R(30); if(skip){char z[30]={};m->Write(z,skip,nullptr);} int w=s.WriteToStream(m); auto by=All(m); unsigned h=0; for(BYTE x:by) h=h*31+x; printf("   write %d %zu %08x\n",w,by.size(),h);
  for(int k=0;k<4;k++){ auto y=by; if(k&&!y.empty()) for(int j=R(3)+1;j>0;j--){ size_t q=R(3)?R((unsigned)(y.size()<90?y.size():90)):R((unsigned)y.size()); BYTE nv=R(3)?R(8):R(256); if((q-24)%4>1&&q>=24) nv&=1; y[q]=nv; } if(k==3) y.resize(R((unsigned)y.size()+1));
   auto t=From(y); LARGE_INTEGER e; e.QuadPart=skip; t->Seek(e,0,nullptr); auto*q=new CPropertySet; int r=Rd(q,t); printf("   read %d %s\n",r,r==99?"":St(*q,k==0&&!skip).c_str()); }
 }
 TerminateProcess(GetCurrentProcess(),0); }
