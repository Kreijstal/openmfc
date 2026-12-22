#pragma once
#include "detail/MfccoreSupport.h"

class CMFCDropDownToolbarButton;
extern CRuntimeClass classCMFCDropDownFrame;
extern CRuntimeClass classCMFCDropDownToolBar;
extern CRuntimeClass classCMFCDropDownToolbarButton;

class CMFCDropDownToolBar : public CMFCToolBar {
public:
    CMFCDropDownToolBar() { m_bLocked = TRUE; }
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCDropDownToolBar; }
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    void OnMouseMove(UINT flags, CPoint point);
    void OnLButtonUp(UINT flags, CPoint point);
    BOOL OnSendCommand(const CMFCToolBarButton* button);
    void OnUpdateCmdUI(CFrameWnd* frame, BOOL disable);

public:
    BOOL AllowShowOnPaneMenu() const override { return FALSE; }
    BOOL LoadBitmapW(UINT, UINT, UINT, BOOL, UINT, UINT) override;
    BOOL LoadToolBar(UINT, UINT, UINT, BOOL, UINT, UINT, UINT) override;
};

class CMFCDropDownFrame : public CMiniFrameWnd {
public:
    ~CMFCDropDownFrame() override;
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCDropDownFrame; }
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    CMFCDropDownFrame* GetParentPopupMenu() const;
    CMFCMenuBar* GetParentMenuBar() const;
    virtual BOOL Create(CWnd* parent, int x, int y, CMFCDropDownToolBar* source);
    void RecalcLayout(BOOL notify = TRUE) override;
    void PostNcDestroy() override;
    int OnCreate(CREATESTRUCTW* create);
    void OnDestroy();
    void OnSize(UINT type, int width, int height);
    void OnPaint();
    LRESULT OnMouseActivate(WPARAM, LPARAM) { return MA_NOACTIVATE; }
    BOOL OnEraseBkgnd(CDC* dc);
    LRESULT OnActivateApp(WPARAM active, LPARAM thread);

    BOOL m_bAutoDestroyParent = TRUE;
    CMFCDropDownToolbarButton* m_pParentBtn = nullptr;
    CMFCDropDownToolBar m_wndToolBar;
    CMFCDropDownToolBar* m_pWndOriginToolbar = nullptr;
    int m_x = 0, m_y = 0;
    BOOL m_bAutoDestroy = TRUE;
    CString m_strCaption;
};

class CMFCDropDownToolbarButton : public CMFCToolBarButton {
public:
    CMFCDropDownToolbarButton() { m_bLocked = TRUE; }
    CMFCDropDownToolbarButton(const wchar_t* name, CMFCDropDownToolBar* source);
    ~CMFCDropDownToolbarButton() override;
    CRuntimeClass* GetRuntimeClass() const override { return &classCMFCDropDownToolbarButton; }
    void CopyFrom(const CMFCToolBarButton& source) override;
    void Serialize(CArchive& archive) override;
    void OnDraw(CDC* dc, const CRect& rect, CMFCToolBarImages* images, BOOL horizontal,
                BOOL customize, BOOL highlight, BOOL border, BOOL grayDisabled) override;
    BOOL OnClick(CWnd* wnd, BOOL delay) override;
    BOOL OnClickUp() override;
    void OnChangeParentWnd(CWnd* wnd) override;
    void OnCancelMode() override;
    BOOL OnContextHelp(CWnd* wnd) override { return OnClick(wnd, FALSE); }
    int OnDrawOnCustomizeList(CDC* dc, const CRect& rect, BOOL selected) override;
    SIZE OnCalculateSize(CDC* dc, const CSize& size, BOOL horizontal) override;
    BOOL ExportToMenuButton(CMFCToolBarMenuButton& button) const override;
    void SetDefaultCommand(UINT command);
    BOOL DropDownToolbar(CWnd* wnd);
    BOOL OnCustomizeMenu(CMenu* menu) override;

    CMFCDropDownToolBar* m_pToolBar = nullptr;
    CString m_strName;
    CMFCDropDownFrame* m_pPopupMenu = nullptr;
    UINT m_uiTimer = 0;
    int m_iSelectedImage = 0;
    BOOL m_bInternalDraw = FALSE;
    BOOL m_bLocalUserButton = FALSE;
private:
    void StopTimer();
    void ClosePopup();

public:
    BOOL IsExtraSize() const override;
};

static_assert(sizeof(CMFCDropDownToolBar) == 0x1350);
static_assert(sizeof(CMFCDropDownFrame) == 0x1570);
static_assert(offsetof(CMFCDropDownFrame, m_wndToolBar) == 0x200);
static_assert(sizeof(CMFCDropDownToolbarButton) == 0xb0);
