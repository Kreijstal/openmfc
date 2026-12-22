#include "detail/CCheckListBoxSupport.h"

#include <algorithm>
#include <uxtheme.h>
#include <vssym32.h>
#include <vector>
#include "detail/MessageMapEntries.h"

namespace checklist = openmfc::detail::checklist;

OPENMFC_BEGIN_MESSAGE_MAP(CCheckListBox, CWnd)
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_KEYDOWN()
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONDBLCLK()
    ON_MESSAGE(WM_SETFONT, &CCheckListBox::OnSetFont)
    ON_MESSAGE(LB_ADDSTRING, &CCheckListBox::OnLBAddString)
    ON_MESSAGE(LB_INSERTSTRING, &CCheckListBox::OnLBInsertString)
    ON_MESSAGE(LB_DELETESTRING, &CCheckListBox::OnDeleteString)
    ON_MESSAGE(LB_RESETCONTENT, &CCheckListBox::OnResetContent)
    ON_MESSAGE(LB_FINDSTRING, &CCheckListBox::OnLBFindString)
    ON_MESSAGE(LB_FINDSTRINGEXACT, &CCheckListBox::OnLBFindStringExact)
    ON_MESSAGE(LB_SELECTSTRING, &CCheckListBox::OnLBSelectString)
    ON_MESSAGE(LB_GETITEMDATA, &CCheckListBox::OnLBGetItemData)
    ON_MESSAGE(LB_SETITEMDATA, &CCheckListBox::OnLBSetItemData)
    ON_MESSAGE(LB_GETTEXT, &CCheckListBox::OnLBGetText)
    ON_MESSAGE(LB_SETITEMHEIGHT, &CCheckListBox::OnLBSetItemHeight)
END_MESSAGE_MAP()

BOOL CCheckListBox::Create(DWORD style, const RECT& rect, CWnd* parent, UINT id) {
    if (!(style & LBS_OWNERDRAWVARIABLE)) style |= LBS_OWNERDRAWFIXED;
    if (!CListBox::Create(style, rect, parent, id)) return FALSE;
    if (style & LBS_OWNERDRAWFIXED) OnLBSetItemHeight(0, 0);
    return TRUE;
}

CCheckListBox::~CCheckListBox() {
    if (m_hWnd) DestroyWindow();
    checklist::Clear(*this);
}

int CCheckListBox::OnCreate(CREATESTRUCTW*) {
    if (Default() == -1) return -1;
    if (GetStyle() & LBS_OWNERDRAWFIXED) OnLBSetItemHeight(0, 0);
    return 0;
}

void CCheckListBox::PreSubclassWindow() {
    CWnd::PreSubclassWindow();
    if (GetStyle() & LBS_OWNERDRAWFIXED)
        ::SendMessageW(m_hWnd, LB_SETITEMHEIGHT, 0, CalcMinimumItemHeight());
}

void CCheckListBox::OnDestroy() {
    OnResetContent(0, 0);
    CWnd::OnDestroy();
}

int CCheckListBox::CalcMinimumItemHeight() {
    if (!m_cyText && m_hWnd) {
        HDC dc = ::GetDC(m_hWnd);
        if (dc) {
            HFONT font = reinterpret_cast<HFONT>(::SendMessageW(m_hWnd, WM_GETFONT, 0, 0));
            auto old = font ? ::SelectObject(dc, font) : nullptr;
            TEXTMETRICW metrics{};
            if (::GetTextMetricsW(dc, &metrics)) m_cyText = metrics.tmHeight;
            if (old) ::SelectObject(dc, old);
            ::ReleaseDC(m_hWnd, dc);
        }
    }
    return (std::max)(m_cyText, ::GetSystemMetrics(SM_CYMENUCHECK) + 1);
}

LRESULT CCheckListBox::OnSetFont(WPARAM wp, LPARAM lp) {
    auto result = DefWindowProcW(WM_SETFONT, wp, lp);
    m_cyText = 0;
    if (GetStyle() & LBS_OWNERDRAWFIXED) OnLBSetItemHeight(0, 0);
    return result;
}

LRESULT CCheckListBox::OnLBSetItemHeight(WPARAM wp, LPARAM lp) {
    return DefWindowProcW(LB_SETITEMHEIGHT, wp, (std::max)(CalcMinimumItemHeight(), int(LOWORD(lp))));
}

LRESULT CCheckListBox::OnLBAddString(WPARAM wp, LPARAM lp) {
    return checklist::Add(*this, LB_ADDSTRING, wp, lp);
}

LRESULT CCheckListBox::OnLBInsertString(WPARAM wp, LPARAM lp) {
    return checklist::Add(*this, LB_INSERTSTRING, wp, lp);
}

LRESULT CCheckListBox::OnDeleteString(WPARAM index, LPARAM lp) {
    auto value = DefWindowProcW(LB_GETITEMDATA, index, 0);
    auto result = DefWindowProcW(LB_DELETESTRING, index, lp);
    if (result != LB_ERR) checklist::Forget(*this, value);
    return result;
}

LRESULT CCheckListBox::OnResetContent(WPARAM wp, LPARAM lp) {
    auto result = DefWindowProcW(LB_RESETCONTENT, wp, lp);
    checklist::Clear(*this);
    return result;
}

LRESULT CCheckListBox::OnLBFindString(WPARAM wp, LPARAM lp) {
    return checklist::Find(*this, LB_FINDSTRING, wp, lp);
}

LRESULT CCheckListBox::OnLBFindStringExact(WPARAM wp, LPARAM lp) {
    return checklist::Find(*this, LB_FINDSTRINGEXACT, wp, lp);
}

LRESULT CCheckListBox::OnLBSelectString(WPARAM wp, LPARAM lp) {
    return checklist::Find(*this, LB_SELECTSTRING, wp, lp);
}

LRESULT CCheckListBox::OnLBGetItemData(WPARAM index, LPARAM lp) {
    return checklist::UserData(*this, DefWindowProcW(LB_GETITEMDATA, index, lp));
}

LRESULT CCheckListBox::OnLBSetItemData(WPARAM index, LPARAM value) {
    auto* entry = checklist::At(*this, static_cast<int>(index), true);
    if (!entry) return LB_ERR;
    entry->userData = value;
    return 0;
}

LRESULT CCheckListBox::OnLBGetText(WPARAM index, LPARAM lp) {
    if (checklist::HasStrings(*this)) return DefWindowProcW(LB_GETTEXT, index, lp);
    if (!lp || index >= static_cast<WPARAM>(GetCount())) return LB_ERR;
    *reinterpret_cast<DWORD_PTR*>(lp) = OnLBGetItemData(index, 0);
    return sizeof(DWORD_PTR);
}

void CCheckListBox::SetCheck(int index, int check) {
    if (check == BST_INDETERMINATE && m_nStyle != BS_3STATE && m_nStyle != BS_AUTO3STATE)
        return;
    if (auto* item = checklist::At(*this, index, true)) {
        item->check = check;
        InvalidateCheck(index);
        ::NotifyWinEvent(EVENT_OBJECT_STATECHANGE, m_hWnd, OBJID_CLIENT, index + 1);
    }
}

int CCheckListBox::GetCheck(int index) {
    auto* item = checklist::At(*this, index);
    return item ? item->check : BST_UNCHECKED;
}

void CCheckListBox::Enable(int index, BOOL enable) {
    if (auto* item = checklist::At(*this, index, true)) {
        item->enabled = enable;
        InvalidateItem(index);
    }
}

BOOL CCheckListBox::IsEnabled(int index) {
    auto* item = checklist::At(*this, index);
    return !item || item->enabled;
}

void CCheckListBox::SetSelectionCheck(int check) {
    for (int i = 0, n = GetCount(); i < n; ++i)
        if (DefWindowProcW(LB_GETSEL, i, 0) > 0 && IsEnabled(i)) SetCheck(i, check);
}

namespace {
CRect CheckArea(CCheckListBox& box, const RECT& bounds, int width, int height) {
    CRect area(bounds);
    area.right = area.left + width + 2;
    const int top = bounds.top + (std::max)(0L, (bounds.bottom - bounds.top - height) / 2);
    return box.OnGetCheckPosition(area, CRect(area.left + 1, top, area.left + 1 + width, top + height));
}

CRect CheckArea(CCheckListBox& box, const RECT& bounds) {
    return CheckArea(box, bounds, ::GetSystemMetrics(SM_CXMENUCHECK), ::GetSystemMetrics(SM_CYMENUCHECK));
}
}

void CCheckListBox::InvalidateCheck(int index) {
    RECT item{};
    if (m_hWnd && DefWindowProcW(LB_GETITEMRECT, index, reinterpret_cast<LPARAM>(&item)) != LB_ERR)
        ::InvalidateRect(m_hWnd, CheckArea(*this, item), TRUE);
}

void CCheckListBox::InvalidateItem(int index) {
    RECT item{};
    if (m_hWnd && DefWindowProcW(LB_GETITEMRECT, index, reinterpret_cast<LPARAM>(&item)) != LB_ERR)
        ::InvalidateRect(m_hWnd, &item, TRUE);
}

int CCheckListBox::CheckFromPoint(CPoint point, BOOL& hit) {
    hit = FALSE;
    auto item = DefWindowProcW(LB_ITEMFROMPOINT, 0, MAKELPARAM(point.x, point.y));
    if (HIWORD(item)) return LB_ERR;
    int index = LOWORD(item);
    RECT bounds{};
    if (DefWindowProcW(LB_GETITEMRECT, index, reinterpret_cast<LPARAM>(&bounds)) == LB_ERR ||
        !::PtInRect(&bounds, point)) return LB_ERR;
    hit = CheckArea(*this, bounds).PtInRect(point);
    return index;
}

void CCheckListBox::OnKeyDown(UINT key, UINT repeat, UINT flags) {
    if (key == VK_SPACE && m_nStyle != BS_CHECKBOX && m_nStyle != BS_3STATE) {
        int index = static_cast<int>(DefWindowProcW(LB_GETCARETINDEX, 0, 0));
        if (index >= 0 && index < GetCount()) checklist::Toggle(*this, index);
        return;
    }
    DefWindowProcW(WM_KEYDOWN, key, MAKELPARAM(repeat, flags));
}

void CCheckListBox::OnLButtonDown(UINT flags, CPoint point) {
    BOOL check;
    int index = CheckFromPoint(point, check);
    if (check && IsEnabled(index)) checklist::Toggle(*this, index);
    if (m_hWnd) DefWindowProcW(WM_LBUTTONDOWN, flags, MAKELPARAM(point.x, point.y));
}

void CCheckListBox::OnLButtonDblClk(UINT flags, CPoint point) {
    BOOL check;
    int index = CheckFromPoint(point, check);
    if (check && IsEnabled(index)) checklist::Toggle(*this, index);
    else DefWindowProcW(WM_LBUTTONDBLCLK, flags, MAKELPARAM(point.x, point.y));
}

void CCheckListBox::DrawItem(DRAWITEMSTRUCT* item) {
    if (!item || !item->hDC || item->itemID == UINT(-1)) return;
    const bool disabled = (item->itemState & ODS_DISABLED) || !IsEnabled(item->itemID);
    const bool selected = (item->itemState & ODS_SELECTED) && !disabled;
    auto dc = item->hDC;
    ::FillRect(dc, &item->rcItem, ::GetSysColorBrush(selected ? COLOR_HIGHLIGHT : COLOR_WINDOW));
    if (checklist::HasStrings(*this)) {
        auto count = DefWindowProcW(LB_GETTEXTLEN, item->itemID, 0);
        if (count > 0) {
            std::vector<wchar_t> text(count + 1);
            DefWindowProcW(LB_GETTEXT, item->itemID, reinterpret_cast<LPARAM>(text.data()));
            int saved = ::SaveDC(dc);
            ::SetTextColor(dc, ::GetSysColor(disabled ? COLOR_GRAYTEXT :
                                           selected ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));
            ::SetBkMode(dc, TRANSPARENT);
            ::DrawTextW(dc, text.data(), -1, &item->rcItem, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
            if (saved) ::RestoreDC(dc, saved);
        }
    }
    if (item->itemState & ODS_FOCUS) ::DrawFocusRect(dc, &item->rcItem);
}

void CCheckListBox::MeasureItem(MEASUREITEMSTRUCT* item) {
    if (item) item->itemHeight = CalcMinimumItemHeight();
}

bool CCheckListBox::PreDrawItemThemed(CDC* dc, DRAWITEMSTRUCT& item, int check, int height) {
    if (!dc || !::IsAppThemed()) return false;
    HTHEME theme = ::OpenThemeData(m_hWnd, L"Button");
    if (!theme) return false;
    int state = check == 2 ? CBS_MIXEDNORMAL : check ? CBS_CHECKEDNORMAL : CBS_UNCHECKEDNORMAL;
    if (item.itemState & ODS_DISABLED) state += CBS_UNCHECKEDDISABLED - CBS_UNCHECKEDNORMAL;
    SIZE size{};
    bool done = false;
    if (SUCCEEDED(::GetThemePartSize(theme, dc->m_hDC, BP_CHECKBOX, state, nullptr, TS_TRUE, &size))) {
        RECT bounds = item.rcItem;
        bounds.bottom = bounds.top + height;
        CRect box = CheckArea(*this, bounds, size.cx, size.cy);
        done = SUCCEEDED(::DrawThemeBackground(theme, dc->m_hDC, BP_CHECKBOX, state, box, nullptr));
        if (done) item.rcItem.left += size.cx + 3;
    }
    ::CloseThemeData(theme);
    return done;
}

void CCheckListBox::PreDrawItemNonThemed(CDC* dc, DRAWITEMSTRUCT& item, int check, int height) {
    if (!dc) return;
    RECT bounds = item.rcItem;
    bounds.bottom = bounds.top + height;
    CRect box = CheckArea(*this, bounds);
    UINT state = check == 2 ? DFCS_BUTTON3STATE : DFCS_BUTTONCHECK;
    if (check) state |= DFCS_CHECKED;
    if (item.itemState & ODS_DISABLED) state |= DFCS_INACTIVE;
    ::DrawFrameControl(dc->m_hDC, box, DFC_BUTTON, state);
    item.rcItem.left += box.Width() + 3;
}

void CCheckListBox::PreDrawItem(DRAWITEMSTRUCT* source) {
    if (!source || !source->hDC || source->itemID == UINT(-1)) return;
    DRAWITEMSTRUCT item = *source;
    int index = static_cast<int>(item.itemID);
    if (!IsEnabled(index)) item.itemState |= ODS_DISABLED;
    const int height = item.rcItem.bottom - item.rcItem.top;
    const int state = GetCheck(index);
    CDC dc;
    dc.m_hDC = dc.m_hAttribDC = item.hDC;
    ::FillRect(item.hDC, &item.rcItem, ::GetSysColorBrush(COLOR_WINDOW));
    if (!PreDrawItemThemed(&dc, item, state, height))
        PreDrawItemNonThemed(&dc, item, state, height);
    dc.m_hDC = dc.m_hAttribDC = nullptr;
    item.itemData = checklist::UserData(*this, item.itemData);
    DrawItem(&item);
}

int CCheckListBox::PreCompareItem(COMPAREITEMSTRUCT* source) {
    COMPAREITEMSTRUCT item = *source;
    item.itemData1 = checklist::UserData(*this, item.itemData1);
    item.itemData2 = checklist::UserData(*this, item.itemData2);
    return CompareItem(&item);
}

void CCheckListBox::PreDeleteItem(DELETEITEMSTRUCT* source) {
    DELETEITEMSTRUCT item = *source;
    item.itemData = checklist::UserData(*this, item.itemData);
    DeleteItem(&item);
}

void CCheckListBox::PreMeasureItem(MEASUREITEMSTRUCT* item) {
    auto data = item->itemData;
    item->itemData = checklist::UserData(*this, data);
    MeasureItem(item);
    item->itemData = data;
    item->itemHeight = (std::max)(item->itemHeight, static_cast<UINT>(CalcMinimumItemHeight()));
}

BOOL CCheckListBox::OnChildNotify(UINT message, WPARAM wp, LPARAM lp, LRESULT* result) {
    switch (message) {
    case WM_DRAWITEM:
        if (lp) PreDrawItem(reinterpret_cast<DRAWITEMSTRUCT*>(lp));
        break;
    case WM_MEASUREITEM:
        if (lp) PreMeasureItem(reinterpret_cast<MEASUREITEMSTRUCT*>(lp));
        break;
    case WM_COMPAREITEM:
        if (lp && result) *result = PreCompareItem(reinterpret_cast<COMPAREITEMSTRUCT*>(lp));
        break;
    case WM_DELETEITEM:
        if (lp) PreDeleteItem(reinterpret_cast<DELETEITEMSTRUCT*>(lp));
        break;
    default:
        return CListBox::OnChildNotify(message, wp, lp, result);
    }
    return TRUE;
}

HRESULT CCheckListBox::get_accRole(VARIANT child, VARIANT* role) {
    if (!role) return E_POINTER;
    if (child.vt != VT_I4 || child.lVal < 1 || child.lVal > GetCount()) return CWnd::get_accRole(child, role);
    role->vt = VT_I4;
    role->lVal = ROLE_SYSTEM_CHECKBUTTON;
    return S_OK;
}

HRESULT CCheckListBox::get_accState(VARIANT child, VARIANT* state) {
    if (!state) return E_POINTER;
    auto result = CWnd::get_accState(child, state);
    if (result == S_OK && state->vt == VT_I4 && child.vt == VT_I4 && child.lVal > 0) {
        int check = GetCheck(child.lVal - 1);
        if (check == BST_CHECKED) state->lVal |= STATE_SYSTEM_CHECKED;
        if (check == BST_INDETERMINATE) state->lVal |= STATE_SYSTEM_MIXED;
    }
    return result;
}

HRESULT CCheckListBox::get_accDefaultAction(VARIANT child, BSTR* text) {
    if (!text) return E_POINTER;
    if (child.vt != VT_I4 || child.lVal < 1 || child.lVal > GetCount())
        return CWnd::get_accDefaultAction(child, text);
    int check = GetCheck(child.lVal - 1);
    const wchar_t* name = !check ? L"Check" :
        check == BST_CHECKED && (m_nStyle == BS_3STATE || m_nStyle == BS_AUTO3STATE) ? L"Mixed" : L"Uncheck";
    *text = ::SysAllocString(name);
    return *text ? S_OK : E_OUTOFMEMORY;
}

HRESULT CCheckListBox::accDoDefaultAction(VARIANT child) {
    if (child.vt != VT_I4 || child.lVal < 1 || child.lVal > GetCount())
        return CWnd::accDoDefaultAction(child);
    checklist::Toggle(*this, child.lVal - 1);
    return S_OK;
}

// SDK export adapters
// Symbol: ?Create@CCheckListBox@@UEAAHKAEBUtagRECT@@PEAVCWnd@@I@Z
extern "C" BOOL MS_ABI impl__Create_CCheckListBox__UEAAHKAEBUtagRECT__PEAVCWnd__I_Z(
    CCheckListBox* self, DWORD style, const RECT& rect, CWnd* parent, UINT id) {
    return self->CCheckListBox::Create(style, rect, parent, id);
}
// Symbol: ?SetCheck@CCheckListBox@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetCheck_CCheckListBox__QEAAXHH_Z(CCheckListBox* self, int index, int check) {
    self->CCheckListBox::SetCheck(index, check);
}
// Symbol: ?GetCheck@CCheckListBox@@QEAAHH@Z
extern "C" int MS_ABI impl__GetCheck_CCheckListBox__QEAAHH_Z(CCheckListBox* self, int index) {
    return self->CCheckListBox::GetCheck(index);
}
// Symbol: ?Enable@CCheckListBox@@QEAAXHH@Z
extern "C" void MS_ABI impl__Enable_CCheckListBox__QEAAXHH_Z(CCheckListBox* self, int index, BOOL enable) {
    self->CCheckListBox::Enable(index, enable);
}
// Symbol: ?IsEnabled@CCheckListBox@@QEAAHH@Z
extern "C" BOOL MS_ABI impl__IsEnabled_CCheckListBox__QEAAHH_Z(CCheckListBox* self, int index) {
    return self->CCheckListBox::IsEnabled(index);
}
// Symbol: ?SetSelectionCheck@CCheckListBox@@IEAAXH@Z
extern "C" void MS_ABI impl__SetSelectionCheck_CCheckListBox__IEAAXH_Z(CCheckListBox* self, int check) {
    self->CCheckListBox::SetSelectionCheck(check);
}
// Symbol: ?SetCheckStyle@CCheckListBox@@QEAAXI@Z
extern "C" void MS_ABI impl__SetCheckStyle_CCheckListBox__QEAAXI_Z(CCheckListBox* self, UINT style) {
    self->CCheckListBox::SetCheckStyle(style);
}
// Symbol: ?accDoDefaultAction@CCheckListBox@@MEAAJUtagVARIANT@@@Z
extern "C" HRESULT MS_ABI impl__accDoDefaultAction_CCheckListBox__MEAAJUtagVARIANT___Z(
    CCheckListBox* self, VARIANT child) {
    return self->CCheckListBox::accDoDefaultAction(child);
}
// Symbol: ?get_accState@CCheckListBox@@MEAAJUtagVARIANT@@PEAU2@@Z
extern "C" HRESULT MS_ABI impl__get_accState_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z(
    CCheckListBox* self, VARIANT child, VARIANT* state) {
    return self->CCheckListBox::get_accState(child, state);
}
// Symbol: ?get_accRole@CCheckListBox@@MEAAJUtagVARIANT@@PEAU2@@Z
extern "C" HRESULT MS_ABI impl__get_accRole_CCheckListBox__MEAAJUtagVARIANT__PEAU2__Z(
    CCheckListBox* self, VARIANT child, VARIANT* role) {
    return self->CCheckListBox::get_accRole(child, role);
}
// Symbol: ?get_accDefaultAction@CCheckListBox@@MEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" HRESULT MS_ABI impl__get_accDefaultAction_CCheckListBox__MEAAJUtagVARIANT__PEAPEA_W_Z(
    CCheckListBox* self, VARIANT child, BSTR* text) {
    return self->CCheckListBox::get_accDefaultAction(child, text);
}
// Symbol: ?CalcMinimumItemHeight@CCheckListBox@@IEAAHXZ
extern "C" int MS_ABI impl__CalcMinimumItemHeight_CCheckListBox__IEAAHXZ(CCheckListBox* self) {
    return self->CCheckListBox::CalcMinimumItemHeight();
}
// Symbol: ?CheckFromPoint@CCheckListBox@@IEAAHVCPoint@@AEAH@Z
extern "C" int MS_ABI impl__CheckFromPoint_CCheckListBox__IEAAHVCPoint__AEAH_Z(
    CCheckListBox* self, CPoint point, BOOL& hit) {
    return self->CCheckListBox::CheckFromPoint(point, hit);
}
// Symbol: ?DrawItem@CCheckListBox@@UEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__DrawItem_CCheckListBox__UEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CCheckListBox* self, DRAWITEMSTRUCT* draw) {
    self->CCheckListBox::DrawItem(draw);
}
// Symbol: ?MeasureItem@CCheckListBox@@UEAAXPEAUtagMEASUREITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__MeasureItem_CCheckListBox__UEAAXPEAUtagMEASUREITEMSTRUCT___Z(
    CCheckListBox* self, MEASUREITEMSTRUCT* measure) {
    self->CCheckListBox::MeasureItem(measure);
}
// Symbol: ?GetMessageMap@CCheckListBox@@MEBAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CCheckListBox__MEBAPEBUAFX_MSGMAP__XZ(const CCheckListBox* self) {
    return CCheckListBox::GetThisMessageMap();
}
// Symbol: ?GetThisMessageMap@CCheckListBox@@KAPEBUAFX_MSGMAP@@XZ
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CCheckListBox__KAPEBUAFX_MSGMAP__XZ() {
    return CCheckListBox::GetThisMessageMap();
}
// Symbol: ?GetRuntimeClass@CCheckListBox@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CCheckListBox__UEBAPEAUCRuntimeClass__XZ(
    const CCheckListBox* self) {
    return CCheckListBox::GetThisClass();
}
// Symbol: ?GetThisClass@CCheckListBox@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CCheckListBox__SAPEAUCRuntimeClass__XZ() {
    return CCheckListBox::GetThisClass();
}
// Symbol: ?InvalidateCheck@CCheckListBox@@IEAAXH@Z
extern "C" void MS_ABI impl__InvalidateCheck_CCheckListBox__IEAAXH_Z(CCheckListBox* self, int index) {
    self->CCheckListBox::InvalidateCheck(index);
}
// Symbol: ?InvalidateItem@CCheckListBox@@IEAAXH@Z
extern "C" void MS_ABI impl__InvalidateItem_CCheckListBox__IEAAXH_Z(CCheckListBox* self, int index) {
    self->CCheckListBox::InvalidateItem(index);
}
// Symbol: ?OnChildNotify@CCheckListBox@@MEAAHI_K_JPEA_J@Z
extern "C" BOOL MS_ABI impl__OnChildNotify_CCheckListBox__MEAAHI_K_JPEA_J_Z(
    CCheckListBox* self, UINT message, WPARAM wp, LPARAM lp, LRESULT* result) {
    return self->CCheckListBox::OnChildNotify(message, wp, lp, result);
}
// Symbol: ?OnCreate@CCheckListBox@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CCheckListBox__IEAAHPEAUtagCREATESTRUCTW___Z(
    CCheckListBox* self, CREATESTRUCTW* create) {
    return self->CCheckListBox::OnCreate(create);
}
// Symbol: ?OnGetCheckPosition@CCheckListBox@@UEAA?AVCRect@@V2@0@Z
extern "C" CRect* MS_ABI impl__OnGetCheckPosition_CCheckListBox__UEAA_AVCRect__V2_0_Z(
    CCheckListBox* self, CRect* out, CRect item, CRect check) {
    *out = self->CCheckListBox::OnGetCheckPosition(item, check);
    return out;
}
// Symbol: ?OnKeyDown@CCheckListBox@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CCheckListBox__IEAAXIII_Z(
    CCheckListBox* self, UINT key, UINT repeat, UINT flags) {
    self->CCheckListBox::OnKeyDown(key, repeat, flags);
}
// Symbol: ?OnLBAddString@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBAddString_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* self, WPARAM wp, LPARAM lp) {
    return self->CCheckListBox::OnLBAddString(wp, lp);
}
// Symbol: ?OnLBFindString@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBFindString_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* self, WPARAM wp, LPARAM lp) {
    return self->CCheckListBox::OnLBFindString(wp, lp);
}
// Symbol: ?OnLBFindStringExact@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBFindStringExact_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* self, WPARAM wp, LPARAM lp) {
    return self->CCheckListBox::OnLBFindStringExact(wp, lp);
}
// Symbol: ?OnLBGetItemData@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBGetItemData_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* self, WPARAM wp, LPARAM lp) {
    return self->CCheckListBox::OnLBGetItemData(wp, lp);
}
// Symbol: ?OnLBGetText@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBGetText_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* self, WPARAM wp, LPARAM lp) {
    return self->CCheckListBox::OnLBGetText(wp, lp);
}
// Symbol: ?OnLBInsertString@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBInsertString_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* self, WPARAM wp, LPARAM lp) {
    return self->CCheckListBox::OnLBInsertString(wp, lp);
}
// Symbol: ?OnLBSelectString@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBSelectString_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* self, WPARAM wp, LPARAM lp) {
    return self->CCheckListBox::OnLBSelectString(wp, lp);
}
// Symbol: ?OnLBSetItemData@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBSetItemData_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* self, WPARAM wp, LPARAM lp) {
    return self->CCheckListBox::OnLBSetItemData(wp, lp);
}
// Symbol: ?OnLBSetItemHeight@CCheckListBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBSetItemHeight_CCheckListBox__IEAA_J_K_J_Z(
    CCheckListBox* self, WPARAM wp, LPARAM lp) {
    return self->CCheckListBox::OnLBSetItemHeight(wp, lp);
}
// Symbol: ?OnLButtonDown@CCheckListBox@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CCheckListBox__IEAAXIVCPoint___Z(
    CCheckListBox* self, UINT flags, CPoint point) {
    self->CCheckListBox::OnLButtonDown(flags, point);
}
// Symbol: ?OnLButtonDblClk@CCheckListBox@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CCheckListBox__IEAAXIVCPoint___Z(
    CCheckListBox* self, UINT flags, CPoint point) {
    self->CCheckListBox::OnLButtonDblClk(flags, point);
}
// Symbol: ?OnSetFont@CCheckListBox@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CCheckListBox__IEAAXPEAVCFont__H_Z(
    CCheckListBox* self, CFont* font, BOOL redraw) {
    self->OnSetFont(reinterpret_cast<WPARAM>(font ? font->GetSafeHandle() : nullptr), redraw);
}
// Symbol: ?PreCompareItem@CCheckListBox@@IEAAHPEAUtagCOMPAREITEMSTRUCT@@@Z
extern "C" int MS_ABI impl__PreCompareItem_CCheckListBox__IEAAHPEAUtagCOMPAREITEMSTRUCT___Z(
    CCheckListBox* self, COMPAREITEMSTRUCT* item) {
    return self->CCheckListBox::PreCompareItem(item);
}
// Symbol: ?PreDeleteItem@CCheckListBox@@IEAAXPEAUtagDELETEITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__PreDeleteItem_CCheckListBox__IEAAXPEAUtagDELETEITEMSTRUCT___Z(
    CCheckListBox* self, DELETEITEMSTRUCT* item) {
    self->CCheckListBox::PreDeleteItem(item);
}
// Symbol: ?PreDrawItem@CCheckListBox@@IEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__PreDrawItem_CCheckListBox__IEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CCheckListBox* self, DRAWITEMSTRUCT* item) {
    self->CCheckListBox::PreDrawItem(item);
}
// Symbol: ?PreDrawItemHelper@CCheckListBox@@IEAAXPEAUtagDRAWITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__PreDrawItemHelper_CCheckListBox__IEAAXPEAUtagDRAWITEMSTRUCT___Z(
    CCheckListBox* self, DRAWITEMSTRUCT* item) {
    self->PreDrawItem(item);
}
// Symbol: ?PreDrawItemNonThemed@CCheckListBox@@IEAAXPEAVCDC@@AEAUtagDRAWITEMSTRUCT@@HH@Z
extern "C" void MS_ABI impl__PreDrawItemNonThemed_CCheckListBox__IEAAXPEAVCDC__AEAUtagDRAWITEMSTRUCT__HH_Z(
    CCheckListBox* self, CDC* dc, DRAWITEMSTRUCT& item, int check, int height) {
    self->CCheckListBox::PreDrawItemNonThemed(dc, item, check, height);
}
// Symbol: ?PreDrawItemThemed@CCheckListBox@@IEAA_NPEAVCDC@@AEAUtagDRAWITEMSTRUCT@@HH@Z
extern "C" bool MS_ABI impl__PreDrawItemThemed_CCheckListBox__IEAA_NPEAVCDC__AEAUtagDRAWITEMSTRUCT__HH_Z(
    CCheckListBox* self, CDC* dc, DRAWITEMSTRUCT& item, int check, int height) {
    return self->CCheckListBox::PreDrawItemThemed(dc, item, check, height);
}
// Symbol: ?PreMeasureItem@CCheckListBox@@IEAAXPEAUtagMEASUREITEMSTRUCT@@@Z
extern "C" void MS_ABI impl__PreMeasureItem_CCheckListBox__IEAAXPEAUtagMEASUREITEMSTRUCT___Z(
    CCheckListBox* self, MEASUREITEMSTRUCT* item) {
    self->CCheckListBox::PreMeasureItem(item);
}
