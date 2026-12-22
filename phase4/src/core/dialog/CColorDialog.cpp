// CColorDialog — OpenMFC implementation.
// Sources: ctrl_ownerdraw.cpp, dlgcommon.cpp, global_ctordtor_param.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CtrlOwnerdrawSupport.h"
#include "detail/DlgcommonSupport.h"

// Real parameterized-constructor export thunks for header-defined, publicly
// constructible MFC classes. Each viewed-as MS_ABI thunk placement-constructs
// the object with the real ctor body (defined in filecore/olecore/dlgcommon/
// inetcore or inline in headers) -- NOT a stub. Completes classes that were one
// export short of full coverage.
#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include "openmfc/afxole.h"
#include "openmfc/afxdisp.h"
#include "openmfc/afxdb.h"
#include "openmfc/afxinet.h"
#include <new>
#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif


















// Symbol: ?GetRuntimeClass@CColorDialog@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CColorDialog__UEBAPEAUCRuntimeClass__XZ(const CColorDialog* pThis) {
    return CColorDialog::GetThisClass();
}
// Symbol: ?GetThisClass@CColorDialog@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CColorDialog__SAPEAUCRuntimeClass__XZ() {
    return CColorDialog::GetThisClass();
}
// Symbol: ?OnColorOK@CColorDialog@@MEAAHXZ
extern "C" int MS_ABI impl__OnColorOK_CColorDialog__MEAAHXZ(CColorDialog* pThis) {
    (void)pThis;
    return FALSE;
}
extern "C" UINT_PTR CALLBACK impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z(HWND, UINT, WPARAM, LPARAM);
extern "C" HWND MS_ABI impl__PreModal_CDialog__IEAAPEAUHWND____XZ(CDialog*);
extern "C" void MS_ABI impl__PostModal_CDialog__IEAAXXZ(CDialog*);
extern "C" BOOL MS_ABI impl__AfxHelpEnabled__YAHXZ();
CColorDialog::CColorDialog(unsigned long clrInit, unsigned long dwFlags, CWnd* pParentWnd) : m_cc{} {
    m_pParentWnd = pParentWnd;
    m_nIDHelp = 0x7007;   // AFX_IDD_COLOR
    m_cc.lStructSize = sizeof(m_cc);
    m_cc.lpCustColors = GetSavedCustomColors();
    m_cc.Flags = dwFlags | CC_ENABLEHOOK;
    if (impl__AfxHelpEnabled__YAHXZ()) m_cc.Flags |= CC_SHOWHELP;
    m_cc.lpfnHook = impl__AfxCommDlgProc__YA_KPEAUHWND____I_K_J_Z;
    m_cc.rgbResult = clrInit;
    if (clrInit) m_cc.Flags |= CC_RGBINIT;
}
intptr_t CColorDialog::DoModal() {
    m_cc.hwndOwner = impl__PreModal_CDialog__IEAAPEAUHWND____XZ(this);
    const BOOL chosen = ::ChooseColorW(&m_cc);
    impl__PostModal_CDialog__IEAAXXZ(this);
    return chosen ? IDOK : IDCANCEL;
}
unsigned long CColorDialog::GetColor() const { return m_cc.rgbResult; }
// Changes the color while the dialog is open.
void CColorDialog::SetCurrentColor(unsigned long clr) {
    static const UINT setColor = ::RegisterWindowMessageW(SETRGBSTRINGW);
    ::SendMessageW(m_hWnd, setColor, 0, clr);
}
unsigned long* CColorDialog::GetSavedCustomColors() {
    return s_acrCustClr;
}
// Symbol: ??0CColorDialog@@QEAA@KKPEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CColorDialog__QEAA_KKPEAVCWnd___Z(
        void* p, unsigned long clrInit, unsigned long dwFlags, CWnd* pParentWnd) {
    return new (p) CColorDialog(clrInit, dwFlags, pParentWnd);
}
