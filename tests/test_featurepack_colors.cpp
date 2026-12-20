// Exercise SDK layout, palette ownership, color-grid geometry and selection.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxcolorbar.h>
#include <afxcolormenubutton.h>
#include <afxcolordialog.h>
#include <afxcolorpropertysheet.h>
#include <cstdio>
#include <cstdlib>

#define CHECK(condition) do { if (!(condition)) { \
    std::fprintf(stderr, "failed line %d: %s\n", __LINE__, #condition); std::exit(1); \
} } while (0)

namespace {
using Colors = CArray<COLORREF, COLORREF>;
using Documents = CList<COLORREF, COLORREF>;

struct Grid : CMFCColorBar {
    Grid() = default;
    Grid(const Colors& colors, Documents& docs)
        : CMFCColorBar(colors, 0x112233, L"Auto", L"Other", L"Docs", docs, 3, 2, 1, 0x774422, 42, nullptr) {}

    void checkInitial() {
        CHECK(IsTearOff() && GetColor() == CLR_INVALID);
        CHECK(GetColorGridSize(FALSE) == CSize(1, 0));
        CHECK(CMFCColorBar::CalcSize(FALSE) == CSize(8, 8));
        CHECK(GetVertMargin() == 4 && GetHorzMargin() == 4);
    }

    void checkCustom() {
        CHECK(!IsTearOff() && GetColor() == 0x112233 && GetCommandID() == 42);
        CHECK(m_colors.GetCount() == 7 && m_colors[2] == 3 && m_lstDocColors.GetHead() == 0x343434);
        CHECK(m_strAutoColor == L"Auto" && m_strOtherColor == L"Other" && m_strDocColors == L"Docs");
        CHECK(GetColorGridSize(TRUE) == CSize(3, 3) && GetExtraHeight(3) == 8);
        CHECK(CMFCColorBar::CalcSize(FALSE) == CSize(8, 16));
    }

    void checkLive(CWnd& frame, Documents& docs) {
        CHECK(CMFCColorBar::CreateControl(&frame, CRect(0, 0, 300, 160), 527, 4));
        CHECK(GetCount() == 20 && m_colors.GetCount() == 20 && m_Buttons.GetCount() == 20);
        CHECK(GetColorGridSize(FALSE) == CSize(4, 5));
        const CRect first = GetButton(0)->Rect(), second = GetButton(1)->Rect();
        CHECK(first.Width() > 0 && first.Width() == first.Height() && first.right == second.left);
        CHECK(m_BoxSize == first.Size());
        CHECK(CMFCColorBar::CalcSize(FALSE) == CSize(first.Width() * 4 + 8, first.Height() * 5 + 8));
        CPoint point = second.CenterPoint();
        SendMessage(WM_MOUSEMOVE, 0, MAKELPARAM(point.x, point.y));
        CHECK(GetHighlightedColor() == m_colors[1]);
        SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(point.x, point.y));
        SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(point.x, point.y));
        CHECK(GetColor() == m_colors[1]);
        EnableAutomaticButton(L"Auto", 0x112233);
        EnableOtherButton(L"Other", TRUE);
        SetDocumentColors(L"Docs", docs, TRUE);
        CHECK(GetCount() == 27 && GetButton(0)->m_strText == L"Auto" && GetButton(22)->m_strText == L"Docs");
        CHECK(GetExtraHeight(4) == m_BoxSize.cy + 8 + 3 * m_nRowHeight);
        CHECK(DestroyWindow());
    }
};

struct ColorButton : CMFCColorButton {
    void check(CWnd& frame, Documents& docs) {
        CHECK(GetColor() == 0 && GetAutomaticColor() == CLR_INVALID);
        CHECK(m_bAutoSetFocus && !m_bEnabledInCustomizeMode && m_nColumns == -1);
        CHECK(Create(L"Color", WS_VISIBLE | WS_CHILD, CRect(0, 0, 170, 35), &frame, 528));
        EnableAutomaticButton(L"Auto", 0x665544);
        EnableOtherButton(L"Other", FALSE);
        SetDocumentColors(L"Docs", docs);
        SetPalette(nullptr);
        CHECK(m_Colors.GetCount() == 20 && m_pPalette && m_pPalette->GetSafeHandle());
        CHECK(m_lstDocColors.GetHead() == 0x343434 && m_strDocColorsText == L"Docs");
        CHECK(m_strAutoColorText == L"Auto" && m_strOtherText == L"Other" && !m_bAltColorDlg);
        CHECK(GetAutomaticColor() == 0x665544);
        SetColor(0x443322);
        CHECK(GetColor() == 0x443322);
        CMFCColorButton::OnShowColorPopup();
        CHECK(m_pPopup);
        HWND popup = reinterpret_cast<CWnd*>(m_pPopup)->GetSafeHwnd();
        CHECK(::IsWindow(popup) && ::GetWindow(popup, GW_CHILD));
        ::SendMessageW(popup, WM_CLOSE, 0, 0);
        CHECK(!m_pPopup && !::IsWindow(popup));
        CHECK(DestroyWindow());
    }
};

struct Picker : CMFCColorPickerCtrl {
    void check(CWnd& frame) {
        CHECK(m_COLORTYPE == PICKER && GetLuminance() == .5);
        SetHLS(.5, .4, .7, FALSE);
        CHECK(GetColor() == 0x9394d1);
        CHECK(Create(L"Picker", WS_CHILD | WS_VISIBLE, CRect(0, 0, 200, 100), &frame, 754));
        CHECK(GetCursorPos() == CPoint(100, 30) && GetCursorRect() == CRect(91, 21, 110, 40));
        CHECK(GetAngleFromPoint(10, 10) == 45);
        SendMessage(WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(150, 25));
        SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(150, 25));
        CHECK(GetCursorPos() == CPoint(150, 25) && GetColor() == 0xb21965);
        SetType(LUMINANCE);
        CHECK(GetCursorPos() == CPoint(26, 59));
        SetType(HEX);
        CreateHexagon();
        CHECK(m_arCells.GetSize() == 127);
        CHECK(SelectCellHexagon(100, 50));
        CHECK(GetColor() == RGB(255, 255, 255));
        CHECK(DestroyWindow());

        Picker gray;
        CHECK(gray.Create(L"Gray", WS_CHILD | WS_VISIBLE, CRect(0, 0, 200, 30), &frame, 755));
        gray.SetType(HEX_GREYSCALE);
        gray.CreateHexGreyScaleBar();
        CHECK(gray.m_arCells.GetCount() == 17);
        CHECK(gray.DestroyWindow());
    }
};

struct ColorDialog : CMFCColorDialog {
    explicit ColorDialog(CWnd* parent) : CMFCColorDialog(0x123456, 0, parent) {}
    BOOL OnInitDialog() override {
        CHECK(CMFCColorDialog::OnInitDialog());
        CHECK(m_pPalette && m_pPalette->GetSafeHandle());
        CHECK(m_btnColorSelect.GetSafeHwnd() && m_wndColors.GetSafeHwnd());
        CHECK(m_pPropSheet && m_pColourSheetOne && m_pColourSheetTwo);
        CHECK(m_pColourSheetOne->GetSafeHwnd());
        CHECK(m_pPropSheet->SetActivePage(1));
        CHECK(m_pColourSheetTwo->GetSafeHwnd());
        SetPageTwo(123, 44, 55);
        CHECK(::GetDlgItemInt(m_pColourSheetTwo->m_hWnd, IDC_AFXBARRES_R, nullptr, FALSE) == 123);
        CHECK(::SetDlgItemTextW(m_pColourSheetTwo->m_hWnd, IDC_AFXBARRES_R, L"200"));
        CHECK(GetColor() == RGB(200, 44, 55));
        PostMessage(WM_COMMAND, IDOK);
        return TRUE;
    }
};

struct ColorMenu : CMFCColorMenuButton {
    ColorMenu() : CMFCColorMenuButton(42, L"Color") {}
    void check() {
        CHECK(m_nID == 42 && m_Colors.GetCount() == 20 && m_nColumns == -1);
        EnableAutomaticButton(L"Auto", RGB(8, 5, 3));
        EnableOtherButton(L"Other", FALSE);
        EnableDocumentColors(L"Docs");
        CHECK(m_bIsAutomaticButton && m_strAutomaticButtonLabel == L"Auto");
        CHECK(m_bIsOtherButton && m_strOtherButtonLabel == L"Other" && m_bStdColorDlg);
        CHECK(m_bIsDocumentColors && m_strDocumentColorsLabel == L"Docs");
        CMFCColorMenuButton::SetColor(RGB(7, 9, 11), FALSE);
        CHECK(GetColorByCmdID(42) == GetColor());
        SetColorByCmdID(42, 0x445566);
        ColorMenu second;
        CHECK(second.GetColor() == 0x445566);
        SetColorName(0x334455, CString(L"One"));
        CMFCColorBar::SetColorName(0x334455, CString(L"Two"));
    }
};
}

int main() {
    CHECK(AfxWinInit(::GetModuleHandleW(nullptr), nullptr, ::GetCommandLineW(), 0));
    INITCOMMONCONTROLSEX init{sizeof(init), ICC_WIN95_CLASSES};
    CHECK(::InitCommonControlsEx(&init));
    CWnd frame;
    CHECK(frame.CreateEx(0, L"STATIC", L"Parent", WS_POPUP | WS_VISIBLE,
                         CRect(0, 0, 320, 200), nullptr, 0));

    Documents docs;
    docs.AddTail(0x343434);
    Colors colors;
    for (int i = 1; i <= 7; ++i) colors.Add(i);
    Grid custom(colors, docs);
    colors.RemoveAll();
    custom.checkCustom();
    Grid bar;
    bar.checkInitial();
    bar.checkLive(frame, docs);
    ColorButton button;
    button.check(frame, docs);
    Picker picker;
    picker.check(frame);
    CMFCColorDialog dialog(0x123456);
    CHECK(dialog.GetColor() == 0x123456 && !dialog.GetPalette());
    dialog.SetCurrentColor(0x445566);
    CHECK(dialog.GetColor() == 0x123456);
    dialog.SetNewColor(0x333333);
    CHECK(dialog.GetColor() == 0x333333);
    ColorDialog modal(&frame);
    CHECK(modal.DoModal() == IDOK && modal.GetColor() == RGB(200, 44, 55));
    ColorMenu menu;
    menu.check();
    CObject* factory = RUNTIME_CLASS(CMFCColorBar)->CreateObject();
    CHECK(factory && factory->IsKindOf(RUNTIME_CLASS(CMFCColorBar)));
    delete factory;
    std::puts("Feature pack color tests passed");
}
