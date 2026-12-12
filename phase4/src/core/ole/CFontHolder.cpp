// CFontHolder — OpenMFC implementation.
// Sources: collections_strings.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CollectionsStringsSupport.h"
#include <olectl.h>

extern "C" void MS_ABI impl__ReleaseFont_CFontHolder__QEAAXXZ(void*);
extern "C" void MS_ABI impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(void*, void*);

// Retail 0x1e4600/0x1e4640 accesses an IFont at +0, cookie +8, notify +0x10.
// The public compatibility declaration calls the first member IFontDisp*;
// the COM interface actually retained here is IFont (queried by GetFontDispatch).
namespace {
IFont* HolderFont(void* self) {
    return reinterpret_cast<IFont*>(static_cast<CFontHolder*>(self)->m_pFont);
}
void SetHolderFont(CFontHolder* holder, IFont* font) {
    holder->m_pFont = reinterpret_cast<IFontDisp*>(font);
}
// Retail AfxConnectionAdvise/Unadvise (0x1df290/0x1df360), bRefCount=FALSE:
// cancel the connection's sink reference; restore it before Unadvise.
void FontConnection(CFontHolder* holder, bool advise) {
    auto* sink = holder->m_pNotify;
    if (!advise) sink->AddRef();
    bool success = false;
    IConnectionPointContainer* container = nullptr;
    auto* font = HolderFont(holder);
    if (SUCCEEDED(font->QueryInterface(IID_IConnectionPointContainer,
                                      reinterpret_cast<void**>(&container)))) {
        IConnectionPoint* point = nullptr;
        if (SUCCEEDED(container->FindConnectionPoint(IID_IPropertyNotifySink, &point))) {
            success = SUCCEEDED(advise ? point->Advise(sink, &holder->m_dwConnectCookie)
                                       : point->Unadvise(holder->m_dwConnectCookie));
            point->Release();
            if (advise && success) sink->Release();
        }
        container->Release();
    }
    if (!advise && !success) sink->Release();
}
}
static_assert(sizeof(CFontHolder) == 0x18, "retail CFontHolder");
static_assert(offsetof(CFontHolder, m_dwConnectCookie) == 8, "retail font cookie");
static_assert(offsetof(CFontHolder, m_pNotify) == 0x10, "retail font notify");

// Symbol: ??0CFontHolder@@QEAA@PEAUIPropertyNotifySink@@@Z
extern "C" void* MS_ABI impl___0CFontHolder__QEAA_PEAUIPropertyNotifySink___Z(void* self, void* notifySink) {
    new(self) CFontHolder(static_cast<IPropertyNotifySink*>(notifySink));
    FontHolderState& state = g_fontHolderStates[self];
    state.font = nullptr;
    state.notifySink = notifySink;
    state.hFont = nullptr;
    state.faceName.Empty();
    return self;
}
// Symbol: ??1CFontHolder@@QEAA@XZ
extern "C" void MS_ABI impl___1CFontHolder__QEAA_XZ(void* self) {
    // Retail 0x1e4630.
    impl__ReleaseFont_CFontHolder__QEAAXXZ(self);
    g_fontHolderStates.erase(self);
}
// Symbol: ?InitializeFont@CFontHolder@@QEAAXPEBUtagFONTDESC@@PEAUIDispatch@@@Z
extern "C" void MS_ABI impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(void* self, const void* desc, void* dispatch) {
    // Retail 0x1e4680: clone an ambient font, otherwise create the default.
    impl__ReleaseFont_CFontHolder__QEAAXXZ(self);
    IFont* font = nullptr;
    IFont* ambient;
    if (dispatch && SUCCEEDED(static_cast<IDispatch*>(dispatch)->QueryInterface(IID_IFont, reinterpret_cast<void**>(&ambient)))) {
        ambient->Clone(&font);
        ambient->Release();
    } else {
        static const FONTDESC defaults = {sizeof(FONTDESC), const_cast<LPOLESTR>(L"MS Shell Dlg"), {120000, 0}, FW_NORMAL, DEFAULT_CHARSET, FALSE, FALSE, FALSE};
        if (FAILED(::OleCreateFontIndirect(const_cast<FONTDESC*>(desc ? static_cast<const FONTDESC*>(desc) : &defaults), IID_IFont, reinterpret_cast<void**>(&font)))) font = nullptr;
    }
    if (font) impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(self, font);
}
// Symbol: ?SetFont@CFontHolder@@QEAAXPEAUIFont@@@Z
extern "C" void MS_ABI impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(void* self, void* font) {
    // Retail 0x1e4b10 transfers ownership and advises without retaining the sink.
    auto* holder = static_cast<CFontHolder*>(self);
    if (holder->m_pFont) impl__ReleaseFont_CFontHolder__QEAAXXZ(self);
    SetHolderFont(holder, static_cast<IFont*>(font));
    if (holder->m_pNotify) FontConnection(holder, true);
    FontHolderState& state = g_fontHolderStates[self];
    state.font = font;
    state.hFont = nullptr;
    state.faceName.Empty();
}
// Symbol: ?SetFontNotifySink@CFontHolder@@QEAAXPEAUIPropertyNotifySink@@@Z
extern "C" void MS_ABI impl__SetFontNotifySink_CFontHolder__QEAAXPEAUIPropertyNotifySink___Z(void* self, void* notifySink) {
    // Retail 0x1e4620 is a direct store.
    static_cast<CFontHolder*>(self)->m_pNotify = static_cast<IPropertyNotifySink*>(notifySink);
    g_fontHolderStates[self].notifySink = notifySink;
}
// Symbol: ?GetFontDispatch@CFontHolder@@QEAAPEAUIFontDisp@@XZ
extern "C" void* MS_ABI impl__GetFontDispatch_CFontHolder__QEAAPEAUIFontDisp__XZ(void* self) {
    // Retail 0x1e4ad0 returns a separately referenced dispatch interface.
    IFontDisp* dispatch = nullptr;
    if (IFont* font = HolderFont(self)) font->QueryInterface(IID_IFontDisp, reinterpret_cast<void**>(&dispatch));
    return dispatch;
}
// Symbol: ?GetFontHandle@CFontHolder@@QEAAPEAUHFONT__@@XZ
extern "C" HFONT MS_ABI impl__GetFontHandle_CFontHolder__QEAAPEAUHFONT____XZ(void* self) {
    return EnsureHolderFont(self);
}
// Symbol: ?GetFontHandle@CFontHolder@@QEAAPEAUHFONT__@@JJ@Z
extern "C" HFONT MS_ABI impl__GetFontHandle_CFontHolder__QEAAPEAUHFONT____JJ_Z(void* self, long, long) {
    return EnsureHolderFont(self);
}
// Symbol: ?QueryTextMetrics@CFontHolder@@QEAAXPEAUtagTEXTMETRICW@@@Z
extern "C" void MS_ABI impl__QueryTextMetrics_CFontHolder__QEAAXPEAUtagTEXTMETRICW___Z(void* self, TEXTMETRICW* metrics) {
    if (!metrics) return;
    ZeroMemory(metrics, sizeof(*metrics));
    HDC dc = ::GetDC(nullptr);
    if (!dc) return;
    HGDIOBJ oldFont = ::SelectObject(dc, EnsureHolderFont(self));
    ::GetTextMetricsW(dc, metrics);
    if (oldFont) ::SelectObject(dc, oldFont);
    ::ReleaseDC(nullptr, dc);
}
// Symbol: ?Select@CFontHolder@@QEAAPEAVCFont@@PEAVCDC@@JJ@Z
extern "C" CFont* MS_ABI impl__Select_CFontHolder__QEAAPEAVCFont__PEAVCDC__JJ_Z(void* self, CDC* dc, long, long) {
    if (!dc || !dc->GetSafeHdc()) return nullptr;
    ::SelectObject(dc->GetSafeHdc(), EnsureHolderFont(self));
    return nullptr;
}
// Symbol: ?ReleaseFont@CFontHolder@@QEAAXXZ
extern "C" void MS_ABI impl__ReleaseFont_CFontHolder__QEAAXXZ(void* self) {
    // Retail 0x1e4640: unadvise, release, and clear the native member.
    auto* holder = static_cast<CFontHolder*>(self);
    if (IFont* font = HolderFont(self)) {
        if (holder->m_pNotify) FontConnection(holder, false);
        font->Release();
        holder->m_pFont = nullptr;
    }
    FontHolderState& state = g_fontHolderStates[self];
    state.font = nullptr;
    state.hFont = nullptr;
    state.faceName.Empty();
}
// Symbol: ?GetDisplayString@CFontHolder@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__GetDisplayString_CFontHolder__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* self, CString* value) {
    if (!value) return FALSE;
    FontHolderState& state = g_fontHolderStates[self];
    if (state.faceName.IsEmpty()) state.faceName = FontFaceFromHandle(EnsureHolderFont(self));
    *value = state.faceName.IsEmpty() ? CString(L"Font") : state.faceName;
    return TRUE;
}
