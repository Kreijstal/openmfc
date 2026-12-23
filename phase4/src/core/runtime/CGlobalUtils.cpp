// CGlobalUtils: helpers of the docking classes, and conversions of currencies and decimals.

#define OPENMFC_APPCORE_IMPL

#include "detail/CPaneFrameWndSupport.h"
#include "detail/MfccoreSupport.h"
#include "detail/OleFeaturePackSupport.h"
#include "detail/VirtualCall.h"

#include <windows.h>
#include <commctrl.h>
#include <oleauto.h>

#include <new>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPaneDivider__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
// These two have no C++ class here. A CPoint is passed as its eight bytes.
extern "C" void* MS_ABI impl__PaneFromPoint_CPaneContainerManager__UEAAPEAVCDockablePane__VCPoint__HHAEAH1_Z(
    void*, void* point, int sensitivity, int exact, int* tabArea, int* caption);
extern "C" int MS_ABI impl__CheckForMiniFrameAndCaption_CPaneContainerManager__UEAAHVCPoint__PEAPEAVCDockablePane___Z(
    void*, long long point, void** target);
extern "C" void MS_ABI impl__CalcRects_CPaneContainerManager__QEAAXAEAVCRect__00AEAKKVCSize__2_Z(
    void*, RECT* original, RECT* inserted, RECT* divider, unsigned long* dividerStyle, unsigned long alignment,
    unsigned long long minimumOriginal, unsigned long long minimumInserted);
extern "C" int impl__m_nDockSensitivity_CDockingManager__2HA;
extern "C" unsigned char impl__afxGlobalUtils__3VCGlobalUtils__A[];

namespace {
constexpr DWORD kFloatMulti = 0x0040; // CBRS_FLOAT_MULTI

CGlobalUtils& Utils() {
    return *reinterpret_cast<CGlobalUtils*>(impl__afxGlobalUtils__3VCGlobalUtils__A);
}

template<class T>
T* KindOf(CObject* object, CRuntimeClass* type) {
    return object && object->IsKindOf(type) ? static_cast<T*>(object) : nullptr;
}

CPaneFrameWnd* AsPaneFrame(CWnd* window) {
    return KindOf<CPaneFrameWnd>(window, impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ());
}

bool IsMultiPaneFrame(CWnd* window) {
    return KindOf<CWnd>(window, impl__GetThisClass_CMultiPaneFrameWnd__SAPEAUCRuntimeClass__XZ()) != nullptr;
}

CBasePane* AsPane(CWnd* window) {
    return KindOf<CBasePane>(window, impl__GetThisClass_CBasePane__SAPEAUCRuntimeClass__XZ());
}

CDockablePane* AsDockablePane(CWnd* window) {
    return KindOf<CDockablePane>(window, impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ());
}

CPoint PointOf(long long value) {
    return CPoint(static_cast<int>(value), static_cast<int>(value >> 32));
}

struct ParentFrame : CDockingManager {
    static CFrameWnd* Of(const CDockingManager* manager) { return manager->*(&ParentFrame::m_pParentWnd); }
};

struct Variant : VARIANT {
    Variant() { ::VariantInit(this); }
    ~Variant() { ::VariantClear(this); }
    Variant(const Variant&) = delete;
    Variant& operator=(const Variant&) = delete;

    bool ChangeTo(VARTYPE type) { return SUCCEEDED(::VariantChangeType(this, this, 0, type)); }
    bool Parse(const wchar_t* text, VARTYPE type) {
        vt = VT_BSTR;
        bstrVal = ::SysAllocString(text && *text ? text : L"0");
        return ChangeTo(type);
    }
};

// A small copy of an icon, or the icon itself if it cannot be copied.
HICON SmallIcon(HICON icon) {
    HICON result = nullptr;
    if (HIMAGELIST images = ::ImageList_Create(::GetSystemMetrics(SM_CXSMICON), ::GetSystemMetrics(SM_CYSMICON),
                                               ILC_COLOR32 | ILC_MASK, 0, 1)) {
        const int index = ImageList_AddIcon(images, icon);
        if (index >= 0) result = ::ImageList_GetIcon(images, index, ILD_NORMAL);
        ::ImageList_Destroy(images);
    }
    return result ? result : icon;
}

// Whether a window that is dragged may be docked at a pane, at one side of it
// or, as another tab, in its place.
bool CanDockAt(CDockablePane* target, CWnd* window, CBasePane* pane, bool asTab) {
    // Panes that float together or share a place have to dock at the same sides.
    const bool sameSides = target->GetEnabledAlignment() == pane->GetEnabledAlignment();
    const DWORD side = target->GetCurrentAlignment();
    CPaneFrameWnd* const frame = target->GetParentMiniFrame(FALSE);
    if (frame ? frame == window : !(pane->GetEnabledAlignment() & side)) return false;
    if ((frame || asTab) && !sameSides) return false;
    if ((frame || (asTab && pane != window)) && !Utils().CanPaneBeInFloatingMultiPaneFrameWnd(window)) return false;
    return pane != window || target->CanAcceptPane(pane);
}
} // namespace

// Symbol: ?CyFromString@CGlobalUtils@@QEAAHAEATtagCY@@PEB_W@Z
extern "C" int MS_ABI impl__CyFromString_CGlobalUtils__QEAAHAEATtagCY__PEB_W_Z(
    void*, CY* result, const wchar_t* text)
{
    Variant value;
    if (!value.Parse(text, VT_CY)) return FALSE;
    *result = value.cyVal;
    return TRUE;
}
// Symbol: ?DecimalFromString@CGlobalUtils@@QEAAHAEAUtagDEC@@PEB_W@Z
extern "C" int MS_ABI impl__DecimalFromString_CGlobalUtils__QEAAHAEAUtagDEC__PEB_W_Z(
    void*, DECIMAL* result, const wchar_t* text)
{
    Variant value;
    if (!value.Parse(text, VT_DECIMAL)) return FALSE;
    *result = value.decVal;
    return TRUE;
}
// Symbol: ?StringFromCy@CGlobalUtils@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEATtagCY@@@Z
extern "C" int MS_ABI impl__StringFromCy_CGlobalUtils__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEATtagCY___Z(
    void*, CString* text, CY* value)
{
    Variant converted;
    converted.vt = VT_CY;
    converted.cyVal = *value;
    if (!converted.ChangeTo(VT_BSTR)) return FALSE;
    *text = converted.bstrVal;
    return TRUE;
}
// Symbol: ?StringFromDecimal@CGlobalUtils@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@AEAUtagDEC@@@Z
extern "C" int MS_ABI impl__StringFromDecimal_CGlobalUtils__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__AEAUtagDEC___Z(
    void*, CString* text, DECIMAL* value)
{
    Variant converted;
    // The type of a VARIANT lies in the reserved member of its decimal. A program
    // that left it zero gets an empty text.
    if (value->wReserved != VT_EMPTY && value->wReserved != VT_DECIMAL) return FALSE;
    converted.decVal = *value;
    if (!converted.ChangeTo(VT_BSTR)) return FALSE;
    *text = converted.bstrVal ? converted.bstrVal : L"";
    return TRUE;
}
// Symbol: ??0CGlobalUtils@@QEAA@XZ
extern "C" void* MS_ABI impl___0CGlobalUtils__QEAA_XZ(void* pThis) { return new (pThis) CGlobalUtils(); }
// Symbol: ??1CGlobalUtils@@UEAA@XZ
extern "C" void MS_ABI impl___1CGlobalUtils__UEAA_XZ(CGlobalUtils* pThis) { if (pThis) pThis->CGlobalUtils::~CGlobalUtils(); }
// Symbol: ?AdjustRectToWorkArea@CGlobalUtils@@QEAAXAEAVCRect@@PEAV2@@Z
extern "C" void MS_ABI impl__AdjustRectToWorkArea_CGlobalUtils__QEAAXAEAVCRect__PEAV2__Z(CGlobalUtils* pThis, CRect* rect, CRect* delta) { if (pThis && rect) pThis->AdjustRectToWorkArea(*rect, delta); }
// Symbol: ?FlipRect@CGlobalUtils@@QEAAXAEAVCRect@@H@Z
extern "C" void MS_ABI impl__FlipRect_CGlobalUtils__QEAAXAEAVCRect__H_Z(CGlobalUtils* pThis, CRect* rect, int horz) { if (pThis && rect) pThis->FlipRect(*rect, horz); }
// Symbol: ?GetOppositeAlignment@CGlobalUtils@@QEAAKK@Z
extern "C" unsigned long MS_ABI impl__GetOppositeAlignment_CGlobalUtils__QEAAKK_Z(CGlobalUtils* pThis, unsigned long align) { return pThis ? pThis->GetOppositeAlignment(align) : align; }
// Symbol: ?GetSystemBorders@CGlobalUtils@@QEAA?AVCSize@@K@Z
extern "C" CSize* MS_ABI impl__GetSystemBorders_CGlobalUtils__QEAA_AVCSize__K_Z(CGlobalUtils* pThis, CSize* ret, unsigned long style) { new (ret) CSize(pThis ? pThis->GetSystemBorders(style) : CSize()); return ret; }
// Symbol: ?GetSystemBorders@CGlobalUtils@@QEAA?AVCSize@@PEAVCWnd@@@Z
extern "C" CSize* MS_ABI impl__GetSystemBorders_CGlobalUtils__QEAA_AVCSize__PEAVCWnd___Z(CGlobalUtils* pThis, CSize* ret, CWnd* wnd) { new (ret) CSize(pThis ? pThis->GetSystemBorders(wnd) : CSize()); return ret; }
// Symbol: ?GetWndIcon@CGlobalUtils@@QEAAPEAUHICON__@@PEAVCWnd@@@Z
extern "C" HICON MS_ABI impl__GetWndIcon_CGlobalUtils__QEAAPEAUHICON____PEAVCWnd___Z(CGlobalUtils* pThis, CWnd* wnd) { return pThis ? pThis->GetWndIcon(wnd) : nullptr; }
// Symbol: ?CanBeAttached@CGlobalUtils@@QEBAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__CanBeAttached_CGlobalUtils__QEBAHPEAVCWnd___Z(const CGlobalUtils* pThis, CWnd* wnd) { return pThis ? pThis->CanBeAttached(wnd) : FALSE; }
// Symbol: ?CanPaneBeInFloatingMultiPaneFrameWnd@CGlobalUtils@@QEBAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__CanPaneBeInFloatingMultiPaneFrameWnd_CGlobalUtils__QEBAHPEAVCWnd___Z(const CGlobalUtils* pThis, CWnd* wnd) { return pThis ? pThis->CanPaneBeInFloatingMultiPaneFrameWnd(wnd) : FALSE; }
// Symbol: ?GetDockingManager@CGlobalUtils@@QEAAPEAVCDockingManager@@PEAVCWnd@@@Z
extern "C" CDockingManager* MS_ABI impl__GetDockingManager_CGlobalUtils__QEAAPEAVCDockingManager__PEAVCWnd___Z(CGlobalUtils* pThis, CWnd* wnd) { return pThis ? pThis->GetDockingManager(wnd) : nullptr; }
CGlobalUtils::CGlobalUtils() = default;
CGlobalUtils::~CGlobalUtils() {}

// Moves a rectangle so that a part of it stays in the work area of its monitor.
// The optional margins make this area smaller.
void CGlobalUtils::AdjustRectToWorkArea(CRect& rect, CRect* margins) {
    CRect area;
    MONITORINFO monitor{};
    monitor.cbSize = sizeof(monitor);
    if (::GetMonitorInfoW(::MonitorFromPoint(rect.TopLeft(), MONITOR_DEFAULTTONEAREST), &monitor)) area = monitor.rcWork;
    else ::SystemParametersInfoW(SPI_GETWORKAREA, 0, static_cast<RECT*>(area), 0);
    if (margins) area.DeflateRect(*margins);

    if (rect.left > area.right) rect.OffsetRect(area.right - rect.left, 0);
    if (rect.right < area.left) rect.OffsetRect(area.left - rect.right, 0);
    if (rect.top > area.bottom) rect.OffsetRect(0, area.bottom - rect.top);
    if (rect.bottom < area.top) rect.OffsetRect(0, area.top - rect.bottom);
}

// Exchanges the sides of a rectangle as a turn by this angle does.
void CGlobalUtils::FlipRect(CRect& rect, int degrees) {
    const CRect old = rect;
    switch (degrees) {
    case 90: rect.SetRect(old.bottom, old.left, old.top, old.right); break;
    case 180: rect.SetRect(old.left, old.bottom, old.right, old.top); break;
    case 270:
    case -90: rect.SetRect(old.top, old.right, old.bottom, old.left); break;
    }
}

DWORD CGlobalUtils::GetOppositeAlignment(DWORD alignment) {
    switch (alignment & CBRS_ALIGN_ANY) {
    case CBRS_ALIGN_LEFT: return CBRS_ALIGN_RIGHT;
    case CBRS_ALIGN_RIGHT: return CBRS_ALIGN_LEFT;
    case CBRS_ALIGN_TOP: return CBRS_ALIGN_BOTTOM;
    case CBRS_ALIGN_BOTTOM: return CBRS_ALIGN_TOP;
    default: return 0;
    }
}

CSize CGlobalUtils::GetSystemBorders(DWORD style) {
    if (!(style & (WS_CAPTION | WS_THICKFRAME))) return CSize(0, 0);
    // Windows counts the padding of a frame that can be sized separately.
    const int padding = style & WS_THICKFRAME ? ::GetSystemMetrics(SM_CXPADDEDBORDER) : 0;
    if (!(style & WS_CAPTION) || !(style & WS_THICKFRAME))
        return CSize(::GetSystemMetrics(SM_CXFIXEDFRAME) + padding, ::GetSystemMetrics(SM_CYFIXEDFRAME) + padding);
    return CSize(::GetSystemMetrics(SM_CXSIZEFRAME) + padding, ::GetSystemMetrics(SM_CYSIZEFRAME) + padding);
}

CSize CGlobalUtils::GetSystemBorders(CWnd* window) {
    return GetSystemBorders(window ? static_cast<DWORD>(::GetWindowLongPtrW(window->GetSafeHwnd(), GWL_STYLE)) : 0);
}

HICON CGlobalUtils::GetWndIcon(CWnd* window) {
    const HWND handle = window ? window->GetSafeHwnd() : nullptr;
    if (!handle) return nullptr;
    if (const LRESULT icon = ::SendMessageW(handle, WM_GETICON, ICON_SMALL, 0)) return reinterpret_cast<HICON>(icon);
    if (const LRESULT icon = ::SendMessageW(handle, WM_GETICON, ICON_BIG, 0)) return SmallIcon(reinterpret_cast<HICON>(icon));
    if (const ULONG_PTR icon = ::GetClassLongPtrW(handle, GCLP_HICONSM)) return reinterpret_cast<HICON>(icon);
    if (const ULONG_PTR icon = ::GetClassLongPtrW(handle, GCLP_HICON)) return SmallIcon(reinterpret_cast<HICON>(icon));
    return nullptr;
}

BOOL CGlobalUtils::CanBeAttached(CWnd* window) const {
    if (!window) impl__AfxThrowInvalidArgException__YAXXZ();
    if (CPaneFrameWnd* frame = AsPaneFrame(window)) return frame->CanBeAttached();
    if (CDockablePane* pane = AsDockablePane(window)) return pane->CanBeAttached();
    return FALSE;
}

BOOL CGlobalUtils::CanPaneBeInFloatingMultiPaneFrameWnd(CWnd* window) const {
    if (CPaneFrameWnd* frame = AsPaneFrame(window)) window = frame->GetPane();
    CBasePane* pane = AsPane(window);
    if (!pane) return FALSE;
    // A tab floats like the window that holds it.
    if (pane->IsTabbed() && IsMultiPaneFrame(pane->GetParentMiniFrame(FALSE))) return TRUE;
    return (pane->GetPaneStyle() & kFloatMulti) != 0;
}

CDockingManager* openmfc::detail::mfccore::DockingManagerForFrame(CWnd* frame) {
    using namespace openmfc::detail::olecore;
    if (!frame) return nullptr;
    if (frame->IsKindOf(RUNTIME_CLASS(CFrameWndEx)))
        return static_cast<CFrameWndEx*>(frame)->GetDockingManager();
    if (frame->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)))
        return DockingManagerForMdiFrame(static_cast<CMDIFrameWndEx*>(frame));
    if (frame->IsKindOf(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
        frame->IsKindOf(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ()))
        return &static_cast<FeaturePackInPlaceFrame*>(frame)->m_dockManager;
    if (frame->IsKindOf(RUNTIME_CLASS(CMDIChildWndEx)))
        return DockingManagerForMdiChild(static_cast<CMDIChildWndEx*>(frame));
    if (frame->IsKindOf(COleCntrFrameWndEx::GetThisClass()))
        return &static_cast<COleCntrFrameWndEx*>(frame)->m_dockManager;
    return nullptr;
}

// Symbol: ?AfxIsExtendedFrameClass@@YAHPEAVCWnd@@@Z
extern "C" BOOL MS_ABI impl__AfxIsExtendedFrameClass__YAHPEAVCWnd___Z(CWnd* window) {
    using namespace openmfc::detail::olecore;
    if (!window) impl__AfxThrowInvalidArgException__YAXXZ();
    return (window->IsKindOf(RUNTIME_CLASS(CFrameWndEx)) ||
        window->IsKindOf(RUNTIME_CLASS(CMDIFrameWndEx)) ||
        window->IsKindOf(RUNTIME_CLASS(CMDIChildWndEx)) ||
        window->IsKindOf(impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ()) ||
        window->IsKindOf(impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ()));
}

CDockingManager* CGlobalUtils::GetDockingManager(CWnd* window) {
    while (window) {
        if (auto* manager = openmfc::detail::mfccore::DockingManagerForFrame(window))
            return manager;
        if (!window->IsKindOf(RUNTIME_CLASS(CPaneFrameWnd)) &&
            !window->IsKindOf(impl__GetThisClass_CPaneFrameWnd__SAPEAUCRuntimeClass__XZ()))
            return nullptr;
        const auto* state = openmfc::detail::cpaneframewnd::FindStatePtr(window);
        if (state && state->dockManager) return state->dockManager;
        window = CWnd::FromHandle(::GetParent(window->m_hWnd));
    }
    return nullptr;
}
// Symbol: ?SetNewParent@CGlobalUtils@@QEAAXAEAVCObList@@PEAVCWnd@@H@Z
extern "C" void MS_ABI impl__SetNewParent_CGlobalUtils__QEAAXAEAVCObList__PEAVCWnd__H_Z(
    void*, CObList* windows, CWnd* parent, int onlyVisible)
{
    if (!parent) return;
    for (auto position = windows->GetHeadPosition(); position != nullptr;) {
        auto* window = static_cast<CWnd*>(windows->GetNext(position));
        if (!window) continue;
        const bool visible = (::GetWindowLongPtrW(window->GetSafeHwnd(), GWL_STYLE) & WS_VISIBLE) != 0;
        if (onlyVisible && !visible) continue;

        ::ShowWindow(window->GetSafeHwnd(), SW_HIDE);
        window->SetParent(parent);
        if (window->IsKindOf(impl__GetThisClass_CPaneDivider__SAPEAUCRuntimeClass__XZ())) {
            if (visible) ::ShowWindow(window->GetSafeHwnd(), SW_SHOW);
            continue;
        }
        // Panes wait outside of the new parent until they are laid out.
        CRect rect;
        ::GetWindowRect(window->GetSafeHwnd(), rect);
        static_cast<CBasePane*>(window)->SetWindowPos(nullptr, -rect.Width(), -rect.Height(), 100, 100,
                                                      SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE, nullptr);
        ::ShowWindow(window->GetSafeHwnd(), SW_SHOW);
    }
}

// Symbol: ?ForceAdjustLayout@CGlobalUtils@@QEAAXPEAVCDockingManager@@HH@Z
extern "C" void MS_ABI impl__ForceAdjustLayout_CGlobalUtils__QEAAXPEAVCDockingManager__HH_Z(
    void*, CDockingManager* manager, int force, int evenInvisible)
{
    if (!manager || !force) return;
    CFrameWnd* frame = ParentFrame::Of(manager);
    const HWND handle = frame ? frame->GetSafeHwnd() : nullptr;
    if (!handle || (!::IsWindowVisible(handle) && !evenInvisible)) return;

    // The frame lays itself out when its size changes, even by one pixel.
    CRect rect;
    ::GetWindowRect(handle, rect);
    constexpr UINT flags = SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE;
    ::SendMessageW(handle, WM_SETREDRAW, FALSE, 0);
    ::SetWindowPos(handle, nullptr, -1, -1, rect.Width() + 1, rect.Height() + 1, flags);
    ::SetWindowPos(handle, nullptr, -1, -1, rect.Width(), rect.Height(), flags);
    ::SendMessageW(handle, WM_SETREDRAW, TRUE, 0);
    ::RedrawWindow(handle, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE | RDW_ALLCHILDREN);
}

// Symbol: ?CheckAlignment@CGlobalUtils@@QEBAHVCPoint@@PEAVCBasePane@@HPEBVCDockingManager@@HAEAKKPEBUtagRECT@@@Z
extern "C" int MS_ABI impl__CheckAlignment_CGlobalUtils__QEBAHVCPoint__PEAVCBasePane__HPEBVCDockingManager__HAEAKKPEBUtagRECT___Z(
    const void*, long long position, CBasePane* pane, int sensitivity,
    const CDockingManager*, int outside, unsigned long* alignment,
    unsigned long enabled, const RECT* bounds)
{
    if (!pane && !bounds) return FALSE;
    CRect rect;
    if (pane) ::GetWindowRect(pane->GetSafeHwnd(), rect);
    else rect = *bounds;

    CRect outer = rect;
    outer.InflateRect(sensitivity, sensitivity);
    const CPoint point = PointOf(position);
    if (!outer.PtInRect(point)) return FALSE;

    int caption = 0;
    CRect topTabs, bottomTabs;
    if (CDockablePane* dockable = AsDockablePane(pane)) {
        caption = dockable->GetCaptionHeight();
        dockable->GetTabArea(topTabs, bottomTabs);
    }
    CRect inner = rect;
    if (!outside) {
        // The caption and the tabs below belong to their edges.
        inner.DeflateRect(sensitivity, sensitivity);
        inner.top += caption;
        inner.bottom -= bottomTabs.Height();
    }

    const struct {
        DWORD side;
        bool hit;
    } sides[] = {
        {CBRS_ALIGN_TOP, point.y < inner.top},
        {CBRS_ALIGN_LEFT, point.x < inner.left},
        {CBRS_ALIGN_BOTTOM, point.y >= inner.bottom},
        {CBRS_ALIGN_RIGHT, point.x >= inner.right},
    };
    for (const auto& candidate : sides) {
        if (!candidate.hit || !(enabled & candidate.side)) continue;
        *alignment = candidate.side;
        return TRUE;
    }
    return FALSE;
}

// Symbol: ?GetPaneAndAlignFromPoint@CGlobalUtils@@QEAAHAEAVCPaneContainerManager@@VCPoint@@PEAPEAVCDockablePane@@AEAKAEAH4@Z
extern "C" int MS_ABI impl__GetPaneAndAlignFromPoint_CGlobalUtils__QEAAHAEAVCPaneContainerManager__VCPoint__PEAPEAVCDockablePane__AEAKAEAH4_Z(
    void* self, void* manager, long long point, void** target,
    unsigned long* alignment, int* tabArea, int* caption)
{
    if (!target) impl__AfxThrowInvalidArgException__YAXXZ();
    *target = nullptr;
    *caption = FALSE;
    if (openmfc::detail::Virtual<29>(impl__CheckForMiniFrameAndCaption_CPaneContainerManager__UEAAHVCPoint__PEAPEAVCDockablePane___Z)(
            manager, point, target)) {
        *caption = TRUE;
        return TRUE;
    }

    const int sensitivity = impl__m_nDockSensitivity_CDockingManager__2HA;
    const auto find = [&](BOOL exact) {
        return static_cast<CDockablePane*>(openmfc::detail::Virtual<28>(
            impl__PaneFromPoint_CPaneContainerManager__UEAAPEAVCDockablePane__VCPoint__HHAEAH1_Z)(
                manager, reinterpret_cast<void*>(point), sensitivity, exact, tabArea, caption));
    };
    CDockablePane* const pane = find(TRUE);
    if (!pane) {
        // Near a pane only the kind of the place is of interest.
        find(FALSE);
        return TRUE;
    }
    if (*caption || *tabArea ||
        impl__CheckAlignment_CGlobalUtils__QEBAHVCPoint__PEAVCBasePane__HPEBVCDockingManager__HAEAKKPEBUtagRECT___Z(
            self, point, pane, sensitivity, nullptr, FALSE, alignment, CBRS_ALIGN_ANY, nullptr))
        *target = pane;
    return TRUE;
}

// Symbol: ?CalcExpectedDockedRect@CGlobalUtils@@QEAAXAEAVCPaneContainerManager@@PEAVCWnd@@VCPoint@@AEAVCRect@@AEAHPEAPEAVCDockablePane@@@Z
extern "C" void MS_ABI impl__CalcExpectedDockedRect_CGlobalUtils__QEAAXAEAVCPaneContainerManager__PEAVCWnd__VCPoint__AEAVCRect__AEAHPEAPEAVCDockablePane___Z(
    void* self, void* manager, CWnd* window, long long point,
    RECT* result, int* drawTab, void** targetPane)
{
    ::SetRectEmpty(result);
    *drawTab = FALSE;
    if (!targetPane) impl__AfxThrowInvalidArgException__YAXXZ();

    unsigned long alignment = CBRS_ALIGN_LEFT;
    BOOL tabArea = FALSE, caption = FALSE;
    impl__GetPaneAndAlignFromPoint_CGlobalUtils__QEAAHAEAVCPaneContainerManager__VCPoint__PEAPEAVCDockablePane__AEAKAEAH4_Z(
        self, manager, point, targetPane, &alignment, &tabArea, &caption);
    auto* target = static_cast<CDockablePane*>(*targetPane);
    if (!target || target == window) return;

    CPaneFrameWnd* const frame = AsPaneFrame(window);
    CBasePane* const pane = AsPane(frame ? frame->GetFirstVisiblePane() : window);
    const bool asTab = tabArea || caption;
    if (!pane || !CanDockAt(target, window, pane, asTab)) return;
    *drawTab = asTab;
    if (!(pane->GetEnabledAlignment() & alignment)) return;

    CRect original, inserted, divider;
    ::GetWindowRect(target->GetSafeHwnd(), original);
    ::GetWindowRect(window->GetSafeHwnd(), inserted);
    unsigned long dividerStyle = 0;
    impl__CalcRects_CPaneContainerManager__QEAAXAEAVCRect__00AEAKKVCSize__2_Z(
        manager, original, inserted, divider, &dividerStyle, alignment, 0, 0);
    *result = *static_cast<const RECT*>(inserted);
}
