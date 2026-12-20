#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCColorButtonSupport.h"
#include "detail/MfccoreSupport.h"

extern "C" UINT impl__AFX_WM_GETDOCUMENTCOLORS__3IA;
extern "C" void* MS_ABI impl__GetCmdMgr__YAPEAVCCommandManager__XZ();
extern "C" int MS_ABI impl__GetCmdImage_CCommandManager__QEBAHIH_Z(const void*, UINT, BOOL);
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z(
    CMFCToolBarMenuButton*, CDC*, const CRect*, BOOL);

namespace colors = openmfc::detail::colors;

CMFCColorMenuButton::CMFCColorMenuButton() { Initialize(); }

CMFCColorMenuButton::CMFCColorMenuButton(UINT id, const wchar_t* text, CPalette* palette)
    : CMFCToolBarMenuButton(id, nullptr, -1, text, FALSE) {
    m_bDrawDownArrow = TRUE;
    Initialize();
    m_iImage = impl__GetCmdImage_CCommandManager__QEBAHIH_Z(impl__GetCmdMgr__YAPEAVCCommandManager__XZ(), id, FALSE);
    colors::LoadColors(palette, m_Colors);
    m_Color = colors::CommandColor(id);
}

void CMFCColorMenuButton::Initialize() {
    m_Color = CLR_INVALID;
    m_colorAutomatic = 0;
    m_nColumns = m_nVertDockColumns = m_nHorzDockRows = -1;
    m_bIsAutomaticButton = m_bIsOtherButton = m_bIsDocumentColors = FALSE;
    m_bStdColorDlg = FALSE;
    m_strAutomaticButtonLabel.Empty();
    m_strOtherButtonLabel.Empty();
    m_strDocumentColorsLabel.Empty();
}

void CMFCColorMenuButton::CopyFrom(const CMFCToolBarButton& source) {
    if (&source == this) return;
    CMFCToolBarMenuButton::CopyFrom(source);
    if (!source.IsKindOf(&classCMFCColorMenuButton)) return;
    const auto& from = static_cast<const CMFCColorMenuButton&>(source);
    m_Color = from.m_Color;
    m_colorAutomatic = from.m_colorAutomatic;
    m_Colors.Copy(from.m_Colors);
    colors::CreatePalette(m_Colors, m_Palette);
    m_nColumns = from.m_nColumns;
    m_nVertDockColumns = from.m_nVertDockColumns;
    m_nHorzDockRows = from.m_nHorzDockRows;
    m_bIsAutomaticButton = from.m_bIsAutomaticButton;
    m_bIsOtherButton = from.m_bIsOtherButton;
    m_bIsDocumentColors = from.m_bIsDocumentColors;
    m_strAutomaticButtonLabel = from.m_strAutomaticButtonLabel;
    m_strOtherButtonLabel = from.m_strOtherButtonLabel;
    m_strDocumentColorsLabel = from.m_strDocumentColorsLabel;
    m_bStdColorDlg = from.m_bStdColorDlg;
}

void CMFCColorMenuButton::SetColor(COLORREF color, BOOL notify) {
    m_Color = color;
    colors::SetCommandColor(m_nID, color);
    colors::Invalidate(m_pWndParent);
    if (!notify) return;
    for (auto& pair : g_toolBarStates) {
        for (auto* item : pair.second.buttons) {
            if (!item || item == this || item->m_nID != m_nID || !item->IsKindOf(&classCMFCColorMenuButton)) continue;
            auto* other = static_cast<CMFCColorMenuButton*>(item);
            other->m_Color = color;
            colors::Invalidate(other->m_pWndParent);
        }
    }
}

void CMFCColorMenuButton::EnableAutomaticButton(const wchar_t* label, COLORREF color, BOOL enable) {
    m_bIsAutomaticButton = enable;
    if (enable && label) {
        m_strAutomaticButtonLabel = label;
        m_colorAutomatic = color;
    }
}

void CMFCColorMenuButton::EnableOtherButton(const wchar_t* label, BOOL alternate, BOOL enable) {
    m_bIsOtherButton = enable;
    if (enable && label) {
        m_strOtherButtonLabel = label;
        m_bStdColorDlg = !alternate;
    }
}

void CMFCColorMenuButton::EnableDocumentColors(const wchar_t* label, BOOL enable) {
    m_bIsDocumentColors = enable;
    if (enable && label) m_strDocumentColorsLabel = label;
}

void CMFCColorMenuButton::EnableTearOff(UINT id, int vertical, int horizontal) {
    SetTearOff(id);
    m_nVertDockColumns = vertical;
    m_nHorzDockRows = horizontal;
}

void CMFCColorMenuButton::OnChangeParentWnd(CWnd* parent) {
    CMFCToolBarButton::OnChangeParentWnd(parent);
    m_Color = colors::CommandColor(m_nID);
    if (m_Colors.IsEmpty()) colors::LoadColors(nullptr, m_Colors);
    colors::CreatePalette(m_Colors, m_Palette);
}

CMFCPopupMenu* CMFCColorMenuButton::CreatePopupMenu() {
    CMFCColorBar::List docs;
    if (m_bIsDocumentColors && m_pWndParent && m_pWndParent->GetSafeHwnd()) {
        auto hwnd = ::GetAncestor(m_pWndParent->GetSafeHwnd(), GA_ROOT);
        ::SendMessageW(hwnd, impl__AFX_WM_GETDOCUMENTCOLORS__3IA, m_nID, reinterpret_cast<LPARAM>(&docs));
    }
    return new CMFCColorPopupMenu(*this, docs);
}

void CMFCColorMenuButton::OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images,
                                 BOOL horizontal, BOOL customize, BOOL hot, BOOL border, BOOL grayDisabled) {
    if (!dc || bounds.IsRectEmpty()) return;
    CMFCToolBarMenuButton::OnDraw(dc, bounds, images, horizontal, customize, hot, border, grayDisabled);
    CRect strip(bounds.left + 3, bounds.bottom - 7, bounds.right - 4, bounds.bottom - 2);
    if (horizontal && strip.Width() > 19) strip.right -= 11;
    auto color = m_Color == CLR_INVALID ? m_colorAutomatic : m_Color;
    if (grayDisabled && (m_nStyle & 0x40000)) color = ::GetSysColor(COLOR_BTNFACE);
    colors::DrawSwatch(dc->GetSafeHdc(), strip, color);
}

int CMFCColorMenuButton::OnDrawOnCustomizeList(CDC* dc, const CRect& bounds, BOOL selected) {
    int width = impl__OnDrawOnCustomizeList_CMFCToolBarMenuButton__UEAAHPEAVCDC__AEBVCRect__H_Z(this, dc, &bounds, selected);
    if (dc && width) {
        CRect strip(bounds.left + 3, bounds.bottom - 6, bounds.left + bounds.Height() - 3, bounds.bottom - 2);
        colors::DrawSwatch(dc->GetSafeHdc(), strip, m_Color == CLR_INVALID ? m_colorAutomatic : m_Color);
    }
    return width;
}

BOOL CMFCColorMenuButton::OpenColorDialog(COLORREF initial, COLORREF& result) {
    return colors::Choose(m_pWndParent ? m_pWndParent->GetSafeHwnd() : nullptr, initial, result, m_bStdColorDlg);
}

void CMFCColorMenuButton::Serialize(CArchive& archive) {
    CMFCToolBarMenuButton::Serialize(archive);
    m_Colors.Serialize(archive);
    if (archive.IsStoring()) {
        archive << m_nColumns << m_nVertDockColumns << m_nHorzDockRows
                << m_bIsAutomaticButton << m_bIsOtherButton << m_bIsDocumentColors
                << m_strAutomaticButtonLabel << m_strOtherButtonLabel << m_strDocumentColorsLabel
                << m_colorAutomatic << m_bStdColorDlg;
    } else {
        archive >> m_nColumns >> m_nVertDockColumns >> m_nHorzDockRows
                >> m_bIsAutomaticButton >> m_bIsOtherButton >> m_bIsDocumentColors
                >> m_strAutomaticButtonLabel >> m_strOtherButtonLabel >> m_strDocumentColorsLabel
                >> m_colorAutomatic >> m_bStdColorDlg;
        m_Color = colors::CommandColor(m_nID);
        colors::CreatePalette(m_Colors, m_Palette);
    }
}

// SDK export adapters
// Symbol: ??0CMFCColorMenuButton@@QEAA@XZ
extern "C" CMFCColorMenuButton* MS_ABI impl___0CMFCColorMenuButton__QEAA_XZ(CMFCColorMenuButton* self) {
    return new (self) CMFCColorMenuButton();
}
// Symbol: ??1CMFCColorMenuButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCColorMenuButton__UEAA_XZ(CMFCColorMenuButton* self) {
    self->CMFCColorMenuButton::~CMFCColorMenuButton();
}
// Symbol: ?CreateObject@CMFCColorMenuButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCColorMenuButton__SAPEAVCObject__XZ() {
    return new CMFCColorMenuButton();
}
// Symbol: ??0CMFCColorMenuButton@@QEAA@IPEB_WPEAVCPalette@@@Z
extern "C" CMFCColorMenuButton* MS_ABI impl___0CMFCColorMenuButton__QEAA_IPEB_WPEAVCPalette___Z(
    CMFCColorMenuButton* self, UINT id, const wchar_t* text, CPalette* palette) {
    return new (self) CMFCColorMenuButton(id, text, palette);
}
// Symbol: ?EnableAutomaticButton@CMFCColorMenuButton@@QEAAXPEB_WKH@Z
extern "C" void MS_ABI impl__EnableAutomaticButton_CMFCColorMenuButton__QEAAXPEB_WKH_Z(
    CMFCColorMenuButton* self, const wchar_t* label, COLORREF color, BOOL enable) {
    self->CMFCColorMenuButton::EnableAutomaticButton(label, color, enable);
}
// Symbol: ?EnableOtherButton@CMFCColorMenuButton@@QEAAXPEB_WHH@Z
extern "C" void MS_ABI impl__EnableOtherButton_CMFCColorMenuButton__QEAAXPEB_WHH_Z(
    CMFCColorMenuButton* self, const wchar_t* label, BOOL alternate, BOOL enable) {
    self->CMFCColorMenuButton::EnableOtherButton(label, alternate, enable);
}
// Symbol: ?EnableDocumentColors@CMFCColorMenuButton@@QEAAXPEB_WH@Z
extern "C" void MS_ABI impl__EnableDocumentColors_CMFCColorMenuButton__QEAAXPEB_WH_Z(
    CMFCColorMenuButton* self, const wchar_t* label, BOOL enable) {
    self->CMFCColorMenuButton::EnableDocumentColors(label, enable);
}
// Symbol: ?SetColor@CMFCColorMenuButton@@UEAAXKH@Z
extern "C" void MS_ABI impl__SetColor_CMFCColorMenuButton__UEAAXKH_Z(
    CMFCColorMenuButton* self, COLORREF color, BOOL notify) {
    self->CMFCColorMenuButton::SetColor(color, notify);
}
// Symbol: ?GetColorByCmdID@CMFCColorMenuButton@@SAKI@Z
extern "C" COLORREF MS_ABI impl__GetColorByCmdID_CMFCColorMenuButton__SAKI_Z(UINT id) {
    return colors::CommandColor(id);
}
// Symbol: ?SetColorName@CMFCColorMenuButton@@SAXKAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void MS_ABI impl__SetColorName_CMFCColorMenuButton__SAXKAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    COLORREF color, const CString& name) {
    colors::Name(color, name);
}
// Symbol: ?EnableTearOff@CMFCColorMenuButton@@QEAAXIHH@Z
extern "C" void MS_ABI impl__EnableTearOff_CMFCColorMenuButton__QEAAXIHH_Z(
    CMFCColorMenuButton* self, UINT id, int vertical, int horizontal) {
    self->CMFCColorMenuButton::EnableTearOff(id, vertical, horizontal);
}
// Symbol: ?Initialize@CMFCColorMenuButton@@IEAAXXZ
extern "C" void MS_ABI impl__Initialize_CMFCColorMenuButton__IEAAXXZ(CMFCColorMenuButton* self) {
    self->CMFCColorMenuButton::Initialize();
}
// Symbol: ?OnChangeParentWnd@CMFCColorMenuButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCColorMenuButton__UEAAXPEAVCWnd___Z(
    CMFCColorMenuButton* self, CWnd* parent) {
    self->CMFCColorMenuButton::OnChangeParentWnd(parent);
}
// Symbol: ?OnDraw@CMFCColorMenuButton@@MEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCColorMenuButton__MEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CMFCColorMenuButton* self, CDC* dc, const CRect& rect, CMFCToolBarImages* images, BOOL horizontal, BOOL customize, BOOL hot, BOOL border, BOOL gray) {
    self->CMFCColorMenuButton::OnDraw(dc, rect, images, horizontal, customize, hot, border, gray);
}
// Symbol: ?OnDrawOnCustomizeList@CMFCColorMenuButton@@MEAAHPEAVCDC@@AEBVCRect@@H@Z
extern "C" int MS_ABI impl__OnDrawOnCustomizeList_CMFCColorMenuButton__MEAAHPEAVCDC__AEBVCRect__H_Z(
    CMFCColorMenuButton* self, CDC* dc, const CRect& rect, BOOL selected) {
    return self->CMFCColorMenuButton::OnDrawOnCustomizeList(dc, rect, selected);
}
// Symbol: ?OpenColorDialog@CMFCColorMenuButton@@UEAAHKAEAK@Z
extern "C" BOOL MS_ABI impl__OpenColorDialog_CMFCColorMenuButton__UEAAHKAEAK_Z(
    CMFCColorMenuButton* self, COLORREF initial, COLORREF& result) {
    return self->CMFCColorMenuButton::OpenColorDialog(initial, result);
}
// Symbol: ?Serialize@CMFCColorMenuButton@@MEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMFCColorMenuButton__MEAAXAEAVCArchive___Z(
    CMFCColorMenuButton* self, CArchive& archive) {
    self->CMFCColorMenuButton::Serialize(archive);
}
// Symbol: ?CopyFrom@CMFCColorMenuButton@@MEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCColorMenuButton__MEAAXAEBVCMFCToolBarButton___Z(
    CMFCColorMenuButton* self, const CMFCToolBarButton& source) {
    self->CMFCColorMenuButton::CopyFrom(source);
}
// Symbol: ?CreatePopupMenu@CMFCColorMenuButton@@MEAAPEAVCMFCPopupMenu@@XZ
extern "C" CMFCPopupMenu* MS_ABI impl__CreatePopupMenu_CMFCColorMenuButton__MEAAPEAVCMFCPopupMenu__XZ(
    CMFCColorMenuButton* self) {
    return self->CMFCColorMenuButton::CreatePopupMenu();
}
