#pragma once
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxpriv.h>
#include <atlbase.h>
#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>
inline bool g_quiet = false;
inline void L(const char* f, ...) { if (g_quiet) return; va_list a; va_start(a, f); vprintf(f, a); va_end(a); }
template<class F> void Try(F f) { __try { f(); } __except (1) { printf("CRASH\n"); } }
inline std::string N(LPCWSTR s) { if (!s) return "(null)"; std::string r; for (; *s; ++s) r += (*s < 32 || *s > 126) ? '?' : (char)*s; return r; }
inline CString g_dir;
inline std::string P(LPCWSTR s) { if (!s) return "(null)"; CString x(s); CString d(g_dir); if (!d.IsEmpty() && x.GetLength() >= d.GetLength() && !x.Left(d.GetLength()).CompareNoCase(d)) x = L"$" + x.Mid(d.GetLength()); return N(x); }
inline std::string Modes(DWORD m) { char b[99]; sprintf(b, "%08x", m); return b; }
// ---- storages that log
struct LStream : IStream {
    LONG r = 1; CComPtr<IStream> s; std::string n; int* fail;
    LStream(IStream* p, std::string name, int* f) : s(p), n(name), fail(f) {}
    STDMETHODIMP QueryInterface(REFIID i, void** o) { if (i == IID_IUnknown || i == IID_IStream || i == IID_ISequentialStream) { *o = this; AddRef(); return S_OK; } *o = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() { return ++r; } STDMETHODIMP_(ULONG) Release() { if (--r) return r; L("    %s.close\n", n.c_str()); delete this; return 0; }
    STDMETHODIMP Read(void* p, ULONG c, ULONG* g) { ULONG k = 0; HRESULT h = s->Read(p, c, &k); if (g) *g = k; L("    %s.Read(%u)=%u\n", n.c_str(), c, k); return h; }
    STDMETHODIMP Write(const void* p, ULONG c, ULONG* g) { L("    %s.Write(%u)\n", n.c_str(), c); if (fail && *fail == 1) { if (g) *g = 0; return STG_E_MEDIUMFULL; } return s->Write(p, c, g); }
    STDMETHODIMP Seek(LARGE_INTEGER m, DWORD o, ULARGE_INTEGER* p) { L("    %s.Seek(%d,%u)\n", n.c_str(), (int)m.QuadPart, o); return s->Seek(m, o, p); }
    STDMETHODIMP SetSize(ULARGE_INTEGER z) { L("    %s.SetSize(%d)\n", n.c_str(), (int)z.QuadPart); return s->SetSize(z); }
    STDMETHODIMP CopyTo(IStream* t, ULARGE_INTEGER c, ULARGE_INTEGER* a, ULARGE_INTEGER* b) { L("    %s.CopyTo\n", n.c_str()); return s->CopyTo(t, c, a, b); }
    STDMETHODIMP Commit(DWORD f) { L("    %s.Commit(%x)\n", n.c_str(), f); return s->Commit(f); } STDMETHODIMP Revert() { L("    %s.Revert\n", n.c_str()); return s->Revert(); }
    STDMETHODIMP LockRegion(ULARGE_INTEGER a, ULARGE_INTEGER b, DWORD c) { return s->LockRegion(a, b, c); } STDMETHODIMP UnlockRegion(ULARGE_INTEGER a, ULARGE_INTEGER b, DWORD c) { return s->UnlockRegion(a, b, c); }
    STDMETHODIMP Stat(STATSTG* t, DWORD f) { L("    %s.Stat(%u)\n", n.c_str(), f); return s->Stat(t, f); } STDMETHODIMP Clone(IStream** o) { return s->Clone(o); }
};
struct LStorage : IStorage {
    LONG r = 1; CComPtr<IStorage> s; std::string n; int* fail; // 1 write error, 2 create error, 3 commit error
    LStorage(IStorage* p, std::string name, int* f = nullptr) : s(p), n(name), fail(f) {}
    STDMETHODIMP QueryInterface(REFIID i, void** o) { if (i == IID_IUnknown || i == IID_IStorage) { *o = this; AddRef(); return S_OK; } *o = nullptr; return E_NOINTERFACE; }
    STDMETHODIMP_(ULONG) AddRef() { return ++r; } STDMETHODIMP_(ULONG) Release() { if (--r) return r; L("    %s.close\n", n.c_str()); delete this; return 0; }
    bool F(int k) { return fail && *fail == k; }
    STDMETHODIMP CreateStream(const OLECHAR* w, DWORD m, DWORD a, DWORD b, IStream** o) { L("    %s.CreateStream(%s,%x,%u,%u)\n", n.c_str(), N(w).c_str(), m, a, b); *o = nullptr; if (F(2)) return STG_E_ACCESSDENIED; CComPtr<IStream> t; HRESULT h = s->CreateStream(w, m, a, b, &t); if (h != S_OK) { L("      ->%x\n", h); return h; } *o = new LStream(t, n + "/" + N(w), fail); return h; }
    STDMETHODIMP OpenStream(const OLECHAR* w, void* a, DWORD m, DWORD b, IStream** o) { L("    %s.OpenStream(%s,%x,%u)\n", n.c_str(), N(w).c_str(), m, b); *o = nullptr; if (F(4)) return STG_E_ACCESSDENIED; CComPtr<IStream> t; HRESULT h = s->OpenStream(w, a, m, b, &t); if (h != S_OK) { L("      ->%x\n", h); return h; } *o = new LStream(t, n + "/" + N(w), fail); return h; }
    STDMETHODIMP CreateStorage(const OLECHAR* w, DWORD m, DWORD a, DWORD b, IStorage** o) { L("    %s.CreateStorage(%s,%x,%u,%u)\n", n.c_str(), N(w).c_str(), m, a, b); *o = nullptr; if (F(5)) return STG_E_ACCESSDENIED; CComPtr<IStorage> t; HRESULT h = s->CreateStorage(w, m, a, b, &t); if (h != S_OK) { L("      ->%x\n", h); return h; } *o = new LStorage(t, n + "/" + N(w), fail); return h; }
    STDMETHODIMP OpenStorage(const OLECHAR* w, IStorage* p, DWORD m, SNB x, DWORD b, IStorage** o) { L("    %s.OpenStorage(%s,%x)\n", n.c_str(), N(w).c_str(), m); *o = nullptr; CComPtr<IStorage> t; HRESULT h = s->OpenStorage(w, p, m, x, b, &t); if (h != S_OK) { L("      ->%x\n", h); return h; } *o = new LStorage(t, n + "/" + N(w), fail); return h; }
    STDMETHODIMP CopyTo(DWORD a, const IID* b, SNB c, IStorage* d) { L("    %s.CopyTo\n", n.c_str()); return s->CopyTo(a, b, c, d); } STDMETHODIMP MoveElementTo(const OLECHAR* a, IStorage* b, const OLECHAR* c, DWORD d) { return s->MoveElementTo(a, b, c, d); }
    STDMETHODIMP Commit(DWORD f) { L("    %s.Commit(%x)\n", n.c_str(), f); if (F(3)) return STG_E_MEDIUMFULL; return s->Commit(f); } STDMETHODIMP Revert() { L("    %s.Revert\n", n.c_str()); return s->Revert(); }
    STDMETHODIMP EnumElements(DWORD a, void* b, DWORD c, IEnumSTATSTG** d) { return s->EnumElements(a, b, c, d); } STDMETHODIMP DestroyElement(const OLECHAR* w) { L("    %s.DestroyElement(%s)\n", n.c_str(), N(w).c_str()); return s->DestroyElement(w); }
    STDMETHODIMP RenameElement(const OLECHAR* a, const OLECHAR* b) { return s->RenameElement(a, b); } STDMETHODIMP SetElementTimes(const OLECHAR* a, const FILETIME* b, const FILETIME* c, const FILETIME* d) { return s->SetElementTimes(a, b, c, d); }
    STDMETHODIMP SetClass(REFCLSID c) { L("    %s.SetClass(%08x)\n", n.c_str(), c.Data1); return s->SetClass(c); } STDMETHODIMP SetStateBits(DWORD a, DWORD b) { return s->SetStateBits(a, b); } STDMETHODIMP Stat(STATSTG* t, DWORD f) { L("    %s.Stat(%u)\n", n.c_str(), f); return s->Stat(t, f); }
};
inline CComPtr<IStorage> Mem(DWORD extra = 0) { CComPtr<ILockBytes> b; CComPtr<IStorage> s; CreateILockBytesOnHGlobal(nullptr, TRUE, &b); StgCreateDocfileOnILockBytes(b, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE | extra, 0, &s); return s; }
inline void DumpS(IStorage* s, int in = 6) {
    STATSTG t{}; s->Stat(&t, STATFLAG_NONAME); if (in == 6) printf("%*sclass %08x mode %x\n", in, "", t.clsid.Data1, t.grfMode);
    CComPtr<IEnumSTATSTG> e; s->EnumElements(0, nullptr, 0, &e); STATSTG x; std::vector<std::pair<std::wstring, std::pair<DWORD, DWORD>>> v;
    while (e && e->Next(1, &x, nullptr) == S_OK) { v.push_back({x.pwcsName, {x.type, x.clsid.Data1}}); CoTaskMemFree(x.pwcsName); } std::sort(v.begin(), v.end());
    for (auto& i : v) { printf("%*s%s", in, "", N(i.first.c_str()).c_str()); if (i.second.first == STGTY_STORAGE) { printf("/ %08x\n", i.second.second); CComPtr<IStorage> c; HRESULT h = s->OpenStorage(i.first.c_str(), nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, nullptr, 0, &c); if (c) DumpS(c, in + 2); else printf("  (%x)\n", h); }
        else { CComPtr<IStream> c; HRESULT h = s->OpenStream(i.first.c_str(), nullptr, STGM_READ | STGM_SHARE_EXCLUSIVE, 0, &c); if (!c) { printf(" (%x)\n", h); continue; } BYTE b[40]; ULONG r = 0; c->Read(b, 40, &r); STATSTG z{}; c->Stat(&z, STATFLAG_NONAME); printf(" %u:", z.cbSize.LowPart); for (ULONG k = 0; k < r; ++k) printf("%02x", b[k]); printf("\n"); } }
}
inline void DumpF(LPCWSTR path, const char* what = "") {
    printf("    file %s%s: ", what, P(path).c_str()); CComPtr<IStorage> s; HRESULT h = StgOpenStorage(path, nullptr, STGM_READ | STGM_SHARE_DENY_WRITE, nullptr, 0, &s); if (h == STG_E_SHAREVIOLATION || h == STG_E_LOCKVIOLATION) h = StgOpenStorage(path, nullptr, STGM_READ | STGM_TRANSACTED | STGM_SHARE_DENY_NONE, nullptr, 0, &s);
    if (s) { printf("storage\n"); DumpS(s); return; } HANDLE f = CreateFileW(path, GENERIC_READ, 7, nullptr, OPEN_EXISTING, 0, nullptr); if (f == INVALID_HANDLE_VALUE) { printf("none %u\n", GetLastError()); return; }
    BYTE b[40]; DWORD r = 0; ReadFile(f, b, 40, &r, nullptr); printf("(%x) %u:", h, GetFileSize(f, nullptr)); for (DWORD k = 0; k < r; ++k) printf("%02x", b[k]); printf("\n"); CloseHandle(f);
}
// ---- document
inline int g_answer = IDNO; inline int g_fail = 0; // 1 Serialize throws user, 2 file, 3 ole, 4 throws after some data
template<class Base> struct DocT : Base {
    using Base::OnEditChangeIcon; using Base::OnEditConvert; using Base::OnFileSendMail; using Base::GetNextItemOfKind;
    using Base::m_strPathName; using Base::m_strTitle; using Base::m_bModified;    using Base::m_bSameAsLoad; using Base::m_bRemember; using Base::m_lpRootStg; using Base::m_strStorageName; using Base::m_bCompoundFile; using Base::m_bLastVisible; using Base::m_ptd; using Base::m_dwNextItemNumber;
    int value = 0x11223344; bool readmore = false, plain = false;
    DocT() { this->m_bAutoDelete = FALSE; } ~DocT() { L("  ~doc\n"); }
    void State(const char* w = "") {
        printf("  [%s] mod%d emb%d comp%d root%d same%d rem%d name'%s' path'%s' title'%s' next%d vis%d items%d", w, this->m_bModified, this->m_bEmbedded, this->m_bCompoundFile, !!this->m_lpRootStg, this->m_bSameAsLoad, this->m_bRemember, P(this->m_strStorageName).c_str(), P(this->m_strPathName).c_str(), P(this->m_strTitle).c_str(), this->m_dwNextItemNumber, this->m_bLastVisible, (int)this->m_docItemList.GetCount());
        if (this->m_lpRootStg) { STATSTG t{}; bool q = g_quiet; g_quiet = true; HRESULT h = this->m_lpRootStg->Stat(&t, 0); g_quiet = q; printf(" root(%x %08x %s)", h, t.grfMode, P(t.pwcsName).c_str()); } printf("\n");
    }
    void SetRoot(IStorage* s) { if (s) s->AddRef(); if (this->m_lpRootStg) this->m_lpRootStg->Release(); this->m_lpRootStg = s; }
    BOOL OnNewDocument() override { L("  OnNewDocument\n"); return Base::OnNewDocument(); }
    BOOL OnOpenDocument(LPCTSTR p) override { L("  OnOpenDocument(%s)\n", P(p).c_str()); return Base::OnOpenDocument(p); }
    BOOL OnSaveDocument(LPCTSTR p) override { L("  OnSaveDocument(%s)\n", P(p).c_str()); return Base::OnSaveDocument(p); }
    void OnCloseDocument() override { L("  OnCloseDocument\n"); Base::OnCloseDocument(); }
    void DeleteContents() override { L("  DeleteContents root%d emb%d\n", !!this->m_lpRootStg, this->m_bEmbedded); Base::DeleteContents(); }
    void SetPathName(LPCTSTR p, BOOL m) override { L("  SetPathName(%s,%d)\n", P(p).c_str(), m); Base::SetPathName(p, m); }
    void SetTitle(LPCTSTR p) override { L("  SetTitle(%s)\n", P(p).c_str()); Base::SetTitle(p); }
    void SetModifiedFlag(BOOL m) override { L("  SetModifiedFlag(%d)\n", m); Base::SetModifiedFlag(m); }
    BOOL IsModified() override { BOOL b = Base::IsModified(); L("  IsModified=%d\n", b); return b; }
    void UpdateModifiedFlag() override { L("  UpdateModifiedFlag\n"); Base::UpdateModifiedFlag(); }
    BOOL SaveModified() override { L("  SaveModified\n"); return Base::SaveModified(); }
    BOOL DoSave(LPCTSTR p, BOOL r) override { L("  DoSave(%s,%d)\n", P(p).c_str(), r); return Base::DoSave(p, r); }
    BOOL DoFileSave() override { L("  DoFileSave\n"); return Base::DoFileSave(); }
    void ReportSaveLoadException(LPCTSTR p, CException* e, BOOL s, UINT id) override { char b[60] = ""; if (auto* f = DYNAMIC_DOWNCAST(CFileException, e)) sprintf(b, "cause%d os%x", f->m_cause, f->m_lOsError); else if (auto* o = DYNAMIC_DOWNCAST(COleException, e)) sprintf(b, "sc%x", o->m_sc); else if (auto* a = DYNAMIC_DOWNCAST(CArchiveException, e)) sprintf(b, "cause%d", a->m_cause); L("  Report(%s,%s %s,%d,%x)\n", P(p).c_str(), e ? CStringA(e->GetRuntimeClass()->m_lpszClassName).GetString() : "null", b, s, id); Base::ReportSaveLoadException(p, e, s, id); }
    void LoadFromStorage() override { L("  LoadFromStorage same%d\n", this->m_bSameAsLoad); Base::LoadFromStorage(); }
    void SaveToStorage(CObject* o) override { L("  SaveToStorage(%d) same%d rem%d\n", !!o, this->m_bSameAsLoad, this->m_bRemember); Base::SaveToStorage(o); }
    CFile* GetFile(LPCTSTR p, UINT f, CFileException* e) override { L("  GetFile(%s,%x)\n", P(p).c_str(), f); return Base::GetFile(p, f, e); }
    void ReleaseFile(CFile* f, BOOL a) override { L("  ReleaseFile(%d)\n", a); Base::ReleaseFile(f, a); }
    void OnShowViews(BOOL v) override { L("  OnShowViews(%d)\n", v); Base::OnShowViews(v); }
    void AddItem(CDocItem* i) override { L("  AddItem\n"); Base::AddItem(i); } void RemoveItem(CDocItem* i) override { L("  RemoveItem\n"); Base::RemoveItem(i); }
    void OnDocumentEvent(typename Base::DocumentEvent e) override { L("  OnDocumentEvent(%d)\n", e); Base::OnDocumentEvent(e); }
    void OnIdle() override { L("  OnIdle\n"); Base::OnIdle(); } void PreCloseFrame(CFrameWnd* f) override { L("  PreCloseFrame\n"); Base::PreCloseFrame(f); }
    void UpdateFrameCounts() override { L("  UpdateFrameCounts\n"); Base::UpdateFrameCounts(); }
    LPMONIKER GetMoniker(OLEGETMONIKER a) override { L("  GetMoniker(%d)\n", a); return Base::GetMoniker(a); }
    HRESULT OnLoadDocumentFromStream(IStream* s, DWORD m) override { L("  OnLoadDocumentFromStream(%x)\n", m); return Base::OnLoadDocumentFromStream(s, m); }
    BOOL OnCreatePreviewFrame() override { return Base::OnCreatePreviewFrame(); }
    void OnFinalRelease() override { L("  OnFinalRelease\n"); Base::OnFinalRelease(); }
    void Serialize(CArchive& ar) override {
        CFile* f = ar.GetFile(); L("  Serialize(%s) doc%d flat%d mode%x file %s '%s' buf%d root%d same%d\n", ar.IsStoring() ? "store" : "load", ar.m_pDocument == this, ar.m_bForceFlat, 0, f ? CStringA(f->GetRuntimeClass()->m_lpszClassName).GetString() : "none", f ? P(f->GetFilePath()).c_str() : "", ar.IsBufferEmpty(), !!this->m_lpRootStg, this->m_bSameAsLoad);
        if (g_fail == 1) AfxThrowUserException(); if (g_fail == 2) AfxThrowFileException(CFileException::diskFull); if (g_fail == 3) AfxThrowOleException(E_ABORT);
        if (ar.IsStoring()) ar << value; else ar >> value; if (g_fail == 4) AfxThrowArchiveException(CArchiveException::badIndex); if (readmore) { int x; ar >> x; }
        if (!plain) Base::Serialize(ar);
    }
};
struct AppT : CWinApp { int DoMessageBox(LPCTSTR t, UINT f, UINT id) override { printf("  BOX(%s,%x,%x)=%d\n", N(t).c_str(), f, id, g_answer); return g_answer; } void AddToRecentFileList(LPCTSTR p) override { L("  MRU(%s)\n", P(p).c_str()); } void DoWaitCursor(int n) override { L("  Wait(%d)\n", n); CWinApp::DoWaitCursor(n); } };
inline CString g_choice;
struct Manager : CDocManager { BOOL DoPromptFileName(CString& n, UINT t, DWORD f, BOOL o, CDocTemplate*) override { L("  Prompt(%s,%x,%x,%d)\n", P(n).c_str(), t, f, o); if (g_choice.IsEmpty()) return FALSE; n = g_choice; return TRUE; } };
inline void Start(CWinApp& app) { setvbuf(stdout, nullptr, _IONBF, 0); AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), 0); { BOOL ok = AfxOleInit(); if (!ok) printf("OLEINIT FAILED\n"); OleInitialize(nullptr); } app.m_pDocManager = new Manager; wchar_t t[MAX_PATH]; GetTempPathW(MAX_PATH, t); g_dir.Format(L"%sod%u\\", t, GetCurrentProcessId()); CreateDirectoryW(g_dir, nullptr); GetLongPathNameW(g_dir, t, MAX_PATH); g_dir = t; }
inline void Stop() { WIN32_FIND_DATAW d; HANDLE h = FindFirstFileW(g_dir + L"*", &d); if (h != INVALID_HANDLE_VALUE) do { SetFileAttributesW(g_dir + d.cFileName, FILE_ATTRIBUTE_NORMAL); DeleteFileW(g_dir + d.cFileName); } while (FindNextFileW(h, &d)); FindClose(h); RemoveDirectoryW(g_dir); TerminateProcess(GetCurrentProcess(), 0); }
template<class F> void Step(const char* n, F f) { printf("== %s\n", n); try { Try([&] { [&] { try { f(); } catch (CException* e) { char b[40] = ""; if (auto* o = DYNAMIC_DOWNCAST(COleException, e)) sprintf(b, "%x", o->m_sc); if (auto* o = DYNAMIC_DOWNCAST(CFileException, e)) sprintf(b, "%d %x", o->m_cause, o->m_lOsError); printf("  THROWN %s %s\n", CStringA(e->GetRuntimeClass()->m_lpszClassName).GetString(), b); e->Delete(); } }(); }); } catch (...) { printf("  THROWN\n"); } }
