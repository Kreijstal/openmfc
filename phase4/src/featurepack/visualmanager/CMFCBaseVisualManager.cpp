// CMFCBaseVisualManager — OpenMFC implementation.
// Sources: global_cmfcbasevisualmanager.cpp, manual_small_stub_implementations.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RetailVisualVtables.h"
#include "detail/MfccoreSupport.h"

// The base owns nineteen theme handles in retail header order. Its complete
// primary table is shared by the exported constructor and native instances.

#include "openmfc/afx.h"
#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"

#include <windows.h>
#include <uxtheme.h>
#include <oleacc.h>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwctype>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif

extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void MS_ABI impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" void MS_ABI impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(CDC*,const RECT*,unsigned long,unsigned long);
extern "C" CWnd* MS_ABI impl__AfxGetMainWnd__YAPEAVCWnd__XZ();

namespace {
// Retail CMFCBaseVisualManager's 19 HTHEME slots are contiguous after its
// vfptr. Their order below matches the individual accesses in CleanUpThemes
// at RVA 0x18f900 (mfc140u); OpenMFC stores the same byte range in
// CMFCBaseVisualManager's declared theme members.
constexpr std::size_t kThemeHandleOffsets[] = {
    0x08, 0x10, 0x18, 0x28, 0x20, 0x30, 0x38, 0x40, 0x48, 0x50,
    0x58, 0x60, 0x68, 0x70, 0x78, 0x88, 0x80, 0x90, 0x98,
};
constexpr std::size_t kThemeHandleBankSize =
    sizeof(kThemeHandleOffsets) / sizeof(kThemeHandleOffsets[0]) * sizeof(HTHEME);
static_assert(sizeof(HTHEME) == 8, "theme handles are 64-bit in this x64 ABI");
static_assert(sizeof(CObject) == 8, "CMFCBaseVisualManager vfptr prefix is 8 bytes");
static_assert(kThemeHandleOffsets[0] == sizeof(void*) &&
                  kThemeHandleOffsets[sizeof(kThemeHandleOffsets) / sizeof(kThemeHandleOffsets[0]) - 1]
                          + sizeof(HTHEME) == sizeof(void*) + kThemeHandleBankSize,
              "retail HTHEME slots span the expected contiguous byte range");
static_assert(sizeof(CMFCVisualManager) >= 0xa0,
              "OpenMFC visual-manager storage covers the retail theme-handle bank");
}

//=============================================================================
// CMFCBaseVisualManager owns the retail theme bank and primary vftable.
//=============================================================================

//-----------------------------------------------------------------------------
// CMFCBaseVisualManager::CleanUpThemes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCBaseVisualManager::UpdateSystemColors
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCBaseVisualManager::GetStandardWindowsTheme
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCBaseVisualManager::DrawCheckBox
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCBaseVisualManager::DrawComboBorder
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCBaseVisualManager::DrawComboDropButton
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCBaseVisualManager::DrawPushButton
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCBaseVisualManager::DrawRadioButton
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CMFCBaseVisualManager::FillReBarPane
//-----------------------------------------------------------------------------
// Retail RVA 0x18f900 (mfc140u) checks 19 theme-handle fields in the order
// below and closes each non-null HTHEME. OpenMFC's CMFCVisualManager reserves
// this retail byte range in its zeroed padding; the storage bounds are pinned
// above so cleanup can release handles without inventing a vftable address.
// Symbol: ?CleanUpThemes@CMFCBaseVisualManager@@IEAAXXZ
extern "C" void MS_ABI impl__CleanUpThemes_CMFCBaseVisualManager__IEAAXXZ(
    void* pThis)
{
    if (!pThis) return;
    auto* bytes = static_cast<unsigned char*>(pThis);
    for (std::size_t offset : kThemeHandleOffsets) {
        HTHEME theme = nullptr;
        std::memcpy(&theme, bytes + offset, sizeof(theme));
        if (theme != nullptr) {
            ::CloseThemeData(theme);
        }
    }
}
// Retail 0x18f470 opens each theme into its named member.
// Symbol: ?UpdateSystemColors@CMFCBaseVisualManager@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateSystemColors_CMFCBaseVisualManager__IEAAXXZ(void* pThis) {
    // Retail RVA 0x18f470: get the current thread's main window for each theme.
    auto* p=static_cast<CMFCBaseVisualManager*>(pThis);
    auto open=[](const wchar_t* name) {
        CWnd* window=impl__AfxGetMainWnd__YAPEAVCWnd__XZ();
        return ::OpenThemeData(window?window->m_hWnd:nullptr,name);
    };
    p->m_hThemeWindow=open(L"WINDOW");
    p->m_hThemeToolBar=open(L"TOOLBAR");
    p->m_hThemeButton=open(L"BUTTON");
    p->m_hThemeStatusBar=open(L"STATUS");
    p->m_hThemeRebar=open(L"REBAR");
    p->m_hThemeComboBox=open(L"COMBOBOX");
    p->m_hThemeProgress=open(L"PROGRESS");
    p->m_hThemeHeader=open(L"HEADER");
    p->m_hThemeScrollBar=open(L"SCROLLBAR");
    p->m_hThemeExplorerBar=open(L"EXPLORERBAR");
    p->m_hThemeTree=open(L"TREEVIEW");
    p->m_hThemeStartPanel=open(L"STARTPANEL");
    p->m_hThemeTaskBand=open(L"TASKBAND");
    p->m_hThemeTaskBar=open(L"TASKBAR");
    p->m_hThemeSpin=open(L"SPIN");
    p->m_hThemeTab=open(L"TAB");
    p->m_hThemeToolTip=open(L"TOOLTIP");
    p->m_hThemeTrack=open(L"TRACKBAR");
    p->m_hThemeMenu=open(L"MENU");
}
// Retail RVA 0x190180 (mfc140u) queries visual-style/theme properties and can
// return -1 or a mapped WinXpTheme value. This placeholder returns 0
// unconditionally; that is not a transcription of the retail query path.
// Symbol: ?GetStandardWindowsTheme@CMFCBaseVisualManager@@UEAA?AW4WinXpTheme@1@XZ
extern "C" int MS_ABI impl__GetStandardWindowsTheme_CMFCBaseVisualManager__UEAA_AW4WinXpTheme_1_XZ(void* pThis) {
    // Retail RVA 0x190180.
    wchar_t path[256]={},color[256]={};
    if (::GetCurrentThemeName(path,255,color,255,nullptr,0)!=S_OK) return -1;
    wchar_t* name=path;
    for (wchar_t* c=path;*c;++c) if (*c==L'\\' || *c==L'/') name=c+1;
    wchar_t base[256]; wcscpy_s(base,name);
    if (wchar_t* ext=wcsrchr(base,L'.')) *ext=0;
    if (_wcsicmp(base,L"Luna") && _wcsicmp(base,L"Aero")) return 0;
    HTHEME button=static_cast<CMFCBaseVisualManager*>(pThis)->m_hThemeButton;
    COLORREF value=0;
    if (button && (::GetThemeColor(button,1,0,3823,&value)!=S_OK || value==1)) return 0;
    if (!_wcsicmp(color,L"normalcolor")) return 1;
    if (!_wcsicmp(color,L"homestead")) return 2;
    if (!_wcsicmp(color,L"metallic")) {
        for (wchar_t* c=path;*c;++c) *c=towlower(*c);
        return wcsstr(path,L"royale")?0:3;
    }
    return 0;
}
// Symbol: ?DrawCheckBox@CMFCBaseVisualManager@@UEAAHPEAVCDC@@VCRect@@HHHH@Z
extern "C" int MS_ABI impl__DrawCheckBox_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z(
    void* pThis, CDC* pDC, CRect rect, int highlighted, int checked, int enabled, int pressed)
{
    // Retail 0x190010: three groups of four states, clamping the check state.
    HTHEME theme=static_cast<CMFCBaseVisualManager*>(pThis)->m_hThemeButton;
    if (!theme) return FALSE;
    if (checked<0) checked=0; else if (checked>2) checked=2;
    const int state=1+4*checked+(!enabled?3:pressed?2:highlighted?1:0);
    ::DrawThemeBackground(theme,pDC?pDC->m_hDC:nullptr,3,state,reinterpret_cast<const RECT*>(&rect),nullptr);
    return TRUE;
}
// Symbol: ?DrawComboBorder@CMFCBaseVisualManager@@UEAAHPEAVCDC@@VCRect@@HHH@Z
extern "C" int MS_ABI impl__DrawComboBorder_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z(
    void* pThis, CDC* pDC, CRect rect, int /*disabled*/, int dropped, int highlighted)
{
    // Retail 0x18fd90: a regular themed border is handled without drawing.
    if (!static_cast<CMFCBaseVisualManager*>(pThis)->m_hThemeWindow) return FALSE;
    if (dropped || highlighted) {
        rect.InflateRect(-1,-1);
        auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
        if (!*reinterpret_cast<BOOL*>(data)) { impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data); *reinterpret_cast<BOOL*>(data)=TRUE; }
        const COLORREF highlight=*reinterpret_cast<COLORREF*>(data+0x48);
        impl__Draw3dRect_CDC__QEAAXPEBUtagRECT__KK_Z(pDC,reinterpret_cast<const RECT*>(&rect),highlight,highlight);
    }
    return TRUE;
}
// Symbol: ?DrawComboDropButton@CMFCBaseVisualManager@@UEAAHPEAVCDC@@VCRect@@HHH@Z
extern "C" int MS_ABI impl__DrawComboDropButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHH_Z(
    void* pThis, CDC* pDC, CRect rect, int disabled, int dropped, int highlighted)
{
    // Retail 0x18fd20: disabled takes precedence over pressed and hot.
    HTHEME theme=static_cast<CMFCBaseVisualManager*>(pThis)->m_hThemeComboBox;
    if (!theme) return FALSE;
    const int state=disabled?4:dropped?3:highlighted?2:1;
    ::DrawThemeBackground(theme,pDC?pDC->m_hDC:nullptr,1,state,reinterpret_cast<const RECT*>(&rect),nullptr);
    return TRUE;
}
// Retail RVA 0x18fa40 (mfc140u) returns 0 for a null button theme handle at
// +0x20; otherwise it inspects button state and draws, returning 1. This
// placeholder always returns FALSE and does not establish that the handle is
// null.
// Symbol: ?DrawPushButton@CMFCBaseVisualManager@@UEAAHPEAVCDC@@VCRect@@PEAVCMFCButton@@I@Z
extern "C" int MS_ABI impl__DrawPushButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__PEAVCMFCButton__I_Z(
    void* pThis, CDC* /*pDC*/, CRect /*rect*/, CMFCButton* /*pButton*/,
    unsigned int /*uiState*/)
{
    if (!pThis) return FALSE;
    // The theme-dependent retail path is not implemented.
    return FALSE;
}
// Symbol: ?DrawRadioButton@CMFCBaseVisualManager@@UEAAHPEAVCDC@@VCRect@@HHHH@Z
extern "C" int MS_ABI impl__DrawRadioButton_CMFCBaseVisualManager__UEAAHPEAVCDC__VCRect__HHHH_Z(
    void* pThis, CDC* pDC, CRect rect, int highlighted, int checked, int enabled, int pressed)
{
    // Retail 0x1900e0: any nonzero check value selects the checked group.
    HTHEME theme=static_cast<CMFCBaseVisualManager*>(pThis)->m_hThemeButton;
    if (!theme) return FALSE;
    const int state=1+(checked?4:0)+(!enabled?3:pressed?2:highlighted?1:0);
    ::DrawThemeBackground(theme,pDC?pDC->m_hDC:nullptr,2,state,reinterpret_cast<const RECT*>(&rect),nullptr);
    return TRUE;
}
// Retail RVA 0x18fe40 (mfc140u) branches on the rebar theme handle at +0x18:
// the null-handle path fills with a global color, while the themed path derives
// and clips geometry using pane/theme data before drawing. Those inputs and
// layout are not modeled by this placeholder.
// Symbol: ?FillReBarPane@CMFCBaseVisualManager@@UEAAXPEAVCDC@@PEAVCBasePane@@VCRect@@@Z
extern "C" void MS_ABI impl__FillReBarPane_CMFCBaseVisualManager__UEAAXPEAVCDC__PEAVCBasePane__VCRect___Z(
    void* pThis, CDC* /*pDC*/, CBasePane* /*pBar*/, CRect /*rectClient*/)
{
    if (!pThis) return;
    // The themed drawing and global-color fallback are not implemented.
}
// Retail RVA 0x18f390 (mfc140u) installs its base vftable, clears these 19
// handles, and calls UpdateSystemColors. OpenMFC has no matching base vftable;
// this thunk safely initializes the known handle storage but cannot reproduce
// the vftable store or the unavailable theme-opening path.
// Symbol: ??0CMFCBaseVisualManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCBaseVisualManager__QEAA_XZ(void* pThis) {
    return new(pThis) CMFCBaseVisualManager();
}
// Retail RVA 0x18f460 (mfc140u) stores the base vftable at [this] and
// tail-jumps to CleanUpThemes at RVA 0x18f900 (mfc140u). The OpenMFC base
// vftable is unavailable, so this preserves the cleanup behavior without
// fabricating or embedding a retail-image address; only the vfptr reset is
// omitted.
// Symbol: ??1CMFCBaseVisualManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCBaseVisualManager__UEAA_XZ(void* pThis) {
    static_cast<CMFCBaseVisualManager*>(pThis)->CMFCBaseVisualManager::~CMFCBaseVisualManager();
}
// Retail RVA 0x18fb40 (mfc140u) returns handled without drawing when the
// progress theme handle at +0x38 is null. Otherwise it draws the themed track;
// it draws the progress portion only when the total is nonzero and the text
// only when requested. This pre-existing OpenMFC body delegates to
// CMFCVisualManager instead, a known deviation from that retail path.
// Symbol: ?DrawStatusBarProgress@CMFCBaseVisualManager@@UEAAHPEAVCDC@@PEAVCMFCStatusBar@@VCRect@@HHKKKH@Z
extern "C" int MS_ABI impl__DrawStatusBarProgress_CMFCBaseVisualManager__UEAAHPEAVCDC__PEAVCMFCStatusBar__VCRect__HHKKKH_Z(
    void* /*CMFCBaseVisualManager**/ pThis, CDC* pDC, CMFCStatusBar* pBar,
    CRect rectProgress, int nProgressTotal, int nProgressCurr,
    unsigned long clrBar, unsigned long clrProgressBarDest, unsigned long clrProgressText, int bProgressText) {
    (void)pThis;
    // This delegation is an OpenMFC approximation, not the retail base theme path.
    if (CMFCVisualManager* mgr = CMFCVisualManager::GetInstance()) {
        mgr->OnDrawStatusBarProgress(pDC, pBar, rectProgress, nProgressTotal, nProgressCurr,
                                     clrBar, clrProgressBarDest, clrProgressText, (BOOL)bProgressText);
    }
    return 1;  // handled
}

// Retail constructor 0x18f390, destructor 0x18f460.
CMFCBaseVisualManager::CMFCBaseVisualManager() {
    InstallVisualVtable(this, g_retailVft_CMFCBaseVisualManager);
    for (std::size_t offset : kThemeHandleOffsets)
        *reinterpret_cast<HTHEME*>(reinterpret_cast<char*>(this) + offset) = nullptr;
    impl__UpdateSystemColors_CMFCBaseVisualManager__IEAAXXZ(this);
}
CMFCBaseVisualManager::~CMFCBaseVisualManager() {
    InstallVisualVtable(this, g_retailVft_CMFCBaseVisualManager);
    impl__CleanUpThemes_CMFCBaseVisualManager__IEAAXXZ(this);
}
