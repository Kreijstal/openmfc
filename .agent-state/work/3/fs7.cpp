#include "fs.h"
int main(){ Start(); srand(5); Fs a(5,3); const wchar_t*al=L"0123456789..  +-eE\t,xX\n"; int n=(int)wcslen(al); for(int i=0;i<4000;++i){ wchar_t s[12]; int k=rand()%8; for(int j=0;j<k;++j) s[j]=al[rand()%n]; s[k]=0; a.m_strEdit=s; int v=a.GetTwipSize(); if(v!=-2) { printf("%d'",v); for(int j=0;j<k;++j) printf(s[j]<32?"\\%d":"%c",s[j]); puts(""); } }
 for(int i=0;i<3000;++i){ int t=rand()*(rand()%4?1:300)-(rand()%8?0:5000); printf("%d=%ls\n",t,(LPCWSTR)a.TwipsToPointString(t)); } Stop(); }
