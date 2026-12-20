#pragma once
#include "detail/DlgcommonSupport.h"

#include "detail/CMFCToolBarImagesSupport.h"
// The list displays caller-owned buttons. The dialog owns the image choices it
// creates and releases them only after the list has dropped its references.
class CMFCToolBarButtonsListButton : public CButton {
public:
    CMFCToolBarButtonsListButton() = default;
    ~CMFCToolBarButtonsListButton() override = default;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    virtual BOOL Create(const wchar_t* caption, DWORD style, const RECT& rect, CWnd* parent, UINT id) {
        return CButton::Create(caption, style, rect, parent, id);
    }
    virtual void DrawItem(DRAWITEMSTRUCT* item);
    BOOL OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) override;
    CScrollBar* GetScrollBarCtrl(int bar) const override;
    void SetImages(CMFCToolBarImages* images);
    void AddButton(CMFCToolBarButton* button);
    void RemoveButtons();
    BOOL SelectButton(int image);
    void SelectButton(CMFCToolBarButton* button);
    CMFCToolBarButton* HitTest(POINT point) const;
    void RebuildLocations();
    void RedrawSelection();
    void OnSize(UINT type, int cx, int cy);
    void OnEnable(BOOL enable);
    void OnSysColorChange();
    BOOL OnEraseBkgnd(CDC* dc);
    UINT OnGetDlgCode() { return DLGC_WANTARROWS; }
    void OnVScroll(UINT code, UINT position, CScrollBar* scroll);
    void OnLButtonDown(UINT flags, CPoint point);
    HBRUSH OnCtlColor(CDC* dc, CWnd* window, UINT type);
    void OnKeyDown(UINT key, UINT repeat, UINT flags);

    CObList m_Buttons;
    CMFCToolBarImages* m_pImages = nullptr;
    CSize m_sizeButton{0, 0};
    CScrollBar m_wndScrollBar;
    CMFCToolBarButton* m_pSelButton = nullptr;
    int m_iScrollOffset = 0, m_iScrollTotal = 0, m_iScrollPage = 0;
    BOOL m_bInited = FALSE, m_bEnableDragFromList = FALSE;
};
static_assert(sizeof(CMFCToolBarButtonsListButton) == 0x238);
static_assert(offsetof(CMFCToolBarButtonsListButton, m_pSelButton) == 0x218);

class CMFCToolBarButtonCustomizeDialog : public CDialog {
public:
    CMFCToolBarButtonCustomizeDialog(CMFCToolBarButton* button, CMFCToolBarImages* images,
                                    CWnd* parent, int firstImage, BOOL menuMode);
    ~CMFCToolBarButtonCustomizeDialog() override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    void DoDataExchange(CDataExchange* exchange) override;
    BOOL OnInitDialog() override;
    void OnOK() override;
    void OnPaint();
    LRESULT OnDrawImages(WPARAM control, LPARAM draw);
    void EnableControls();
    void RebuildImageList();
    void OnAddImage();
    void OnEditImage();
    void OnImageList();
    void OnDefaultImage();
    void OnUserImage();
    void OnImage();
    void OnText();
    void OnImageText();
    BOOL EditBitmap(CBitmap& bitmap, int image);

    CButton m_wndDefautImageBtn, m_wndUserImageBtn;
    CStatic m_wndDefaultImageArea;
    CEdit m_wndButtonText;
    CButton m_wndAddImage;
    CMFCToolBarButtonsListButton m_wndButtonList;
    CButton m_wndEditImage;
    CString m_strButtonText, m_strButtonDescr;
    CMFCToolBarButton* m_pButton;
    CMFCToolBarImages* m_pImages;
    int m_iStartImage, m_iSelImage;
    BOOL m_bImage, m_bText, m_bMenuMode, m_bUserButton;
    CObList m_Buttons;
    CRect m_rectDefaultImage{0, 0, 0, 0};
    CString m_strAccel;
    CUserTool* m_pUserTool;
};
static_assert(sizeof(CMFCToolBarButtonCustomizeDialog) == 0x968);
static_assert(offsetof(CMFCToolBarButtonCustomizeDialog, m_wndButtonList) == 0x5b8);
static_assert(offsetof(CMFCToolBarButtonCustomizeDialog, m_pButton) == 0x8e8);

BOOL OpenMfcMenuItemWithoutImage(UINT command);
