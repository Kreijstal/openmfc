// Toolbar overflow and quick customization. The list stores pointers owned by
// the toolbar. The popup owns independent copies of its items and submenus.
#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCCustomizeButtonSupport.h"
#include "detail/CMFCCustomizeMenuButtonSupport.h"
#include "detail/MfccoreSupport.h"

#include <commctrl.h>
#include <memory>
#include <new>
#include "detail/ClassTables.h"

using namespace openmfc::detail::cmfccustomizebutton;
using namespace openmfc::detail::cmfccustomizemenubutton;

extern "C" CRuntimeClass* impl__GetThisClass_CReBar__SAPEAUCRuntimeClass__XZ();
extern "C" int impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(
    const CMFCToolBar*, const CMFCToolBarButton*);
extern "C" CMFCToolBarButton* impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(
    CMFCToolBar*, int);
extern "C" void impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ(CMFCToolBarMenuButton*);
extern "C" void impl__FillInterior_CMFCToolBarButton__IEAAXPEAVCDC__AEBVCRect__HH_Z(
    void*, CDC*, const CRect*, BOOL, BOOL);
extern "C" CSize* impl__Size_CMenuImages__SA_AVCSize__XZ(CSize*);
extern "C" void impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
    CDC*, int, const CRect*, int, const CSize*);
extern "C" int impl__CanHandleSiblings_CMFCToolBar__QEAAHXZ(CMFCToolBar*);
extern "C" void impl__AddCommandUsage_CMFCToolBar__SAXI_Z(UINT);
extern "C" int impl__InvokeTool_CUserToolsManager__QEAAHI_Z(void*, UINT);
extern "C" void* impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
extern "C" std::int32_t impl__m_bLargeIcons_CMFCToolBar__1HA;
extern "C" std::int32_t impl__m_bIgnoreLargeIconsMode_CMFCCustomizeButton__2HA;
extern "C" std::int32_t impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern "C" std::int32_t impl__m_bAltCustomizeMode_CMFCToolBar__1HA;
extern "C" void* impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(unsigned int);

namespace {
CString Caption(UINT id, const wchar_t* fallback) {
    auto instance = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(id));
    wchar_t* value = nullptr;
    const int size = instance ? ::LoadStringW(instance, id, reinterpret_cast<LPWSTR>(&value), 0) : 0;
    return size > 0 ? CString(value, size) : CString(fallback);
}

CSize GlyphSize() {
    CSize size;
    impl__Size_CMenuImages__SA_AVCSize__XZ(&size);
    if (impl__m_bLargeIcons_CMFCToolBar__1HA && !impl__m_bIgnoreLargeIconsMode_CMFCCustomizeButton__2HA) {
        size.cx *= 2;
        size.cy *= 2;
    }
    return size;
}

void AppendToolbar(HMENU menu, CMFCToolBar& toolbar) {
    openmfc::detail::TearOffMenuHandle items(::CreatePopupMenu());
    if (!items) return;
    CString key;
    key.Format(L"%d", ::GetDlgCtrlID(toolbar.GetSafeHwnd()));
    if (!::AppendMenuW(items.get(), MF_STRING, UINT(-20), key.GetString())) return;
    wchar_t name[256]{};
    ::GetWindowTextW(toolbar.GetSafeHwnd(), name, _countof(name));
    CString title = name[0] ? CString(name) : Caption(0x3ee8, L"Toolbar");
    if (::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(items.get()), title.GetString()))
        items.release();
}
}

CZButton::~CZButton() {
    if (impl__m_pWndToolBar_CMFCCustomizeMenuButton__1PEAVCMFCToolBar__EA == m_pToolbar)
        impl__m_pWndToolBar_CMFCCustomizeMenuButton__1PEAVCMFCToolBar__EA = nullptr;
}

void CZButton::CopyFrom(const CMFCToolBarButton& source) {
    CMFCToolBarMenuButton::CopyFrom(source);
    if (!source.IsKindOf(impl__GetThisClass_CMFCCustomizeButton__SAPEAUCRuntimeClass__XZ())) return;
    const auto& original = static_cast<const CZButton&>(source);
    m_nCommandID = original.m_nCommandID;
    m_str138 = original.m_str138;
    m_bIsEmpty = original.m_bIsEmpty;
    m_bIsPipeStyle = original.m_bIsPipeStyle;
    m_bMenuRightAlign = original.m_bMenuRightAlign;
}

void CZButton::OnChangeParentWnd(CWnd* parent) {
    CMFCToolBarButton::OnChangeParentWnd(parent);
    m_pToolbar = parent && (parent->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) ||
                           parent->IsKindOf(impl__GetThisClass_CMFCToolBar__SAPEAUCRuntimeClass__XZ()))
        ? static_cast<CMFCToolBar*>(parent) : nullptr;
    m_bText = FALSE;
    m_bIsEmpty = FALSE;
    auto* host = parent ? static_cast<CWnd*>(CWnd::FromHandlePermanent(::GetParent(parent->GetSafeHwnd()))) : nullptr;
    m_bOnRebar = host && host->IsKindOf(impl__GetThisClass_CReBar__SAPEAUCRuntimeClass__XZ());
}

void CZButton::OnCancelMode() {
    impl__OnCancelMode_CMFCToolBarMenuButton__UEAAXXZ(this);
    if (m_pToolbar && (m_sizeExtra.cx || m_sizeExtra.cy)) {
        const int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(m_pToolbar, this);
        if (index >= 0) impl__InvalidateButton_CMFCToolBar__QEAAPEAVCMFCToolBarButton__H_Z(m_pToolbar, index);
    }
}

SIZE CZButton::OnCalculateSize(CDC*, const CSize& size, BOOL horizontal) {
    if (m_bIsEmpty) return {};
    if (m_strText.IsEmpty()) m_strText = Caption(0x4279, L"Toolbar Options");
    const auto glyph = GlyphSize();
    constexpr int margin = 2;  // CMFCVisualManager::GetToolBarCustomizeButtonMargin
    return horizontal ? SIZE{glyph.cx + 2 * margin, size.cy} : SIZE{size.cx, glyph.cy + 2 * margin};
}

void CZButton::OnDraw(CDC* dc, const CRect& bounds, CMFCToolBarImages*, BOOL horizontal,
                      BOOL customize, BOOL hot, BOOL border, BOOL) {
    if (!dc || !dc->GetSafeHdc() || bounds.IsRectEmpty()) return;
    m_bDefaultDraw = TRUE;
    impl__FillInterior_CMFCToolBarButton__IEAAXPEAVCDC__AEBVCRect__HH_Z(this, dc, &bounds, hot, customize);
    if (!m_bDefaultDraw) return;
    const auto size = GlyphSize();
    CRect arrow = bounds;
    CRect more = bounds;
    if (horizontal) {
        arrow.top = arrow.bottom - size.cy - 2;
        more.bottom = more.top + size.cy + 2;
    } else {
        arrow.right = arrow.left + size.cx + 2;
        more.left = more.right - size.cx - 2;
    }
    if (m_nStyle & 0x20000u) {
        arrow.OffsetRect(1, 1);
        more.OffsetRect(1, 1);
    }
    if (m_nCommandID > 0)
        impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
            dc, horizontal ? 0 : 9, &arrow, 0, &size);
    if (!m_invisibleButtons.IsEmpty())
        impl__Draw_CMenuImages__SAXPEAVCDC__W4IMAGES_IDS_1_AEBVCRect__W4IMAGE_STATE_1_AEBVCSize___Z(
            dc, horizontal ? 11 : 8, &more, 0, &size);
    if (border && (hot || (m_nStyle & 0x30000u))) {
        RECT frame = *static_cast<const RECT*>(bounds);
        ::DrawEdge(dc->GetSafeHdc(), &frame, (m_nStyle & 0x30000u) ? BDR_SUNKENOUTER : BDR_RAISEDINNER, BF_RECT);
    }
}

CMFCPopupMenu* CZButton::CreatePopupMenu() {
    if (!m_pToolbar || impl__m_bCustomizeMode_CMFCToolBar__1HA || impl__m_bAltCustomizeMode_CMFCToolBar__1HA)
        return nullptr;
    auto popup = std::make_unique<CMFCPopupMenu>();
    bool separator = false;
    auto pos = m_invisibleButtons.GetHeadPosition();
    while (pos != CObList::POSITION(nullptr)) {
        auto* button = static_cast<CMFCToolBarButton*>(m_invisibleButtons.GetNext(pos));
        if (!button) continue;
        if (button->m_nStyle & TBSTYLE_SEP) {
            separator = popup->GetMenuItemCount() > 0;
            continue;
        }
        if (separator) popup->InsertSeparator();
        separator = false;
        if (button->IsKindOf(RUNTIME_CLASS(CMFCToolBarMenuButton))) {
            popup->InsertItem(*static_cast<CMFCToolBarMenuButton*>(button));
        } else {
            CMFCToolBarMenuButton item(button->m_nID, nullptr, button->GetImage(), button->m_strText, button->m_bUserButton);
            item.m_iImage = button->m_iImage;
            item.m_iUserImage = button->m_iUserImage;
            item.m_nStyle = button->m_nStyle;
            if (button->ExportToMenuButton(item)) popup->InsertItem(item);
        }
    }
    if (m_nCommandID > 0) {
        if (popup->GetMenuItemCount()) popup->InsertSeparator();
        if (m_pToolbar->m_bQuickCustomize) {
            openmfc::detail::TearOffMenuHandle groups(::CreatePopupMenu());
            if (!groups) return nullptr;
            AppendToolbar(groups.get(), *m_pToolbar);
            auto* sibling = m_pToolbar->m_pBrotherToolBar;
            if (sibling && m_pToolbar->m_bHasBrother && impl__CanHandleSiblings_CMFCToolBar__QEAAHXZ(m_pToolbar)) {
                AppendToolbar(groups.get(), *sibling);
                const bool together = sibling->m_pParentDockBar == m_pToolbar->m_pParentDockBar;
                auto label = together ? Caption(0x4284, L"Show Buttons on Two Rows")
                                      : Caption(0x4283, L"Show Buttons on One Row");
                CZMenuButton toggle(UINT(-20), nullptr, -1, label, FALSE);
                toggle.m_bBrothersBtn = TRUE;
                impl__m_pWndToolBar_CMFCCustomizeMenuButton__1PEAVCMFCToolBar__EA = m_pToolbar;
                popup->InsertItem(toggle);
            }
            ::AppendMenuW(groups.get(), MF_SEPARATOR, 0, nullptr);
            ::AppendMenuW(groups.get(), MF_STRING, m_nCommandID, m_str138.GetString());
            CString title = Caption(0x427a, L"Add or Remove Buttons");
            CMFCToolBarMenuButton add(UINT(-1), nullptr, -1, title.GetString(), FALSE);
            add.CreateFromMenu(groups.get());
            popup->InsertItem(add);
        } else {
            CMFCToolBarMenuButton command(m_nCommandID, nullptr, -1, m_str138.GetString(), FALSE);
            popup->InsertItem(command);
        }
    }
    return popup.release();
}

BOOL CZButton::InvokeCommand(CMFCPopupMenuBar* menu, const CMFCToolBarButton* item) {
    if (!m_pToolbar || !menu || !item) return FALSE;
    int index = impl__ButtonToIndex_CMFCToolBar__QEBAHPEBVCMFCToolBarButton___Z(menu, item);
    if (index < 0 || m_invisibleButtons.IsEmpty()) return FALSE;
    auto* first = static_cast<CMFCToolBarButton*>(m_invisibleButtons.GetHead());
    if (first && (first->m_nStyle & TBSTYLE_SEP)) ++index;
    if (index >= m_invisibleButtons.GetCount()) return FALSE;
    auto* button = static_cast<CMFCToolBarButton*>(m_invisibleButtons.GetAt(m_invisibleButtons.FindIndex(index)));
    if (!button) return FALSE;
    const UINT command = button->m_nID;
    if (command && command != UINT(-1)) {
        impl__AddCommandUsage_CMFCToolBar__SAXI_Z(command);
        if (button->OnClickUp()) return TRUE;
        auto* tools = impl__afxUserToolsManager__3PEAVCUserToolsManager__EA;
        if (tools && impl__InvokeTool_CUserToolsManager__QEAAHI_Z(tools, command)) return TRUE;
        HWND owner = m_pToolbar->m_hWndOwner;
        if (!owner) owner = ::GetParent(m_pToolbar->GetSafeHwnd());
        if (owner) ::PostMessageW(owner, WM_COMMAND, command, 0);
    }
    return TRUE;
}

// Symbol: ?CommonInit@CMFCCustomizeButton@@IEAAXXZ
extern "C" void MS_ABI impl__CommonInit_CMFCCustomizeButton__IEAAXXZ(CZButton* self) {
    if (!self) return;
    self->m_nCommandID = 0;
    self->m_sizeExtra = CSize(0, 0);
    self->m_pToolbar = nullptr;
    self->m_bIsEmpty = self->m_bOnRebar = FALSE;
    self->m_bDefaultDraw = self->m_bIsPipeStyle = self->m_bMenuRightAlign = TRUE;
}

// Symbol: ?CopyFrom@CMFCCustomizeButton@@UEAAXAEBVCMFCToolBarButton@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCCustomizeButton__UEAAXAEBVCMFCToolBarButton___Z(
    CZButton* self, const CMFCToolBarButton& src) {
    if (self) self->CZButton::CopyFrom(src);
}

// Symbol: ?CreateObject@CMFCCustomizeButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCCustomizeButton__SAPEAVCObject__XZ() {
    return new CZButton;
}

// Symbol: ?CreatePopupMenu@CMFCCustomizeButton@@UEAAPEAVCMFCPopupMenu@@XZ
extern "C" CMFCPopupMenu* MS_ABI impl__CreatePopupMenu_CMFCCustomizeButton__UEAAPEAVCMFCPopupMenu__XZ(CZButton* self) {
    return self ? self->CZButton::CreatePopupMenu() : nullptr;
}

// Symbol: ?InvokeCommand@CMFCCustomizeButton@@UEAAHPEAVCMFCPopupMenuBar@@PEBVCMFCToolBarButton@@@Z
extern "C" BOOL MS_ABI impl__InvokeCommand_CMFCCustomizeButton__UEAAHPEAVCMFCPopupMenuBar__PEBVCMFCToolBarButton___Z(
    CZButton* self, CMFCPopupMenuBar* menu, const CMFCToolBarButton* item) {
    return self && self->CZButton::InvokeCommand(menu, item);
}

// Symbol: ?OnCalculateSize@CMFCCustomizeButton@@UEAA?AUtagSIZE@@PEAVCDC@@AEBVCSize@@H@Z
extern "C" SIZE* MS_ABI impl__OnCalculateSize_CMFCCustomizeButton__UEAA_AUtagSIZE__PEAVCDC__AEBVCSize__H_Z(
    CZButton* self, SIZE* result, CDC* dc, const CSize* size, BOOL horizontal) {
    if (result) *result = self && size ? self->CZButton::OnCalculateSize(dc, *size, horizontal) : SIZE{};
    return result;
}

// Symbol: ?OnCancelMode@CMFCCustomizeButton@@UEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCCustomizeButton__UEAAXXZ(CZButton* self) {
    if (self) self->CZButton::OnCancelMode();
}

// Symbol: ?OnChangeParentWnd@CMFCCustomizeButton@@UEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCCustomizeButton__UEAAXPEAVCWnd___Z(
    CZButton* self, CWnd* parent) {
    if (self) self->CZButton::OnChangeParentWnd(parent);
}

// Symbol: ?OnDraw@CMFCCustomizeButton@@UEAAXPEAVCDC@@AEBVCRect@@PEAVCMFCToolBarImages@@HHHHH@Z
extern "C" void MS_ABI impl__OnDraw_CMFCCustomizeButton__UEAAXPEAVCDC__AEBVCRect__PEAVCMFCToolBarImages__HHHHH_Z(
    CZButton* self, CDC* dc, const CRect* bounds, CMFCToolBarImages* images, BOOL horizontal,
    BOOL customize, BOOL hot, BOOL border, BOOL gray) {
    if (self && bounds) self->CZButton::OnDraw(dc, *bounds, images, horizontal, customize, hot, border, gray);
}

// Symbol: ??1CMFCCustomizeButton@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCCustomizeButton__UEAA_XZ(CZButton* self) {
    if (self) self->CZButton::~CZButton();
}

// Symbol: ??0CMFCCustomizeButton@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCCustomizeButton__QEAA_XZ(void* storage) {
    const openmfc::detail::tables::InstallOnReturn installTable(storage, openmfc::detail::tables::of::CMFCCustomizeButton);
    return storage ? ::new(storage) CZButton : nullptr;
}

// Symbol: ??0CMFCCustomizeButton@@QEAA@HAEBV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" void* MS_ABI impl___0CMFCCustomizeButton__QEAA_HAEBV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* storage, int command, const CString* text) {
    const openmfc::detail::tables::InstallOnReturn installTable(storage, openmfc::detail::tables::of::CMFCCustomizeButton);
    return storage ? ::new(storage) CZButton(command, text ? *text : CString()) : nullptr;
}
