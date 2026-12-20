#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <afxrich.h>
#include <cstdio>

namespace {
int failures;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

void checkFormatting(HWND window) {
    CRichEditCtrl ctrl;
    ctrl.m_hWnd = window;
    ::SetWindowTextW(window, L"alpha beta");
    CHARFORMATW standard{};
    CHARFORMAT2W extended{};
    DWORD mask = ctrl.GetDefaultCharFormat(standard);
    CHECK(standard.cbSize == sizeof(standard) && (mask & CFM_BOLD));
    CHECK(ctrl.GetDefaultCharFormat(extended) && extended.cbSize == sizeof(extended));
    ctrl.SetSel(0, 5);
    standard.dwMask = CFM_BOLD | CFM_ITALIC;
    standard.dwEffects = CFE_BOLD;
    CHECK(ctrl.SetSelectionCharFormat(standard));
    standard = {};
    mask = ctrl.GetSelectionCharFormat(standard);
    CHECK(standard.cbSize == sizeof(standard) && (mask & CFM_BOLD));
    CHECK((standard.dwEffects & CFE_BOLD) && !(standard.dwEffects & CFE_ITALIC));
    CHECK(ctrl.GetSelText() == L"alpha");
    CString text;
    CHECK(ctrl.GetTextRange(6, 10, text) == 4 && text == L"beta");
    PARAFORMAT format{};
    format.dwMask = PFM_ALIGNMENT;
    format.wAlignment = PFA_CENTER;
    CHECK(ctrl.SetParaFormat(format));
    format = {};
    mask = ctrl.GetParaFormat(format);
    CHECK(format.cbSize == sizeof(format) && (mask & PFM_ALIGNMENT));
    CHECK(format.wAlignment == PFA_CENTER);
    ctrl.m_hWnd = nullptr;
}

void checkItem(HWND window) {
    IRichEditOle* editor = nullptr;
    CHECK(::SendMessageW(window, EM_GETOLEINTERFACE, 0, reinterpret_cast<LPARAM>(&editor)));
    if (!editor) return;
    REOBJECT source{};
    source.cbStruct = sizeof(source);
    source.dvaspect = DVASPECT_CONTENT;
    source.clsid = CLSID_StaticDib;
    CHECK(SUCCEEDED(editor->GetClientSite(&source.polesite)));
    ILockBytes* bytes = nullptr;
    CHECK(SUCCEEDED(::CreateILockBytesOnHGlobal(nullptr, TRUE, &bytes)));
    CHECK(SUCCEEDED(::StgCreateDocfileOnILockBytes(bytes, STGM_CREATE | STGM_READWRITE | STGM_SHARE_EXCLUSIVE,
                                                  0, &source.pstg)));
    CHECK(SUCCEEDED(::OleCreateDefaultHandler(source.clsid, nullptr, IID_PPV_ARGS(&source.poleobj))));
    if (source.poleobj && source.pstg && source.polesite) {
        struct Item : CRichEditCntrItem {
            using CRichEditCntrItem::CRichEditCntrItem;
            IStorage* Storage() const { return m_lpStorage; }
        };
        struct Guarded {
            Item item;
            DWORD_PTR guard[2] = {0x1122334455667788ULL, 0x8877665544332211ULL};
            explicit Guarded(REOBJECT* source) : item(source) {}
        };
        alignas(Guarded) unsigned char memory[sizeof(Guarded)];
        auto* guarded = new (memory) Guarded(&source);
        auto& item = guarded->item;
        CHECK(item.m_lpObject == source.poleobj && item.Storage() == source.pstg);
        CHECK(item.GetClientSite() == source.polesite && item.m_lpClientSite == source.polesite);
        CHECK(!item.IsMarked() && !item.m_bLock);
        item.Mark(TRUE);
        CHECK(item.IsMarked());
        item.Mark(FALSE);
        item.m_bLock = TRUE;
        CHECK(item.IsMarked());
        item.m_bLock = FALSE;
        guarded->~Guarded();
        DWORD_PTR after[2];
        memcpy(after, memory + sizeof(Item), sizeof(after));
        CHECK(after[0] == 0x1122334455667788ULL && after[1] == 0x8877665544332211ULL);
    }
    if (source.poleobj) source.poleobj->Release();
    if (source.pstg) source.pstg->Release();
    if (bytes) bytes->Release();
    if (source.polesite) source.polesite->Release();
    editor->Release();
}
}

int main() {
    if (FAILED(OleInitialize(nullptr))) return 2;
    CHECK(AfxInitRichEdit5());
    HWND window = ::CreateWindowExW(0, MSFTEDIT_CLASS, L"", WS_POPUP | ES_MULTILINE, 0, 0, 400, 200,
                                    nullptr, nullptr, ::GetModuleHandleW(nullptr), nullptr);
    CHECK(window);
    if (window) {
        checkFormatting(window);
        checkItem(window);
        DestroyWindow(window);
    }
    OleUninitialize();
    std::printf("Rich edit tests %s\n", failures ? "failed" : "passed");
    return failures ? 1 : 0;
}
