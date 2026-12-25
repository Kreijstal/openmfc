#include <afxctl.h>
#include <afxole.h>
#include <afxcoll.h>
#include <cstdio>
#include <initializer_list>
CWinApp app;
static void* watch; static int ret=1; static CMapStringToString feed;
struct Rec:CPropExchange{ Rec(BOOL l,BOOL a=FALSE){m_bLoading=l;m_bAsync=a;m_dwVersion=0x1234;} using CPropExchange::m_dwVersion;
 BOOL ExchangeProp(LPCTSTR n,VARTYPE vt,void*v,const void*d) override { printf("  prop %ls vt %04x v%d d:",n?n:L"(null)",vt,v==watch); if(!d) printf("none"); else switch(vt){ case VT_BSTR: printf("cstr %ls",(LPCTSTR)*(const CString*)d); break; case VT_LPSTR: printf("lpstr %ls",(LPCTSTR)d); break; case VT_I2:printf("%04x",*(WORD*)d);break; case VT_I4:case VT_R4: case 0x8003: case VT_BOOL: printf("%08lx",*(DWORD*)d);break; default: printf("%016llx",*(ULONGLONG*)d);} 
  CString s; if(feed.Lookup(n,s)){ printf(" feed"); switch(vt){ case VT_BSTR:case VT_LPSTR:*(CString*)v=s;break; case VT_R4:*(float*)v=(float)_wtof(s);break; case VT_R8:*(double*)v=_wtof(s);break; case VT_BOOL:*(BOOL*)v=_wtoi(s);break; case VT_I2:*(short*)v=_wtoi(s);break; case VT_CY: ((CY*)v)->int64=(LONGLONG)(_wtof(s)*10000);break; case VT_I4:*(long*)v=_wtoi(s);break; default: printf("?");} puts(""); return 1;} else if(m_bLoading&&!feed.IsEmpty()&&d){ if(vt==VT_BOOL||vt==VT_R4||vt==VT_I4) memcpy(v,d,4); else if(vt==VT_BSTR) *(CString*)v=*(CString*)d; else if(vt==VT_LPSTR) *(CString*)v=(LPCTSTR)d; else memcpy(v,d,vt==VT_I2?2:8);} 
  printf("\n"); return ret; }
 BOOL ExchangeBlobProp(LPCTSTR n,HGLOBAL*b,HGLOBAL d) override { printf("  blob %ls v%d d%p\n",n?n:L"(null)",b==watch,d); return ret; }
 BOOL ExchangeFontProp(LPCTSTR n,CFontHolder&f,const FONTDESC*d,LPFONTDISP a) override { printf("  font %ls v%d d%p a%p\n",n,&f==watch,d,a); return ret; }
 BOOL ExchangePersistentProp(LPCTSTR n,LPUNKNOWN*p,REFIID i,LPUNKNOWN d) override { printf("  pers %ls v%d iid %08lx d%p\n",n,(void*)p==watch,i.Data1,d); if(getenv("X")) *p=nullptr; return ret; } };
struct FF:CFontHolder{ using CFontHolder::m_pFont; FF():CFontHolder(nullptr){} };
static void F(FF&f){ if(!f.m_pFont){puts("  font none");return;} BSTR n; CY c; BOOL b,i,u,s; short w,cs; f.m_pFont->get_Name(&n);f.m_pFont->get_Size(&c);f.m_pFont->get_Bold(&b);f.m_pFont->get_Italic(&i);f.m_pFont->get_Underline(&u);f.m_pFont->get_Strikethrough(&s);f.m_pFont->get_Weight(&w);f.m_pFont->get_Charset(&cs); printf("  font %ls %lld b%d i%d u%d s%d w%d cs%d\n",n,c.int64,b,i,u,s,w,cs); }
template<class A>static void ex(const char*n,A&&a){ (void)n; try{ a(); }catch(CException*e){ printf("%s throws %s\n",n,e->GetRuntimeClass()->m_lpszClassName); e->Delete(); } }
#define T(...) do{ printf("%s\n",#__VA_ARGS__); ex("",[&]{ printf("  = %d\n",(__VA_ARGS__)); }); }while(0)
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxOleInit(); FONTDESC fd={sizeof fd,(LPOLESTR)L"Arial"}; fd.cySize.int64=150000; fd.sWeight=400; fd.fItalic=1; fd.sCharset=2;
 for(int L=0;L<2;L++) for(DWORD v:{0ul}) for(int in=1;in<3;in++) for(int k=0;k<7;k++){ Rec q(L); q.m_dwVersion=v; ret=k!=1; feed.RemoveAll(); FF f; fd.sCharset=in==1?0:2; f.InitializeFont(&fd); F(f); watch=&f; printf("load %d ver %lx init %d k %d\n",L,v,in,k);
 if(k>1){ feed[L"FontName"]=L"Courier"; feed[L"FontSize"]=L"20.3"; feed[L"FontBold"]=L"1"; feed[L"FontItalic"]=L"0"; feed[L"FontUnderline"]=L"1"; feed[L"FontStrikethru"]=L"1"; } if(k==3) {feed[L"FontBold"]=L"0";feed[L"FontItalic"]=L"-1";feed[L"FontUnderline"]=L"5";feed[L"FontStrikethru"]=L"0";} if(k==4) feed[L"FontSize"]=L"0"; if(k==5) feed.RemoveKey(L"FontName"); if(k==6) feed[L"FontSize"]=L"-12";
 T(PX_VBXFontConvert(&q,f)); F(f); f.ReleaseFont(); }
 TerminateProcess(GetCurrentProcess(),0); }
