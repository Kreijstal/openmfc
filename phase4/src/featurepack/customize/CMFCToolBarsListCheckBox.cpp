#define OPENMFC_APPCORE_IMPL
#include "detail/CMFCToolBarsListCheckBox.h"
#include <new>
#include "detail/MessageMapEntries.h"

#define MS_ABI AFXAPI

OPENMFC_BEGIN_MESSAGE_MAP(CMFCToolBarsListCheckBox, CCheckListBox)
    ON_WM_LBUTTONDOWN()
    ON_WM_LBUTTONDBLCLK()
    ON_WM_KEYDOWN()
    ON_MESSAGE(LB_ADDSTRING, &CMFCToolBarsListCheckBox::OnLBAddString)
    ON_MESSAGE(LB_INSERTSTRING, &CMFCToolBarsListCheckBox::OnLBInsertString)
    ON_MESSAGE(LB_RESETCONTENT, &CMFCToolBarsListCheckBox::OnLBResetContent)
    ON_MESSAGE(LB_DELETESTRING, &CMFCToolBarsListCheckBox::OnLBDeleteString)
END_MESSAGE_MAP()

CMFCToolBarsListCheckBox::~CMFCToolBarsListCheckBox() {
    if (m_hWnd) DestroyWindow();
}

void CMFCToolBarsListCheckBox::EnableCheck(int index, BOOL enable) {
    m_arCheckData.SetAt(index, enable);
}

BOOL CMFCToolBarsListCheckBox::IsCheckEnabled(int index) const {
    return m_arCheckData.GetAt(index);
}

void CMFCToolBarsListCheckBox::OnKeyDown(UINT key, UINT repeat, UINT flags) {
    if (key == VK_SPACE) {
        int index = static_cast<int>(DefWindowProcW(LB_GETCARETINDEX, 0, 0));
        if (index >= 0 && index < m_arCheckData.GetSize() && !IsCheckEnabled(index)) {
            ::MessageBeep(UINT(-1));
            return;
        }
    }
    CCheckListBox::OnKeyDown(key, repeat, flags);
}

void CMFCToolBarsListCheckBox::OnLButtonDown(UINT flags, CPoint point) {
    ::SetFocus(m_hWnd);
    BOOL check;
    int index = CheckFromPoint(point, check);
    if (check && index >= 0 && !IsCheckEnabled(index)) {
        ::MessageBeep(UINT(-1));
        return;
    }
    CCheckListBox::OnLButtonDown(flags, point);
}

void CMFCToolBarsListCheckBox::OnLButtonDblClk(UINT flags, CPoint point) {
    BOOL check;
    int index = CheckFromPoint(point, check);
    if (check && index >= 0 && !IsCheckEnabled(index)) {
        ::MessageBeep(UINT(-1));
        return;
    }
    CCheckListBox::OnLButtonDblClk(flags, point);
    if (m_hWnd) {
        ::SendMessageW(::GetParent(m_hWnd), WM_COMMAND, MAKEWPARAM(::GetDlgCtrlID(m_hWnd), 40),
                       reinterpret_cast<LPARAM>(m_hWnd)); // CLBN_CHKCHANGE
    }
}

void CMFCToolBarsListCheckBox::OnNewString(int index) {
    if (index < 0) return;
    const auto count = GetCount();
    if (m_arCheckData.GetSize() != count - 1) m_arCheckData.SetSize(count - 1);
    m_arCheckData.InsertAt(index, TRUE);
}

LRESULT CMFCToolBarsListCheckBox::OnLBAddString(WPARAM wp, LPARAM lp) {
    auto index = CCheckListBox::OnLBAddString(wp, lp);
    OnNewString(static_cast<int>(index));
    return index;
}

LRESULT CMFCToolBarsListCheckBox::OnLBInsertString(WPARAM wp, LPARAM lp) {
    auto index = CCheckListBox::OnLBInsertString(wp, lp);
    OnNewString(static_cast<int>(index));
    return index;
}

LRESULT CMFCToolBarsListCheckBox::OnLBResetContent(WPARAM wp, LPARAM lp) {
    m_arCheckData.RemoveAll();
    return CCheckListBox::OnResetContent(wp, lp);
}

LRESULT CMFCToolBarsListCheckBox::OnLBDeleteString(WPARAM wp, LPARAM lp) {
    auto result = CCheckListBox::OnDeleteString(wp, lp);
    if (result != LB_ERR) m_arCheckData.RemoveAt(wp);
    return result;
}

// SDK export adapters
// Symbol: ??0CMFCToolBarsListCheckBox@@QEAA@XZ
extern "C" CMFCToolBarsListCheckBox* MS_ABI impl___0CMFCToolBarsListCheckBox__QEAA_XZ(CMFCToolBarsListCheckBox* self) {
    return new (self) CMFCToolBarsListCheckBox();
}
// Symbol: ??1CMFCToolBarsListCheckBox@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCToolBarsListCheckBox__UEAA_XZ(CMFCToolBarsListCheckBox* self) {
    self->CMFCToolBarsListCheckBox::~CMFCToolBarsListCheckBox();
}
// Symbol: ?EnableCheck@CMFCToolBarsListCheckBox@@QEAAXHH@Z
extern "C" void MS_ABI impl__EnableCheck_CMFCToolBarsListCheckBox__QEAAXHH_Z(
    CMFCToolBarsListCheckBox* self, int index, BOOL enable) {
    self->CMFCToolBarsListCheckBox::EnableCheck(index, enable);
}
// Symbol: ?IsCheckEnabled@CMFCToolBarsListCheckBox@@QEBAHH@Z
extern "C" BOOL MS_ABI impl__IsCheckEnabled_CMFCToolBarsListCheckBox__QEBAHH_Z(
    const CMFCToolBarsListCheckBox* self, int index) {
    return self->CMFCToolBarsListCheckBox::IsCheckEnabled(index);
}
// Symbol: ?OnNewString@CMFCToolBarsListCheckBox@@IEAAXH@Z
extern "C" void MS_ABI impl__OnNewString_CMFCToolBarsListCheckBox__IEAAXH_Z(
    CMFCToolBarsListCheckBox* self, int index) {
    self->CMFCToolBarsListCheckBox::OnNewString(index);
}
// Symbol: ?OnLButtonDown@CMFCToolBarsListCheckBox@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCToolBarsListCheckBox__IEAAXIVCPoint___Z(
    CMFCToolBarsListCheckBox* self, UINT flags, CPoint point) {
    self->CMFCToolBarsListCheckBox::OnLButtonDown(flags, point);
}
// Symbol: ?OnLButtonDblClk@CMFCToolBarsListCheckBox@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCToolBarsListCheckBox__IEAAXIVCPoint___Z(
    CMFCToolBarsListCheckBox* self, UINT flags, CPoint point) {
    self->CMFCToolBarsListCheckBox::OnLButtonDblClk(flags, point);
}
// Symbol: ?OnKeyDown@CMFCToolBarsListCheckBox@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CMFCToolBarsListCheckBox__IEAAXIII_Z(
    CMFCToolBarsListCheckBox* self, UINT key, UINT repeat, UINT flags) {
    self->CMFCToolBarsListCheckBox::OnKeyDown(key, repeat, flags);
}
// Symbol: ?OnLBAddString@CMFCToolBarsListCheckBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBAddString_CMFCToolBarsListCheckBox__IEAA_J_K_J_Z(
    CMFCToolBarsListCheckBox* self, WPARAM wp, LPARAM lp) {
    return self->CMFCToolBarsListCheckBox::OnLBAddString(wp, lp);
}
// Symbol: ?OnLBInsertString@CMFCToolBarsListCheckBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBInsertString_CMFCToolBarsListCheckBox__IEAA_J_K_J_Z(
    CMFCToolBarsListCheckBox* self, WPARAM wp, LPARAM lp) {
    return self->CMFCToolBarsListCheckBox::OnLBInsertString(wp, lp);
}
// Symbol: ?OnLBDeleteString@CMFCToolBarsListCheckBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBDeleteString_CMFCToolBarsListCheckBox__IEAA_J_K_J_Z(
    CMFCToolBarsListCheckBox* self, WPARAM wp, LPARAM lp) {
    return self->CMFCToolBarsListCheckBox::OnLBDeleteString(wp, lp);
}
// Symbol: ?OnLBResetContent@CMFCToolBarsListCheckBox@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnLBResetContent_CMFCToolBarsListCheckBox__IEAA_J_K_J_Z(
    CMFCToolBarsListCheckBox* self, WPARAM wp, LPARAM lp) {
    return self->CMFCToolBarsListCheckBox::OnLBResetContent(wp, lp);
}
