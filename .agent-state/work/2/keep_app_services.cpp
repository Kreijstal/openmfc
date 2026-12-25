// Settings store holder, quit message, fixed allocator and pointer map.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxrich.h>
#include <cstdio>
#include <vector>

#define CHECK(condition) do { ++checks; if (!(condition)) { ++failures; std::printf("line %d: %s\n", __LINE__, #condition); } } while (0)

namespace app_services {
int checks, failures, policies, alive, terminated;

struct Application : CWinAppEx {
    BOOL LoadSysPolicies() override {
        ++policies;
        return CWinAppEx::LoadSysPolicies();
    }
};

class Store : public CSettingsStore {
    DECLARE_DYNCREATE(Store)
public:
    Store() { ++alive; }
    ~Store() override { --alive; }
};
IMPLEMENT_DYNCREATE(Store, CSettingsStore)

struct Members : CSettingsStore {
    static BOOL Admin(CSettingsStore& store) { return static_cast<Members&>(store).m_bAdmin; }
    static BOOL ReadOnly(CSettingsStore& store) { return static_cast<Members&>(store).m_bReadOnly; }
    static DWORD_PTR UserData(CSettingsStore& store) { return static_cast<Members&>(store).m_dwUserData; }
};

void AFXAPI Terminate(BOOL terminate, BOOL unregister) {
    MSG message;
    if (terminate && unregister && !::PeekMessage(&message, nullptr, WM_QUIT, WM_QUIT, PM_NOREMOVE)) ++terminated;
}

// The exit code, or -1 without a quit message.
int TakeQuit() {
    MSG message;
    while (::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
        if (message.message == WM_QUIT) return static_cast<int>(message.wParam);
    return -1;
}
}
using namespace app_services;

Application application;

// Exported by the DLL; the public headers do not declare it.
class __declspec(dllimport) CFixedAlloc {
public:
    CFixedAlloc(UINT size, UINT count);
    void* Alloc();
    void Free(void* memory);
    void FreeAll();
    ~CFixedAlloc();
    UINT m_nAllocSize;
    UINT m_nBlockSize;
    void* m_pBlocks;
    void* m_pNodeFree;
    CRITICAL_SECTION m_protect;
};

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    {
        CSettingsStoreSP pointer(77);
        CSettingsStore& store = pointer.Create(TRUE, FALSE);
        CHECK(Members::Admin(store) && !Members::ReadOnly(store) && Members::UserData(store) == 77);
        CHECK(&pointer.Create(FALSE, TRUE) == &store && Members::Admin(store) && !Members::ReadOnly(store));
    }
    CHECK(CSettingsStoreSP::SetRuntimeClass(RUNTIME_CLASS(Store)) && !CSettingsStoreSP::SetRuntimeClass(RUNTIME_CLASS(CWnd)));
    {
        CSettingsStoreSP pointer;
        CHECK(pointer.Create(FALSE, TRUE).IsKindOf(RUNTIME_CLASS(Store)) && alive == 1);
    }
    CHECK(alive == 0 && CSettingsStoreSP::SetRuntimeClass(nullptr));

    const int before = policies;
    CHECK(application.CWinApp::InitApplication() && policies == before + 1 && application.CWinApp::Register());

    TakeQuit();
    AfxPostQuitMessage(5);
    CHECK(TakeQuit() == 5);
    auto* const previous = application.m_lpfnOleTermOrFreeLib;
    application.m_lpfnOleTermOrFreeLib = Terminate;
    AfxPostQuitMessage(-2);
    application.m_lpfnOleTermOrFreeLib = previous;
    CHECK(terminated == 1 && TakeQuit() == -2);

    {
        CFixedAlloc allocator(20, 2), small_blocks(1, 0);
        CHECK(allocator.m_nAllocSize == 20 && allocator.m_nBlockSize == 2);
        CHECK(small_blocks.m_nAllocSize == sizeof(void*) && small_blocks.m_nBlockSize == 64);
        std::vector<char*> blocks;
        for (int i = 0; i < 5; ++i) {
            blocks.push_back(static_cast<char*>(allocator.Alloc()));
            std::memset(blocks.back(), i, 20);
        }
        CHECK(blocks[1] - blocks[0] == 20 && blocks[4][19] == 4 && blocks[0][0] == 0);
        allocator.Free(blocks[3]);
        allocator.Free(nullptr);
        CHECK(allocator.Alloc() == blocks[3]);
        allocator.FreeAll();
        CHECK(!allocator.m_pBlocks && !allocator.m_pNodeFree && allocator.Alloc());
    }
    {
        CMapPtrToPtr map;
        const auto key = [](INT_PTR i) { return reinterpret_cast<void*>((i * 37) | (i << 40)); };
        for (INT_PTR i = 0; i < 100; ++i) map[key(i)] = reinterpret_cast<void*>(i);
        BOOL found = TRUE;
        void* value = nullptr;
        for (INT_PTR i = 0; i < 100; ++i) found = found && map.Lookup(key(i), value) && value == reinterpret_cast<void*>(i);
        CHECK(found && map.GetCount() == 100 && !map.Lookup(key(200), value));
        int count = 0;
        for (POSITION position = map.GetStartPosition(); position; ++count) {
            void* name;
            map.GetNextAssoc(position, name, value);
            CHECK(name == key(reinterpret_cast<INT_PTR>(value)));
        }
        CHECK(count == 100 && map.RemoveKey(key(5)) && !map.RemoveKey(key(5)));
    }
    CHECK(AfxInitRichEdit2());
    {
        CWnd parent;
        CHECK(parent.CreateEx(0, AfxRegisterWndClass(0), L"", WS_POPUP, 0, 0, 100, 100, nullptr, nullptr));
        HWND handle;
        {
            CRichEditCtrl edit;
            CHECK(edit.Create(WS_CHILD, CRect(0, 0, 50, 50), &parent, 1));
            handle = edit.m_hWnd;
        }
        CHECK(!::IsWindow(handle));
        parent.DestroyWindow();
    }
    std::printf("application services: %d checks, %d failures\n", checks, failures);
    ::TerminateProcess(::GetCurrentProcess(), failures != 0);
}
