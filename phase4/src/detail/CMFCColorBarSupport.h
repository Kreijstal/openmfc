#pragma once
#include "detail/DlgcommonSupport.h"

class CMFCColorButton;
class CMFCColorPopupMenu;
class CMFCColorMenuButton;
class CMFCColorBar;
class CMFCRibbonColorButton;

extern CRuntimeClass classCMFCColorBar;
extern CRuntimeClass classCMFCColorButton;
extern CRuntimeClass classCMFCColorPopupMenu;
extern CRuntimeClass classCMFCColorMenuButton;
extern CRuntimeClass classCMFCToolBarColorButton;

namespace openmfc::detail::colors {
using Array = CArray<COLORREF, COLORREF>;
using List = CList<COLORREF, COLORREF>;
static_assert(sizeof(Array) == 40 && sizeof(List) == 56);

int LoadColors(CPalette* palette, Array& target);
BOOL CreatePalette(const Array& colors, CPalette& palette);
void CopyList(const List& from, List& to);
void DrawSwatch(HDC dc, CRect rect, COLORREF color);
BOOL Choose(HWND owner, COLORREF initial, COLORREF& result, BOOL standard);
void Name(COLORREF color, const CString& name);
const wchar_t* NameOf(COLORREF color);
void SetCommandColor(UINT id, COLORREF color);
COLORREF CommandColor(UINT id);
void Invalidate(CWnd* wnd);

} // namespace openmfc::detail::colors

// A color cell is a toolbar button with a swatch, role flags and its owning bar.
class CMFCToolBarColorButton : public CMFCToolBarButton {
public:
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCToolBarColorButton; }
    void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL horizontal,
                BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled) override;
    COLORREF m_color = CLR_INVALID;
    BOOL m_automatic = FALSE;
    BOOL m_selected = FALSE;
    BOOL m_other = FALSE;
    BOOL m_label = FALSE;
    BOOL m_document = FALSE;
    BOOL m_preview = FALSE;
    CMFCColorBar* m_bar = nullptr;
};
static_assert(sizeof(CMFCToolBarColorButton) == 0xb0);

class CMFCColorBar : public CMFCPopupMenuBar {
public:
    using Array = openmfc::detail::colors::Array;
    using List = openmfc::detail::colors::List;

    CMFCColorBar();
    CMFCColorBar(const Array& colors, COLORREF color, const wchar_t* automatic, const wchar_t* other,
                 const wchar_t* docs, const List& documentColors, int columns, int rows, int vertical,
                 COLORREF automaticColor, UINT command, CMFCColorButton* owner);
    CMFCColorBar(const CMFCColorBar& from, UINT command);
    ~CMFCColorBar() override;
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCColorBar; }
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    void Serialize(CArchive& archive) override;
    CSize GetColorGridSize(BOOL vertical) const;
    int GetExtraHeight(int columns) const;
    CSize CalcSize(BOOL vertical) override;
    void ContextToSize(BOOL square, BOOL center);
    void AdjustLocations() override;
    void SetColor(COLORREF color);
    void SetDocumentColors(const wchar_t* label, const List& colors, BOOL show);
    void EnableAutomaticButton(const wchar_t* label, COLORREF color, BOOL enable);
    void EnableOtherButton(const wchar_t* label, BOOL alternate, BOOL enable);
    COLORREF GetHighlightedColor() const;
    CMFCToolBarColorButton* Cell(int index) const;
    int Hit(const CPoint& point) const;
    void OnChangeHot(int index);
    void DoPaint(CDC* dc);
    void OnPaint();
    int OnCreate(CREATESTRUCTW* create);
    void OnDestroy();
    void OnLButtonDown(UINT, CPoint point);
    void OnLButtonUp(UINT, CPoint point);
    void OnLButtonDblClk(UINT, CPoint point);
    void OnMouseMove(UINT, CPoint point);
    LRESULT OnMouseLeave(WPARAM, LPARAM);
    void OnNcCalcSize(BOOL valid, NCCALCSIZE_PARAMS* params);
    void OnNcPaint();
    BOOL OnKey(UINT key);
    BOOL OnSendCommand(const CMFCToolBarButton* item);
    BOOL PreTranslateMessage(MSG* message) override;
    CPalette* SelectPalette(CDC* dc);
    BOOL OnQueryNewPalette();
    void OnPaletteChanged(CWnd* changed);
    void OnUpdateCmdUI(CFrameWnd* frame, BOOL disable);
    void ShowCommandMessageString(UINT id);

    int m_nNumColumns = 0;
    int m_nNumRowsHorz = 0;
    int m_nNumColumnsVert = 0;
    int m_nHorzOffset = 0;
    int m_nVertOffset = 0;
    int m_nRowHeight = 0;
    int m_nVertMargin = 4;
    int m_nHorzMargin = 4;
    BOOL m_bStdColorDlg = FALSE;
    BOOL m_bIsEnabled = TRUE;
    BOOL m_bIsTearOff = TRUE;
    BOOL m_bShowDocColorsWhenDocked = FALSE;
    BOOL m_bInternal = FALSE;
    UINT m_nCommandID = 0;
    Array m_colors;
    List m_lstDocColors;
    CSize m_BoxSize{};
    CPalette m_Palette;
    COLORREF m_ColorSelected = CLR_INVALID;
    COLORREF m_ColorAutomatic = CLR_INVALID;
    CString m_strAutoColor;
    CString m_strOtherColor;
    CString m_strDocColors;
    CMFCColorButton* m_pParentBtn = nullptr;
    CMFCPropertyGridCtrl* m_pWndPropList = nullptr;
    CMFCRibbonColorButton* m_pParentRibbonBtn = nullptr;

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL Create(CWnd* parent, DWORD style, UINT id, CPalette* palette = nullptr,
    int columns = 0, int rows = 0, int vertical = 0);
    virtual BOOL CreateControl(CWnd* parent, const CRect& rect, UINT id, int columns, CPalette* palette);
    virtual BOOL OpenColorDialog(COLORREF initial, COLORREF& selected);
    virtual void Rebuild();
    BOOL AllowChangeTextLabels() const override { return FALSE; }
    BOOL AllowShowOnList() const override { return TRUE; }
};
static_assert(sizeof(CMFCColorBar) == 0x1508);
static_assert(offsetof(CMFCColorBar, m_colors) == 0x1458);
static_assert(offsetof(CMFCColorBar, m_ColorSelected) == 0x14d0);
