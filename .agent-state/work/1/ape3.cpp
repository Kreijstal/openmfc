#include "ape.h"
CWinApp app;
const CLSID oldFont={0xFB8F0823,0x0164,0x101B,{0x84,0xED,0x08,0x00,0x2B,0x2E,0xC7,0x13}}, oldPict={0xFB8F0824,0x0164,0x101B,{0x84,0xED,0x08,0x00,0x2B,0x2E,0xC7,0x13}};
// wraps a font and logs what is asked
struct Log : IFont, IPersistStream { IFont*f; LONG ref=1; bool persist=true; int fail=-1; int n=0; bool quiet=false;
 Log(IFont*x):f(x){}
 #define L(name) if(!quiet) printf("   " name "\n")
 STDMETHODIMP QueryInterface(REFIID i,void**o){ const char*s="?"; *o=0; if(i==IID_IUnknown){s="IUnknown";*o=(IFont*)this;} else if(i==IID_IFont){s="IFont";*o=(IFont*)this;} else if(i==IID_IFontDisp){s="IFontDisp";} else if(i==IID_IPersistStream){s="IPersistStream"; if(persist)*o=(IPersistStream*)this;} else if(i==IID_IPersistStreamInit)s="IPersistStreamInit"; else if(i==IID_IDispatch)s="IDispatch"; else if(i==IID_IConnectionPointContainer)s="CPC"; if(!quiet)printf("   QI %s\n",s); if(!*o)return E_NOINTERFACE; ref++; return S_OK; }
 STDMETHODIMP_(ULONG) AddRef(){return ++ref;} STDMETHODIMP_(ULONG) Release(){return --ref;}
 #define F(k,name,call) { L(name); if(fail==k) return E_FAIL; return call; }
 STDMETHODIMP get_Name(BSTR*p) F(0,"get_Name",f->get_Name(p)) STDMETHODIMP put_Name(BSTR p) F(100,"put_Name",f->put_Name(p))
 STDMETHODIMP get_Size(CY*p) F(1,"get_Size",f->get_Size(p)) STDMETHODIMP put_Size(CY p) F(100,"put_Size",f->put_Size(p))
 STDMETHODIMP get_Bold(BOOL*p) F(2,"get_Bold",f->get_Bold(p)) STDMETHODIMP put_Bold(BOOL p) F(100,"put_Bold",f->put_Bold(p))
 STDMETHODIMP get_Italic(BOOL*p) F(3,"get_Italic",f->get_Italic(p)) STDMETHODIMP put_Italic(BOOL p) F(100,"put_Italic",f->put_Italic(p))
 STDMETHODIMP get_Underline(BOOL*p) F(4,"get_Underline",f->get_Underline(p)) STDMETHODIMP put_Underline(BOOL p) F(100,"put_Underline",f->put_Underline(p))
 STDMETHODIMP get_Strikethrough(BOOL*p) F(5,"get_Strike",f->get_Strikethrough(p)) STDMETHODIMP put_Strikethrough(BOOL p) F(100,"put_Strike",f->put_Strikethrough(p))
 STDMETHODIMP get_Weight(SHORT*p) F(6,"get_Weight",f->get_Weight(p)) STDMETHODIMP put_Weight(SHORT p) F(100,"put_Weight",f->put_Weight(p))
 STDMETHODIMP get_Charset(SHORT*p) F(7,"get_Charset",f->get_Charset(p)) STDMETHODIMP put_Charset(SHORT p) F(100,"put_Charset",f->put_Charset(p))
 STDMETHODIMP get_hFont(HFONT*p) F(8,"get_hFont",f->get_hFont(p)) STDMETHODIMP Clone(IFont**p) F(9,"Clone",f->Clone(p))
 STDMETHODIMP IsEqual(IFont*o) { L("IsEqual"); Log*l=(Log*)o; if(fail==10) return E_FAIL; if(fail==11) return S_FALSE; return f->IsEqual(o); }
 STDMETHODIMP SetRatio(LONG a,LONG b) F(12,"SetRatio",f->SetRatio(a,b)) STDMETHODIMP QueryTextMetrics(TEXTMETRICOLE*p) F(13,"QTM",f->QueryTextMetrics(p))
 STDMETHODIMP AddRefHfont(HFONT h) F(14,"AddRefHfont",f->AddRefHfont(h)) STDMETHODIMP ReleaseHfont(HFONT h) F(15,"ReleaseHfont",f->ReleaseHfont(h)) STDMETHODIMP SetHdc(HDC h) F(16,"SetHdc",f->SetHdc(h))
 STDMETHODIMP GetClassID(CLSID*c){ L("GetClassID"); if(fail==20) return E_FAIL; *c=CLSID_StdFont; return S_OK;} STDMETHODIMP IsDirty(){ L("IsDirty"); return S_OK;}
 STDMETHODIMP Load(IStream*){ L("Load"); return S_OK;} STDMETHODIMP Save(IStream*s,BOOL c){ if(!quiet)printf("   Save %d\n",c); if(fail==21) return E_FAIL; return s->Write("font!",5,0);} STDMETHODIMP GetSizeMax(ULARGE_INTEGER*){return E_NOTIMPL;} };
IFont* make(LPCWSTR n,int size,int w=400,int cs=0,BOOL it=0,BOOL un=0,BOOL st=0){ FONTDESC d={sizeof d,(LPWSTR)n}; d.cySize.int64=size; d.sWeight=(SHORT)w; d.sCharset=(SHORT)cs; d.fItalic=it; d.fUnderline=un; d.fStrikethrough=st; IFont*f=0; OleCreateFontIndirect(&d,IID_IFont,(void**)&f); return f; }
void Show(CFontHolder&h){ IFont*f=h.m_pFont; if(!f){ puts("  no font"); return;} BSTR n=0; CY s; SHORT w,c; BOOL i,u,k; f->get_Name(&n); f->get_Size(&s); f->get_Weight(&w); f->get_Charset(&c); f->get_Italic(&i); f->get_Underline(&u); f->get_Strikethrough(&k); printf("  font '%S' %lld w%d c%d %d%d%d\n",n?n:L"null",s.int64,w,c,i,u,k); SysFreeString(n);}
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(0);
 FONTDESC arial={sizeof arial,(LPWSTR)L"Arial"}; arial.cySize.int64=100000; arial.sWeight=400; arial.sCharset=0;
 IFont*same=make(L"Arial",100000); IFont*other=make(L"Courier New",97500,700,0,1,1,1);
 CComQIPtr<IFontDisp> samed(same), otherd(other);
 #define SAVE(txt,font,desc,amb) { printf("# %s\n",txt); CFontHolder h(nullptr); h.m_pFont=font; Dump(Save([&](CPropExchange*p){ printf("  r %d\n",p->ExchangeFontProp(L"F",h,desc,amb)); })); h.m_pFont=nullptr; }
 SAVE("no font",nullptr,nullptr,nullptr) SAVE("no font desc",nullptr,&arial,nullptr) SAVE("no font amb",nullptr,&arial,samed)
 SAVE("same no default",same,nullptr,nullptr) SAVE("same desc",same,&arial,nullptr) SAVE("other desc",other,&arial,nullptr) SAVE("same amb",same,nullptr,samed) SAVE("other amb",other,nullptr,samed) SAVE("amb wins",same,&arial,otherd) SAVE("amb wins2",other,&arial,otherd)
 IFont*dl=make(L"MS Shell Dlg",120000,400,1); SAVE("shell dlg none",dl,nullptr,nullptr) IFont*he=make(L"Helv",120000,400,1); SAVE("helv none",he,nullptr,nullptr) IFont*sy=make(L"MS Sans Serif",120000,400,1); SAVE("sans none",sy,nullptr,nullptr) for(int cs:{0,1,2}) for (int sz:{80000,82500,90000,120000}) for(auto n:{L"MS Shell Dlg",L"Helv",L"MS Sans Serif",L"System"}){ IFont*q=make(n,sz,400,cs); CFontHolder h(nullptr); h.m_pFont=q; auto b=Save([&](CPropExchange*p){ p->ExchangeFontProp(L"F",h,nullptr,nullptr); }); if(b.size()!=0x20+wcslen(n)-(size_t)0) printf("%S %d %d size %zu %02x\n",n,sz,cs,b.size(),b.size()?b[0]:0); h.m_pFont=0; }
 { FONTDESC d=arial; int k=0; auto t=[&](const char*n){ SAVE(n,same,&d,nullptr) d=arial; }; d.fItalic=1;t("italic"); d.fUnderline=1;t("ul"); d.fStrikethrough=1;t("st"); d.sWeight=500;t("w"); d.sCharset=2;t("cs"); d.cySize.int64=100001;t("size"); d.lpstrName=(LPWSTR)L"ARIAL";t("name case"); d.cbSizeofstruct=0;t("cb0"); d.lpstrName=0; }
 { Log l(same); SAVE("log none",(IFont*)&l,nullptr,nullptr) SAVE("log desc",(IFont*)&l,&arial,nullptr) for(int f=0;f<8;f++){ l.fail=f; printf("fail %d ",f); SAVE("log desc",(IFont*)&l,&arial,nullptr) } l.fail=20; SAVE("clsid fails",(IFont*)&l,nullptr,nullptr) l.fail=21; SAVE("save fails",(IFont*)&l,nullptr,nullptr) l.persist=false; SAVE("no persist",(IFont*)&l,nullptr,nullptr) printf("ref %ld\n",l.ref); 
   l.fail=-1; l.persist=true; SAVE("log ambient",same,&arial,(IFontDisp*)(IFont*)&l) l.fail=10; SAVE("log ambient fail",same,&arial,(IFontDisp*)(IFont*)&l) l.fail=11; SAVE("log ambient differs",same,&arial,(IFontDisp*)(IFont*)&l) l.fail=-1; SAVE("log font ambient",(IFont*)&l,&arial,samed) printf("ref %ld\n",l.ref); 
   struct NoFont: Log{ using Log::Log; STDMETHODIMP QueryInterface(REFIID i,void**o){ *o=0; puts("   QI none"); return E_NOINTERFACE;} } nf(same); SAVE("ambient no IFont",same,&arial,(IFontDisp*)(IFont*)&nf) SAVE("ambient no IFont other",same,nullptr,(IFontDisp*)(IFont*)&nf) }
 // loading
 Bytes good=Save([&](CPropExchange*p){ CFontHolder h(nullptr); h.m_pFont=other; p->ExchangeFontProp(L"F",h,&arial,nullptr); h.m_pFont=0; }); printf("good "); Dump(good);
 std::vector<std::pair<const char*,Bytes>> in={{"good",good},{"ff",{0xff}},{"empty",{}},{"flag",{0}},{"null",Bytes(17,0)}};
 { Bytes b=good; b.resize(20); in.push_back({"short",b}); b=good; b.resize(17); in.push_back({"class only",b}); b=good; b.push_back(1); b.push_back(2); in.push_back({"longer",b}); b=good; memcpy(&b[1],&oldFont,16); in.push_back({"old class",b}); b=good; memcpy(&b[1],&CLSID_StdPicture,16); in.push_back({"picture class",b}); b=good; b[1]^=0x55; in.push_back({"unknown class",b}); b=good; b[0]=5; in.push_back({"flag 5",b}); b=good; b[17]=9; in.push_back({"version 9",b}); b=good; b.resize(b.size()-3); in.push_back({"short name",b}); b=good; b.resize(8); in.push_back({"short class",b}); }
 for(auto&x:in) for(int k=0;k<5;k++){ printf("# load %s %d\n",x.first,k); CFontHolder h(nullptr); if(k&1){ h.InitializeFont(&arial,nullptr);} Load(x.second,[&](CPropExchange*p){ printf("  r %d\n",p->ExchangeFontProp(L"F",h,k==2||k==4?&arial:nullptr,k>=3?otherd.p:nullptr)); }); Show(h); }
 // pictures
 { HBITMAP bm=CreateBitmap(2,2,1,1,"\x40\0\x80\0"); PICTDESC pd={sizeof pd,PICTYPE_BITMAP}; pd.bmp.hbitmap=bm; IPicture*pic=0; OleCreatePictureIndirect(&pd,IID_IPicture,FALSE,(void**)&pic); PICTDESC e={sizeof e,PICTYPE_NONE}; IPicture*emp=0; OleCreatePictureIndirect(&e,IID_IPicture,FALSE,(void**)&emp);
   IUnknown*u=pic; Bytes pb=Save([&](CPropExchange*p){ printf("pic r %d\n",p->ExchangePersistentProp(L"P",&u,IID_IPicture,nullptr)); }); Dump(pb); u=emp; Bytes eb=Save([&](CPropExchange*p){ printf("empty pic r %d\n",p->ExchangePersistentProp(L"P",&u,IID_IPicture,nullptr)); }); Dump(eb);
   { CPictureHolder h; Dump(Save([&](CPropExchange*p){ printf("PX_Picture null r %d\n",PX_Picture(p,L"P",h)); })); h.CreateEmpty(); Dump(Save([&](CPropExchange*p){ printf("PX_Picture empty r %d\n",PX_Picture(p,L"P",h)); })); }
   auto sh=[&](Bytes b,const char*n){ for(int k=0;k<3;k++){ IUnknown*u=0; printf("# load %s %d\n",n,k); Load(b,[&](CPropExchange*p){ printf("  r %d\n",p->ExchangePersistentProp(L"P",&u,k==1?IID_IUnknown:IID_IPicture,k==2?pic:nullptr)); }); if(u){ CComQIPtr<IPicture> q(u); SHORT t=99; OLE_HANDLE hh=0; OLE_XSIZE_HIMETRIC w=0; if(q){ q->get_Type(&t); q->get_Handle(&hh); q->get_Width(&w);} BITMAP bi={}; GetObject((HGDIOBJ)(UINT_PTR)hh,sizeof bi,&bi); printf("  pic %d type %d %ldx%ld same %d\n",q!=0,t,bi.bmWidth,bi.bmHeight,q==pic); u->Release(); } else puts("  none"); } };
   sh(pb,"pic"); sh(eb,"empty"); Bytes b=pb; memcpy(&b[1],&oldPict,16); sh(b,"old pic"); b=pb; b.resize(b.size()-5); sh(b,"short pic"); b.resize(17); sh(b,"class only"); b=pb; b.push_back(1); sh(b,"longer"); b=pb; b[17]=9; sh(b,"bad magic"); b=good; sh(b,"font as pic"); b=pb; for(int i=0;i<4;i++) b[21+i]=0xff; sh(b,"size -1"); for(int i=0;i<4;i++) b[21+i]=0; sh(b,"size 0"); }
 TerminateProcess(GetCurrentProcess(),0); }
