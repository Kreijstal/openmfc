#pragma once
#include "detail/CMFCColorBarSupport.h"

class CMFCColorButton : public CMFCButton {
public:
    CMFCColorButton() = default;
    ~CMFCColorButton() override;
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCColorButton; }
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    void SetColor(COLORREF color);
    void SetDocumentColors(const wchar_t* label, const CMFCColorBar::List& colors);
    void EnableAutomaticButton(const wchar_t* label, COLORREF color, BOOL enable);
    void EnableOtherButton(const wchar_t* label, BOOL alternate, BOOL enable);
    void SetPalette(CPalette* palette);
    void RebuildPalette(CPalette* palette);
    BOOL IsDrawXPTheme() const;
    CSize SizeToContent(BOOL calcOnly) override;
    void OnFillBackground(CDC* dc, const CRect& rect) override;
    void OnDraw(CDC* dc, const CRect& rect, UINT state) override;
    void OnDrawBorder(CDC* dc, CRect& rect, UINT state) override;
    void OnDrawFocusRect(CDC* dc, const CRect& rect) override;
    void OnKeyDown(UINT key, UINT count, UINT flags);
    void OnLButtonDown(UINT flags, CPoint point);
    void OnMouseMove(UINT flags, CPoint point);
    LRESULT OnInitControl(WPARAM size, LPARAM data);
    LRESULT OnGetDlgCode(WPARAM, LPARAM);
    void OnSysColorChange();
    virtual void UpdateColor(COLORREF color);
    virtual void OnShowColorPopup();

    BOOL m_bEnabledInCustomizeMode = FALSE;
    BOOL m_bAutoSetFocus = TRUE;
    COLORREF m_Color = 0;
    COLORREF m_ColorAutomatic = CLR_INVALID;
    CMFCColorBar::Array m_Colors;
    CMFCColorBar::List m_lstDocColors;
    int m_nColumns = -1;
    CMFCColorPopupMenu* m_pPopup = nullptr;
    CString m_strOtherText;
    CString m_strDocColorsText;
    CString m_strAutoColorText;
    BOOL m_bAltColorDlg = TRUE;
    CPalette* m_pPalette = nullptr;
};
static_assert(sizeof(CMFCColorButton) == 0xbc8);
static_assert(offsetof(CMFCColorButton, m_Color) == 0xb28);
static_assert(offsetof(CMFCColorButton, m_pPopup) == 0xb98);

class CMFCColorMenuButton : public CMFCToolBarMenuButton {
public:
    CMFCColorMenuButton();
    CMFCColorMenuButton(UINT id, const wchar_t* text, CPalette* palette);
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCColorMenuButton; }
    void Initialize();
    void EnableAutomaticButton(const wchar_t* label, COLORREF color, BOOL enable);
    void EnableOtherButton(const wchar_t* label, BOOL alternate, BOOL enable);
    void EnableDocumentColors(const wchar_t* label, BOOL enable);
    void EnableTearOff(UINT id, int vertical, int horizontal);
    CMFCPopupMenu* CreatePopupMenu();
    void OnChangeParentWnd(CWnd* parent) override;
    void OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL horizontal,
                BOOL customize, BOOL hot, BOOL drawBorder, BOOL grayDisabled) override;
    int OnDrawOnCustomizeList(CDC* dc, const CRect& bounds, BOOL selected) override;
    void Serialize(CArchive& archive) override;
    void CopyFrom(const CMFCToolBarButton& source) override;

    COLORREF m_Color = CLR_INVALID;
    COLORREF m_colorAutomatic = 0;
    CMFCColorBar::Array m_Colors;
    CPalette m_Palette;
    int m_nColumns = -1;
    int m_nVertDockColumns = -1;
    int m_nHorzDockRows = -1;
    BOOL m_bIsAutomaticButton = FALSE;
    BOOL m_bIsOtherButton = FALSE;
    BOOL m_bIsDocumentColors = FALSE;
    CString m_strAutomaticButtonLabel;
    CString m_strOtherButtonLabel;
    CString m_strDocumentColorsLabel;
    BOOL m_bStdColorDlg = FALSE;

public:
    // Virtual functions in the order of the public headers.
    virtual void SetColor(COLORREF color, BOOL notify);
    virtual BOOL OpenColorDialog(COLORREF initial, COLORREF& result);
    BOOL IsEmptyMenuAllowed() const override { return TRUE; }
};
static_assert(sizeof(CMFCColorMenuButton) == 0x1a0);

class CMFCColorPopupMenu : public CMFCPopupMenu {
public:
    explicit CMFCColorPopupMenu(CMFCColorButton& owner);
    explicit CMFCColorPopupMenu(CMFCColorMenuButton& owner, CMFCColorBar::List& docs);
    ~CMFCColorPopupMenu() override;
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCColorPopupMenu; }
    BOOL Open(CWnd& parent, CPoint location);
    int OnCreate(CREATESTRUCTW* create);
    CPane* CreateTearOffBar(CFrameWnd* frame, UINT id, const wchar_t* name);
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override;
    void Close();
    void PostNcDestroy() override;

    CMFCColorBar m_wndColorBar;
    BOOL m_bEnabledInCustomizeMode = FALSE;

public:
    const AFX_MSGMAP *GetMessageMap() const override;
    CMFCPopupMenuBar *GetMenuBar() override;
};
static_assert(offsetof(CMFCColorPopupMenu, m_wndColorBar) == 0x19c8);
static_assert(sizeof(CMFCColorPopupMenu) == 0x2ed8);
