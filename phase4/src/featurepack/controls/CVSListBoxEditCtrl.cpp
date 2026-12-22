// CVSListBoxEditCtrl — OpenMFC implementation.
// Sources: dlgcommon.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/DlgcommonSupport.h"

#include <cstddef>
#include <cstdint>
#include "detail/MessageMapEntries.h"

extern "C" void MS_ABI impl__OnNcCalcSize_CMFCEditBrowseCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    void* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp);
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" LRESULT MS_ABI impl__DefWindowProcW_CWnd__MEAA_JI_K_J_Z(
    CWnd* pThis, UINT message, WPARAM wParam, LPARAM lParam);

extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCEditBrowseCtrl__KAPEBUAFX_MSGMAP__XZ();
namespace {
struct BrowseMap {
    static const AFX_MSGMAP* GetThisMessageMap() { return impl__GetThisMessageMap_CMFCEditBrowseCtrl__KAPEBUAFX_MSGMAP__XZ(); }
};
}

OPENMFC_BEGIN_MESSAGE_MAP(CVSListBoxEditCtrl, CMFCEditBrowseCtrl)
    ON_WM_KEYDOWN()
    ON_WM_NCCALCSIZE()
    ON_WM_WINDOWPOSCHANGING()
END_MESSAGE_MAP()

void CVSListBoxEditCtrl::LockSize(CVSListBoxBase* parent, BOOL lock) {
    m_pParentList = parent;
    m_bLocked = lock;
    if (m_hWnd) ::SetWindowPos(m_hWnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
}

void CVSListBoxEditCtrl::OnKeyDown(UINT key, UINT repeat, UINT flags) {
    if (key == VK_TAB && m_pParentList && m_pParentList->GetCount() == 1 && m_pParentList->IsCreatingNewItem()) {
        DefWindowProcW(WM_KEYDOWN, VK_RETURN, MAKELPARAM(repeat, flags));
        return;
    }
    impl__Default_CWnd__IEAA_JXZ(this);
}

void CVSListBoxEditCtrl::OnNcCalcSize(BOOL valid, NCCALCSIZE_PARAMS* params) {
    if (!m_bLocked) impl__OnNcCalcSize_CMFCEditBrowseCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(this, valid, params);
    if (params && m_pParentList && m_pParentList->IsBrowseButton()) params->rgrc[0].right -= m_nBrowseButtonWidth;
}

void CVSListBoxEditCtrl::OnWindowPosChanging(WINDOWPOS* pos) {
    if (m_bLocked && pos) pos->flags |= SWP_NOSIZE;
    impl__Default_CWnd__IEAA_JXZ(this);
}

LRESULT CVSListBoxEditCtrl::WindowProc(UINT message, WPARAM wp, LPARAM lp) {
    if (m_pParentList && m_pParentList->IsBrowseButton() && m_hWnd) {
        CRect bounds;
        ::GetWindowRect(m_hWnd, bounds);
        if (message == WM_NCHITTEST || message == WM_NCLBUTTONDOWN) {
            bounds.left = bounds.right - m_nBrowseButtonWidth;
            if (::PtInRect(bounds, POINT{static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp))})) {
                if (message == WM_NCHITTEST) return HTCAPTION;
                auto list = m_pParentList->GetSafeHwnd();
                m_pParentList->OnBrowse();
                if (::IsWindow(list)) ::SetFocus(list);
                return 0;
            }
        } else if (message == WM_NCPAINT) {
            auto result = DefWindowProcW(message, wp, lp);
            bounds.OffsetRect(-bounds.left, -bounds.top);
            bounds.left = bounds.right - m_nBrowseButtonWidth;
            if (auto hdc = ::GetWindowDC(m_hWnd)) {
                ::DrawFrameControl(hdc, bounds, DFC_BUTTON, DFCS_BUTTONPUSH);
                ::SetBkMode(hdc, TRANSPARENT);
                ::DrawTextW(hdc, L"...", -1, bounds, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                ::ReleaseDC(m_hWnd, hdc);
            }
            return result;
        }
    }
    return CWnd::WindowProc(message, wp, lp);
}

// Symbol: ?GetRuntimeClass@CVSListBoxEditCtrl@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CVSListBoxEditCtrl__UEBAPEAUCRuntimeClass__XZ(const CVSListBoxEditCtrl* pThis) {
    return CVSListBoxEditCtrl::GetThisClass();
}
// Symbol: ?GetThisClass@CVSListBoxEditCtrl@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CVSListBoxEditCtrl__SAPEAUCRuntimeClass__XZ() {
    return CVSListBoxEditCtrl::GetThisClass();
}
// Symbol: ?LockSize@CVSListBoxEditCtrl@@QEAAXPEAVCVSListBoxBase@@H@Z
extern "C" void MS_ABI impl__LockSize_CVSListBoxEditCtrl__QEAAXPEAVCVSListBoxBase__H_Z(CVSListBoxEditCtrl* pThis, CVSListBoxBase* pList, int nSize) {
    if (pThis) pThis->LockSize(pList, nSize);
}
// Symbol: ?OnKeyDown@CVSListBoxEditCtrl@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnKeyDown_CVSListBoxEditCtrl__IEAAXIII_Z(
    CVSListBoxEditCtrl* pThis, unsigned int nChar, unsigned int nRepCnt, unsigned int nFlags) {
    if (pThis) pThis->OnKeyDown(nChar, nRepCnt, nFlags);
}
// Symbol: ?OnNcCalcSize@CVSListBoxEditCtrl@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CVSListBoxEditCtrl__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(CVSListBoxEditCtrl* pThis, int bCalcValidRects, NCCALCSIZE_PARAMS* lpncsp) {
    if (pThis) pThis->OnNcCalcSize(bCalcValidRects, lpncsp);
}
// Symbol: ?OnWindowPosChanging@CVSListBoxEditCtrl@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CVSListBoxEditCtrl__IEAAXPEAUtagWINDOWPOS___Z(CVSListBoxEditCtrl* pThis, WINDOWPOS* pWindowPos) {
    if (pThis) pThis->OnWindowPosChanging(pWindowPos);
}
