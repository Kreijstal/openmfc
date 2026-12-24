#pragma once
#include "od.h"
const CLSID kObj = {0x5b0a6c31, 0x7d42, 0x4e0c, {0x91, 0x5e, 0x2f, 0x60, 0x1b, 0x9d, 0x3a, 0x01}};
struct Reg { HKEY root = HKEY_LOCAL_MACHINE; wchar_t key[80] = L"Software\\Classes\\CLSID\\"; Reg() { StringFromGUID2(kObj, key + wcslen(key), 40); if (RegSetValueW(root, key, REG_SZ, L"x", 0)) { root = HKEY_CURRENT_USER; RegSetValueW(root, key, REG_SZ, L"x", 0); } RegSetValueW(root, CString(key) + L"\\InprocHandler32", REG_SZ, L"ole32.dll", 0); } ~Reg() { RegDeleteTreeW(root, key); } };
struct Item : COleClientItem {
    DECLARE_SERIAL(Item)
    int extra = 0;
    explicit Item(COleDocument* d = nullptr) : COleClientItem(d) {} ~Item() { L("  ~item%d\n", extra); }
    bool Make(int c) { extra = c; m_dwItemNumber = GetNewItemNumber(); GetItemStorage(); OleCreateDefaultHandler(kObj, nullptr, IID_PPV_ARGS(&m_lpObject)); CComPtr<IPersistStorage> p; m_lpObject->QueryInterface(&p); p->InitNew(m_lpStorage); OleSave(p, m_lpStorage, TRUE); WriteClassStg(m_lpStorage, kObj); CComPtr<IStream> s; m_lpStorage->CreateStream(L"Data", STGM_CREATE | STGM_WRITE | STGM_SHARE_EXCLUSIVE, 0, 0, &s); s->Write(&c, 4, nullptr); s.Release(); p->SaveCompleted(nullptr); return FinishCreate(S_OK); }
    void Serialize(CArchive& ar) override { L("  item%d.Serialize(%d)\n", extra, ar.IsStoring()); COleClientItem::Serialize(ar); if (ar.IsStoring()) ar << extra; else ar >> extra; }
    void WriteItem(CArchive& ar) override { L("  item%d.WriteItem\n", extra); COleClientItem::WriteItem(ar); }
    void ReadItem(CArchive& ar) override { L("  item.ReadItem\n"); COleClientItem::ReadItem(ar); }
    void CommitItem(BOOL b) override { L("  item%d.CommitItem(%d)\n", extra, b); COleClientItem::CommitItem(b); }
    void GetItemStorage() override { L("  item.GetItemStorage\n"); COleClientItem::GetItemStorage(); }
    void Release(OLECLOSE c) override { L("  item%d.Release(%d)\n", extra, c); COleClientItem::Release(c); }
    void OnFinalRelease() override { L("  item%d.OnFinalRelease\n", extra); COleClientItem::OnFinalRelease(); }
    void OnChange(OLE_NOTIFICATION, DWORD) override {}
    void State() { STATSTG t{}; g_quiet = true; if (m_lpStorage) m_lpStorage->Stat(&t, 0); g_quiet = false; printf("   item%d num%d obj%d stg%d(%s %x) new%d commit%d state%d type%d\n", extra, m_dwItemNumber, !!m_lpObject, !!m_lpStorage, N(t.pwcsName).c_str(), t.grfMode, !!m_lpNewStorage, m_bNeedCommit, m_nItemState, m_nItemType); }
};
IMPLEMENT_SERIAL(Item, COleClientItem, 1)
template<class D> void Items(D& d) { bool q = g_quiet; g_quiet = true; POSITION p = d.GetStartPosition(); while (auto* i = d.GetNextClientItem(p)) { static_cast<Item*>(i)->State(); g_quiet = true; } g_quiet = q; }
