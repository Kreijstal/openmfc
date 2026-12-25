#include "pp.h"
int main(){ Init(); for(int i=0xE000;i<0xFFFF;++i){ CString s; if(s.LoadString(i)&&(s.Find(L"nknown")>=0)) printf("%x '%ls'\n",i,(LPCWSTR)s);} END; }
