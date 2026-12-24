#include "dlg.h"
#include <afxtempl.h>
App theApp; int main() { Start(); std::wstring w; std::string n; for (int i = 0; i < 45; ++i) { printf("%d %u %u\n", i, HashKey<LPCWSTR>(w.c_str()), HashKey<LPCSTR>(n.c_str())); w += (wchar_t)(L'a' + i * 7 % 26); n += (char)(i % 5 == 3 ? 0xe9 : 'a' + i * 7 % 26); } try { printf("%u\n", HashKey<LPCSTR>(nullptr)); } catch (CException* e) { printf("%s\n", e->GetRuntimeClass()->m_lpszClassName); } Stop(); }
