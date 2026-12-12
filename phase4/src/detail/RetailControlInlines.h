#pragma once
// Header-inline retail virtuals. RVAs refer to mfc140u 14.51.36231.
namespace {
template<class T> T& ControlMember(void* p, size_t offset) { return *reinterpret_cast<T*>(static_cast<char*>(p) + offset); }
template<class R, class... A> R ControlCall(void* p, size_t slot, A... args) {
    return reinterpret_cast<R (*)(void*, A...)>((*static_cast<void***>(p))[slot])(p, args...);
}
static void inline_27d0() {} // retail ret: CObject diagnostics and empty notification hooks
static uintptr_t inline_71e0() { return 0; }
static int inline_3a60() { return 1; }
static int inline_88a0() { return -1; }
static int inline_3780(void* p) { return ::EnableWindow(ControlMember<HWND>(p, 0x40), FALSE); }
static int inline_3790(void* p) { return ::EnableWindow(ControlMember<HWND>(p, 0x40), TRUE); }
static int inline_2b8170() { std::abort(); } // retail _purecall; abstract CVSListBoxBase slots
static int inline_8860(void* p) { return ControlCall<DWORD>(p, 0x338/8) & 0xa000; }
static int inline_8700(void* p) { return !ControlCall<BOOL>(p, 0x2e0/8); }
static int inline_8730(void* p) { return ControlCall<BOOL>(p, 0x3a8/8); }
extern "C" int impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(void*, const void*);
extern "C" void* impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ();
static int inline_12dc0(void* p, void* pane) {
    return pane && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(pane, impl__GetThisClass_CDockablePane__SAPEAUCRuntimeClass__XZ()) &&
        (ControlCall<BOOL>(p, 0x2e0/8) || ControlCall<BOOL>(p, 0x360/8));
}
static int inline_8900(void* p, void* dock) {
    DWORD enabled = ControlCall<DWORD>(p, 0x340/8);
    return (enabled & ControlCall<DWORD>(dock, 0x338/8)) != 0;
}
static DWORD inline_8750(void* p) { return ControlMember<DWORD>(p, 0x100); }
static void* inline_8760(void* p) { return ControlMember<void*>(p, 0x128); }
static BOOL inline_8770(void* p) { return ControlMember<BOOL>(p, 0xec); }
static BOOL inline_8780(void* p) { return ControlMember<BOOL>(p, 0xf0); }
static void inline_8790(void* p, BOOL value) { ControlMember<BOOL>(p, 0xf0) = value; }
static LRESULT inline_87a0(void* p, BOOL big) { return ::SendMessageW(ControlMember<HWND>(p, 0x40), WM_GETICON, big, 0); }
static DWORD inline_87c0(void* p) { return ControlMember<DWORD>(p, 0x104); }
static DWORD inline_87d0(void* p) { return ControlMember<DWORD>(p, 0x108); }
static BOOL inline_87e0(void* p) { return ControlMember<DWORD>(p, 0x108) & 8; }
static BOOL inline_87f0(void* p) { return ControlMember<DWORD>(p, 0x108) & 4; }
static BOOL inline_8800(void* p) { return ControlMember<DWORD>(p, 0x108) & 2; }
static BOOL inline_12e30(void* p) { return ControlMember<BOOL>(p, 0x438); }
static void inline_8810(void* p, DWORD style) { auto& v = ControlMember<DWORD>(p, 0x104); v = (v & ~0xf000) | style; }
static void inline_8830(void* p, DWORD style) { ControlMember<DWORD>(p, 0x104) = style; }
static void inline_8840(void* p, DWORD style) { ControlMember<DWORD>(p, 0x108) = style; }
static void inline_8850(void* p, DWORD style) { ControlMember<DWORD>(p, 0x100) = style; }
static void* inline_88e0(void*, void* result) { *static_cast<unsigned long long*>(result) = 0; return result; }
static BOOL inline_8880(void* p) { return ControlMember<BOOL>(p, 0x214); }
static void inline_8890(void* p, SIZE* size) { *size = ControlMember<SIZE>(p, 0x200); }
static BOOL inline_88b0(void* p) { return ControlMember<BOOL>(p, 0x218) == 0; }
static void inline_88c0(void* p, BOOL value) { ControlMember<BOOL>(p, 0x218) = value; }
static BOOL inline_88d0(void* p) { return ControlMember<BOOL>(p, 0x218); }
static void inline_3fdd0(void*, RECT* top, RECT* bottom) { ::SetRectEmpty(top); ::SetRectEmpty(bottom); }
static BOOL inline_12e40(void* p) { return ControlMember<BOOL>(p, 0x420); }
static void inline_12e50(void* p) { ControlCall<void>(p, 0x608/8, p, 0, 0); }
static BOOL inline_12e80(void* p) { return ControlCall<BOOL>(p, 0x630/8, nullptr, 0, 3); }
extern "C" BOOL impl__m_bHideInAutoHideMode_CDockablePane__2HA;
static BOOL inline_12eb0(void*) { return impl__m_bHideInAutoHideMode_CDockablePane__2HA; }
static UINT inline_12ec0(void* p) { return ControlMember<UINT>(p, 0x474); }
static void* inline_88f0(void* p, BOOL* changed) { *changed = FALSE; return p; }
static void inline_1c4b00(void* p) {
    void* parent = ControlMember<void*>(p, 0x158);
    if (parent) {
        HWND hwnd = ControlMember<HWND>(parent, 0x40);
        ControlCall<void>(parent, 0x388/8);
        if (::IsWindow(hwnd)) ::SetFocus(hwnd);
    }
}
static void* inline_c09e0(void* p) { return static_cast<char*>(p) + 8; }
static void* inline_c0aa0(void* p) { return static_cast<char*>(p) + 0x208; }
static HWND inline_17fc70(void* p) {
    void* list = ControlMember<void*>(p, 0x1d8);
    return list ? ControlMember<HWND>(list, 0x40) : nullptr;
}
}
namespace {
static BOOL inline_23a50(void* p) { return ControlMember<BOOL>(p, 0x10d8); }
static BOOL inline_23a60(void* p) { return !ControlMember<BOOL>(p, 0x10c4); }
static BOOL inline_23a40(void* p) { return ControlMember<BOOL>(p, 0x10d0); }
static BOOL inline_23a70(void* p, void*) { return ControlMember<BOOL>(p, 0x10ec); }
static void inline_1c740(void* p, SIZE* size) {
    BOOL horizontal = ControlCall<BOOL>(p, 91);
    size->cx = horizontal ? 40 : 16;
    size->cy = horizontal ? 16 : 40;
}
extern "C" SIZE impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A;
extern "C" SIZE impl__m_sizeButton_CMFCToolBar__1VCSize__A;
extern "C" SIZE impl__m_sizeCurButton_CMFCToolBar__1VCSize__A;
extern "C" void* OpenMFCControlVisualManager();
static int inline_23980(void* p) {
    if (ControlMember<BOOL>(p, 0x10ec))
        return impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cx > 0 ? impl__m_sizeMenuButton_CMFCToolBar__1VCSize__A.cx : impl__m_sizeButton_CMFCToolBar__1VCSize__A.cx;
    SIZE size;
    if (ControlMember<BOOL>(p, 0x10b8))
        size = ControlMember<SIZE>(p, ControlMember<BOOL>(p, 0x10bc) ? 0x1168 : 0x1158);
    else size = ControlMember<BOOL>(p, 0x10bc) ? impl__m_sizeCurButton_CMFCToolBar__1VCSize__A : impl__m_sizeButton_CMFCToolBar__1VCSize__A;
    if (ControlCall<BOOL>(p, 0x6c8/8)) {
        SIZE border;
        ControlCall<SIZE*>(OpenMFCControlVisualManager(), 0x290/8, &border);
        size.cx += border.cx;
        size.cy += border.cy;
    }
    return size.cx;
}
extern "C" void* impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND);
extern "C" void* impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(void*);
static void* inline_5cbd0(void* p) {
    HWND owner = ControlMember<HWND>(p, 0xa0);
    if (!owner) owner = ::GetParent(ControlMember<HWND>(p, 0x40));
    void* window = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(owner);
    if (!window || (ControlMember<BOOL>(p, 0x10f4) && !ControlCall<BOOL>(window, 86)))
        window = impl__AFXGetParentFrame__YAPEAVCFrameWnd__PEBVCWnd___Z(p);
    return window;
}
}
// CMFCPropertyGridColorProperty::OnKillFocus, retail 0xc09f0.
static BOOL inline_c09f0(void* p, void* focus) {
    void* popup = ControlMember<void*>(p, 0x180);
    HWND focusHwnd = focus ? ControlMember<HWND>(focus, 0x40) : nullptr;
    HWND popupHwnd = popup ? ControlMember<HWND>(popup, 0x40) : nullptr;
    return focusHwnd != popupHwnd;
}
static BOOL inline_c0a20(void* p) { return ControlMember<void*>(p, 0x180) == nullptr; }
static BOOL inline_c0a30(void* p) { return ControlMember<DWORD>(p, 0x160) != ControlMember<DWORD>(p, 0x164); }
static void inline_183f50(void* p, void* dc, void* button, RECT* rect, int state) { RECT copy = *rect; ControlCall<void>(p, 35, dc, button, &copy, state); }
static COLORREF inline_183f90(void* p, BOOL disabled) { return disabled ? ControlCall<COLORREF>(p, 51) : COLORREF(-1); }
static int inline_183fb0(void* p) { return ControlMember<int>(p, 0xf4); }
static RECT* inline_183fc0(void*, RECT* result) { *result = RECT{2, 1, 0, 2}; return result; }
static BOOL inline_183fe0(void* p) { return ControlMember<BOOL>(p, 0xc0); }
static int inline_f3790(void*) { return 2; }
extern "C" BOOL OpenMFCControlButtonIsEditable(const void*);
extern "C" void openmfcDestroyTasksHistoryList(void*);
extern "C" void MS_ABI impl__OnChangeParentWnd_CMFCToolBarMenuButton__UEAAXPEAVCWnd___Z(void*, void*);
extern "C" void* MS_ABI impl__GetThisClass_CMFCTasksPane__SAPEAUCRuntimeClass__XZ();

extern "C" HMENU MS_ABI impl__CreateMenu_CMFCTasksPane__QEBAPEAUHMENU____XZ(const void*);
extern "C" void* MS_ABI impl___2_YAPEAX_K_Z(size_t);
extern "C" void* MS_ABI impl___0CMFCPopupMenu__QEAA_XZ(void*);
static BOOL inline_23760(void* p) { return OpenMFCControlButtonIsEditable(p); }
static RECT* inline_237d0(void* p, RECT* result) { *result = ControlMember<RECT>(p, 0x68); return result; }
static void inline_237e0(void* p, UINT style) { ControlMember<UINT>(p, 0x28) = style; }
static void inline_237f0(void* p, BOOL enable) { if (ControlCall<HWND>(p, 16)) ::EnableWindow(ControlCall<HWND>(p, 16), enable); }
static BOOL inline_23840(void* p) { return ControlCall<HWND>(p, 16) && (::GetWindowLongPtrW(ControlCall<HWND>(p, 16), GWL_STYLE) & WS_VISIBLE); }
static BOOL inline_238a0(void* p, HWND child) { HWND hwnd = ControlCall<HWND>(p, 16); return hwnd && (child == hwnd || ::IsChild(hwnd, child)); }
static BOOL inline_23920(void* p) { HWND hwnd = ControlCall<HWND>(p, 16); return hwnd && (hwnd == ::GetFocus() || ::IsChild(hwnd, ::GetFocus())); }
static BOOL inline_23970(void* p) { return ControlMember<BOOL>(p, 0x5c); }
static void inline_143780(void* p, void* parent) {
    impl__OnChangeParentWnd_CMFCToolBarMenuButton__UEAAXPEAVCWnd___Z(p, parent);
    ControlMember<void*>(p, 0x128) = parent && impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(parent, impl__GetThisClass_CMFCTasksPane__SAPEAUCRuntimeClass__XZ()) ? parent : nullptr;
}
static BOOL inline_2a4c0(void* p) { return ControlMember<void*>(p, 0xc0) != nullptr; }
static BOOL inline_2a4d0(void* p) { return ControlMember<UINT>(p, 0xf4) != 0; }
static HMENU inline_143920(void* p) { void* pane = ControlMember<void*>(p, 0x128); return pane ? impl__CreateMenu_CMFCTasksPane__QEBAPEAUHMENU____XZ(pane) : nullptr; }
static void* inline_34d00(void*) { void* storage = impl___2_YAPEAX_K_Z(0x19c8); return storage ? impl___0CMFCPopupMenu__QEAA_XZ(storage) : nullptr; }
static void* inline_143940(void* p) { void* popup = inline_34d00(p); if (popup) ControlMember<BOOL>(popup, 0x166c) = TRUE; return popup; }
