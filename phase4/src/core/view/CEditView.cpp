// Unicode edit views use the EDIT control itself as their text store.
#define OPENMFC_APPCORE_IMPL
#include "detail/DocviewSupport.h"
#include "detail/AuxDataSupport.h"
#include "detail/ViewMessageMap.h"
#include <commdlg.h>
#include <cwctype>
#include <limits>
#include <memory>
#include <mutex>

extern "C" int MS_ABI impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(CView*, CREATESTRUCTW*);
extern "C" void MS_ABI impl__OnDestroy_CView__IEAAXXZ(CView*);
extern "C" void MS_ABI impl__OnFilePrint_CView__IEAAXXZ(CView*);
extern "C" BOOL MS_ABI impl__DoPreparePrinting_CView__QEAAHPEAUCPrintInfo___Z(CView*, CPrintInfo*);
extern "C" int MS_ABI impl__AfxCustomLogFont__YAHIPEAUtagLOGFONTW___Z(UINT, LOGFONTW*);

// Symbol: ?dwStyleDefault@CEditView@@2KB
extern "C" DWORD impl__dwStyleDefault_CEditView__2KB =
    WS_CHILD | WS_VISIBLE | WS_BORDER | WS_HSCROLL | WS_VSCROLL |
    ES_MULTILINE | ES_AUTOHSCROLL | ES_AUTOVSCROLL | ES_NOHIDESEL;
// Symbol: ?nMaxSize@CEditView@@2IB
extern "C" UINT impl__nMaxSize_CEditView__2IB = 0xfffff;

namespace {
struct SharedFont {
    std::mutex lock;
    HFONT font = nullptr;
    ~SharedFont() { if (font) ::DeleteObject(font); }

    HFONT Get() {
        std::lock_guard<std::mutex> guard(lock);
        if (!font) {
            LOGFONTW stock{}, spec{};
            ::GetObjectW(::GetStockObject(SYSTEM_FONT), sizeof(stock), &stock);
            spec.lfHeight = stock.lfHeight;
            spec.lfWeight = stock.lfWeight;
            spec.lfCharSet = DEFAULT_CHARSET;
            wcscpy_s(spec.lfFaceName, L"Lucida Sans Unicode");
            impl__AfxCustomLogFont__YAHIPEAUtagLOGFONTW___Z(0xf232, &spec);
            font = ::CreateFontIndirectW(&spec);
        }
        return font;
    }
};
SharedFont& EditFont() {
    static SharedFont font;
    return font;
}

struct SearchState {
    CString find, replace;
    BOOL matchCase = FALSE, next = TRUE, findOnly = TRUE;
    CEditView* owner = nullptr;
    std::unique_ptr<CFindReplaceDialog> dialog;

    void Close() {
        HWND hwnd = dialog ? dialog->m_hWnd : nullptr;
        if (::IsWindow(hwnd)) ::SendMessageW(hwnd, WM_CLOSE, 0, 0);
        dialog.reset();
        owner = nullptr;
    }
};

SearchState& Search() {
    static SearchState state;
    return state;
}

struct Selection {
    DWORD start = 0, end = 0;
    explicit Selection(HWND wnd) {
        ::SendMessageW(wnd, EM_GETSEL, reinterpret_cast<WPARAM>(&start), reinterpret_cast<LPARAM>(&end));
    }
};

HLOCAL TextHandle(const CEditView* view) {
    return reinterpret_cast<HLOCAL>(::SendMessageW(view->m_hWnd, EM_GETHANDLE, 0, 0));
}

struct LockedText {
    HLOCAL handle;
    LPCWSTR chars;
    explicit LockedText(const CEditView* view)
        : handle(TextHandle(view)), chars(static_cast<LPCWSTR>(::LocalLock(handle))) {}
    ~LockedText() { if (chars) ::LocalUnlock(handle); }
    UINT Length() const { return chars ? static_cast<UINT>(wcslen(chars)) : 0; }
};

bool Match(LPCWSTR a, LPCWSTR b, int length, BOOL matchCase) {
    return ::CompareStringOrdinal(a, length, b, length, !matchCase) == CSTR_EQUAL;
}

BOOL SameSelection(CEditView* view, LPCWSTR word, BOOL matchCase) {
    if (!word) return FALSE;
    CString selected;
    view->GetSelectedText(selected);
    return wcslen(word) == size_t(selected.GetLength()) &&
           Match(selected.GetString(), word, selected.GetLength(), matchCase);
}

void SetSelection(HWND wnd, DWORD start, DWORD end) {
    ::SendMessageW(wnd, EM_SETSEL, start, end);
    ::SendMessageW(wnd, EM_SCROLLCARET, 0, 0);
}

BOOL InitializeReplace(CEditView* view) {
    auto& search = Search();
    if (SameSelection(view, search.find, search.matchCase)) return TRUE;
    if (view->FindText(search.find, search.next, search.matchCase)) return TRUE;
    view->OnTextNotFound(search.find);
    return FALSE;
}

void ReadBuffer(CEditView* view, CArchive& archive, UINT length) {
    if (length > UINT_MAX / sizeof(wchar_t) - 1) AfxThrowArchiveException(3, nullptr);
    HLOCAL buffer = ::LocalAlloc(LMEM_MOVEABLE, (size_t(length) + 1) * sizeof(wchar_t));
    if (!buffer) AfxThrowMemoryException();
    auto* out = static_cast<LPWSTR>(::LocalLock(buffer));
    if (!out) {
        ::LocalFree(buffer);
        AfxThrowMemoryException();
    }
    try {
        archive.EnsureRead(out, UINT(length * sizeof(wchar_t)));
        out[length] = 0;
    } catch (...) {
        ::LocalUnlock(buffer);
        ::LocalFree(buffer);
        throw;
    }
    ::LocalUnlock(buffer);
    HLOCAL old = TextHandle(view);
    ::SendMessageW(view->m_hWnd, EM_SETHANDLE, reinterpret_cast<WPARAM>(buffer), 0);
    if (old) ::LocalFree(old);
    ::InvalidateRect(view->m_hWnd, nullptr, TRUE);
}

void WriteBuffer(CEditView* view, CArchive& archive) {
    LockedText text(view);
    if (UINT length = text.Length()) archive.Write(text.chars, UINT(length * sizeof(wchar_t)));
}

void ApplyTabs(CEditView* view) {
    ::SendMessageW(view->m_hWnd, EM_SETTABSTOPS, 1, reinterpret_cast<LPARAM>(&view->m_nTabStops));
}

void ReleaseMirrorFont(CEditView* view) {
    if (!view->m_hMirrorFont) return;
    if (view->m_hPrinterFont == view->m_hMirrorFont) view->m_hPrinterFont = nullptr;
    ::DeleteObject(view->m_hMirrorFont);
    view->m_hMirrorFont = nullptr;
}

void OpenSearch(CEditView* view, BOOL findOnly) {
    if (!view->m_hWnd) return;
    auto& state = Search();
    if (state.dialog) {
        if (state.owner == view && state.findOnly == findOnly && ::IsWindow(state.dialog->m_hWnd)) {
            ::SetActiveWindow(state.dialog->m_hWnd);
            ::ShowWindow(state.dialog->m_hWnd, SW_SHOW);
            return;
        }
        state.Close();
    }
    CString selected;
    view->GetSelectedText(selected);
    if (!selected.IsEmpty() && !wcspbrk(selected.GetString(), L"\r\n")) state.find = selected;
    DWORD flags = FR_HIDEWHOLEWORD | (state.next ? FR_DOWN : 0) | (state.matchCase ? FR_MATCHCASE : 0);
    auto dialog = std::make_unique<CFindReplaceDialog>();
    if (!dialog->Create(findOnly, state.find, state.replace, flags, view)) return;
    state.owner = view;
    state.findOnly = findOnly;
    state.dialog = std::move(dialog);
}

void NotifySearch(CEditView* view, const FINDREPLACEW* action) {
    if (!action) return;
    if (action->Flags & FR_DIALOGTERM) {
        auto& state = Search();
        if (state.dialog) state.dialog->m_hWnd = nullptr;
        state.owner = nullptr;
        return;
    }
    BOOL next = (action->Flags & FR_DOWN) != 0;
    BOOL matchCase = (action->Flags & FR_MATCHCASE) != 0;
    LPCWSTR text = action->lpstrFindWhat, replacement = action->lpstrReplaceWith;
    if (action->Flags & FR_FINDNEXT) view->OnFindNext(text, next, matchCase);
    else if (action->Flags & FR_REPLACE) view->OnReplaceSel(text, next, matchCase, replacement);
    else if (action->Flags & FR_REPLACEALL) view->OnReplaceAll(text, replacement, matchCase);
}
}

// Symbol: ?AfxEditviewTerm@@YAXXZ
extern "C" void MS_ABI impl__AfxEditviewTerm__YAXXZ() {
    auto& shared = EditFont();
    std::lock_guard<std::mutex> guard(shared.lock);
    if (shared.font) ::DeleteObject(shared.font);
    shared.font = nullptr;
}

CEditView::CEditView() : CCtrlView(L"Edit", 0) {}
CEditView::~CEditView() {
    if (Search().owner == this) Search().Close();
    ReleaseMirrorFont(this);
    std::free(m_pShadowBuffer);
}

CEdit* CEditView::GetEditCtrl() const {
    return reinterpret_cast<CEdit*>(const_cast<CEditView*>(this));
}

BOOL CEditView::PreCreateWindow(CREATESTRUCTW& cs) {
    m_dwDefaultStyle = impl__dwStyleDefault_CEditView__2KB;
    return CCtrlView::PreCreateWindow(cs);
}

void CEditView::CalcWindowRect(RECT* bounds, UINT adjust) {
    if (!bounds) AfxThrowInvalidArgException();
    DWORD style = GetStyle();
    if (!adjust) {
        ::AdjustWindowRectEx(bounds, style | WS_BORDER, FALSE, GetExStyle() & ~WS_EX_CLIENTEDGE);
        return;
    }
    auto& metrics = openmfc::detail::GetAuxData();
    if (style & WS_VSCROLL) bounds->right += metrics.cxVScroll - 1;
    if (style & WS_HSCROLL) bounds->bottom += metrics.cyHScroll - 1;
}

void CEditView::Serialize(CArchive& archive) {
    if (archive.IsStoring()) {
        archive << LockedText(this).Length();
        WriteBuffer(this, archive);
    } else {
        UINT length = 0;
        archive >> length;
        if (length > UINT(::SendMessageW(m_hWnd, EM_GETLIMITTEXT, 0, 0)))
            AfxThrowArchiveException(2, nullptr);
        ReadBuffer(this, archive, length);
    }
}

void CEditView::DeleteContents() { ::SetWindowTextW(m_hWnd, L""); }

void CEditView::GetSelectedText(CString& out) const {
    Selection sel(m_hWnd);
    LockedText text(this);
    if (sel.start < sel.end && sel.end <= text.Length()) out.SetString(text.chars + sel.start, int(sel.end - sel.start));
    else out.Empty();
}

BOOL CEditView::FindText(LPCWSTR word, BOOL next, BOOL matchCase) {
    if (!word || !*word || !m_hWnd) return FALSE;
    Selection sel(m_hWnd);
    int count = int(wcslen(word));
    int start = int(sel.start);
    if (!next) --start;
    else if (sel.start != sel.end && SameSelection(this, word, matchCase)) ++start;
    int position = -1;
    {
        LockedText text(this);
        int last = int(text.Length()) - count;
        if (!next) start = (std::min)(start, last);
        for (int i = start; i >= 0 && i <= last; i += next ? 1 : -1) {
            if (Match(text.chars + i, word, count, matchCase)) {
                position = i;
                break;
            }
        }
    }
    if (position < 0) return FALSE;
    SetSelection(m_hWnd, position, position + count);
    return TRUE;
}

void CEditView::OnFindNext(LPCWSTR text, BOOL next, BOOL matchCase) {
    auto& state = Search();
    state.find = text;
    state.next = next;
    state.matchCase = matchCase;
    if (!FindText(state.find, next, matchCase)) OnTextNotFound(state.find);
}

void CEditView::OnReplaceSel(LPCWSTR text, BOOL next, BOOL matchCase, LPCWSTR replacement) {
    auto& state = Search();
    state.find = text;
    state.replace = replacement;
    state.next = next;
    state.matchCase = matchCase;
    if (!InitializeReplace(this)) return;
    ::SendMessageW(m_hWnd, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(state.replace.GetString()));
    FindText(state.find, next, matchCase);
}

void CEditView::OnReplaceAll(LPCWSTR text, LPCWSTR replacement, BOOL matchCase) {
    if (!text || !*text) return;
    auto& state = Search();
    state.find = text;
    state.replace = replacement;
    state.next = TRUE;
    state.matchCase = matchCase;
    ::SendMessageW(m_hWnd, WM_SETREDRAW, FALSE, 0);
    SetSelection(m_hWnd, 0, 0);
    if (InitializeReplace(this)) {
        do {
            DWORD start = Selection(m_hWnd).start;
            ::SendMessageW(m_hWnd, EM_REPLACESEL, TRUE, reinterpret_cast<LPARAM>(state.replace.GetString()));
            if (Selection(m_hWnd).start == start && SameSelection(this, state.find, matchCase)) break;
        } while (FindText(state.find, TRUE, matchCase));
    }
    ::SendMessageW(m_hWnd, WM_SETREDRAW, TRUE, 0);
    ::InvalidateRect(m_hWnd, nullptr, TRUE);
}

void CEditView::OnTextNotFound(LPCWSTR) { ::MessageBeep(0); }

BOOL CEditView::OnPreparePrinting(void* info) {
    return impl__DoPreparePrinting_CView__QEAAHPEAUCPrintInfo___Z(this, static_cast<CPrintInfo*>(info));
}

void CEditView::OnBeginPrinting(void* context, void*) {
    auto* dc = static_cast<CDC*>(context);
    if (!dc) AfxThrowInvalidArgException();
    m_aPageStart.Add(0);
    if (m_hPrinterFont) return;
    auto displayFont = reinterpret_cast<HFONT>(::SendMessageW(m_hWnd, WM_GETFONT, 0, 0));
    LOGFONTW spec{}, system{};
    if (!::GetObjectW(displayFont, sizeof(spec), &spec)) return;
    ::GetObjectW(::GetStockObject(SYSTEM_FONT), sizeof(system), &system);
    if (!_wcsicmp(spec.lfFaceName, system.lfFaceName)) return;
    HDC screen = ::GetDC(nullptr);
    if (!screen) return;
    auto scale = [dc, screen](int value, int unit) {
        return ::MulDiv(value, ::GetDeviceCaps(dc->m_hAttribDC, unit), ::GetDeviceCaps(screen, unit));
    };
    spec.lfHeight = scale(spec.lfHeight, LOGPIXELSY);
    spec.lfWidth = scale(spec.lfWidth, LOGPIXELSX);
    ::ReleaseDC(nullptr, screen);
    m_hPrinterFont = m_hMirrorFont = ::CreateFontIndirectW(&spec);
}

void CEditView::OnEndPrinting(void*, void*) {
    m_aPageStart.RemoveAll();
    ReleaseMirrorFont(this);
}

UINT CEditView::PrintInsideRect(CDC* dc, RECT& box, UINT start, UINT end) {
    if (!dc) AfxThrowInvalidArgException();
    LockedText text(this);
    UINT limit = (std::min)(text.Length(), end);
    if (start >= limit) return start;
    HDC output = dc->m_hDC, metrics = dc->m_hAttribDC;
    TEXTMETRICW tm{};
    if (!::GetTextMetricsW(metrics, &tm)) return start;
    int height = tm.tmHeight + tm.tmExternalLeading;
    int tab = ::MulDiv(tm.tmAveCharWidth, m_nTabStops, 4);
    int width = box.right - box.left;
    int y = box.top;
    bool wrap = !(GetStyle() & ES_AUTOHSCROLL);
    int saved = dc->SaveDC();
    int clip = ::IntersectClipRect(output, box.left, box.top, box.right, box.bottom);
    UINT index = start;
    while (index < limit && y + height <= box.bottom) {
        UINT line = index;
        while (line < limit && text.chars[line] != L'\r' && text.chars[line] != L'\n') ++line;
        UINT stop = line;
        if (wrap && stop > index) {
            UINT low = index, high = line;
            while (low < high) {
                UINT mid = low + (high - low + 1) / 2;
                int extent = LOWORD(::GetTabbedTextExtentW(metrics, text.chars + index, mid - index, 1, &tab));
                if (extent <= width) low = mid;
                else high = mid - 1;
            }
            stop = low;
            if (stop < line) {
                while (stop > index && !std::iswspace(text.chars[stop])) --stop;
                if (stop == index) stop = (std::max)(index + 1, low);
            }
        }
        if (clip != NULLREGION && stop > index) {
            ::TabbedTextOutW(output, box.left, y, text.chars + index, stop - index, 1, &tab, box.left);
        }
        y += height;
        index = stop;
        if (!wrap) index = line;
        while (index < line && std::iswspace(text.chars[index])) ++index;
        if (index == line) {
            while (index < limit && text.chars[index] == L'\r') ++index;
            if (index < limit && text.chars[index] == L'\n') ++index;
        }
    }
    dc->RestoreDC(saved);
    box.bottom = y;
    return index;
}

void CEditView::OnPrint(CDC* dc, void* context) {
    auto* info = static_cast<CPrintInfo*>(context);
    if (!dc || !info) AfxThrowInvalidArgException();
    if (!info->m_bContinuePrinting) return;
    UINT page = info->m_nCurPage;
    if (!page || page > UINT(m_aPageStart.GetSize())) AfxThrowInvalidArgException();
    auto* font = static_cast<CFont*>(CGdiObject::FromHandle(m_hPrinterFont));
    CFont* saved = font ? dc->SelectObject(font) : nullptr;
    ::SetBkMode(dc->m_hDC, TRANSPARENT);
    UINT length = LockedText(this).Length();
    UINT start = m_aPageStart[page - 1];
    RECT box{info->m_rectDraw.left, info->m_rectDraw.top, info->m_rectDraw.right, info->m_rectDraw.bottom};
    UINT end = PrintInsideRect(dc, box, start, length);
    info->m_rectDraw.bottom = box.bottom;
    if (saved) dc->SelectObject(saved);
    if (page == UINT(m_aPageStart.GetSize()) && end < length && end > start)
        m_aPageStart.Add(end);
}

namespace {
BOOL Paginate(CEditView* view, CDC* dc, CPrintInfo* info) {
    if (!dc || !info) AfxThrowInvalidArgException();
    UINT requested = info->m_nCurPage;
    CRect bounds = info->m_rectDraw;
    int saved = dc->SaveDC();
    ::IntersectClipRect(dc->m_hDC, 0, 0, 0, 0);
    UINT page = static_cast<UINT>(view->m_aPageStart.GetSize());
    while (page && page < requested) {
        info->m_nCurPage = page;
        view->OnPrepareDC(dc, info);
        info->m_rectDraw.SetRect(0, 0, ::GetDeviceCaps(dc->m_hAttribDC, HORZRES),
                  ::GetDeviceCaps(dc->m_hAttribDC, VERTRES));
        ::DPtoLP(dc->m_hAttribDC, reinterpret_cast<POINT*>(&info->m_rectDraw), 2);
        view->OnPrint(dc, info);
        if (page >= UINT(view->m_aPageStart.GetSize())) break;
        ++page;
    }
    dc->RestoreDC(saved);
    info->m_nCurPage = requested;
    info->m_rectDraw = bounds;
    return page == requested;
}
}

void CEditView::OnPrepareDC(CDC* dc, void* context) {
    auto* info = static_cast<CPrintInfo*>(context);
    if (info && info->m_nCurPage > UINT(m_aPageStart.GetSize()) && !Paginate(this, dc, info))
        info->m_bContinuePrinting = FALSE;
}

// Symbol: ??0CEditView@@QEAA@XZ
extern "C" CEditView* MS_ABI impl___0CEditView__QEAA_XZ(CEditView* self) {
    return new (self) CEditView();
}
// Symbol: ??1CEditView@@UEAA@XZ
extern "C" void MS_ABI impl___1CEditView__UEAA_XZ(CEditView* self) {
    self->CEditView::~CEditView();
}
// Symbol: ?CreateObject@CEditView@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CEditView__SAPEAVCObject__XZ() {
    return new CEditView();
}
// Symbol: ?GetRuntimeClass@CEditView@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CEditView__UEBAPEAUCRuntimeClass__XZ(const CEditView*) {
    return CEditView::GetThisClass();
}
// Symbol: ?GetThisClass@CEditView@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CEditView__SAPEAUCRuntimeClass__XZ() {
    return CEditView::GetThisClass();
}
// Symbol: ?GetMessageMap@CEditView@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CEditView__MEBAPEBUAFX_MSGMAP__XZ(const CEditView*) {
    return CEditView::GetThisMessageMap();
}
// Symbol: ?GetThisMessageMap@CEditView@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CEditView__KAPEBUAFX_MSGMAP__XZ() {
    return CEditView::GetThisMessageMap();
}
// Symbol: ?GetBufferLength@CEditView@@QEBAIXZ
extern "C" unsigned int MS_ABI impl__GetBufferLength_CEditView__QEBAIXZ(const CEditView* self) {
    return LockedText(self).Length();
}
// Symbol: ?GetSelectedText@CEditView@@QEBAXAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__GetSelectedText_CEditView__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CEditView* self, CString* selected) {
    self->GetSelectedText(*selected);
}
// Symbol: ?FindTextW@CEditView@@QEAAHPEB_WHH@Z
extern "C" int MS_ABI impl__FindTextW_CEditView__QEAAHPEB_WHH_Z(
    CEditView* self, LPCWSTR text, BOOL next, BOOL matchCase) {
    return self->FindText(text, next, matchCase);
}
// Symbol: ?PrintInsideRect@CEditView@@QEAAIPEAVCDC@@AEAUtagRECT@@II@Z
extern "C" UINT MS_ABI impl__PrintInsideRect_CEditView__QEAAIPEAVCDC__AEAUtagRECT__II_Z(
    CEditView* self, CDC* dc, RECT* bounds, UINT start, UINT end) {
    return self->PrintInsideRect(dc, *bounds, start, end);
}
// Symbol: ?LockBuffer@CEditView@@QEBAPEB_WXZ
extern "C" const wchar_t* MS_ABI impl__LockBuffer_CEditView__QEBAPEB_WXZ(const CEditView* self) {
    return static_cast<LPCWSTR>(::LocalLock(TextHandle(self)));
}
// Symbol: ?UnlockBuffer@CEditView@@QEBAXXZ
extern "C" void MS_ABI impl__UnlockBuffer_CEditView__QEBAXXZ(const CEditView* self) {
    ::LocalUnlock(TextHandle(self));
}
// Symbol: ?DeleteContents@CEditView@@UEAAXXZ
extern "C" void MS_ABI impl__DeleteContents_CEditView__UEAAXXZ(CEditView* self) {
    self->CEditView::DeleteContents();
}
// Symbol: ?ReadFromArchive@CEditView@@QEAAXAEAVCArchive@@I@Z
extern "C" void MS_ABI impl__ReadFromArchive_CEditView__QEAAXAEAVCArchive__I_Z(
    CEditView* self, CArchive* ar, UINT length) {
    ReadBuffer(self, *ar, length);
}
// Symbol: ?WriteToArchive@CEditView@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__WriteToArchive_CEditView__QEAAXAEAVCArchive___Z(CEditView* self, CArchive* ar) {
    WriteBuffer(self, *ar);
}
// Symbol: ?SerializeRaw@CEditView@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__SerializeRaw_CEditView__QEAAXAEAVCArchive___Z(CEditView* self, CArchive* ar) {
    if (ar->IsStoring()) {
        WriteBuffer(self, *ar);
        return;
    }
    auto length = ar->GetFile()->GetLength() / sizeof(wchar_t);
    if (length > UINT(::SendMessageW(self->m_hWnd, EM_GETLIMITTEXT, 0, 0)))
        AfxThrowArchiveException(2, nullptr);
    ReadBuffer(self, *ar, UINT(length));
}
// Symbol: ?SameAsSelected@CEditView@@IEAAHPEB_WH@Z
extern "C" int MS_ABI impl__SameAsSelected_CEditView__IEAAHPEB_WH_Z(
    CEditView* self, LPCWSTR word, BOOL matchCase) {
    return SameSelection(self, word, matchCase);
}
// Symbol: ?OnReplaceSel@CEditView@@MEAAXPEB_WHH0@Z
extern "C" void MS_ABI impl__OnReplaceSel_CEditView__MEAAXPEB_WHH0_Z(
    CEditView* self, LPCWSTR word, BOOL next, BOOL matchCase, LPCWSTR replace) {
    self->CEditView::OnReplaceSel(word, next, matchCase, replace);
}
// Symbol: ?OnReplaceAll@CEditView@@MEAAXPEB_W0H@Z
extern "C" void MS_ABI impl__OnReplaceAll_CEditView__MEAAXPEB_W0H_Z(
    CEditView* self, LPCWSTR word, LPCWSTR replace, BOOL matchCase) {
    self->CEditView::OnReplaceAll(word, replace, matchCase);
}
// Symbol: ?OnEditClear@CEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditClear_CEditView__IEAAXXZ(CEditView* self) {
    ::SendMessageW(self->m_hWnd, WM_CLEAR, 0, 0);
}
// Symbol: ?OnEditCopy@CEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditCopy_CEditView__IEAAXXZ(CEditView* self) {
    ::SendMessageW(self->m_hWnd, WM_COPY, 0, 0);
}
// Symbol: ?OnEditCut@CEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditCut_CEditView__IEAAXXZ(CEditView* self) {
    ::SendMessageW(self->m_hWnd, WM_CUT, 0, 0);
}
// Symbol: ?OnEditPaste@CEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditPaste_CEditView__IEAAXXZ(CEditView* self) {
    ::SendMessageW(self->m_hWnd, WM_PASTE, 0, 0);
}
// Symbol: ?OnEditUndo@CEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditUndo_CEditView__IEAAXXZ(CEditView* self) {
    ::SendMessageW(self->m_hWnd, EM_UNDO, 0, 0);
}
// Symbol: ?OnEditSelectAll@CEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditSelectAll_CEditView__IEAAXXZ(CEditView* self) {
    ::SendMessageW(self->m_hWnd, EM_SETSEL, 0, -1);
}
// Symbol: ?OnEditChange@CEditView@@IEAAHXZ
extern "C" int MS_ABI impl__OnEditChange_CEditView__IEAAHXZ(CEditView* self) {
    if (self->m_pDocument) self->m_pDocument->SetModifiedFlag(TRUE);
    return FALSE;
}
// Symbol: ?OnEditFind@CEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditFind_CEditView__IEAAXXZ(CEditView* self) {
    OpenSearch(self, TRUE);
}
// Symbol: ?OnEditReplace@CEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditReplace_CEditView__IEAAXXZ(CEditView* self) {
    OpenSearch(self, FALSE);
}
// Symbol: ?OnEditRepeat@CEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnEditRepeat_CEditView__IEAAXXZ(CEditView* self) {
    auto& state = Search();
    if (!self->FindText(state.find, state.next, state.matchCase)) self->OnTextNotFound(state.find);
}
// Symbol: ?OnEditFindReplace@CEditView@@IEAAXH@Z
extern "C" void MS_ABI impl__OnEditFindReplace_CEditView__IEAAXH_Z(CEditView* self, BOOL findOnly) {
    OpenSearch(self, findOnly);
}
// Symbol: ?OnFindReplaceCmd@CEditView@@IEAA_J_K_J@Z
extern "C" intptr_t MS_ABI impl__OnFindReplaceCmd_CEditView__IEAA_J_K_J_Z(
    CEditView* self, WPARAM, LPARAM action) {
    NotifySearch(self, reinterpret_cast<const FINDREPLACEW*>(action));
    return 0;
}
// Symbol: ?InitializeReplace@CEditView@@IEAAHXZ
extern "C" int MS_ABI impl__InitializeReplace_CEditView__IEAAHXZ(CEditView* self) {
    return InitializeReplace(self);
}
// Symbol: ?OnFindNext@CEditView@@MEAAXPEB_WHH@Z
extern "C" void MS_ABI impl__OnFindNext_CEditView__MEAAXPEB_WHH_Z(
    CEditView* self, LPCWSTR word, BOOL next, BOOL matchCase) {
    self->CEditView::OnFindNext(word, next, matchCase);
}
// Symbol: ?OnTextNotFound@CEditView@@MEAAXPEB_W@Z
extern "C" void MS_ABI impl__OnTextNotFound_CEditView__MEAAXPEB_W_Z(CEditView* self, LPCWSTR word) {
    self->CEditView::OnTextNotFound(word);
}
// Symbol: ?OnPreparePrinting@CEditView@@MEAAHPEAUCPrintInfo@@@Z
extern "C" int MS_ABI impl__OnPreparePrinting_CEditView__MEAAHPEAUCPrintInfo___Z(
    CEditView* self, CPrintInfo* info) {
    return self->CEditView::OnPreparePrinting(info);
}
// Symbol: ?OnBeginPrinting@CEditView@@MEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnBeginPrinting_CEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(
    CEditView* self, CDC* dc, CPrintInfo* info) {
    self->CEditView::OnBeginPrinting(dc, info);
}
// Symbol: ?OnEndPrinting@CEditView@@MEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnEndPrinting_CEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(
    CEditView* self, CDC* dc, CPrintInfo* info) {
    self->CEditView::OnEndPrinting(dc, info);
}
// Symbol: ?OnPrepareDC@CEditView@@UEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnPrepareDC_CEditView__UEAAXPEAVCDC__PEAUCPrintInfo___Z(
    CEditView* self, CDC* dc, CPrintInfo* info) {
    self->CEditView::OnPrepareDC(dc, info);
}
// Symbol: ?OnPrint@CEditView@@MEAAXPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" void MS_ABI impl__OnPrint_CEditView__MEAAXPEAVCDC__PEAUCPrintInfo___Z(
    CEditView* self, CDC* dc, CPrintInfo* info) {
    self->CEditView::OnPrint(dc, info);
}
// Symbol: ?PaginateTo@CEditView@@IEAAHPEAVCDC@@PEAUCPrintInfo@@@Z
extern "C" int MS_ABI impl__PaginateTo_CEditView__IEAAHPEAVCDC__PEAUCPrintInfo___Z(
    CEditView* self, CDC* dc, CPrintInfo* info) {
    return Paginate(self, dc, info);
}
// Symbol: ?SetPrinterFont@CEditView@@QEAAXPEAVCFont@@@Z
extern "C" void MS_ABI impl__SetPrinterFont_CEditView__QEAAXPEAVCFont___Z(CEditView* self, CFont* font) {
    self->m_hPrinterFont = font ? static_cast<HFONT>(font->GetSafeHandle()) : nullptr;
}
// Symbol: ?GetPrinterFont@CEditView@@QEBAPEAVCFont@@XZ
extern "C" CFont* MS_ABI impl__GetPrinterFont_CEditView__QEBAPEAVCFont__XZ(const CEditView* self) {
    return static_cast<CFont*>(CGdiObject::FromHandle(self->m_hPrinterFont));
}
// Symbol: ?SetTabStops@CEditView@@QEAAXH@Z
extern "C" void MS_ABI impl__SetTabStops_CEditView__QEAAXH_Z(CEditView* self, int stops) {
    self->m_nTabStops = stops;
    ApplyTabs(self);
    ::InvalidateRect(self->m_hWnd, nullptr, TRUE);
}
// Symbol: ?OnCreate@CEditView@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CEditView__IEAAHPEAUtagCREATESTRUCTW___Z(
    CEditView* self, CREATESTRUCTW* cs) {
    if (impl__OnCreate_CView__IEAAHPEAUtagCREATESTRUCTW___Z(self, cs)) return -1;
    if (auto font = EditFont().Get()) ::SendMessageW(self->m_hWnd, WM_SETFONT, WPARAM(font), FALSE);
    ::SendMessageW(self->m_hWnd, EM_SETLIMITTEXT, impl__nMaxSize_CEditView__2IB, 0);
    ApplyTabs(self);
    return 0;
}
// Symbol: ?OnDestroy@CEditView@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CEditView__IEAAXXZ(CEditView* self) {
    if (Search().owner == self) Search().Close();
    impl__OnDestroy_CView__IEAAXXZ(self);
}
// Symbol: ?CalcWindowRect@CEditView@@MEAAXPEAUtagRECT@@I@Z
extern "C" void MS_ABI impl__CalcWindowRect_CEditView__MEAAXPEAUtagRECT__I_Z(
    CEditView* self, RECT* bounds, UINT adjust) {
    self->CEditView::CalcWindowRect(bounds, adjust);
}
// Symbol: ?PreCreateWindow@CEditView@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CEditView__MEAAHAEAUtagCREATESTRUCTW___Z(
    CEditView* self, CREATESTRUCTW* cs) {
    return cs && self->CEditView::PreCreateWindow(*cs);
}
// Symbol: ?OnSetFont@CEditView@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CEditView__IEAAXPEAVCFont__H_Z(CEditView* self, CFont*, BOOL) {
    self->Default();
    ApplyTabs(self);
}
// Symbol: ?OnUpdateEditUndo@CEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateEditUndo_CEditView__IEAAXPEAVCCmdUI___Z(CEditView* self, CCmdUI* ui) {
    if (ui) ui->Enable(::SendMessageW(self->m_hWnd, EM_CANUNDO, 0, 0) != 0);
}
// Symbol: ?OnUpdateNeedClip@CEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNeedClip_CEditView__IEAAXPEAVCCmdUI___Z(CEditView*, CCmdUI* ui) {
    if (ui) ui->Enable(::IsClipboardFormatAvailable(CF_TEXT));
}
// Symbol: ?OnUpdateNeedFind@CEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNeedFind_CEditView__IEAAXPEAVCCmdUI___Z(CEditView* self, CCmdUI* ui) {
    if (ui) ui->Enable(!Search().find.IsEmpty() && ::GetWindowTextLengthW(self->m_hWnd));
}
// Symbol: ?OnUpdateNeedText@CEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNeedText_CEditView__IEAAXPEAVCCmdUI___Z(CEditView* self, CCmdUI* ui) {
    if (ui) ui->Enable(::GetWindowTextLengthW(self->m_hWnd) != 0);
}
// Symbol: ?OnUpdateNeedSel@CEditView@@IEAAXPEAVCCmdUI@@@Z
extern "C" void MS_ABI impl__OnUpdateNeedSel_CEditView__IEAAXPEAVCCmdUI___Z(CEditView* self, CCmdUI* ui) {
    Selection sel(self->m_hWnd);
    if (ui) ui->Enable(sel.start != sel.end);
}

const AFX_MSGMAP* CEditView::GetMessageMap() const { return GetThisMessageMap(); }
const AFX_MSGMAP* CEditView::GetThisMessageMap() {
    static const UINT findMessage = ::RegisterWindowMessageW(FINDMSGSTRINGW);
    static const AFX_MSGMAP_ENTRY entries[] = {
        {WM_COMMAND, UINT_MAX, 0xe123, 0xe123, AfxSigCmdUI,
            ViewHandler(&impl__OnUpdateNeedSel_CEditView__IEAAXPEAVCCmdUI___Z)},
        {WM_COMMAND, UINT_MAX, 0xe125, 0xe125, AfxSigCmdUI,
            ViewHandler(&impl__OnUpdateNeedClip_CEditView__IEAAXPEAVCCmdUI___Z)},
        {WM_COMMAND, UINT_MAX, 0xe12a, 0xe12a, AfxSigCmdUI,
            ViewHandler(&impl__OnUpdateNeedText_CEditView__IEAAXPEAVCCmdUI___Z)},
        {WM_COMMAND, UINT_MAX, 0xe12b, 0xe12b, AfxSigCmdUI,
            ViewHandler(&impl__OnUpdateEditUndo_CEditView__IEAAXPEAVCCmdUI___Z)},
        {WM_COMMAND, UINT_MAX, 0xe124, 0xe124, AfxSigCmdUI,
            ViewHandler(&impl__OnUpdateNeedText_CEditView__IEAAXPEAVCCmdUI___Z)},
        {WM_COMMAND, UINT_MAX, 0xe129, 0xe129, AfxSigCmdUI,
            ViewHandler(&impl__OnUpdateNeedText_CEditView__IEAAXPEAVCCmdUI___Z)},
        {WM_COMMAND, UINT_MAX, 0xe128, 0xe128, AfxSigCmdUI,
            ViewHandler(&impl__OnUpdateNeedFind_CEditView__IEAAXPEAVCCmdUI___Z)},
        {WM_COMMAND, UINT_MAX, 0xe122, 0xe122, AfxSigCmdUI,
            ViewHandler(&impl__OnUpdateNeedSel_CEditView__IEAAXPEAVCCmdUI___Z)},
        {WM_COMMAND, UINT_MAX, 0xe120, 0xe120, AfxSigCmdUI,
            ViewHandler(&impl__OnUpdateNeedSel_CEditView__IEAAXPEAVCCmdUI___Z)},
        {0xbd11, EN_CHANGE, 0, 0, AfxSigCmd_b,
            ViewHandler(&impl__OnEditChange_CEditView__IEAAHXZ)},
        {WM_CREATE, 0, 0, 0, AfxSig_is,
            ViewHandler(&impl__OnCreate_CEditView__IEAAHPEAUtagCREATESTRUCTW___Z)},
        {WM_SETFONT, 0, 0, 0, AfxSig_v_F_b,
            ViewHandler(&impl__OnSetFont_CEditView__IEAAXPEAVCFont__H_Z)},
        {WM_COMMAND, 0, 0xe123, 0xe123, AfxSigCmd_v,
            ViewHandler(&impl__OnEditCut_CEditView__IEAAXXZ)},
        {WM_COMMAND, 0, 0xe122, 0xe122, AfxSigCmd_v,
            ViewHandler(&impl__OnEditCopy_CEditView__IEAAXXZ)},
        {WM_COMMAND, 0, 0xe125, 0xe125, AfxSigCmd_v,
            ViewHandler(&impl__OnEditPaste_CEditView__IEAAXXZ)},
        {WM_COMMAND, 0, 0xe120, 0xe120, AfxSigCmd_v,
            ViewHandler(&impl__OnEditClear_CEditView__IEAAXXZ)},
        {WM_COMMAND, 0, 0xe12b, 0xe12b, AfxSigCmd_v,
            ViewHandler(&impl__OnEditUndo_CEditView__IEAAXXZ)},
        {WM_COMMAND, 0, 0xe12a, 0xe12a, AfxSigCmd_v,
            ViewHandler(&impl__OnEditSelectAll_CEditView__IEAAXXZ)},
        {WM_COMMAND, 0, 0xe124, 0xe124, AfxSigCmd_v,
            ViewHandler(&impl__OnEditFind_CEditView__IEAAXXZ)},
        {WM_COMMAND, 0, 0xe129, 0xe129, AfxSigCmd_v,
            ViewHandler(&impl__OnEditReplace_CEditView__IEAAXXZ)},
        {WM_COMMAND, 0, 0xe128, 0xe128, AfxSigCmd_v,
            ViewHandler(&impl__OnEditRepeat_CEditView__IEAAXXZ)},
        {WM_DESTROY, 0, 0, 0, AfxSig_vv,
            ViewHandler(&impl__OnDestroy_CEditView__IEAAXXZ)},
        {0xc000, 0, 0, 0, reinterpret_cast<UINT_PTR>(&findMessage),
            ViewHandler(&impl__OnFindReplaceCmd_CEditView__IEAA_J_K_J_Z)},
        {WM_COMMAND, 0, 0xe107, 0xe107, AfxSigCmd_v,
            ViewHandler(&impl__OnFilePrint_CView__IEAAXXZ)},
        {WM_COMMAND, 0, 0xe108, 0xe108, AfxSigCmd_v,
            ViewHandler(&impl__OnFilePrint_CView__IEAAXXZ)},
        {}
    };
    static const AFX_MSGMAP map{&CCtrlView::GetThisMessageMap, entries};
    return &map;
}
