#pragma once
// A module with dialog templates, made at run time from a copy of this program.
#include <string>
struct ResFile { std::wstring path; HMODULE module = nullptr; HANDLE update = nullptr;
    std::vector<WORD> d;
    ResFile() { wchar_t self[MAX_PATH], dir[MAX_PATH], name[MAX_PATH]; ::GetModuleFileNameW(nullptr, self, MAX_PATH); ::GetTempPathW(MAX_PATH, dir); ::GetTempFileNameW(dir, L"dlg", 0, name); path = name; ::CopyFileW(self, name, FALSE); update = ::BeginUpdateResourceW(name, FALSE); }
    void Word(WORD w) { d.push_back(w); } void Long(DWORD v) { Word(LOWORD(v)); Word(HIWORD(v)); } void Text(const wchar_t* t) { while (*t) Word(*t++); Word(0); }
    void Begin(DWORD style, DWORD ex, WORD items, short cx, short cy, const wchar_t* title) { d.clear(); Long(style); Long(ex); Word(items); Word(0); Word(0); Word(cx); Word(cy); Word(0); Word(0); Text(title); if (style & DS_SETFONT) { Word(8); Text(L"MS Shell Dlg"); } }
    void Item(DWORD style, short x, short y, short cx, short cy, WORD id, WORD atom, const wchar_t* text) { if (d.size() & 1) Word(0); Long(style | WS_CHILD | WS_VISIBLE); Long(0); Word(x); Word(y); Word(cx); Word(cy); Word(id); Word(0xffff); Word(atom); Text(text); Word(0); }
    void Add(LPCWSTR name) { ::UpdateResourceW(update, RT_DIALOG, name, 0, d.data(), DWORD(d.size() * 2)); }
    void AddInit(LPCWSTR name, const std::vector<BYTE>& bytes) { ::UpdateResourceW(update, MAKEINTRESOURCEW(240), name, 0, (void*)bytes.data(), DWORD(bytes.size())); }
    void Use() { ::EndUpdateResourceW(update, FALSE); module = ::LoadLibraryExW(path.c_str(), nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE); AfxSetResourceHandle(module); }
    void Done(HINSTANCE back) { AfxSetResourceHandle(back); ::FreeLibrary(module); ::DeleteFileW(path.c_str()); } };
