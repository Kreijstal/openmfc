#pragma once
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonContainerSupport.h"
#include "detail/RibbonElementSideState.h"
#include "detail/RetailControlVftables.h"
#include "detail/FrameVirtualCall.h"
#include <new>
extern void* const g_retailVft_CMFCRibbonCommandsListBox[98];
extern void* const g_retailVft_CMFCRibbonCustomizePropertyPage[111];
extern void* const g_retailVft_CMFCRibbonKeyboardCustomizeDialog[101];
extern void* const g_retailVft_CButton[93];
extern void* const g_retailVft_CStatic[93];
extern void* const g_retailVft_CListBox[98];
extern void* const g_retailVft_CMFCAcceleratorKeyAssignCtrl[91];
extern "C" {
void* MS_ABI impl___0CWnd__QEAA_XZ(void*);
void MS_ABI impl___1CButton__UEAA_XZ(CButton*);
void MS_ABI impl___1CStatic__UEAA_XZ(CStatic*);
void MS_ABI impl___1CListBox__UEAA_XZ(CListBox*);
void MS_ABI impl___1CComboBox__UEAA_XZ(CComboBox*);
void* MS_ABI impl___0CMFCButton__QEAA_XZ(void*);
void MS_ABI impl___1CMFCButton__UEAA_XZ(void*);
int MS_ABI impl__UpdateData_CWnd__QEAAHH_Z(CWnd*,int);
int MS_ABI impl__EnableWindow_CWnd__QEAAHH_Z(CWnd*,int);
int MS_ABI impl__ShowWindow_CWnd__QEAAHH_Z(CWnd*,int);
CFrameWnd* MS_ABI impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
void* MS_ABI impl___2_YAPEAX_K_Z(std::size_t);
void MS_ABI impl___3_YAXPEAX_Z(void*);
void* MS_ABI impl___0CMFCRibbonCommandsListBox__QEAA_PEAVCMFCRibbonBar__HHH_Z(void*,void*,int,int,int);
void MS_ABI impl___1CMFCRibbonCommandsListBox__UEAA_XZ(void*);
void MS_ABI impl__FillFromCategory_CMFCRibbonCommandsListBox__QEAAXPEAVCMFCRibbonCategory___Z(void*,void*);
void MS_ABI impl__FillFromIDs_CMFCRibbonCommandsListBox__QEAAXAEBV__CList_II__H_Z(void*,const void*,int);
int MS_ABI impl__AddCommand_CMFCRibbonCommandsListBox__QEAAHPEAVCMFCRibbonBaseElement__HH_Z(void*,void*,int,int);
CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(const CMFCRibbonBar*,UINT,int,int);
int MS_ABI impl__AfxMessageBox__YAHPEB_WII_Z(const wchar_t*,unsigned,unsigned);
HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(const wchar_t*,const wchar_t*);
int MS_ABI impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHI_Z(CString*,UINT);
void MS_ABI impl__GetText_CListBox__QEBAXHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(const CListBox*,int,CString*);
}
namespace openmfc::ribbon_customize {
using openmfc::ribbon::Field;
using openmfc::ribbon_side::VSlot;
inline CWnd* W(void* p) { return static_cast<CWnd*>(p); }
inline LRESULT Msg(void* p,UINT msg,WPARAM w=0,LPARAM l=0) { return ::SendMessageW(W(p)->m_hWnd,msg,w,l); }
inline void Install(void* p,void* const* table) { *static_cast<void* const**>(p)=table; }
inline void Control(void* p,void* const* table) { impl___0CWnd__QEAA_XZ(p); Install(p,table); }
inline void Enable(void* p,BOOL on) { impl__EnableWindow_CWnd__QEAAHH_Z(W(p),on); }
inline void Ensure(bool condition) { if(!condition) impl__AfxThrowInvalidArgException__YAXXZ(); }
inline bool Load(CString& out,UINT id) {
    return impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHI_Z(&out,id)!=0;
}
}
