// CMFCOutlookBar — OpenMFC implementation.
// Sources: global_cmfcoutlookbar.cpp, manual_small_stub_implementations.cpp

#include "detail/CMFCOutlookBarSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/CMemDCSupport.h"

#include <cstdlib>
#include <cstring>
#include <cwchar>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

// CPaintDC placement thunks (core/gdi/CPaintDC.cpp).
extern "C" CPaintDC* MS_ABI impl___0CPaintDC__QEAA_PEAVCWnd___Z(CPaintDC* pThis, CWnd* pWnd);
extern "C" void MS_ABI impl___1CPaintDC__UEAA_XZ(CPaintDC* pThis);
// Visual-manager background-fill thunk (featurepack/visualmanager/Thunks.cpp)
// and its exported static pointer mirror (core/runtime/StaticData.cpp).
extern "C" void MS_ABI impl__OnFillBarBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z(
    CMFCVisualManager* pThis, CDC* pDC, CBasePane* pBar, CRect rect, CRect rectClip, int bNCArea);
extern "C" void* impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA;

// The shadow reserves the 0x568-byte retail object size but models only the
// fields used here. The retail constructor writes m_bMode2003 at +0x550
// (mfc140u RVA 0x96b90); m_hWnd is the inherited CWnd field at +0x40.
static_assert(sizeof(OutlookBar) == 0x568, "CMFCOutlookBar size mismatch");
static_assert(offsetof(OutlookBar, m_hWnd) == 0x40, "CMFCOutlookBar::m_hWnd offset");
static_assert(offsetof(OutlookBar, m_bMode2003) == 0x550, "CMFCOutlookBar::m_bMode2003 offset");

// Retail mfc140.dll (ANSI twin) RVA 0x98530: when this is non-null and
// m_hWnd is null, store bMode in m_bMode2003. The retail NULL-this path faults
// on the store; this existing body guards it instead.
// Symbol: ?SetMode2003@CMFCOutlookBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetMode2003_CMFCOutlookBar__QEAAXH_Z(void* pThis, int bMode2003)
{
    if (pThis == nullptr)
        return;

    OutlookBar* pBar = static_cast<OutlookBar*>(pThis);
    if (pBar->m_hWnd == nullptr) {
        pBar->m_bMode2003 = bMode2003;
    }
}
// Symbol: ?FindAvailablePageID@CMFCOutlookBar@@IEAAIXZ
// Retail scans a 100-byte page-ID bitmap and returns 0xf000 plus the first
// free index, or 0xffff (mfc140u RVA 0x97f40). This local bitmap models the
// retail global at 0x1803c39c0; CreateCustomPage, LoadState and
// RemoveCustomPage below update it as retail does.
namespace {
unsigned char g_outlookBarPageIdUsed[100] = {};
}
extern "C" unsigned int MS_ABI impl__FindAvailablePageID_CMFCOutlookBar__IEAAIXZ(
    void* pThis) {
    (void)pThis; // The retail implementation does not read this.
    for (unsigned int i = 0; i < 100; ++i) {
        if (g_outlookBarPageIdUsed[i] == 0)
            return 0xf000u + i;
    }
    return 0xffffu;
}

//---------------------------------------------------------------------------
// Thunks in other translation units (each grepped to its definition; the
// signatures match those definitions).
//---------------------------------------------------------------------------
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);                           // core/runtime/CObject.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarPaneAdapter__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ();
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CMFCOutlookBar__KAPEBUAFX_MSGMAP__XZ();   // outlookbar/MessageMaps.cpp
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" int MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd* pThis);         // core/window/Thunks.cpp
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* pThis, CString* rString);                                          // core/window/CWnd.cpp
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* pThis, RECT* lpRect);
// CPtrList (core/collections/CPtrList.cpp); the list object is the retail
// 0x38-byte CPtrList image, so it is passed as raw storage.
extern "C" void* MS_ABI impl___0CPtrList__QEAA__J_Z(void* pThis, INT_PTR nBlockSize);
extern "C" void MS_ABI impl___1CPtrList__UEAA_XZ(void* pThis);
extern "C" void* MS_ABI impl__RemoveHead_CPtrList__QEAAPEAXXZ(void* pThis);
extern "C" __POSITION* MS_ABI impl__AddTail_CPtrList__QEAAPEAU__POSITION__PEAX_Z(void* pThis, void* newElement);
extern "C" void MS_ABI impl__RemoveAt_CPtrList__QEAAXPEAU__POSITION___Z(void* pThis, __POSITION* position);
// Pane / docking (featurepack/docking/*.cpp).
extern "C" int MS_ABI impl__CanFloat_CBaseTabbedPane__UEBAHXZ(const CBaseTabbedPane* pThis);
extern "C" int MS_ABI impl__IsDocked_CBasePane__UEBAHXZ(const CBasePane* pThis);
extern "C" int MS_ABI impl__IsInFloatingMultiPaneFrameWnd_CDockablePane__UEBAHXZ(const CDockablePane* pThis);
extern "C" int MS_ABI impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z(
    CDockablePane*, const wchar_t*, CWnd*, const RECT&, int, UINT, DWORD, DWORD, DWORD, CCreateContext*);
extern "C" int MS_ABI impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(CDockablePane*, CREATESTRUCTW*);
extern "C" int MS_ABI impl__HitTest_CDockablePane__UEAAHVCPoint__H_Z(CDockablePane* pThis, void* point, int bDetectCaption);
extern "C" int MS_ABI impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z(
    CDockablePane* pThis, void* point, int nSensitivity);
extern "C" void MS_ABI impl__DockPaneUsingRTTI_CBasePane__QEAAXH_Z(CBasePane* pThis, int bUseDockSite);
extern "C" int MS_ABI impl__FloatTab_CBaseTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
    CBaseTabbedPane*, CWnd*, int, int, int);
extern "C" int MS_ABI impl__LoadState_CBaseTabbedPane__MEAAHPEB_WHI_Z(CBaseTabbedPane*, const wchar_t*, int, UINT);
extern "C" int MS_ABI impl__SaveState_CBaseTabbedPane__MEAAHPEB_WHI_Z(CBaseTabbedPane*, const wchar_t*, int, UINT);
extern "C" CDockingManager* MS_ABI impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(
    CGlobalUtils* pThis, CWnd* pWnd);
extern "C" int MS_ABI impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(
    CDockingManager* pThis, CBasePane* pPane, int, int, int);
extern "C" alignas(16) unsigned char impl__afxGlobalUtils__3VCGlobalUtils__A[16];  // featurepack/CMFC_misc_stubs.cpp
// Tab control (featurepack/tabs/*.cpp, outlookbar/CMFCOutlookBarTabCtrl.cpp).
extern "C" void* MS_ABI impl___0CMFCOutlookBarTabCtrl__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CMFCOutlookBarTabCtrl__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__Create_CMFCOutlookBarTabCtrl__UEAAHAEBVCRect__PEAVCWnd__I_Z(
    void* pThis, const RECT& rect, CWnd* pParentWnd, unsigned int nID);
extern "C" void MS_ABI impl__GetTabArea_CMFCOutlookBarTabCtrl__UEBAXAEAVCRect__0_Z(
    const void* pThis, CRect& rectTabArea, CRect& rectPaneArea);
extern "C" int MS_ABI impl__SetActiveTab_CMFCOutlookBarTabCtrl__UEAAHH_Z(void* pThis, int nIndex);
extern "C" void MS_ABI impl__HideSingleTab_CMFCBaseTabCtrl__UEAAXH_Z(CMFCBaseTabCtrl* pThis, int bHide);
extern "C" int MS_ABI impl__GetVisibleTabsNum_CMFCBaseTabCtrl__UEBAHXZ(const CMFCBaseTabCtrl* pThis);
extern "C" void MS_ABI impl__AddTab_CMFCBaseTabCtrl__UEAAXPEAVCWnd__PEB_WIH_Z(
    CMFCBaseTabCtrl* pThis, CWnd* pTabWnd, const wchar_t* lpszTabLabel, unsigned int uiImageId, int bDetachable);
extern "C" CWnd* MS_ABI impl__GetTabWndNoWrapper_CMFCBaseTabCtrl__UEBAPEAVCWnd__H_Z(const CMFCBaseTabCtrl* pThis, int iTab);
extern "C" int MS_ABI impl__RemoveTab_CMFCBaseTabCtrl__UEAAHHH_Z(CMFCBaseTabCtrl* pThis, int p0, int p1);
// Outlook pages (outlookbar/CMFCOutlookBarPane.cpp, toolbar/CMFCToolBar.cpp).
extern "C" void* MS_ABI impl___0CMFCOutlookBarPane__QEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__Create_CMFCOutlookBarPane__UEAAHPEAVCWnd__KIK_Z(
    void* pThis, CWnd* pParentWnd, unsigned long dwStyle, unsigned int nID, unsigned long dwControlBarStyle);
extern "C" void MS_ABI impl__EnableDocking_CMFCToolBar__UEAAXK_Z(CMFCToolBar* pThis, unsigned long p0);
extern "C" void MS_ABI impl__AdjustLayout_CMFCToolBar__UEAAXXZ(CMFCToolBar* pThis);
extern "C" int MS_ABI impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z(
    CMFCToolBar* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" int MS_ABI impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z(
    CMFCToolBar* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" int MS_ABI impl__IsTabbed_CPane__UEBAHXZ(const CPane* pThis);
// Registry / archive (CMFC_misc_stubs.cpp, core/app, core/file, core/runtime).
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* pRet, const wchar_t* lpszPostFix, const wchar_t* lpszProfileName);
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(void* pThis, int bAdmin, int bReadOnly);
extern "C" int MS_ABI impl__Open_CSettingsStore__UEAAHPEB_W_Z(void* pStore, const wchar_t* lpszPath);
extern "C" int MS_ABI impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z(void* pStore, const wchar_t* lpszPath);
extern "C" int MS_ABI impl__Read_CSettingsStore__UEAAHPEB_WPEAPEAEPEAI_Z(
    void* pStore, const wchar_t* lpszValueName, unsigned char** ppData, unsigned int* pBytes);
extern "C" int MS_ABI impl__Write_CSettingsStore__UEAAHPEB_WPEAEI_Z(
    void* pStore, const wchar_t* lpszValueName, const unsigned char* pData, unsigned int nBytes);
extern "C" void* MS_ABI impl___0CArchive__QEAA_PEAVCFile__IHPEAX_Z(void* pThis, CFile* pFile, unsigned int nMode, int nBufSize, void* lpBuf);
extern "C" void MS_ABI impl___1CArchive__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__Flush_CArchive__QEAAXXZ(CArchive* pThis);
extern "C" void* MS_ABI impl___0CMemFile__QEAA_I_Z(void* pThis, unsigned int nGrowBytes);
extern "C" void* MS_ABI impl___0CMemFile__QEAA_PEAEII_Z(void* pThis, unsigned char* lpBuffer, unsigned int nBufferSize, unsigned int nGrowBytes);
extern "C" void MS_ABI impl___1CMemFile__UEAA_XZ(void* pThis);
extern "C" unsigned char* MS_ABI impl__Detach_CMemFile__QEAAPEAEXZ(CMemFile* pThis);
extern "C" unsigned __int64 MS_ABI impl__GetLength_CMemFile__UEBA_KXZ(const CMemFile* pThis);

//---------------------------------------------------------------------------
// The CMFCOutlookBar object.
//
// Retail layout (constructor RVA 0x96b90, destructor RVA 0x96c90, mfc140u):
//   +0x000  CBaseTabbedPane (OpenMFC's CBaseTabbedPane is exactly 0x518 and
//           keeps m_pTabWnd at +0x4e8, asserted in docking/CBaseTabbedPane.cpp)
//   +0x518  CList<CMFCOutlookBarPane*> m_lstCustomPages -- a CPtrList image,
//           constructed with block size 10 (vtable + head/tail/count/free/blocks
//           zeroed, +0x548 = 0xa)
//   +0x550  BOOL m_bMode2003
//   +0x558  CFont* m_pFontButtons (SetButtonsFont)
//   +0x560  CString m_strBarCaption (Create stores the caption here)
// The members are modeled on a file-local C++ subclass so that CreateObject /
// the exported constructor produce an object with a valid OpenMFC vtable whose
// GetRuntimeClass is CMFCOutlookBar.  Like every OpenMFC pane, the vtable is
// not the retail one: virtuals CMFCOutlookBar overrides are reachable only
// through their impl__ thunks, except CanAcceptPane (a CBasePane virtual in
// OpenMFC) which is overridden below.
//---------------------------------------------------------------------------
extern "C" int MS_ABI impl__OnCreate_CMFCOutlookBar__IEAAHPEAUtagCREATESTRUCTW___Z(void*, CREATESTRUCTW*);
namespace {
class OutlookBarObject : public CBaseTabbedPane {
public:
    OutlookBarObject() : CBaseTabbedPane(0) {
        impl___0CPtrList__QEAA__J_Z(m_lstCustomPages, 10);
        m_bMode2003 = FALSE;
        m_pFontButtons = nullptr;
    }
    ~OutlookBarObject() override;
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ();
    }
    const AFX_MSGMAP* GetMessageMap() const override {
        return impl__GetThisMessageMap_CMFCOutlookBar__KAPEBUAFX_MSGMAP__XZ();
    }
    BOOL CanAcceptPane(const CBasePane* pBar) const override;
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_CREATE)
            return impl__OnCreate_CMFCOutlookBar__IEAAHPEAUtagCREATESTRUCTW___Z(
                this, reinterpret_cast<CREATESTRUCTW*>(lp));
        return CBaseTabbedPane::WindowProc(message, wp, lp);
    }

    CMFCBaseTabCtrl* TabWnd() const { return reinterpret_cast<CMFCBaseTabCtrl*>(m_pTabWnd); }
    CMFCBaseTabCtrl*& TabWndSlot() { return reinterpret_cast<CMFCBaseTabCtrl*&>(m_pTabWnd); }

    alignas(8) unsigned char m_lstCustomPages[0x38];  // +0x518 CPtrList image
    BOOL    m_bMode2003;                            // +0x550
    CFont*  m_pFontButtons;                         // +0x558
    CString m_strBarCaption;                        // +0x560
};
static_assert(sizeof(CBaseTabbedPane) == 0x518, "CMFCOutlookBar members start at +0x518");
static_assert(offsetof(OutlookBarObject, m_lstCustomPages) == 0x518, "m_lstCustomPages +0x518");
static_assert(offsetof(OutlookBarObject, m_bMode2003) == 0x550, "m_bMode2003 +0x550");
static_assert(offsetof(OutlookBarObject, m_pFontButtons) == 0x558, "m_pFontButtons +0x558");
static_assert(offsetof(OutlookBarObject, m_strBarCaption) == 0x560, "m_strBarCaption +0x560");
static_assert(sizeof(OutlookBarObject) == 0x568, "retail CreateObject allocates 0x568");
static_assert(sizeof(OutlookBarObject) == sizeof(OutlookBar), "matches the shared shadow");

inline OutlookBarObject* Bar(void* p) { return static_cast<OutlookBarObject*>(p); }
inline const OutlookBarObject* Bar(const void* p) { return static_cast<const OutlookBarObject*>(p); }

// CPtrList image helpers (CNode { pNext, pPrev, data }, head at list+0x08,
// count at list+0x18 -- the layout pinned in detail/CPtrListSupport.h).
struct PtrNode { PtrNode* pNext; PtrNode* pPrev; void* data; };
inline PtrNode* ListHead(const OutlookBarObject* p) {
    return *reinterpret_cast<PtrNode* const*>(p->m_lstCustomPages + 0x08);
}
inline INT_PTR ListCount(const OutlookBarObject* p) {
    return *reinterpret_cast<const INT_PTR*>(p->m_lstCustomPages + 0x18);
}

// GetUnderlyingWindow (retail vslot 0x750, body 0x12ed0 `mov 0x4e8(%rcx),%rax`).
inline CMFCBaseTabCtrl* UnderlyingWindow(const OutlookBarObject* p) { return p->TabWnd(); }

// Retail deletes CObject-derived pages through their scalar deleting
// destructor (vslot 1, flag 1); a C++ `delete` through CObject does the same.
inline void DeleteCObject(void* p) { delete static_cast<CObject*>(p); }

// CWnd::GetOwner() / SetOwner() as retail inlines them in CreateCustomPage and
// LoadState: owner = m_hWndOwner (+0xa0) ? FromHandle(m_hWndOwner)
// : FromHandle(::GetParent(m_hWnd)); pPage->m_hWndOwner = owner ? owner->m_hWnd : NULL.
constexpr std::size_t kOffHwndOwner = 0xa0;
inline void CopyOwner(void* pPage, const CWnd* pBar) {
    HWND hOwner = *reinterpret_cast<const HWND*>(reinterpret_cast<const unsigned char*>(pBar) + kOffHwndOwner);
    CWnd* pOwner = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(hOwner != nullptr ? hOwner : ::GetParent(pBar->m_hWnd));
    *reinterpret_cast<HWND*>(static_cast<unsigned char*>(pPage) + kOffHwndOwner) =
        pOwner != nullptr ? pOwner->m_hWnd : nullptr;
}

// CSettingsStoreSP on the stack: Create() returns the store it owns; the
// destructor deletes it (same model as customize/CMouseManager.cpp).
struct SettingsStoreSP {
    void* slots[2] = { nullptr, nullptr };
    void* Create(int bAdmin, int bReadOnly) {
        return impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(slots, bAdmin, bReadOnly);
    }
    ~SettingsStoreSP() { if (slots[0]) delete static_cast<CObject*>(slots[0]); }
};

const wchar_t kRegEntryName[] = L"MFCOutlookBars";            // 0x18033fe80
const wchar_t kSectionFmt[] = L"%TsMFCOutlookBar-%d";         // 0x18033fea0
const wchar_t kSectionFmtId[] = L"%TsMFCOutlookBar-%d%x";     // 0x18033fec8
const wchar_t kCustomPagesEntry[] = L"MFCOutlookCustomPages"; // 0x18033fef8

// Retail builds strSection with CString::Format("%Ts..."); %Ts is the
// TCHAR-string specifier, i.e. %s in a wide build.
void FormatSection(CString& strSection, const CString& strProfileName, int nIndex, UINT uiID) {
    if (uiID == static_cast<UINT>(-1))
        strSection.Format(L"%sMFCOutlookBar-%d", static_cast<LPCTSTR>(strProfileName), nIndex);
    else
        strSection.Format(L"%sMFCOutlookBar-%d%x", static_cast<LPCTSTR>(strProfileName), nIndex, uiID);
}

// CMFCOutlookBarTabCtrl::m_nVisiblePageButtons (+0x3c4): LoadState stores the
// archived value there and SaveState archives it.
constexpr std::size_t kOffVisiblePageButtons = 0x3c4;
// CMFCBaseTabCtrl's BOOL at +0x1e4: the flag CMFCBaseTabCtrl.cpp documents as
// deciding whether tab windows are destroyed (afxbasetabctrl.h
// m_bAutoDestroyWindow); RemoveCustomPage forces it TRUE around RemoveTab.
constexpr std::size_t kOffTabDontDestroy = 0x1e4;
// CMFCToolBar::m_bMenuMode (+0x10ec) and m_bTextLabels (+0x10c8), the offsets
// documented in toolbar/CMFCToolBar.cpp; CreateCustomPage inlines
// CMFCToolBar::EnableTextLabels (if (!m_bMenuMode) { m_bTextLabels = b; AdjustLayout(); }).
constexpr std::size_t kOffPaneLocked = 0x10ec;
constexpr std::size_t kOffPaneTextLabels = 0x10c8;
// The tab control's +0xe8 dword (OnCreate stores TRUE; the first member after
// the 0xe8-byte CWnd) and +0x288, the CRuntimeClass* that
// CMFCBaseTabCtrl::SetDockingBarWrapperRTC (afxbasetabctrl.h) assigns.
constexpr std::size_t kOffTabFlagE8 = 0xe8;
constexpr std::size_t kOffTabWrapperRTC = 0x288;
static_assert(kOffTabWrapperRTC + sizeof(void*) <= 0x2df8, "inside the retail CMFCOutlookBarTabCtrl (0x2df8)");

static_assert(sizeof(CRect) == sizeof(RECT), "CRect is a RECT image");
inline RECT* AsRect(CRect& r) { return reinterpret_cast<RECT*>(&r); }
template <class T> T& At(void* p, std::size_t off) { return *reinterpret_cast<T*>(static_cast<unsigned char*>(p) + off); }
} // namespace

// Retail (RVA 0x96b90, mfc140u):
//     CBaseTabbedPane::CBaseTabbedPane(FALSE);                     // 0x12f80
//     m_lstCustomPages: CList ctor inlined (block size 10);
//     m_strBarCaption = afxEmptyString (CString ctor);
//     m_bMode2003 = FALSE;  m_pFontButtons = NULL;
// Symbol: ??0CMFCOutlookBar@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCOutlookBar__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCOutlookBar);
    if (pThis == nullptr) return nullptr;
    return new (pThis) OutlookBarObject();
}

// Retail (RVA 0x96c90, mfc140u):
//     while (!m_lstCustomPages.IsEmpty()) {                       // count at +0x530
//         CMFCOutlookBarPane* pPage = m_lstCustomPages.RemoveHead();   // 0x231f40
//         if (pPage) delete pPage;                                 // vslot 1, flag 1
//     }
//     m_strBarCaption.~CString();  m_lstCustomPages.~CList();      // RemoveAll 0x8350
//     CBaseTabbedPane::~CBaseTabbedPane();                         // 0x13050
OutlookBarObject::~OutlookBarObject() {
    while (ListCount(this) != 0) {
        void* pPage = impl__RemoveHead_CPtrList__QEAAPEAXXZ(m_lstCustomPages);
        if (pPage != nullptr) DeleteCObject(pPage);
    }
    impl___1CPtrList__UEAA_XZ(m_lstCustomPages);
    // m_strBarCaption and the CBaseTabbedPane base are destroyed implicitly.
}
// Symbol: ??1CMFCOutlookBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCOutlookBar__UEAA_XZ(void* pThis) {
    if (pThis == nullptr) return;
    Bar(pThis)->OutlookBarObject::~OutlookBarObject();
}

// Retail (RVA 0x97010, mfc140u):
//     if (pBar == NULL || m_bMode2003) return FALSE;
//     if (CanFloat())                                               // vslot 0x3a8
//         return pBar->IsKindOf(RUNTIME_CLASS(CDockablePane)) &&
//                (IsDocked() || IsInFloatingMultiPaneFrameWnd());   // vslots 0x2e0, 0x360
//     return pBar->IsKindOf(RUNTIME_CLASS(CMFCOutlookBarPaneAdapter)) ||
//            pBar->IsKindOf(RUNTIME_CLASS(CMFCOutlookBarPane)) ||
//            pBar->IsKindOf(RUNTIME_CLASS(CMFCOutlookBar));
// The three own virtuals are called through the thunks of the implementations
// retail's CMFCOutlookBar vftable holds (CBaseTabbedPane::CanFloat 0x140c0,
// CBasePane::IsDocked 0xb280, CDockablePane::IsInFloatingMultiPaneFrameWnd
// 0x460a0).
// Symbol: ?CanAcceptPane@CMFCOutlookBar@@UEBAHPEBVCBasePane@@@Z
extern "C" int MS_ABI impl__CanAcceptPane_CMFCOutlookBar__UEBAHPEBVCBasePane___Z(
    const void* pThis, const void* pPane) {
    if (pThis == nullptr || pPane == nullptr) return FALSE;
    const OutlookBarObject* self = Bar(pThis);
    if (self->m_bMode2003) return FALSE;
    const CObject* pObj = static_cast<const CObject*>(static_cast<const CBasePane*>(pPane));
    if (openmfc::detail::Virtual<117>(impl__CanFloat_CBaseTabbedPane__UEBAHXZ)(self)) {
        if (!impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pObj, impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ()))
            return FALSE;
        return (openmfc::detail::Virtual<92>(impl__IsDocked_CBasePane__UEBAHXZ)(self) ||
                openmfc::detail::Virtual<108>(impl__IsInFloatingMultiPaneFrameWnd_CDockablePane__UEBAHXZ)(self)) ? TRUE : FALSE;
    }
    return (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pObj, impl__GetThisClass_CMFCOutlookBarPaneAdapter__SAPEAUCRuntimeClass__XZ()) ||
            impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pObj, impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ()) ||
            impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pObj, impl__GetThisClass_CMFCOutlookBar__SAPEAUCRuntimeClass__XZ()))
        ? TRUE : FALSE;
}
BOOL OutlookBarObject::CanAcceptPane(const CBasePane* pBar) const {
    return impl__CanAcceptPane_CMFCOutlookBar__UEBAHPEBVCBasePane___Z(this, pBar);
}

// Retail (RVA 0x96f20, mfc140u):
//     dwControlBarStyle &= ~AFX_CBRS_FLOAT;                         // and $~1
//     if (!CDockablePane::Create(lpszCaption, pParentWnd, rect, FALSE, nID, dwStyle,
//                                AFX_CBRS_OUTLOOK_TABS /*0x40*/, dwControlBarStyle, pContext))
//         return FALSE;                                             // 0x400a0
//     if (dwControlBarStyle & AFX_CBRS_RESIZE /*4*/) {
//         EnableDocking(CBRS_ALIGN_ANY /*0xf000*/);                 // vslot 0x3e8 (0x8850: m_dwEnabledAlignment = 0xf000)
//         DockPaneUsingRTTI(FALSE);                                 // 0xbe70
//     } else {
//         CDockingManager* pManager = afxGlobalUtils.GetDockingManager(pParentWnd);   // 0x6ce20
//         if (pManager) pManager->AddPane(this, TRUE, FALSE, FALSE);                  // 0x47860
//     }
//     if (lpszCaption) m_strBarCaption.SetString(lpszCaption, wcslen(lpszCaption));
//     return TRUE;
// The EnableDocking slot body is the bare store, reproduced on the member.
// Symbol: ?Create@CMFCOutlookBar@@UEAAHPEB_WPEAVCWnd@@AEBUtagRECT@@IKKPEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__Create_CMFCOutlookBar__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__IKKPEAUCCreateContext___Z(
    void* pThis, const wchar_t* caption, void* pParentWnd, const RECT* pRect,
    unsigned int nID, unsigned long dwStyle, unsigned long dwControlBarStyle,
    void* pContext) {
    if (pThis == nullptr || pRect == nullptr) return FALSE;
    OutlookBarObject* self = Bar(pThis);
    const DWORD dwBarStyle = dwControlBarStyle & ~1ul;
    if (!impl__Create_CDockablePane__UEAAHPEB_WPEAVCWnd__AEBUtagRECT__HIKKKPEAUCCreateContext___Z(
            self, caption, static_cast<CWnd*>(pParentWnd), *pRect, FALSE, nID, dwStyle,
            0x40, dwBarStyle, static_cast<CCreateContext*>(pContext)))
        return FALSE;
    if (dwBarStyle & 4) {
        self->m_dwEnabledAlignment = 0xf000;
        impl__DockPaneUsingRTTI_CBasePane__QEAAXH_Z(self, FALSE);
    } else {
        CDockingManager* pManager = impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(
            reinterpret_cast<CGlobalUtils*>(impl__afxGlobalUtils__3VCGlobalUtils__A), static_cast<CWnd*>(pParentWnd));
        if (pManager != nullptr)
            impl__AddPane_CDockingManager__QEAAHPEAVCBasePane__HHH_Z(pManager, self, TRUE, FALSE, FALSE);
    }
    if (caption != nullptr)
        self->m_strBarCaption.SetString(caption, static_cast<int>(wcslen(caption)));
    return TRUE;
}

// Retail (RVA 0x97250, mfc140u):
//     if (lpszPageName == NULL) AfxThrowInvalidArgException();
//     if (m_bMode2003) return NULL;
//     CMFCOutlookBarTabCtrl* pOutlookBar = GetUnderlyingWindow();   // vslot 0x750
//     UINT uiPageID = FindAvailablePageID();                        // 0x97f40
//     if (uiPageID == 0xffff) return NULL;
//     CMFCOutlookBarPane* pNewPage = new CMFCOutlookBarPane;        // 0x2b68, ctor 0x980e0
//     pNewPage->Create(this, AFX_DEFAULT_TOOLBAR_STYLE /*0x50402848*/, uiPageID, 0);  // vslot 0x880
//     pNewPage->SetOwner(GetOwner());
//     pNewPage->EnableDocking(dwEnabledDocking);                    // vslot 0x3e8
//     pNewPage->EnableTextLabels(bEnableTextLabels);  // inlined: !m_bMenuMode(+0x10ec) -> m_bTextLabels(+0x10c8), AdjustLayout vslot 0x428
//     pOutlookBar->AddTab(pNewPage, lpszPageName, (UINT)-1, TRUE); // vslot 0x328
//     m_lstCustomPages.AddTail(pNewPage);                           // 0x231e70
//     g_arPageIDs[uiPageID - 0xf000] = TRUE;
//     if (bActivatePage) pOutlookBar->SetActiveTab(pOutlookBar->m_iTabsNum - 1);   // vslot 0x438
//     return pNewPage;
// Deviations: the page and tab-control virtuals are called through the thunks
// of the implementations retail's vftables hold (CMFCOutlookBarPane::Create,
// CMFCToolBar::EnableDocking / AdjustLayout, CMFCBaseTabCtrl::AddTab,
// CMFCOutlookBarTabCtrl::SetActiveTab); the tab count is OpenMFC's
// GetTabsCount() (its tabs live in a side table, not at +0x150).
// Symbol: ?CreateCustomPage@CMFCOutlookBar@@QEAAPEAVCMFCOutlookBarPane@@PEB_WHKH@Z
extern "C" void* MS_ABI impl__CreateCustomPage_CMFCOutlookBar__QEAAPEAVCMFCOutlookBarPane__PEB_WHKH_Z(
    void* pThis, const wchar_t* pageName, int bActivatePage,
    unsigned long dwEnabledDocking, int bEnableTextLabels) {
    if (pageName == nullptr) impl__AfxThrowInvalidArgException__YAXXZ();
    if (pThis == nullptr) return nullptr;
    OutlookBarObject* self = Bar(pThis);
    if (self->m_bMode2003) return nullptr;
    CMFCBaseTabCtrl* pOutlookBar = UnderlyingWindow(self);
    const unsigned int uiPageID = impl__FindAvailablePageID_CMFCOutlookBar__IEAAIXZ(pThis);
    if (uiPageID == 0xffff) return nullptr;

    void* pNewPage = ::operator new(0x2b68, std::nothrow);
    if (pNewPage != nullptr) impl___0CMFCOutlookBarPane__QEAA_XZ(pNewPage);
    if (pNewPage == nullptr) return nullptr;   // retail would fault on the NULL page
    openmfc::detail::Virtual<272>(impl__Create_CMFCOutlookBarPane__UEAAHPEAVCWnd__KIK_Z)(pNewPage, self, 0x50402848, uiPageID, 0);
    CopyOwner(pNewPage, self);
    openmfc::detail::Virtual<125>(impl__EnableDocking_CMFCToolBar__UEAAXK_Z)(static_cast<CMFCToolBar*>(pNewPage), dwEnabledDocking);
    if (At<int>(pNewPage, kOffPaneLocked) == 0) {
        At<int>(pNewPage, kOffPaneTextLabels) = bEnableTextLabels;
        openmfc::detail::Virtual<133>(impl__AdjustLayout_CMFCToolBar__UEAAXXZ)(static_cast<CMFCToolBar*>(pNewPage));
    }
    if (pOutlookBar != nullptr)
        openmfc::detail::Virtual<101>(impl__AddTab_CMFCBaseTabCtrl__UEAAXPEAVCWnd__PEB_WIH_Z)(pOutlookBar, static_cast<CWnd*>(pNewPage), pageName,
                                                                static_cast<unsigned int>(-1), TRUE);
    impl__AddTail_CPtrList__QEAAPEAU__POSITION__PEAX_Z(self->m_lstCustomPages, pNewPage);
    g_outlookBarPageIdUsed[uiPageID - 0xf000] = 1;
    if (bActivatePage && pOutlookBar != nullptr)
        openmfc::detail::Virtual<135>(impl__SetActiveTab_CMFCOutlookBarTabCtrl__UEAAHH_Z)(pOutlookBar, pOutlookBar->GetTabsCount() - 1);
    return pNewPage;
}

// Retail (RVA 0x96b20, mfc140u): operator new(0x568), then the constructor.
// Symbol: ?CreateObject@CMFCOutlookBar@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCOutlookBar__SAPEAVCObject__XZ() {
    auto* bar = new (std::nothrow) OutlookBarObject();
    const openmfc::detail::tables::InstallOnReturn installTable(bar, openmfc::detail::tables::of::CMFCOutlookBar);
    return bar;
}

// Symbol: ?OnPaint@CMFCOutlookBar@@IEAAXXZ
// The mfc140u map did not resolve this symbol. The ANSI twin resolves the
// export at entry RVA 0xaa30 (mfc140.dll); its body is shared with
// CAutoHideDockSite::OnPaint and is transcribed here. This uses the exported
// visual-manager pointer mirror instead of retail's GetInstance helper, so it
// does not lazily create a manager; the NULL-this guard is also an OpenMFC
// safety deviation.
extern "C" void MS_ABI impl__OnPaint_CMFCOutlookBar__IEAAXXZ(void* pThis) {
    if (pThis == nullptr)
        return;

    alignas(CPaintDC) unsigned char paintDCStorage[sizeof(CPaintDC)] = {};
    CPaintDC* pPaintDC = reinterpret_cast<CPaintDC*>(paintDCStorage);
    CWnd* pWnd = reinterpret_cast<CWnd*>(pThis);
    impl___0CPaintDC__QEAA_PEAVCWnd___Z(pPaintDC, pWnd);

    alignas(S_Cmemdc) unsigned char memDCStorage[sizeof(S_Cmemdc)] = {};
    S_Cmemdc* pMemDC = reinterpret_cast<S_Cmemdc*>(memDCStorage);
    impl___0CMemDC__QEAA_AEAVCDC__PEAVCWnd___Z(pMemDC, pPaintDC, pWnd);
    CDC* pDC = pMemDC->m_bMemDC
        ? reinterpret_cast<CDC*>(&pMemDC->m_dcMem)
        : static_cast<CDC*>(pMemDC->m_dc);

    RECT rectClient = { 0, 0, 0, 0 };
    ::GetClientRect(static_cast<OutlookBar*>(pThis)->m_hWnd, &rectClient);
    CMFCVisualManager* pVisualManager = static_cast<CMFCVisualManager*>(
        impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
    if (pVisualManager != nullptr) {
        openmfc::detail::Virtual<15>(impl__OnFillBarBackground_CMFCVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect__2H_Z)(
            pVisualManager, pDC, reinterpret_cast<CBasePane*>(pThis),
            CRect(rectClient), CRect(rectClient), FALSE);
    }

    impl___1CMemDC__UEAA_XZ(pMemDC);
    impl___1CPaintDC__UEAA_XZ(pPaintDC);
}

// Retail (RVA 0x97fc0, mfc140u):
//     CMFCOutlookBarTabCtrl* pTabWnd = DYNAMIC_DOWNCAST(CMFCOutlookBarTabCtrl,
//                                                       GetUnderlyingWindow());   // vslot 0x750
//     if (pTabWnd->GetTabsNum() > 1)                                // vslot 0x368 (m_iTabsNum)
//         return CBaseTabbedPane::FloatTab(pBar, nTabID, dockMethod, bHide);   // 0x13950
//     return FALSE;
// Retail dereferences a NULL downcast result; here it returns FALSE.  The tab
// count is OpenMFC's GetTabsCount() (as in docking/CTabbedPane.cpp).
// Symbol: ?FloatTab@CMFCOutlookBar@@UEAAHPEAVCWnd@@HW4AFX_DOCK_METHOD@@H@Z
extern "C" int MS_ABI impl__FloatTab_CMFCOutlookBar__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
    void* pThis, void* pWnd, int nTabID, int dockMethod, int bHide) {
    if (pThis == nullptr) return FALSE;
    OutlookBarObject* self = Bar(pThis);
    CMFCBaseTabCtrl* pTabWnd = UnderlyingWindow(self);
    if (pTabWnd == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pTabWnd, impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ()))
        return FALSE;
    if (pTabWnd->GetTabsCount() > 1)
        return impl__FloatTab_CBaseTabbedPane__UEAAHPEAVCWnd__HW4AFX_DOCK_METHOD__H_Z(
            self, static_cast<CWnd*>(pWnd), nTabID, dockMethod, bHide);
    return FALSE;
}

// Symbol: ?GetTabArea@CMFCOutlookBar@@UEBAXAEAVCRect@@0@Z
// Retail (RVA 0x96d50, mfc140u):
//     rectTabAreaTop.SetRectEmpty();  rectTabAreaBottom.SetRectEmpty();
//     if (CanFloat()) {                                             // vslot 0x3a8
//         if (m_pTabWnd) m_pTabWnd->GetTabArea(rectTabAreaTop, rectTabAreaBottom);   // vslot 0x2e0
//     } else {
//         ::GetClientRect(m_hWnd, rectTabAreaTop);
//         ClientToScreen(rectTabAreaTop);                           // 0x2a3310
//     }
// The tab control's slot holds CMFCOutlookBarTabCtrl::GetTabArea (0x9d860).
extern "C" void MS_ABI impl__GetTabArea_CMFCOutlookBar__UEBAXAEAVCRect__0_Z(
    const void* pThis, CRect& rectTabAreaTop, CRect& rectTabAreaBottom) {
    ::SetRectEmpty(AsRect(rectTabAreaTop));
    ::SetRectEmpty(AsRect(rectTabAreaBottom));
    if (pThis == nullptr) return;
    const OutlookBarObject* self = Bar(pThis);
    if (openmfc::detail::Virtual<117>(impl__CanFloat_CBaseTabbedPane__UEBAHXZ)(self)) {
        if (self->TabWnd() != nullptr)
            openmfc::detail::Virtual<92>(impl__GetTabArea_CMFCOutlookBarTabCtrl__UEBAXAEAVCRect__0_Z)(self->TabWnd(), rectTabAreaTop, rectTabAreaBottom);
    } else {
        ::GetClientRect(self->m_hWnd, AsRect(rectTabAreaTop));
        impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(self, AsRect(rectTabAreaTop));
    }
}

// Symbol: ?GetDockingStatus@CMFCOutlookBar@@UEAA?AW4AFX_CS_STATUS@@VCPoint@@H@Z
// Retail (RVA 0x970e0, mfc140u):
//     if (m_pTabWnd == NULL) return CS_NOTHING;                     // 0
//     if (m_pTabWnd->GetTabsNum() == 0 ||                           // vslot 0x368
//         m_pTabWnd->GetVisibleTabsNum() == 0) return CS_DELAY_DOCK_TO_TAB;   // vslot 0x358; 3
//     int nHitTest = HitTest(pt, TRUE);                             // vslot 0x678 (CDockablePane::HitTest)
//     CRect rectTabAreaTop, rectTabAreaBottom;
//     GetTabArea(rectTabAreaTop, rectTabAreaBottom);                // vslot 0x668 (this class)
//     if (!rectTabAreaTop.IsRectEmpty())    rectTabAreaTop.bottom += nSensitivity;
//     if (!rectTabAreaBottom.IsRectEmpty()) rectTabAreaBottom.top -= nSensitivity;
//     if (nHitTest == HTCAPTION /*2*/ || rectTabAreaTop.PtInRect(pt) ||
//         rectTabAreaBottom.PtInRect(pt)) return CS_DELAY_DOCK_TO_TAB;
//     AFX_CS_STATUS status = CDockablePane::GetDockingStatus(pt, nSensitivity);   // 0x45ec0
//     if (!CanFloat() && status == CS_DELAY_DOCK /*2*/) status = CS_NOTHING;   // vslot 0x3a8
//     return status;
// The CPoint is passed by value in RDX (modeled as the 8-byte pointer-sized
// argument the neighbouring docking thunks use).
extern "C" int MS_ABI impl__GetDockingStatus_CMFCOutlookBar__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z(
    const void* pThis, long long point, int nSensitivity) {
    if (pThis == nullptr) return 0;
    OutlookBarObject* self = const_cast<OutlookBarObject*>(Bar(pThis));
    CMFCBaseTabCtrl* pTabWnd = self->TabWnd();
    if (pTabWnd == nullptr) return 0;
    if (pTabWnd->GetTabsCount() == 0 || openmfc::detail::Virtual<107>(impl__GetVisibleTabsNum_CMFCBaseTabCtrl__UEBAHXZ)(pTabWnd) == 0)
        return 3;
    void* pointArg = nullptr;
    static_assert(sizeof(pointArg) == sizeof(point), "CPoint by value");
    std::memcpy(&pointArg, &point, sizeof(point));
    POINT pt;
    std::memcpy(&pt, &point, sizeof(pt));
    const int nHitTest = openmfc::detail::Virtual<207>(impl__HitTest_CDockablePane__UEAAHVCPoint__H_Z)(self, pointArg, TRUE);
    CRect rectTabAreaTop(0, 0, 0, 0);
    CRect rectTabAreaBottom(0, 0, 0, 0);
    openmfc::detail::Virtual<205>(impl__GetTabArea_CMFCOutlookBar__UEBAXAEAVCRect__0_Z)(self, rectTabAreaTop, rectTabAreaBottom);
    if (!::IsRectEmpty(AsRect(rectTabAreaTop))) rectTabAreaTop.bottom += nSensitivity;
    if (!::IsRectEmpty(AsRect(rectTabAreaBottom))) rectTabAreaBottom.top -= nSensitivity;
    if (nHitTest == 2 || ::PtInRect(AsRect(rectTabAreaTop), pt) || ::PtInRect(AsRect(rectTabAreaBottom), pt))
        return 3;
    int status = impl__GetDockingStatus_CDockablePane__UEAA_AW4AFX_CS_STATUS__VCPoint__H_Z(self, pointArg, nSensitivity);
    if (!openmfc::detail::Virtual<117>(impl__CanFloat_CBaseTabbedPane__UEBAHXZ)(self) && status == 2)
        status = 0;
    return status;
}

// Symbol: ?LoadState@CMFCOutlookBar@@UEAAHPEB_WHI@Z
// Retail (RVA 0x97530, mfc140u):
//     CBaseTabbedPane::LoadState(lpszProfileName, nIndex, uiID);    // 0x13ee0, result ignored
//     CString strProfileName = ::AFXGetRegPath(L"MFCOutlookBars", lpszProfileName);   // 0xd2070
//     if (nIndex == -1) nIndex = GetDlgCtrlID();
//     CString strSection;
//     if (uiID == (UINT)-1) strSection.Format(L"%TsMFCOutlookBar-%d", strProfileName, nIndex);
//     else                  strSection.Format(L"%TsMFCOutlookBar-%d%x", strProfileName, nIndex, uiID);
//     LPBYTE lpbData = NULL; UINT uiDataSize;
//     CSettingsStoreSP regSP;
//     CSettingsStore& reg = regSP.Create(FALSE, TRUE);             // 0x12a550
//     if (!reg.Open(strSection)) return FALSE;                     // vslot 0x30
//     if (!reg.Read(L"MFCOutlookCustomPages", &lpbData, &uiDataSize)) return FALSE;   // vslot 0x98
//     try {
//         CMFCOutlookBarTabCtrl* pOutlookBar = GetUnderlyingWindow();   // vslot 0x750
//         CMemFile file(lpbData, uiDataSize);                      // 0x22aec0
//         CArchive ar(&file, CArchive::load);                      // 0x1d1550
//         int nCount; ar >> nCount;
//         for (int i = 0; i < nCount; i++) {
//             int iId; CString strName;  ar >> iId;  ar >> strName; // 0x1b5e4
//             CMFCOutlookBarPane* pPage = new CMFCOutlookBarPane;  // 0x2b68, 0x980e0
//             pPage->Create(this, 0x50402808, iId, 0);             // vslot 0x880
//             pPage->SetOwner(GetOwner());
//             pPage->LoadState(lpszProfileName, iId, iId);         // vslot 0x468
//             m_lstCustomPages.AddTail(pPage);
//             pOutlookBar->AddTab(pPage, strName, (UINT)-1, TRUE); // vslot 0x328
//             g_arPageIDs[iId - 0xf000] = TRUE;
//         }
//         int nVisiblePageButtons; ar >> nVisiblePageButtons;
//         pOutlookBar->m_nVisiblePageButtons /*+0x3c4*/ = nVisiblePageButtons;
//     } catch (CMemoryException*) / catch (CArchiveException*) { ... }
//     free(lpbData);
//     return TRUE;
// The settings store transfers ownership of the byte array to the caller.
extern "C" int MS_ABI impl__LoadState_CMFCOutlookBar__UEAAHPEB_WHI_Z(
    void* pThis, const wchar_t* profileName, int nIndex, unsigned int uiID) {
    if (pThis == nullptr) return FALSE;
    OutlookBarObject* self = Bar(pThis);
    impl__LoadState_CBaseTabbedPane__MEAAHPEB_WHI_Z(self, profileName, nIndex, uiID);
    CString strProfileName;
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        &strProfileName, kRegEntryName, profileName);
    if (nIndex == -1) nIndex = impl__GetDlgCtrlID_CWnd__QEBAHXZ(self);
    CString strSection;
    FormatSection(strSection, strProfileName, nIndex, uiID);

    unsigned char* lpbData = nullptr;
    unsigned int uiDataSize = 0;
    SettingsStoreSP regSP;
    void* pStore = regSP.Create(FALSE, TRUE);
    if (pStore == nullptr || !openmfc::detail::Virtual<6>(impl__Open_CSettingsStore__UEAAHPEB_W_Z)(pStore, strSection)) return FALSE;
    if (!openmfc::detail::Virtual<19>(impl__Read_CSettingsStore__UEAAHPEB_WPEAPEAEPEAI_Z)(pStore, kCustomPagesEntry, &lpbData, &uiDataSize))
        return FALSE;

    {
        CMFCBaseTabCtrl* pOutlookBar = UnderlyingWindow(self);
        alignas(16) unsigned char fileStorage[sizeof(CMemFile)];
        CMemFile* pFile = static_cast<CMemFile*>(impl___0CMemFile__QEAA_PEAEII_Z(fileStorage, lpbData, uiDataSize, 0));
        alignas(16) unsigned char arStorage[sizeof(CArchive)];
        CArchive* pAr = static_cast<CArchive*>(impl___0CArchive__QEAA_PEAVCFile__IHPEAX_Z(
            arStorage, pFile, 1 /* CArchive::load */, 0x1000, nullptr));
        int nCount = 0;
        *pAr >> nCount;
        for (int i = 0; i < nCount; i++) {
            int iId = 0;
            CString strName;
            *pAr >> iId;
            *pAr >> strName;
            void* pPage = ::operator new(0x2b68, std::nothrow);
            if (pPage == nullptr) continue;   // retail would fault on the NULL page
            impl___0CMFCOutlookBarPane__QEAA_XZ(pPage);
            openmfc::detail::Virtual<272>(impl__Create_CMFCOutlookBarPane__UEAAHPEAVCWnd__KIK_Z)(pPage, self, 0x50402808, static_cast<unsigned int>(iId), 0);
            CopyOwner(pPage, self);
            openmfc::detail::Virtual<141>(impl__LoadState_CMFCToolBar__UEAAHPEB_WHI_Z)(static_cast<CMFCToolBar*>(pPage), profileName, iId,
                                                         static_cast<unsigned int>(iId));
            impl__AddTail_CPtrList__QEAAPEAU__POSITION__PEAX_Z(self->m_lstCustomPages, pPage);
            if (pOutlookBar != nullptr)
                openmfc::detail::Virtual<101>(impl__AddTab_CMFCBaseTabCtrl__UEAAXPEAVCWnd__PEB_WIH_Z)(pOutlookBar, static_cast<CWnd*>(pPage), strName,
                                                                        static_cast<unsigned int>(-1), TRUE);
            const unsigned int slot = static_cast<unsigned int>(iId) - 0xf000u;
            if (slot < sizeof(g_outlookBarPageIdUsed))   // retail indexes unchecked
                g_outlookBarPageIdUsed[slot] = 1;
        }
        int nVisiblePageButtons = 0;
        *pAr >> nVisiblePageButtons;
        if (pOutlookBar != nullptr)
            At<int>(pOutlookBar, kOffVisiblePageButtons) = nVisiblePageButtons;
        impl___1CArchive__QEAA_XZ(pAr);
        impl___1CMemFile__UEAA_XZ(pFile);
    }
    delete[] lpbData;
    return TRUE;
}

// Symbol: ?OnCreate@CMFCOutlookBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
// Retail (RVA 0x96de0, mfc140u):
//     if (CDockablePane::OnCreate(lpCreateStruct) == -1) return -1;   // 0x403a0
//     CRect rectDummy(0, 0, lpCreateStruct->cx, lpCreateStruct->cy);
//     if (m_pTabWnd != NULL) AfxThrowInvalidArgException();
//     m_pTabWnd = new CMFCOutlookBarTabCtrl;                         // 0x2df8, ctor 0x9ba30
//     m_pTabWnd->+0xe8 = TRUE;
//     if (!m_pTabWnd->Create(rectDummy, this, 101)) {               // vslot 0x5e8
//         delete m_pTabWnd;  m_pTabWnd = NULL;  return -1;          // vslot 1
//     }
//     m_pTabWnd->m_pDockingBarWrapperRTC /*+0x288*/ = RUNTIME_CLASS(CMFCOutlookBarPaneAdapter);
//     if (CanFloat()) m_pTabWnd->HideSingleTab(TRUE);               // vslots 0x3a8, 0x558
//     return 0;
// The tab-control virtuals go through the thunks of the implementations its
// retail vftable holds (CMFCOutlookBarTabCtrl::Create 0x9bc60,
// CMFCBaseTabCtrl::HideSingleTab 0x19ea0).  The failure path destroys the
// control with the exported destructor and frees it.
extern "C" int MS_ABI impl__OnCreate_CMFCOutlookBar__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* pCreateStruct) {
    if (pThis == nullptr || pCreateStruct == nullptr) return -1;
    OutlookBarObject* self = Bar(pThis);
    if (impl__OnCreate_CDockablePane__IEAAHPEAUtagCREATESTRUCTW___Z(self, pCreateStruct) == -1) return -1;
    const RECT rectDummy = { 0, 0, pCreateStruct->cx, pCreateStruct->cy };
    if (self->TabWnd() != nullptr) impl__AfxThrowInvalidArgException__YAXXZ();
    void* pTab = ::operator new(0x2df8, std::nothrow);
    if (pTab != nullptr) impl___0CMFCOutlookBarTabCtrl__QEAA_XZ(pTab);
    if (pTab == nullptr) return -1;   // retail would fault on the NULL control
    self->TabWndSlot() = static_cast<CMFCBaseTabCtrl*>(pTab);
    At<int>(pTab, kOffTabFlagE8) = TRUE;
    if (!openmfc::detail::Virtual<189>(impl__Create_CMFCOutlookBarTabCtrl__UEAAHAEBVCRect__PEAVCWnd__I_Z)(pTab, rectDummy, self, 101)) {
        impl___1CMFCOutlookBarTabCtrl__UEAA_XZ(pTab);
        ::operator delete(pTab);
        self->TabWndSlot() = nullptr;
        return -1;
    }
    At<CRuntimeClass*>(pTab, kOffTabWrapperRTC) = impl__GetThisClass_CMFCOutlookBarPaneAdapter__SAPEAUCRuntimeClass__XZ();
    if (openmfc::detail::Virtual<117>(impl__CanFloat_CBaseTabbedPane__UEBAHXZ)(self))
        openmfc::detail::Virtual<171>(impl__HideSingleTab_CMFCBaseTabCtrl__UEAAXH_Z)(static_cast<CMFCBaseTabCtrl*>(pTab), TRUE);
    return 0;
}

// Symbol: ?RemoveCustomPage@CMFCOutlookBar@@QEAAHIPEAVCMFCOutlookBarTabCtrl@@@Z
// Retail (RVA 0x97400, mfc140u):
//     if (m_bMode2003) return FALSE;
//     CMFCOutlookBarTabCtrl* pOutlookBar = DYNAMIC_DOWNCAST(CMFCOutlookBarTabCtrl, GetUnderlyingWindow());
//     if (pOutlookBar == NULL) return FALSE;
//     CMFCOutlookBarPane* pPage = DYNAMIC_DOWNCAST(CMFCOutlookBarPane,
//                                  pTargetWnd->GetTabWndNoWrapper(uiPage));   // vslot 0x378
//     if (pPage == NULL) return FALSE;
//     POSITION pos = m_lstCustomPages.Find(pPage);                  // inlined walk from +0x520
//     if (pos == NULL) return FALSE;
//     int nIdx = pPage->GetDlgCtrlID() - 0xf000;
//     if ((UINT)nIdx > 99) return FALSE;
//     g_arPageIDs[nIdx] = FALSE;
//     m_lstCustomPages.RemoveAt(pos);                               // 0x2320d0
//     BOOL bSave = pTargetWnd->+0x1e4;  pTargetWnd->+0x1e4 = TRUE;
//     pTargetWnd->RemoveTab(uiPage, TRUE);                          // vslot 0x340
//     pTargetWnd->+0x1e4 = bSave;
//     delete pPage;                                                 // vslot 1
//     return TRUE;
// pTargetWnd's virtuals go through the CMFCBaseTabCtrl thunks its retail
// vftable holds (GetTabWndNoWrapper 0x16780, RemoveTab 0x16220).
extern "C" int MS_ABI impl__RemoveCustomPage_CMFCOutlookBar__QEAAHIPEAVCMFCOutlookBarTabCtrl___Z(
    void* pThis, unsigned int uiPage, void* pTargetWnd) {
    if (pThis == nullptr) return FALSE;
    OutlookBarObject* self = Bar(pThis);
    if (self->m_bMode2003) return FALSE;
    CMFCBaseTabCtrl* pOutlookBar = UnderlyingWindow(self);
    if (pOutlookBar == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pOutlookBar, impl__GetThisClass_CMFCOutlookBarTabCtrl__SAPEAUCRuntimeClass__XZ()))
        return FALSE;
    if (pTargetWnd == nullptr) return FALSE;   // retail faults
    CMFCBaseTabCtrl* pTarget = static_cast<CMFCBaseTabCtrl*>(pTargetWnd);
    CWnd* pPage = openmfc::detail::Virtual<111>(impl__GetTabWndNoWrapper_CMFCBaseTabCtrl__UEBAPEAVCWnd__H_Z)(pTarget, static_cast<int>(uiPage));
    if (pPage == nullptr ||
        !impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPage, impl__GetThisClass_CMFCOutlookBarPane__SAPEAUCRuntimeClass__XZ()))
        return FALSE;
    PtrNode* pNode = ListHead(self);
    while (pNode != nullptr && pNode->data != pPage) pNode = pNode->pNext;
    if (pNode == nullptr) return FALSE;
    const unsigned int nIdx = static_cast<unsigned int>(impl__GetDlgCtrlID_CWnd__QEBAHXZ(pPage) - 0xf000);
    if (nIdx > 99) return FALSE;
    g_outlookBarPageIdUsed[nIdx] = 0;
    impl__RemoveAt_CPtrList__QEAAXPEAU__POSITION___Z(self->m_lstCustomPages, reinterpret_cast<__POSITION*>(pNode));
    const int bSave = At<int>(pTarget, kOffTabDontDestroy);
    At<int>(pTarget, kOffTabDontDestroy) = TRUE;
    openmfc::detail::Virtual<104>(impl__RemoveTab_CMFCBaseTabCtrl__UEAAHHH_Z)(pTarget, static_cast<int>(uiPage), TRUE);
    At<int>(pTarget, kOffTabDontDestroy) = bSave;
    DeleteCObject(pPage);
    return TRUE;
}

// Symbol: ?SaveState@CMFCOutlookBar@@UEAAHPEB_WHI@Z
// Retail (RVA 0x97aa0, mfc140u):
//     CBaseTabbedPane::SaveState(lpszProfileName, nIndex, uiID);    // 0x13fa0, result ignored
//     for (POSITION pos = m_lstCustomPages.GetHeadPosition(); pos;) {
//         CMFCOutlookBarPane* pPage = m_lstCustomPages.GetNext(pos);
//         int iId = pPage->GetDlgCtrlID();
//         pPage->SaveState(lpszProfileName, iId, iId);              // vslot 0x470
//     }
//     CString strProfileName = ::AFXGetRegPath(L"MFCOutlookBars", lpszProfileName);
//     if (nIndex == -1) nIndex = GetDlgCtrlID();
//     CString strSection;  strSection.Format(...);                  // as LoadState
//     try {
//         CMemFile file;                                            // 0x22ae70 (grow 0x400)
//         { CArchive ar(&file, CArchive::store);                    // 0x1d1550
//           ar << (int)m_lstCustomPages.GetCount();                 // +0x530
//           for (pos = head; pos;) {
//               CMFCOutlookBarPane* pPage = m_lstCustomPages.GetNext(pos);
//               ar << pPage->GetDlgCtrlID();
//               CString strName;
//               if (pPage->IsTabbed())                              // vslot 0x2e8 (CPane::IsTabbed)
//                   pPage->GetWindowText(strName);
//               else
//                   CWnd::FromHandle(::GetParent(pPage->m_hWnd))->GetWindowText(strName);
//               ar << strName;                                      // 0x1b818
//           }
//           CMFCOutlookBarTabCtrl* pOutlookBar = GetUnderlyingWindow();   // vslot 0x750
//           ar << (pOutlookBar ? pOutlookBar->m_nVisiblePageButtons /*+0x3c4*/ : -1);
//           ar.Flush(); }                                           // 0x1d1be0, ~CArchive 0x1d1700
//         UINT uiDataSize = (UINT)file.GetLength();  LPBYTE lpbData = file.Detach();
//         if (lpbData) {
//             CSettingsStoreSP regSP;  CSettingsStore& reg = regSP.Create(FALSE, FALSE);
//             if (reg.CreateKey(strSection))                        // vslot 0x28
//                 reg.Write(L"MFCOutlookCustomPages", lpbData, uiDataSize);   // vslot 0x60
//             free(lpbData);
//         }
//     } catch (CMemoryException*) / catch (CArchiveException*) { ... }
//     return TRUE;
// Deviations as LoadState (thunks for the virtuals, no catch arms).  OpenMFC's
// CMemFile grows with realloc, so the detached buffer is freed with free as
// in retail.
extern "C" int MS_ABI impl__SaveState_CMFCOutlookBar__UEAAHPEB_WHI_Z(
    void* pThis, const wchar_t* profileName, int nIndex, unsigned int uiID) {
    if (pThis == nullptr) return FALSE;
    OutlookBarObject* self = Bar(pThis);
    impl__SaveState_CBaseTabbedPane__MEAAHPEB_WHI_Z(self, profileName, nIndex, uiID);
    for (PtrNode* pNode = ListHead(self); pNode != nullptr;) {
        void* pPage = pNode->data;
        pNode = pNode->pNext;
        const int iId = impl__GetDlgCtrlID_CWnd__QEBAHXZ(static_cast<CWnd*>(pPage));
        openmfc::detail::Virtual<142>(impl__SaveState_CMFCToolBar__UEAAHPEB_WHI_Z)(static_cast<CMFCToolBar*>(pPage), profileName, iId,
                                                     static_cast<unsigned int>(iId));
    }
    CString strProfileName;
    impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
        &strProfileName, kRegEntryName, profileName);
    if (nIndex == -1) nIndex = impl__GetDlgCtrlID_CWnd__QEBAHXZ(self);
    CString strSection;
    FormatSection(strSection, strProfileName, nIndex, uiID);

    alignas(16) unsigned char fileStorage[sizeof(CMemFile)];
    CMemFile* pFile = static_cast<CMemFile*>(impl___0CMemFile__QEAA_I_Z(fileStorage, 0x400));
    {
        alignas(16) unsigned char arStorage[sizeof(CArchive)];
        CArchive* pAr = static_cast<CArchive*>(impl___0CArchive__QEAA_PEAVCFile__IHPEAX_Z(
            arStorage, pFile, 0 /* CArchive::store */, 0x1000, nullptr));
        *pAr << static_cast<int>(ListCount(self));
        for (PtrNode* pNode = ListHead(self); pNode != nullptr;) {
            CWnd* pPage = static_cast<CWnd*>(pNode->data);
            pNode = pNode->pNext;
            *pAr << impl__GetDlgCtrlID_CWnd__QEBAHXZ(pPage);
            CString strName;
            if (openmfc::detail::Virtual<93>(impl__IsTabbed_CPane__UEBAHXZ)(static_cast<CPane*>(pPage))) {
                impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pPage, &strName);
            } else {
                CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pPage->m_hWnd));
                if (pParent != nullptr)   // retail faults on NULL
                    impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(pParent, &strName);
            }
            *pAr << strName;
        }
        CMFCBaseTabCtrl* pOutlookBar = UnderlyingWindow(self);
        *pAr << (pOutlookBar != nullptr ? At<int>(pOutlookBar, kOffVisiblePageButtons) : -1);
        impl__Flush_CArchive__QEAAXXZ(pAr);
        impl___1CArchive__QEAA_XZ(pAr);
    }
    const unsigned int uiDataSize = static_cast<unsigned int>(openmfc::detail::Virtual<15>(impl__GetLength_CMemFile__UEBA_KXZ)(pFile));
    unsigned char* lpbData = impl__Detach_CMemFile__QEAAPEAEXZ(pFile);
    if (lpbData != nullptr) {
        SettingsStoreSP regSP;
        void* pStore = regSP.Create(FALSE, FALSE);
        if (pStore != nullptr && openmfc::detail::Virtual<5>(impl__CreateKey_CSettingsStore__UEAAHPEB_W_Z)(pStore, strSection))
            openmfc::detail::Virtual<12>(impl__Write_CSettingsStore__UEAAHPEB_WPEAEI_Z)(pStore, kCustomPagesEntry, lpbData, uiDataSize);
        std::free(lpbData);
    }
    impl___1CMemFile__UEAA_XZ(pFile);
    return TRUE;
}

// Symbol: ?SetButtonsFont@CMFCOutlookBar@@QEAAXPEAVCFont@@H@Z
// Retail (RVA 0x97f90, mfc140u):
//     m_pFontButtons /*+0x558*/ = pFont;
//     if (bRedraw && m_hWnd) ::RedrawWindow(m_hWnd, NULL, NULL,
//                                           RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN|RDW_FRAME /*0x585*/);
extern "C" void MS_ABI impl__SetButtonsFont_CMFCOutlookBar__QEAAXPEAVCFont__H_Z(
    void* pThis, CFont* pFont, int bRedraw) {
    if (pThis == nullptr) return;
    OutlookBarObject* self = Bar(pThis);
    self->m_pFontButtons = pFont;
    if (bRedraw && self->m_hWnd != nullptr)
        ::RedrawWindow(self->m_hWnd, nullptr, nullptr, 0x585);
}
