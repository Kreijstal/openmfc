#include "pp.h"
int main(){ Init(); for(int i=0xE000;i<0xFFFF;++i){ CString s; if(s.LoadString(i)&&(i>=0xfe00&&i<=0xfe30)) printf("%x '%ls'\n",i,(LPCWSTR)s);} END; }
