#include <atlbase.h>
#include "pp.h"
int main(){ Init(); Page p(1,2); auto*pp=p.I(); Obj o(1),o2(2),o3(3); IUnknown*us[]={&o,&o2,&o3}; g_quiet=true; pp->SetObjects(3,us);
#define G(T,F,init) Try([&]{ T v=init; BOOL r=p.F(L"P",&v); printf(" %d:%g",r,(double)v); },#F " " #T)
 auto gets=[&]{ G(BYTE,GetPropText,1);G(short,GetPropText,1);G(int,GetPropText,1);G(UINT,GetPropText,1);G(long,GetPropText,1);G(DWORD,GetPropText,1); G(float,GetPropText,1);G(double,GetPropText,1); printf(" check");G(int,GetPropCheck,1);G(int,GetPropCheck,0);G(int,GetPropCheck,2); printf(" radio");G(int,GetPropRadio,1);G(int,GetPropRadio,-1); printf(" index");G(int,GetPropIndex,1);G(int,GetPropIndex,-1); for(auto*i:{L"1",L"x"}) Try([&]{ CString v=i; BOOL r=p.GetPropText(L"P",&v); printf(" str %d '%ls'",r,(LPCWSTR)v); },"GS"); puts(""); };
 for(int miss=0;miss<8;++miss){ o.namesHr=miss&1?E_FAIL:0;o2.namesHr=miss&2?E_FAIL:0;o3.namesHr=miss&4?E_FAIL:0; for(int c=0;c<27;++c){ long v[3]={c%3,c/3%3,c/9}; if((miss&1&&v[0])||(miss&2&&v[1])||(miss&4&&v[2]))continue; o.Set(L"P",1,v[0]);o2.Set(L"P",1,v[1]);o3.Set(L"P",1,v[2]); printf("miss %d vals %ld %ld %ld:",miss,v[0],v[1],v[2]); gets(); } }
 // null and odd arguments
 g_quiet=true; o.namesHr=o2.namesHr=o3.namesHr=0; P(p.GetPropText(0,(int*)0)); P(p.GetPropText(L"P",(int*)0)); P(p.GetPropText(L"P",(CString*)0)); P(p.SetPropRadio(0,1)); P(p.GetPropRadio(L"P",0)); 
 // through interfaces of an object that destroys the array
 END; }
