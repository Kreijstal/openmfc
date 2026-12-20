#pragma once
#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxmfc.h"
#ifdef __GNUC__
#define MS_ABI __attribute__((ms_abi))
#else
#define MS_ABI
#endif

extern "C" CDC* MS_ABI impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(HDC);
extern CRuntimeClass classCMFCDesktopAlertWnd;
extern CRuntimeClass classCMFCDesktopAlertDialog;

class CMFCLinkCtrl : public CMFCButton {
public:
    CMFCLinkCtrl();
    CRuntimeClass* GetRuntimeClass() const override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    void OnDraw(CDC* dc, const CRect& rect, UINT state) override;
    void OnDrawFocusRect(CDC* dc, const CRect& rect) override;
    BOOL PreTranslateMessage(MSG* message) override;
    BOOL OnClicked();
    LRESULT OnInitControl(WPARAM wp, LPARAM lp);
    virtual CSize SizeToContent(BOOL verticalCenter, BOOL horizontalCenter);

    BOOL m_bMultilineText = FALSE;
    BOOL m_bAlwaysUnderlineText = TRUE;
    BOOL m_bDefaultClickProcess = FALSE;
    BOOL m_bVisited = FALSE;
    CString m_strURL;
    CString m_strPrefix;
};
static_assert(sizeof(CMFCLinkCtrl) == 0xb40);

class CMFCDesktopAlertWndInfo {
public:
    HICON m_hIcon = nullptr;
    CString m_strText;
    CString m_strURL;
    UINT m_nURLCmdID = 0;
};
static_assert(sizeof(CMFCDesktopAlertWndInfo) == 32);

class CMFCDesktopAlertDialog : public CDialogEx {
public:
    ~CMFCDesktopAlertDialog() override;
    CRuntimeClass* GetRuntimeClass() const override;
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;
    BOOL OnCommand(WPARAM wp, LPARAM lp) override;
    BOOL PreTranslateMessage(MSG* message) override;
    BOOL OnInitDialog() override;
    BOOL CreateFromParams(CMFCDesktopAlertWndInfo& info, CMFCDesktopAlertWnd* parent);
    BOOL HasFocus() const;
    CSize GetDlgSize();
    CSize GetOptimalTextSize(const CString& str);
    HBRUSH OnCtlColor(CDC* dc, CWnd* wnd, UINT kind);
    BOOL OnEraseBkgnd(CDC* dc);
    void OnPaint();
    void OnLButtonDown(UINT flags, CPoint point);
    int OnCreate(CREATESTRUCTW* params);
    void OnSetFocus(CWnd* old);
    LRESULT OnPrintClient(CDC* dc, UINT flags);
    LRESULT Print(WPARAM wp, LPARAM lp);
    virtual void OnDraw(CDC* dc);

    CMFCDesktopAlertWnd* m_pParentPopup = nullptr;
    CMFCDesktopAlertWndInfo m_Params;
    CStatic m_wndIcon;
    CStatic m_wndText;
    CMFCLinkCtrl m_btnURL;
    CSize m_sizeDlg{};
    BOOL m_bDefault = FALSE;
    BOOL m_bDontSetFocus = FALSE;
    BOOL m_bMenuIsActive = FALSE;
};
static_assert(sizeof(CMFCDesktopAlertDialog) == 0xec0);
static_assert(offsetof(CMFCDesktopAlertWnd, m_btnClose) == 0x138);
static_assert(offsetof(CMFCDesktopAlertWnd, m_btnMenu) == 0xc60);
static_assert(offsetof(CMFCDesktopAlertWnd, m_AnimationType) == 0x1788);
static_assert(offsetof(CMFCDesktopAlertWnd, m_bmpScreenSrc) == 0x17c8);

namespace openmfc::detail::alert {
RECT WorkArea(POINT point);
void Draw(CWnd* wnd, CDC* dc, BOOL dialog);
void Paint(CWnd* wnd, BOOL dialog);
LRESULT Print(CWnd* wnd, WPARAM wp, LPARAM lp, BOOL dialog);
} // namespace openmfc::detail::alert
