#include "mfs.h"
int main(){ Multi w; auto&a=w.a,&b=w.b; printf("div %s %s floating %d tabbed %d parent mini %s\n",W(a.GetDefaultPaneDivider()).c_str(),W(b.GetDefaultPaneDivider()).c_str(),a.IsFloating(),a.IsTabbed(),W(a.GetParentMiniFrame(TRUE)).c_str()); MF::msgs=Pane::msgs=true; a.ShowPane(0,0,0); puts("--"); b.ShowPane(0,0,0); Done(); }
