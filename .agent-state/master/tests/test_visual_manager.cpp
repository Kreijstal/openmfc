// The base visual manager and the drawing it shares with the other looks: life cycle,
// colours, fills and borders. Pixels are read away from corners, and only where the
// colour comes from AFX_GLOBAL_DATA or from the manager.
#include <afxwin.h>
#include <afxext.h>
#include <afxcontrolbars.h>
#include <afxvisualmanagerofficexp.h>
#include <stdio.h>

static int failures = 0;
#define CHECK(condition) \
    do { if (!(condition)) { ++failures; printf("line %d: %s\n", __LINE__, #condition); } } while (0)

class TestApp : public CWinAppEx {};
static TestApp app;

static const COLORREF Untouched = RGB(1, 2, 3);
static const COLORREF Face = RGB(200, 180, 160), Shadow = RGB(90, 80, 70), Light = RGB(250, 240, 230);
static const COLORREF Window = RGB(20, 220, 120), BarFace = RGB(180, 190, 200), Own = RGB(140, 30, 60);

struct Canvas {
    CDC dc;
    CBitmap bitmap;
    CBitmap* old;
    Canvas() {
        BITMAPINFO info = {};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = 120;
        info.bmiHeader.biHeight = -80;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        void* bits = nullptr;
        dc.CreateCompatibleDC(nullptr);
        bitmap.Attach(::CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0));
        old = dc.SelectObject(&bitmap);
        Clear();
    }
    ~Canvas() { dc.SelectObject(old); }
    void Clear() { dc.FillSolidRect(0, 0, 120, 80, Untouched); }
    COLORREF At(int x, int y) { return dc.GetPixel(x, y); }
    bool Filled(const CRect& rect, COLORREF color) {
        return At(rect.left, rect.top) == color && At(rect.right - 1, rect.bottom - 1) == color && At(rect.CenterPoint().x, rect.CenterPoint().y) == color &&
               At(rect.left - 1, rect.top) == Untouched && At(rect.right, rect.bottom - 1) == Untouched && At(rect.left, rect.bottom) == Untouched;
    }
    bool Framed(const CRect& rect, COLORREF topLeft, COLORREF bottomRight) {
        const CPoint middle = rect.CenterPoint();
        return At(rect.left, middle.y) == topLeft && At(middle.x, rect.top) == topLeft &&
               At(rect.right - 1, middle.y) == bottomRight && At(middle.x, rect.bottom - 1) == bottomRight;
    }
};

class Manager : public CMFCVisualManager {
    DECLARE_DYNCREATE(Manager)
public:
    explicit Manager(BOOL temporary = FALSE) : CMFCVisualManager(temporary) {}
    static void Use(CMFCVisualManager* manager) { m_pVisManager = manager; }
    static CRuntimeClass* DefaultClass() { return m_pRTIDefault; }
};
IMPLEMENT_DYNCREATE(Manager, CMFCVisualManager)

class Look : public CMFCVisualManagerOfficeXP {
public:
    Look() : CMFCVisualManagerOfficeXP(TRUE) {}
    void SetPressedBorder(COLORREF color) { m_clrPressedButtonBorder = color; }
    using CMFCVisualManagerOfficeXP::ExtendMenuButton;
    using CMFCVisualManagerOfficeXP::OnDrawRibbonButtonBorder;
    using CMFCVisualManagerOfficeXP::OnFillRibbonButton;
    using CMFCVisualManagerOfficeXP::OnUpdateSystemColors;
    CBrush* Hot() { return &m_brHighlight; }
    CBrush* Pressed() { return &m_brHighlightDn; }
    CBrush* Checked() { return &m_brHighlightChecked; }
    COLORREF Border() const { return m_clrMenuItemBorder; }
    COLORREF PressedBorder() const { return m_clrPressedButtonBorder; }

    CArray<CBrush*> brushes;
    CArray<CRect, const CRect&> areas;
protected:
    void OnFillHighlightedArea(CDC*, CRect rect, CBrush* brush, CMFCToolBarButton*) override {
        brushes.Add(brush);
        areas.Add(rect);
    }
};

class RibbonButton : public CMFCRibbonButton {
public:
    RibbonButton() : CMFCRibbonButton(5, L"Name") {}
    void Set(const CRect& rect, BOOL hot, BOOL pressed, BOOL checked, BOOL disabled = FALSE) {
        m_rect = rect;
        m_bIsHighlighted = hot;
        m_bIsPressed = pressed;
        m_bIsChecked = checked;
        m_bIsDisabled = disabled;
    }
    void Split(int x) {
        m_rectCommand = m_rectMenu = m_rect;
        m_rectCommand.right = m_rectMenu.left = x;
        m_bIsMenuHighlighted = FALSE;
        m_bIsCommandHighlighted = TRUE;
    }
};

class Tabs : public CMFCTabCtrl {
public:
    void OnDialog(BOOL dialog) { m_bIsDlgControl = dialog; }
};

static void SetBrush(CBrush& brush, COLORREF color) {
    brush.DeleteObject();
    brush.CreateSolidBrush(color);
}
static void SetColors() {
    AFX_GLOBAL_DATA& data = *GetGlobalData();
    data.clrBtnFace = Face;
    data.clrBarFace = BarFace;
    data.clrBarShadow = data.clrBtnShadow = Shadow;
    data.clrBarHilite = data.clrBtnHilite = Light;
    data.clrWindow = Window;
    SetBrush(data.brBtnFace, Face);
    SetBrush(data.brBarFace, BarFace);
    SetBrush(data.brWindow, Window);
}

static void LifeCycle() {
    CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(Manager));
    CMFCVisualManager* first = CMFCVisualManager::GetInstance();
    CHECK(first && first->IsKindOf(RUNTIME_CLASS(Manager)));
    CHECK(CMFCVisualManager::GetInstance() == first);
    CHECK(Manager::DefaultClass() == RUNTIME_CLASS(Manager));
    {
        Manager temporary(TRUE);
        CHECK(CMFCVisualManager::GetInstance() == first);
    }
    CHECK(CMFCVisualManager::GetInstance() == first);

    CMFCVisualManager::DestroyInstance();
    CHECK(CMFCVisualManager::GetInstance()->IsKindOf(RUNTIME_CLASS(Manager)));

    CMFCVisualManager::SetDefaultManager(nullptr);
    CHECK(Manager::DefaultClass() == nullptr);
    CHECK(CMFCVisualManager::GetInstance()->GetRuntimeClass() == RUNTIME_CLASS(CMFCVisualManager));
}

static void Fills(Manager& manager) {
    Canvas canvas;
    const CRect rect(10, 12, 60, 42);

    CMFCToolBar bar;
    manager.OnFillBarBackground(&canvas.dc, &bar, rect, rect);
    CHECK(canvas.Filled(rect, BarFace));

    CHECK(manager.OnSetWindowRegion(CWnd::GetDesktopWindow(), CSize(10, 10)) == FALSE);
    CHECK(manager.OnNcActivate(CWnd::GetDesktopWindow(), TRUE) == FALSE);
    CHECK(manager.IsOwnerDrawCaption() == FALSE);
    CHECK(manager.AlwaysHighlight3DTabs() == FALSE);
}

static void RibbonOfBase(Manager& manager) {
    Canvas canvas;
    const CRect rect(10, 12, 60, 42);
    RibbonButton button;

    button.Set(rect, FALSE, FALSE, FALSE);
    CHECK(manager.OnFillRibbonButton(&canvas.dc, &button) == (COLORREF)-1);
    manager.OnDrawRibbonButtonBorder(&canvas.dc, &button);
    CHECK(canvas.At(10, 20) == Untouched && canvas.At(20, 20) == Untouched);

    button.Set(rect, TRUE, FALSE, FALSE);
    manager.OnDrawRibbonButtonBorder(&canvas.dc, &button);
    CHECK(canvas.Framed(rect, Light, Shadow));

    canvas.Clear();
    button.Set(rect, TRUE, TRUE, FALSE);
    manager.OnDrawRibbonButtonBorder(&canvas.dc, &button);
    CHECK(canvas.Framed(rect, Shadow, Light));

    canvas.Clear();
    CMFCRibbonStatusBarPane plain(7, L"Pane");
    CHECK(manager.OnDrawRibbonStatusBarPane(&canvas.dc, nullptr, &plain) == (COLORREF)-1);
    CHECK(canvas.At(0, 0) == Untouched);
}

static void TabsOfBase(Manager& manager, CWnd& parent) {
    Tabs tabs;
    tabs.Create(CMFCTabCtrl::STYLE_3D_ROUNDED, CRect(0, 0, 200, 100), &parent, 500);
    CWnd pages[2];
    for (CWnd& page : pages) {
        page.Create(nullptr, L"", WS_CHILD, CRect(0, 0, 9, 9), &tabs, 501);
        tabs.AddTab(&page, L"Page", (UINT)-1);
    }
    CBrush brush(RGB(3, 33, 3));
    const CRect rect(10, 12, 60, 42);
    Canvas canvas;

    // The active tab looks like the page unless it has a colour.
    manager.OnFillTab(&canvas.dc, rect, &brush, 0, FALSE, &tabs);
    CHECK(canvas.Filled(rect, RGB(3, 33, 3)));
    manager.OnFillTab(&canvas.dc, rect, &brush, 0, TRUE, &tabs);
    CHECK(canvas.Filled(rect, Window));
    tabs.SetTabBkColor(0, Own);
    manager.OnFillTab(&canvas.dc, rect, &brush, 0, TRUE, &tabs);
    CHECK(canvas.Filled(rect, RGB(3, 33, 3)));

    canvas.Clear();
    manager.OnEraseTabsArea(&canvas.dc, rect, &tabs);
    CHECK(canvas.Filled(rect, BarFace));

    // The page continues the colour of the active tab.
    canvas.Clear();
    CHECK(manager.OnEraseTabsFrame(&canvas.dc, rect, &tabs) == TRUE);
    CHECK(canvas.Filled(rect, Own));
    tabs.SetTabBkColor(0, (COLORREF)-1);
    CHECK(manager.OnEraseTabsFrame(&canvas.dc, rect, &tabs) == FALSE);

    canvas.Clear();
    CPen pen(PS_SOLID, 1, Own);
    manager.OnDrawTabResizeBar(&canvas.dc, &tabs, TRUE, rect, &brush, &pen);
    CHECK(canvas.At(10, 20) == Own && canvas.At(30, 20) == RGB(3, 33, 3));

    COLORREF dark, black, highlight, face, darkShadow, light;
    CBrush *faceBrush = nullptr, *blackBrush = nullptr;
    manager.GetTabFrameColors(&tabs, dark, black, highlight, face, darkShadow, light, faceBrush, blackBrush);
    CHECK(dark == Shadow && highlight == Light && face == BarFace && faceBrush == &GetGlobalData()->brBarFace);
    tabs.OnDialog(TRUE);
    manager.GetTabFrameColors(&tabs, dark, black, highlight, face, darkShadow, light, faceBrush, blackBrush);
    CHECK(face == Face && faceBrush == &GetGlobalData()->brBtnFace);
}

static void RibbonOfOfficeXP(Look& look) {
    Canvas canvas;
    const CRect rect(10, 12, 60, 42);
    struct { BOOL hot, pressed, checked, disabled; CBrush* brush; COLORREF border; } const states[] = {
        {FALSE, FALSE, FALSE, FALSE, nullptr, Untouched},
        {TRUE, FALSE, FALSE, FALSE, look.Hot(), look.Border()},
        {TRUE, TRUE, FALSE, FALSE, look.Pressed(), look.PressedBorder()},
        {TRUE, FALSE, TRUE, FALSE, look.Pressed(), look.Border()},
        {FALSE, FALSE, TRUE, FALSE, look.Checked(), look.Border()},
        {TRUE, FALSE, FALSE, TRUE, nullptr, Untouched},
    };
    for (const auto& state : states) {
        RibbonButton button;
        button.Set(rect, state.hot, state.pressed, state.checked, state.disabled);
        look.brushes.RemoveAll();
        look.areas.RemoveAll();
        look.OnFillRibbonButton(&canvas.dc, &button);
        CHECK(look.brushes.GetSize() == (state.brush ? 1 : 0));
        if (look.brushes.GetSize() == 1) CHECK(look.brushes[0] == state.brush && look.areas[0] == rect);
        canvas.Clear();
        look.OnDrawRibbonButtonBorder(&canvas.dc, &button);
        CHECK(canvas.Framed(rect, state.border, state.border));
    }

    // Both halves of a split button are filled, the command first.
    RibbonButton split;
    split.Set(rect, TRUE, TRUE, FALSE);
    split.Split(45);
    look.brushes.RemoveAll();
    look.areas.RemoveAll();
    look.OnFillRibbonButton(&canvas.dc, &split);
    CHECK(look.brushes.GetSize() == 2);
    if (look.brushes.GetSize() == 2) {
        CHECK(look.brushes[0] == look.Pressed() && look.areas[0] == CRect(10, 12, 45, 42));
        CHECK(look.brushes[1] == look.Hot() && look.areas[1] == CRect(45, 12, 60, 42));
    }

    // Without an open menu the button keeps its size.
    CMFCToolBarMenuButton menu(10, nullptr, -1, L"Menu");
    CRect extended = rect;
    look.ExtendMenuButton(&menu, extended);
    CHECK(extended == rect);
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (!AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) || !AfxOleInit()) return 1;

    LifeCycle();

    CFrameWnd parent;
    parent.Create(nullptr, L"", WS_POPUP, CRect(0, 0, 300, 200));
    Manager& manager = *new Manager(TRUE);
    Manager::Use(&manager);
    SetColors();
    Fills(manager);
    RibbonOfBase(manager);
    TabsOfBase(manager, parent);

    Look& look = *new Look;
    Manager::Use(&look);
    static_cast<CMFCVisualManager&>(look).OnUpdateSystemColors();
    look.SetPressedBorder(Own);
    RibbonOfOfficeXP(look);

    if (failures) printf("visual manager: %d failures\n", failures);
    else printf("visual manager: ok\n");
    ::TerminateProcess(::GetCurrentProcess(), failures ? 1 : 0);
}
