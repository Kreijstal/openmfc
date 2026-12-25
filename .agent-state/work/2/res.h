#pragma once
#include <vector>
// Resources that a program would have: menus 100, 101, 102 and texts, in a copy of the program.
struct TestResources {
    wchar_t path[MAX_PATH]{}; HINSTANCE module = nullptr;
    static void Text(std::vector<WORD>& d, LPCWSTR t) { do d.push_back(*t); while (*t++); }
    static void Item(std::vector<WORD>& d, WORD f, WORD id, LPCWSTR t) { d.push_back(f); if (!(f & MF_POPUP)) d.push_back(id); Text(d, t); }
    static std::vector<WORD> Menu(LPCWSTR first, WORD id) { std::vector<WORD> m{0, 0}; Item(m, MF_POPUP, 0, first); Item(m, 0, id, L"&One\tCtrl+1"); Item(m, MF_END, WORD(id + 1), L"&Two"); Item(m, MF_POPUP | MF_END, 0, L"&Window"); Item(m, MF_END, 0xE130, L"&New Window"); return m; }
    TestResources() {
        wchar_t file[MAX_PATH], dir[MAX_PATH]; GetTempPathW(MAX_PATH, dir); GetTempFileNameW(dir, L"prb", 0, path); GetModuleFileNameW(nullptr, file, MAX_PATH); CopyFileW(file, path, FALSE);
        HANDLE u = BeginUpdateResourceW(path, TRUE);
        for (WORD i = 0; i < 6; ++i) { CString t; t.Format(L"&Menu%d", i); auto m = Menu(t, WORD(300 + 10 * i)); UpdateResourceW(u, RT_MENU, MAKEINTRESOURCEW(100 + i), 0, m.data(), DWORD(m.size() * 2)); }
        std::vector<WORD> s; for (int id = 96; id < 112; ++id) { CString t; if (id >= 100 && id < 106) t.Format(L"Title%d\nDoc%d\nType%d\nFilter%d (*.x%d)\n.x%d\nReg.%d\nReg name %d", id, id, id, id, id, id, id, id); s.push_back(WORD(t.GetLength())); for (int i = 0; i < t.GetLength(); ++i) s.push_back(t[i]); }
        UpdateResourceW(u, RT_STRING, MAKEINTRESOURCEW(7), 0, s.data(), DWORD(s.size() * 2));
        EndUpdateResourceW(u, FALSE); module = LoadLibraryExW(path, nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE); AfxSetResourceHandle(module);
    }
};
