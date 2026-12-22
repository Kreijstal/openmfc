// Ribbon elements without a ribbon bar. The virtual calls use the slot numbers
// and the inline functions that the compiler took from the public headers.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxext.h>
#include <afxole.h>
#include <afxcontrolbars.h>
#include <afxribbonundobutton.h>
#include <cstdio>

namespace {
int failures = 0;
#define CHECK(test) do { if (!(test)) { ++failures; std::printf("FAIL line %d: %s\n", __LINE__, #test); } } while (0)

// Overrides that call the library's function, which must not come back here.
struct Button : CMFCRibbonButton {
    int draws = 0, texts = 0;
    CSize image;
    Button(UINT id, LPCTSTR text, int size = 0) : CMFCRibbonButton(id, text), image(size, size) {}
    void OnDraw(CDC* dc) override { ++draws; CMFCRibbonButton::OnDraw(dc); }
    void SetDescription(LPCTSTR text) override { ++texts; CMFCRibbonButton::SetDescription(text); }
    void SetToolTipText(LPCTSTR text) override { ++texts; CMFCRibbonButton::SetToolTipText(text); }
    CSize GetImageSize(RibbonImageType) const override { return image; }
    void Initial(BOOL oneRow) { SetInitialMode(oneRow); }
    void Compact(BOOL compact) { SetCompactMode(compact); }
    BOOL Compactable() { return CanBeCompacted(); }
    BOOL IsIntermediate() const { return m_bIntermediateMode; }
    BOOL IsCompact() const { return m_bCompactMode; }
};
// A class that overrides nothing: its slots hold the library's functions.
struct PlainButton : CMFCRibbonButton {
    PlainButton(UINT id, LPCTSTR text) : CMFCRibbonButton(id, text) {}
};
struct Group : CMFCRibbonButtonsGroup {
    CMFCRibbonBaseElement* Find(UINT id) { return FindByID(id); }
    CSize Size(CDC* dc) { return GetRegularSize(dc); }
    void Layout(CDC* dc) { OnAfterChangeRect(dc); }
    void Draw(CDC* dc) { OnDraw(dc); }
};

void CheckButtons(CDC& dc) {
    Button button(5, L"Hello");
    button.Initial(FALSE);
    CHECK(button.IsIntermediate() && !button.IsCompact() && !button.CanBeStretched() && !button.Compactable());
    button.image = CSize(16, 16);
    CHECK(button.CanBeStretched() && button.Compactable());
    button.Compact(TRUE);
    CHECK(button.IsCompact() && !button.IsIntermediate() && !button.Compactable());
    button.Compact(FALSE);
    CHECK(!button.IsCompact() && button.IsIntermediate());
    button.Initial(TRUE);
    CHECK(!button.IsIntermediate() && button.IsCompact());
    button.Initial(FALSE);
    CHECK(!button.IsIntermediate() && !button.IsCompact());

    CMFCRibbonBaseElement& element = button;
    CHECK(!element.HasMenu() && !element.IsHighlighted() && !element.IsDisabled() && element.IsTabStop());
    CHECK(element.GetID() == 5 && element.GetQuickAccessToolBarID() == 5 && !element.IsAlwaysLargeImage());
    button.AddSubItem(new PlainButton(6, L"Sub"));
    CHECK(element.HasMenu() && button.GetSubItems().GetSize() == 1 && button.FindSubItemIndexByID(6) == 0);
    element.SetKeys(L"K", L"M");
    element.SetToolTipText(L"Tip");
    element.SetDescription(L"Description");
    CHECK(button.texts == 2 && element.GetToolTipText() == L"Tip" && element.GetDescription() == L"Description");
    CHECK(CString(element.GetKeys()) == L"K" && CString(element.GetMenuKeys()) == L"M");

    PlainButton plain(7, L"Plain");
    plain.SetRect(CRect(0, 0, 100, 24));
    CHECK(static_cast<CMFCRibbonBaseElement&>(plain).GetRegularSize(&dc).cx > 0);
    static_cast<CMFCRibbonBaseElement&>(plain).OnDraw(&dc);
    button.SetRect(CRect(0, 0, 100, 24));
    element.OnDraw(&dc);
    CHECK(button.draws == 1);
}

void CheckGroup(CDC& dc) {
    Group group;
    auto* first = new Button(11, L"One");
    auto* second = new PlainButton(12, L"Two");
    group.AddButton(first);
    group.AddButton(second);
    CHECK(group.GetCount() == 2 && group.Find(11) == first && group.Find(12) == second && !group.Find(99));
    CHECK(first->GetParentGroup() == &group);
    const CSize size = group.Size(&dc);
    CHECK(size.cx > 0 && size.cy > 0);
    group.SetRect(CRect(0, 0, 300, 24));
    group.Layout(&dc);
    CHECK(!first->GetRect().IsRectEmpty() && first->GetRect().right <= 300);
    group.Draw(&dc);
    CHECK(first->draws == 1);
}

void CheckControls() {
    CMFCRibbonEdit edit(20, 60, L"Edit");
    CHECK(edit.GetWidth() == 60 && edit.GetEditText().IsEmpty() && !edit.HasFocus());
    edit.EnableSpinButtons(1, 9);
    edit.SetEditText(L"5");
    CHECK(edit.GetEditText() == L"5");

    CMFCRibbonLabel label(L"Label");
    CMFCRibbonBaseElement& labelElement = label;
    CHECK(!labelElement.IsTabStop() && !labelElement.CanBeAddedToQuickAccessToolBar());
    CMFCRibbonGallery gallery(40, L"Gallery", -1, -1);
    CMFCRibbonBaseElement& galleryElement = gallery;
    CHECK(!galleryElement.HasMenu() && galleryElement.HasLargeMode() && galleryElement.CanBeStretchedHorizontally());
    CHECK(gallery.GetSelectedItem() == 0);

    CMFCRibbonProgressBar progress(50, 90, 20);
    CHECK(progress.GetRangeMin() == 0 && progress.GetRangeMax() == 100 && progress.GetPos() == 0);
    progress.SetRange(0, 50);
    progress.SetPos(20, FALSE);
    CHECK(progress.GetRangeMax() == 50 && progress.GetPos() == 20);
    CMFCRibbonSlider slider(60, 70);
    slider.SetRange(0, 10);
    slider.SetPos(4, FALSE);
    CHECK(slider.GetPos() == 4);

    CMFCRibbonComboBox combo(70, FALSE, 80, L"Combo");
    combo.AddItem(L"a", 1);
    combo.AddItem(L"b", 2);
    combo.SelectItem(1);
    CHECK(combo.GetCount() == 2 && combo.GetCurSel() == 1 && CString(combo.GetItem(1)) == L"b");
    CHECK(combo.GetItemData(1) == 2 && static_cast<CMFCRibbonBaseElement&>(combo).HasMenu());
}

// Elements that a ribbon bar creates for itself.
void CheckPrivateElements(CDC& dc) {
    struct Expected {
        CRuntimeClass* type;
        BOOL menu, quickAccess, tipBelow, compact, stretch;
    };
    const Expected elements[] = {
        {RUNTIME_CLASS(CMFCRibbonLaunchButton), FALSE, FALSE, TRUE, FALSE, FALSE},
        {RUNTIME_CLASS(CMFCRibbonDefaultPanelButton), FALSE, TRUE, TRUE, TRUE, TRUE},
        {RUNTIME_CLASS(CMFCRibbonRecentFilesList), FALSE, FALSE, TRUE, FALSE, FALSE},
        {RUNTIME_CLASS(CMFCRibbonTabsGroup), FALSE, FALSE, TRUE, FALSE, FALSE},
        {RUNTIME_CLASS(CMFCRibbonUndoButton), TRUE, FALSE, TRUE, FALSE, FALSE},
        {RUNTIME_CLASS(CMFCRibbonQuickAccessToolBar), FALSE, FALSE, TRUE, FALSE, FALSE},
        {RUNTIME_CLASS(CMFCRibbonMainPanelButton), FALSE, FALSE, TRUE, FALSE, FALSE},
        {RUNTIME_CLASS(CMFCRibbonApplicationButton), FALSE, FALSE, FALSE, TRUE, TRUE},
        {RUNTIME_CLASS(CMFCRibbonColorButton), TRUE, FALSE, TRUE, FALSE, FALSE},
        {RUNTIME_CLASS(CMFCRibbonGalleryIcon), FALSE, TRUE, TRUE, FALSE, FALSE},
        {RUNTIME_CLASS(CMFCRibbonFontComboBox), TRUE, FALSE, TRUE, TRUE, FALSE},
    };
    for (const auto& expected : elements) {
        auto* element = static_cast<CMFCRibbonBaseElement*>(expected.type->CreateObject());
        const bool matches = element && element->HasMenu() == expected.menu &&
            element->CanBeAddedToQuickAccessToolBar() == expected.quickAccess &&
            element->IsShowTooltipOnBottom() == expected.tipBelow &&
            element->HasCompactMode() == expected.compact && element->CanBeStretched() == expected.stretch;
        if (!matches) {
            ++failures;
            std::printf("FAIL %s\n", expected.type->m_lpszClassName);
        }
        if (element) element->OnDraw(&dc);
        delete element;
    }
}

// The library's functions, called by an override in a class outside the ribbon.
struct List : CMFCDropDownListBox {
    int hot = 0;
    void OnChangeHot(int item) override { ++hot; CMFCDropDownListBox::OnChangeHot(item); }
};
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    CWinAppEx app;
    CHECK(AfxWinInit(GetModuleHandle(nullptr), nullptr, GetCommandLine(), SW_SHOW));
    CDC dc;
    CBitmap bitmap;
    CHECK(dc.CreateCompatibleDC(nullptr) && bitmap.CreateBitmap(400, 200, 1, 32, nullptr));
    dc.SelectObject(&bitmap);
    dc.SelectStockObject(DEFAULT_GUI_FONT);
    CheckButtons(dc);
    CheckGroup(dc);
    CheckControls();
    CheckPrivateElements(dc);
    List list;
    static_cast<CMFCDropDownListBox&>(list).AddString(L"item");
    struct Access : List { using List::OnChangeHot; };
    static_cast<Access&>(list).OnChangeHot(0);
    CHECK(list.hot == 1);
    if (!failures) std::puts("Ribbon object checks passed");
    std::fflush(stdout);
    TerminateProcess(GetCurrentProcess(), failures ? 1 : 0);
}
