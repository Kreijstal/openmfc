#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <afxodlgs.h>
#include <cstdio>

namespace {
CWinApp app;
int failures;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

void checkInsertSelection() {
    COleInsertDialog dialog;
    auto& io = dialog.m_io;
    CHECK(io.cbStruct == sizeof(io));
    CHECK(io.dwFlags == IOF_SELECTCREATENEW);
    CHECK(io.cchFile == MAX_PATH && io.lpszFile && !*io.lpszFile);
    CHECK(dialog.GetSelectionType() == COleInsertDialog::createNewItem);
    io.dwFlags = IOF_SELECTCREATEFROMFILE;
    CHECK(dialog.GetSelectionType() == COleInsertDialog::insertFromFile);
    if (io.lpszFile) {
        wcscpy_s(io.lpszFile, io.cchFile, L"C:\\example.rtf");
        CHECK(dialog.GetPathName() == L"C:\\example.rtf");
    }
    io.dwFlags |= IOF_CHECKLINK;
    CHECK(dialog.GetSelectionType() == COleInsertDialog::linkToFile);
    io.dwFlags = IOF_CHECKLINK;
    CHECK(dialog.GetSelectionType() == COleInsertDialog::createNewItem);
}

void checkPasteSelection() {
    COlePasteSpecialDialog dialog;
    auto& ps = dialog.m_ps;
    CHECK(ps.cbStruct == sizeof(ps));
    CHECK(ps.dwFlags == (PSF_SELECTPASTE | PSF_STAYONCLIPBOARDCHANGE));
    CHECK(ps.cPasteEntries == 0 && !ps.arrPasteEntries && ps.arrLinkTypes && !ps.cLinkTypes);
    dialog.AddStandardFormats();
    CHECK(ps.cPasteEntries == 5 && ps.cLinkTypes == 1);
    const UINT object = ::RegisterClipboardFormatW(L"Embedded Object");
    const UINT link = ::RegisterClipboardFormatW(L"Link Source");
    CHECK(ps.arrLinkTypes && ps.arrLinkTypes[0] == link);
    const UINT formats[] = {object, link, CF_METAFILEPICT, CF_DIB, CF_BITMAP};
    const DWORD media[] = {TYMED_ISTORAGE, TYMED_ISTREAM, TYMED_MFPICT, TYMED_HGLOBAL, TYMED_GDI};
    for (int i = 0; i < ps.cPasteEntries && i < 5; ++i) {
        auto& entry = ps.arrPasteEntries[i];
        CHECK(entry.fmtetc.cfFormat == formats[i] && entry.fmtetc.tymed == media[i]);
        CHECK(entry.fmtetc.dwAspect == DVASPECT_CONTENT);
        CHECK(entry.lpstrFormatName && *entry.lpstrFormatName);
        ps.nSelectedIndex = i;
        CHECK(dialog.GetSelectionType() == (i < 2 ? COlePasteSpecialDialog::pasteNormal
                                                  : COlePasteSpecialDialog::pasteStatic));
    }
    ps.dwFlags |= PSF_SELECTPASTELINK;
    CHECK(dialog.GetSelectionType() == COlePasteSpecialDialog::pasteLink);
    ps.dwFlags &= ~PSF_SELECTPASTELINK;
    CHECK(dialog.AddLinkEntry(link) == OLEUIPASTE_LINKTYPE1 && ps.cLinkTypes == 1);
    for (UINT i = 1; i < 8; ++i)
        CHECK(static_cast<UINT>(dialog.AddLinkEntry(200 + i)) == (1u << i));
    CHECK(dialog.AddLinkEntry(250) == OLEUIPASTE_PASTEONLY && ps.cLinkTypes == 8);
    CHECK(dialog.AddLinkEntry(207) == OLEUIPASTE_LINKTYPE8);
    FORMATETC plain{CF_UNICODETEXT, nullptr, DVASPECT_CONTENT, -1, TYMED_HGLOBAL};
    WCHAR name[] = L"Text", result[] = L"Unicode text";
    dialog.AddFormat(plain, name, result, OLEUIPASTE_PASTEONLY);
    ps.nSelectedIndex = ps.cPasteEntries - 1;
    CHECK(dialog.GetSelectionType() == COlePasteSpecialDialog::pasteOther);
}
}

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    if (FAILED(OleInitialize(nullptr))) return 2;
    checkInsertSelection();
    checkPasteSelection();
    OleUninitialize();
    std::printf("OLE dialog tests %s\n", failures ? "failed" : "passed");
    return failures ? 1 : 0;
}
