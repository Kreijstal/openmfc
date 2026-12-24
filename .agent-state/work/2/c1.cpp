#include "od.h"
AppT app;
struct D : CDocument { D() { m_bAutoDelete = FALSE; } using CDocument::ReportSaveLoadException; };
int main() { Start(app); D d; CString f = L"C:\\x\\y.z";
  for (int c = 0; c < 10; ++c) { auto* e = new CArchiveException(c, L"arc"); printf("archive %d", c); d.ReportSaveLoadException(f, e, FALSE, AFX_IDP_FAILED_TO_OPEN_DOC); d.ReportSaveLoadException(f, e, TRUE, AFX_IDP_FAILED_TO_SAVE_DOC); e->Delete(); }
  for (int c = 0; c < 16; ++c) for (int s = 0; s < 2; ++s) { auto* e = new CFileException(c, -1, c == 3 ? L"own" : nullptr); printf("file %d save%d", c, s); d.ReportSaveLoadException(f, e, s, s ? AFX_IDP_FAILED_TO_SAVE_DOC : AFX_IDP_FAILED_TO_OPEN_DOC); printf("   name %s\n", N(e->m_strFileName).c_str()); e->Delete(); }
  auto t = [&](CException* e, const char* n) { printf("%s ", n); Try([&] { d.ReportSaveLoadException(f, e, TRUE, 0xF102); }); printf("\n"); if (e) e->Delete(); };
  try { AfxThrowMemoryException(); } catch (CException* e) { t(e, "memory"); } try { AfxThrowNotSupportedException(); } catch (CException* e) { t(e, "notsup"); } try { AfxThrowOleException(E_FAIL); } catch (CException* e) { t(e, "ole"); } try { AfxThrowResourceException(); } catch (CException* e) { t(e, "res"); } try { AfxThrowInvalidArgException(); } catch (CException* e) { t(e, "arg"); } t(nullptr, "null");
  Stop(); }
