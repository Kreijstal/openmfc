// CFontHolder — OpenMFC implementation.
// Sources: collections_strings.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CollectionsStringsSupport.h"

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
extern "C" void MS_ABI impl__ReleaseFont_CFontHolder__QEAAXXZ(void*);
extern "C" void MS_ABI impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(void*, void*);

// Symbol: ??0CFontHolder@@QEAA@PEAUIPropertyNotifySink@@@Z
extern "C" void* MS_ABI impl___0CFontHolder__QEAA_PEAUIPropertyNotifySink___Z(void* self, void* notifySink) {
    // Retail 0x1e4600 initializes the same inline fields the getter reads.
    return new(self) CFontHolder(static_cast<IPropertyNotifySink*>(notifySink));
}
// Symbol: ??1CFontHolder@@QEAA@XZ
extern "C" void MS_ABI impl___1CFontHolder__QEAA_XZ(void* self) {
    impl__ReleaseFont_CFontHolder__QEAAXXZ(self);
}
// Symbol: ?InitializeFont@CFontHolder@@QEAAXPEBUtagFONTDESC@@PEAUIDispatch@@@Z
extern "C" void MS_ABI impl__InitializeFont_CFontHolder__QEAAXPEBUtagFONTDESC__PEAUIDispatch___Z(void* self, const void* descriptor, void* dispatch) {
    // Retail 0x1e4680: clone an ambient IFont; otherwise create from FONTDESC.
    impl__ReleaseFont_CFontHolder__QEAAXXZ(self);
    IFont* font = nullptr;
    IFont* ambient = nullptr;
    if (dispatch && SUCCEEDED(static_cast<IDispatch*>(dispatch)->QueryInterface(
            IID_IFont, reinterpret_cast<void**>(&ambient)))) {
        ambient->Clone(&font);
        ambient->Release();
    } else {
        // Retail default FONTDESC at 0x34b878: MS Shell Dlg, 12pt, normal.
        FONTDESC defaults = {};
        defaults.cbSizeofstruct = sizeof(defaults);
        defaults.lpstrName = const_cast<wchar_t*>(L"MS Shell Dlg");
        defaults.cySize.int64 = 120000;
        defaults.sWeight = 400;
        defaults.sCharset = 1;
        if (FAILED(::OleCreateFontIndirect(descriptor ? const_cast<FONTDESC*>(
                static_cast<const FONTDESC*>(descriptor)) : &defaults,
                IID_IFont, reinterpret_cast<void**>(&font)))) font = nullptr;
    }
    if (font) impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(self, font);
}
// Symbol: ?SetFont@CFontHolder@@QEAAXPEAUIFont@@@Z
extern "C" void MS_ABI impl__SetFont_CFontHolder__QEAAXPEAUIFont___Z(void* self, void* font) {
    // Retail 0x1e4b10 takes ownership without AddRef and connects the sink.
    auto* holder = static_cast<CFontHolder*>(self);
    if (holder->m_pFont) impl__ReleaseFont_CFontHolder__QEAAXXZ(self);
    SetHolderFont(holder, static_cast<IFont*>(font));
    if (holder->m_pNotify) FontConnection(holder, true);
}
// Symbol: ?SetFontNotifySink@CFontHolder@@QEAAXPEAUIPropertyNotifySink@@@Z
extern "C" void MS_ABI impl__SetFontNotifySink_CFontHolder__QEAAXPEAUIPropertyNotifySink___Z(void* self, void* notifySink) {
    // Retail 0x1e4620 only replaces the sink; it does not reconnect.
    static_cast<CFontHolder*>(self)->m_pNotify = static_cast<IPropertyNotifySink*>(notifySink);
}
// Symbol: ?GetFontDispatch@CFontHolder@@QEAAPEAUIFontDisp@@XZ
extern "C" void* MS_ABI impl__GetFontDispatch_CFontHolder__QEAAPEAUIFontDisp__XZ(void* self) {
    // mfc140u RVA 0x1e4ad0: QueryInterface supplies an owned dispatch reference.
    static_assert(offsetof(CFontHolder, m_pFont) == 0, "retail font pointer");
    auto* font = static_cast<CFontHolder*>(self)->m_pFont;
    void* dispatch = nullptr;
    const GUID iidFontDisp = {0xbef6e003, 0xa874, 0x101a,
                             {0x8b, 0xba, 0x00, 0xaa, 0x00, 0x30, 0x0c, 0xab}};
    if (font) font->QueryInterface(iidFontDisp, &dispatch);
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
    // Retail 0x1e4640 and 0x26ccc4 disconnect, Release, then clear m_pFont.
    auto* holder = static_cast<CFontHolder*>(self);
    if (holder->m_pFont && holder->m_pNotify) FontConnection(holder, false);
    if (auto* font = HolderFont(self)) {
        font->Release();
        holder->m_pFont = nullptr;
    }
    g_fontHolderStates.erase(self);
}
// Symbol: ?GetDisplayString@CFontHolder@@QEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__GetDisplayString_CFontHolder__QEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(void* self, CString* value) {
    if (!value) return FALSE;
    FontHolderState& state = g_fontHolderStates[self];
    if (state.faceName.IsEmpty()) state.faceName = FontFaceFromHandle(EnsureHolderFont(self));
    *value = state.faceName.IsEmpty() ? CString(L"Font") : state.faceName;
    return TRUE;
}
