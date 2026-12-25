#include <atlbase.h>
#include "pp.h"
int main(){ Init(); Page p(1,2); auto*pp=p.I(); Obj o(1),o2(2),o3(3); IUnknown*us[]={&o,&o2,&o3}; g_quiet=true;
#define G(T,F,init) Try([&]{ T v=init; BOOL r=p.F(L"P",&v); printf(" " #T " " #F " %d -> %lld",r,(long long)(v*100)); },#F " " #T)
#define GS() Try([&]{ CString v=L"init"; BOOL r=p.GetPropText(L"P",&v); printf(" CString %d -> '%ls'\n",r,(LPCWSTR)v); },"GS")
 auto gets=[&]{ G(BYTE,GetPropText,9);G(short,GetPropText,9);G(int,GetPropText,9);G(UINT,GetPropText,9);G(long,GetPropText,9);G(DWORD,GetPropText,9); puts(""); G(float,GetPropText,9);G(double,GetPropText,9);G(int,GetPropCheck,9);G(int,GetPropRadio,9);G(int,GetPropIndex,9);GS(); };
 puts("no objects"); gets(); 
 std::vector<CComVariant> vals={5L,(short)5,-3L,300L,70000L,0L,1L,2L,true,false,2.5,2.5f,L"12",L"-7",L"text",L"",L"1.5",CComVariant()}; { CComVariant n; n.vt=VT_NULL; vals.push_back(n); n.vt=VT_UI4; n.ulVal=4000000000u; vals.push_back(n); n.vt=VT_CY; n.cyVal.int64=12345; vals.push_back(n); n.vt=VT_DATE; n.date=2; vals.push_back(n);} 
 for(auto&v:vals){ o.Set(L"P",1,v); pp->SetObjects(1,us); printf("### %s\n",VS(v).c_str()); gets(); }
 puts("######## several"); for(int k=0;k<4;++k){ o.Set(L"P",1,k==1?7L:6L); o2.Set(L"P",1,k==2?7L:6L); o3.Set(L"P",1,k==3?7L:6L); pp->SetObjects(3,us); printf("differs %d\n",k); gets(); if(k==1||k==2){ g_quiet=false; GS(); G(int,GetPropText,9); G(int,GetPropCheck,9); g_quiet=true; } }
 o.Set(L"P",1,1L);o2.Set(L"P",1,(short)1);o3.Set(L"P",1,true); puts("types"); gets();
 puts("missing in second"); o2.namesHr=DISP_E_UNKNOWNNAME; g_quiet=false; GS(); G(int,GetPropRadio,9); puts(""); puts("missing in first"); o2.namesHr=0; o.namesHr=E_FAIL; GS(); G(int,GetPropRadio,9); g_quiet=true; gets(); o.namesHr=0; puts("missing in all"); o.namesHr=o2.namesHr=o3.namesHr=E_FAIL; gets(); o.namesHr=o2.namesHr=o3.namesHr=0;
 puts("get error first"); for(HRESULT h:{E_FAIL,DISP_E_EXCEPTION,DISP_E_MEMBERNOTFOUND}){ o.getHr=h; gets(); } o.getHr=0; puts("get error second"); o2.getHr=E_FAIL; g_quiet=false; GS(); g_quiet=true; o2.getHr=0;
 puts("######## set"); g_quiet=false;
#define S(T,F,val) Try([&]{ T v=(T)(val); BOOL r=p.F(L"P",v); printf(" " #T " " #F " %d\n",r); },#F " " #T)
#define SETS(x) S(BYTE,SetPropText,x); S(short,SetPropText,x); S(int,SetPropText,x); S(UINT,SetPropText,x); S(long,SetPropText,x); S(DWORD,SetPropText,x); S(float,SetPropText,x); S(double,SetPropText,x); S(int,SetPropCheck,x); S(int,SetPropRadio,x); S(int,SetPropIndex,x)
 pp->SetObjects(1,us); SETS(5); SETS(-2.75); SETS(0); SETS(1); SETS(2); SETS(70000); { CString v=L"abc"; P(p.SetPropText(L"P",v)); v=L""; P(p.SetPropText(L"P",v)); P(p.SetPropText(L"NoProp",v)); }
 puts("######## set several"); pp->SetObjects(3,us); { CString v=L"abc"; P(p.SetPropText(L"P",v)); P(p.SetPropText(L"NoProp",v)); int i=3; P(p.SetPropText(L"P",i)); P(p.SetPropText(L"NoProp",i)); for(HRESULT h:{E_FAIL,DISP_E_EXCEPTION,DISP_E_MEMBERNOTFOUND,E_OUTOFMEMORY,CTL_E_PERMISSIONDENIED}){ printf("error %lx\n",h); o2.putHr=h; P(p.SetPropText(L"P",v)); P(p.SetPropText(L"P",i)); P(p.SetPropCheck(L"P",1)); P(p.SetPropRadio(L"P",1)); P(p.SetPropIndex(L"P",1)); double d=1; P(p.SetPropText(L"P",d)); } o2.putHr=0; o2.namesHr=E_FAIL; P(p.SetPropText(L"P",v)); P(p.SetPropText(L"P",i)); o2.namesHr=0; } pp->SetObjects(0,0); { CString v=L"abc"; P(p.SetPropText(L"P",v)); int i=3; P(p.SetPropText(L"P",i));P(p.SetPropRadio(L"P",i)); }
 puts("######## box"); P(p.MessageBox(L"text")); P(p.MessageBox(L"text",L"cap",MB_YESNO)); p.SetPageName(L"Page name"); P(p.MessageBox(L"text"));
 END; }
