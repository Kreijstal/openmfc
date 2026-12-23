// CHtmlEditDoc: a document whose text lives in the browser of its CHtmlEditView.
#include "detail/ManualSmallStubImplementationsSupport.h"
#include <mshtml.h>
#include <ocidl.h>
#include <vector>
#include "detail/ClassTables.h"
#include "detail/OleStorage.h"
#include "detail/VirtualCall.h"

using openmfc::detail::Virtual;
using openmfc::detail::storage::Owner;
using openmfc::detail::storage::Query;

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CHtmlEditView__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__GetDHtmlDocument_CHtmlEditView__QEBAHPEAPEAUIHTMLDocument2___Z(const void*, IHTMLDocument2**);
extern "C" const wchar_t* MS_ABI impl__GetStartDocument_CHtmlEditView__UEAAPEB_WXZ(void*);
extern "C" void MS_ABI impl__Navigate_CHtmlView__QEAAXPEB_WK00PEAXK_Z(
    CHtmlView*, const wchar_t*, unsigned long, const wchar_t*, const wchar_t*, void*, unsigned long);
extern "C" void* MS_ABI impl__GetView_CHtmlEditDoc__UEBAPEAVCHtmlEditView__XZ(const void* pThis);

namespace {
constexpr int kAfterNewDocument = 0;   // CDocument::DocumentEvent

CDocument* Document(void* object) { return static_cast<CDocument*>(object); }

CHtmlView* View(const void* document) {
    return static_cast<CHtmlView*>(Virtual<70>(impl__GetView_CHtmlEditDoc__UEBAPEAVCHtmlEditView__XZ)(document));
}

void Navigate(CHtmlView* view, const wchar_t* address) {
    impl__Navigate_CHtmlView__QEAAXPEB_WK00PEAXK_Z(view, address, 0, nullptr, nullptr, nullptr, 0);
}

// The page of the browser as something that can be initialized, saved and asked for changes.
Owner<IPersistStreamInit> Page(CHtmlView* view) {
    IHTMLDocument2* page = nullptr;
    if (!view || !impl__GetDHtmlDocument_CHtmlEditView__QEBAHPEAPEAUIHTMLDocument2___Z(view, &page)) return nullptr;
    return Query<IPersistStreamInit>(Owner<IHTMLDocument2>(page).get());
}

bool SavePage(IPersistStreamInit& page, std::vector<BYTE>& text) {
    IStream* memory = nullptr;
    if (FAILED(::CreateStreamOnHGlobal(nullptr, TRUE, &memory))) return false;
    Owner<IStream> stream(memory);
    if (FAILED(page.Save(memory, TRUE))) return false;
    STATSTG state{};
    if (FAILED(memory->Stat(&state, STATFLAG_NONAME)) || FAILED(memory->Seek({}, STREAM_SEEK_SET, nullptr))) return false;
    text.resize(static_cast<size_t>(state.cbSize.QuadPart));
    ULONG read = 0;
    return text.empty() ||
        (SUCCEEDED(memory->Read(text.data(), static_cast<ULONG>(text.size()), &read)) && read == text.size());
}
}

// Symbol: ??0CHtmlEditDoc@@QEAA@XZ
extern "C" void* MS_ABI impl___0CHtmlEditDoc__QEAA_XZ(void* pThis) {
    openmfc::detail::tables::InstallOnReturn table(pThis, openmfc::detail::tables::of::CHtmlEditDoc);
    return new (pThis) CDocument;
}

// Symbol: ??1CHtmlEditDoc@@UEAA@XZ
extern "C" void MS_ABI impl___1CHtmlEditDoc__UEAA_XZ(void* pThis) {
    Document(pThis)->CDocument::~CDocument();
}

// Symbol: ?DeleteContents@CHtmlEditDoc@@UEAAXXZ
extern "C" void MS_ABI impl__DeleteContents_CHtmlEditDoc__UEAAXXZ(void* pThis) {
    auto* view = View(pThis);
    if (!view) return;
    if (auto page = Page(view)) page->InitNew();
    if (const wchar_t* start = Virtual<151>(impl__GetStartDocument_CHtmlEditView__UEAAPEB_WXZ)(view))
        Navigate(view, start);
}

// Symbol: ?GetView@CHtmlEditDoc@@UEBAPEAVCHtmlEditView@@XZ
extern "C" void* MS_ABI impl__GetView_CHtmlEditDoc__UEBAPEAVCHtmlEditView__XZ(const void* pThis) {
    auto* document = static_cast<const CDocument*>(pThis);
    for (auto position = document->GetFirstViewPosition(); position;) {
        CView* view = document->GetNextView(position);
        if (view && view->IsKindOf(impl__GetThisClass_CHtmlEditView__SAPEAUCRuntimeClass__XZ())) return view;
    }
    return nullptr;
}

// Symbol: ?IsModified@CHtmlEditDoc@@UEAAHXZ
extern "C" int MS_ABI impl__IsModified_CHtmlEditDoc__UEAAHXZ(void* pThis) {
    // A page that cannot tell counts as changed.
    auto page = Page(View(pThis));
    return page && page->IsDirty() != S_FALSE;
}

// Symbol: ?OnNewDocument@CHtmlEditDoc@@UEAAHXZ
extern "C" int MS_ABI impl__OnNewDocument_CHtmlEditDoc__UEAAHXZ(void* pThis) {
    return Document(pThis)->CDocument::OnNewDocument();
}

// Symbol: ?OnOpenDocument@CHtmlEditDoc@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnOpenDocument_CHtmlEditDoc__UEAAHPEB_W_Z(void* pThis, const wchar_t* lpszPathName) {
    auto* view = View(pThis);
    if (view) {
        Navigate(view, lpszPathName);
        Document(pThis)->SetTitle(lpszPathName);
    }
    // Programs built for MFC get the event of a new document here, not of an opened one.
    Document(pThis)->OnDocumentEvent(kAfterNewDocument);
    return view != nullptr;
}

// Symbol: ?OnSaveDocument@CHtmlEditDoc@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OnSaveDocument_CHtmlEditDoc__UEAAHPEB_W_Z(void* pThis, const wchar_t* lpszPathName) {
    auto* view = View(pThis);
    if (!view) return FALSE;
    // Saving marks the page as unchanged, so the file has to be writable first.
    CFile file;
    if (!file.Open(lpszPathName, CFile::modeCreate | CFile::modeWrite | CFile::shareExclusive)) return FALSE;
    std::vector<BYTE> text;
    auto page = Page(view);
    if (!page || !SavePage(*page, text)) return FALSE;
    if (!text.empty()) file.Write(text.data(), static_cast<UINT>(text.size()));
    file.Close();
    Document(pThis)->SetModifiedFlag(FALSE);
    return TRUE;
}

// Symbol: ?OpenURL@CHtmlEditDoc@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__OpenURL_CHtmlEditDoc__UEAAHPEB_W_Z(void* pThis, const wchar_t* lpszURL) {
    auto* view = View(pThis);
    if (view) Navigate(view, lpszURL);
    return view != nullptr;
}
