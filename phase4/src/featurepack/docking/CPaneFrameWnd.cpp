// CPaneFrameWnd: the floating window of one pane.
// It paints its own border and caption. The caption belongs to the client area
// for hit testing, so the frame also moves itself while the user drags it.

#define OPENMFC_APPCORE_IMPL

#include "detail/CMFCCustomizeButtonSupport.h"
#include "detail/MultiPaneFrameSupport.h"
#include "detail/PaneContainerLayout.h"
#include "detail/PaneFrameMembers.h"
#include "detail/CbarcoreSupport.h"
#include "detail/CPaneFrameWndSupport.h"
#include "detail/DragFrameSupport.h"
#include "detail/MessageMapEntries.h"
#include "detail/MfccoreSupport.h"
#include "detail/OleFeaturePackSupport.h"
#include "detail/Pane16MsgmapSupport.h"
#include "detail/VirtualCall.h"
#include "SmartDockingDrag.h"
#include "featurepack/tabs/TabLayout.h"

#include <cstring>
#include <memory>
#include <new>
#include <string>
#include <vector>
#include <windowsx.h>

extern "C" {
extern unsigned int impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA;
extern unsigned int impl__AFX_WM_UPDATETOOLTIPS__3IA;
extern unsigned int impl__m_nRollTimeOut_CPaneFrameWnd__2IA;
extern int impl__m_bCustomizeMode_CMFCToolBar__1HA;
extern void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern void* impl__m_pParentWndForSerialize_CPaneFrameWnd__1PEAVCFrameWnd__EA;

int MS_ABI impl__AddMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z(CDockingManager*, void*);
int MS_ABI impl__RemoveMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z(CDockingManager*, void*);
int MS_ABI impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z(CDockingManager*, CWnd*);
CBasePane* MS_ABI impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z(CDockingManager*, UINT, int);
void MS_ABI impl__CalcExpectedDockedRect_CDockingManager__QEAAXPEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
    CDockingManager*, CWnd*, CPoint, CRect*, BOOL*, CDockablePane**);
int MS_ABI impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ(const CBasePane*);
void MS_ABI impl__GetPaneList_CBaseTabbedPane__UEAAXAEAVCObList__PEAUCRuntimeClass___Z(CBaseTabbedPane*, CObList*, CRuntimeClass*);
int MS_ABI impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ(CMFCToolBar*);
int MS_ABI impl__IsUserDefined_CMFCToolBar__QEBAHXZ(const CMFCToolBar*);
int MS_ABI impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(CWnd*, CREATESTRUCTW&);
void MS_ABI impl__OnNcDestroy_CWnd__IEAAXXZ(CWnd*);
void* MS_ABI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT);
void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
const AFX_MSGMAP* impl__GetThisMessageMap_CWnd__KAPEBUAFX_MSGMAP__XZ();
void* MS_ABI impl___0CMFCDragFrameImpl__QEAA_XZ(void*);
void MS_ABI impl___1CMFCDragFrameImpl__UEAA_XZ(void*);
CRuntimeClass* MS_ABI impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
CRuntimeClass* MS_ABI impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ();

// Defined further down.
int MS_ABI impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(void*, int);
void MS_ABI impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(void*);
CMFCCaptionButton* MS_ABI impl__FindButton_CPaneFrameWnd__IEBAPEAVCMFCCaptionButton__I_Z(const void*, UINT);
CMFCCaptionButton* MS_ABI impl__FindButton_CPaneFrameWnd__IEBAPEAVCMFCCaptionButton__VCPoint___Z(const void*, CPoint);
int MS_ABI impl__GetCaptionButtonTotalWidth_CPaneFrameWnd__IEBAHXZ(const void*);
int MS_ABI impl__IsCustModeAndNotFloatingToolbar_CPaneFrameWnd__IEBAHXZ(const void*);
void MS_ABI impl__KillDockingTimer_CPaneFrameWnd__QEAAXXZ(void*);
void MS_ABI impl__KillRollupTimer_CPaneFrameWnd__IEAAXXZ(void*);
void MS_ABI impl__MoveDragFrame_CPaneFrameWnd__IEAAXXZ(void*);
int MS_ABI impl__MoveMiniFrame_CPaneFrameWnd__IEAAHXZ(void*);
void MS_ABI impl__OnCancelMode_CPaneFrameWnd__IEAAXXZ(void*);
int MS_ABI impl__OnNeedTipText_CPaneFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z(void*, unsigned int, NMHDR*, LRESULT*);
void MS_ABI impl__RedrawCaptionButton_CPaneFrameWnd__IEAAXPEAVCMFCCaptionButton___Z(void*, void*);
void MS_ABI impl__RemoveAllCaptionButtons_CPaneFrameWnd__IEAAXXZ(void*);
void MS_ABI impl__RemoveButton_CPaneFrameWnd__IEAAXI_Z(void*, UINT);
void MS_ABI impl__SetCaptionButtonsToolTips_CPaneFrameWnd__IEAAXXZ(void*);
void MS_ABI impl__SetRollUpTimer_CPaneFrameWnd__IEAAXXZ(void*);
void MS_ABI impl__UpdateTooltips_CPaneFrameWnd__IEAAXXZ(void*);
}

namespace {
using openmfc::detail::MembersOf;
using openmfc::detail::Virtual;

constexpr UINT_PTR dockingTimer = 0xec04;   // AFX_TIMER_ID_DOCK_EVENT
constexpr UINT_PTR rollUpTimer = 0xec05;    // AFX_TIMER_ID_CHECK_ROLL_STATE

constexpr DWORD autoRollUp = 0x10;          // AFX_CBRS_AUTO_ROLLUP
constexpr DWORD synchronizedActivation = 0x100;   // MFS_SYNCACTIVE

enum CaptionFlags : DWORD { pinFlag = 1, closeFlag = 2, menuFlag = 4, customizeFlag = 0x10 };   // AFX_CAPTION_BTN_*
enum CaptionHits : UINT { hitMinimize = HTMINBUTTON, hitPin = HTMAXBUTTON, hitClose = HTCLOSE, hitOptions = HTHELP + 4 /* AFX_HTMENU */ };

// Bits of WM_FLOATSTATUS
constexpr UINT floatStatusMessage = 0x36d;
enum FloatStatus : WPARAM { showFrame = 1, hideFrame = 2, activateFrame = 4, deactivateFrame = 8,
                            enableFrame = 0x10, disableFrame = 0x20, askSynchronized = 0x40 };

constexpr auto dockByMouse = static_cast<AFX_DOCK_METHOD>(1);
constexpr auto dockByDoubleClick = static_cast<AFX_DOCK_METHOD>(2);

constexpr int paneBorder = 4;
constexpr int toolbarBorder = 3;
constexpr int buttonSpacing = 4;
constexpr UINT miniFrameTooltip = 8;        // AFX_TOOLTIP_TYPE_MINIFRAME

CPaneFrameWnd* AsFrame(void* frame) { return static_cast<CPaneFrameWnd*>(frame); }
const CPaneFrameWnd* AsFrame(const void* frame) { return static_cast<const CPaneFrameWnd*>(frame); }

template<class T> T* As(CObject* object) {
    return object && object->IsKindOf(RUNTIME_CLASS(T)) ? static_cast<T*>(object) : nullptr;
}

CWnd* Permanent(HWND window) { return static_cast<CWnd*>(CWnd::FromHandlePermanent(window)); }

bool IsAlive(HWND window, const CPaneFrameWnd& frame) { return Permanent(window) == &frame; }

template<class Pane> Pane* PaneOf(const CPaneFrameWnd& frame) { return As<Pane>(frame.GetPane()); }

CPoint ToScreen(HWND window, CPoint client) {
    POINT point{client.x, client.y};
    ::ClientToScreen(window, &point);
    return CPoint(point);
}

CRect WindowBounds(HWND window) {
    RECT bounds{};
    ::GetWindowRect(window, &bounds);
    return CRect(bounds);
}

POINT CursorPosition() {
    POINT cursor{};
    ::GetCursorPos(&cursor);
    return cursor;
}

CString TextOf(HWND window) {
    CString text;
    if (const int length = ::GetWindowTextLengthW(window)) {
        ::GetWindowTextW(window, text.GetBuffer(length + 1), length + 1);
        text.ReleaseBuffer();
    }
    return text;
}

CDockingManager* ManagerOf(CPaneFrameWnd& frame) {
    if (auto* manager = MembersOf(frame).m_pDockManager) return manager;
    CGlobalUtils utils;
    return utils.GetDockingManager(&frame);
}

bool DocksImmediately(const CPaneFrameWnd& frame) { return !(frame.GetDockingMode() & 2 /* DT_STANDARD */); }

void RepaintCaption(CPaneFrameWnd& frame) { ::SendMessageW(frame.m_hWnd, WM_NCPAINT, 0, 0); }

// The first button is the leftmost one.
std::vector<CMFCCaptionButton*> ButtonsOf(const CPaneFrameWnd& frame) {
    std::vector<CMFCCaptionButton*> buttons;
    const auto& list = MembersOf(frame).m_lstCaptionButtons;
    for (auto position = list.GetHeadPosition(); position != nullptr;)
        buttons.push_back(static_cast<CMFCCaptionButton*>(const_cast<CObList&>(list).GetNext(position)));
    return buttons;
}

CMFCCaptionButton* ButtonWith(const CPaneFrameWnd& frame, UINT hit) {
    return impl__FindButton_CPaneFrameWnd__IEBAPEAVCMFCCaptionButton__I_Z(&frame, hit);
}

// The rectangle of the window in the coordinates of its border, caption and
// buttons. They count from the corner that the current border leads to, which
// differs from the real corner when the border changed after the last layout.
CRect FrameBounds(const CPaneFrameWnd& frame, const CRect& border) {
    CRect bounds = WindowBounds(frame.m_hWnd);
    ::MapWindowPoints(HWND_DESKTOP, frame.m_hWnd, reinterpret_cast<POINT*>(static_cast<RECT*>(bounds)), 2);
    bounds.OffsetRect(border.left, border.top + MembersOf(frame).m_nCaptionHeight);
    return bounds;
}

// Every frame that has a window, the newest first.
std::vector<HWND>& AllFrames() {
    static std::vector<HWND> frames;
    return frames;
}

// The members of CMap<UINT, UINT, HWND, HWND>, in the order of afxtempl.h. A
// derived class of the program can use the map through its own functions.
struct FloatingPaneAssociation {
    UINT id;
    HWND window;
    FloatingPaneAssociation* next;
    UINT hash;
};

struct FloatingPaneMap {
    void* table = nullptr;
    FloatingPaneAssociation** buckets = nullptr;
    UINT bucketCount = 17;
    INT_PTR count = 0;
    FloatingPaneAssociation* freeList = nullptr;
    void* blocks = nullptr;
    INT_PTR blockSize = 10;
};
}  // namespace

// ---- the panes in floating frames, by their control ID ------------------------

extern "C" void* impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(void*&, unsigned __int64, unsigned __int64);

// Symbol: ?m_mapFloatingBars@CPaneFrameWnd@@1V?$CMap@IIPEAUHWND__@@PEAU1@@@A
extern "C" FloatingPaneMap impl__m_mapFloatingBars_CPaneFrameWnd__1V__CMap_IIPEAUHWND____PEAU1___A{};

namespace {

FloatingPaneMap& FloatingPanes() { return impl__m_mapFloatingBars_CPaneFrameWnd__1V__CMap_IIPEAUHWND____PEAU1___A; }

// HashKey of afxtempl.h
UINT FloatingPaneHash(UINT id) {
    const auto key = static_cast<LONG>(id);
    const LONG hash = 16807L * (key % 127773L) - 2836L * (key / 127773L);
    return static_cast<UINT>(hash < 0 ? hash + 2147483647L : hash);
}

// The link that leads to the pane, or the end of its chain.
FloatingPaneAssociation** FloatingPaneLink(UINT id) {
    auto& map = FloatingPanes();
    if (!map.buckets) return nullptr;
    auto** link = &map.buckets[FloatingPaneHash(id) % map.bucketCount];
    while (*link && (*link)->id != id) link = &(*link)->next;
    return link;
}

void RecordFloatingPane(UINT id, HWND window) {
    auto& map = FloatingPanes();
    if (!map.buckets) map.buckets = new FloatingPaneAssociation*[map.bucketCount]{};
    auto** link = FloatingPaneLink(id);
    if (*link) {
        (*link)->window = window;
        return;
    }
    if (!map.freeList) {
        auto* block = impl__Create_CPlex__SAPEAU1_AEAPEAU1__K1_Z(map.blocks, map.blockSize, sizeof(FloatingPaneAssociation));
        auto* items = reinterpret_cast<FloatingPaneAssociation*>(static_cast<void**>(block) + 1)   /* behind the link to the next block */;
        for (INT_PTR i = map.blockSize; i-- > 0;) {
            items[i].next = map.freeList;
            map.freeList = &items[i];
        }
    }
    auto* item = std::exchange(map.freeList, map.freeList->next);
    const UINT hash = FloatingPaneHash(id);
    auto*& bucket = map.buckets[hash % map.bucketCount];
    *item = {id, window, bucket, hash};
    bucket = item;
    ++map.count;
}

void ForgetFloatingPane(UINT id) {
    auto& map = FloatingPanes();
    auto** link = FloatingPaneLink(id);
    if (!link || !*link) return;
    auto* item = std::exchange(*link, (*link)->next);
    item->next = std::exchange(map.freeList, item);
    --map.count;
}
}  // namespace

// Symbol: ?AddRemovePaneFromGlobalList@CPaneFrameWnd@@SAHPEAVCBasePane@@H@Z
extern "C" int MS_ABI impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(
    void* pPane, int bAdd) {
    auto* pane = static_cast<CBasePane*>(pPane);
    if (!pane) return FALSE;
    const int id = ::GetDlgCtrlID(pane->m_hWnd);
    if (id != -1) {
        if (bAdd) RecordFloatingPane(id, pane->m_hWnd);
        else ForgetFloatingPane(id);
        return TRUE;
    }
    // A group of tabs has no ID of its own.
    auto* group = As<CBaseTabbedPane>(pane);
    if (!group) return FALSE;
    auto* tabs = group->GetTabs();
    for (int i = 0; tabs && i < tabs->GetTabsCount(); ++i)
        if (auto* page = As<CBasePane>(tabs->GetTabWnd(i)))
            impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(page, bAdd);
    return TRUE;
}

// Symbol: ?FindFloatingPaneByID@CPaneFrameWnd@@SAPEAVCBasePane@@I@Z
extern "C" void* MS_ABI impl__FindFloatingPaneByID_CPaneFrameWnd__SAPEAVCBasePane__I_Z(
    unsigned int nID) {
    auto** link = FloatingPaneLink(nID);
    return link && *link ? As<CBasePane>(Permanent((*link)->window)) : nullptr;
}

// The filter selects one exact class. A tabbed pane stands for its pages when
// the caller asks for them.
// Symbol: ?GetPaneList@CPaneFrameWnd@@KAXAEAVCObList@@PEAUCRuntimeClass@@H@Z
extern "C" void MS_ABI impl__GetPaneList_CPaneFrameWnd__KAXAEAVCObList__PEAUCRuntimeClass__H_Z(
    CObList* list, void* filter, int includeTabs) {
    if (!list) return;
    const auto& map = FloatingPanes();
    std::vector<HWND> windows;
    for (UINT i = 0; map.buckets && i < map.bucketCount; ++i)
        for (const auto* item = map.buckets[i]; item; item = item->next) windows.push_back(item->window);
    auto* type = static_cast<CRuntimeClass*>(filter);
    for (HWND window : windows) {
        auto* pane = As<CBasePane>(Permanent(window));
        if (!pane) continue;
        auto* group = includeTabs ? As<CBaseTabbedPane>(pane) : nullptr;
        if (group) Virtual<252>(impl__GetPaneList_CBaseTabbedPane__UEAAXAEAVCObList__PEAUCRuntimeClass___Z)(group, list, type);
        else if (!type || pane->GetRuntimeClass() == type) list->AddTail(pane);
    }
}

// ---- creation and end ---------------------------------------------------------

CPaneFrameWnd::CPaneFrameWnd() {
    auto* members = ::new (&MembersOf(*this)) openmfc::detail::PaneFrameMembers;
    impl___0CMFCDragFrameImpl__QEAA_XZ(&members->m_dragFrameImpl);
    CPaneFrameWnd::RecalcCaptionHeight();
}

CPaneFrameWnd::~CPaneFrameWnd() {
    DestroyPaneFrameWindow();
    auto& members = MembersOf(*this);
    CTooltipManager::DeleteToolTip(members.m_pToolTip);
    impl__RemoveAllCaptionButtons_CPaneFrameWnd__IEAAXXZ(this);
    members.m_lstCaptionButtons.~CObList();
    impl___1CMFCDragFrameImpl__UEAA_XZ(&members.m_dragFrameImpl);
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    g_other6State.erase(this);
}

namespace {
// Other files still look into the older record of a frame. Its flag says
// whether the object goes away with the window.
void ShareState(CPaneFrameWnd& frame) {
    const auto& members = MembersOf(frame);
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    auto& shared = GetState(&frame);
    shared.dockManager = members.m_pDockManager;
    shared.paneHwnd = members.m_hEmbeddedBar;
    shared.delayShow = members.m_bDelayShow != FALSE;
}

void KeepObject(CPaneFrameWnd& frame, bool keep) {
    std::lock_guard<std::mutex> lock(g_other6Mutex);
    GetState(&frame).destroyWithWindow = !keep;
}
}  // namespace

// For the destructors: the object must not delete itself with its window.
void CPaneFrameWnd::DestroyPaneFrameWindow() {
    if (!m_hWnd) return;
    KeepObject(*this, true);
    DestroyWindow();
}

// A frame out of an archive belongs to the reader until it is in use.
void CPaneFrameWnd::AutoDestroyWithWindow() { KeepObject(*this, false); }

void CPaneFrameWnd::PostNcDestroy() { CWnd::PostNcDestroy(); }

void CPaneFrameWnd::SetDockingManager(CDockingManager* manager) {
    MembersOf(*this).m_pDockManager = manager;
}

// Symbol: ?Create@CPaneFrameWnd@@UEAAHPEB_WKAEBUtagRECT@@PEAVCWnd@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__Create_CPaneFrameWnd__UEAAHPEB_WKAEBUtagRECT__PEAVCWnd__PEAUCCreateContext___Z(
    void* pThis, const wchar_t* lpszClassName, unsigned long dwStyle, const RECT& rect, CWnd* pParentWnd, CCreateContext* pContext) {
    return pThis && AsFrame(pThis)->CreatePopup(0, lpszClassName, dwStyle, rect, pParentWnd, pContext);
}

// Symbol: ?CreateEx@CPaneFrameWnd@@UEAAHKPEB_WKAEBUtagRECT@@PEAVCWnd@@PEAUCCreateContext@@@Z
extern "C" int MS_ABI impl__CreateEx_CPaneFrameWnd__UEAAHKPEB_WKAEBUtagRECT__PEAVCWnd__PEAUCCreateContext___Z(
    void* pThis, unsigned long extendedStyle, const wchar_t* title, unsigned long style,
    const RECT& rect, CWnd* owner, CCreateContext* context) {
    return pThis && AsFrame(pThis)->CreatePopup(extendedStyle, title, style, rect, owner, context);
}

BOOL CPaneFrameWnd::Create(const wchar_t* title, DWORD style, const RECT& rect, CWnd* owner, CCreateContext* context) {
    return CreatePopup(0, title, style, rect, owner, context);
}

BOOL CPaneFrameWnd::Create(CWnd* owner, DWORD style, UINT) {
    return CreatePopup(0, nullptr, style, RECT{0, 0, 320, 220}, owner, nullptr);
}

// The window stays when the owner is no frame with a docking manager.
BOOL CPaneFrameWnd::CreatePopup(DWORD extendedStyle, const wchar_t* title, DWORD style,
                               const RECT& rect, CWnd* owner, CCreateContext* context) {
    if (m_hWnd) return FALSE;
    KeepObject(*this, false);
    if (owner && owner->m_hWnd) extendedStyle |= owner->GetExStyle() & WS_EX_LAYOUTRTL;
    const CString windowClass = openmfc::detail::mfccore::RegisterWindowClass(L"Afx:PaneFrame");
    if (!CWnd::CreateEx(extendedStyle, windowClass.GetString(), title, style, rect, owner, 0, context)) return FALSE;
    if (!owner) impl__AfxThrowInvalidArgException__YAXXZ();

    auto& members = MembersOf(*this);
    members.m_hParentWnd = owner->m_hWnd;
    auto* manager = members.m_pDockManager;
    if (!manager) {
        CGlobalUtils utils;
        manager = utils.GetDockingManager(owner);
    }
    ShareState(*this);
    return manager && Virtual<9>(impl__AddMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z)(manager, this);
}

// Symbol: ?PreCreateWindow@CPaneFrameWnd@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CPaneFrameWnd__MEAAHAEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW& cs) {
    cs.style |= WS_POPUP | synchronizedActivation;
    return impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(AsFrame(pThis), cs);
}

// The caption starts with the activation of the owner.
// Symbol: ?OnNcCreate@CPaneFrameWnd@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnNcCreate_CPaneFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* /*lpcs*/) {
    auto* frame = AsFrame(pThis);
    if (!frame->Default()) return FALSE;
    if (frame->GetStyle() & synchronizedActivation) {
        const HWND active = ::GetForegroundWindow();
        const bool ownerActive = active && active == ::GetAncestor(frame->m_hWnd, GA_ROOTOWNER);
        ::SendMessageW(frame->m_hWnd, floatStatusMessage, ownerActive ? activateFrame : deactivateFrame, 0);
    }
    return TRUE;
}

namespace {
void CreateCaptionTooltip(CPaneFrameWnd& frame) {
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_WIN95_CLASSES};
    ::InitCommonControlsEx(&controls);
    CTooltipManager::CreateToolTip(MembersOf(frame).m_pToolTip, &frame, miniFrameTooltip);
}
}  // namespace

// Symbol: ?OnCreate@CPaneFrameWnd@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CPaneFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW* create) {
    auto* frame = AsFrame(pThis);
    if (frame->Default() == -1) return -1;
    AllFrames().insert(AllFrames().begin(), frame->m_hWnd);
    CreateCaptionTooltip(*frame);
    return 0;
}

// Symbol: ?OnDestroy@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto& members = MembersOf(*frame);
    openmfc::detail::EndPaneFrameDockDrag(*frame);
    CTooltipManager::DeleteToolTip(members.m_pToolTip);
    if (auto* manager = ManagerOf(*frame))
        Virtual<10>(impl__RemoveMiniFrame_CDockingManager__UEAAHPEAVCPaneFrameWnd___Z)(manager, frame);
    // The windows of the panes are still there. They leave the frame as they are destroyed.
    impl__OnDestroy_CWnd__IEAAXXZ(frame);
}

// Symbol: ?OnNcDestroy@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcDestroy_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto& frames = AllFrames();
    frames.erase(std::remove(frames.begin(), frames.end(), frame->m_hWnd), frames.end());
    frame->StopCaptionButtonsTracking();
    bool keep = false;
    {
        std::lock_guard<std::mutex> lock(g_other6Mutex);
        const auto entry = g_other6State.find(frame);
        if (entry != g_other6State.end()) {
            keep = !entry->second.destroyWithWindow;
            g_other6State.erase(entry);
        }
    }
    impl__OnNcDestroy_CWnd__IEAAXXZ(frame);
    if (!keep) delete frame;
}

// Symbol: ?OnCheckEmptyState@CPaneFrameWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnCheckEmptyState_CPaneFrameWnd__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 lParam) {
    auto* frame = AsFrame(pThis);
    if (frame->GetPaneCount()) return 0;
    if (MembersOf(*frame).m_bNoDelayedDestroy) ::ShowWindow(frame->m_hWnd, SW_HIDE);
    else frame->DestroyWindow();
    return 0;
}

// The top-level frame can refuse.
// Symbol: ?OnCloseMiniFrame@CPaneFrameWnd@@MEAAHXZ
extern "C" int MS_ABI impl__OnCloseMiniFrame_CPaneFrameWnd__MEAAHXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto* owner = Permanent(MembersOf(*frame).m_hParentWnd);
    auto* top = owner ? owner->GetTopLevelFrame() : nullptr;
    if (auto* extended = As<CFrameWndEx>(top)) return extended->OnCloseMiniFrame(frame);
    if (auto* extended = As<CMDIFrameWndEx>(top)) return extended->OnCloseMiniFrame(frame);
    return TRUE;
}

// Symbol: ?CloseMiniFrame@CPaneFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__CloseMiniFrame_CPaneFrameWnd__MEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    if (!frame->OnCloseMiniFrame()) return;
    ::ShowWindow(frame->m_hWnd, SW_HIDE);
    auto* pane = PaneOf<CBasePane>(*frame);
    if (!pane) return;
    ::ShowWindow(pane->m_hWnd, SW_HIDE);
    // The records of the docking manager have to follow.
    if (auto* manager = ManagerOf(*frame)) EnsureDockingState(manager).hiddenPanes.insert(pane);
    std::lock_guard<std::mutex> lock(g_paneCoreStateMutex_Mfccore);
    g_paneCoreState_Mfccore[pane].visible = FALSE;
}

// Symbol: ?OnClose@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CPaneFrameWnd__IEAAXXZ(void* pThis) { AsFrame(pThis)->CloseMiniFrame(); }

// ---- the pane -----------------------------------------------------------------

// Symbol: ?GetPane@CPaneFrameWnd@@UEBAPEAVCWnd@@XZ
extern "C" void* MS_ABI impl__GetPane_CPaneFrameWnd__UEBAPEAVCWnd__XZ(void* pThis) {
    return pThis ? AsFrame(pThis)->CPaneFrameWnd::GetPane() : nullptr;
}

CWnd* CPaneFrameWnd::GetPane() const { return Permanent(MembersOf(*this).m_hEmbeddedBar); }

// Symbol: ?GetFirstVisiblePane@CPaneFrameWnd@@UEBAPEAVCWnd@@XZ
extern "C" void* MS_ABI impl__GetFirstVisiblePane_CPaneFrameWnd__UEBAPEAVCWnd__XZ(void* pThis) {
    return pThis ? AsFrame(pThis)->CPaneFrameWnd::GetFirstVisiblePane() : nullptr;
}

CWnd* CPaneFrameWnd::GetFirstVisiblePane() const { return GetVisiblePaneCount() == 1 ? GetPane() : nullptr; }

namespace {
// The system shows the text and the icon, for example in the list of windows.
void ShowPaneTitle(CPaneFrameWnd& frame, const CWnd& pane) {
    frame.SetWindowTextW(TextOf(pane.m_hWnd));
    for (const WPARAM size : {ICON_SMALL, ICON_BIG})
        ::SendMessageW(frame.m_hWnd, WM_SETICON, size, ::SendMessageW(pane.m_hWnd, WM_GETICON, size, 0));
}
}  // namespace

// Symbol: ?AddPane@CPaneFrameWnd@@UEAAXPEAVCBasePane@@@Z
extern "C" void MS_ABI impl__AddPane_CPaneFrameWnd__UEAAXPEAVCBasePane___Z(void* pThis, void* pPane) {
    auto* frame = AsFrame(pThis);
    auto* pane = static_cast<CBasePane*>(pPane);
    if (!pane) impl__AfxThrowInvalidArgException__YAXXZ();
    auto& members = MembersOf(*frame);
    if (members.m_hEmbeddedBar == pane->m_hWnd) return;
    members.m_hEmbeddedBar = pane->m_hWnd;
    members.m_bHostsToolbar = pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar));
    ShareState(*frame);

    ShowPaneTitle(*frame, *pane);
    if (pane->CanBeClosed()) frame->SetCaptionButtons(closeFlag);
    frame->OnSetRollUpTimer();
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(pane, TRUE);
}

void CPaneFrameWnd::AddPane(CBasePane* pane) { impl__AddPane_CPaneFrameWnd__UEAAXPEAVCBasePane___Z(this, pane); }

// Symbol: ?RemovePane@CPaneFrameWnd@@UEAAXPEAVCBasePane@@HH@Z
extern "C" void MS_ABI impl__RemovePane_CPaneFrameWnd__UEAAXPEAVCBasePane__HH_Z(
    void* pThis, void* pPane, int destroy, int delay) {
    auto* frame = AsFrame(pThis);
    auto* pane = static_cast<CBasePane*>(pPane);
    if (!frame || !pane) return;
    auto& members = MembersOf(*frame);
    members.m_bNoDelayedDestroy = delay;
    pane->OnRemoveFromMiniFrame(frame);
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(pane, FALSE);
    if (members.m_hEmbeddedBar == pane->m_hWnd) members.m_hEmbeddedBar = nullptr;
    ShareState(*frame);
    frame->OnKillRollUpTimer();
    if (destroy) frame->DestroyWindow();
    else if (!members.m_hEmbeddedBar) ::PostMessageW(frame->m_hWnd, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
}

void CPaneFrameWnd::RemovePane(CBasePane* pane, BOOL destroy) { RemovePane(pane, destroy, FALSE); }

// Symbol: ?ReplacePane@CPaneFrameWnd@@UEAAXPEAVCBasePane@@0@Z
extern "C" void MS_ABI impl__ReplacePane_CPaneFrameWnd__UEAAXPEAVCBasePane__0_Z(
    void* pThis, void* pOldBar, void* pNewBar) {
    if (!pOldBar || !pNewBar || pOldBar == pNewBar) impl__AfxThrowInvalidArgException__YAXXZ();
    auto* frame = AsFrame(pThis);
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(pOldBar, FALSE);
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(pNewBar, TRUE);
    MembersOf(*frame).m_hEmbeddedBar = static_cast<CBasePane*>(pNewBar)->m_hWnd;
    ShareState(*frame);
    frame->OnSetRollUpTimer();
}

// For frames with several panes, where the first pane is the embedded one.
void openmfc::detail::ReplaceFloatingPaneRegistration(
    CPaneFrameWnd& frame, CBasePane& oldPane, CBasePane& newPane) {
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(&oldPane, FALSE);
    impl__AddRemovePaneFromGlobalList_CPaneFrameWnd__SAHPEAVCBasePane__H_Z(&newPane, TRUE);
    auto& embedded = MembersOf(frame).m_hEmbeddedBar;
    if (embedded == oldPane.m_hWnd) embedded = newPane.m_hWnd;
    ShareState(frame);
}

// Symbol: ?RemoveNonValidPanes@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__RemoveNonValidPanes_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto& members = MembersOf(*frame);
    if (members.m_hEmbeddedBar && !Permanent(members.m_hEmbeddedBar)) members.m_hEmbeddedBar = nullptr;
    ShareState(*frame);
}

// Symbol: ?GetCaptionText@CPaneFrameWnd@@UEAA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetCaptionText_CPaneFrameWnd__UEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    void* pThis, CString* pRet) {
    const auto* pane = AsFrame(pThis)->GetPane();
    return ::new (pRet) CString(pane ? TextOf(pane->m_hWnd) : CString());
}

CString CPaneFrameWnd::GetCaptionText() {
    const auto* pane = GetPane();
    return pane ? TextOf(pane->m_hWnd) : CString();
}

// Symbol: ?PaneFromPoint@CPaneFrameWnd@@UEAAPEAVCBasePane@@VCPoint@@HH@Z
extern "C" void* MS_ABI impl__PaneFromPoint_CPaneFrameWnd__UEAAPEAVCBasePane__VCPoint__HH_Z(
    void* pThis, CPoint point, int /*nSensitivity*/, int bCheckVisibility) {
    auto* pane = PaneOf<CBasePane>(*AsFrame(pThis));
    if (!pane || (bCheckVisibility && !::IsWindowVisible(pane->m_hWnd))) return nullptr;
    return WindowBounds(pane->m_hWnd).PtInRect(point) ? pane : nullptr;
}

// With a sensitivity only the edge of the pane counts.
// Symbol: ?FrameFromPoint@CPaneFrameWnd@@SAPEAV1@VCPoint@@HPEAV1@H@Z
extern "C" void* MS_ABI impl__FrameFromPoint_CPaneFrameWnd__SAPEAV1_VCPoint__HPEAV1_H_Z(
    CPoint point, int sensitivity, const CPaneFrameWnd* excluded, int multiOnly) {
    for (HWND window : AllFrames()) {
        auto* frame = As<CPaneFrameWnd>(Permanent(window));
        if (!frame || frame == excluded || !::IsWindowVisible(window) || !frame->GetFirstVisiblePane()) continue;
        if (multiOnly && !frame->IsKindOf(CMultiPaneFrameWnd::GetThisClass())) continue;
        CRect area = WindowBounds(frame->GetFirstVisiblePane()->m_hWnd);
        if (!area.PtInRect(point)) continue;
        if (!sensitivity) return frame;
        area.DeflateRect(sensitivity, sensitivity);
        if (!area.PtInRect(point)) return frame;
    }
    return nullptr;
}

// Symbol: ?CanBeDockedToPane@CPaneFrameWnd@@UEBAHPEBVCDockablePane@@@Z
extern "C" int MS_ABI impl__CanBeDockedToPane_CPaneFrameWnd__UEBAHPEBVCDockablePane___Z(
    const void* pThis, const void* pDockablePane) {
    const auto* target = static_cast<const CDockablePane*>(pDockablePane);
    const auto* pane = PaneOf<CDockablePane>(*AsFrame(pThis));
    return target && pane && target->CanAcceptPane(pane);
}

// Symbol: ?ConvertToTabbedDocument@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__ConvertToTabbedDocument_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto* pane = As<CDockablePane>(frame->GetFirstVisiblePane());
    if (!pane) return;
    const HWND window = frame->m_hWnd;
    pane->ConvertToTabbedDocument(FALSE);
    if (IsAlive(window, *frame)) ::PostMessageW(window, impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA, 0, 0);
}

// Only frames with several panes keep a place for a pane.
// Symbol: ?StoreRecentDockSiteInfo@CPaneFrameWnd@@UEAAXPEAVCPane@@@Z
extern "C" void MS_ABI impl__StoreRecentDockSiteInfo_CPaneFrameWnd__UEAAXPEAVCPane___Z(void* pThis, void* pPane) {}

// Symbol: ?StoreRecentTabRelatedInfo@CPaneFrameWnd@@UEAAXPEAVCDockablePane@@0@Z
extern "C" void MS_ABI impl__StoreRecentTabRelatedInfo_CPaneFrameWnd__UEAAXPEAVCDockablePane__0_Z(
    void* pThis, void* pPane, void* pTabSibling) {}

// ---- size and layout ----------------------------------------------------------

// Symbol: ?CalcBorderSize@CPaneFrameWnd@@UEBAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__CalcBorderSize_CPaneFrameWnd__UEBAXAEAVCRect___Z(void* pThis, CRect* pRect) {
    const auto* pane = AsFrame(pThis)->GetPane();
    const int border = pane && !pane->IsKindOf(RUNTIME_CLASS(CMFCToolBar)) ? paneBorder : toolbarBorder;
    pRect->SetRect(border, border, border, border);
}

void CPaneFrameWnd::CalcBorderSize(CRect& rect) const {
    impl__CalcBorderSize_CPaneFrameWnd__UEBAXAEAVCRect___Z(const_cast<CPaneFrameWnd*>(this), &rect);
}

// Symbol: ?GetCaptionRect@CPaneFrameWnd@@UEBAXAEAVCRect@@@Z
extern "C" void MS_ABI impl__GetCaptionRect_CPaneFrameWnd__UEBAXAEAVCRect___Z(void* pThis, CRect* rect) {
    const auto* frame = AsFrame(pThis);
    CRect border;
    frame->CalcBorderSize(border);
    *rect = FrameBounds(*frame, border);
    const LONG top = rect->top + border.top;
    rect->SetRect(rect->left + border.left, top, rect->right - border.right, top + MembersOf(*frame).m_nCaptionHeight);
}

void CPaneFrameWnd::GetCaptionRect(CRect& rect) const {
    impl__GetCaptionRect_CPaneFrameWnd__UEBAXAEAVCRect___Z(const_cast<CPaneFrameWnd*>(this), &rect);
}

// Symbol: ?RecalcCaptionHeight@CPaneFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__RecalcCaptionHeight_CPaneFrameWnd__MEAAXXZ(void* pThis) { AsFrame(pThis)->CPaneFrameWnd::RecalcCaptionHeight(); }

void CPaneFrameWnd::RecalcCaptionHeight() {
    auto& members = MembersOf(*this);
    members.m_nCaptionHeight = ::GetSystemMetrics(SM_CYSMCAPTION) + CMFCVisualManager::GetInstance()->GetCaptionButtonExtraBorder().cy;
    const LONG smallest = members.m_nCaptionHeight + 15;
    members.m_sizeMinSize = {smallest, smallest};
}

// Symbol: ?CalcMinSize@CPaneFrameWnd@@MEAAXAEAVCSize@@PEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__CalcMinSize_CPaneFrameWnd__MEAAXAEAVCSize__PEAUtagMINMAXINFO___Z(
    void* pThis, CSize* size, MINMAXINFO* limits) {
    if (pThis && size) AsFrame(pThis)->CPaneFrameWnd::CalcMinSize(*size, limits);
}

void CPaneFrameWnd::CalcMinSize(CSize& size, MINMAXINFO* limits) {
    if (!limits) return;
    CRect border;
    CalcBorderSize(border);
    const SIZE smallest = MembersOf(*this).m_sizeMinSize;
    const LONG buttons = impl__GetCaptionButtonTotalWidth_CPaneFrameWnd__IEBAHXZ(this);
    limits->ptMinTrackSize.x = (std::max)(smallest.cx, (std::max)(static_cast<LONG>(size.cx), buttons) + border.left + border.right);
    limits->ptMinTrackSize.y = (std::max)(smallest.cy, static_cast<LONG>(size.cy + MembersOf(*this).m_nCaptionHeight + border.top + border.bottom));
}

// Symbol: ?OnGetMinMaxInfo@CPaneFrameWnd@@IEAAXPEAUtagMINMAXINFO@@@Z
extern "C" void MS_ABI impl__OnGetMinMaxInfo_CPaneFrameWnd__IEAAXPEAUtagMINMAXINFO___Z(
    void* pThis, MINMAXINFO* limits) {
    auto* frame = AsFrame(pThis);
    if (auto* pane = PaneOf<CPane>(*frame)) {
        CSize size;
        pane->GetMinSize(size);
        frame->CalcMinSize(size, limits);
    }
    frame->Default();
}

// Symbol: ?OnNcCalcSize@CPaneFrameWnd@@IEAAXHPEAUtagNCCALCSIZE_PARAMS@@@Z
extern "C" void MS_ABI impl__OnNcCalcSize_CPaneFrameWnd__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(
    void* pThis, BOOL calcValidRects, NCCALCSIZE_PARAMS* params) {
    auto* frame = AsFrame(pThis);
    frame->Default();
    CRect border;
    frame->CalcBorderSize(border);
    RECT& client = params->rgrc[0];
    client.left += border.left;
    client.top += border.top + MembersOf(*frame).m_nCaptionHeight;
    client.right = (std::max)(client.right - border.right, client.left);
    client.bottom = (std::max)(client.bottom - border.bottom, client.top);
}

// Symbol: ?OnSize@CPaneFrameWnd@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CPaneFrameWnd__IEAAXIHH_Z(
    void* pThis, unsigned int type, int width, int height) {
    auto* frame = AsFrame(pThis);
    frame->Default();
    if (auto* pane = PaneOf<CBasePane>(*frame)) pane->RecalcLayout();
    // The new size can bring the frame out of reach. OnWindowPosChanging corrects that.
    const CRect bounds = WindowBounds(frame->m_hWnd);
    ::SetWindowPos(frame->m_hWnd, nullptr, bounds.left, bounds.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(frame);
    RepaintCaption(*frame);
}

// Symbol: ?OnPaneRecalcLayout@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__OnPaneRecalcLayout_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto* pane = PaneOf<CBasePane>(*frame);
    if (!pane) return;
    RECT client{};
    ::GetClientRect(frame->m_hWnd, &client);
    pane->SetWindowPos(nullptr, 0, 0, client.right, client.bottom, SWP_NOZORDER | SWP_NOACTIVATE, nullptr);
}

// Symbol: ?AdjustLayout@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__AdjustLayout_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto* pane = PaneOf<CBasePane>(*frame);
    if (!pane) return;
    pane->RecalcLayout();
    frame->SizeToContent();
}

void CPaneFrameWnd::AdjustLayout() { impl__AdjustLayout_CPaneFrameWnd__UEAAXXZ(this); }

// Symbol: ?SizeToContent@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__SizeToContent_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    if (pThis) AsFrame(pThis)->CPaneFrameWnd::SizeToContent();
}

void CPaneFrameWnd::SizeToContent() {
    auto* pane = PaneOf<CPane>(*this);
    if (!pane) return;
    const CSize content = pane->CalcFixedLayout(FALSE, TRUE);
    const CRect bounds = WindowBounds(m_hWnd);
    RECT client{};
    ::GetClientRect(m_hWnd, &client);
    ::SetWindowPos(m_hWnd, nullptr, 0, 0, content.cx + bounds.Width() - client.right, content.cy + bounds.Height() - client.bottom,
                   SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

extern "C" void MS_ABI impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(const CPane*, RECT*, int);

// A floating toolbar wraps its buttons to the size that the user asks for.
// Symbol: ?OnSizing@CPaneFrameWnd@@IEAAXIPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnSizing_CPaneFrameWnd__IEAAXIPEAUtagRECT___Z(
    void* pThis, unsigned int nSide, RECT* lpRect) {
    auto* frame = AsFrame(pThis);
    frame->Default();
    auto* pane = MembersOf(*frame).m_bHostsToolbar ? PaneOf<CPane>(*frame) : nullptr;
    if (!pane || !lpRect) return;

    const CRect window = WindowBounds(frame->m_hWnd);
    CRect border;
    frame->CalcBorderSize(border);
    const LONG extraWidth = border.left + border.right;
    const LONG extraHeight = border.top + border.bottom + MembersOf(*frame).m_nCaptionHeight;
    const LONG width = lpRect->right - lpRect->left, height = lpRect->bottom - lpRect->top;
    if (width == window.Width() && height == window.Height()) return;
    CSize size = nSide == WMSZ_LEFT || nSide == WMSZ_RIGHT
        ? pane->StretchPane(width - extraWidth, FALSE)
        : pane->StretchPane((std::max)(height - extraHeight, 0L), TRUE);
    CRect inside(0, 0, 0, 0);   // what the borders of the toolbar take, as negative numbers
    impl__CalcInsideRect_CPane__QEBAXAEAVCRect__H_Z(pane, inside, TRUE);
    size.cx += extraWidth - inside.Width();
    size.cy += extraHeight - inside.Height();
    if (size.cx == window.Width() && size.cy == window.Height()) {
        *lpRect = *static_cast<const RECT*>(window);   // the mouse may go on without the frame
        return;
    }

    if (nSide == WMSZ_RIGHT) lpRect->right = lpRect->left + size.cx;
    else lpRect->left = lpRect->right - size.cx;
    if (nSide == WMSZ_LEFT || nSide == WMSZ_RIGHT || nSide == WMSZ_BOTTOM) lpRect->bottom = lpRect->top + size.cy;
    else lpRect->top = lpRect->bottom - size.cy;
    ::SetWindowPos(frame->m_hWnd, nullptr, lpRect->left, lpRect->top, size.cx, size.cy, SWP_NOZORDER | SWP_NOACTIVATE);
}

// The user must be able to reach the caption, so a part of the window stays in the work area.
// Symbol: ?OnWindowPosChanging@CPaneFrameWnd@@IEAAXPEAUtagWINDOWPOS@@@Z
extern "C" void MS_ABI impl__OnWindowPosChanging_CPaneFrameWnd__IEAAXPEAUtagWINDOWPOS___Z(
    void* pThis, WINDOWPOS* lpwndpos) {
    auto* frame = AsFrame(pThis);
    lpwndpos->flags |= SWP_NOACTIVATE;
    if (!(lpwndpos->flags & SWP_NOMOVE)) {
        const CRect current = WindowBounds(frame->m_hWnd);
        const bool sizes = !(lpwndpos->flags & SWP_NOSIZE);
        const int width = sizes ? lpwndpos->cx : current.Width();
        const int height = sizes ? lpwndpos->cy : current.Height();
        const int reachable = frame->GetCaptionHeight();
        const RECT requested{lpwndpos->x, lpwndpos->y, lpwndpos->x + width, lpwndpos->y + height};
        MONITORINFO monitor{sizeof(monitor)};
        if (::GetMonitorInfoW(::MonitorFromRect(&requested, MONITOR_DEFAULTTONEAREST), &monitor)) {
            const RECT& work = monitor.rcWork;
            lpwndpos->x = (std::max)(lpwndpos->x, static_cast<int>(work.left + reachable - width));
            lpwndpos->x = (std::min)(lpwndpos->x, static_cast<int>(work.right - reachable));
            lpwndpos->y = (std::max)(lpwndpos->y, static_cast<int>(work.top + reachable - height));
            lpwndpos->y = (std::min)(lpwndpos->y, static_cast<int>(work.bottom - reachable));
        }
    }
    frame->Default();
}

// Symbol: ?OnSettingChange@CPaneFrameWnd@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CPaneFrameWnd__IEAAXIPEB_W_Z(
    void* pThis, UINT flags, const wchar_t* section) {
    AsFrame(pThis)->Default();
    AsFrame(pThis)->RecalcCaptionHeight();
}

// ---- rolling up ---------------------------------------------------------------

// Symbol: ?IsRollDown@CPaneFrameWnd@@UEBAHXZ
extern "C" int MS_ABI impl__IsRollDown_CPaneFrameWnd__UEBAHXZ(void* pThis) {
    return AsFrame(pThis)->CPaneFrameWnd::IsRollDown();
}

BOOL CPaneFrameWnd::IsRollDown() const {
    const POINT cursor = CursorPosition();
    return ::WindowFromPoint(cursor) == m_hWnd && WindowBounds(m_hWnd).PtInRect(cursor);
}

// Symbol: ?IsRollUp@CPaneFrameWnd@@UEBAHXZ
extern "C" int MS_ABI impl__IsRollUp_CPaneFrameWnd__UEBAHXZ(void* pThis) {
    return AsFrame(pThis)->CPaneFrameWnd::IsRollUp();
}

BOOL CPaneFrameWnd::IsRollUp() const {
    return !MembersOf(*this).m_bPinned && !WindowBounds(m_hWnd).PtInRect(CursorPosition());
}

// Symbol: ?OnCheckRollState@CPaneFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__OnCheckRollState_CPaneFrameWnd__MEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto& members = MembersOf(*frame);
    const bool down = frame->IsRollDown() != FALSE;
    const bool up = frame->IsRollUp() != FALSE;
    const CRect bounds = WindowBounds(frame->m_hWnd);
    int height = 0;
    if (down && members.m_bRolledUp) {
        height = members.m_nHeightBeforeRollUp;
    } else if (up && !members.m_bRolledUp) {
        RECT client{};
        ::GetClientRect(frame->m_hWnd, &client);
        members.m_nHeightBeforeRollUp = bounds.Height();
        height = bounds.Height() - client.bottom;
    } else {
        return;
    }
    members.m_bRolledUp = !members.m_bRolledUp;
    ::SetWindowPos(frame->m_hWnd, nullptr, 0, 0, bounds.Width(), height, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static bool HasRollUpPane(CPaneFrameWnd& frame) {
    auto* pane = PaneOf<CBasePane>(frame);
    return pane && (pane->GetControlBarStyle() & autoRollUp);
}

// Symbol: ?OnSetRollUpTimer@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__OnSetRollUpTimer_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    if (HasRollUpPane(*AsFrame(pThis))) impl__SetRollUpTimer_CPaneFrameWnd__IEAAXXZ(pThis);
}

// A pane that rolls up keeps the timer.
// Symbol: ?OnKillRollUpTimer@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__OnKillRollUpTimer_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    if (!HasRollUpPane(*AsFrame(pThis))) impl__KillRollupTimer_CPaneFrameWnd__IEAAXXZ(pThis);
}

// The pin comes and goes with the timer.
// Symbol: ?SetRollUpTimer@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__SetRollUpTimer_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto& members = MembersOf(*frame);
    if (members.m_nRollTimerID) return;
    frame->SetCaptionButtons(members.m_dwCaptionButtons | pinFlag);
    RepaintCaption(*frame);
    members.m_nRollTimerID = static_cast<UINT>(::SetTimer(frame->m_hWnd, rollUpTimer, impl__m_nRollTimeOut_CPaneFrameWnd__2IA, nullptr));
}

// Symbol: ?KillRollupTimer@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__KillRollupTimer_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto& members = MembersOf(*frame);
    if (!members.m_nRollTimerID) return;
    ::KillTimer(frame->m_hWnd, std::exchange(members.m_nRollTimerID, 0u));
    frame->SetCaptionButtons(members.m_dwCaptionButtons & ~pinFlag);
    RepaintCaption(*frame);
}

// Symbol: ?SetDockingTimer@CPaneFrameWnd@@QEAAXI@Z
extern "C" void MS_ABI impl__SetDockingTimer_CPaneFrameWnd__QEAAXI_Z(
    void* pThis, unsigned int nTimeOut) {
    MembersOf(*AsFrame(pThis)).m_nDockTimerID =
        static_cast<UINT>(::SetTimer(AsFrame(pThis)->m_hWnd, dockingTimer, nTimeOut, nullptr));
}

// Symbol: ?KillDockingTimer@CPaneFrameWnd@@QEAAXXZ
extern "C" void MS_ABI impl__KillDockingTimer_CPaneFrameWnd__QEAAXXZ(void* pThis) {
    ::KillTimer(AsFrame(pThis)->m_hWnd, std::exchange(MembersOf(*AsFrame(pThis)).m_nDockTimerID, 0u));
}

// Symbol: ?OnTimer@CPaneFrameWnd@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CPaneFrameWnd__IEAAX_K_Z(
    void* pThis, UINT_PTR timer) {
    auto* frame = AsFrame(pThis);
    if (timer == dockingTimer) {
        // The mouse rests over a place to dock.
        if (auto* manager = ManagerOf(*frame))
            Virtual<17>(impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z)(manager, frame);
        return;
    }
    const HWND window = frame->m_hWnd;
    if (timer == rollUpTimer) frame->OnCheckRollState();
    if (IsAlive(window, *frame)) frame->Default();
}

// ---- caption buttons ----------------------------------------------------------

// Symbol: ?FindButton@CPaneFrameWnd@@IEBAPEAVCMFCCaptionButton@@I@Z
extern "C" CMFCCaptionButton* MS_ABI impl__FindButton_CPaneFrameWnd__IEBAPEAVCMFCCaptionButton__I_Z(
    const void* pThis, UINT id) {
    for (auto* button : ButtonsOf(*AsFrame(pThis)))
        if (button->m_nHit == id) return button;
    return nullptr;
}

// Symbol: ?FindButton@CPaneFrameWnd@@IEBAPEAVCMFCCaptionButton@@VCPoint@@@Z
extern "C" CMFCCaptionButton* MS_ABI impl__FindButton_CPaneFrameWnd__IEBAPEAVCMFCCaptionButton__VCPoint___Z(
    const void* pThis, CPoint point) {
    // The mouse finds a button next to its picture: its place counts from the inner side of the border.
    const auto* frame = AsFrame(pThis);
    const CRect window = WindowBounds(frame->m_hWnd);
    CRect border;
    frame->CalcBorderSize(border);
    const POINT position{point.x - window.left - border.left, point.y - window.top - border.top};
    for (auto* button : ButtonsOf(*frame))
        if (button->GetRect().PtInRect(position)) return button;
    return nullptr;
}

// Symbol: ?GetCaptionButtonTotalWidth@CPaneFrameWnd@@IEBAHXZ
extern "C" int MS_ABI impl__GetCaptionButtonTotalWidth_CPaneFrameWnd__IEBAHXZ(const void* pThis) {
    int width = 0;
    for (const auto* button : ButtonsOf(*AsFrame(pThis))) width += button->GetRect().Width();
    return width;
}

// Symbol: ?AddButton@CPaneFrameWnd@@MEAAXI@Z
extern "C" void MS_ABI impl__AddButton_CPaneFrameWnd__MEAAXI_Z(void* pThis, UINT id) {
    auto* frame = AsFrame(pThis);
    if (ButtonWith(*frame, id)) return;
    auto* button = new CMFCCaptionButton(id);
    button->SetMiniFrameButton();
    MembersOf(*frame).m_lstCaptionButtons.AddHead(button);
}

// Symbol: ?RemoveButton@CPaneFrameWnd@@IEAAXI@Z
extern "C" void MS_ABI impl__RemoveButton_CPaneFrameWnd__IEAAXI_Z(void* pThis, UINT id) {
    auto* frame = AsFrame(pThis);
    auto* button = ButtonWith(*frame, id);
    if (!button) return;
    auto& list = MembersOf(*frame).m_lstCaptionButtons;
    list.RemoveAt(list.Find(button));
    delete button;
    impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(frame);
}

// Symbol: ?RemoveAllCaptionButtons@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__RemoveAllCaptionButtons_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    const auto buttons = ButtonsOf(*frame);
    MembersOf(*frame).m_lstCaptionButtons.RemoveAll();
    for (auto* button : buttons) delete button;
}

// Symbol: ?ShowButton@CPaneFrameWnd@@IEAAXIH@Z
extern "C" void MS_ABI impl__ShowButton_CPaneFrameWnd__IEAAXIH_Z(void* pThis, UINT id, BOOL hidden) {
    // TRUE hides the button, whatever the public header calls the argument.
    auto* button = ButtonWith(*AsFrame(pThis), id);
    if (!button) return;
    button->m_bHidden = hidden;
    impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(pThis);
}

// Symbol: ?ReplaceButton@CPaneFrameWnd@@IEAAXII@Z
extern "C" void MS_ABI impl__ReplaceButton_CPaneFrameWnd__IEAAXII_Z(
    void* pThis, unsigned int uiOldID, unsigned int uiNewID) {
    if (auto* button = ButtonWith(*AsFrame(pThis), uiOldID)) button->m_nHit = uiNewID;
}

// Symbol: ?SetCaptionButtons@CPaneFrameWnd@@UEAAXK@Z
extern "C" void MS_ABI impl__SetCaptionButtons_CPaneFrameWnd__UEAAXK_Z(
    void* pThis, unsigned long dwButtons) {
    auto* frame = AsFrame(pThis);
    impl__RemoveAllCaptionButtons_CPaneFrameWnd__IEAAXXZ(frame);
    MembersOf(*frame).m_dwCaptionButtons = dwButtons;
    if (dwButtons & closeFlag) {
        const auto* pane = PaneOf<CBasePane>(*frame);
        if (pane && pane->CanBeClosed()) frame->AddButton(hitClose);
    }
    if (dwButtons & pinFlag) frame->AddButton(hitPin);
    if (dwButtons & menuFlag) frame->AddButton(hitMinimize);
    if (dwButtons & customizeFlag) frame->AddButton(hitOptions);
    impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(frame);
}

// From the right end of the caption to the left. Without space the buttons pile up at the left end.
// Symbol: ?ArrangeCaptionButtons@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    CRect caption;
    frame->GetCaptionRect(caption);
    const int width = CMFCCaptionButton::GetSize().cx;
    LONG left = caption.right - width;
    const auto buttons = ButtonsOf(*frame);
    for (auto button = buttons.rbegin(); button != buttons.rend(); ++button) {
        (*button)->Move(CPoint((std::max)(left, static_cast<LONG>(caption.left)), caption.top), (*button)->m_bHidden);
        if (!(*button)->m_bHidden) left -= width + buttonSpacing;
    }
    impl__UpdateTooltips_CPaneFrameWnd__IEAAXXZ(frame);
}

// Symbol: ?RedrawCaptionButton@CPaneFrameWnd@@IEAAXPEAVCMFCCaptionButton@@@Z
extern "C" void MS_ABI impl__RedrawCaptionButton_CPaneFrameWnd__IEAAXPEAVCMFCCaptionButton___Z(
    void* pThis, void* pButton) {
    auto* frame = AsFrame(pThis);
    if (!pButton) return;
    auto& redraw = MembersOf(*frame).m_rectRedraw;
    const CRect area = static_cast<CMFCCaptionButton*>(pButton)->GetRect();
    redraw = *static_cast<const RECT*>(area);
    RepaintCaption(*frame);
    ::SetRectEmpty(&redraw);
    ::UpdateWindow(frame->m_hWnd);
}

// The frame has the mouse while it is over a button, to notice when it leaves.
// Symbol: ?OnTrackCaptionButtons@CPaneFrameWnd@@MEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnTrackCaptionButtons_CPaneFrameWnd__MEAAXVCPoint___Z(
    void* pThis, CPoint point) {
    auto* frame = AsFrame(pThis);
    auto& members = MembersOf(*frame);
    auto* button = impl__FindButton_CPaneFrameWnd__IEBAPEAVCMFCCaptionButton__VCPoint___Z(frame, point);
    const UINT hot = button ? button->m_nHit : 0;
    if (hot == members.m_nHot) return;

    auto* previous = ButtonWith(*frame, std::exchange(members.m_nHot, hot));
    if (button) {
        if (!previous && !members.m_nHit) ::SetCapture(frame->m_hWnd);
        button->m_bFocused = TRUE;
        impl__RedrawCaptionButton_CPaneFrameWnd__IEAAXPEAVCMFCCaptionButton___Z(frame, button);
    }
    if (previous) {
        previous->m_bFocused = FALSE;
        impl__RedrawCaptionButton_CPaneFrameWnd__IEAAXPEAVCMFCCaptionButton___Z(frame, previous);
    }
    if (!button && !members.m_nHit) ::ReleaseCapture();
}

// Symbol: ?StopCaptionButtonsTracking@CPaneFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__StopCaptionButtonsTracking_CPaneFrameWnd__MEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto& members = MembersOf(*frame);
    if (!members.m_nHit && !members.m_nHot) return;
    ::ReleaseCapture();
    if (auto* button = ButtonWith(*frame, std::exchange(members.m_nHit, 0u))) {
        button->m_bPushed = FALSE;
        impl__RedrawCaptionButton_CPaneFrameWnd__IEAAXPEAVCMFCCaptionButton___Z(frame, button);
    }
    if (auto* button = ButtonWith(*frame, std::exchange(members.m_nHot, 0u))) {
        button->m_bFocused = FALSE;
        impl__RedrawCaptionButton_CPaneFrameWnd__IEAAXPEAVCMFCCaptionButton___Z(frame, button);
    }
}

// One tool for each button, numbered from one.
// Symbol: ?SetCaptionButtonsToolTips@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__SetCaptionButtonsToolTips_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    const auto& members = MembersOf(*frame);
    if (!members.m_pToolTip || !members.m_pToolTip->m_hWnd) return;
    const HWND tooltip = members.m_pToolTip->m_hWnd;
    const auto count = static_cast<UINT_PTR>(members.m_lstCaptionButtons.GetCount());
    TOOLINFOW tool{UINT(TTTOOLINFOW_V2_SIZE)};
    tool.hwnd = frame->m_hWnd;
    tool.lpszText = LPSTR_TEXTCALLBACKW;
    auto registered = static_cast<UINT_PTR>(::SendMessageW(tooltip, TTM_GETTOOLCOUNT, 0, 0));
    while (registered > count) {
        tool.uId = registered--;
        ::SendMessageW(tooltip, TTM_DELTOOLW, 0, reinterpret_cast<LPARAM>(&tool));
    }
    while (registered < count) {
        tool.uId = ++registered;
        if (!::SendMessageW(tooltip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&tool))) break;
    }
}

// Symbol: ?UpdateTooltips@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateTooltips_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    const auto* tooltip = MembersOf(*frame).m_pToolTip;
    if (!tooltip || !tooltip->m_hWnd) return;
    impl__SetCaptionButtonsToolTips_CPaneFrameWnd__IEAAXXZ(frame);

    // The control expects client coordinates.
    CRect border;
    frame->CalcBorderSize(border);
    const LONG captionHeight = MembersOf(*frame).m_nCaptionHeight;
    TOOLINFOW tool{UINT(TTTOOLINFOW_V2_SIZE)};
    tool.hwnd = frame->m_hWnd;
    for (const auto* button : ButtonsOf(*frame)) {
        ++tool.uId;
        CRect area(0, 0, 0, 0);
        if (!button->m_bHidden) {
            area = button->GetRect();
            area.OffsetRect(-border.left, -border.top - captionHeight);
        }
        tool.rect = *static_cast<const RECT*>(area);
        ::SendMessageW(tooltip->m_hWnd, TTM_NEWTOOLRECTW, 0, reinterpret_cast<LPARAM>(&tool));
    }
}

// Symbol: ?OnUpdateToolTips@CPaneFrameWnd@@IEAA_J_K_J@Z
extern "C" LRESULT MS_ABI impl__OnUpdateToolTips_CPaneFrameWnd__IEAA_J_K_J_Z(
    void* pThis, WPARAM types, LPARAM param) {
    auto* frame = AsFrame(pThis);
    if (types & miniFrameTooltip) {
        CTooltipManager::DeleteToolTip(MembersOf(*frame).m_pToolTip);
        CreateCaptionTooltip(*frame);
        impl__UpdateTooltips_CPaneFrameWnd__IEAAXXZ(frame);
    }
    return 0;
}

// Symbol: ?OnNeedTipText@CPaneFrameWnd@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CPaneFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    void* pThis, unsigned int, NMHDR* header, LRESULT* result) {
    if (!header) impl__AfxThrowInvalidArgException__YAXXZ();
    const auto* frame = AsFrame(pThis);
    const auto* tooltip = MembersOf(*frame).m_pToolTip;
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA || !tooltip || !tooltip->m_hWnd ||
        tooltip->m_hWnd != header->hwndFrom) return FALSE;
    const auto buttons = ButtonsOf(*frame);
    if (!header->idFrom || header->idFrom > buttons.size()) return FALSE;
    const auto* button = buttons[header->idFrom - 1];
    if (button->m_bDroppedDown) return FALSE;

    UINT resource = 0;
    const wchar_t* fallback = nullptr;
    switch (button->m_nHit) {
    case hitMinimize:
    case hitPin:
        resource = 0x3ea1;   // IDS_AFXBARRES_AUTOHIDEBAR
        fallback = L"Auto Hide";
        break;
    case hitClose:
        resource = 0x3ee9;   // IDS_AFXBARRES_CLOSE
        fallback = L"Close";
        break;
    case hitOptions:
        resource = 0x4279;   // IDS_AFXBARRES_TOOLBAR_OPTIONS
        fallback = L"Toolbar Options";
        break;
    default:
        return FALSE;
    }
    const auto module = static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(resource));
    const wchar_t* image = nullptr;
    const int length = module ? ::LoadStringW(module, resource, reinterpret_cast<LPWSTR>(&image), 0) : 0;
    // The control uses the text after the notification returns.
    thread_local std::wstring text;
    if (length > 0) text.assign(image, length);
    else text.assign(fallback);
    if (header->code == static_cast<UINT>(TTN_GETDISPINFOA)) {
        thread_local std::string ansiText;
        const int bytes = ::WideCharToMultiByte(CP_ACP, 0, text.c_str(), -1, nullptr, 0, nullptr, nullptr);
        if (!bytes) return FALSE;
        ansiText.resize(bytes);
        ::WideCharToMultiByte(CP_ACP, 0, text.c_str(), -1, ansiText.data(), bytes, nullptr, nullptr);
        reinterpret_cast<NMTTDISPINFOA*>(header)->lpszText = ansiText.data();
    } else {
        reinterpret_cast<NMTTDISPINFOW*>(header)->lpszText = text.data();
    }
    if (result) *result = 0;
    return TRUE;
}

BOOL CPaneFrameWnd::OnNotify(WPARAM id, LPARAM notification, LRESULT* result) { return CWnd::OnNotify(id, notification, result); }

// Symbol: ?PreTranslateMessage@CPaneFrameWnd@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CPaneFrameWnd__UEAAHPEAUtagMSG___Z(
    void* pThis, MSG* message) {
    return pThis ? AsFrame(pThis)->CPaneFrameWnd::PreTranslateMessage(message) : FALSE;
}

BOOL CPaneFrameWnd::PreTranslateMessage(MSG* message) {
    if (!message) return FALSE;
    switch (message->message) {
    case WM_KEYDOWN: case WM_SYSKEYDOWN:
    case WM_MOUSEMOVE: case WM_NCMOUSEMOVE:
    case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_MBUTTONDOWN:
    case WM_LBUTTONUP: case WM_RBUTTONUP: case WM_MBUTTONUP:
    case WM_NCLBUTTONDOWN: case WM_NCRBUTTONDOWN: case WM_NCMBUTTONDOWN:
    case WM_NCLBUTTONUP: case WM_NCRBUTTONUP: case WM_NCMBUTTONUP:
        if (const auto* tooltip = MembersOf(*this).m_pToolTip; tooltip && tooltip->m_hWnd)
            ::SendMessageW(tooltip->m_hWnd, TTM_RELAYEVENT, 0, reinterpret_cast<LPARAM>(message));
        break;
    }
    return CWnd::PreTranslateMessage(message);
}

// ---- painting -----------------------------------------------------------------

// Symbol: ?OnDrawBorder@CPaneFrameWnd@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawBorder_CPaneFrameWnd__MEAAXPEAVCDC___Z(void* pThis, void* pDC) {
    auto* frame = AsFrame(pThis);
    auto* dc = static_cast<CDC*>(pDC);
    CRect border;
    frame->CalcBorderSize(border);
    const CRect bounds = FrameBounds(*frame, border);
    auto* manager = CMFCVisualManager::GetInstance();
    if (auto* toolbar = PaneOf<CMFCToolBar>(*frame)) manager->OnDrawFloatingToolbarBorder(dc, toolbar, bounds, border);
    else manager->OnDrawMiniFrameBorder(dc, frame, bounds, border);
}

// Symbol: ?OnDrawCaptionButtons@CPaneFrameWnd@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDrawCaptionButtons_CPaneFrameWnd__MEAAXPEAVCDC___Z(
    void* pThis, CDC* dc) {
    const auto* frame = AsFrame(pThis);
    ::SetBkMode(dc->m_hDC, TRANSPARENT);
    for (auto* button : ButtonsOf(*frame)) {
        button->m_bEnabled = TRUE;
        // The pin of a frame that does not roll up points down.
        const BOOL released = button->m_nHit != hitPin || !MembersOf(*frame).m_bPinned;
        button->OnDraw(dc, TRUE, button->m_nHit == hitOptions, released, FALSE);
    }
}

namespace {
// The text ends before the first button.
void DrawCaptionText(CPaneFrameWnd& frame, CDC& dc, CRect caption, COLORREF color) {
    CRect area = caption;
    area.DeflateRect(2, 0);
    for (const auto* button : ButtonsOf(frame)) {
        if (button->m_bHidden) continue;
        const CRect rect = button->GetRect();
        if (button->m_bLeftAlign) area.left = (std::max)(area.left, rect.right + 2);
        else area.right = (std::min)(area.right, rect.left - 2);
    }
    const HGDIOBJ previous = ::SelectObject(dc.m_hDC, openmfc::detail::tabs::Global().fontBold.m_hObject);
    ::SetBkMode(dc.m_hDC, TRANSPARENT);
    ::SetTextColor(dc.m_hDC, color);
    const CString text = frame.GetCaptionText();
    ::DrawTextW(dc.m_hDC, text.GetString(), text.GetLength(), area, DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    ::SelectObject(dc.m_hDC, previous);
}
}  // namespace

// Symbol: ?OnNcPaint@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnNcPaint_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    const auto& members = MembersOf(*frame);
    const HWND window = frame->m_hWnd;
    const HDC target = ::GetWindowDC(window);
    if (!target) return;
    const CRect bounds = WindowBounds(window);
    const int width = bounds.Width(), height = bounds.Height();

    const HDC memory = ::CreateCompatibleDC(target);
    const HBITMAP picture = ::CreateCompatibleBitmap(target, width, height);
    const HGDIOBJ previous = ::SelectObject(memory, picture);
    {
        CDC dc;
        dc.Attach(memory);
        frame->OnDrawBorder(&dc);
        CRect caption;
        frame->GetCaptionRect(caption);
        const COLORREF color = CMFCVisualManager::GetInstance()->OnFillMiniFrameCaption(&dc, caption, frame, members.m_bActive);
        DrawCaptionText(*frame, dc, caption, color);
        frame->OnDrawCaptionButtons(&dc);
        dc.Detach();
    }

    // The client area belongs to the pane.
    RECT client{};
    ::GetClientRect(window, &client);
    CRect corner = bounds;
    ::MapWindowPoints(HWND_DESKTOP, window, reinterpret_cast<POINT*>(static_cast<RECT*>(corner)), 2);
    ::OffsetRect(&client, -corner.left, -corner.top);
    ::ExcludeClipRect(target, client.left, client.top, client.right, client.bottom);
    if (!::IsRectEmpty(&members.m_rectRedraw)) {
        const RECT& part = members.m_rectRedraw;
        ::IntersectClipRect(target, part.left, part.top, part.right, part.bottom);
    }
    ::BitBlt(target, 0, 0, width, height, memory, 0, 0, SRCCOPY);
    ::SelectObject(memory, previous);
    ::DeleteObject(picture);
    ::DeleteDC(memory);
    ::ReleaseDC(window, target);
    frame->Default();
}

// The pane covers the client area.
// Symbol: ?OnEraseBkgnd@CPaneFrameWnd@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CPaneFrameWnd__IEAAHPEAVCDC___Z(
    void* pThis, void* /*pDC*/) { return TRUE; }

// Symbol: ?RedrawAll@CPaneFrameWnd@@SAXXZ
extern "C" void MS_ABI impl__RedrawAll_CPaneFrameWnd__SAXXZ() {
    const auto frames = AllFrames();
    for (HWND window : frames)
        ::RedrawWindow(window, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_UPDATENOW | RDW_ALLCHILDREN);
}

// ---- the mouse and the focus --------------------------------------------------

// The caption is part of the client area unless the caller asks for it.
// Symbol: ?HitTest@CPaneFrameWnd@@UEAA_JVCPoint@@H@Z
extern "C" __int64 MS_ABI impl__HitTest_CPaneFrameWnd__UEAA_JVCPoint__H_Z(
    void* pThis, CPoint point, int detectCaption) {
    auto* frame = AsFrame(pThis);
    const CRect window = WindowBounds(frame->m_hWnd);
    if (!window.PtInRect(point)) return HTNOWHERE;
    RECT client{};
    ::GetClientRect(frame->m_hWnd, &client);
    ::MapWindowPoints(frame->m_hWnd, HWND_DESKTOP, reinterpret_cast<POINT*>(&client), 2);
    if (::PtInRect(&client, point)) return HTCLIENT;
    CRect border;
    frame->CalcBorderSize(border);
    const RECT inner{window.left + border.left, window.top + border.top, window.right - border.right, window.bottom - border.bottom};
    const LONG captionBottom = inner.top + static_cast<LONG>(MembersOf(*frame).m_nCaptionHeight);
    if (point.x >= inner.left && point.x < inner.right && point.y >= inner.top && point.y < captionBottom) {
        if (detectCaption) return HTCAPTION;
        const auto* button = impl__FindButton_CPaneFrameWnd__IEBAPEAVCMFCCaptionButton__VCPoint___Z(frame, point);
        return button ? button->m_nHit : HTCLIENT;
    }

    // A toolbar has no corners because its size changes in one direction only.
    const LONG corner = PaneOf<CMFCToolBar>(*frame) ? 0 : 16;
    if (point.y < window.top + corner) {
        if (point.x < window.left + corner) return HTTOPLEFT;
        if (point.x >= window.right - corner) return HTTOPRIGHT;
    } else if (point.y >= window.bottom - corner) {
        if (point.x < window.left + corner) return HTBOTTOMLEFT;
        if (point.x >= window.right - corner) return HTBOTTOMRIGHT;
    }
    if (point.y < inner.top) return HTTOP;
    if (point.x < inner.left) return HTLEFT;
    if (point.y >= inner.bottom) return HTBOTTOM;
    return point.x >= inner.right ? HTRIGHT : HTNOWHERE;
}

// Symbol: ?OnNcHitTest@CPaneFrameWnd@@IEAA_JVCPoint@@@Z
extern "C" __int64 MS_ABI impl__OnNcHitTest_CPaneFrameWnd__IEAA_JVCPoint___Z(
    void* pThis, CPoint point) {
    if (impl__IsCustModeAndNotFloatingToolbar_CPaneFrameWnd__IEBAHXZ(pThis)) return HTNOWHERE;
    const LRESULT hit = AsFrame(pThis)->HitTest(point, FALSE);
    if (hit != HTNOWHERE || !WindowBounds(AsFrame(pThis)->m_hWnd).PtInRect(point)) return hit;
    return AsFrame(pThis)->Default();   // a part of the system frame
}

// While the user customizes the toolbars, only they react.
// Symbol: ?IsCustModeAndNotFloatingToolbar@CPaneFrameWnd@@IEBAHXZ
extern "C" int MS_ABI impl__IsCustModeAndNotFloatingToolbar_CPaneFrameWnd__IEBAHXZ(
    const void* pThis) {
    return impl__m_bCustomizeMode_CMFCToolBar__1HA && !PaneOf<CMFCToolBar>(*AsFrame(pThis));
}

// Symbol: ?OnSetCursor@CPaneFrameWnd@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CPaneFrameWnd__IEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* /*pWnd*/, unsigned int nHitTest, unsigned int /*message*/) {
    const wchar_t* cursor = nullptr;
    switch (nHitTest) {
    case HTLEFT: case HTRIGHT: cursor = IDC_SIZEWE; break;
    case HTTOP: case HTBOTTOM: cursor = IDC_SIZENS; break;
    case HTTOPLEFT: case HTBOTTOMRIGHT: cursor = IDC_SIZENWSE; break;
    case HTTOPRIGHT: case HTBOTTOMLEFT: cursor = IDC_SIZENESW; break;
    default: return static_cast<int>(AsFrame(pThis)->Default());
    }
    ::SetCursor(::LoadCursorW(nullptr, cursor));
    return TRUE;
}

// Symbol: ?OnMouseActivate@CPaneFrameWnd@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnMouseActivate_CPaneFrameWnd__IEAAHPEAVCWnd__II_Z(
    void* pThis, CWnd* /*pDesktopWnd*/, unsigned int /*nHitTest*/, unsigned int /*message*/) {
    // The commands of a toolbar are for the active window.
    if (PaneOf<CMFCToolBar>(*AsFrame(pThis))) return MA_NOACTIVATE;
    return static_cast<int>(AsFrame(pThis)->Default());
}

// The first visible pane takes the focus. A toolbar does not, and gives it back after the frame moved.
// Symbol: ?OnSetFocus@CPaneFrameWnd@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CPaneFrameWnd__IEAAXPEAVCWnd___Z(void* pThis, CWnd* previous) {
    auto* frame = AsFrame(pThis);
    frame->Default();
    MembersOf(*frame).m_hLastFocusWnd = previous && PaneOf<CMFCToolBar>(*frame) ? previous->m_hWnd : nullptr;
    if (auto* pane = As<CBasePane>(frame->GetFirstVisiblePane()); pane && pane->CanFocus()) ::SetFocus(pane->m_hWnd);
    if (auto* owner = frame->GetParentFrame())
        ::SetWindowPos(owner->m_hWnd, HWND_TOP, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);
}

// Symbol: ?OnExitSizeMove@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnExitSizeMove_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto& last = MembersOf(*AsFrame(pThis)).m_hLastFocusWnd;
    if (::IsWindow(last)) ::SetFocus(last);
    last = nullptr;
}

namespace {
void SetActive(CPaneFrameWnd& frame, bool active) {
    auto& members = MembersOf(frame);
    if ((members.m_bActive != FALSE) == active) return;
    members.m_bActive = active;
    RepaintCaption(frame);
}
}  // namespace

// The owner decides about a synchronized frame.
// Symbol: ?OnNcActivate@CPaneFrameWnd@@IEAAHH@Z
extern "C" int MS_ABI impl__OnNcActivate_CPaneFrameWnd__IEAAHH_Z(void* pThis, int) {
    auto* frame = AsFrame(pThis);
    if (frame->GetStyle() & synchronizedActivation) return !(frame->m_nFlags & 0x200 /* WF_KEEPMINIACTIVE */);
    SetActive(*frame, ::GetFocus() == frame->m_hWnd);
    return TRUE;
}

// Symbol: ?OnFloatStatus@CPaneFrameWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnFloatStatus_CPaneFrameWnd__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 wParam, __int64 /*lParam*/) {
    const HWND window = AsFrame(pThis)->m_hWnd;
    const bool synchronized = (AsFrame(pThis)->GetStyle() & synchronizedActivation) != 0;
    if (wParam & (showFrame | hideFrame))
        ::SetWindowPos(window, nullptr, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE |
                       (wParam & showFrame ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    if (wParam & (enableFrame | disableFrame)) ::EnableWindow(window, (wParam & enableFrame) != 0);
    if ((wParam & (activateFrame | deactivateFrame)) && synchronized) {
        impl__ModifyStyle_CWnd__QEAAHKKI_Z(AsFrame(pThis), synchronizedActivation, 0, 0);
        ::SendMessageW(window, WM_NCACTIVATE, (wParam & activateFrame) != 0, 0);
        impl__ModifyStyle_CWnd__QEAAHKKI_Z(AsFrame(pThis), 0, synchronizedActivation, 0);
    }
    return (wParam & askSynchronized) && synchronized;
}

// Symbol: ?OnIdleUpdateCmdUI@CPaneFrameWnd@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnIdleUpdateCmdUI_CPaneFrameWnd__IEAA_J_K_J_Z(
    void* pThis, unsigned __int64 /*wParam*/, __int64 /*lParam*/) {
    auto* frame = AsFrame(pThis);
    const HWND focus = ::GetFocus();
    SetActive(*frame, focus && (focus == frame->m_hWnd || ::IsChild(frame->m_hWnd, focus)));

    auto* owner = As<CFrameWnd>(Permanent(MembersOf(*frame).m_hParentWnd));
    if (!owner) return 0;
    if (frame->IsKindOf(CMultiPaneFrameWnd::GetThisClass())) {
        for (auto* pane : openmfc::detail::ContainerPanes(static_cast<CMultiPaneFrameWnd*>(frame)->GetContainerManager()))
            pane->OnUpdateCmdUI(owner, TRUE);
    } else if (auto* pane = PaneOf<CBasePane>(*frame)) {
        pane->OnUpdateCmdUI(owner, TRUE);
    }
    return 0;
}

// A dockable pane shows its own menu for the whole frame. Other panes show the
// list of panes, and only for the caption.
// Symbol: ?OnContextMenu@CPaneFrameWnd@@IEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnContextMenu_CPaneFrameWnd__IEAAXPEAVCWnd__VCPoint___Z(
    void* pThis, CWnd*, CPoint point) {
    auto* frame = AsFrame(pThis);
    frame->StopCaptionButtonsTracking();
    if (auto* pane = PaneOf<CDockablePane>(*frame)) pane->OnShowControlBarMenu(point);
    else if (auto* other = PaneOf<CBasePane>(*frame); other && frame->HitTest(point, TRUE) == HTCAPTION)
        other->OnPaneContextMenu(Permanent(MembersOf(*frame).m_hParentWnd), point);
}

// ---- dragging and docking -----------------------------------------------------

// Symbol: ?GetDockingMode@CPaneFrameWnd@@UEBA?AW4AFX_DOCK_TYPE@@XZ
extern "C" int MS_ABI impl__GetDockingMode_CPaneFrameWnd__UEBA_AW4AFX_DOCK_TYPE__XZ(
    const void* pThis) {
    // Without a pane this is the mode of the application.
    return Virtual<112>(impl__GetDockingMode_CBasePane__UEBA_AW4AFX_DOCK_TYPE__XZ)(PaneOf<CBasePane>(*AsFrame(pThis)));
}

// Symbol: ?OnCapture@CPaneFrameWnd@@MEAAXH@Z
extern "C" void MS_ABI impl__OnCapture_CPaneFrameWnd__MEAAXH_Z(
    void* pThis, int capture) {
    if (auto* pane = PaneOf<CPane>(*AsFrame(pThis))) pane->SetDragMode(capture);
}

namespace {
bool IsDragging(const CPaneFrameWnd& frame) { return MembersOf(frame).m_bCaptured; }

// The frame whose panes dock at the guides of the smart mode.
CMultiPaneFrameWnd* DocksByGuides(CPaneFrameWnd& frame) {
    constexpr int smart = 0x80;   // DT_SMART
    if (!(frame.GetDockingMode() & smart) || !frame.IsKindOf(CMultiPaneFrameWnd::GetThisClass()) || !ManagerOf(frame)) return nullptr;
    return static_cast<CMultiPaneFrameWnd*>(&frame);
}

void EndDragging(CPaneFrameWnd& frame) {
    if (DocksByGuides(frame)) {
        openmfc::detail::ClearPaneFrameDockPreview(frame);
        openmfc::detail::StopSmartDocking(*ManagerOf(frame));
        if (!::IsWindowVisible(frame.m_hWnd) && frame.GetFirstVisiblePane()) ::ShowWindow(frame.m_hWnd, SW_SHOWNA);
    }
    MembersOf(frame).m_bCaptured = false;
    impl__KillDockingTimer_CPaneFrameWnd__QEAAXXZ(&frame);
    ::ReleaseCapture();
    frame.OnCapture(FALSE);
}
}  // namespace

bool openmfc::detail::EndPaneFrameDockDrag(CPaneFrameWnd& frame) {
    const bool dragging = IsDragging(frame);
    if (dragging) EndDragging(frame);
    ClearPaneFrameDockPreview(frame);
    return dragging;
}

void openmfc::detail::ClearPaneFrameDockPreview(CPaneFrameWnd& frame) {
    impl__EndDrawDragFrame_CMFCDragFrameImpl__QEAAXH_Z(&MembersOf(frame).m_dragFrameImpl, TRUE);
}

// Symbol: ?EnterDragMode@CPaneFrameWnd@@MEAAXPEAUHWND__@@@Z
extern "C" void MS_ABI impl__EnterDragMode_CPaneFrameWnd__MEAAXPEAUHWND_____Z(void* frame, HWND destroyOnRelease) {
    auto& members = MembersOf(*AsFrame(frame));
    if (members.m_bCaptured) return;
    members.m_hWndToDestroyOnRelease = destroyOnRelease;
    members.m_ptHot = CursorPosition();
    ::SetCapture(AsFrame(frame)->m_hWnd);
    members.m_bCaptured = true;
    AsFrame(frame)->OnCapture(TRUE);
    openmfc::detail::BeginDockDrag(members.m_dragFrameImpl, *AsFrame(frame), ManagerOf(*AsFrame(frame)), members.m_ptHot);
}

void CPaneFrameWnd::BeginPaneDrag() { EnterDragMode(nullptr); }

// Symbol: ?StartTearOff@CPaneFrameWnd@@QEAAHPEAVCMFCPopupMenu@@@Z
extern "C" int MS_ABI impl__StartTearOff_CPaneFrameWnd__QEAAHPEAVCMFCPopupMenu___Z(void* pThis, void*) {
    auto* frame = AsFrame(pThis);
    if (!frame || !frame->m_hWnd || !frame->GetPane()) return FALSE;
    frame->EnterDragMode(nullptr);
    return ::GetCapture() == frame->m_hWnd;
}

// The pane can float again where it is now, with the same place under the mouse.
// Symbol: ?SaveRecentFloatingState@CPaneFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__SaveRecentFloatingState_CPaneFrameWnd__MEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto& recent = MembersOf(*frame).m_rectRecentFloatingRect;
    if (!::GetWindowRect(frame->m_hWnd, &recent)) return;
    auto* pane = PaneOf<CPane>(*frame);
    if (!pane) return;
    pane->m_recentDockInfo.m_layout.m_rectRecentFloatingRect = recent;
    POINT cursor = CursorPosition();
    ::ScreenToClient(pane->m_hWnd, &cursor);
    pane->m_ptClientHotSpot = CPoint(cursor);
}

// Symbol: ?OnLButtonDown@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* pThis, unsigned int, CPoint) {
    auto* frame = AsFrame(pThis);
    auto& members = MembersOf(*frame);
    const HWND window = frame->m_hWnd;
    if (auto* popup = static_cast<CWnd*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA))
        ::SendMessageW(popup->m_hWnd, WM_CLOSE, 0, 0);

    if (auto* button = ButtonWith(*frame, members.m_nHot)) {
        members.m_nHit = members.m_nHot;
        button->m_bPushed = TRUE;
        impl__RedrawCaptionButton_CPaneFrameWnd__IEAAXPEAVCMFCCaptionButton___Z(frame, button);
    } else {
        frame->EnterDragMode(nullptr);
        frame->SaveRecentFloatingState();
        if (auto* pane = PaneOf<CPane>(*frame)) pane->m_bWasFloatingBeforeMove = TRUE;
        ::SetWindowPos(window, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    }
    if (IsAlive(window, *frame)) frame->Default();
}

// Symbol: ?OnMouseMove@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* frame, unsigned int flags, CPoint point) {
    auto* self = AsFrame(frame);
    auto& members = MembersOf(*self);
    if (!members.m_bCaptured) {
        self->OnTrackCaptionButtons(ToScreen(self->m_hWnd, point));
        self->Default();
        return;
    }
    const POINT cursor = CursorPosition();
    if (!members.m_bIsMoving && cursor.x == members.m_ptHot.x && cursor.y == members.m_ptHot.y) return;
    members.m_bIsMoving = TRUE;
    if (!DocksImmediately(*self)) {
        impl__MoveDragFrame_CPaneFrameWnd__IEAAXXZ(self);
        return;
    }
    if (members.m_bBlockMove) return;
    auto* smart = DocksByGuides(*self);
    if (smart && openmfc::detail::FollowSmartGuide(*ManagerOf(*self), *smart, CPoint(cursor))) return;
    // The frame follows the mouse, and the docking manager watches where it goes.
    POINT& last = members.m_dragFrameImpl.m_layout.m_ptHot;
    const CRect bounds = WindowBounds(self->m_hWnd);
    ::SetWindowPos(self->m_hWnd, nullptr, bounds.left + cursor.x - last.x, bounds.top + cursor.y - last.y, 0, 0,
                   SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    last = cursor;
    if (smart) openmfc::detail::MoveSmartGuides(*ManagerOf(*self), *smart, CPoint(cursor));
    else impl__MoveMiniFrame_CPaneFrameWnd__IEAAHXZ(self);
}

// Symbol: ?MoveDragFrame@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__MoveDragFrame_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    openmfc::detail::UpdateDockDragPreview(MembersOf(*AsFrame(pThis)).m_dragFrameImpl, true, false);
}

// Symbol: ?MoveMiniFrame@CPaneFrameWnd@@IEAAHXZ
extern "C" int MS_ABI impl__MoveMiniFrame_CPaneFrameWnd__IEAAHXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    auto* owner = Permanent(MembersOf(*frame).m_hParentWnd);
    if (auto* parent = As<CFrameWndEx>(owner)) return parent->OnMoveMiniFrame(frame);
    if (auto* parent = As<CMDIFrameWndEx>(owner)) return parent->OnMoveMiniFrame(frame);
    if (auto* parent = As<CMDIChildWndEx>(owner)) return parent->OnMoveMiniFrame(frame);
    if (owner && owner->IsKindOf(COleCntrFrameWndEx::GetThisClass()))
        return static_cast<COleCntrFrameWndEx*>(owner)->OnMoveMiniFrame(frame);
    if (owner && (owner->IsKindOf(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
                  owner->IsKindOf(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ()))) {
        auto* manager = ManagerOf(*frame);
        return manager && Virtual<17>(impl__OnMoveMiniFrame_CDockingManager__UEAAHPEAVCWnd___Z)(manager, frame);
    }
    return FALSE;
}

// The system moves the frame, for example from its system menu.
// Symbol: ?OnMoving@CPaneFrameWnd@@IEAAXIPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnMoving_CPaneFrameWnd__IEAAXIPEAUtagRECT___Z(
    void* frame, unsigned int side, RECT* bounds) {
    AsFrame(frame)->Default();
    impl__MoveMiniFrame_CPaneFrameWnd__IEAAHXZ(frame);
}

// Symbol: ?OnMovePane@CPaneFrameWnd@@UEAAXPEAVCPane@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnMovePane_CPaneFrameWnd__UEAAXPEAVCPane__VCPoint___Z(
    void* pThis, void* /*pBar*/, CPoint ptOffset) {
    const CRect bounds = WindowBounds(AsFrame(pThis)->m_hWnd);
    ::SetWindowPos(AsFrame(pThis)->m_hWnd, nullptr, bounds.left + ptOffset.x, bounds.top + ptOffset.y, 0, 0,
                   SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

namespace {
// The button counts when the mouse is still over it.
void ReleaseButton(CPaneFrameWnd& frame) {
    auto& members = MembersOf(frame);
    const HWND window = frame.m_hWnd;
    const UINT pressed = members.m_nHit == members.m_nHot ? members.m_nHit : 0;
    frame.StopCaptionButtonsTracking();
    if (pressed == hitClose) {
        frame.CloseMiniFrame();
        return;
    }
    if (pressed == hitPin) {
        members.m_bPinned = !members.m_bPinned;
        RepaintCaption(frame);
    } else if (pressed) {
        frame.OnPressButtons(pressed);
    }
    if (IsAlive(window, frame)) frame.Default();
}
}  // namespace

// Symbol: ?OnLButtonUp@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* pThis, unsigned int flags, CPoint point) {
    auto* frame = AsFrame(pThis);
    auto& members = MembersOf(*frame);
    if (members.m_nHit) {
        ReleaseButton(*frame);
        return;
    }
    const HWND window = frame->m_hWnd;
    members.m_bIsMoving = FALSE;
    if (members.m_bCaptured) {
        auto* smart = DocksByGuides(*frame);
        const auto drop = smart ? openmfc::detail::SmartDockingDrop(*ManagerOf(*frame), *smart, CPoint(CursorPosition()))
                                : openmfc::detail::mfccore::DockingDrop{};
        EndDragging(*frame);
        if (smart) {
            openmfc::detail::DockFrameAt(*smart, drop);
            if (IsAlive(window, *frame)) frame->Default();
            return;
        }
        BOOL docked = FALSE;
        auto* pane = frame->DockPane(docked);
        if (!IsAlive(window, *frame) || pane) return;
        if (const HWND other = std::exchange(members.m_hWndToDestroyOnRelease, nullptr); ::IsWindow(other)) ::DestroyWindow(other);
    }
    if (IsAlive(window, *frame)) frame->Default();
}

// Symbol: ?OnLButtonDblClk@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* pThis, unsigned int, CPoint point) {
    auto* frame = AsFrame(pThis);
    const HWND window = frame->m_hWnd;
    if (!impl__FindButton_CPaneFrameWnd__IEBAPEAVCMFCCaptionButton__VCPoint___Z(frame, ToScreen(window, point))) frame->OnDockToRecentPos();
    if (IsAlive(window, *frame)) frame->Default();
}

// Symbol: ?OnNcLButtonDblClk@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcLButtonDblClk_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* pThis, unsigned int /*nHitTest*/, CPoint /*point*/) { AsFrame(pThis)->Default(); }

// Symbol: ?OnNcMouseMove@CPaneFrameWnd@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnNcMouseMove_CPaneFrameWnd__IEAAXIVCPoint___Z(
    void* pThis, unsigned int, CPoint point) {
    auto* frame = AsFrame(pThis);
    if (!IsDragging(*frame) && !MembersOf(*frame).m_bBlockMove) frame->OnTrackCaptionButtons(point);
    frame->Default();
}

// Symbol: ?OnCancelMode@CPaneFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CPaneFrameWnd__IEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    frame->StopCaptionButtonsTracking();
    if (IsDragging(*frame)) {
        if (!DocksImmediately(*frame)) openmfc::detail::ClearPaneFrameDockPreview(*frame);
        EndDragging(*frame);
    }
    frame->Default();
}

// Escape ends a drag. A frame that has moved already gives the pane back to its last place in the main frame.
// Symbol: ?OnChar@CPaneFrameWnd@@IEAAXIII@Z
extern "C" void MS_ABI impl__OnChar_CPaneFrameWnd__IEAAXIII_Z(
    void* pThis, unsigned int nChar, unsigned int, unsigned int) {
    auto* frame = AsFrame(pThis);
    const HWND window = frame->m_hWnd;
    if (nChar == VK_ESCAPE && IsDragging(*frame)) {
        if (DocksImmediately(*frame) && !DocksByGuides(*frame)) {
            ::ReleaseCapture();
            if (auto* pane = PaneOf<CPane>(*frame)) pane->DockPane(pane, nullptr, dockByDoubleClick);
        } else {
            impl__OnCancelMode_CPaneFrameWnd__IEAAXXZ(frame);
        }
    }
    if (IsAlive(window, *frame)) frame->Default();
}

// Symbol: ?OnDockToRecentPos@CPaneFrameWnd@@UEAAXXZ
extern "C" void MS_ABI impl__OnDockToRecentPos_CPaneFrameWnd__UEAAXXZ(void* pThis) {
    auto* frame = AsFrame(pThis);
    frame->SaveRecentFloatingState();
    if (auto* pane = PaneOf<CPane>(*frame)) pane->DockPane(pane, nullptr, dockByDoubleClick);
}

// Control keeps the frame floating.
// Symbol: ?OnBeforeDock@CPaneFrameWnd@@UEAAHXZ
extern "C" int MS_ABI impl__OnBeforeDock_CPaneFrameWnd__UEAAHXZ(void* pThis) {
    if (::GetKeyState(VK_CONTROL) < 0) return FALSE;
    auto* manager = ManagerOf(*AsFrame(pThis));
    if (!manager) return TRUE;
    CRect preview;
    BOOL drawTab = FALSE;
    CDockablePane* target = nullptr;
    impl__CalcExpectedDockedRect_CDockingManager__QEAAXPEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
        manager, AsFrame(pThis), CPoint(CursorPosition()), &preview, &drawTab, &target);
    return drawTab || !preview.IsRectEmpty();
}

// Symbol: ?DockPaneStandard@CPaneFrameWnd@@MEAAPEAVCDockablePane@@AEAH@Z
extern "C" void* MS_ABI impl__DockPaneStandard_CPaneFrameWnd__MEAAPEAVCDockablePane__AEAH_Z(void* frame, int* docked) {
    if (!AsFrame(frame)->OnBeforeDock()) return nullptr;
    auto* pane = PaneOf<CDockablePane>(*AsFrame(frame));
    if (!pane) return nullptr;
    pane->DockPaneStandard(*docked);
    return nullptr;
}

namespace {
CDockablePane* DockWithOutline(CPaneFrameWnd& frame, BOOL& docked) {
    auto& drag = MembersOf(frame).m_dragFrameImpl;
    const HWND window = frame.m_hWnd;
    RECT outline{};
    const bool dragged = openmfc::detail::DockDragBounds(drag, outline);
    openmfc::detail::ClearPaneFrameDockPreview(frame);
    auto* manager = ManagerOf(frame);
    auto* result = frame.DockPaneStandard(docked);
    if (manager) manager->RecalcLayout(TRUE);
    if (!IsAlive(window, frame)) return result;
    if (!docked && dragged)
        ::SetWindowPos(window, nullptr, outline.left, outline.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    // The frame of a tab that was dragged away is hidden until now.
    if (!docked && IsAlive(window, frame) && !::IsWindowVisible(window))
        if (auto* pane = PaneOf<CDockablePane>(frame)) pane->ShowPane(TRUE, FALSE, TRUE);
    impl__ResetState_CMFCDragFrameImpl__QEAAXXZ(&drag);
    return result;
}
}  // namespace

// In the immediate mode SetPreDockState names the place before.
// Symbol: ?DockPane@CPaneFrameWnd@@UEAAPEAVCDockablePane@@AEAH@Z
extern "C" void* MS_ABI impl__DockPane_CPaneFrameWnd__UEAAPEAVCDockablePane__AEAH_Z(void* frame, int* docked) {
    auto& self = *AsFrame(frame);
    *docked = FALSE;
    if (!DocksImmediately(self)) return DockWithOutline(self, *docked);

    auto* pane = PaneOf<CDockablePane>(self);
    if (!pane) return nullptr;
    auto& members = MembersOf(self);
    auto* target = members.m_pPreDockBar;
    if (members.m_preDockStateCurr == static_cast<AFX_PREDOCK_STATE>(PreDockRegular)) {
        members.m_preDockStateCurr = static_cast<AFX_PREDOCK_STATE>(NoPreDock);
        *docked = pane->DockByMouse(target);
        if (!*docked) {
            // CDockablePane::Dock looks for the place under the mouse only without a target.
            const auto drop = PreDockTarget(ManagerOf(self), CPoint(CursorPosition()), pane->GetEnabledAlignment(), target, PreDockRegular);
            *docked = drop.change != NoDockingChange && DockPaneToDrop(*pane, drop, 1 /* DM_MOUSE */) != nullptr;
        }
    } else if (members.m_preDockStateCurr == static_cast<AFX_PREDOCK_STATE>(PreDockToTab)) {
        if (target) *docked = pane->AttachToTabWnd(target, dockByMouse, TRUE, nullptr) != nullptr;
        else members.m_preDockStateCurr = static_cast<AFX_PREDOCK_STATE>(NoPreDock);
    }
    return pane;
}

// TRUE means that the frame goes on as before.
// Symbol: ?SetPreDockState@CPaneFrameWnd@@UEAAHW4AFX_PREDOCK_STATE@@PEAVCBasePane@@W4AFX_DOCK_METHOD@@@Z
extern "C" int MS_ABI impl__SetPreDockState_CPaneFrameWnd__UEAAHW4AFX_PREDOCK_STATE__PEAVCBasePane__W4AFX_DOCK_METHOD___Z(
    void* pThis, int request, void* bar, int method) {
    auto* frame = AsFrame(pThis);
    auto& members = MembersOf(*frame);
    auto* target = static_cast<CBasePane*>(bar);
    if (request == NoPreDock) return TRUE;
    if (target && target->GetParentMiniFrame(FALSE)) return TRUE;   // this frame cannot share another one
    members.m_preDockStateCurr = static_cast<AFX_PREDOCK_STATE>(request);
    members.m_pPreDockBar = As<CDockablePane>(target);

    const HWND window = frame->m_hWnd;
    const bool dragging = IsDragging(*frame);
    if (dragging) EndDragging(*frame);
    BOOL docked = FALSE;
    auto* pane = frame->DockPane(docked);
    if (!pane) return FALSE;
    if (!docked && IsAlive(window, *frame)) frame->OnPaneRecalcLayout();
    if (dragging) {
        // The user still holds the pane, now at another place.
        POINT hot = CursorPosition();
        ::ScreenToClient(pane->m_hWnd, &hot);
        pane->m_ptClientHotSpot = CPoint(hot);
        pane->EnterDragMode(FALSE);
    }
    return FALSE;
}

// ---- stored layouts -----------------------------------------------------------

// The pane keeps the state, the frame has none of its own.
// Symbol: ?SaveState@CPaneFrameWnd@@UEAAHPEB_WI@Z
extern "C" int MS_ABI impl__SaveState_CPaneFrameWnd__UEAAHPEB_WI_Z(
    void* pThis, const wchar_t* lpszProfileName, unsigned int uiID) {
    auto* pane = PaneOf<CBasePane>(*AsFrame(pThis));
    return pane ? pane->SaveState(lpszProfileName, static_cast<int>(uiID), UINT(-1)) : TRUE;
}

// Symbol: ?LoadState@CPaneFrameWnd@@UEAAHPEB_WI@Z
extern "C" int MS_ABI impl__LoadState_CPaneFrameWnd__UEAAHPEB_WI_Z(
    void* pThis, const wchar_t* profile, unsigned int id) {
    auto* pane = PaneOf<CBasePane>(*AsFrame(pThis));
    return pane ? pane->LoadState(profile, static_cast<int>(id), UINT(-1)) : TRUE;
}

// Symbol: ?Serialize@CPaneFrameWnd@@UEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CPaneFrameWnd__UEAAXAEAVCArchive___Z(
    CPaneFrameWnd* frame, CArchive& archive) {
    if (frame) frame->CPaneFrameWnd::Serialize(archive);
}

void CPaneFrameWnd::Serialize(CArchive& archive) {
    auto& members = MembersOf(*this);
    DWORD style = 0;
    RECT bounds{};
    BOOL visible = FALSE;
    if (archive.IsStoring()) {
        style = GetStyle();
        ::GetWindowRect(m_hWnd, &bounds);
        if (members.m_bRolledUp) bounds.bottom = bounds.top + members.m_nHeightBeforeRollUp;
        visible = (style & WS_VISIBLE) != 0;
        const auto* pane = GetPane();
        const UINT id = pane ? static_cast<UINT>(::GetDlgCtrlID(pane->m_hWnd)) : 0;
        archive << style;
        archive.Write(&bounds, sizeof(bounds));
        archive << visible << id << members.m_dwCaptionButtons << members.m_bPinned;
        return;
    }
    archive >> style;
    archive.EnsureRead(&bounds, sizeof(bounds));
    archive >> visible >> members.m_nRestoredEmbeddedBarID >> members.m_dwCaptionButtons >> members.m_bPinned;
    // The pane decides whether the frame is visible.
    auto* owner = static_cast<CFrameWnd*>(impl__m_pParentWndForSerialize_CPaneFrameWnd__1PEAVCFrameWnd__EA);
    if (!Create(L"", style & ~static_cast<DWORD>(WS_VISIBLE), bounds, owner, nullptr))
        AfxThrowArchiveException(CArchiveException::generic, archive.m_strFileName.GetString());
    KeepObject(*this, true);
}

void openmfc::detail::FinishFloatingFrameRestore(CPaneFrameWnd& frame, bool show) {
    auto& members = MembersOf(frame);
    const DWORD buttons = members.m_dwCaptionButtons;
    members.m_bDelayShow = show;   // the docking manager shows all frames at once
    ShareState(frame);
    if (const auto* pane = frame.GetPane()) ShowPaneTitle(frame, *pane);
    frame.AdjustLayout();
    frame.SetCaptionButtons(buttons);
    // The border depends on the pane.
    ::SetWindowPos(frame.m_hWnd, nullptr, 0, 0, 0, 0,
                   SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED | SWP_HIDEWINDOW);
}

void openmfc::detail::ApplyDelayedMiniFrameVisibility(CPaneFrameWnd& frame, BOOL show) {
    if (!std::exchange(MembersOf(frame).m_bDelayShow, FALSE)) return;
    ShareState(frame);
    ::ShowWindow(frame.m_hWnd, show ? SW_SHOWNOACTIVATE : SW_HIDE);
}

// Symbol: ?SetDockState@CPaneFrameWnd@@UEAAXPEAVCDockingManager@@@Z
extern "C" void MS_ABI impl__SetDockState_CPaneFrameWnd__UEAAXPEAVCDockingManager___Z(
    void* self, void* dockManager) {
    auto* frame = AsFrame(self);
    auto* manager = static_cast<CDockingManager*>(dockManager);
    if (!manager) return;
    const UINT id = MembersOf(*frame).m_nRestoredEmbeddedBarID;
    auto* pane = id ? As<CPane>(Virtual<11>(impl__FindPaneByID_CDockingManager__UEAAPEAVCBasePane__IH_Z)(manager, id, TRUE)) : nullptr;
    const BOOL visible = pane && pane->GetRecentVisibleState();
    if (!pane || !openmfc::detail::RestorePaneInFloatingFrame(*pane, *frame, *manager, visible)) {
        if (!frame->GetPane()) frame->DestroyWindow();
        return;
    }
    frame->OnPaneRecalcLayout();
    openmfc::detail::FinishFloatingFrameRestore(*frame, visible != FALSE);
}

// ---- the options of a floating toolbar ----------------------------------------

namespace {
CMFCToolBar* FloatingToolbar(CPaneFrameWnd& frame) {
    auto* toolbar = PaneOf<CMFCToolBar>(frame);
    return toolbar && toolbar->m_hWnd ? toolbar : nullptr;
}

std::wstring MenuText(UINT resource, const wchar_t* fallback) {
    CString text;
    return text.LoadString(resource) ? std::wstring(text.GetString()) : std::wstring(fallback);
}

std::wstring EscapeMenuText(std::wstring text) {
    for (std::size_t index = 0; (index = text.find(L'&', index)) != std::wstring::npos; index += 2)
        text.insert(index, 1, L'&');
    return text;
}

std::wstring ToolbarMenuButtonText(const CMFCToolBarButton& button) {
    if (!button.m_strText.IsEmpty()) return button.m_strText.GetString();
    auto text = MenuText(button.m_nID, L"");
    if (const auto newline = text.find(L'\n'); newline != std::wstring::npos)
        text.erase(0, newline + 1);
    return text.empty() ? std::to_wstring(button.m_nID) : EscapeMenuText(std::move(text));
}

using PopupMenuHandle = std::unique_ptr<std::remove_pointer_t<HMENU>, decltype(&::DestroyMenu)>;

bool AppendSubmenu(HMENU menu, PopupMenuHandle& submenu, const wchar_t* title) {
    if (!::AppendMenuW(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(submenu.get()), title)) return false;
    submenu.release();
    return true;
}

bool IsToolbarCommand(const CMFCToolBarButton* button, const CMFCToolBar& toolbar) {
    return button && button != toolbar.m_pCustomizeBtn && !(button->m_nStyle & TBSTYLE_SEP) &&
        button->m_nID && button->m_nID != static_cast<UINT>(-1);
}

bool ReadToolbarButton(const CMFCToolBar& toolbar, int index, UINT command, TBBUTTON& item) {
    return ::SendMessageW(toolbar.m_hWnd, TB_GETBUTTON, index, reinterpret_cast<LPARAM>(&item)) &&
        static_cast<UINT>(item.idCommand) == command;
}

void ToggleToolbarButton(CMFCToolBar& toolbar, int index, bool reset) {
    auto* button = toolbar.GetButton(index);
    if (!IsToolbarCommand(button, toolbar)) return;
    TBBUTTON item{};
    const bool hasControlButton = ReadToolbarButton(toolbar, index, button->m_nID, item);
    const bool visible = hasControlButton ? !(item.fsState & TBSTATE_HIDDEN) : button->m_bVisible;
    button->m_bVisible = reset || !visible;
    if (!hasControlButton) return;
    TBBUTTONINFOW info{sizeof(info)};
    info.dwMask = TBIF_BYINDEX | TBIF_STATE;
    info.fsState = button->m_bVisible ? item.fsState & ~TBSTATE_HIDDEN : item.fsState | TBSTATE_HIDDEN;
    ::SendMessageW(toolbar.m_hWnd, TB_SETBUTTONINFOW, index, reinterpret_cast<LPARAM>(&info));
}
}

void CPaneFrameWnd::UpdateToolbarOptionsButton() {
    auto* toolbar = FloatingToolbar(*this);
    if (!toolbar) return;
    const bool enabled = toolbar->m_pCustomizeBtn && toolbar->m_bQuickCustomize;
    auto& buttons = MembersOf(*this).m_dwCaptionButtons;
    buttons = enabled ? buttons | customizeFlag : buttons & ~customizeFlag;
    if (enabled == (ButtonWith(*this, hitOptions) != nullptr)) return;
    if (enabled) {
        AddButton(hitOptions);
        impl__ArrangeCaptionButtons_CPaneFrameWnd__IEAAXXZ(this);
    } else {
        impl__RemoveButton_CPaneFrameWnd__IEAAXI_Z(this, hitOptions);
    }
    RepaintCaption(*this);
}

// Symbol: ?OnPressButtons@CPaneFrameWnd@@MEAAXI@Z
extern "C" void MS_ABI impl__OnPressButtons_CPaneFrameWnd__MEAAXI_Z(void* pThis, UINT hit) {
    if (pThis) static_cast<CPaneFrameWnd*>(pThis)->CPaneFrameWnd::OnPressButtons(hit);
}

void CPaneFrameWnd::OnPressButtons(UINT hit) {
    auto* frame = this;
    if (!m_hWnd || hit != hitOptions || impl__m_bCustomizeMode_CMFCToolBar__1HA) return;
    auto* toolbar = FloatingToolbar(*frame);
    if (!toolbar || !toolbar->m_pCustomizeBtn || !toolbar->m_bQuickCustomize) return;
    const auto options = g_toolBarStates.find(toolbar);
    if (options == g_toolBarStates.end() || options->second.customizeButton.get() != toolbar->m_pCustomizeBtn) return;
    const auto* customize = static_cast<const openmfc::detail::cmfccustomizebutton::CZButton*>(
        options->second.customizeButton.get());
    const UINT customizeCommand = customize->m_nCommandID;
    const std::wstring customizeText = customize->m_str138.GetString();

    const HWND window = frame->m_hWnd;
    const HWND toolbarWindow = toolbar->m_hWnd;
    const HWND owner = ::GetAncestor(window, GA_ROOTOWNER);
    auto* button = ButtonWith(*frame, hit);
    if (!button || button->m_bHidden || !button->m_bEnabled || button->m_bDroppedDown) return;
    const CRect buttonRect = button->GetRect();
    RECT bounds{};
    if (buttonRect.IsRectEmpty() || !::GetWindowRect(window, &bounds)) return;

    PopupMenuHandle menu(::CreatePopupMenu(), &::DestroyMenu);
    PopupMenuHandle addRemove(::CreatePopupMenu(), &::DestroyMenu);
    PopupMenuHandle commands(::CreatePopupMenu(), &::DestroyMenu);
    if (!menu || !addRemove || !commands) return;
    const int buttonCount = toolbar->GetCount();
    std::vector<UINT> commandIDs(buttonCount);
    for (int i = 0; i < buttonCount; ++i) {
        const auto* command = toolbar->GetButton(i);
        if (!IsToolbarCommand(command, *toolbar)) continue;
        commandIDs[i] = command->m_nID;
        TBBUTTON item{};
        const bool visible = ReadToolbarButton(*toolbar, i, command->m_nID, item)
            ? !(item.fsState & TBSTATE_HIDDEN) : command->m_bVisible;
        if (!::AppendMenuW(commands.get(), visible ? MF_CHECKED : MF_UNCHECKED, i + 1,
                            ToolbarMenuButtonText(*command).c_str())) return;
    }
    const UINT resetItem = static_cast<UINT>(buttonCount) + 1;
    const UINT customizeItem = resetItem + 1;
    if (::GetMenuItemCount(commands.get()) > 0) ::AppendMenuW(commands.get(), MF_SEPARATOR, 0, nullptr);
    const UINT resetFlags = impl__IsUserDefined_CMFCToolBar__QEBAHXZ(toolbar) ? MF_GRAYED : MF_STRING;
    if (!::AppendMenuW(commands.get(), resetFlags, resetItem, MenuText(0x3fac /* IDS_AFXBARRES_RESET_TOOLBAR */, L"&Reset Toolbar").c_str())) return;
    std::wstring title(::GetWindowTextLengthW(toolbarWindow) + 1, L'\0');
    title.resize(::GetWindowTextW(toolbarWindow, title.data(), static_cast<int>(title.size())));
    if (const auto first = title.find_first_not_of(L" \t\r\n"); first != std::wstring::npos)
        title = title.substr(first, title.find_last_not_of(L" \t\r\n") - first + 1);
    else
        title = MenuText(0x3ee8 /* IDS_AFXBARRES_UNTITLED_TOOLBAR */, L"<Untitled>");
    if (!AppendSubmenu(addRemove.get(), commands, EscapeMenuText(title).c_str())) return;
    if (customizeCommand && customizeCommand <= 0xffff && !customizeText.empty() &&
        !::AppendMenuW(addRemove.get(), MF_STRING, customizeItem, customizeText.c_str())) return;
    if (!AppendSubmenu(menu.get(), addRemove, MenuText(0x427a /* IDS_AFXBARRES_ADD_REMOVE_BTNS */, L"&Add or Remove Buttons").c_str())) return;

    button->m_bDroppedDown = button->m_bPushed = TRUE;
    if (const auto* tooltip = MembersOf(*frame).m_pToolTip; tooltip && tooltip->m_hWnd) ::SendMessageW(tooltip->m_hWnd, TTM_POP, 0, 0);
    RepaintCaption(*frame);
    const bool rtl = (::GetWindowLongPtrW(window, GWL_EXSTYLE) & WS_EX_LAYOUTRTL) != 0;
    const UINT selection = ::TrackPopupMenu(menu.get(),
        TPM_RETURNCMD | TPM_RIGHTBUTTON | (rtl ? TPM_LAYOUTRTL | TPM_RIGHTALIGN : 0),
        rtl ? bounds.right - buttonRect.left : bounds.left + buttonRect.left,
        bounds.top + buttonRect.bottom, 0, window, nullptr);
    if (CWnd::FromHandlePermanent(window) != frame) return;
    if (auto* released = ButtonWith(*frame, hit)) released->m_bDroppedDown = released->m_bPushed = FALSE;
    RepaintCaption(*frame);
    if (!selection || CWnd::FromHandlePermanent(toolbarWindow) != toolbar || ::GetParent(toolbarWindow) != window) return;
    if (selection == customizeItem) {
        if (::IsWindow(owner)) ::PostMessageW(owner, WM_COMMAND, MAKEWPARAM(customizeCommand, 0), 0);
        return;
    }
    if (selection == resetItem) {
        const auto format = MenuText(0x3eef /* IDS_AFXBARRES_RESET_TOOLBAR_FMT */, L"All your changes will be lost! Do you really want to reset the toolbar '%s'?");
        CString prompt;
        prompt.Format(format.c_str(), title.c_str());
        if (::MessageBoxW(window, prompt.GetString(), title.c_str(), MB_OKCANCEL | MB_ICONWARNING) != IDOK ||
            CWnd::FromHandlePermanent(toolbarWindow) != toolbar || ::GetParent(toolbarWindow) != window)
            return;
        if (!Virtual<228>(impl__RestoreOriginalState_CMFCToolBar__UEAAHXZ)(toolbar)) {
            for (int i = 0; i < toolbar->GetCount(); ++i) ToggleToolbarButton(*toolbar, i, true);
        }
    } else if (selection <= static_cast<UINT>(buttonCount)) {
        const int index = static_cast<int>(selection - 1);
        const auto* command = toolbar->GetButton(index);
        if (!commandIDs[index] || !command || commandIDs[index] != command->m_nID) return;
        ToggleToolbarButton(*toolbar, index, false);
    } else {
        return;
    }
    if (CWnd::FromHandlePermanent(toolbarWindow) == toolbar) toolbar->AdjustLayout();
    if (CWnd::FromHandlePermanent(window) == frame) frame->SizeToContent();
}

// ---- message map --------------------------------------------------------------

namespace openmfc::detail {
#define HANDLER(message, signature, function) OPENMFC_EXPORTED_HANDLER(message, 0, 0, 0, signature, function)
const AFX_MSGMAP_ENTRY paneFrameMessages[] = {
    HANDLER(WM_LBUTTONDOWN, AfxSig_v_u_p, impl__OnLButtonDown_CPaneFrameWnd__IEAAXIVCPoint___Z)
    HANDLER(WM_LBUTTONUP, AfxSig_v_u_p, impl__OnLButtonUp_CPaneFrameWnd__IEAAXIVCPoint___Z)
    HANDLER(WM_LBUTTONDBLCLK, AfxSig_v_u_p, impl__OnLButtonDblClk_CPaneFrameWnd__IEAAXIVCPoint___Z)
    HANDLER(WM_MOUSEMOVE, AfxSig_v_u_p, impl__OnMouseMove_CPaneFrameWnd__IEAAXIVCPoint___Z)
    HANDLER(WM_NCMOUSEMOVE, AfxSig_v_u_p, impl__OnNcMouseMove_CPaneFrameWnd__IEAAXIVCPoint___Z)
    HANDLER(WM_NCLBUTTONDBLCLK, AfxSig_v_u_p, impl__OnNcLButtonDblClk_CPaneFrameWnd__IEAAXIVCPoint___Z)
    HANDLER(WM_NCHITTEST, AfxSig_l_p, impl__OnNcHitTest_CPaneFrameWnd__IEAA_JVCPoint___Z)
    HANDLER(WM_SETCURSOR, AfxSig_b_W_uu, impl__OnSetCursor_CPaneFrameWnd__IEAAHPEAVCWnd__II_Z)
    HANDLER(WM_MOUSEACTIVATE, AfxSig_i_W_uu, impl__OnMouseActivate_CPaneFrameWnd__IEAAHPEAVCWnd__II_Z)
    HANDLER(WM_CONTEXTMENU, AfxSig_v_W_p, impl__OnContextMenu_CPaneFrameWnd__IEAAXPEAVCWnd__VCPoint___Z)
    HANDLER(WM_CANCELMODE, AfxSig_v_v_v, impl__OnCancelMode_CPaneFrameWnd__IEAAXXZ)
    HANDLER(WM_CHAR, AfxSig_v_u_uu, impl__OnChar_CPaneFrameWnd__IEAAXIII_Z)
    HANDLER(WM_SETFOCUS, AfxSig_v_W_v, impl__OnSetFocus_CPaneFrameWnd__IEAAXPEAVCWnd___Z)
    HANDLER(WM_NCACTIVATE, AfxSig_b_b_v, impl__OnNcActivate_CPaneFrameWnd__IEAAHH_Z)
    HANDLER(WM_NCCALCSIZE, AfxSig_v_b_NCCALCSIZEPARAMS, impl__OnNcCalcSize_CPaneFrameWnd__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z)
    HANDLER(WM_NCPAINT, AfxSig_v_v_v, impl__OnNcPaint_CPaneFrameWnd__IEAAXXZ)
    HANDLER(WM_ERASEBKGND, AfxSig_b_D_v, impl__OnEraseBkgnd_CPaneFrameWnd__IEAAHPEAVCDC___Z)
    HANDLER(WM_SIZE, AfxSig_v_u_ii, impl__OnSize_CPaneFrameWnd__IEAAXIHH_Z)
    HANDLER(WM_SIZING, AfxSig_SIZING, impl__OnSizing_CPaneFrameWnd__IEAAXIPEAUtagRECT___Z)
    HANDLER(WM_MOVING, AfxSig_SIZING, impl__OnMoving_CPaneFrameWnd__IEAAXIPEAUtagRECT___Z)
    HANDLER(WM_EXITSIZEMOVE, AfxSig_v_v_v, impl__OnExitSizeMove_CPaneFrameWnd__IEAAXXZ)
    HANDLER(WM_WINDOWPOSCHANGING, AfxSig_v_v_WINDOWPOS, impl__OnWindowPosChanging_CPaneFrameWnd__IEAAXPEAUtagWINDOWPOS___Z)
    HANDLER(WM_GETMINMAXINFO, AfxSig_v_v_s, impl__OnGetMinMaxInfo_CPaneFrameWnd__IEAAXPEAUtagMINMAXINFO___Z)
    HANDLER(WM_TIMER, AfxSig_v_up_v, impl__OnTimer_CPaneFrameWnd__IEAAX_K_Z)
    HANDLER(WM_SETTINGCHANGE, AfxSig_v_u_cs, impl__OnSettingChange_CPaneFrameWnd__IEAAXIPEB_W_Z)
    HANDLER(WM_NCCREATE, AfxSig_i_v_s, impl__OnNcCreate_CPaneFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z)
    HANDLER(WM_CREATE, AfxSig_i_v_s, impl__OnCreate_CPaneFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z)
    HANDLER(WM_CLOSE, AfxSig_v_v_v, impl__OnClose_CPaneFrameWnd__IEAAXXZ)
    HANDLER(WM_DESTROY, AfxSig_v_v_v, impl__OnDestroy_CPaneFrameWnd__IEAAXXZ)
    HANDLER(WM_NCDESTROY, AfxSig_v_v_v, impl__OnNcDestroy_CPaneFrameWnd__IEAAXXZ)
    HANDLER(floatStatusMessage, AfxSig_l_w_l, impl__OnFloatStatus_CPaneFrameWnd__IEAA_J_K_J_Z)
    HANDLER(WM_IDLEUPDATECMDUI, AfxSig_l_w_l, impl__OnIdleUpdateCmdUI_CPaneFrameWnd__IEAA_J_K_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_NOTIFY, WORD(TTN_GETDISPINFOA), 0, 0xffff, AfxSigNotify_EX, impl__OnNeedTipText_CPaneFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z)
    OPENMFC_EXPORTED_HANDLER(WM_NOTIFY, WORD(TTN_GETDISPINFOW), 0, 0xffff, AfxSigNotify_EX, impl__OnNeedTipText_CPaneFrameWnd__IEAAHIPEAUtagNMHDR__PEA_J_Z)
    HANDLER(0xc000, reinterpret_cast<UINT_PTR>(&impl__AFX_WM_CHECKEMPTYMINIFRAME__3IA), impl__OnCheckEmptyState_CPaneFrameWnd__IEAA_J_K_J_Z)
    HANDLER(0xc000, reinterpret_cast<UINT_PTR>(&impl__AFX_WM_UPDATETOOLTIPS__3IA), impl__OnUpdateToolTips_CPaneFrameWnd__IEAA_J_K_J_Z)
    {0, 0, 0, 0, AfxSig_end, nullptr}
};
#undef HANDLER
}  // namespace openmfc::detail

const AFX_MSGMAP* AFXAPI CPaneFrameWnd::GetThisMessageMap() { return &openmfc::detail::pane16msgmap::classCPaneFrameWnd_msgmap; }

const AFX_MSGMAP* CPaneFrameWnd::GetMessageMap() const { return GetThisMessageMap(); }

// ---- handlers of the former message map ---------------------------------------
// detail/Pane16MsgmapSupport.cpp still names these functions. They go away as
// soon as it uses paneFrameMessages.

void CPaneFrameWnd::OnMouseMove(UINT flags, CPoint point) { impl__OnMouseMove_CPaneFrameWnd__IEAAXIVCPoint___Z(this, flags, point); }
void CPaneFrameWnd::OnLButtonUp(UINT flags, CPoint point) { impl__OnLButtonUp_CPaneFrameWnd__IEAAXIVCPoint___Z(this, flags, point); }
void CPaneFrameWnd::OnMoving(UINT side, RECT* bounds) { impl__OnMoving_CPaneFrameWnd__IEAAXIPEAUtagRECT___Z(this, side, bounds); }
void CPaneFrameWnd::OnClose() { impl__OnClose_CPaneFrameWnd__IEAAXXZ(this); }
int CPaneFrameWnd::OnCreate(CREATESTRUCTW* create) { return impl__OnCreate_CPaneFrameWnd__IEAAHPEAUtagCREATESTRUCTW___Z(this, create); }
void CPaneFrameWnd::OnDestroy() { impl__OnDestroy_CPaneFrameWnd__IEAAXXZ(this); }
void CPaneFrameWnd::OnGetMinMaxInfo(MINMAXINFO* limits) { impl__OnGetMinMaxInfo_CPaneFrameWnd__IEAAXPEAUtagMINMAXINFO___Z(this, limits); }
void CPaneFrameWnd::OnSettingChange(UINT flags, const wchar_t* section) { impl__OnSettingChange_CPaneFrameWnd__IEAAXIPEB_W_Z(this, flags, section); }
void CPaneFrameWnd::OnSize(UINT type, int width, int height) { impl__OnSize_CPaneFrameWnd__IEAAXIHH_Z(this, type, width, height); }
void CPaneFrameWnd::OnTimer(UINT_PTR timer) { impl__OnTimer_CPaneFrameWnd__IEAAX_K_Z(this, timer); }
LRESULT CPaneFrameWnd::OnCheckEmptyState(WPARAM wParam, LPARAM lParam) { return impl__OnCheckEmptyState_CPaneFrameWnd__IEAA_J_K_J_Z(this, wParam, lParam); }
LRESULT CPaneFrameWnd::OnUpdateToolTips(WPARAM types, LPARAM lParam) { return impl__OnUpdateToolTips_CPaneFrameWnd__IEAA_J_K_J_Z(this, types, lParam); }
LRESULT CPaneFrameWnd::OnEnterSizeMove(WPARAM, LPARAM) { return Default(); }
LRESULT CPaneFrameWnd::OnExitSizeMove(WPARAM, LPARAM) {
    impl__OnExitSizeMove_CPaneFrameWnd__IEAAXXZ(this);
    return 0;
}
LRESULT CPaneFrameWnd::OnCaptionNcCalcSize(WPARAM validRects, LPARAM params) {
    impl__OnNcCalcSize_CPaneFrameWnd__IEAAXHPEAUtagNCCALCSIZE_PARAMS___Z(this, static_cast<BOOL>(validRects), reinterpret_cast<NCCALCSIZE_PARAMS*>(params));
    return 0;
}
LRESULT CPaneFrameWnd::OnCaptionHitTest(WPARAM, LPARAM position) {
    return impl__OnNcHitTest_CPaneFrameWnd__IEAA_JVCPoint___Z(this, CPoint(GET_X_LPARAM(position), GET_Y_LPARAM(position)));
}
LRESULT CPaneFrameWnd::OnCaptionMouseMove(WPARAM hit, LPARAM position) {
    impl__OnNcMouseMove_CPaneFrameWnd__IEAAXIVCPoint___Z(this, static_cast<UINT>(hit), CPoint(GET_X_LPARAM(position), GET_Y_LPARAM(position)));
    return 0;
}
LRESULT CPaneFrameWnd::OnCaptionButtonDown(WPARAM, LPARAM) { return Default(); }
LRESULT CPaneFrameWnd::OnCaptionMouseLeave(WPARAM, LPARAM) { return Default(); }
LRESULT CPaneFrameWnd::OnCaptureChanged(WPARAM, LPARAM) { return Default(); }
LRESULT CPaneFrameWnd::OnPaneDragKey(WPARAM, LPARAM) { return Default(); }
LRESULT CPaneFrameWnd::OnCaptionDoubleClick(WPARAM, LPARAM) { return Default(); }
LRESULT CPaneFrameWnd::OnCaptionPaint(WPARAM active, LPARAM) {
    if (GetCurrentMessage()->message == WM_NCACTIVATE) return impl__OnNcActivate_CPaneFrameWnd__IEAAHH_Z(this, static_cast<BOOL>(active));
    impl__OnNcPaint_CPaneFrameWnd__IEAAXXZ(this);
    return 0;
}
LRESULT CPaneFrameWnd::OnCancelPaneDrag(WPARAM, LPARAM) {
    impl__OnCancelMode_CPaneFrameWnd__IEAAXXZ(this);
    return 0;
}
