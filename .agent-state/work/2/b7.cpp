#include "ost.h"
AppT app; using Doc = DocT<COleDocument>;
int main() { Start(app); Reg reg; DVTARGETDEVICE t{sizeof t}; Doc d; Stub s; auto* x = new Item(&d); x->m_lpObject = &s;
 Step("stub item", [&] { printf(" %d\n", x->SetPrintDevice(&t)); }); Step("stub item null", [&] { printf(" %d\n", x->SetPrintDevice((DVTARGETDEVICE*)nullptr)); }); Step("doc", [&] { printf(" %d\n", d.ApplyPrintDevice(&t)); });
 Doc e; auto* y = new Item(&e); y->Make(3); Step("real item", [&] { printf(" %d\n", y->SetPrintDevice(&t)); }); Step("real null", [&] { printf(" %d\n", y->SetPrintDevice((DVTARGETDEVICE*)nullptr)); }); Step("doc", [&] { printf(" %d ptd%d\n", e.ApplyPrintDevice(&t), !!e.m_ptd); });
 g_quiet = true; reg.~Reg(); Stop(); }
