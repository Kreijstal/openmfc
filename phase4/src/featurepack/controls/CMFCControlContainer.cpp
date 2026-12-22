// Native feature-pack container ownership and DLGINIT control data.
#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCControlContainerSupport.h"
#include "openmfc/afxfontcombobox.h"
#include "detail/CMFCColorButtonSupport.h"
#include "detail/CMFCDesktopAlertWndButtonSupport.h"
#include <commctrl.h>
#include <shlobj.h>
#include <memory>

// These controls have exported methods but no declaration in the OpenMFC
// headers. The classes below give dialog-created instances the SDK object
// layout, virtual order, runtime class and message handlers.
extern "C" {
extern void* impl__afxShellManager__3PEAVCShellManager__EA;
HIMAGELIST MS_ABI impl__GetShellImageList_CMFCShellListCtrl__IEAAPEAU_IMAGELIST__H_Z(void*, int);
int MS_ABI impl__OnCreate_CMFCListCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(void*, CREATESTRUCTW*);
void MS_ABI impl__PreSubclassWindow_CMFCListCtrl__MEAAXXZ(void*);
CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCHeaderCtrl__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCPropertyGridCtrl__SAPEAUCRuntimeClass__XZ();
const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCHeaderCtrl__KAPEBUAFX_MSGMAP__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCMaskedEdit__SAPEAUCRuntimeClass__XZ();
const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCMaskedEdit__KAPEBUAFX_MSGMAP__XZ();
LRESULT MS_ABI impl__OnInitControl_CMFCMaskedEdit__IEAA_J_K_J_Z(void*, WPARAM, LPARAM);
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCEditBrowseCtrl__SAPEAUCRuntimeClass__XZ();
const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCEditBrowseCtrl__KAPEBUAFX_MSGMAP__XZ();
LRESULT MS_ABI impl__OnInitControl_CMFCEditBrowseCtrl__IEAA_J_K_J_Z(void*, WPARAM, LPARAM);
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCShellTreeCtrl__SAPEAUCRuntimeClass__XZ();
const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCShellTreeCtrl__KAPEBUAFX_MSGMAP__XZ();
LRESULT MS_ABI impl__OnInitControl_CMFCShellTreeCtrl__IEAA_J_K_J_Z(void*, WPARAM, LPARAM);
CRuntimeClass* MS_ABI impl__GetThisClass_CMFCShellListCtrl__SAPEAUCRuntimeClass__XZ();
const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCShellListCtrl__KAPEBUAFX_MSGMAP__XZ();
LRESULT MS_ABI impl__OnInitControl_CMFCShellListCtrl__IEAA_J_K_J_Z(void*, WPARAM, LPARAM);
BOOL MS_ABI impl__IsMaskedChar_CMFCMaskedEdit__MEBAH_W0_Z(const void*, wchar_t, wchar_t);
int MS_ABI impl__OnCreate_CMFCMaskedEdit__IEAAHPEAUtagCREATESTRUCTW___Z(void*, CREATESTRUCTW*);
void MS_ABI impl__OnChar_CMFCMaskedEdit__IEAAXIII_Z(void*, UINT, UINT, UINT);
void MS_ABI impl__OnKeyDown_CMFCMaskedEdit__IEAAXIII_Z(void*, UINT, UINT, UINT);
void MS_ABI impl__OnLButtonUp_CMFCMaskedEdit__IEAAXIVCPoint___Z(void*, UINT, LONGLONG);
void MS_ABI impl__OnCut_CMFCMaskedEdit__IEAAXXZ(void*);
void MS_ABI impl__OnClear_CMFCMaskedEdit__IEAAXXZ(void*);
void MS_ABI impl__OnPaste_CMFCMaskedEdit__IEAAXXZ(void*);
int MS_ABI impl__OnSetText_CMFCMaskedEdit__IEAAHPEB_W_Z(void*, const wchar_t*);
int MS_ABI impl__OnGetText_CMFCMaskedEdit__IEAAHHPEA_W_Z(void*, int, wchar_t*);
UINT MS_ABI impl__OnGetTextLength_CMFCMaskedEdit__IEAAIXZ(void*);
void MS_ABI impl__OnSetFocusR_CMFCMaskedEdit__IEAAXXZ(void*);
BOOL MS_ABI impl__OnUpdateR_CMFCMaskedEdit__IEAAHXZ(void*);
BOOL MS_ABI impl__PreTranslateMessage_CMFCEditBrowseCtrl__UEAAHPEAUtagMSG___Z(void*, MSG*);
void MS_ABI impl__OnBrowse_CMFCEditBrowseCtrl__UEAAXXZ(void*);
void MS_ABI impl__OnDrawBrowseButton_CMFCEditBrowseCtrl__UEAAXPEAVCDC__VCRect__HH_Z(void*, CDC*, CRect, BOOL, BOOL);
void MS_ABI impl__OnChangeLayout_CMFCEditBrowseCtrl__UEAAXXZ(void*);
void MS_ABI impl__OnAfterUpdate_CMFCEditBrowseCtrl__UEAAXXZ(void*);
BOOL MS_ABI impl__OnIllegalFileName_CMFCEditBrowseCtrl__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void*, CString*);
void MS_ABI impl__OnLButtonDown_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(void*, UINT, LONGLONG);
void MS_ABI impl__OnLButtonUp_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(void*, UINT, LONGLONG);
void MS_ABI impl__OnMouseMove_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(void*, UINT, LONGLONG);
void MS_ABI impl__OnRButtonDown_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(void*, UINT, LONGLONG);
void MS_ABI impl__OnRButtonUp_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(void*, UINT, LONGLONG);
void MS_ABI impl__OnNcLButtonDblClk_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(void*, UINT, LONGLONG);
void MS_ABI impl__OnNcMouseMove_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(void*, UINT, LONGLONG);
LRESULT MS_ABI impl__OnNcHitTest_CMFCEditBrowseCtrl__IEAA_JVCPoint___Z(void*, LONGLONG);
void MS_ABI impl__OnNcCalcSize_CMFCEditBrowseCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(void*, BOOL, NCCALCSIZE_PARAMS*);
void MS_ABI impl__OnNcPaint_CMFCEditBrowseCtrl__IEAAXXZ(void*);
void MS_ABI impl__OnCancelMode_CMFCEditBrowseCtrl__IEAAXXZ(void*);
LRESULT MS_ABI impl__WindowProc_CMFCShellTreeCtrl__MEAA_JI_K_J_Z(void*, UINT, WPARAM, LPARAM);
void MS_ABI impl__PreSubclassWindow_CMFCShellTreeCtrl__MEAAXXZ(void*);
LRESULT MS_ABI impl__WindowProc_CMFCShellListCtrl__MEAA_JI_K_J_Z(void*, UINT, WPARAM, LPARAM);
BOOL MS_ABI impl__OnChildNotify_CMFCShellTreeCtrl__UEAAHI_K_JPEA_J_Z(void*, UINT, WPARAM, LPARAM, LRESULT*);
CString* MS_ABI impl__OnGetItemText_CMFCShellTreeCtrl__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAU_AFX_SHELLITEMINFO___Z(void*, CString*, void*);
int MS_ABI impl__OnGetItemIcon_CMFCShellTreeCtrl__UEAAHPEAU_AFX_SHELLITEMINFO__H_Z(void*, void*, BOOL);
HRESULT MS_ABI impl__EnumObjects_CMFCShellTreeCtrl__MEAAJPEAU_TREEITEM__PEAUIShellFolder__PEFAU_ITEMIDLIST___Z(void*, HTREEITEM, IShellFolder*, LPITEMIDLIST);
int MS_ABI impl__OnCreate_CMFCShellTreeCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(void*, CREATESTRUCTW*);
void MS_ABI impl__OnDestroy_CMFCShellTreeCtrl__IEAAXXZ(void*);
void MS_ABI impl__OnContextMenu_CMFCShellTreeCtrl__IEAAXPEAVCWnd__VCPoint___Z(void*, CWnd*, LONGLONG);
void MS_ABI impl__OnDestroy_CMFCShellListCtrl__IEAAXXZ(void*);
void MS_ABI impl__OnContextMenu_CMFCShellListCtrl__IEAAXPEAVCWnd__VCPoint___Z(void*, CWnd*, LONGLONG);
void MS_ABI impl__OnRButtonDown_CMFCShellTreeCtrl__IEAAXIVCPoint___Z(void*, UINT, LONGLONG);
void MS_ABI impl__OnItemexpanding_CMFCShellTreeCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(void*, NMHDR*, LRESULT*);
void MS_ABI impl__OnDeleteitem_CMFCShellTreeCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(void*, NMHDR*, LRESULT*);
void MS_ABI impl__OnDeleteitem_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(void*, NMHDR*, LRESULT*);
void MS_ABI impl__OnDblClk_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(void*, NMHDR*, LRESULT*);
void MS_ABI impl__OnReturn_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(void*, NMHDR*, LRESULT*);
void MS_ABI impl__OnColumnClick_CMFCListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(void*, NMHDR*, LRESULT*);
void MS_ABI impl__OnCustomDraw_CMFCListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(void*, NMHDR*, LRESULT*);
int MS_ABI impl__OnEraseBkgnd_CMFCListCtrl__IEAAHPEAVCDC___Z(void*, CDC*);
void MS_ABI impl__OnSysColorChange_CMFCListCtrl__IEAAXXZ(void*);
void MS_ABI impl__OnSize_CMFCListCtrl__IEAAXIHH_Z(void*, UINT, int, int);
void MS_ABI impl__OnStyleChanged_CMFCListCtrl__IEAAXHPEAUtagSTYLESTRUCT___Z(void*, int, STYLESTRUCT*);
void MS_ABI impl__Sort_CMFCListCtrl__UEAAXHHH_Z(void*, int, BOOL, BOOL);
int MS_ABI impl__OnCompareItems_CMFCShellListCtrl__UEAAH_J0H_Z(void*, LPARAM, LPARAM, int);
void MS_ABI impl__InitHeader_CMFCListCtrl__MEAAXXZ(void*);
HRESULT MS_ABI impl__Refresh_CMFCShellListCtrl__UEAAJXZ(void*);
HRESULT MS_ABI impl__DisplayFolder_CMFCShellListCtrl__UEAAJPEB_W_Z(void*, const wchar_t*);
HRESULT MS_ABI impl__DisplayFolder_CMFCShellListCtrl__UEAAJPEAU_AFX_SHELLITEMINFO___Z(void*, void*);
HRESULT MS_ABI impl__DisplayParentFolder_CMFCShellListCtrl__UEAAJXZ(void*);

CString* MS_ABI impl__OnGetItemText_CMFCShellListCtrl__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HHPEAU_AFX_SHELLITEMINFO___Z(void*, CString*, int, int, void*);
int MS_ABI impl__OnGetItemIcon_CMFCShellListCtrl__UEAAHHPEAU_AFX_SHELLITEMINFO___Z(void*, int, void*);
void MS_ABI impl__OnFormatFileSize_CMFCShellListCtrl__UEAAX_JAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void*, LONGLONG, CString*);
void MS_ABI impl__OnFormatFileDate_CMFCShellListCtrl__UEAAXAEBVCTime_ATL__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____3__Z(void*, const LONGLONG*, CString*);
HRESULT MS_ABI impl__EnumObjects_CMFCShellListCtrl__MEAAJPEAUIShellFolder__PEFAU_ITEMIDLIST___Z(void*, IShellFolder*, LPITEMIDLIST);
void MS_ABI impl__DoDefault_CMFCShellListCtrl__MEAAXH_Z(void*, int);
}

namespace {
struct ShellItem {
    IShellFolder* folder;
    LPITEMIDLIST fullId, relativeId;
};

LONGLONG Point(LPARAM lp) {
    const POINT point = {static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))};
    LONGLONG packed;
    std::memcpy(&packed, &point, sizeof(packed));
    return packed;
}

class MaskedEdit final : public CEdit {
public:
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CMFCMaskedEdit__SAPEAUCRuntimeClass__XZ(); }
    const AFX_MSGMAP* GetMessageMap() const override;
    virtual BOOL IsMaskedChar(wchar_t value, wchar_t mask) const { return impl__IsMaskedChar_CMFCMaskedEdit__MEBAH_W0_Z(this, value, mask); }
    LRESULT OnCreate(WPARAM wp, LPARAM lp) { return impl__OnCreate_CMFCMaskedEdit__IEAAHPEAUtagCREATESTRUCTW___Z(this, reinterpret_cast<CREATESTRUCTW*>(lp)); }
    LRESULT OnChar(WPARAM wp, LPARAM lp) { impl__OnChar_CMFCMaskedEdit__IEAAXIII_Z(this, static_cast<UINT>(wp), LOWORD(lp), HIWORD(lp)); return 0; }
    LRESULT OnKeyDown(WPARAM wp, LPARAM lp) { impl__OnKeyDown_CMFCMaskedEdit__IEAAXIII_Z(this, static_cast<UINT>(wp), LOWORD(lp), HIWORD(lp)); return 0; }
    LRESULT OnLButtonUp(WPARAM wp, LPARAM lp) { impl__OnLButtonUp_CMFCMaskedEdit__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), Point(lp)); return 0; }
    LRESULT OnCut(WPARAM wp, LPARAM lp) { impl__OnCut_CMFCMaskedEdit__IEAAXXZ(this); return 0; }
    LRESULT OnClear(WPARAM wp, LPARAM lp) { impl__OnClear_CMFCMaskedEdit__IEAAXXZ(this); return 0; }
    LRESULT OnPaste(WPARAM wp, LPARAM lp) { impl__OnPaste_CMFCMaskedEdit__IEAAXXZ(this); return 0; }
    LRESULT OnSetText(WPARAM wp, LPARAM lp) { return impl__OnSetText_CMFCMaskedEdit__IEAAHPEB_W_Z(this, reinterpret_cast<const wchar_t*>(lp)); }
    LRESULT OnGetText(WPARAM wp, LPARAM lp) {
        // The exported handler counts bytes while a mask is in use. WM_GETTEXT
        // returns characters, and CWnd::GetWindowText relies on that.
        const int copied = impl__OnGetText_CMFCMaskedEdit__IEAAHHPEA_W_Z(this, static_cast<int>(wp), reinterpret_cast<wchar_t*>(lp));
        return m_pasting ? copied : copied / 2;
    }
    LRESULT OnGetTextLength(WPARAM wp, LPARAM lp) { return impl__OnGetTextLength_CMFCMaskedEdit__IEAAIXZ(this); }
    void OnSetFocusR() { impl__OnSetFocusR_CMFCMaskedEdit__IEAAXXZ(this); }
    BOOL OnUpdateR() { return impl__OnUpdateR_CMFCMaskedEdit__IEAAHXZ(this); }
    LRESULT OnInitControl(WPARAM wp, LPARAM lp) { return impl__OnInitControl_CMFCMaskedEdit__IEAA_J_K_J_Z(this, wp, lp); }

    CString m_text, m_mask, m_template;
    wchar_t m_placeholder = 0;
    CString m_valid;
    BOOL m_getMaskedOnly = TRUE, m_setMaskedOnly = FALSE, m_selectByGroup = TRUE;
    BOOL m_keyInProgress = FALSE, m_pasting = FALSE, m_settingText = FALSE;
};
static_assert(sizeof(MaskedEdit) == 0x128);
const AFX_MSGMAP* MaskedEdit::GetMessageMap() const {
    using ThisClass = MaskedEdit;
    static const AFX_MSGMAP_ENTRY entries[] = {
        ON_MESSAGE(WM_CREATE, &ThisClass::OnCreate)
        ON_MESSAGE(WM_CHAR, &ThisClass::OnChar)
        ON_MESSAGE(WM_KEYDOWN, &ThisClass::OnKeyDown)
        ON_MESSAGE(WM_LBUTTONUP, &ThisClass::OnLButtonUp)
        ON_MESSAGE(WM_CUT, &ThisClass::OnCut)
        ON_MESSAGE(WM_CLEAR, &ThisClass::OnClear)
        ON_MESSAGE(WM_PASTE, &ThisClass::OnPaste)
        ON_MESSAGE(WM_SETTEXT, &ThisClass::OnSetText)
        ON_MESSAGE(WM_GETTEXT, &ThisClass::OnGetText)
        ON_MESSAGE(WM_GETTEXTLENGTH, &ThisClass::OnGetTextLength)
        ON_CONTROL_REFLECT(EN_SETFOCUS, &ThisClass::OnSetFocusR)
        ON_CONTROL_REFLECT_EX(EN_UPDATE, &ThisClass::OnUpdateR)
        ON_MESSAGE(0x37c, &ThisClass::OnInitControl)
        {0, 0, 0, 0, AfxSig_end, nullptr}
    };
    static const AFX_MSGMAP map = {&impl__GetThisMessageMap_CMFCMaskedEdit__KAPEBUAFX_MSGMAP__XZ, entries};
    return &map;
}

class EditBrowse final : public CEdit {
public:
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CMFCEditBrowseCtrl__SAPEAUCRuntimeClass__XZ(); }
    const AFX_MSGMAP* GetMessageMap() const override;
    BOOL PreTranslateMessage(MSG* message) override { return impl__PreTranslateMessage_CMFCEditBrowseCtrl__UEAAHPEAUtagMSG___Z(this, message); }
    virtual void OnBrowse() { impl__OnBrowse_CMFCEditBrowseCtrl__UEAAXXZ(this); }
    virtual void OnDrawBrowseButton(CDC* dc, CRect rect, BOOL pressed, BOOL hot) { impl__OnDrawBrowseButton_CMFCEditBrowseCtrl__UEAAXPEAVCDC__VCRect__HH_Z(this, dc, rect, pressed, hot); }
    virtual void OnChangeLayout() { impl__OnChangeLayout_CMFCEditBrowseCtrl__UEAAXXZ(this); }
    virtual void OnAfterUpdate() { impl__OnAfterUpdate_CMFCEditBrowseCtrl__UEAAXXZ(this); }
    virtual BOOL OnIllegalFileName(CString& name) { return impl__OnIllegalFileName_CMFCEditBrowseCtrl__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(this, &name); }
    LRESULT OnLButtonDown(WPARAM wp, LPARAM lp) { impl__OnLButtonDown_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), Point(lp)); return 0; }
    LRESULT OnLButtonUp(WPARAM wp, LPARAM lp) { impl__OnLButtonUp_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), Point(lp)); return 0; }
    LRESULT OnMouseMove(WPARAM wp, LPARAM lp) { impl__OnMouseMove_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), Point(lp)); return 0; }
    LRESULT OnRButtonDown(WPARAM wp, LPARAM lp) { impl__OnRButtonDown_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), Point(lp)); return 0; }
    LRESULT OnRButtonUp(WPARAM wp, LPARAM lp) { impl__OnRButtonUp_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), Point(lp)); return 0; }
    LRESULT OnNcLButtonDblClk(WPARAM wp, LPARAM lp) { impl__OnNcLButtonDblClk_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), Point(lp)); return 0; }
    LRESULT OnNcMouseMove(WPARAM wp, LPARAM lp) { impl__OnNcMouseMove_CMFCEditBrowseCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), Point(lp)); return 0; }
    LRESULT OnNcHitTest(WPARAM wp, LPARAM lp) { return impl__OnNcHitTest_CMFCEditBrowseCtrl__IEAA_JVCPoint___Z(this, Point(lp)); }
    LRESULT OnNcCalcSize(WPARAM wp, LPARAM lp) { impl__OnNcCalcSize_CMFCEditBrowseCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(this, static_cast<BOOL>(wp), reinterpret_cast<NCCALCSIZE_PARAMS*>(lp)); return 0; }
    LRESULT OnNcPaint(WPARAM wp, LPARAM lp) { impl__OnNcPaint_CMFCEditBrowseCtrl__IEAAXXZ(this); return 0; }
    LRESULT OnCancelMode(WPARAM wp, LPARAM lp) { impl__OnCancelMode_CMFCEditBrowseCtrl__IEAAXXZ(this); return 0; }
    LRESULT OnInitControl(WPARAM wp, LPARAM lp) { return impl__OnInitControl_CMFCEditBrowseCtrl__IEAA_J_K_J_Z(this, wp, lp); }

    int m_buttonWidth = 20;
    BOOL m_pressed = FALSE, m_highlighted = FALSE, m_captured = FALSE, m_defaultImage = TRUE;
    RECT m_button{};
    SIZE m_imageSize{};
    CString m_extension, m_filter;
    DWORD m_fileFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT;
    CString m_folderTitle;
    UINT m_folderFlags = 0;
    int m_mode = 0;
    CImageList m_images;
};
static_assert(sizeof(EditBrowse) == 0x150);
const AFX_MSGMAP* EditBrowse::GetMessageMap() const {
    using ThisClass = EditBrowse;
    static const AFX_MSGMAP_ENTRY entries[] = {
        ON_MESSAGE(WM_LBUTTONDOWN, &ThisClass::OnLButtonDown)
        ON_MESSAGE(WM_LBUTTONUP, &ThisClass::OnLButtonUp)
        ON_MESSAGE(WM_MOUSEMOVE, &ThisClass::OnMouseMove)
        ON_MESSAGE(WM_RBUTTONDOWN, &ThisClass::OnRButtonDown)
        ON_MESSAGE(WM_RBUTTONUP, &ThisClass::OnRButtonUp)
        ON_MESSAGE(WM_NCLBUTTONDBLCLK, &ThisClass::OnNcLButtonDblClk)
        ON_MESSAGE(WM_NCMOUSEMOVE, &ThisClass::OnNcMouseMove)
        ON_MESSAGE(WM_NCHITTEST, &ThisClass::OnNcHitTest)
        ON_MESSAGE(WM_NCCALCSIZE, &ThisClass::OnNcCalcSize)
        ON_MESSAGE(WM_NCPAINT, &ThisClass::OnNcPaint)
        ON_MESSAGE(WM_CANCELMODE, &ThisClass::OnCancelMode)
        ON_MESSAGE(0x37c, &ThisClass::OnInitControl)
        {0, 0, 0, 0, AfxSig_end, nullptr}
    };
    static const AFX_MSGMAP map = {&impl__GetThisMessageMap_CMFCEditBrowseCtrl__KAPEBUAFX_MSGMAP__XZ, entries};
    return &map;
}

class ShellTree final : public CTreeCtrl {
public:
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CMFCShellTreeCtrl__SAPEAUCRuntimeClass__XZ(); }
    const AFX_MSGMAP* GetMessageMap() const override;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override { return impl__WindowProc_CMFCShellTreeCtrl__MEAA_JI_K_J_Z(this, message, wp, lp); }
    void PreSubclassWindow() override { impl__PreSubclassWindow_CMFCShellTreeCtrl__MEAAXXZ(this); }
    BOOL OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) override { return impl__OnChildNotify_CMFCShellTreeCtrl__UEAAHI_K_JPEA_J_Z(this, message, wp, lp, result); }
    virtual CString OnGetItemText(void* item) {
        CString text;
        impl__OnGetItemText_CMFCShellTreeCtrl__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAU_AFX_SHELLITEMINFO___Z(this, &text, item);
        return text;
    }
    virtual int OnGetItemIcon(void* item, BOOL selected) { return impl__OnGetItemIcon_CMFCShellTreeCtrl__UEAAHPEAU_AFX_SHELLITEMINFO__H_Z(this, item, selected); }
    virtual HRESULT EnumObjects(HTREEITEM parent, IShellFolder* folder, LPITEMIDLIST id) { return impl__EnumObjects_CMFCShellTreeCtrl__MEAAJPEAU_TREEITEM__PEAUIShellFolder__PEFAU_ITEMIDLIST___Z(this, parent, folder, id); }
    LRESULT OnCreate(WPARAM wp, LPARAM lp) { return impl__OnCreate_CMFCShellTreeCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(this, reinterpret_cast<CREATESTRUCTW*>(lp)); }
    LRESULT OnDestroy(WPARAM wp, LPARAM lp) { impl__OnDestroy_CMFCShellTreeCtrl__IEAAXXZ(this); return 0; }
    LRESULT OnContextMenu(WPARAM wp, LPARAM lp) { impl__OnContextMenu_CMFCShellTreeCtrl__IEAAXPEAVCWnd__VCPoint___Z(this, impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(reinterpret_cast<HWND>(wp)), Point(lp)); return 0; }
    LRESULT OnRButtonDown(WPARAM wp, LPARAM lp) { impl__OnRButtonDown_CMFCShellTreeCtrl__IEAAXIVCPoint___Z(this, static_cast<UINT>(wp), Point(lp)); return 0; }
    void OnItemexpanding(NMHDR* header, LRESULT* result) { impl__OnItemexpanding_CMFCShellTreeCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(this, header, result); }
    void OnDeleteitem(NMHDR* header, LRESULT* result) { impl__OnDeleteitem_CMFCShellTreeCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(this, header, result); }
    LRESULT OnInitControl(WPARAM wp, LPARAM lp) { return impl__OnInitControl_CMFCShellTreeCtrl__IEAA_J_K_J_Z(this, wp, lp); }

    BOOL m_contextMenu = TRUE, m_noNotify = FALSE;
    HWND m_relatedList = nullptr;
    DWORD m_flags = SHCONTF_FOLDERS;
};
static_assert(sizeof(ShellTree) == 0x100);
const AFX_MSGMAP* ShellTree::GetMessageMap() const {
    using ThisClass = ShellTree;
    static const AFX_MSGMAP_ENTRY entries[] = {
        ON_MESSAGE(WM_CREATE, &ThisClass::OnCreate)
        ON_MESSAGE(WM_DESTROY, &ThisClass::OnDestroy)
        ON_MESSAGE(WM_CONTEXTMENU, &ThisClass::OnContextMenu)
        ON_MESSAGE(WM_RBUTTONDOWN, &ThisClass::OnRButtonDown)
        ON_NOTIFY_REFLECT(TVN_ITEMEXPANDING, &ThisClass::OnItemexpanding)
        ON_NOTIFY_REFLECT(TVN_DELETEITEM, &ThisClass::OnDeleteitem)
        ON_MESSAGE(0x37c, &ThisClass::OnInitControl)
        {0, 0, 0, 0, AfxSig_end, nullptr}
    };
    static const AFX_MSGMAP map = {&impl__GetThisMessageMap_CMFCShellTreeCtrl__KAPEBUAFX_MSGMAP__XZ, entries};
    return &map;
}

// Storage for CMFCListCtrl's embedded header, which records the sort columns.
class SortHeader final : public CWnd {
public:
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CMFCHeaderCtrl__SAPEAUCRuntimeClass__XZ(); }
    const AFX_MSGMAP* GetMessageMap() const override { return impl__GetThisMessageMap_CMFCHeaderCtrl__KAPEBUAFX_MSGMAP__XZ(); }
    virtual void DrawItem(DRAWITEMSTRUCT*) {}

    openmfc::detail::ButtonIndexMap m_columns;
    BOOL m_mousePressed = FALSE, m_multipleSort = FALSE, m_ascending = TRUE, m_tracked = FALSE, m_dialogControl = FALSE;
    int m_highlighted = -1;
    HFONT m_font = nullptr;
};
static_assert(sizeof(SortHeader) == 0x140);

class ShellList final : public CListCtrl {
public:
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CMFCShellListCtrl__SAPEAUCRuntimeClass__XZ(); }
    const AFX_MSGMAP* GetMessageMap() const override;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override { return impl__WindowProc_CMFCShellListCtrl__MEAA_JI_K_J_Z(this, message, wp, lp); }
    void PreSubclassWindow() override {
        impl__PreSubclassWindow_CMFCListCtrl__MEAAXXZ(this);
        InitList();
    }
    // Dialog controls are subclassed, so the list is set up here rather than
    // from WM_CREATE. Column titles fall back to English without resources.
    void InitList() {
        if (!impl__afxShellManager__3PEAVCShellManager__EA) return;
        ::SetWindowLongPtrW(m_hWnd, GWL_STYLE, ::GetWindowLongPtrW(m_hWnd, GWL_STYLE) | LVS_SHAREIMAGELISTS);
        for (int large : {TRUE, FALSE}) {
            ::SendMessageW(m_hWnd, LVM_SETIMAGELIST, large ? LVSIL_NORMAL : LVSIL_SMALL, reinterpret_cast<LPARAM>(
                impl__GetShellImageList_CMFCShellListCtrl__IEAAPEAU_IMAGELIST__H_Z(this, large)));
        }
        OnSetColumns();
        ShellItem desktop{};
        if (!m_folder && SUCCEEDED(::SHGetSpecialFolderLocation(nullptr, CSIDL_DESKTOP, &desktop.fullId))) {
            DisplayFolder(&desktop);
            ::CoTaskMemFree(desktop.fullId);
        }
    }
    LRESULT OnCreate(WPARAM wp, LPARAM lp) {
        const int created = impl__OnCreate_CMFCListCtrl__IEAAHPEAUtagCREATESTRUCTW___Z(this, reinterpret_cast<CREATESTRUCTW*>(lp));
        if (created != -1) InitList();
        return created;
    }
    LRESULT OnDestroy(WPARAM wp, LPARAM lp) { impl__OnDestroy_CMFCShellListCtrl__IEAAXXZ(this); return 0; }
    LRESULT OnContextMenu(WPARAM wp, LPARAM lp) { impl__OnContextMenu_CMFCShellListCtrl__IEAAXPEAVCWnd__VCPoint___Z(this, impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(reinterpret_cast<HWND>(wp)), Point(lp)); return 0; }
    void OnDeleteitem(NMHDR* header, LRESULT* result) { impl__OnDeleteitem_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(this, header, result); }
    void OnDblClk(NMHDR* header, LRESULT* result) { impl__OnDblClk_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(this, header, result); }
    void OnReturn(NMHDR* header, LRESULT* result) { impl__OnReturn_CMFCShellListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(this, header, result); }
    void OnColumnClick(NMHDR* header, LRESULT* result) { impl__OnColumnClick_CMFCListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(this, header, result); }
    void OnCustomDraw(NMHDR* header, LRESULT* result) { impl__OnCustomDraw_CMFCListCtrl__IEAAXPEAUtagNMHDR__PEA_J_Z(this, header, result); }
    LRESULT OnEraseBkgnd(WPARAM wp, LPARAM lp) { return impl__OnEraseBkgnd_CMFCListCtrl__IEAAHPEAVCDC___Z(this, impl__FromHandle_CDC__SAPEAV1_PEAUHDC_____Z(reinterpret_cast<HDC>(wp))); }
    LRESULT OnSysColorChange(WPARAM wp, LPARAM lp) { impl__OnSysColorChange_CMFCListCtrl__IEAAXXZ(this); return 0; }
    LRESULT OnSize(WPARAM wp, LPARAM lp) { impl__OnSize_CMFCListCtrl__IEAAXIHH_Z(this, static_cast<UINT>(wp), LOWORD(lp), HIWORD(lp)); return 0; }
    LRESULT OnStyleChanged(WPARAM wp, LPARAM lp) { impl__OnStyleChanged_CMFCListCtrl__IEAAXHPEAUtagSTYLESTRUCT___Z(this, static_cast<int>(wp), reinterpret_cast<STYLESTRUCT*>(lp)); return 0; }
    virtual void DrawItem(DRAWITEMSTRUCT*) {}
    virtual CWnd& GetHeaderCtrl() { return m_header; }
    virtual void Sort(int column, BOOL ascending, BOOL add) { impl__Sort_CMFCListCtrl__UEAAXHHH_Z(this, column, ascending, add); }
    virtual int OnCompareItems(LPARAM first, LPARAM second, int column) { return impl__OnCompareItems_CMFCShellListCtrl__UEAAH_J0H_Z(this, first, second, column); }
    virtual COLORREF OnGetCellTextColor(int, int) { return static_cast<COLORREF>(::SendMessageW(m_hWnd, LVM_GETTEXTCOLOR, 0, 0)); }
    virtual COLORREF OnGetCellBkColor(int, int) { return static_cast<COLORREF>(::SendMessageW(m_hWnd, LVM_GETBKCOLOR, 0, 0)); }
    virtual HFONT OnGetCellFont(int, int, DWORD = 0) { return nullptr; }
    virtual void InitHeader() { impl__InitHeader_CMFCListCtrl__MEAAXXZ(this); }
    virtual HRESULT Refresh() { return impl__Refresh_CMFCShellListCtrl__UEAAJXZ(this); }
    virtual HRESULT DisplayFolder(const wchar_t* path) { return impl__DisplayFolder_CMFCShellListCtrl__UEAAJPEB_W_Z(this, path); }
    virtual HRESULT DisplayFolder(void* item) { return impl__DisplayFolder_CMFCShellListCtrl__UEAAJPEAU_AFX_SHELLITEMINFO___Z(this, item); }
    virtual HRESULT DisplayParentFolder() { return impl__DisplayParentFolder_CMFCShellListCtrl__UEAAJXZ(this); }
    virtual void OnSetColumns() {
        while (::SendMessageW(m_hWnd, LVM_DELETECOLUMN, 0, 0)) {}
        static const wchar_t* const titles[] = {L"Name", L"Size", L"Type", L"Modified"};
        for (int i = 0; i < 4; ++i) {
            CString title;
            if (!title.LoadStringW(17128 + i)) title = titles[i];
            LVCOLUMNW column{};
            column.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
            column.fmt = i == 1 ? LVCFMT_RIGHT : LVCFMT_LEFT;
            column.cx = i == 1 ? 75 : 140;
            column.pszText = const_cast<wchar_t*>(title.GetString());
            column.iSubItem = i;
            ::SendMessageW(m_hWnd, LVM_INSERTCOLUMNW, i, reinterpret_cast<LPARAM>(&column));
        }
    }
    virtual CString OnGetItemText(int row, int column, void* item) {
        CString text;
        impl__OnGetItemText_CMFCShellListCtrl__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__HHPEAU_AFX_SHELLITEMINFO___Z(this, &text, row, column, item);
        return text;
    }
    virtual int OnGetItemIcon(int row, void* item) { return impl__OnGetItemIcon_CMFCShellListCtrl__UEAAHHPEAU_AFX_SHELLITEMINFO___Z(this, row, item); }
    virtual void OnFormatFileSize(LONGLONG size, CString& text) { impl__OnFormatFileSize_CMFCShellListCtrl__UEAAX_JAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(this, size, &text); }
    virtual void OnFormatFileDate(const LONGLONG& time, CString& text) { impl__OnFormatFileDate_CMFCShellListCtrl__UEAAXAEBVCTime_ATL__AEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____3__Z(this, &time, &text); }
    virtual HRESULT EnumObjects(IShellFolder* folder, LPITEMIDLIST id) { return impl__EnumObjects_CMFCShellListCtrl__MEAAJPEAUIShellFolder__PEFAU_ITEMIDLIST___Z(this, folder, id); }
    virtual void DoDefault(int row) { impl__DoDefault_CMFCShellListCtrl__MEAAXH_Z(this, row); }
    LRESULT OnInitControl(WPARAM wp, LPARAM lp) { return impl__OnInitControl_CMFCShellListCtrl__IEAA_J_K_J_Z(this, wp, lp); }

    // CMFCListCtrl part
    SortHeader m_header;
    COLORREF m_sortedColor = CLR_INVALID;
    int m_sortedColumn = -1;
    BOOL m_ascending = TRUE, m_markSorted = FALSE;
    HFONT m_oldFont = nullptr;
    int m_columns = 0;
    IShellFolder* m_folder = nullptr;
    LPITEMIDLIST m_folderId = nullptr;
    UINT m_itemTypes = SHCONTF_FOLDERS | SHCONTF_NONFOLDERS;
    HWND m_relatedTree = nullptr;
    BOOL m_contextMenu = TRUE, m_isDesktop = FALSE, m_noNotify = FALSE;
};
static_assert(sizeof(ShellList) == 0x278);
const AFX_MSGMAP* ShellList::GetMessageMap() const {
    using ThisClass = ShellList;
    static const AFX_MSGMAP_ENTRY entries[] = {
        ON_MESSAGE(WM_CREATE, &ThisClass::OnCreate)
        ON_MESSAGE(WM_DESTROY, &ThisClass::OnDestroy)
        ON_MESSAGE(WM_CONTEXTMENU, &ThisClass::OnContextMenu)
        ON_NOTIFY_REFLECT(LVN_DELETEITEM, &ThisClass::OnDeleteitem)
        ON_NOTIFY_REFLECT(NM_DBLCLK, &ThisClass::OnDblClk)
        ON_NOTIFY_REFLECT(NM_RETURN, &ThisClass::OnReturn)
        ON_NOTIFY_REFLECT(LVN_COLUMNCLICK, &ThisClass::OnColumnClick)
        ON_NOTIFY_REFLECT(NM_CUSTOMDRAW, &ThisClass::OnCustomDraw)
        ON_MESSAGE(WM_ERASEBKGND, &ThisClass::OnEraseBkgnd)
        ON_MESSAGE(WM_SYSCOLORCHANGE, &ThisClass::OnSysColorChange)
        ON_MESSAGE(WM_SIZE, &ThisClass::OnSize)
        ON_MESSAGE(WM_STYLECHANGED, &ThisClass::OnStyleChanged)
        ON_MESSAGE(0x37c, &ThisClass::OnInitControl)
        {0, 0, 0, 0, AfxSig_end, nullptr}
    };
    static const AFX_MSGMAP map = {&impl__GetThisMessageMap_CMFCShellListCtrl__KAPEBUAFX_MSGMAP__XZ, entries};
    return &map;
}

// SDK code compares against the exported runtime class, which is a separate
// descriptor from the one the C++ class declares.
class PropertyGrid final : public CMFCPropertyGridCtrl {
public:
    CRuntimeClass* GetRuntimeClass() const override { return impl__GetThisClass_CMFCPropertyGridCtrl__SAPEAUCRuntimeClass__XZ(); }
};

// The property grid keeps part of its state outside the object, so its C++
// class is smaller than the SDK class. Dialog code sees the full SDK size.
template <class Control, size_t size> CWnd* Make() {
    static_assert(size >= sizeof(Control));
    void* storage = ::operator new(size);
    std::memset(storage, 0, size);
    try {
        return ::new (storage) Control;
    } catch (...) {
        ::operator delete(storage);
        throw;
    }
}
struct ControlName { const wchar_t* name; CWnd* (*create)(); };
const ControlName controlNames[] = {
    {L"MFCButton", Make<CMFCButton, 0xb20>},
    {L"MFCColorButton", Make<CMFCColorButton, 0xbc8>},
    {L"MFCEditBrowse", Make<EditBrowse, 0x150>},
    {L"MFCFontComboBox", Make<CMFCFontComboBox, 0x100>},
    {L"MFCLink", Make<CMFCLinkCtrl, 0xb40>},
    {L"MFCMaskedEdit", Make<MaskedEdit, 0x128>},
    {L"MFCMenuButton", Make<CMFCMenuButton, 0xb48>},
    {L"MFCPropertyGrid", Make<PropertyGrid, 0x6b8>},
    {L"MFCShellList", Make<ShellList, 0x278>},
    {L"MFCShellTree", Make<ShellTree, 0x100>},
    {L"MFCVSListBox", Make<CVSListBox, 0x348>},
};
}

CMFCControlContainer::CMFCControlContainer(CWnd* parent):m_pWnd(parent),m_mapControlData(10) {}
CMFCControlContainer::~CMFCControlContainer(){ClearControlData();FreeSubclassedControls();}
void CMFCControlContainer::FreeSubclassedControls() {
    for(INT_PTR i=0;i<m_arSubclassedCtrls.GetSize();++i)delete m_arSubclassedCtrls[i];
    m_arSubclassedCtrls.RemoveAll();
}
void CMFCControlContainer::ClearControlData() {
    auto pos=m_mapControlData.GetStartPosition();
    while(pos) {WORD id;CObject* value;m_mapControlData.GetNextAssoc(pos,id,value);delete value;}
    m_mapControlData.RemoveAll();
}
BOOL CMFCControlContainer::GetControlData(WORD id,DWORD& size,BYTE*& data) {
    CObject* object;if(!m_mapControlData.Lookup(id,object))return FALSE;
    auto* bytes=static_cast<CByteArray*>(object);size=static_cast<DWORD>(bytes->GetSize());data=bytes->GetData();return TRUE;
}
void CMFCControlContainer::SetControlData(WORD id,DWORD size,BYTE* data) {
    std::unique_ptr<CByteArray> bytes(new(std::nothrow) CByteArray);
    if(!bytes)impl__AfxThrowMemoryException__YAXXZ();
    bytes->SetSize(size);
    if(size && data)std::memcpy(bytes->GetData(),data,size);
    // Retail assigns the new byte array directly to the map's value slot.
    m_mapControlData[id]=bytes.get();bytes.release();
}
BOOL CMFCControlContainer::IsSubclassedFeaturePackControl(HWND window) {
    if(!window)return FALSE;
    for(INT_PTR i=0;i<m_arSubclassedCtrls.GetSize();++i) {
        auto* control=static_cast<CWnd*>(m_arSubclassedCtrls[i]);
        if(control && control->m_hWnd==window)return TRUE;
    }
    return FALSE;
}
void CMFCControlContainer::PreUnsubclassControl(CWnd* control) {
    if(!control || !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(control,impl__GetThisClass_CMFCShellListCtrl__SAPEAUCRuntimeClass__XZ()))return;
    using GetWindow=CWnd* (MS_ABI*)(CWnd*);
    auto getter=openmfc::detail::WindowSlot<GetWindow>(control,92);
    CWnd* inner=getter(control);
    if(inner && inner->m_hWnd)impl__UnsubclassWindow_CWnd__QEAAPEAUHWND____XZ(getter(control));
}
BOOL CMFCControlContainer::ReSubclassControl(HWND window,WORD id,CWnd& replacement) {
    if(!window)return FALSE;
    for(INT_PTR i=0;i<m_arSubclassedCtrls.GetSize();++i) {
        auto* old=static_cast<CWnd*>(m_arSubclassedCtrls[i]);
        if(!old || old->m_hWnd!=window)continue;
        if(!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(old,CWnd::GetThisClass()) || !old->m_hWnd)return FALSE;
        DWORD size=0;BYTE* data=nullptr;GetControlData(id,size,data);
        m_arSubclassedCtrls[i]=nullptr;PreUnsubclassControl(old);
        impl__UnsubclassWindow_CWnd__QEAAPEAUHWND____XZ(old);delete old;
        if(!impl__SubclassWindow_CWnd__QEAAHPEAUHWND_____Z(&replacement,window)) {impl__AfxThrowNotSupportedException__YAXXZ();return FALSE;}
        if(size)::SendMessageA(replacement.m_hWnd,0x37c,size,reinterpret_cast<LPARAM>(data));
        return TRUE;
    }
    return FALSE;
}
CWnd* CMFCControlContainer::CreateDlgControl(const wchar_t* name) {return impl__CreateDlgControl_CMFCControlContainer__IEAAPEAVCWnd__PEB_W_Z(this,name);}
BOOL CMFCControlContainer::SubclassDlgControls() {
    for(HWND child=::GetWindow(m_pWnd->m_hWnd,GW_CHILD);child;child=::GetWindow(child,GW_HWNDNEXT)) {
        wchar_t name[1024]{};::GetClassNameW(child,name,1024);
        CWnd* control=CreateDlgControl(name);
        if(control) {m_arSubclassedCtrls.Add(control);impl__SubclassWindow_CWnd__QEAAHPEAUHWND_____Z(control,child);}
    }
    return TRUE;
}
int __stdcall CMFCControlContainer::UTF8ToString(const char* source,CString& result,int size) {
    int count=::MultiByteToWideChar(CP_UTF8,0,source,size,nullptr,0);if(!count)return 0;
    auto* out=result.GetBuffer(count);
    ::MultiByteToWideChar(CP_UTF8,0,source,size,out,count);out[count]=L'\0';result.ReleaseBuffer(-1);return count;
}
void OpenMfcDeleteControlContainer(CMFCControlContainer* container) {delete container;}
// Symbol: ?CreateDlgControl@CMFCControlContainer@@IEAAPEAVCWnd@@PEB_W@Z
extern "C" CWnd* MS_ABI impl__CreateDlgControl_CMFCControlContainer__IEAAPEAVCWnd__PEB_W_Z(
    void* pThis, const wchar_t* lpszClassName)
{
    if (pThis == nullptr || !lpszClassName) return nullptr;
    for (const auto& control : controlNames) {
        if (!std::wcscmp(lpszClassName, control.name)) return control.create();
    }
    return nullptr;
}

// Symbol: ??0CMFCControlContainer@@QEAA@PEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CMFCControlContainer__QEAA_PEAVCWnd___Z(void* self,CWnd* parent) {return new(self) CMFCControlContainer(parent);}
// Symbol: ??1CMFCControlContainer@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCControlContainer__UEAA_XZ(CMFCControlContainer* self) {self->CMFCControlContainer::~CMFCControlContainer();}
// Symbol: ?FreeSubclassedControls@CMFCControlContainer@@QEAAXXZ
extern "C" void MS_ABI impl__FreeSubclassedControls_CMFCControlContainer__QEAAXXZ(CMFCControlContainer* self) {self->FreeSubclassedControls();}
// Symbol: ?ClearControlData@CMFCControlContainer@@QEAAXXZ
extern "C" void MS_ABI impl__ClearControlData_CMFCControlContainer__QEAAXXZ(CMFCControlContainer* self) {self->ClearControlData();}
// Symbol: ?GetControlData@CMFCControlContainer@@QEAAHGAEAKAEAPEAE@Z
extern "C" BOOL MS_ABI impl__GetControlData_CMFCControlContainer__QEAAHGAEAKAEAPEAE_Z(CMFCControlContainer* self,WORD id,DWORD& size,BYTE*& data) {return self->GetControlData(id,size,data);}
// Symbol: ?SetControlData@CMFCControlContainer@@QEAAXGKPEAE@Z
extern "C" void MS_ABI impl__SetControlData_CMFCControlContainer__QEAAXGKPEAE_Z(CMFCControlContainer* self,WORD id,DWORD size,BYTE* data) {self->SetControlData(id,size,data);}
// Symbol: ?IsSubclassedFeaturePackControl@CMFCControlContainer@@QEAAHPEAUHWND__@@@Z
extern "C" BOOL MS_ABI impl__IsSubclassedFeaturePackControl_CMFCControlContainer__QEAAHPEAUHWND_____Z(CMFCControlContainer* self,HWND window) {return self->IsSubclassedFeaturePackControl(window);}
// Symbol: ?PreUnsubclassControl@CMFCControlContainer@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__PreUnsubclassControl_CMFCControlContainer__IEAAXPEAVCWnd___Z(CMFCControlContainer* self,CWnd* control) {
    // The protected helper is reached through a layout-identical access class.
    struct Access:CMFCControlContainer {using CMFCControlContainer::PreUnsubclassControl;};
    static_cast<Access*>(self)->PreUnsubclassControl(control);
}
// Symbol: ?ReSubclassControl@CMFCControlContainer@@QEAAHPEAUHWND__@@GAEAVCWnd@@@Z
extern "C" BOOL MS_ABI impl__ReSubclassControl_CMFCControlContainer__QEAAHPEAUHWND____GAEAVCWnd___Z(CMFCControlContainer* self,HWND window,WORD id,CWnd& control) {return self->ReSubclassControl(window,id,control);}
// Symbol: ?SubclassDlgControls@CMFCControlContainer@@QEAAHXZ
extern "C" BOOL MS_ABI impl__SubclassDlgControls_CMFCControlContainer__QEAAHXZ(CMFCControlContainer* self) {return self->SubclassDlgControls();}
// Symbol: ?UTF8ToString@CMFCControlContainer@@SAHPEBDAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@H@Z
extern "C" int MS_ABI impl__UTF8ToString_CMFCControlContainer__SAHPEBDAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__H_Z(const char* source,CString& result,int size) {return CMFCControlContainer::UTF8ToString(source,result,size);}
