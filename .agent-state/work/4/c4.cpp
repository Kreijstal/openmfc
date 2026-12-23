#include "vmrec.h"
TheApp app;
int main(){ START; static M m; KnownColors(); printf("vscroll %d hscroll %d\n",GetSystemMetrics(SM_CXVSCROLL),GetSystemMetrics(SM_CYHSCROLL)); for(int w:{4,10,17,18,30})for(int h:{4,10,17,19,40}){ std::string t=Records([&](CDC*d){m.OnDrawStatusBarSizeBox(d,0,CRect(10,12,10+w,12+h));}); printf("%d,%d: %s\n",w,h,t.substr(t.rfind("select font",t.find("Marlett")),22).c_str()); } DONE }
