// CMFCCustomizeMenuButton — OpenMFC implementation.
#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCCustomizeMenuButtonSupport.h"
#include "detail/MfccoreSupport.h"

#include <algorithm>
#include <new>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

using namespace openmfc::detail::cmfccustomizemenubutton;

static_assert(offsetof(CZMenuButton, m_uiIndex) == 0x128, "retail customize button m_uiIndex");
static_assert(offsetof(CZMenuButton, m_bShow) == 0x12c, "retail customize button m_bShow");
static_assert(offsetof(CZMenuButton, bSeparator) == 0x130, "retail customize button bSeparator");
static_assert(offsetof(CZMenuButton, m_bExist) == 0x134, "retail customize button m_bExist");
static_assert(offsetof(CZMenuButton, m_bAddSpr) == 0x138, "retail customize button m_bAddSpr");
static_assert(offsetof(CZMenuButton, m_bIsEnabled) == 0x13c, "retail customize button m_bIsEnabled");
static_assert(offsetof(CZMenuButton, m_bBrothersBtn) == 0x140, "retail customize button m_bBrothersBtn");
static_assert(sizeof(CZMenuButton) == 0x148);

// Symbol: ?m_mapPresentIDs@CMFCCustomizeMenuButton@@2V?$CMap@IIHH@@A
extern "C" openmfc::detail::ButtonIndexMap impl__m_mapPresentIDs_CMFCCustomizeMenuButton__2V__CMap_IIHH__A{};

extern "C" int MS_ABI impl__InsertButton_CMFCToolBar__UEAAHAEBVCMFCToolBarButton___J_Z(
    CMFCToolBar*, const CMFCToolBarButton*, INT_PTR);
extern "C" int MS_ABI impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z(CMFCToolBar*, INT_PTR);
extern "C" void MS_ABI impl__SetOneRowWithSibling_CMFCToolBar__QEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__SetTwoRowsWithSibling_CMFCToolBar__QEAAXXZ(CMFCToolBar*);
extern "C" int MS_ABI impl__IsUserDefined_CMFCToolBar__QEBAHXZ(const CMFCToolBar*);
extern "C" void MS_ABI impl__RedrawCustomizeButton_CMFCToolBar__IEAAXXZ(CMFCToolBar*);
extern "C" void MS_ABI impl__UpdateCustomizeButton_CMFCCustomizeMenuButton__IEAAXXZ(void*);
extern "C" UINT impl__AFX_WM_RESETRPROMPT__3IA;
extern "C" void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(unsigned int);

namespace {
CMFCToolBar* CurrentToolbar() {
    auto* bar = static_cast<CMFCToolBar*>(impl__m_pWndToolBar_CMFCCustomizeMenuButton__1PEAVCMFCToolBar__EA);
    return g_toolBarStates.count(bar) ? bar : nullptr;
}
}

CZMenuButton::CZMenuButton(UINT id, HMENU menu, int image, const wchar_t* text, BOOL user)
    : CMFCToolBarMenuButton(id, menu, image, text, user) {}

void CZMenuButton::CopyFrom(const CMFCToolBarButton& src) {
    CMFCToolBarMenuButton::CopyFrom(src);
    if (!src.IsKindOf(GetRuntimeClass())) return;
    const auto& source = static_cast<const CZMenuButton&>(src);
    m_uiIndex = source.m_uiIndex;
    m_bShow = source.m_bShow;
    bSeparator = source.bSeparator;
    m_bExist = source.m_bExist;
    m_bAddSpr = source.m_bAddSpr;
    m_bIsEnabled = source.m_bIsEnabled;
    m_bBrothersBtn = source.m_bBrothersBtn;
}

CString CZMenuButton::CommandText(HMENU menu, UINT command) {
    CString text;
    if (!menu) return text;
    const int count = ::GetMenuItemCount(menu);
    for (int i = 0; i < count; ++i) {
        const UINT id = ::GetMenuItemID(menu, i);
        if (id == command) {
            int length = ::GetMenuStringW(menu, i, nullptr, 0, MF_BYPOSITION);
            ::GetMenuStringW(menu, i, text.GetBuffer(length + 1), length + 1, MF_BYPOSITION);
            text.ReleaseBuffer();
            return text;
        }
        if (id == UINT(-1)) {
            text = CommandText(::GetSubMenu(menu, i), command);
            if (!text.IsEmpty()) return text;
        }
    }
    return text;
}

SIZE CZMenuButton::OnCalculateSize(CDC* dc, const CSize& size, BOOL horizontal) {
    if (bSeparator) return SIZE{0, 4};
    if (m_bBrothersBtn) return CMFCToolBarMenuButton::OnCalculateSize(dc, size, horizontal);
    if (m_strText.IsEmpty()) {
        auto* toolbar = CurrentToolbar();
        auto* frame = toolbar ? toolbar->GetParentFrame() : nullptr;
        if (frame) m_strText = CommandText(::GetMenu(frame->m_hWnd), m_nID);
        if (m_strText.IsEmpty()) {
            auto module = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(m_nID));
            wchar_t* resource = nullptr;
            int length = module ? ::LoadStringW(module, m_nID, reinterpret_cast<LPWSTR>(&resource), 0) : 0;
            if (length > 0) {
                m_strText.SetString(resource, length);
                const int split = m_strText.Find(L'\n');
                if (split >= 0) m_strText = m_strText.Mid(split + 1);
            }
        }
        m_bText = !m_strText.IsEmpty();
    }
    SIZE result = CMFCToolBarMenuButton::OnCalculateSize(dc, size, horizontal);
    if (dc && dc->GetSafeHdc()) {
        RECT label{};
        ::DrawTextW(dc->GetSafeHdc(), m_strText, -1, &label, DT_CALCRECT | DT_SINGLELINE | DT_EXPANDTABS);
        result.cx = (std::max)(result.cx, label.right + 2 * ::GetSystemMetrics(SM_CXMENUCHECK) + 10);
    }
    result.cx += ::GetSystemMetrics(SM_CXMENUCHECK) + 4;
    result.cy += 2;
    return result;
}

void CZMenuButton::DrawCheckBox(CDC* dc, const CRect& rect, BOOL hot) const {
    HDC hdc = dc ? dc->GetSafeHdc() : nullptr;
    if (!hdc || rect.IsRectEmpty()) return;
    RECT box = *static_cast<const RECT*>(rect);
    UINT state = DFCS_BUTTONCHECK;
    if (m_bShow) state |= DFCS_CHECKED;
    if (hot) state |= DFCS_HOT;
    if (!m_bIsEnabled) state |= DFCS_INACTIVE;
    ::DrawFrameControl(hdc, &box, DFC_BUTTON, state);
}

void CZMenuButton::OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages* images, BOOL horizontal,
                         BOOL customize, BOOL hot, BOOL border, BOOL gray) {
    if (!dc || !dc->GetSafeHdc()) return;
    if (bSeparator) {
        RECT edge = *static_cast<const RECT*>(bounds);
        edge.top = (edge.top + edge.bottom) / 2;
        ::DrawEdge(dc->GetSafeHdc(), &edge, EDGE_ETCHED, BF_TOP);
        return;
    }
    CRect label = bounds;
    if (!m_bBrothersBtn && m_uiIndex != 0x4278) {
        const int check = (std::min)(bounds.Height(), ::GetSystemMetrics(SM_CXMENUCHECK));
        const int top = bounds.top + (bounds.Height() - check) / 2;
        CRect box(bounds.left + 2, top, bounds.left + check + 2, top + check);
        DrawCheckBox(dc, box, hot);
        label.left += check + 4;
    }
    CMFCToolBarMenuButton::OnDraw(dc, label, images, horizontal, customize, hot, border, gray);
}

void CZMenuButton::SetItemIndex(UINT index, BOOL exists, BOOL separator) {
    m_uiIndex = index;
    m_bExist = exists;
    m_bAddSpr = separator;
    auto* toolbar = CurrentToolbar();
    m_bShow = FALSE;
    if (index == 0x4278) {
        if (toolbar && impl__IsUserDefined_CMFCToolBar__QEBAHXZ(toolbar)) m_bIsEnabled = FALSE;
    } else if (toolbar && exists && !bSeparator) {
        if (auto* button = toolbar->GetButton(static_cast<int>(index))) m_bShow = button->m_bVisible;
    }
}

BOOL CZMenuButton::OnClickMenuItem() {
    auto* toolbar = CurrentToolbar();
    if (!toolbar || !m_bIsEnabled || bSeparator) return TRUE;
    if (m_bBrothersBtn) {
        if (toolbar->m_pBrotherToolBar && toolbar->m_pParentDockBar == toolbar->m_pBrotherToolBar->m_pParentDockBar)
            impl__SetTwoRowsWithSibling_CMFCToolBar__QEAAXXZ(toolbar);
        else impl__SetOneRowWithSibling_CMFCToolBar__QEAAXXZ(toolbar);
        return FALSE;
    }
    if (m_uiIndex == 0x4278) {
        ::PostMessageW(toolbar->m_hWnd, impl__AFX_WM_RESETRPROMPT__3IA, 0, 0);
        return FALSE;
    }
    if (m_bExist) {
        auto* button = toolbar->GetButton(static_cast<int>(m_uiIndex));
        if (!button) return FALSE;
        m_bShow = button->m_bVisible = !button->m_bVisible;
        if (auto* next = toolbar->GetButton(static_cast<int>(m_uiIndex + 1)); next && (next->m_nStyle & TBSTYLE_SEP))
            next->m_bVisible = m_bShow;
        if (toolbar->m_hWnd)
            ::SendMessageW(toolbar->m_hWnd, TB_HIDEBUTTON, button->m_nID, MAKELPARAM(!m_bShow, 0));
    } else {
        auto& defaults = toolbar->m_OrigResetButtons;
        if (m_uiIndex >= defaults.GetCount()) return FALSE;
        auto* original = static_cast<CMFCToolBarButton*>(defaults.GetAt(defaults.FindIndex(m_uiIndex)));
        if (!original) return FALSE;
        const int pos = m_uiIndex < toolbar->GetCount() ? static_cast<int>(m_uiIndex) : -1;
        const int inserted = openmfc::detail::Virtual<211>(impl__InsertButton_CMFCToolBar__UEAAHAEBVCMFCToolBarButton___J_Z)(toolbar, original, pos);
        if (inserted < 0) return FALSE;
        auto* parent = m_pWndParent;
        if (parent && parent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenuBar)))
            parent = g_toolBarStates[static_cast<CMFCToolBar*>(parent)].parent;
        auto* popup = parent && parent->IsKindOf(RUNTIME_CLASS(CMFCPopupMenu))
            ? static_cast<CMFCPopupMenu*>(parent) : nullptr;
        if (popup) {
            for (int i = 0; i < popup->GetMenuItemCount(); ++i) {
                auto* item = AsCustomizeItem(popup->GetMenuItem(i));
                if (item && item != this && item->m_uiIndex != 0x4278 && item->m_bExist &&
                        item->m_uiIndex >= static_cast<UINT>(inserted)) ++item->m_uiIndex;
            }
        }
        m_uiIndex = static_cast<UINT>(inserted);
        if (m_bAddSpr) openmfc::detail::Virtual<212>(impl__InsertSeparator_CMFCToolBar__UEAAH_J_Z)(toolbar, inserted + 1);
        m_bExist = m_bShow = TRUE;
        PresentCommands().Add(static_cast<int>(original->m_nID), TRUE);
    }
    if (m_bShow) m_nStyle |= 0x10000u;
    else m_nStyle &= ~0x10000u;
    toolbar->AdjustLayout();
    impl__UpdateCustomizeButton_CMFCCustomizeMenuButton__IEAAXXZ(this);
    if (m_pWndParent && m_pWndParent->m_hWnd) ::InvalidateRect(m_pWndParent->m_hWnd, nullptr, FALSE);
    return TRUE;
}

// Symbol: ?CopyFrom@CMFCCustomizeMenuButton@@MEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCCustomizeMenuButton__MEAAXAEBVCMFCToolBarButton___Z(
    void* pThis, const CMFCToolBarButton& src)
{
    if (pThis) static_cast<CZMenuButton*>(pThis)->CZMenuButton::CopyFrom(src);
}
// Symbol: ?CreateObject@CMFCCustomizeMenuButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCCustomizeMenuButton__SAPEAVCObject__XZ(void)
{
    return new (std::nothrow) CZMenuButton;
}
// Symbol: ?DrawCheckBox@CMFCCustomizeMenuButton@@MEAAXPEAVCDC@@AEBVCRect@@H@Z
extern "C" void MS_ABI impl__DrawCheckBox_CMFCCustomizeMenuButton__MEAAXPEAVCDC__AEBVCRect__H_Z(
    void* pThis, CDC* dc, const CRect* rect, int hot)
{
    if (pThis && rect) static_cast<CZMenuButton*>(pThis)->CZMenuButton::DrawCheckBox(dc, *rect, hot);
}
// Symbol: ?IsCommandExist@CMFCCustomizeMenuButton@@SAHI@Z
extern "C" int MS_ABI impl__IsCommandExist_CMFCCustomizeMenuButton__SAHI_Z(
    unsigned int nID)
{
    return PresentCommands().Lookup(static_cast<int>(nID)) != -1;
}
// Symbol: ?OnCalculateSize@CMFCCustomizeMenuButton@@MEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCCustomizeMenuButton__MEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    void* pThis, SIZE* pRet, CDC* dc, const CSize* size, int horizontal)
{
    if (pRet) *pRet = pThis && size ? static_cast<CZMenuButton*>(pThis)->CZMenuButton::OnCalculateSize(dc, *size, horizontal)
                                     : SIZE{};
    return pRet;
}
// Symbol: ?OnClickMenuItem@CMFCCustomizeMenuButton@@MEAAHXZ
extern "C" int MS_ABI impl__OnClickMenuItem_CMFCCustomizeMenuButton__MEAAHXZ(
    void* pThis)
{
    return pThis && static_cast<CZMenuButton*>(pThis)->CZMenuButton::OnClickMenuItem();
}
// Symbol: ??0CMFCCustomizeMenuButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCCustomizeMenuButton__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCCustomizeMenuButton);
    return pThis ? ::new(pThis) CZMenuButton : nullptr;
}
// Symbol: ??0CMFCCustomizeMenuButton@@QEAA@IPEAUHMENU__@@HPEB_WH@Z
extern "C" void* MS_ABI impl___0CMFCCustomizeMenuButton__QEAA_IPEAUHMENU____HPEB_WH_Z(
    void* pThis, unsigned int uiID, HMENU hMenu, int image,
    const wchar_t* text, int userButton) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCCustomizeMenuButton);
    return pThis ? ::new(pThis) CZMenuButton(uiID, hMenu, image, text, userButton) : nullptr;
}
// Symbol: ??1CMFCCustomizeMenuButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCCustomizeMenuButton__UEAA_XZ(void* pThis) {
    if (pThis) static_cast<CZMenuButton*>(pThis)->CZMenuButton::~CZMenuButton();
}

// Symbol: ?OnDraw@CMFCCustomizeMenuButton@@MEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCCustomizeMenuButton__MEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    void* pThis, void* pDC, const CRect* pRect, void* pImages,
    int bHorz, int bCustomizeMode, int bHighlight, int bDrawBorder, int bGrayDisabledButtons)
{
    if (pThis && pRect) static_cast<CZMenuButton*>(pThis)->CZMenuButton::OnDraw(
        static_cast<CDC*>(pDC), *pRect, static_cast<CMFCToolBarImages*>(pImages),
        bHorz, bCustomizeMode, bHighlight, bDrawBorder, bGrayDisabledButtons);
}

// Symbol: ?SearchCommandText@CMFCCustomizeMenuButton@@IEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@PEAVCMenu@@I@Z
extern "C" void* MS_ABI impl__SearchCommandText_CMFCCustomizeMenuButton__IEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEAVCMenu__I_Z(
    void* pThis, void* pRet, CMenu* pMenu, unsigned int commandID)
{
    (void)pThis;
    if (!pRet) return nullptr;
    return ::new(pRet) CString(CZMenuButton::CommandText(pMenu ? pMenu->m_hMenu : nullptr, commandID));
}

// Symbol: ?SetItemIndex@CMFCCustomizeMenuButton@@QEAAXIHH@Z
extern "C" void MS_ABI impl__SetItemIndex_CMFCCustomizeMenuButton__QEAAXIHH_Z(
    void* pThis, unsigned int uiIndex, int bExist, int bAddSeparator)
{
    if (pThis) static_cast<CZMenuButton*>(pThis)->SetItemIndex(uiIndex, bExist, bAddSeparator);
}

// Symbol: ?UpdateCustomizeButton@CMFCCustomizeMenuButton@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateCustomizeButton_CMFCCustomizeMenuButton__IEAAXXZ(void* pThis) {
    (void)pThis;
    auto* toolbar = CurrentToolbar();
    if (!toolbar) return;
    if (HWND parent = ::GetParent(toolbar->m_hWnd))
        ::RedrawWindow(parent, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME | RDW_ERASE);
    impl__RedrawCustomizeButton_CMFCToolBar__IEAAXXZ(toolbar);
}
