#include "ol.h"
AppT app;
int main() { Start(app); Reg reg; g_quiet = true; LT t; LDoc& d = Make(t); d.EnableCompoundFile(); d.OnNewDocument(); for (int f = 1; f < 5; ++f) { g_fail = f; Try([&] { printf("%d save null %x\n", f, d.m_xPersistFile.Save(nullptr, FALSE)); }); } g_fail = 0; LDoc& e = Make(t); Try([&] { printf("flat %x\n", e.m_xPersistFile.Save(nullptr, FALSE)); }); reg.~Reg(); Stop(); }
