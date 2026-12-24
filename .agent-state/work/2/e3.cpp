#include "od.h"
AppT app;
struct D : COleDocument {}; struct K : COleLinkingDoc {}; struct S : COleServerDoc { COleServerItem* OnGetEmbeddedItem() override { return nullptr; } };
struct A : CCmdTarget { A() { EnableAutomation(); } };
int main() { Start(app); printf("start %d\n", AfxOleCanExitApp()); { CDocument* p = nullptr; D d; printf("ole %d\n", AfxOleCanExitApp()); } { K k; printf("linking %d\n", AfxOleCanExitApp()); } printf("after %d\n", AfxOleCanExitApp()); { S s; printf("server %d\n", AfxOleCanExitApp()); } printf("after %d\n", AfxOleCanExitApp()); { A a; printf("automation %d\n", AfxOleCanExitApp()); } printf("after %d\n", AfxOleCanExitApp()); Stop(); }
