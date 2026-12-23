// CMFCTasksPaneFrameWnd — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp
//
// Every body below marked "decoded from retail" was transcribed from the
// retail export disassembly (disas.py against mfc140.dll, the ANSI twin of the
// mfc140u.dll OpenMFC reimplements).  Function bodies are byte-identical
// between the two images; only the RVAs differ.  Every RVA quoted is a
// FUNCTION ENTRY unless the text says otherwise.  The mfc140.dll RVA is the
// one quoted throughout, and every export's mfc140u entry is added beside it.
// Seven of those mfc140u entries (OnNcPaint, OnNeedTipText, OnPressButtons,
// OnTrackCaptionButtons, SetCaptionButtons, SetTaskPaneCaptionButtons,
// StopCaptionButtonsTracking) are NOT in mfc140u_rva_symbols.json; they were
// read straight from mfc140u.dll's export address table by ordinal (ordrva.py)
// and each disassembles to the same body as its mfc140.dll twin.
// EVERY address in this file not explicitly labelled "mfc140u" -- callee
// entries, .rdata vftables, .data runtime-class descriptors -- is an
// mfc140.dll address and must not be looked up in mfc140u.
//
// ---------------------------------------------------------------------------
// Retail CMFCTasksPaneFrameWnd instance layout
//
// The shipping header (atlmfc/include/afxtaskspaneframewnd.h, class at line
// 32) declares a single data member, `BOOL m_bMenuBtnPressed` (line 61), after
// the CPaneFrameWnd base.
// The retail constructor ??0CMFCTasksPaneFrameWnd@@QEAA@XZ (RVA 0x14a6d0
// mfc140.dll / 0x14c060 mfc140u) is:
//
//     CPaneFrameWnd::CPaneFrameWnd();                  // call 0xad6d0 (mfc140.dll)
//     m_bMenuBtnPressed /*+0x258*/ = FALSE;            // movl $0x0,0x258(%rbx)
//     vfptr = &CMFCTasksPaneFrameWnd::vftable;         // mov %rax,(%rbx)
//
// and ?CreateObject@CMFCTasksPaneFrameWnd@@SAPEAVCObject@@XZ (RVA 0x14a660
// mfc140.dll / 0x14bff0 mfc140u) allocates `mov $0x260,%ecx` bytes, which is
// also the m_nObjectSize customize/RuntimeClasses.cpp records (608).  So:
//   +0x000  CPaneFrameWnd sub-object (retail sizeof 0x258)
//   +0x258  BOOL m_bMenuBtnPressed
//   sizeof == 0x260
// Retail OnPressButtons writes the same +0x258 dword (TRUE around the
// OnPressOtherButton call, then FALSE); retail OnTrackCaptionButtons and
// StopCaptionButtonsTracking read it.  (This file's OnPressButtons never
// reaches the write -- see its note.)
//
// OpenMFC's CPaneFrameWnd (include/openmfc/afxmfc.h) is retail-sized (0x258,
// static_assert in docking/CPaneFrameWnd.cpp), so the file-local
// TasksPaneFrameWnd class below is the 0x260-byte object.  The retail
// CPaneFrameWnd members these bodies reach -- m_lstCaptionButtons (+0x180),
// m_bPinned (+0xfc), m_dwCaptionButtons (+0x12c) -- live in that class's
// this-keyed side table (PaneFrameState, detail/CPaneFrameWndSupport.h),
// guarded by g_other6Mutex; the caption list's front is the retail head.
//
// Retail CMFCTasksPaneFrameWnd vftable (mfc140.dll .rdata 0x312bb8, the
// address the constructor stores at +0), slots the bodies below touch:
//   0x328 SetCaptionButtons (this class)   0x360 CPaneFrameWnd::GetPane
//   0x388 CalcBorderSize (this class)      0x438 OnDrawBorder (this class)
//   0x440 OnDrawCaptionButtons (this)      0x460 OnPressButtons (this class)
//   0x470 AddButton (this class)           0x478 OnTrackCaptionButtons (this)
//   0x480 StopCaptionButtonsTracking (this class)
// Retail CMFCTasksPane vftable (mfc140.dll .rdata 0x311408, stored by
// ??0CMFCTasksPane@@QEAA@XZ): 0x750 OnPressBackButton, 0x758
// OnPressForwardButton, 0x768 OnPressOtherButton.
// Virtual calls are made statically to the exported thunk (this DLL has no
// retail-shaped vtable for these objects); each body says where.
// An indirect `call *0x1802c5bd0` in the mfc140.dll listings is the CFG
// dispatch (__guard_dispatch_icall_fptr), not an import.
// ---------------------------------------------------------------------------

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/CPaneFrameWndSupport.h"          // PaneFrameState side table (caption list, m_dwCaptionButtons)
#include "detail/CMFCCaptionMenuButtonSupport.h"  // S_Cmfccaptionmenubutton (retail 0x48-byte layout)
#include "detail/CMFCTasksPaneSupport.h"          // S_MfcFeature20Impl (retail CMFCTasksPane view)

#include <cstring>
#include <vector>

#include <memory>
#include <mutex>
#include <new>

#include <cstddef>
#include <type_traits>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

// ---------------------------------------------------------------------------
// Sibling exports.  Each was located with grep before being declared here; the
// declaration follows the mangled name.
// ---------------------------------------------------------------------------
// docking/CPaneFrameWnd.cpp
extern "C" void  MS_ABI impl__OnDrawBorder_CPaneFrameWnd__MEAAXPEAVCDC___Z(void* pThis, void* pDC);
extern "C" void  MS_ABI impl__OnTrackCaptionButtons_CPaneFrameWnd__MEAAXVCPoint___Z(void* pThis, CPoint point);
extern "C" void  MS_ABI impl__StopCaptionButtonsTracking_CPaneFrameWnd__MEAAXXZ(void* pThis);
extern "C" void  MS_ABI impl__UpdateTooltips_CPaneFrameWnd__IEAAXXZ(void* pThis);
extern "C" void  MS_ABI impl__OnNcPaint_CPaneFrameWnd__IEAAXXZ(void* pThis);
extern "C" void  MS_ABI impl__OnPressButtons_CPaneFrameWnd__MEAAXI_Z(void* pThis, unsigned int uiID);
extern "C" void  MS_ABI impl__AddButton_CPaneFrameWnd__MEAAXI_Z(void* pThis, unsigned int uiID);
extern "C" void* MS_ABI impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ(void* pThis);
// taskspane/CMFCTasksPane.cpp
extern "C" void  MS_ABI impl__OnPressBackButton_CMFCTasksPane__UEAAXXZ(CMFCTasksPane* pThis);
extern "C" void  MS_ABI impl__OnPressForwardButton_CMFCTasksPane__UEAAXXZ(CMFCTasksPane* pThis);
extern "C" void  MS_ABI impl__RemoveAllCaptionButtons_CPaneFrameWnd__IEAAXXZ(void* pThis);
extern "C" void  MS_ABI impl__SetCaptionButtonsToolTips_CPaneFrameWnd__IEAAXXZ(void* pThis);
extern "C" void  MS_ABI impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(void* pThis);
// taskspane/CMFCTasksPane.cpp
extern "C" void  MS_ABI impl__OnPressOtherButton_CMFCTasksPane__UEAAXPEAVCMFCCaptionMenuButton__PEAVCWnd___Z(
    CMFCTasksPane* pThis, void* pBtn, CWnd* pWndOwner);
// core/collections/CObList.cpp
// menu/CMFCCaptionMenuButton.cpp
extern "C" void* MS_ABI impl___0CMFCCaptionMenuButton__QEAA_XZ(void* pThis);
// taskspane/RuntimeClasses.cpp / MessageMaps.cpp
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCTasksPane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCTasksPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" const AFX_MSGMAP* MS_ABI impl__GetMessageMap_CMFCTasksPaneFrameWnd__MEBAPEBUAFX_MSGMAP__XZ(const void*);
extern "C" void  MS_ABI impl__CalcBorderSize_CMFCTasksPaneFrameWnd__UEBAXAEAVCRect___Z(const void* pThis, CRect* pRectBorderSize);
// core/runtime/CObject.cpp
extern "C" int   MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(const CObject* pThis, const CRuntimeClass* pClass);
// detail/MfcExceptionsSupport.cpp
extern "C" void  MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();

namespace {

// Layout of the one member this class adds (see the header note above).
struct S_CMFCTasksPaneFrameWnd {
    unsigned char _base[0x258];   // 0x000  CPaneFrameWnd (retail sizeof 0x258)
    BOOL          m_bMenuBtnPressed; // 0x258
    unsigned char _tail[4];       // 0x25c  alignment padding to sizeof 0x260
};
static_assert(offsetof(S_CMFCTasksPaneFrameWnd, m_bMenuBtnPressed) == 0x258,
              "CMFCTasksPaneFrameWnd::m_bMenuBtnPressed: movl $0,0x258(%rbx) in the ctor (0x14a6d0 mfc140.dll)");
static_assert(sizeof(S_CMFCTasksPaneFrameWnd) == 0x260,
              "CMFCTasksPaneFrameWnd sizeof: CreateObject news 0x260 (0x14a660 mfc140.dll)");

// CalcBorderSize hands OpenMFC's CRect to ::SetRect as a RECT, and
// OnTrackCaptionButtons receives CPoint by value (an 8-byte class, which the
// MS x64 ABI passes in a register only if it is trivially copyable; otherwise
// it would travel by hidden reference and mismatch retail callers).
static_assert(sizeof(CRect) == sizeof(RECT), "CRect must have RECT's layout");
static_assert(sizeof(CPoint) == 8 && std::is_trivially_copyable<CPoint>::value,
              "CPoint by value must travel in one register");

inline S_CMFCTasksPaneFrameWnd* Self(void* pThis) {
    return static_cast<S_CMFCTasksPaneFrameWnd*>(pThis);
}

// Retail caption-button ids this class handles (AddButton / OnPressButtons /
// OnNcPaint compare CMFCCaptionButton::m_nHit, +0x20, against them).
constexpr unsigned int kHitBack    = 0x17;   // back button
constexpr unsigned int kHitForward = 0x18;   // forward button
constexpr unsigned int kHitMenu    = 0x19;   // CMFCCaptionMenuButton (tasks menu)

// The C++ object the exported constructor builds: OpenMFC's (retail-sized,
// 0x258-byte) CPaneFrameWnd plus the one retail member.  The overrides are the
// ones OpenMFC's CPaneFrameWnd declares virtual and this class overrides in
// retail (GetRuntimeClass, GetMessageMap, CalcBorderSize).
class TasksPaneFrameWnd : public CPaneFrameWnd {
public:
    BOOL m_bMenuBtnPressed = FALSE;   // +0x258

    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCTasksPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
    }
    void CalcBorderSize(CRect& rect) const override {
        impl__CalcBorderSize_CMFCTasksPaneFrameWnd__UEBAXAEAVCRect___Z(this, &rect);
    }
protected:
    const AFX_MSGMAP* GetMessageMap() const override {
        return impl__GetMessageMap_CMFCTasksPaneFrameWnd__MEBAPEBUAFX_MSGMAP__XZ(this);
    }
};
static_assert(sizeof(CPaneFrameWnd) == 0x258, "CPaneFrameWnd retail size");
static_assert(sizeof(TasksPaneFrameWnd) == 0x260, "CMFCTasksPaneFrameWnd retail size (CreateObject news 0x260)");
static_assert(offsetof(TasksPaneFrameWnd, m_bMenuBtnPressed) == 0x258, "m_bMenuBtnPressed @0x258");
static_assert(sizeof(S_Cmfccaptionmenubutton) == 0x48, "CMFCCaptionMenuButton retail size");
static_assert(offsetof(S_Cmfccaptionmenubutton, m_bOSMenu) == 0x3c, "m_bOSMenu @0x3c");

// Caller holds g_other6Mutex.  Head-to-tail walk of the caption list.
CMFCCaptionButton* FindButton(const PaneFrameState& state, unsigned int nHit) {
    for (const auto& b : state.captionButtons)
        if (b && b->m_nHit == nHit) return b.get();
    return nullptr;
}

}  // namespace

// Symbol: ??0CMFCTasksPaneFrameWnd@@QEAA@XZ
// Retail (RVA 0x14c060 mfc140u): CPaneFrameWnd::CPaneFrameWnd(),
// m_bMenuBtnPressed /*+0x258*/ = FALSE, vfptr store.  OpenMFC's CPaneFrameWnd
// is now retail-sized (0x258, pinned by docking/CPaneFrameWnd.cpp), so the
// file-local TasksPaneFrameWnd below runs the real base constructor inside the
// 0x260-byte allocation and installs its own vtable.
extern "C" void* MS_ABI impl___0CMFCTasksPaneFrameWnd__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCTasksPaneFrameWnd);
    if (pThis == nullptr) return pThis;
    return ::new (pThis) TasksPaneFrameWnd();
}
// Symbol: ??1CMFCTasksPaneFrameWnd@@UEAA@XZ
// Retail (RVA 0x14c0e0 mfc140u), in full:
//     vfptr = &CMFCTasksPaneFrameWnd::vftable;
//     CPaneFrameWnd::~CPaneFrameWnd();              // tail jump 0xad2d0
// The class adds no members needing destruction; the non-virtual explicit
// call runs exactly that base destructor.
extern "C" void MS_ABI impl___1CMFCTasksPaneFrameWnd__UEAA_XZ(void* pThis) {
    if (pThis == nullptr) return;
    static_cast<TasksPaneFrameWnd*>(pThis)->TasksPaneFrameWnd::~TasksPaneFrameWnd();
}

// Symbol: ?AddButton@CMFCTasksPaneFrameWnd@@MEAAXI@Z
// Retail (RVA 0x14c240 mfc140u):
//     for (node = m_lstCaptionButtons.m_pNodeHead /*0x188*/; node; node = node->pNext)
//         if (((CMFCCaptionButton*)node->data)->m_nHit /*+0x20*/ == nHit) break;
//     if (<found a non-NULL button>) return;
//     switch (nHit) {
//     case 0x17: case 0x18:  p = new CMFCCaptionButton (0x38 bytes): m_nHit = nHit,
//                            m_bLeftAlign /*+0x1c*/ = TRUE, m_bEnabled = TRUE, rest 0 / -1;
//     case 0x19:             p = new CMFCCaptionMenuButton (0x48 bytes), default
//                            ctor fields, then m_bOSMenu /*+0x3c*/ = FALSE, m_nHit = 0x19;
//     default:               CPaneFrameWnd::AddButton(nHit); return;   // call 0xb0f50
//     }
//     m_lstCaptionButtons.AddHead(p);          // call 0x231e20
// OpenMFC keeps m_lstCaptionButtons in CPaneFrameWnd's side table
// (PaneFrameState::captionButtons, detail/CPaneFrameWndSupport.h, front ==
// head); the same table docking/CPaneFrameWnd.cpp's AddButton fills.
// Deviation: unlike retail, the 0x17/0x18/0x19 buttons are not marked
// "mini-frame" buttons either way (retail never calls SetMiniFrameButton
// here; the field stays 0, which is what is stored).
extern "C" void MS_ABI impl__AddButton_CMFCTasksPaneFrameWnd__MEAAXI_Z(void* pThis, unsigned int nHit) {
    if (pThis == nullptr) return;
    if (nHit != kHitBack && nHit != kHitForward && nHit != kHitMenu) {
        {
            std::lock_guard<std::mutex> lock(g_other6Mutex);
            if (FindButton(GetState(pThis), nHit) != nullptr) return;
        }
        impl__AddButton_CPaneFrameWnd__MEAAXI_Z(pThis, nHit);
        return;
    }
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    PaneFrameState& state = GetState(pThis);
    if (FindButton(state, nHit) != nullptr) return;
    state.captionButtonsConfigured = true;
    CMFCCaptionButton* pButton = nullptr;
    if (nHit == kHitMenu) {
        void* p = ::operator new(sizeof(S_Cmfccaptionmenubutton));
        impl___0CMFCCaptionMenuButton__QEAA_XZ(p);
        auto* pMenu = static_cast<S_Cmfccaptionmenubutton*>(p);
        pMenu->m_bOSMenu = FALSE;
        pMenu->m_nHit = kHitMenu;
        pButton = static_cast<CMFCCaptionButton*>(p);
    } else {
        pButton = new CMFCCaptionButton(nHit, TRUE);
    }
    state.captionButtons.insert(state.captionButtons.begin(),
                                std::unique_ptr<CMFCCaptionButton>(pButton));
}

// Symbol: ?CalcBorderSize@CMFCTasksPaneFrameWnd@@UEBAXAEAVCRect@@@Z
// Decoded from retail (RVA 0x14ac90 mfc140.dll / 0x14c620 mfc140u), in full:
//     ::SetRect(&rectBorderSize, 3, 3, 3, 3);
// (import slot 0x1802c5398 in mfc140.dll resolves to USER32!SetRect).  The
// frame's own state is not consulted.
extern "C" void MS_ABI impl__CalcBorderSize_CMFCTasksPaneFrameWnd__UEBAXAEAVCRect___Z(const void* pThis, CRect* pRectBorderSize) {
    (void)pThis;
    // OpenMFC's CRect (include/openmfc/afxwin.h) does not derive from RECT but
    // has the same four-int layout, so it is handed to ::SetRect as one.
    ::SetRect(reinterpret_cast<RECT*>(pRectBorderSize), 3, 3, 3, 3);
}

// Symbol: ?CreateObject@CMFCTasksPaneFrameWnd@@SAPEAVCObject@@XZ
// Retail (RVA 0x14bff0 mfc140u):
//     void* p = operator new(0x260);          // call 0x27f0 (??2@YAPEAX_K@Z)
//     if (p) CMFCTasksPaneFrameWnd::CMFCTasksPaneFrameWnd(p);   // call 0x14c060
//     return p;
extern "C" void* MS_ABI impl__CreateObject_CMFCTasksPaneFrameWnd__SAPEAVCObject__XZ() {
    void* p = ::operator new(sizeof(TasksPaneFrameWnd));
    if (p == nullptr) return nullptr;
    return impl___0CMFCTasksPaneFrameWnd__QEAA_XZ(p);
}

// Symbol: ?OnDrawBorder@CMFCTasksPaneFrameWnd@@MEAAXPEAVCDC@@@Z
// Decoded from retail (RVA 0x14ab20 mfc140.dll / 0x14c4b0 mfc140u), in full: a
// single `jmp` to CPaneFrameWnd::OnDrawBorder (0xaff70 mfc140.dll), i.e. the
// override only forwards to the base.  Reproduced as the same direct call.
extern "C" void MS_ABI impl__OnDrawBorder_CMFCTasksPaneFrameWnd__MEAAXPEAVCDC___Z(void* pThis, void* pDC) {
    impl__OnDrawBorder_CPaneFrameWnd__MEAAXPEAVCDC___Z(pThis, pDC);
}

// Symbol: ?OnDrawCaptionButtons@CMFCTasksPaneFrameWnd@@MEAAXPEAVCDC@@@Z
// Retail (RVA 0x14c4c0 mfc140u), in full:
//     for (node = m_lstCaptionButtons.m_pNodeHead /*0x188*/; node; node = node->pNext) {
//         CMFCCaptionButton* b = (CMFCCaptionButton*)node->data;
//         BOOL bMax = (b->m_nHit /*+0x20*/ == 9) ? (m_bPinned /*+0xfc*/ == 0) : TRUE;
//         b->OnDraw(pDC, FALSE, TRUE, bMax, FALSE);        // button vtable +0x30
//     }
// There is no base-class call.  The list and m_bPinned are the CPaneFrameWnd
// side-table fields (PaneFrameState::captionButtons / pinned).  The list is
// snapshotted under the lock and drawn outside it, as the base
// OnDrawCaptionButtons in docking/CPaneFrameWnd.cpp does.
extern "C" void MS_ABI impl__OnDrawCaptionButtons_CMFCTasksPaneFrameWnd__MEAAXPEAVCDC___Z(void* pThis, void* pDC) {
    if (pThis == nullptr) return;
    std::vector<CMFCCaptionButton*> buttons;
    BOOL pinned = FALSE;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const PaneFrameState* state = FindStatePtr(pThis)) {
            for (const auto& b : state->captionButtons) buttons.push_back(b.get());
            pinned = state->pinned ? TRUE : FALSE;
        }
    }
    for (CMFCCaptionButton* b : buttons) {
        const BOOL bMax = (b->m_nHit == 9) ? (pinned == FALSE) : TRUE;
        b->OnDraw(static_cast<CDC*>(pDC), FALSE, TRUE, bMax, FALSE);
    }
}

// Symbol: ?OnNcPaint@CMFCTasksPaneFrameWnd@@IEAAXXZ
// Retail (RVA 0x14c3a0 mfc140u):
//     CWnd* p = GetPane();                                   // vtable +0x360
//     CMFCTasksPane* pTP = (p && p->IsKindOf(RUNTIME_CLASS(CMFCTasksPane)))  // 0x234cf0, RTC 0x1803b1568
//                          ? (CMFCTasksPane*)p : NULL;
//     BOOL bMultiPage = pTP && pTP->m_lstTasksPanes.m_nCount /*+0x620*/ > 1;
//     BOOL bNavBar    = pTP && pTP->m_bUseNavigationToolbar /*+0x4e4*/;
//     for each caption button b in the list at 0x188:
//         if (b->m_nHit is 0x17, 0x18 or 0x19)
//             b->m_bHidden /*+0x10*/ = !(bMultiPage && !bNavBar);
//         if (b->m_nHit == 0x17)
//             b->m_bEnabled /*+0x14*/ = pTP && pTP->m_iActivePage /*+0x504*/ > 0;
//         else if (b->m_nHit == 0x18)
//             b->m_bEnabled /*+0x14*/ = pTP && pTP->m_iActivePage
//                                   < pTP->m_arrHistoryStack.m_nSize /*+0x788*/ - 1;
//     UpdateTooltips();                                      // direct call 0xb12b0
//     CPaneFrameWnd::OnNcPaint();                            // tail jump 0xaf410
// Deviations: GetPane is the exported CPaneFrameWnd thunk.  The pane members
// are read through its retail-offset view (detail/CMFCTasksPaneSupport.h), the
// page list through the CObList FindIndex export, as taskspane/CMFCTasksPane.cpp does.
extern "C" void MS_ABI impl__OnNcPaint_CMFCTasksPaneFrameWnd__IEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    CWnd* pPane = static_cast<CWnd*>(openmfc::detail::Virtual<108>(impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ)(pThis));
    const S_MfcFeature20Impl* pTP = nullptr;
    if (pPane != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, impl__GetThisClass_CMFCTasksPane__SAPEAUCRuntimeClass__XZ()))
        pTP = reinterpret_cast<const S_MfcFeature20Impl*>(pPane);
    BOOL bMultiPage = FALSE, bNavBar = FALSE;
    if (pTP != nullptr) {
        // OpenMFC's CObList keeps its contents in a side table keyed by the
        // list address (see taskspane/CMFCTasksPane.cpp), so "count > 1" is
        // asked as "does index 1 exist".
        bMultiPage = reinterpret_cast<const CObList*>(pTP->m_lstTasksPanes)->FindIndex(1) != nullptr;
        bNavBar = pTP->m_bUseNavigationToolbar != 0;
    }
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (PaneFrameState* state = FindStatePtr(pThis)) {
            for (auto& b : state->captionButtons) {
                const UINT hit = b->m_nHit;
                if (hit == kHitBack || hit == kHitForward || hit == kHitMenu)
                    b->m_bHidden = !(bMultiPage && !bNavBar);
                if (hit == kHitBack)
                    b->m_bEnabled = pTP != nullptr && pTP->m_iActivePage > 0;
                else if (hit == kHitForward)
                    b->m_bEnabled = pTP != nullptr && pTP->m_iActivePage < pTP->m_nHistorySize - 1;
            }
        }
    }
    impl__UpdateTooltips_CPaneFrameWnd__IEAAXXZ(pThis);
    impl__OnNcPaint_CPaneFrameWnd__IEAAXXZ(pThis);
}

// Symbol: ?OnNeedTipText@CMFCTasksPaneFrameWnd@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
// Retail (RVA 0x14ad00 mfc140.dll / 0x14c690 mfc140u, by ordinal 10662).  Arguments: rcx this, edx id, r8 pNMH,
// r9 pResult (pResult is never dereferenced here; r9 is only passed through,
// untouched, on the tail jump to the base).
//     ENSURE(pNMH != NULL);                    // NULL -> AfxThrowInvalidArgException (0x225b80)
//     if (m_pToolTip /*0x1b8*/ == NULL || m_pToolTip->m_hWnd /*+0x40*/ == NULL
//         || pNMH->hwndFrom != m_pToolTip->m_hWnd)
//         return FALSE;                        // NOT forwarded to the base
//     idx = pNMH->idFrom - 1; if idFrom != 0 and idx is inside the
//     caption-button list (count 0x198) and that button's m_nHit is
//     0x17/0x18/0x19, copy a per-button literal -- "Back" (0x17), "Forward"
//     (0x18) or "Other Tasks Pane" (0x19), read at .rdata 0x33e9a0/0x33e9a8/
//     0x33e9b0 mfc140.dll -- into a static CString (.data 0x1803bb228
//     mfc140.dll) with CSimpleStringT::SetString, store its buffer in
//     ((NMTTDISPINFO*)pNMH)->lpszText (+0x18) and return TRUE;
//     otherwise tail-jump to CPaneFrameWnd::OnNeedTipText(id, pNMH, pResult) (0xb4120).
// Reproduced: the ENSURE, then retail's m_pToolTip == NULL path.  This object
// layout has no tooltip control at 0x1b8 (see the file header; the base
// UpdateTooltips in docking/CPaneFrameWnd.cpp reproduces the same NULL path),
// so that path is the one retail takes, and it returns FALSE directly.
extern "C" int MS_ABI impl__OnNeedTipText_CMFCTasksPaneFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    void* pThis, unsigned int id, NMHDR* pNMH, __int64* pResult) {
    (void)pThis;
    (void)id;
    (void)pResult;
    if (pNMH == nullptr) impl__AfxThrowInvalidArgException__YAXXZ();
    return FALSE;
}

// Symbol: ?OnPressButtons@CMFCTasksPaneFrameWnd@@MEAAXI@Z
// Retail (RVA 0x14abb0 mfc140.dll / 0x14c540 mfc140u, by ordinal 10816):
//     CWnd* p = GetPane();                                          // vtable +0x360
//     if (p != NULL && p->IsKindOf(RUNTIME_CLASS(CMFCTasksPane))) { // 0x233310, RTC 0x1803aa568
//         switch (nHit) {
//         case 0x17: pTP->OnPressBackButton();    break;            // pane vtable +0x750
//         case 0x18: pTP->OnPressForwardButton(); break;            // pane vtable +0x758
//         case 0x19:
//             b = <caption button with m_nHit 0x19 in the list at 0x188>;
//             if (b != NULL) {
//                 m_bMenuBtnPressed /*0x258*/ = TRUE;
//                 pTP->OnPressOtherButton(b, this);                 // pane vtable +0x768
//                 m_bMenuBtnPressed = FALSE;
//             }
//         }
//     }
//     CPaneFrameWnd::OnPressButtons(nHit);          // tail jump 0xb4430, reached on EVERY path
// Deviations: GetPane and the two CMFCTasksPane virtuals are called through
// their exported thunks, so an override in a further-derived class is not
// reached (the same choice taskspane/CMFCTasksPane.cpp's own OnPressButtons
// makes for these two slots, and OnPressOtherButton likewise).  The caption
// list is CPaneFrameWnd's side table (PaneFrameState::captionButtons).
extern "C" void MS_ABI impl__OnPressButtons_CMFCTasksPaneFrameWnd__MEAAXI_Z(void* pThis, unsigned int nHit) {
    if (pThis == nullptr) return;
    CWnd* pPane = static_cast<CWnd*>(openmfc::detail::Virtual<108>(impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ)(pThis));
    CRuntimeClass* pTasksPaneClass = impl__GetThisClass_CMFCTasksPane__SAPEAUCRuntimeClass__XZ();
    if (pPane != nullptr && pTasksPaneClass != nullptr &&
        impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pPane, pTasksPaneClass)) {
        CMFCTasksPane* pTasksPane = reinterpret_cast<CMFCTasksPane*>(pPane);
        switch (nHit) {
        case kHitBack:
            openmfc::detail::Virtual<234>(impl__OnPressBackButton_CMFCTasksPane__UEAAXXZ)(pTasksPane);
            break;
        case kHitForward:
            openmfc::detail::Virtual<235>(impl__OnPressForwardButton_CMFCTasksPane__UEAAXXZ)(pTasksPane);
            break;
        case kHitMenu: {
            CMFCCaptionButton* pBtn = nullptr;
            {
                std::lock_guard<std::mutex> lock(g_other6Mutex);
                if (const PaneFrameState* state = FindStatePtr(pThis)) pBtn = FindButton(*state, kHitMenu);
            }
            if (pBtn != nullptr) {
                Self(pThis)->m_bMenuBtnPressed = TRUE;
                openmfc::detail::Virtual<237>(impl__OnPressOtherButton_CMFCTasksPane__UEAAXPEAVCMFCCaptionMenuButton__PEAVCWnd___Z)(
                    pTasksPane, pBtn, static_cast<CWnd*>(pThis));
                Self(pThis)->m_bMenuBtnPressed = FALSE;
            }
            break;
        }
        default:
            break;
        }
    }
    impl__OnPressButtons_CPaneFrameWnd__MEAAXI_Z(pThis, nHit);
}

// Symbol: ?OnTrackCaptionButtons@CMFCTasksPaneFrameWnd@@MEAAXVCPoint@@@Z
// Decoded from retail (RVA 0x14acc0 mfc140.dll / 0x14c650 mfc140u, by ordinal
// 11420), in full:
//     if (!m_bMenuBtnPressed /*0x258*/)
//         CPaneFrameWnd::OnTrackCaptionButtons(point);   // direct call 0xb2170
// i.e. hot-tracking is suppressed while retail OnPressButtons has the flag set,
// which is only for the duration of its CMFCTasksPane::OnPressOtherButton call.
extern "C" void MS_ABI impl__OnTrackCaptionButtons_CMFCTasksPaneFrameWnd__MEAAXVCPoint___Z(void* pThis, CPoint point) {
    if (pThis == nullptr) return;
    if (Self(pThis)->m_bMenuBtnPressed == FALSE) {
        impl__OnTrackCaptionButtons_CPaneFrameWnd__MEAAXVCPoint___Z(pThis, point);
    }
}

// CMFCTasksPaneFrameWnd::SetCaptionButtons
// Retail (RVA 0x14c100 mfc140u):
//     RemoveAllCaptionButtons();                             // direct call 0xb1250
//     if (dwButtons & 2) {
//         CWnd* p = GetPane();                               // vtable +0x360
//         if (p && p->IsKindOf(RUNTIME_CLASS(CBasePane))     // 0x234cf0, RTC 0x1802dc540
//               && p->CanBeClosed())                         // CBasePane vtable +0x3a0
//             AddButton(0x14);                               // vtable +0x470
//     }
//     if (dwButtons & 1) AddButton(9);                       // vtable +0x470
//     if (dwButtons & 4) AddButton(8);
//     AddButton(0x17); AddButton(0x18); AddButton(0x19);     // unconditional
//     m_dwCaptionButtons /*0x12c*/ = dwButtons | 0x70;
//     SetCaptionButtonsToolTips();                           // direct call 0xb3d40
//     ArrangeCaptionButtons();                               // direct call 0xb13d0
//     ::SendMessageW(m_hWnd, WM_NCPAINT, 0, 0);              // tail jump via import
// m_dwCaptionButtons is CPaneFrameWnd's side-table word PaneFrameState::rollupFlags
// (detail/CPaneFrameWndSupport.h).  GetPane / CanBeClosed are the C++
// virtuals OpenMFC's CPaneFrameWnd / CBasePane declare (as the base
// SetCaptionButtons in docking/CPaneFrameWnd.cpp calls them); AddButton has
// no OpenMFC vtable slot and is this class's export.
// Symbol: ?SetCaptionButtons@CMFCTasksPaneFrameWnd@@UEAAXK@Z
extern "C" void MS_ABI impl__SetCaptionButtons_CMFCTasksPaneFrameWnd__UEAAXK_Z(void* pThis, unsigned long dwButtons) {
    if (pThis == nullptr) return;
    impl__RemoveAllCaptionButtons_CPaneFrameWnd__IEAAXXZ(pThis);
    if ((dwButtons & 0x2) != 0) {
        CWnd* pPane = static_cast<CPaneFrameWnd*>(pThis)->GetPane();
        if (pPane != nullptr && pPane->IsKindOf(RUNTIME_CLASS(CBasePane)) &&
            static_cast<CBasePane*>(pPane)->CanBeClosed())
            openmfc::detail::Virtual<142>(impl__AddButton_CMFCTasksPaneFrameWnd__MEAAXI_Z)(pThis, 0x14);
    }
    if ((dwButtons & 0x1) != 0) openmfc::detail::Virtual<142>(impl__AddButton_CMFCTasksPaneFrameWnd__MEAAXI_Z)(pThis, 9);
    if ((dwButtons & 0x4) != 0) openmfc::detail::Virtual<142>(impl__AddButton_CMFCTasksPaneFrameWnd__MEAAXI_Z)(pThis, 8);
    openmfc::detail::Virtual<142>(impl__AddButton_CMFCTasksPaneFrameWnd__MEAAXI_Z)(pThis, kHitBack);
    openmfc::detail::Virtual<142>(impl__AddButton_CMFCTasksPaneFrameWnd__MEAAXI_Z)(pThis, kHitForward);
    openmfc::detail::Virtual<142>(impl__AddButton_CMFCTasksPaneFrameWnd__MEAAXI_Z)(pThis, kHitMenu);
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        GetState(pThis).rollupFlags = static_cast<int>(dwButtons | 0x70UL);
    }
    impl__SetCaptionButtonsToolTips_CPaneFrameWnd__IEAAXXZ(pThis);
    impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(pThis);
    ::SendMessageW(static_cast<CWnd*>(pThis)->m_hWnd, WM_NCPAINT, 0, 0);
}

// Symbol: ?SetTaskPaneCaptionButtons@CMFCTasksPaneFrameWnd@@QEAAXXZ
// Retail (RVA 0x14c380 mfc140u), in full:
//     SetCaptionButtons(m_dwCaptionButtons /*0x12c*/ | 0x70);   // tail jump, vtable +0x328
// Deviation: the virtual is called as this class's export (no OpenMFC slot).
extern "C" void MS_ABI impl__SetTaskPaneCaptionButtons_CMFCTasksPaneFrameWnd__QEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    unsigned long dwButtons = 0;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        if (const PaneFrameState* state = FindStatePtr(pThis))
            dwButtons = static_cast<unsigned long>(state->rollupFlags);
    }
    openmfc::detail::Virtual<101>(impl__SetCaptionButtons_CMFCTasksPaneFrameWnd__UEAAXK_Z)(pThis, dwButtons | 0x70UL);
}

// Symbol: ?StopCaptionButtonsTracking@CMFCTasksPaneFrameWnd@@MEAAXXZ
// Decoded from retail (RVA 0x14ace0 mfc140.dll / 0x14c670 mfc140u, by ordinal
// 13915), in full:
//     if (!m_bMenuBtnPressed /*0x258*/)
//         CPaneFrameWnd::StopCaptionButtonsTracking();   // direct call 0xb2280
extern "C" void MS_ABI impl__StopCaptionButtonsTracking_CMFCTasksPaneFrameWnd__MEAAXXZ(void* pThis) {
    if (pThis == nullptr) return;
    if (Self(pThis)->m_bMenuBtnPressed == FALSE) {
        impl__StopCaptionButtonsTracking_CPaneFrameWnd__MEAAXXZ(pThis);
    }
}
