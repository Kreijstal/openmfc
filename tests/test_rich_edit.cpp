#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <afxrich.h>
#include <cstdio>

namespace {
CWinApp app;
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

struct DocumentProbe : CRichEditDoc {
    CRichEditCntrItem* CreateClientItem(REOBJECT* object) const override {
        return new CRichEditCntrItem(object, const_cast<DocumentProbe*>(this));
    }
};

struct ViewProbe : CRichEditView {
    void Document(CRichEditDoc* doc) { m_pDocument = doc; }
    void PostNcDestroy() override {}
    int missing = 0;
    void OnTextNotFound(LPCWSTR) override { ++missing; }
    BOOL CreateChild(CWnd* parent) {
        return Create(nullptr, nullptr, AFX_WS_DEFAULT_VIEW, CRect(0,0,320,220), parent,
                      AFX_IDW_PANE_FIRST, nullptr);
    }
    IRichEditOleCallback* Callback() { return &m_xRichEditOleCallback; }
    HRESULT QueryAcceptData(IDataObject*, CLIPFORMAT* cf, DWORD, BOOL, HGLOBAL) override {
        *cf = CF_UNICODETEXT;
        return S_FALSE;
    }
    HMENU GetContextMenu(WORD, IOleObject*, CHARRANGE*) override {
        return reinterpret_cast<HMENU>(static_cast<UINT_PTR>(0x1234));
    }
    void testState(HWND control) {
        CHECK(m_nWordWrap == WrapToWindow && m_nBulletIndent == 720);
        CHECK(m_sizePaper == CSize(12240,15840) && m_rectMargin == CRect(0,0,0,0));
        CHECK(m_aPageStart.GetSize() == 0 && !m_lpRichEditOle);
        CHECK(m_bSyncCharFormat && m_bSyncParaFormat);
        CHECK(m_charformat.cbSize == sizeof(m_charformat));
        CHECK(m_paraformat.cbSize == sizeof(m_paraformat));
        CREATESTRUCT cs{};
        cs.style = WS_CHILD | WS_VISIBLE | WS_BORDER;
        CHECK(PreCreateWindow(cs));
        CHECK(cs.lpszClass && !wcscmp(cs.lpszClass, MSFTEDIT_CLASS));
        CHECK((cs.style & (WS_CLIPSIBLINGS | ES_MULTILINE)) == (WS_CLIPSIBLINGS | ES_MULTILINE));
        m_hWnd = control;
        CHECK(&GetCharFormatSelection() == &m_charformat);
        CHECK(&GetParaFormatSelection() == &m_paraformat);
        CHECK(!m_bSyncCharFormat && !m_bSyncParaFormat);
        LRESULT result = -1;
        NMHDR header{};
        OnSelChange(&header, &result);
        CHECK(m_bSyncCharFormat && m_bSyncParaFormat);
        ::SetWindowTextW(control, L"alpha beta alpha");
        GetRichEditCtrl().SetSel(0, 0);
        m_bFirstSearch = TRUE;
        CHECK(FindTextSimple(L"beta", TRUE, FALSE, TRUE));
        CHECK(GetRichEditCtrl().GetSelText() == L"beta");
        CHECK(!m_bFirstSearch && m_lInitialSearchPos == 0);
        m_hWnd = nullptr;
    }
    void testPrint(HWND window, CDC& dc) {
        m_hWnd = window;
        CPrintInfo info;
        OnBeginPrinting(&dc, &info);
        CHECK(m_aPageStart.GetSize() == 1 && m_aPageStart[0] == 0);
        info.m_rectDraw.SetRect(1,2,3,4);
        info.m_nCurPage = 3;
        OnPrepareDC(&dc, &info);
        CHECK(info.m_bContinuePrinting && info.m_nCurPage == 3);
        CHECK(info.m_rectDraw == CRect(1,2,3,4));
        CHECK(m_aPageStart.GetSize() == 3 && m_aPageStart[1] == 10 && m_aPageStart[2] == 20);
        if (m_aPageStart.GetSize() == 3) {
            OnPrint(&dc, &info);
            CHECK(info.GetMaxPage() == 3);
            info.m_nCurPage = 4;
            OnPrepareDC(&dc, &info);
            CHECK(!info.m_bContinuePrinting && info.m_nCurPage == 4);
        }
        OnEndPrinting(&dc, &info);
        CHECK(m_aPageStart.GetSize() == 0);
        m_hWnd = nullptr;
    }
};

LRESULT CALLBACK printProc(HWND hwnd, UINT msg, WPARAM w, LPARAM l) {
    if (msg == EM_GETTEXTLENGTHEX) return 25;
    if (msg == EM_FORMATRANGE && l) {
        auto* format = reinterpret_cast<FORMATRANGE*>(l);
        CHECK(format->hdc && format->hdcTarget);
        CHECK(format->chrg.cpMax == -1);
        return format->chrg.cpMin + 10;
    }
    return ::DefWindowProcW(hwnd, msg, w, l);
}

void checkView(HWND control) {
    DocumentProbe doc;
    ViewProbe view;
    view.Document(&doc);
    view.testState(control);
    doc.m_bUpdateObjectCache = FALSE;
    auto* callback = view.Callback();
    IStorage* storage = nullptr;
    CHECK(callback->GetNewStorage(&storage) == S_OK && storage);
    CHECK(doc.m_bUpdateObjectCache);
    doc.m_bUpdateObjectCache = FALSE;
    CHECK(callback->QueryInsertObject(nullptr, storage, 0) == S_OK && doc.m_bUpdateObjectCache);
    doc.m_bUpdateObjectCache = FALSE;
    CHECK(callback->DeleteObject(nullptr) == S_OK && doc.m_bUpdateObjectCache);
    if (storage) storage->Release();
    DWORD effect = DROPEFFECT_MOVE | DROPEFFECT_COPY;
    CHECK(callback->GetDragDropEffect(FALSE, MK_CONTROL, &effect) == S_OK && effect == DROPEFFECT_COPY);
    CLIPFORMAT format = 0;
    CHECK(callback->QueryAcceptData(nullptr, &format, 0, FALSE, nullptr) == S_FALSE);
    CHECK(format == CF_UNICODETEXT);
    HMENU menu = nullptr;
    CHECK(callback->GetContextMenu(0, nullptr, nullptr, &menu) == S_OK);
    CHECK(reinterpret_cast<UINT_PTR>(menu) == 0x1234);
    WNDCLASSW cls{};
    cls.hInstance = ::GetModuleHandleW(nullptr);
    cls.lpfnWndProc = printProc;
    cls.lpszClassName = L"OpenMFCRichEditPrinting";
    CHECK(::RegisterClassW(&cls));
    HWND print = ::CreateWindowW(cls.lpszClassName, L"", WS_POPUP, 0, 0, 10, 10,
                                  nullptr, nullptr, cls.hInstance, nullptr);
    CDC dc;
    CHECK(print && dc.CreateCompatibleDC(nullptr));
    if (print && dc.m_hDC) view.testPrint(print, dc);
    ::DestroyWindow(print);
    ::UnregisterClassW(cls.lpszClassName, cls.hInstance);
    view.Document(nullptr);
}

void checkWindow() {
    HWND owner = ::CreateWindowW(L"STATIC", L"", WS_POPUP, 0, 0, 500, 300, nullptr, nullptr,
                                 ::GetModuleHandleW(nullptr), nullptr);
    CWnd frame;
    CHECK(owner && frame.Attach(owner));
    ViewProbe view;
    CHECK(view.CreateChild(&frame));
    if (view.m_hWnd) {
        CHECK(view.m_lpRichEditOle);
        ::SetWindowTextW(view.m_hWnd, L"first second");
        CHECK(view.OnCmdMsg(ID_EDIT_SELECT_ALL, CN_COMMAND, nullptr, nullptr));
        CHECK(view.GetRichEditCtrl().GetSelText() == L"first second");
        view.GetRichEditCtrl().SetSel(0, 0);
        CHECK(view.OnCmdMsg(ID_EDIT_REPLACE, CN_COMMAND, nullptr, nullptr));
        HWND dialog = nullptr;
        ::EnumThreadWindows(::GetCurrentThreadId(), [](HWND window, LPARAM data) -> BOOL {
            WCHAR name[32]{};
            ::GetClassNameW(window, name, _countof(name));
            if (wcscmp(name, L"#32770") == 0) {
                *reinterpret_cast<HWND*>(data) = window;
                return FALSE;
            }
            return TRUE;
        }, reinterpret_cast<LPARAM>(&dialog));
        CHECK(dialog);
        if (!dialog) {
            view.DestroyWindow();
            frame.Detach();
            ::DestroyWindow(owner);
            return;
        }
        view.m_bFirstSearch = TRUE;
        FINDREPLACEW find{};
        WCHAR term[] = L"first", replaced[] = L"next";
        find.lStructSize = sizeof(find);
        find.Flags = FR_FINDNEXT | FR_DOWN;
        find.lpstrFindWhat = term;
        find.lpstrReplaceWith = replaced;
        UINT msg = ::RegisterWindowMessageW(FINDMSGSTRINGW);
        ::SendMessageW(view.m_hWnd, msg, 0, reinterpret_cast<LPARAM>(&find));
        CHECK(view.GetRichEditCtrl().GetSelText() == L"first");
        find.Flags = FR_REPLACE | FR_DOWN;
        ::SendMessageW(view.m_hWnd, msg, 0, reinterpret_cast<LPARAM>(&find));
        WCHAR text[32]{};
        ::GetWindowTextW(view.m_hWnd, text, _countof(text));
        CHECK(!wcscmp(text, L"next second"));
        CHECK(view.missing == 1);
        if (dialog) ::SendMessageW(dialog, WM_CLOSE, 0, 0);
        CHECK(view.DestroyWindow() && !view.m_hWnd);
    }
    frame.Detach();
    ::DestroyWindow(owner);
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
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    if (FAILED(OleInitialize(nullptr))) return 2;
    CHECK(AfxInitRichEdit5());
    HWND window = ::CreateWindowExW(0, MSFTEDIT_CLASS, L"", WS_POPUP | ES_MULTILINE, 0, 0, 400, 200,
                                    nullptr, nullptr, ::GetModuleHandleW(nullptr), nullptr);
    CHECK(window);
    if (window) {
        checkFormatting(window);
        checkItem(window);
        checkView(window);
        DestroyWindow(window);
    }
    checkWindow();
    OleUninitialize();
    std::printf("Rich edit tests %s\n", failures ? "failed" : "passed");
    return failures ? 1 : 0;
}
