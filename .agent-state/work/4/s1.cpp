#include <vector>
#include "ser.h"
START { 
    app.m_pszProfileName = _tcsdup(L"probe4"); struct A2 : CWinAppEx { using CWinAppEx::SetRegistryKey; }; ((A2&)app).SetRegistryKey(L"OmfcProbe"); RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\OmfcProbe"); app.SetRegistryBase(L"Base");
    Frame f; f.Open(TRUE, 1000, 700); CMDITabInfo i; AreaX* a = AreaOf(f);
    Arch("serialize none", [&](CArchive& ar) { a->Serialize(ar); });
    Arch("open children none", [&](CArchive& ar) { PRIV(*a, SerializeOpenChildren)(ar); });
    f.EnableMDITabs(TRUE, TRUE); Arch("serialize tabs empty", [&](CArchive& ar) { a->Serialize(ar); });
    Child* c[4]; const char* n[] = { "A","B","C","D" }; for (int k = 0; k < 3; ++k) { c[k] = new Child(n[k]); c[k]->path.Format(L"c:\\%hs.txt", n[k]); c[k]->Open(f); } Obj o; o.v = 0x1234; c[1]->obj = &o; c[2]->path = L""; Upd(f);
    Arch("serialize tabs", [&](CArchive& ar) { a->Serialize(ar); });
    Arch("open children", [&](CArchive& ar) { PRIV(*a, SerializeOpenChildren)(ar); });
    Arch("tab group m_wndTab", [&](CArchive& ar) { PRIV(*a, SerializeTabGroup)(ar, &a->m_wndTab, FALSE); });
    f.EnableMDITabs(FALSE); Arch("serialize no tabs but children", [&](CArchive& ar) { a->Serialize(ar); });
    f.EnableMDITabbedGroups(TRUE, i); Upd(f); Arch("serialize one group", [&](CArchive& ar) { a->Serialize(ar); });
    Arch("group", [&](CArchive& ar) { PRIV(*a, SerializeTabGroup)(ar, G(f, 0), FALSE); });
    a->MDITabNewGroup(TRUE); Pump(); G(f, 0)->SetTabBkColor(1, RGB(1, 2, 3)); G(f, 0)->SetTabTextColor(0, RGB(4, 5, 6)); Arch("serialize two groups", [&](CArchive& ar) { a->Serialize(ar); }); S(f, "two");
    Arch("group 0", [&](CArchive& ar) { PRIV(*a, SerializeTabGroup)(ar, G(f, 0), FALSE); }); Arch("group 0 true", [&](CArchive& ar) { PRIV(*a, SerializeTabGroup)(ar, G(f, 0), TRUE); });
    Arch("group 1", [&](CArchive& ar) { PRIV(*a, SerializeTabGroup)(ar, G(f, 1), FALSE); });
    L("save %d", a->SaveState(nullptr, 0)); L("save %d", a->SaveState(L"My", 5)); L("save %d", a->SaveState(L"Sub\\", (UINT)-1)); L("frame save %d", f.SaveMDIState(L"Fr"));
    Reg(HKEY_CURRENT_USER, L"Software\\OmfcProbe"); 
    f.DestroyWindow(); }
FINISH
