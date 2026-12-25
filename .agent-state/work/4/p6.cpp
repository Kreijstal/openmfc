#include "srv.h"
#include "ctx.h"
#include <atlbase.h>
void DumpStg(IStorage* s, const char* n) { if (!s) { L("%s: none", n); return; } IEnumSTATSTG* e = nullptr; if (FAILED(s->EnumElements(0, 0, 0, &e))) { L("%s: enum fails", n); return; } STATSTG t; std::vector<std::string> v; while (e->Next(1, &t, nullptr) == S_OK) { char b[100]; sprintf(b, "%S%s", t.pwcsName[0] < 32 ? t.pwcsName + 1 : t.pwcsName, t.type == STGTY_STORAGE ? "/" : ""); v.push_back(b); CoTaskMemFree(t.pwcsName); } e->Release(); std::sort(v.begin(), v.end()); std::string a; for (auto& x : v) a += x + " "; CLSID c = CLSID_NULL; ReadClassStg(s, &c); CLIPFORMAT f = 0; LPOLESTR u = nullptr; ReadFmtUserTypeStg(s, &f, &u); L("%s: %sclass %s fmt %d user %S conv %x", n, a.c_str(), CN(c), f, u ? u : L"null", GetConvertStg(s)); }
struct Mem : CMemFile { };
void Run() {
  for (int mode = 0; mode < 2; ++mode) { printf("==== compound %d\n", mode);
    Ctx c(0, mode); auto* it = c.it; g_on = false; it->CreateNewItem(kClass); g_on = true; auto* o = g_objs.back();
    DumpStg(it->m_lpStorage, "stg"); 
    Mem f; 
    auto store = [&](int flat) { f.SetLength(0); f.SeekToBegin(); CArchive a(&f, CArchive::store); a.m_pDocument = c.doc; a.m_bForceFlat = flat; it->Serialize(a); a.Close(); L("len %d", (int)(std::min)(f.GetLength(), (ULONGLONG)30)); };
    auto dumpf = [&] { f.SeekToBegin(); BYTE b[24]{}; UINT n = f.Read(b, 24); char t[100]{}; for (UINT i = 0; i < (std::min)(n, 18u); ++i) sprintf(t + strlen(t), "%02x ", b[i]); L("%s", t); };
    if (mode) DumpStg(c.doc->m_lpRootStg, "root");
    Safe("store flat", [&] { store(1); dumpf(); it->State(); DumpStg(it->m_lpStorage, "stg"); });
    Safe("store flat again", [&] { store(1); dumpf(); it->State(); DumpStg(it->m_lpStorage, "stg"); });
    WriteClassStg(it->m_lpStorage, kClass2); WriteFmtUserTypeStg(it->m_lpStorage, 5, (LPOLESTR)L"mine");
    Safe("store flat clean", [&] { store(1); DumpStg(it->m_lpStorage, "stg"); });
    g.dirty = true; Safe("store flat dirty", [&] { store(1); DumpStg(it->m_lpStorage, "stg"); });  g.dirty = false;
    g.dirtyFail = true; Safe("store flat dirtyfail", [&] { store(1); });  g.dirtyFail = false;
    g.dirty = true; g.save = E_FAIL; Safe("store flat save fails", [&] { store(1); }); it->State(); g.save = S_OK; g.dirty = false;
    Safe("store", [&] { store(0); dumpf(); it->State(); });
    Safe("commit1", [&] { it->CommitItem(TRUE); it->State(); });
    g.dirty = true; Safe("store dirty", [&] { store(0); it->State(); });  g.dirty = false;
    Safe("commit0", [&] { it->CommitItem(FALSE); it->State(); });
    c.doc->m_bSameAsLoad = FALSE; IStorage* root = c.doc->m_lpRootStg; IStorage* two = nullptr; if (mode) { StgCreateDocfile(nullptr, STGM_DELETEONRELEASE | STGM_CREATE | STGM_READWRITE | STGM_TRANSACTED | STGM_SHARE_EXCLUSIVE, 0, &two); c.doc->m_lpRootStg = two; }
    for (int d = 0; d < 2; ++d) { g.dirty = d; Safe("save as", [&] { store(0); it->State(); DumpStg(it->m_lpNewStorage, "new"); DumpStg(it->m_lpStorage, "stg"); }); IStorage* s = it->m_lpNewStorage; IStorage* old = it->m_lpStorage;
      Safe(d ? "commit" : "commit fail", [&] { it->CommitItem(d); it->State(); L("stg new%d old%d", it->m_lpStorage == s, it->m_lpStorage == old); }); }
    g.dirty = false; Safe("save as remember 0", [&] { c.doc->m_bRemember = FALSE; store(0); it->State(); IStorage* s = it->m_lpNewStorage; it->CommitItem(TRUE); L("stg new%d", s && it->m_lpStorage == s);  it->State(); c.doc->m_bRemember = TRUE; });
    g.save = E_FAIL; g.dirty = true; Safe("save as fails", [&] { store(0); }); it->State(); g.dirty = false; it->CommitItem(FALSE); it->State(); g.save = S_OK;
    c.doc->m_bSameAsLoad = TRUE;
    Safe("store", [&] { store(0); }); if (mode) DumpStg(c.doc->m_lpRootStg, "root");
    it->SetDrawAspect(DVASPECT_ICON); it->State();
    g_on = false; Mem f1, f2; f.SetLength(0); f.SeekToBegin(); for (int k = 0; k < 2; ++k) { CArchive a(k ? &f2 : &f1, CArchive::store); a.m_pDocument = c.doc; a.m_bForceFlat = k; it->Serialize(a); a.Close(); } g_on = true;
    if (mode) { DumpStg(c.doc->m_lpRootStg, "root"); }
    Safe("release", [&] { it->Release(); });
    for (int k = 0; k < 2; ++k) Safe("load", [&] { auto* n = new Item(c.doc); L("next %lu", c.doc->m_dwNextItemNumber); auto& ff = k ? f2 : f1; ff.SeekToBegin(); CArchive a(&ff, CArchive::load); a.m_pDocument = c.doc; a.m_bForceFlat = k; n->Serialize(a); n->State(); L("next %lu %S", c.doc->m_dwNextItemNumber, g_objs.back() ? g_objs.back()->data.GetString() : L"-"); DumpStg(n->m_lpStorage, "stg"); if (mode) DumpStg(c.doc->m_lpRootStg, "root"); n->Delete(); });
    g.load = E_FAIL; Safe("load fails", [&] { auto* n = new Item(c.doc); f2.SeekToBegin(); CArchive a(&f2, CArchive::load); a.m_pDocument = c.doc; a.m_bForceFlat = TRUE; try { n->Serialize(a); } catch (CException* e) { n->State(); a.Abort(); n->Delete(); throw; } }); g.load = S_OK;
    Safe("load truncated", [&] { auto* n = new Item(c.doc); Mem f3; BYTE b[40]{}; f2.SeekToBegin(); f2.Read(b, 40); f3.Write(b, 40); f3.SeekToBegin(); CArchive a(&f3, CArchive::load); a.m_pDocument = c.doc; a.m_bForceFlat = TRUE; try { n->Serialize(a); } catch (CException* e) { n->State(); a.Abort(); n->Delete(); throw; } });
    Safe("bad version", [&] { auto* n = new Item(c.doc); Mem f3; DWORD v = 0x101; f3.Write(&v, 4); BYTE b[40]{}; f3.Write(b, 40); f3.SeekToBegin(); CArchive a(&f3, CArchive::load); a.m_pDocument = c.doc; a.m_bForceFlat = TRUE; try { n->Serialize(a); } catch (CException* e) { n->State(); a.Abort(); n->Delete(); throw; } });
    { auto* n = new Item(c.doc); auto* m = new Item(c.doc); g_on = false; m->CreateNewItem(kClass); g_on = true; auto* so = g_objs.back(); so->data = L"clone";
      Safe("clone", [&] { L("= %d", n->CreateCloneFrom(m)); n->State(); m->State(); L("%S", g_objs.back()->data.GetString()); });
      g.dirty = true; Safe("clone", [&] { n->Release(); L("= %d", n->CreateCloneFrom(m)); n->State(); m->State(); L("%S", g_objs.back()->data.GetString()); }); 
      g.save = E_FAIL; Safe("clone fails", [&] { n->Release(); L("= %d", n->CreateCloneFrom(m)); n->State(); }); g.save = S_OK; g.dirty = false;
      Safe("convert", [&] { L("= %d", m->ConvertTo(kClass2)); m->State(); DumpStg(m->m_lpStorage, "stg"); });
      Safe("reload", [&] { L("= %d", m->Reload()); m->State(); });
      g.load = E_FAIL; Safe("reload fails", [&] { L("= %d", m->Reload()); m->State(); }); g.load = S_OK;
      n->Release(); g_on = false; n->CreateNewItem(kClass); g_on = true;
      Safe("activateas", [&] { L("= %d", n->ActivateAs(L"Other Object", kClass, kClass2)); n->State(); CLSID t; L("treat %x %s", CoGetTreatAsClass(kClass, &t), CN(t)); L("= %d", n->DoVerb(0, nullptr)); CLSID k; n->GetClassID(&k); L("%s", CN(k)); n->State(); CoTreatAsClass(kClass, CLSID_NULL); });
      Safe("activateas bad", [&] { CLSID x = kClass; x.Data1 = 77; L("= %d", n->ActivateAs(L"Other Object", x, kClass2)); n->State(); CoTreatAsClass(x, CLSID_NULL); });
    }
  } }
MAIN
