#include "ape.h"
CWinApp app;
struct Fake : IFont, IPersistStream { LONG ref=1; CString name=L"MS Shell Dlg"; LONGLONG size=120000; BOOL it=0,un=0,st=0,bold=0; SHORT w=400,cs=1; bool nullname=false; CString seen; HRESULT ok=S_OK; HRESULT nameHr=S_OK;
 STDMETHODIMP QueryInterface(REFIID i,void**o){ *o=0; if(i==IID_IUnknown||i==IID_IFont)*o=(IFont*)this; else if(i==IID_IPersistStream)*o=(IPersistStream*)this; if(!*o)return E_NOINTERFACE; ref++; return S_OK; }
 STDMETHODIMP_(ULONG) AddRef(){return ++ref;} STDMETHODIMP_(ULONG) Release(){return --ref;}
 STDMETHODIMP get_Name(BSTR*p){ seen+=L'N'; *p=nullname?nullptr:name.AllocSysString(); return nameHr;} STDMETHODIMP put_Name(BSTR){return S_OK;}
 STDMETHODIMP get_Size(CY*p){ seen+=L'Z'; p->int64=size; return ok;} STDMETHODIMP put_Size(CY){return S_OK;}
 STDMETHODIMP get_Bold(BOOL*p){ seen+=L'B'; *p=bold; return ok;} STDMETHODIMP put_Bold(BOOL){return S_OK;}
 STDMETHODIMP get_Italic(BOOL*p){ seen+=L'I'; *p=it; return ok;} STDMETHODIMP put_Italic(BOOL){return S_OK;}
 STDMETHODIMP get_Underline(BOOL*p){ seen+=L'U'; *p=un; return ok;} STDMETHODIMP put_Underline(BOOL){return S_OK;}
 STDMETHODIMP get_Strikethrough(BOOL*p){ seen+=L'S'; *p=st; return ok;} STDMETHODIMP put_Strikethrough(BOOL){return S_OK;}
 STDMETHODIMP get_Weight(SHORT*p){ seen+=L'W'; *p=w; return ok;} STDMETHODIMP put_Weight(SHORT){return S_OK;}
 STDMETHODIMP get_Charset(SHORT*p){ seen+=L'C'; *p=cs; return ok;} STDMETHODIMP put_Charset(SHORT){return S_OK;}
 STDMETHODIMP get_hFont(HFONT*){return E_FAIL;} STDMETHODIMP Clone(IFont**){return E_FAIL;} STDMETHODIMP IsEqual(IFont*){ seen+=L'E'; return ok;}
 STDMETHODIMP SetRatio(LONG,LONG){return S_OK;} STDMETHODIMP QueryTextMetrics(TEXTMETRICOLE*){return E_FAIL;} STDMETHODIMP AddRefHfont(HFONT){return S_OK;} STDMETHODIMP ReleaseHfont(HFONT){return S_OK;} STDMETHODIMP SetHdc(HDC){return S_OK;}
 STDMETHODIMP GetClassID(CLSID*c){ seen+=L'c'; *c=CLSID_StdFont; return S_OK;} STDMETHODIMP IsDirty(){return S_OK;} STDMETHODIMP Load(IStream*){return S_OK;} STDMETHODIMP Save(IStream*s,BOOL){ seen+=L's'; return s->Write("font!",5,0);} STDMETHODIMP GetSizeMax(ULARGE_INTEGER*){return E_NOTIMPL;} };
void T(const char*n,std::function<void(Fake&)> f,const FONTDESC*d,IFontDisp*a=nullptr){ Fake k; f(k); CFontHolder h(nullptr); h.m_pFont=(IFont*)&k; auto b=Save([&](CPropExchange*p){ printf("%s r %d",n,p->ExchangeFontProp(L"F",h,d,a)); }); h.m_pFont=0; printf(" %S %zu %02x ref %ld\n",k.seen.GetString(),b.size(),b.size()?b[0]:0xee,k.ref); }
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(0);
 auto same=[](Fake&){}; 
 FONTDESC ds={sizeof ds,(LPWSTR)L"MS Shell Dlg"}; ds.cySize.int64=120000; ds.sWeight=400; ds.sCharset=1;
 for(const FONTDESC*d:{(const FONTDESC*)nullptr,(const FONTDESC*)&ds}){ 
  T("same",same,d); T("cs0",[](Fake&f){f.cs=0;},d); T("cs2",[](Fake&f){f.cs=2;},d); T("cs257",[](Fake&f){f.cs=257;},d); T("w",[](Fake&f){f.w=401;},d); T("size",[](Fake&f){f.size++;},d); T("size80",[](Fake&f){f.size=80000;},d); T("sizehi",[](Fake&f){f.size+=0x100000000;},d); T("name",[](Fake&f){f.name=L"Helv";},d); T("case",[](Fake&f){f.name=L"ms shell dlg";},d); T("longer",[](Fake&f){f.name+=L" ";},d); T("null",[](Fake&f){f.nullname=true;},d); T("empty",[](Fake&f){f.name=L"";},d);
  T("it",[](Fake&f){f.it=1;},d); T("un",[](Fake&f){f.un=1;},d); T("st",[](Fake&f){f.st=1;},d); T("bold",[](Fake&f){f.bold=1;},d); T("fail",[](Fake&f){f.ok=E_FAIL;},d); T("sfalse",[](Fake&f){f.ok=S_FALSE;},d); T("namefail",[](Fake&f){f.nameHr=E_FAIL;},d); T("namesf",[](Fake&f){f.nameHr=S_FALSE;},d);
 }
 { FONTDESC d=ds; d.fItalic=2; T("it2",[](Fake&f){f.it=1;},&d); T("it2=2",[](Fake&f){f.it=2;},&d); d=ds; d.fItalic=TRUE; T("itneg",[](Fake&f){f.it=-1;},&d); d.fUnderline=5; T("un",[](Fake&f){f.it=1;f.un=1;},&d); d=ds; d.fStrikethrough=3; T("st",[](Fake&f){f.st=1;},&d); d=ds; d.sWeight=-1; T("w",[](Fake&f){f.w=-1;},&d);  d=ds; d.lpstrName=(LPWSTR)L"MS SHELL DLG"; T("desccase",same,&d); d.lpstrName=(LPWSTR)L""; T("descempty",[](Fake&f){f.name=L"";},&d); T("descempty/null",[](Fake&f){f.nullname=true;},&d); }
 for(HRESULT h:{S_OK,S_FALSE,E_FAIL}){ Fake a; a.ok=h; T("amb",same,&ds,(IFontDisp*)(IFont*)&a); printf("  amb %S ref %ld\n",a.seen.GetString(),a.ref); T("amb nodesc",same,nullptr,(IFontDisp*)(IFont*)&a); }
 // PX functions through both DLLs
 { CFontHolder h(nullptr); Dump(Save([&](CPropExchange*p){ printf("PX_Font %d ",PX_Font(p,L"F",h,&ds)); })); }
 { short s=-2; USHORT us=0xfffe; long l=-3; ULONG ul=0x80000001; BOOL b=TRUE; float f=1.5f; double d=-2.25; CY cy; cy.int64=0x0102030405060708; CString st=L"xyz"; OLE_COLOR c=0x80000005; HGLOBAL bl=0; COleDateTime dt(2020,1,2,3,4,5); 
   Bytes w=Save([&](CPropExchange*p){ printf("%d%d%d%d%d%d%d%d%d%d%d\n",p->ExchangeVersion(ul,0x20001,TRUE),PX_Short(p,L"s",s),PX_UShort(p,L"us",us,5),PX_Long(p,L"l",l),PX_ULong(p,L"ul",ul,6),PX_Bool(p,L"b",b,TRUE),PX_Float(p,L"f",f,1.5f),PX_Double(p,L"d",d),PX_Currency(p,L"cy",cy),PX_String(p,L"st",st,L"xyz"),PX_Color(p,L"c",c,c)); PX_Blob(p,L"bl",bl); PX_Double(p,L"dt",dt.m_dt); }); Dump(w);
   s=0;us=0;l=0;ul=0;b=5;f=0;d=0;cy.int64=0;st=L"";c=0; ULONG v=0;
   for(size_t n=0;n<=w.size();n+=3){ Bytes x(w.begin(),w.begin()+n); s=0;us=0;l=0;ul=0;b=5;f=0;d=0;cy.int64=0;st=L"";c=0;v=0; dt.m_dt=0; Load(x,[&](CPropExchange*p){ p->ExchangeVersion(v,1,TRUE); PX_Short(p,L"s",s,9); PX_UShort(p,L"us",us,5); PX_Long(p,L"l",l,7); PX_ULong(p,L"ul",ul,6); PX_Bool(p,L"b",b,TRUE); PX_Float(p,L"f",f,1.5f); PX_Double(p,L"d",d,3.5); PX_Currency(p,L"cy",cy); PX_String(p,L"st",st,L"xyz"); PX_Color(p,L"c",c,4); PX_Blob(p,L"bl",bl); PX_Double(p,L"dt",dt.m_dt); }); printf("%zu: %lx %d %u %ld %lx %d %g %g %llx %S %lx %d %g\n",n,v,s,us,l,ul,b,f,d,cy.int64,st.GetString(),c,bl!=0,dt.m_dt); } }
 TerminateProcess(GetCurrentProcess(),0); }
