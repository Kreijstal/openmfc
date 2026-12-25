#include "ape.h"
class IMPORTED CPropertySection { public: CPropertySection(); ~CPropertySection(); void*s[64]; };
class CPropsetPropExchange : public CPropExchange { public: IMPORTED CPropsetPropExchange(CPropertySection&, IStorage*, BOOL loading);
 IMPORTED BOOL ExchangeProp(LPCTSTR, VARTYPE, void*, const void*) override; IMPORTED BOOL ExchangeBlobProp(LPCTSTR, HGLOBAL*, HGLOBAL) override; IMPORTED BOOL ExchangeFontProp(LPCTSTR, CFontHolder&, const FONTDESC*, LPFONTDISP) override; IMPORTED BOOL ExchangePersistentProp(LPCTSTR, LPUNKNOWN*, REFIID, LPUNKNOWN) override; void*s[32]; };
CWinApp app;
int main(){ setvbuf(stdout,nullptr,_IONBF,0); AfxWinInit(GetModuleHandle(0),0,GetCommandLine(),0); OleInitialize(0);
 FONTDESC ds={sizeof ds,(LPWSTR)L"Courier"}; ds.cySize.int64=90000; ds.sWeight=700; CPropertySection sec; CFontHolder h(nullptr); IFont*f=0; OleCreateFontIndirect(&ds,IID_IFont,(void**)&f); h.SetFont(f);
 { CPropsetPropExchange px(sec,nullptr,FALSE); printf("save %d\n",((CPropExchange&)px).ExchangeFontProp(L"F",h,nullptr,nullptr)); }
 CFontHolder g(nullptr); { CPropsetPropExchange px(sec,nullptr,TRUE); printf("load %d\n",((CPropExchange&)px).ExchangeFontProp(L"F",g,nullptr,nullptr)); } g.m_pFont->AddRef(); printf("refs %ld\n",g.m_pFont->Release());
 TerminateProcess(GetCurrentProcess(),0); }
