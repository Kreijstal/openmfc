#include <afxctl.h>
#include <afxole.h>
#include <afxcoll.h>
#include <cstdio>
#include <initializer_list>
CWinApp app;
static void* watch; static int ret=1; static CMapStringToString feed;
struct Rec:CPropExchange{ Rec(BOOL l,BOOL a=FALSE){m_bLoading=l;m_bAsync=a;m_dwVersion=0x1234;} using CPropExchange::m_dwVersion;
 BOOL ExchangeProp(LPCTSTR n,VARTYPE vt,void*v,const void*d) override { printf("  prop %ls vt %04x v%d d:",n?n:L"(null)",vt,v==watch); if(!d) printf("none"); else switch(vt){ case VT_BSTR: printf("cstr %ls",(LPCTSTR)*(const CString*)d); break; case VT_LPSTR: printf("lpstr %ls",(LPCTSTR)d); break; case VT_I2:printf("%04x",*(WORD*)d);break; case VT_I4:case VT_R4: case 0x8003: case VT_BOOL: printf("%08lx",*(DWORD*)d);break; default: printf("%016llx",*(ULONGLONG*)d);} 
  CString s; if(feed.Lookup(n,s)){ printf(" feed"); switch(vt){ case VT_BSTR:case VT_LPSTR:*(CString*)v=s;break; case VT_R4:*(float*)v=(float)_wtof(s);break; case VT_R8:*(double*)v=_wtof(s);break; case VT_BOOL:*(BOOL*)v=_wtoi(s);break; case VT_I2:*(short*)v=_wtoi(s);break; case VT_I4:*(long*)v=_wtoi(s);break; default: printf("?");} puts(""); return 1;} else if(m_bLoading&&!feed.IsEmpty()&&d){ if(vt==VT_BOOL||vt==VT_R4||vt==VT_I4) memcpy(v,d,4); else if(vt==VT_BSTR) *(CString*)v=*(CString*)d; else if(vt==VT_LPSTR) *(CString*)v=(LPCTSTR)d; else memcpy(v,d,vt==VT_I2?2:8);} 
  printf("\n"); return ret; }
 BOOL ExchangeBlobProp(LPCTSTR n,HGLOBAL*b,HGLOBAL d) override { printf("  blob %ls v%d d%p\n",n?n:L"(null)",b==watch,d); return ret; }
 BOOL ExchangeFontProp(LPCTSTR n,CFontHolder&f,const FONTDESC*d,LPFONTDISP a) override { printf("  font %ls v%d d%p a%p\n",n,&f==watch,d,a); return ret; }
 BOOL ExchangePersistentProp(LPCTSTR n,LPUNKNOWN*p,REFIID i,LPUNKNOWN d) override { printf("  pers %ls v%d iid %08lx d%p\n",n,(void*)p==watch,i.Data1,d); if(getenv("X")) *p=nullptr; return ret; } };
struct FF:CFontHolder{ using CFontHolder::m_pFont; FF():CFontHolder(nullptr){} };
static void F(FF&f){ if(!f.m_pFont){puts("  font none");return;} BSTR n; CY c; BOOL b,i,u,s; short w,cs; f.m_pFont->get_Name(&n);f.m_pFont->get_Size(&c);f.m_pFont->get_Bold(&b);f.m_pFont->get_Italic(&i);f.m_pFont->get_Underline(&u);f.m_pFont->get_Strikethrough(&s);f.m_pFont->get_Weight(&w);f.m_pFont->get_Charset(&cs); printf("  font %ls %lld b%d i%d u%d s%d w%d cs%d\n",n,c.int64,b,i,u,s,w,cs); }
template<class A>static void ex(const char*n,A&&a){ (void)n; try{ a(); }catch(CException*e){ printf("%s throws %s\n",n,e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }
#define T(...) do{ printf("%s\n",#__VA_ARGS__); ex("",[&]{ printf("  = %d\n",(__VA_ARGS__)); }); }while(0)
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxOleInit(); Rec r(TRUE);
 for(int k=0;k<4;k++){ static const int rv[]={1,0,5,-1}; ret=rv[k]; r=Rec(k&1);
  short s=3; watch=&s; T(PX_Short(&r,L"a",s)); T(PX_Short(&r,L"a",s,-7)); USHORT us=3; watch=&us; T(PX_UShort(&r,L"a",us)); T(PX_UShort(&r,L"a",us,65000));
  long l=3; watch=&l; T(PX_Long(&r,L"a",l)); T(PX_Long(&r,L"a",l,-7)); ULONG ul=3; watch=&ul; T(PX_ULong(&r,L"a",ul)); T(PX_ULong(&r,L"a",ul,0xfffffffe)); OLE_COLOR c=3; watch=&c; T(PX_Color(&r,L"a",c)); T(PX_Color(&r,L"a",c,0x80000005));
  BOOL b=3; watch=&b; T(PX_Bool(&r,L"a",b)); T(PX_Bool(&r,L"a",b,TRUE)); T(PX_Bool(&r,L"a",b,17)); T(PX_Bool(&r,L"a",b,0)); printf("%d\n",b);
  CString t=L"v",td=L"def"; watch=&t; T(PX_String(&r,L"a",t)); T(PX_String(&r,L"a",t,td)); T(PX_String(&r,L"a",t,L"lit")); T(PX_String(&r,L"a",t,(LPCTSTR)nullptr));
  CY y={},yd; yd.int64=123456; watch=&y; T(PX_Currency(&r,L"a",y)); T(PX_Currency(&r,L"a",y,yd)); float f=1; watch=&f; T(PX_Float(&r,L"a",f)); T(PX_Float(&r,L"a",f,2.5f)); double d=1; watch=&d; T(PX_Double(&r,L"a",d)); T(PX_Double(&r,L"a",d,2.5));
  HGLOBAL h=0; watch=&h; T(PX_Blob(&r,L"a",h)); T(PX_Blob(&r,L"a",h,(HGLOBAL)0x55)); FF ff; watch=&ff; FONTDESC*fd=(FONTDESC*)0x77; T(PX_Font(&r,L"a",ff)); T(PX_Font(&r,L"a",ff,fd,(LPFONTDISP)0x88));
  LPUNKNOWN u=nullptr; watch=&u; T(PX_IUnknown(&r,L"a",u,IID_IDispatch)); T(PX_IUnknown(&r,L"a",u,IID_IDispatch,(LPUNKNOWN)0x99));
  CPictureHolder p,p2; watch=&p; T(PX_Picture(&r,L"a",p)); T(PX_Picture(&r,L"a",p,p2)); p2.CreateEmpty(); { struct Q{void*p;}; ((void**)&p2); printf("same default %d\n",1);} 
  T(PX_Short(&r,nullptr,s)); T(PX_Short(&r,nullptr,s,1)); T(PX_String(&r,nullptr,t)); T(PX_Blob(&r,nullptr,h)); T(PX_Bool(&r,nullptr,b)); T(PX_Bool(&r,nullptr,b,1)); T(PX_Color(&r,nullptr,c,1));  T(PX_IUnknown(&r,nullptr,u,IID_IDispatch));
 }
 for(int L=0;L<2;L++){ puts("async"); ret=5; Rec z(L,TRUE); feed.RemoveAll(); short s=0;long l=0;ULONG ul=0;USHORT us=0;OLE_COLOR c=0;BOOL b=0;CString t;CY y={};float f=0;double d=0;HGLOBAL h=0;FF ff;LPUNKNOWN u=0;CPictureHolder p;
#define N(...) T(__VA_ARGS__)
  N(PX_Short(&z,L"a",s));N(PX_Short(&z,L"a",s,1));N(PX_UShort(&z,L"a",us));N(PX_UShort(&z,L"a",us,1));N(PX_Long(&z,L"a",l));N(PX_Long(&z,L"a",l,1));N(PX_ULong(&z,L"a",ul));N(PX_ULong(&z,L"a",ul,1));N(PX_Color(&z,L"a",c));N(PX_Color(&z,L"a",c,1));N(PX_Bool(&z,L"a",b));N(PX_Bool(&z,L"a",b,1));N(PX_String(&z,L"a",t));N(PX_String(&z,L"a",t,L"x"));N(PX_String(&z,L"a",t,t));N(PX_Currency(&z,L"a",y));N(PX_Currency(&z,L"a",y,y));N(PX_Float(&z,L"a",f));N(PX_Float(&z,L"a",f,1));N(PX_Double(&z,L"a",d));N(PX_Double(&z,L"a",d,1));N(PX_Blob(&z,L"a",h));N(PX_Font(&z,L"a",ff));N(PX_IUnknown(&z,L"a",u,IID_IDispatch));N(PX_Picture(&z,L"a",p));N(PX_Picture(&z,L"a",p,p));N(PX_VBXFontConvert(&z,ff)); F(ff); DWORD v=3; N(z.CPropExchange::ExchangeVersion(v,0x10001,1)); printf("%lx %lx\n",v,z.m_dwVersion); N(z.CPropExchange::ExchangeVersion(v,0x10001,0)); printf("%lx %lx\n",v,z.m_dwVersion);
 }
 // version
 for(int load=0;load<2;load++)for(int conv=0;conv<2;conv++) for(DWORD v: {0x1234ul,0x20001ul,0x9000ul}) for(int k=0;k<3;k++){ ret=k==2?0:1; Rec q(load); q.m_dwVersion=v; DWORD lv=0x777; feed.RemoveAll(); watch=&lv; if(k==1) feed[L"_Version"]=L"131074"; printf("ver load%d conv%d v%lx k%d\n",load,conv,v,k); ex("ev",[&]{ int z=q.CPropExchange::ExchangeVersion(lv,0x10003,conv); printf("  = %d lv %lx ver %lx\n",z,lv,q.GetVersion()); }); }
 feed.RemoveAll(); ret=1;
 // vbx font
 { FF f; Rec q(TRUE); T(PX_VBXFontConvert(&q,f)); F(f); ret=0; FF f2; T(PX_VBXFontConvert(&q,f2)); F(f2); ret=1; Rec sv(FALSE); T(PX_VBXFontConvert(&sv,f2)); F(f2);
  feed[L"FontName"]=L"Arial"; feed[L"FontSize"]=L"20.5"; feed[L"FontBold"]=L"1"; feed[L"FontItalic"]=L"1"; feed[L"FontUnderline"]=L"1"; feed[L"FontStrikethru"]=L"1"; feed[L"FontStrikethrough"]=L"1"; for(int k=0;k<4;k++){ if(k==1) feed[L"FontBold"]=L"0"; if(k==2) feed.RemoveKey(L"FontName"); if(k==3) {feed[L"FontSize"]=L"0"; ret=0;} FF f3; T(PX_VBXFontConvert(&q,f3)); F(f3); T(PX_VBXFontConvert(&sv,f3)); } 
  feed.RemoveAll(); feed[L"FontSize"]=L"20.123456"; FF f4; T(PX_VBXFontConvert(&q,f4)); F(f4); feed[L"FontSize"]=L"-9"; T(PX_VBXFontConvert(&q,f4)); F(f4); feed[L"FontItalic"]=L"-1";feed[L"FontBold"]=L"-1"; feed[L"FontSize"]=L"9";T(PX_VBXFontConvert(&q,f4)); F(f4); }
 TerminateProcess(GetCurrentProcess(),0); }
