#pragma once

#include "detail/CMFCColorBarSupport.h"

class CMFCImageEditorDialog;

class CMFCImagePaintArea : public CButton {
public:
    enum IMAGE_EDIT_MODE {
        IMAGE_EDIT_MODE_PEN, IMAGE_EDIT_MODE_FILL, IMAGE_EDIT_MODE_LINE,
        IMAGE_EDIT_MODE_RECT, IMAGE_EDIT_MODE_ELLIPSE, IMAGE_EDIT_MODE_COLOR
    };

    explicit CMFCImagePaintArea(CMFCImageEditorDialog* parent);
    ~CMFCImagePaintArea() override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    virtual BOOL Create(const wchar_t* caption, DWORD style, const RECT& rect, CWnd* parent, UINT id) {
        return CButton::Create(caption, style, rect, parent, id);
    }
    virtual void DrawItem(DRAWITEMSTRUCT* item);
    BOOL OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) override;
    void PreSubclassWindow() override;
    void SetBitmap(CBitmap* bitmap);
    void SetColor(COLORREF color);
    void OnCancelMode();
    BOOL OnEraseBkgnd(CDC* dc);
    void OnMouseMove(UINT flags, CPoint point);
    void OnLButtonDown(UINT flags, CPoint point);
    void OnLButtonUp(UINT flags, CPoint point);
    BOOL OnSetCursor(CWnd* wnd, UINT hit, UINT message);

    CRect m_rectParentPreviewArea;
    COLORREF m_rgbColor = RGB(0, 0, 0);
    CDC m_memDC;
    CSize m_sizeImage;
    CBitmap* m_pBitmap = nullptr;
    HCURSOR m_hcurPen = nullptr, m_hcurFill = nullptr, m_hcurLine = nullptr;
    HCURSOR m_hcurRect = nullptr, m_hcurEllipse = nullptr, m_hcurColor = nullptr;
    CSize m_sizeCell;
    CPen m_penDraw, m_penStretch;
    CRect m_rectDraw;
    CMFCImageEditorDialog* m_pParentDlg;
    IMAGE_EDIT_MODE m_Mode = IMAGE_EDIT_MODE_PEN;
};
static_assert(sizeof(CMFCImagePaintArea) == 0x1a8);
static_assert(offsetof(CMFCImagePaintArea, m_memDC) == 0x100);
static_assert(offsetof(CMFCImagePaintArea, m_Mode) == 0x1a0);

class CMFCImageEditorPaletteBar : public CMFCToolBar {
public:
    BOOL CreatePalette(CWnd* parent, const CRect& bounds);
    void UpdateTools(CMFCImagePaintArea::IMAGE_EDIT_MODE mode);

public:
    int GetRowHeight() const override;
    BOOL IsButtonExtraSizeAvailable() const override { return FALSE; }
};

class CMFCImageEditorDialog : public CDialogEx {
public:
    CMFCImageEditorDialog(CBitmap* bitmap, CWnd* parent = nullptr, int bits = -1);
    ~CMFCImageEditorDialog() override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    void DoDataExchange(CDataExchange* exchange) override;
    BOOL OnInitDialog() override;
    void OnDestroy();
    LRESULT OnDrawArea(WPARAM control, LPARAM draw);
    void OnPaint();
    void OnColors();
    BOOL OnPickColor(COLORREF color);
    LRESULT OnKickIdle(WPARAM, LPARAM);
    void SetMode(CMFCImagePaintArea::IMAGE_EDIT_MODE mode);
    void OnToolClear();
    void OnToolCopy();
    void OnToolPaste();
    void OnToolEllipse();
    void OnToolFill();
    void OnToolLine();
    void OnToolPen();
    void OnToolPick();
    void OnToolRect();
    void OnUpdateToolPaste(CCmdUI* ui);
    void OnUpdateToolEllipse(CCmdUI* ui);
    void OnUpdateToolFill(CCmdUI* ui);
    void OnUpdateToolLine(CCmdUI* ui);
    void OnUpdateToolPen(CCmdUI* ui);
    void OnUpdateToolPick(CCmdUI* ui);
    void OnUpdateToolRect(CCmdUI* ui);
    void InvalidateImage();

    CStatic m_wndColorPickerLocation, m_wndPaletteBarLocation, m_wndPreview;
    CMFCImagePaintArea m_wndLargeDrawArea;
    CBitmap* m_pBitmap;
    CSize m_sizeImage;
    int m_nBitsPixel;
    CRect m_rectPreviewFrame, m_rectPreviewImage;
    CMFCColorBar m_wndColorBar;
    CMFCImageEditorPaletteBar m_wndPaletteBar;
};
static_assert(sizeof(CMFCImageEditorDialog) == 0x2e60);
static_assert(offsetof(CMFCImageEditorDialog, m_wndLargeDrawArea) == 0x428);
static_assert(offsetof(CMFCImageEditorDialog, m_pBitmap) == 0x5d0);
static_assert(offsetof(CMFCImageEditorDialog, m_wndColorBar) == 0x608);
static_assert(offsetof(CMFCImageEditorDialog, m_wndPaletteBar) == 0x1b10);

BOOL OpenMfcEditToolbarImage(CWnd* parent, CBitmap& bitmap, int bits);
