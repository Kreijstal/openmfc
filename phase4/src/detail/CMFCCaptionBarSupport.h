#pragma once
// Native declaration of CMFCCaptionBar, plus the field view the visual
// managers use to read the bar without depending on the class.
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCCaptionBar__SAPEAUCRuntimeClass__XZ();
extern "C" void* MS_ABI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);

// Member order, names and signatures follow the public afxcaptionbar.h.
class CMFCCaptionBar : public CPane {
public:
    CMFCCaptionBar();
    ~CMFCCaptionBar() override;
    static CRuntimeClass* GetThisClass() { return impl__GetThisClass_CMFCCaptionBar__SAPEAUCRuntimeClass__XZ(); }
    CRuntimeClass* GetRuntimeClass() const override;

    enum BarElement { ELEM_BUTTON, ELEM_TEXT, ELEM_ICON };
    enum BarElementAlignment { ALIGN_INVALID, ALIGN_LEFT, ALIGN_RIGHT, ALIGN_CENTER };

    BOOL Create(DWORD style, CWnd* parent, UINT id, int height = -1, BOOL messageBarMode = FALSE);
    void SetButton(const wchar_t* label, UINT command, BarElementAlignment alignment, BOOL dropDownArrow);
    void SetButtonToolTip(const wchar_t* tip, const wchar_t* description);
    void RemoveButton();
    void EnableButton(BOOL enable);
    void SetButtonPressed(BOOL pressed);
    void SetIcon(HICON icon, BarElementAlignment alignment);
    void RemoveIcon();
    void SetBitmap(HBITMAP bitmap, COLORREF transparent, BOOL stretch, BarElementAlignment alignment);
    void SetBitmap(UINT resource, COLORREF transparent, BOOL stretch, BarElementAlignment alignment);
    void RemoveBitmap();
    void SetImageToolTip(const wchar_t* tip, const wchar_t* description);
    void SetText(const CString& text, BarElementAlignment alignment);
    void RemoveText();
    BarElementAlignment GetAlignment(BarElement element) const;

    int OnCreate(CREATESTRUCTW* create);
    void OnPaint();
    BOOL OnEraseBkgnd(CDC*) { return TRUE; }
    void OnSize(UINT type, int cx, int cy);
    void OnSysColorChange() {}
    void OnNcCalcSize(BOOL validRects, NCCALCSIZE_PARAMS* params);
    void OnNcPaint();
    void OnLButtonDown(UINT flags, CPoint point);
    void OnLButtonUp(UINT flags, CPoint point);
    void OnMouseMove(UINT flags, CPoint point);
    void OnRButtonUp(UINT flags, CPoint point);
    void OnDestroy();
    void OnSetFont(CFont* font, BOOL redraw);
    HFONT OnGetFont() { return m_hFont; }
    void OnMouseLeave();
    LRESULT OnUpdateToolTips(WPARAM types, LPARAM);
    BOOL OnNeedTipText(UINT id, NMHDR* header, LRESULT* result);
    static const AFX_MSGMAP* AFXAPI GetThisMessageMap();
    const AFX_MSGMAP* GetMessageMap() const override;

    BOOL PreTranslateMessage(MSG* message) override;
    CSize CalcFixedLayout(BOOL stretch, BOOL horizontal) override;
    void RecalcLayout() override;
    virtual void AdjustLayout();

    CSize GetImageSize() const;
    BOOL CheckRectangle(CRect& source, const CRect& other, BOOL leftOf);
    void AdjustRectToMargin(CRect& source, const CRect& client, int margin, BOOL retainSize);
    void UpdateTooltips();
    BOOL IsImageSet() const { return m_hIcon != nullptr || m_Bitmap.GetCount() > 0; }

private:
    // An application subclass carries the vtable of the public headers, so its
    // overrides are reached by slot.
    void NotifyLayoutChanged();
    void LayOut();
    void LayOutElements(CDC& dc);
    CSize MeasureText(CDC& dc);
    void DrawCloseButton(CDC& dc);
    void AddTools();
    void RedrawPart(const CRect& rect);
    void SendButtonCommand();

public:
    COLORREF m_clrBarText;
    COLORREF m_clrBarBackground;
    COLORREF m_clrBarBorder;
    BOOL m_bIsMessageBarMode;
    CToolTipCtrl* m_pToolTip;

    HICON m_hIcon;
    CMFCToolBarImages m_Bitmap;
    BOOL m_bStretchImage;
    BarElementAlignment m_iconAlignment;
    CRect m_rectImage;
    CString m_strImageToolTip;
    CString m_strImageDescription;

    HFONT m_hFont;
    CString m_strText;
    // CStringArray keeps its elements outside the object. The remaining fields
    // publish them where the inline accessors of the public class look.
    struct TextParts {
        CStringArray array;
        CString* data = nullptr;
        INT_PTR size = 0;
        INT_PTR capacity = 0;
        INT_PTR growBy = 0;
    } m_arTextParts;
    BarElementAlignment m_textAlignment;
    CRect m_rectText;
    CRect m_rectDrawText;
    BOOL m_bTextIsTruncated;

    CString m_strBtnText;
    CString m_strButtonToolTip;
    CString m_strButtonDescription;
    UINT m_uiBtnID;
    BarElementAlignment m_btnAlignnment;
    CRect m_rectButton;
    BOOL m_bIsBtnPressed;
    BOOL m_bIsBtnHighlighted;
    BOOL m_bIsBtnForcePressed;
    BOOL m_bTracked;
    BOOL m_bBtnEnabled;
    BOOL m_bBtnHasDropDownArrow;
    BOOL m_bFlatBorder;

    int m_nBorderSize;
    int m_nMargin;
    int m_nHorzElementOffset;
    int m_nDefaultHeight;
    int m_nCurrentHeight;

    BOOL m_bIsCloseBtnPressed;
    BOOL m_bIsCloseBtnHighlighted;
    BOOL m_bCloseTracked;
    CRect m_rectClose;

public:
    // Virtual functions in the order of the public headers.
    virtual void OnDrawBackground(CDC* dc, CRect rect);
    virtual void OnDrawBorder(CDC* dc, CRect rect);
    virtual void OnDrawText(CDC* dc, CRect rect, const CString& text);
    virtual void OnDrawImage(CDC* dc, CRect rect);
    virtual void OnDrawButton(CDC* dc, CRect rect, const CString& label, BOOL enabled);
    virtual CSize GetTextSize(CDC* dc, const CString& text);
    BOOL DoesAllowDynInsertBefore() const override { return FALSE; }
    void OnUpdateCmdUI(CFrameWnd *, BOOL) override;
    BOOL OnShowControlBarMenu(CPoint) override { return FALSE; }
};

namespace openmfc { namespace detail { namespace cmfccaptionbar {
// Used by CMFCVisualManager. m_bDrawBackground is CMFCCaptionBar::m_bIsMessageBarMode.
struct CB {
    char _pad000[offsetof(CMFCCaptionBar, m_bIsMessageBarMode)];
    int m_bDrawBackground;
};
} } }
using namespace openmfc::detail::cmfccaptionbar;
