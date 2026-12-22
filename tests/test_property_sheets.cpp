// Exercise the SDK's own inline page accessors as well as the exported methods.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxdlgs.h>
#include <afxole.h>
#include <afxocc.h>
#include <cstdio>

static CWinApp app;

#define CHECK(expression) do { if (!(expression)) { \
    std::fprintf(stderr, "Line %d failed: %s\n", __LINE__, #expression); return 1; \
} } while (0)

#pragma pack(push, 2)
struct PageTemplate {
    DLGTEMPLATE header{WS_CHILD | WS_VISIBLE | DS_CONTROL, 0, 0, 0, 0, 100, 80};
    WORD menu = 0, windowClass = 0;
    WCHAR title[8] = L"Options";
};
#pragma pack(pop)

struct Page : CPropertyPage {
    Page() = default;
    explicit Page(UINT id, DWORD size = sizeof(PROPSHEETPAGEW)) : CPropertyPage(id, 0, size) {}
    using CPropertyPage::InitDialogInfo;
    using CPropertyPage::MapWizardResult;
    using CPropertyPage::m_bFirstSetActive;

    void SetTemplate(const PageTemplate& source) {
        m_psp.dwFlags |= PSP_DLGINDIRECT;
        m_psp.pResource = &source.header;
    }

    CPropertySheet* parent = nullptr;
    int initialized = 0, activated = 0, applied = 0, canceled = 0;
    bool veto = false;
    CPropertySheet* GetParentSheet() override {
        return parent ? parent : CPropertyPage::GetParentSheet();
    }
    BOOL OnInitDialog() override {
        ++initialized;
        return CPropertyPage::OnInitDialog();
    }
    BOOL OnSetActive() override {
        ++activated;
        return CPropertyPage::OnSetActive();
    }
    BOOL OnKillActive() override {
        return !veto && CPropertyPage::OnKillActive();
    }
    void OnOK() override { ++applied; }
    void OnCancel() override { ++canceled; }
};

struct Sheet : CPropertySheet {
    using CPropertySheet::CPropertySheet;
    using CPropertySheet::BuildPropPageArray;
    int initialized = 0;
    BOOL OnInitDialog() override {
        ++initialized;
        return CPropertySheet::OnInitDialog();
    }
};

struct Manager : COccManager {
    int pre = 0, post = 0;
    const DLGTEMPLATE* PreCreateDialog(_AFX_OCC_DIALOG_INFO* info, const DLGTEMPLATE* source) override {
        ++pre;
        return COccManager::PreCreateDialog(info, source);
    }
    void PostCreateDialog(_AFX_OCC_DIALOG_INFO* info) override {
        ++post;
        COccManager::PostCreateDialog(info);
    }
};

static int CheckTemplates() {
    PageTemplate one, two;
    Page a(201, sizeof(PROPSHEETPAGEW) + 16), b;
    CHECK(a.m_psp.dwSize == sizeof(PROPSHEETPAGEW) + 16);
    CHECK(a.m_psp.pszTemplate == MAKEINTRESOURCE(201));
    CHECK(a.m_psp.hInstance == AfxGetInstanceHandle());
    CHECK(a.m_psp.lParam == reinterpret_cast<LPARAM>(&a));
    CHECK(a.m_psp.pfnCallback && a.m_psp.pfnDlgProc && (a.m_psp.dwFlags & PSP_USECALLBACK));
    CHECK(b.m_psp.dwSize == sizeof(PROPSHEETPAGEW) && b.m_bFirstSetActive);
    b.Construct(202, 0);
    CHECK(b.m_psp.pszTemplate == MAKEINTRESOURCE(202));
    auto* extension = reinterpret_cast<BYTE*>(&a.m_psp) + sizeof(PROPSHEETPAGEW);
    extension[15] = 0x5a;
    a.SetTemplate(one);
    b.SetTemplate(two);
    Sheet sheet(L"Settings", nullptr, 1);
    CHECK(sheet.m_psh.dwSize == sizeof(PROPSHEETHEADERW));
    CHECK(sheet.m_psh.nPages == 0 && sheet.GetActiveIndex() == 1);
    sheet.AddPage(&a);
    sheet.AddPage(&b);
    CHECK(sheet.GetPageCount() == 2 && sheet.GetActivePage() == &b);
    CHECK(sheet.SetActivePage(&a) && sheet.GetActiveIndex() == 0);
    sheet.SetTitle(L"Wizard", PSH_PROPTITLE);
    sheet.SetWizardMode();
    CHECK(!wcscmp(sheet.m_psh.pszCaption, L"Wizard"));
    CHECK((sheet.m_psh.dwFlags & PSH_WIZARD) && (sheet.m_psh.dwFlags & PSH_PROPTITLE));
    sheet.BuildPropPageArray();
    CHECK(sheet.m_psh.nPages == 2);
    const auto* first = sheet.m_psh.ppsp;
    CHECK(first && first->dwSize == a.m_psp.dwSize);
    const auto* data = reinterpret_cast<const BYTE*>(first);
    CHECK(data[first->dwSize - 1] == 0x5a);
    const auto* last = reinterpret_cast<const PROPSHEETPAGEW*>(data + first->dwSize);
    CHECK(last->lParam == reinterpret_cast<LPARAM>(&b));
    CHECK(first->pResource && last->pResource);
    CHECK(a.m_psp.pResource == &one.header && b.m_psp.pResource == &two.header);
    a.parent = &sheet;
    CHECK(a.MapWizardResult(0) == 0 && a.MapWizardResult(-1) == -1);
    CHECK(a.MapWizardResult(reinterpret_cast<LRESULT>(&two.header)) ==
          reinterpret_cast<LRESULT>(last->pResource));
    sheet.RemovePage(&a);
    CHECK(sheet.GetPageCount() == 1 && sheet.GetPage(0) == &b);
    sheet.RemovePage(0);
    CHECK(sheet.GetPageCount() == 0);

    Page pages[24];
    Sheet many(L"Pages");
    for (auto& page : pages) many.AddPage(&page);
    CHECK(many.GetPageCount() == 24 && many.GetPageIndex(&pages[23]) == 23);
    many.RemovePage(&pages[9]);
    CHECK(many.GetPageCount() == 23 && many.GetPage(9) == &pages[10]);
    return 0;
}

static int CheckWindows() {
    PageTemplate one, two, three;
    Page a(201), b(202), c(203);
    a.SetTemplate(one);
    b.SetTemplate(two);
    c.SetTemplate(three);
    Sheet sheet(L"Properties");
    sheet.AddPage(&a);
    sheet.AddPage(&b);
    CHECK(sheet.Create());
    CHECK(sheet.initialized == 1 && a.initialized == 1 && a.activated == 1);
    CHECK(CWnd::FromHandlePermanent(sheet.m_hWnd) == &sheet);
    CHECK(CWnd::FromHandlePermanent(a.m_hWnd) == &a);
    CHECK(a.GetParentSheet() == &sheet && !a.m_bFirstSetActive);
    CHECK(sheet.GetActivePage() == &a && sheet.GetActiveIndex() == 0);
    a.veto = true;
    sheet.SetActivePage(1);
    CHECK(sheet.GetActivePage() == &a);
    a.veto = false;
    CHECK(sheet.SetActivePage(&b) && sheet.GetActiveIndex() == 1);
    CHECK(b.initialized == 1 && b.activated == 1 && b.GetParentSheet() == &sheet);
    CHECK(!b.OnWizardFinishEx() && !b.applied);
    b.SetModified();
    CHECK(::SendMessageW(sheet.m_hWnd, PSM_APPLY, 0, 0));
    CHECK(a.applied == 1 && b.applied == 1);
    sheet.AddPage(&c);
    CHECK(sheet.GetPageCount() == 3 && sheet.SetActivePage(&c));
    CHECK(c.initialized == 1 && c.GetParentSheet() == &sheet);
    sheet.RemovePage(&b);
    CHECK(sheet.GetPageCount() == 2 && sheet.GetPage(1) == &c);
    CHECK(!b.m_hWnd);
    HWND oldSheet = sheet.m_hWnd, oldPage = a.m_hWnd;
    CHECK(sheet.DestroyWindow());
    CHECK(!sheet.m_hWnd && !a.m_hWnd && !c.m_hWnd);
    CHECK(!CWnd::FromHandlePermanent(oldSheet) && !CWnd::FromHandlePermanent(oldPage));
    return 0;
}

static int CheckModal() {
    struct Modal : Sheet {
        using Sheet::Sheet;
        int button = PSBTN_OK;
        int clicked = 0;
        BOOL OnInitDialog() override {
            BOOL result = Sheet::OnInitDialog();
            if (clicked)
                ::PostMessageW(::GetDlgItem(m_hWnd, clicked), BM_CLICK, 0, 0);
            else
                PressButton(button);
            return result;
        }
    };
    PageTemplate source;
    Page page(300);
    page.SetTemplate(source);
    Modal accepting(L"Accept");
    accepting.AddPage(&page);
    // PressButton sends a sheet message without a button HWND, so no
    // WM_COMMAND result is supplied by the common controls in Wine.
    CHECK(accepting.DoModal() >= 0);
    CHECK(accepting.initialized == 1 && page.applied == 1 && page.canceled == 0);
    CHECK(!accepting.m_hWnd && !page.m_hWnd);
    Modal canceling(L"Cancel");
    canceling.button = PSBTN_CANCEL;
    canceling.AddPage(&page);
    CHECK(canceling.DoModal() >= 0);
    CHECK(canceling.initialized == 1 && page.applied == 1 && page.canceled == 1);
    CHECK(!canceling.m_hWnd && !page.m_hWnd);
    Modal clicking(L"Click");
    clicking.AddPage(&page);
    clicking.clicked = IDOK;
    CHECK(clicking.DoModal() == IDOK);
    CHECK(page.applied == 2 && page.canceled == 1);
    clicking.clicked = IDCANCEL;
    CHECK(clicking.DoModal() == IDCANCEL);
    CHECK(page.applied == 2 && page.canceled == 2);
    return 0;
}

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    CHECK(CheckTemplates() == 0);
    CHECK(CheckWindows() == 0);
    CHECK(CheckModal() == 0);
    Manager manager;
    AfxEnableControlContainer(&manager);
    {
        PageTemplate source;
        Page page;
        CHECK(page.InitDialogInfo(&source.header) != nullptr);
        CHECK(manager.pre == 1);
    }
    CHECK(manager.post == 1);
    std::puts("Property page storage, wizard, activation and lifetime checks passed");
    return 0;
}
