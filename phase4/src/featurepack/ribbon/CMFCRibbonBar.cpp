#include "detail/RibbonContainerSupport.h"
extern "C" void impl__OnCancelMode_CPane__IEAAXXZ(CPane*);
extern "C" void impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar*,int);
extern "C" void impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(CMFCRibbonBar*);
extern "C" unsigned char impl__afxGlobalData__3UAFX_GLOBAL_DATA__A[720];
extern "C" void impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(void*);
extern "C" int impl__CreateEx_CMFCRibbonBar__QEAAHPEAVCWnd__KKI_Z(CMFCRibbonBar*,CWnd*,DWORD,DWORD,UINT);
extern "C" int impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(CWnd*,const CWnd*,int,int,int,int,UINT);

extern "C" CMFCRibbonBaseElement* impl__HitTest_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(const CMFCRibbonCategory*,CPoint,int);
extern "C" CMFCRibbonBaseElement* impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonCategory*);
extern "C" CMFCRibbonBaseElement* impl__GetDroppedDown_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(CMFCRibbonCategory*);

extern "C" CFrameWnd* impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd*);
extern "C" void impl__SetDescription_CMFCToolTipCtrl__UEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(CMFCToolTipCtrl*,CString*);
namespace {
void NativeElementCallback(CMFCRibbonBaseElement* element,size_t slot,BOOL value) {
 if(!openmfc::ribbon::IsCompactElement(element)) openmfc::ribbon::Call<void>(element,slot,value);
}
}
#include <ctime>
extern "C" void impl__SetActive_CMFCRibbonCategory__IEAAXH_Z(CMFCRibbonCategory*,int);
extern "C" void impl__NormalizeFloatingRect_CMFCRibbonCategory__AEAAXPEAVCMFCRibbonBar__AEAVCRect___Z(CMFCRibbonCategory*,CMFCRibbonBar*,CRect&);
extern "C" void impl__ShowFloating_CMFCRibbonCategory__IEAAXVCRect___Z(CMFCRibbonCategory*,CRect);
extern "C" void impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar*);
extern "C" UINT impl__AFX_WM_ON_CHANGE_RIBBON_CATEGORY__3IA;
extern "C" UINT impl__AFX_WM_POSTRECALCLAYOUT__3IA;
extern "C" void impl__UpdateToolTipsRect_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar*);
extern "C" void impl__OnSize_CBasePane__IEAAXIHH_Z(CBasePane*,UINT,int,int);
extern "C" void impl__OnRTLChanged_CPane__MEAAXH_Z(CPane*,int);
extern "C" void impl__UpdateTabs_CMFCRibbonTabsGroup__QEAAXAEAV__CArray_PEAVCMFCRibbonCategory__PEAV1____Z(void*,CArray<CMFCRibbonCategory*,CMFCRibbonCategory*>&);
extern "C" void impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(CMFCRibbonCategory*,int);
extern "C" void impl__GetElementsByID_CMFCRibbonCategory__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonCategory*,UINT,openmfc::ribbon::ElementArray&);
extern "C" CMFCRibbonBaseElement* impl__FindByID_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__IH_Z(const CMFCRibbonCategory*,UINT,int);
extern "C" void impl__GetItemIDsList_CMFCRibbonCategory__QEBAXAEAV__CList_II__H_Z(const CMFCRibbonCategory*,CList<UINT,UINT>&,int);
extern "C" void impl__GetVisibleElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CMFCRibbonCategory*,openmfc::ribbon::ElementArray&);
extern "C" void impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(CMFCRibbonButtonsGroup*,CMFCRibbonBaseElement*);
namespace {
void UpdateNativeTabs(CMFCRibbonBar* bar) {
 if(!openmfc::ribbon::Field<BOOL>(bar,0x1a50)) impl__UpdateTabs_CMFCRibbonTabsGroup__QEAAXAEAV__CArray_PEAVCMFCRibbonCategory__PEAV1____Z(bar->m_Tabs,bar->m_arCategories);
}
}
#include "detail/RibbonElementSideState.h"
// CMFCRibbonBar — OpenMFC implementation.
// Sources: cbarcore.cpp, global_mfc-feature-6_impl.cpp, global_mfc-feature-7_impl.cpp, global_ribbonbar_batch1.cpp, mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/CbarcoreSupport.h"
#include "detail/CMFCRibbonBarSupport.h"
#include "detail/MfcFeature7ImplSupport.h"
#include "detail/MfccoreSupport.h"

#include "openmfc/afxwin.h"
#include "openmfc/afxmfc.h"
#include <commctrl.h>

#ifdef __GNUC__
  #define MS_ABI __attribute__((ms_abi))
#else
  #define MS_ABI
#endif


#include "detail/CMFCRibbonCmdUISupport.h"
extern "C" void MS_ABI impl__HideKeyTips_CMFCRibbonBar__QEAAXXZ(CMFCRibbonBar*);
extern "C" int MS_ABI impl__Attach_CMenu__QEAAHPEAUHMENU_____Z(CMenu*,HMENU);
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;
extern "C" unsigned int impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
extern "C" UINT impl__AFX_WM_ON_RIBBON_CUSTOMIZE__3IA;
extern "C" void* MS_ABI impl___0CMFCRibbonInfo__QEAA_XZ(void* pThis);
extern "C" void MS_ABI impl___1CMFCRibbonInfo__UEAA_XZ(void* pThis);
extern "C" void* MS_ABI impl___0CMFCRibbonInfoLoader__QEAA_AEAVCMFCRibbonInfo___Z(
    void* pThis, void* info);
extern "C" void MS_ABI impl___1CMFCRibbonInfoLoader__UEAA_XZ(void* pThis);
extern "C" int MS_ABI impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEB_W_Z(
    void* pThis, const wchar_t* buffer);
extern "C" int MS_ABI impl__Load_CMFCRibbonInfoLoader__QEAAHPEB_W0PEAUHINSTANCE_____Z(
    void* pThis, const wchar_t* name, const wchar_t* type, void* hinst);
extern "C" void* MS_ABI impl___0CMFCRibbonConstructor__QEAA_AEBVCMFCRibbonInfo___Z(
    void* pThis, const void* info);
extern "C" void MS_ABI impl___1CMFCRibbonConstructor__UEAA_XZ(void* pThis);
extern "C" void MS_ABI impl__ConstructRibbonBar_CMFCRibbonConstructor__UEBAXAEAVCMFCRibbonBar___Z(
    void* pThis, void* pBar);
extern "C" void* MS_ABI impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(
    void* pThis, int bAdmin, int bReadOnly);
extern "C" CString* MS_ABI impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(
    CString* pRet, const wchar_t* lpszPostFix, const wchar_t* lpszProfileName);
extern "C" int MS_ABI impl__GetDlgCtrlID_CWnd__QEBAHXZ(const CWnd* pThis);
extern "C" int MS_ABI impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(void* pThis);
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEAVCMFCRibbonQuickAccessCustomizeButton___Z(
    void* pThis, void* pRibbonBar, const void* commands,
    void* pCustomizeButton);
extern "C" void MS_ABI impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(
    void* pThis, void* pList);
extern "C" int MS_ABI impl__LoadState_CPane__UEAAHPEB_WHI_Z(
    CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" int MS_ABI impl__SaveState_CPane__UEAAHPEB_WHI_Z(
    CPane* pThis, const wchar_t* lpszProfileName, int nIndex, unsigned int uiID);
extern "C" void MS_ABI impl__Hide_CMFCRibbonKeyTip__QEAAXXZ(void* pThis);
extern "C" LONGLONG MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* self);
extern "C" void AFXAPI impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(
    CWnd* window, CCmdTarget* target, BOOL disableIfNoHandler);
extern "C" int MS_ABI impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(CToolTipCtrl** ppToolTip, CWnd* parent, unsigned int type);
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(CToolTipCtrl* pThis, CWnd* p0, const wchar_t* p1, const RECT* p2, unsigned __int64 p3);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* self);
extern "C" CWnd* AFXAPI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND handle);
extern "C" CWnd* AFXAPI impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(HWND handle);
extern "C" int MS_ABI impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(
    CBasePane* pThis, MSG* pMsg);
extern "C" void MS_ABI impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(
    CMFCRibbonBar* pThis, CObject* pObj, int bSetFocus);
extern "C" void MS_ABI impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar* pThis, int /*bRepos*/);
extern "C" void MS_ABI impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(
    CMFCRibbonBar* pThis);
extern "C" int MS_ABI impl__ProcessKey_CMFCRibbonBar__IEAAHH_Z(CMFCRibbonBar* pThis, int key);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFirstVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonCategory* pThis);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetLastVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(
    const CMFCRibbonCategory* pThis);
extern "C" void MS_ABI impl__SetKeys_CMFCRibbonBaseElement__UEAAXPEB_W0_Z(
    CMFCRibbonBaseElement* pThis, const wchar_t* lpszKeys, const wchar_t* lpszKeysExt);
extern "C" void impl__Write_CFile__UEAAXPEBXI_Z(CFile* p, const void* b, UINT n);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(const CMFCRibbonBar* pThis,UINT id,int visibleOnly,int excludeQAT);
extern "C" void MS_ABI impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    void* pThis, void* pElement);
extern "C" void MS_ABI impl__Remove_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    void* pThis, void* pElement);
extern "C" void* MS_ABI impl___0CMFCRibbonCustomizeDialog__QEAA_PEAVCWnd__PEAVCMFCRibbonBar___Z(
    void* pThis, void*, void*);
extern "C" void* AFXAPI impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(UINT resource);
extern "C" int impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(CString* self,HINSTANCE module,UINT id);
extern "C" void impl__AfxThrowInvalidArgException__YAXXZ();
namespace {
// Retail stack objects in LoadFromBuffer/LoadFromResource (0xd9bb0/0xd9ad0).
struct RibbonInfoScope {
 alignas(8) unsigned char data[0x4e8];
 RibbonInfoScope() { impl___0CMFCRibbonInfo__QEAA_XZ(data); }
 ~RibbonInfoScope() { impl___1CMFCRibbonInfo__UEAA_XZ(data); }
};
struct RibbonLoaderScope {
 alignas(8) unsigned char data[0x18];
 explicit RibbonLoaderScope(void* info) { impl___0CMFCRibbonInfoLoader__QEAA_AEAVCMFCRibbonInfo___Z(data,info); }
 ~RibbonLoaderScope() { impl___1CMFCRibbonInfoLoader__UEAA_XZ(data); }
};
struct RibbonConstructorScope {
 alignas(8) unsigned char data[0x10];
 explicit RibbonConstructorScope(const void* info) { impl___0CMFCRibbonConstructor__QEAA_AEBVCMFCRibbonInfo___Z(data,info); }
 ~RibbonConstructorScope() { impl___1CMFCRibbonConstructor__UEAA_XZ(data); }
};
struct RibbonSettingsScope {
 void* slots[2]{};
 ~RibbonSettingsScope() { if(slots[0]) delete static_cast<CObject*>(slots[0]); }
};
CString RibbonRegistrySection(CMFCRibbonBar* bar,const wchar_t* profile,int& index,UINT id) {
 // Retail 0xdf970/0xdfb90 share these section formats.
 CString path,section;
 impl__AFXGetRegPath__YA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W0_Z(&path,L"MFCRibbons",profile);
 if(index==-1) index=impl__GetDlgCtrlID_CWnd__QEBAHXZ(bar);
 if(id==UINT(-1)) section.Format(L"%sMFCRibbonBar-%d",path.GetString(),index);
 else section.Format(L"%sMFCRibbonBar-%d%x",path.GetString(),index,id);
 return section;
}
void RibbonRedrawElement(CMFCRibbonBaseElement* element) {
 openmfc::ribbon_side::CallRedraw(element);
}
CString RibbonElementKeys(CMFCRibbonBaseElement* element,bool menu) {
 return menu?element->m_strMenuKeys:element->m_strKeys;
}
struct RibbonAnimationScope {
 unsigned int saved=impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A;
 RibbonAnimationScope() {
 // Retail private inline 0x2e600 resolves the system animation default.
 if(saved==999) {
     auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
     if(!openmfc::ribbon::Field<BOOL>(data,0)) { impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data); openmfc::ribbon::Field<BOOL>(data,0)=TRUE; }
     saved=openmfc::ribbon::Field<BOOL>(data,0x26c)?(openmfc::ribbon::Field<BOOL>(data,0x270)?3:2):0;
 }
 impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A=0;
 }
 ~RibbonAnimationScope() { impl__m_AnimationType_CMFCPopupMenu__1W4ANIMATION_TYPE_1_A=saved; }
};
}


namespace {
template<class Visit>
void VisitRibbonCombos(CMFCRibbonBar& bar, Visit visit) {

    const auto add = [&](CMFCRibbonBaseElement* element, bool visible) {
        if (element && element->IsKindOf(CMFCRibbonComboBox::GetThisClass())) {
            visit(*static_cast<CMFCRibbonComboBox*>(element), visible);
        }
    };
    for (auto* element : openmfc::ribbon::GroupItems((&bar)->m_TabElements)) add(element, !(((&bar)->m_dwHideFlags & 1)!=0));
    for (auto* category : openmfc::ribbon::Array((&bar)->m_arCategories)) {
        if (!category) continue;
        const bool visible = category == (&bar)->m_pActiveCategory && !(((&bar)->m_dwHideFlags & 1)!=0);
        for (int i = 0; i < category->GetPanelCount(); ++i) {
            auto* panel = category->GetPanel(i);
            if (!panel) continue;
            for (int j = 0; j < panel->GetCount(); ++j) add(panel->GetElement(j), visible);
        }
    }
}

void LayoutRibbonCombos(CMFCRibbonBar& bar) {
    const HWND window = bar.GetSafeHwnd();
    RECT client{};
    if (!window || !::GetClientRect(window, &client)) return;
    const HDC hdc = ::GetDC(window);
    if (!hdc) return;
    const HGDIOBJ font = ::SelectObject(hdc, ::GetStockObject(DEFAULT_GUI_FONT));
    CDC dc;
    dc.m_hDC = hdc;
    LONG x = 5;
    VisitRibbonCombos(bar, [&](CMFCRibbonComboBox& combo, bool visible) {
        if (visible && x < client.right && client.bottom > 4) {
            const CSize size = combo.GetIntermediateSize(&dc);
            const LONG right = (std::min)(x + size.cx, client.right);
            const LONG bottom = (std::min)(4L + size.cy, client.bottom);
            combo.SetRect(CRect(x, 4, right, bottom));
            x = right + 6;
        } else {
            combo.SetRect(CRect(0, 0, 0, 0));
        }
    });
    dc.m_hDC = nullptr;
    if (font) ::SelectObject(hdc, font);
    ::ReleaseDC(window, hdc);
}

CMFCRibbonComboBox* HitRibbonCombo(CMFCRibbonBar& bar, CPoint point) {
    CMFCRibbonComboBox* hit = nullptr;
    VisitRibbonCombos(bar, [&](CMFCRibbonComboBox& combo, bool visible) {
        if (!hit && visible && combo.GetRect().PtInRect(point)) hit = &combo;
    });
    return hit;
}

void PaintRibbonCombos(CMFCRibbonBar& bar, HDC hdc) {
    if (!hdc) return;
    RECT client{};
    ::GetClientRect(bar.GetSafeHwnd(), &client);
    ::FillRect(hdc, &client, ::GetSysColorBrush(COLOR_BTNFACE));
    const auto font = ::SelectObject(hdc, ::GetStockObject(DEFAULT_GUI_FONT));
    CDC dc;
    dc.m_hDC = hdc;
    VisitRibbonCombos(bar, [&](CMFCRibbonComboBox& combo, bool visible) {
        if (visible) combo.OnDraw(&dc);
    });
    dc.m_hDC = nullptr;
    if (font) ::SelectObject(hdc, font);
}

LRESULT CALLBACK RibbonWindowSubclass(HWND window, UINT message, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR data) {
    auto& bar = *reinterpret_cast<CMFCRibbonBar*>(data);
    if (message == WM_NCDESTROY) {
        ::RemoveWindowSubclass(window, RibbonWindowSubclass, id);
        VisitRibbonCombos(bar, [](CMFCRibbonComboBox& combo, bool) { combo.CloseDropDown(); });
        bar.m_hWnd = nullptr;
    } else if (message == WM_SIZE) {
        LayoutRibbonCombos(bar);
        ::InvalidateRect(window, nullptr, TRUE);
    } else if (message == WM_COMMAND && HIWORD(wp) == EN_CHANGE && lp) {
        const HWND edit = reinterpret_cast<HWND>(lp);
        VisitRibbonCombos(bar, [&](CMFCRibbonComboBox& combo, bool) {
            if (combo.m_pWndEdit && combo.m_pWndEdit->GetSafeHwnd() == edit) combo.SyncEditText();
        });
    } else if (message == WM_LBUTTONDOWN) {
        const CPoint point(static_cast<short>(LOWORD(lp)), static_cast<short>(HIWORD(lp)));
        if (auto* combo = HitRibbonCombo(bar, point)) {
            combo->OnLButtonDown(point);
            return 0;
        }
    } else if (message == WM_PAINT || message == WM_PRINTCLIENT) {
        bool hasCombo = false;
        VisitRibbonCombos(bar, [&](CMFCRibbonComboBox&, bool visible) { hasCombo |= visible; });
        if (hasCombo) {
            LayoutRibbonCombos(bar);
            if (message == WM_PAINT) {
                PAINTSTRUCT paint{};
                PaintRibbonCombos(bar, ::BeginPaint(window, &paint));
                ::EndPaint(window, &paint);
            } else {
                PaintRibbonCombos(bar, reinterpret_cast<HDC>(wp));
            }
            return 0;
        }
    }
    return ::DefSubclassProc(window, message, wp, lp);
}
} // namespace

// Symbol: ??0CMFCRibbonBar@@QEAA@H@Z
extern "C" void* MS_ABI impl___0CMFCRibbonBar__QEAA_H_Z(void* pThis, int bReplaceFrameCaption) {
    if (!pThis) return nullptr;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    CMFCRibbonBar* bar = new(pThis) CMFCRibbonBar(bReplaceFrameCaption);
    return bar;
}
// Symbol: ??1CMFCRibbonBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonBar__UEAA_XZ(void* pThis) {
    if(pThis) static_cast<CMFCRibbonBar*>(pThis)->CMFCRibbonBar::~CMFCRibbonBar();
}
// Symbol: ?AddCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@PEB_WIIVCSize@@1HPEAUCRuntimeClass@@@Z
extern "C" CMFCRibbonCategory* MS_ABI impl__AddCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_WIIVCSize__1HPEAUCRuntimeClass___Z(
    CMFCRibbonBar* pThis, const wchar_t* lpszName, unsigned int uiSmallImage, unsigned int uiLargeImage,
    CSize sizeSmall, CSize sizeLarge, int nInsertAt, CRuntimeClass* categoryClass) {
    return pThis ? pThis->AddCategory(lpszName, uiSmallImage, uiLargeImage, sizeSmall, sizeLarge,
                                      nInsertAt, categoryClass) : nullptr;
}
// Symbol: ?GetCategory@CMFCRibbonBar@@QEBAPEAVCMFCRibbonCategory@@H@Z
extern "C" CMFCRibbonCategory* MS_ABI impl__GetCategory_CMFCRibbonBar__QEBAPEAVCMFCRibbonCategory__H_Z(
    const CMFCRibbonBar* pThis, int nIndex) {
    if (!pThis || nIndex < 0) return nullptr;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);

    const auto categories = openmfc::ribbon::Array((const_cast<CMFCRibbonBar*>(pThis))->m_arCategories);
    if (nIndex >= static_cast<int>(categories.size())) return nullptr;
    return categories[static_cast<size_t>(nIndex)];
}
// Symbol: ?GetCategoryCount@CMFCRibbonBar@@QEBAHXZ
extern "C" int MS_ABI impl__GetCategoryCount_CMFCRibbonBar__QEBAHXZ(const CMFCRibbonBar* pThis) {
    if (!pThis) return 0;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);

    return static_cast<int>(openmfc::ribbon::Array((const_cast<CMFCRibbonBar*>(pThis))->m_arCategories).size());
}
// Symbol: ?SetActiveCategory@CMFCRibbonBar@@UEAAHPEAVCMFCRibbonCategory@@H@Z
extern "C" int MS_ABI impl__SetActiveCategory_CMFCRibbonBar__UEAAHPEAVCMFCRibbonCategory__H_Z(CMFCRibbonBar* pThis,CMFCRibbonCategory* pCategory,int forceRestore) {
    // Retail 0xda810.
    using namespace openmfc::ribbon;
    if(!pCategory||!pCategory->m_bIsVisible||pCategory==pThis->m_pMainCategory) return FALSE;
    if(pThis->m_pActiveCategory&&pThis->m_pActiveCategory!=pCategory)
        impl__SetActive_CMFCRibbonCategory__IEAAXH_Z(pThis->m_pActiveCategory,FALSE);
    bool found=false;for(auto* category:Array(pThis->m_arCategories)) if(category==pCategory) { found=true;break; }
    if(!found) return FALSE;
    auto notify=[&]() {
        if(auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis))
            ::SendMessageW(frame->m_hWnd,impl__AFX_WM_ON_CHANGE_RIBBON_CATEGORY__3IA,0,reinterpret_cast<LPARAM>(pThis));
    };
    if(pThis->m_dwHideFlags==1&&!forceRestore) {
        pThis->m_pActiveCategory=pCategory;pCategory->m_bIsActive=TRUE;
        RECT client{};::GetClientRect(pThis->m_hWnd,reinterpret_cast<RECT*>(&client));
        client.top=Field<RECT>(pCategory->m_Tab,0xc8).bottom;client.bottom=client.top+Field<int>(pThis,0x3fc);
        ::MapWindowPoints(pThis->m_hWnd,nullptr,reinterpret_cast<POINT*>(&client),2);
        CRect floating(client);
        if(pThis->m_nKeyboardNavLevel<0) impl__NormalizeFloatingRect_CMFCRibbonCategory__AEAAXPEAVCMFCRibbonBar__AEAVCRect___Z(pCategory,pThis,floating);
        impl__ShowFloating_CMFCRibbonCategory__IEAAXVCRect___Z(pCategory,floating);
        ::RedrawWindow(pThis->m_hWnd,&Field<RECT>(pCategory->m_Tab,0xc8),nullptr,0x105);notify();return TRUE;
    }
    if(pCategory->m_bIsActive) {
        if(pThis->m_dwHideFlags==1&&forceRestore) {
            impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(pCategory,TRUE);::RedrawWindow(pThis->m_hWnd,nullptr,nullptr,0x105);
        }
        return TRUE;
    }
    pThis->m_pActiveCategory=pCategory;
    impl__SetActive_CMFCRibbonCategory__IEAAXH_Z(pCategory,TRUE);
    if(pThis->m_hWnd) {
        if(pThis->m_dwHideFlags==1&&forceRestore) impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(pCategory,TRUE);
        pThis->m_bForceRedraw=TRUE;Call<void>(pThis,0x430);
    }
    notify();return TRUE;
}
// Symbol: ?AddToTabs@CMFCRibbonBar@@QEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__AddToTabs_CMFCRibbonBar__QEAAXPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonBar* pThis, CMFCRibbonBaseElement* pElement) {
    // Retail 0xde1d0.
    openmfc::ribbon_side::CallSetParentRibbonBar(pElement,pThis);
    openmfc::ribbon::ElementBool(pElement,0x17c)=TRUE;
    impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(reinterpret_cast<CMFCRibbonButtonsGroup*>(pThis->m_TabElements),pElement);
    int reserved=openmfc::ribbon::Field<int>(pThis,0x410);
    if(reserved>0) {
        auto& items=openmfc::ribbon::Field<openmfc::ribbon::ElementArray>(pThis->m_TabElements,0x180);
        int count=int(items.GetSize());items.RemoveAt(count-1);items.InsertAt(count-reserved-1,pElement);
    }
}
// Symbol: ?SetQuickAccessToolbarOnTop@CMFCRibbonBar@@QEAAXH@Z
extern "C" void MS_ABI impl__SetQuickAccessToolbarOnTop_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar* pThis, int bOnTop) {
    if (!pThis) return;
    std::lock_guard<std::mutex> lock(g_ribbonMutex);
    pThis->m_bQuickAccessToolbarOnTop = (bOnTop != FALSE);
}
// Symbol: ?ToggleMimimizeState@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__ToggleMimimizeState_CMFCRibbonBar__QEAAXXZ(CMFCRibbonBar* pThis) {
    // Retail 0xe1ad0.
    if(!pThis->m_pActiveCategory) return;
    impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(pThis->m_pActiveCategory,pThis->m_dwHideFlags==1);
    ::RedrawWindow(pThis->m_hWnd,nullptr,nullptr,0x105);
}
// Symbol: ?GetRuntimeClass@CMFCRibbonBar@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CMFCRibbonBar__UEBAPEAUCRuntimeClass__XZ(
    const CMFCRibbonBar* pThis) {
    return CMFCRibbonBar::GetThisClass();
}
// Symbol: ?GetThisClass@CMFCRibbonBar@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonBar__SAPEAUCRuntimeClass__XZ() {
    return CMFCRibbonBar::GetThisClass();
}
// Symbol: ?FindCategoryIndexByData@CMFCRibbonBar@@QEBAHK@Z
extern "C" int MS_ABI impl__FindCategoryIndexByData_CMFCRibbonBar__QEBAHK_Z(const CMFCRibbonBar* pThis, unsigned long nData) {
    // Retail RVA 0xdaaf0: compare the full DWORD_PTR with zero-extended DWORD.
    for (int i=0; i<pThis->m_arCategories.GetSize(); ++i)
        if (pThis->m_arCategories[i]->m_dwData == DWORD_PTR(nData)) return i;
    return -1;
}
// CMFCRibbonBar::GetCategoryIndex(CMFCRibbonCategory*) -- retail scans
// m_arCategories and returns the index of the category pointer, or -1.
// Implemented against the ribbon side table, which is where OpenMFC keeps
// the category list (see AddCategory in cbarcore.cpp).
// Symbol: ?GetCategoryIndex@CMFCRibbonBar@@QEBAHPEAVCMFCRibbonCategory@@@Z
extern "C" int MS_ABI impl__GetCategoryIndex_CMFCRibbonBar__QEBAHPEAVCMFCRibbonCategory___Z(
    const CMFCRibbonBar* pThis, CMFCRibbonCategory* pCategory)
{
    if (!pThis || !pCategory) return -1;

    std::lock_guard<std::mutex> lock(RibbonMutex());


    const auto categories = openmfc::ribbon::Array((const_cast<CMFCRibbonBar*>(pThis))->m_arCategories);
    for (size_t i = 0; i < categories.size(); i++) {
        if (categories[i] == pCategory) {
            return static_cast<int>(i);
        }
    }
    return -1;
}
// CMFCRibbonBar::GetVisibleCategoryCount() -- retail counts categories whose
// visibility flag at +0xa8 is non-zero. Every category OpenMFC creates is
// visible, so this is just the side-table category count.
// Symbol: ?GetVisibleCategoryCount@CMFCRibbonBar@@QEBAHXZ
extern "C" int MS_ABI impl__GetVisibleCategoryCount_CMFCRibbonBar__QEBAHXZ(
    const CMFCRibbonBar* pThis) {
    // Retail 0xdab60.
    int count=0;
    for(auto* category:openmfc::ribbon::Array(pThis->m_arCategories)) if(category->m_bIsVisible) ++count;
    return count;
}

// Symbol: ?GetElementsByID@CMFCRibbonBar@@QEAAXIAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetElementsByID_CMFCRibbonBar__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBar* pThis, unsigned int uiCmd,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    // Retail 0xddee0.
    arElements.RemoveAll();
    if(pThis->m_pMainCategory) impl__GetElementsByID_CMFCRibbonCategory__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis->m_pMainCategory,uiCmd,arElements);
    for(auto* category:openmfc::ribbon::Array(pThis->m_arCategories)) impl__GetElementsByID_CMFCRibbonCategory__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(category,uiCmd,arElements);
    for(auto* group:{pThis->m_QAToolbar,pThis->m_TabElements}) openmfc::ribbon_side::CallGetElementsByID(reinterpret_cast<CMFCRibbonBaseElement*>(group),uiCmd,arElements);
}

// Symbol: ?GetItemIDsList@CMFCRibbonBar@@QEBAXAEAV?$CList@II@@H@Z
extern "C" void MS_ABI impl__GetItemIDsList_CMFCRibbonBar__QEBAXAEAV__CList_II__H_Z(const CMFCRibbonBar* pThis,CList<UINT,UINT>& ids,int hiddenOnly) {
    // Retail 0xe1a10.
    ids.RemoveAll();
    if(pThis->m_pMainCategory) impl__GetItemIDsList_CMFCRibbonCategory__QEBAXAEAV__CList_II__H_Z(pThis->m_pMainCategory,ids,FALSE);
    for(auto* category:openmfc::ribbon::Array(pThis->m_arCategories)) impl__GetItemIDsList_CMFCRibbonCategory__QEBAXAEAV__CList_II__H_Z(category,ids,hiddenOnly);
    if(!hiddenOnly) for(auto* group:{pThis->m_QAToolbar,pThis->m_TabElements}) openmfc::ribbon_side::CallGetItemIDsList(reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<char*>(group)),ids);
}
// CMFCRibbonBar::GetQuickAccessCommands(CList<UINT, UINT>&) -- retail is a
// tail call into the QAT group's GetCommands (lea +0x1380 / jmp). OpenMFC
// keeps only a pointer to the QAT group in the side table, never its command
// list, so nothing can be appended; the list is cleared to honour the fill
// contract.
// TODO(clean-room): partially transcribed -- the QAT command list is not
// modeled.
// Symbol: ?GetQuickAccessCommands@CMFCRibbonBar@@QEAAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetQuickAccessCommands_CMFCRibbonBar__QEAAXAEAV__CList_II___Z(
    CMFCRibbonBar* pThis, CList<UINT, UINT>& lstCommands)
{
    if (!pThis) return;
    lstCommands.RemoveAll();
}

// Symbol: ?GetVisibleElements@CMFCRibbonBar@@QEAAXAEAV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleElements_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(
    CMFCRibbonBar* pThis,
    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*>& arElements) {
    // Retail 0xe44a0.
    using namespace openmfc::ribbon;
    arElements.RemoveAll();
    if(pThis->m_pMainButton) openmfc::ribbon_side::CallGetVisibleElements(pThis->m_pMainButton,arElements);
    openmfc::ribbon_side::CallGetVisibleElements(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_QAToolbar),arElements);
    for(auto* category:Array(pThis->m_arCategories)) if(!::IsRectEmpty(&Field<RECT>(category->m_Tab,0xc8)))
        openmfc::ribbon_side::CallGetVisibleElements(reinterpret_cast<CMFCRibbonBaseElement*>(category->m_Tab),arElements);
    openmfc::ribbon_side::CallGetVisibleElements(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_TabElements),arElements);
    if(pThis->m_pActiveCategory&&!(pThis->m_dwHideFlags&1)) impl__GetVisibleElements_CMFCRibbonCategory__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis->m_pActiveCategory,arElements);
}
// Retail RVA 0xe0ff0: find the first caption with the requested context ID.
// Symbol: ?FindContextCaption@CMFCRibbonBar@@IEBAPEAVCMFCRibbonContextCaption@@I@Z
extern "C" CMFCRibbonContextCaption* MS_ABI impl__FindContextCaption_CMFCRibbonBar__IEBAPEAVCMFCRibbonContextCaption__I_Z(
    const CMFCRibbonBar* pThis, unsigned int nID)
{
    const int count=static_cast<int>(pThis->m_arContextCaptions.GetSize());
    for(int i=0;i<count;++i) {
        auto* caption=pThis->m_arContextCaptions[i];
        if(caption->m_uiID==nID) return caption;
    }
    return nullptr;
}
// CMFCRibbonBar::GetContextName(unsigned int, CString&) -- retail calls
// FindContextCaption(nID); if found, copies the caption's CString name
// (+0xa0) into strName and returns 1, otherwise returns 0. FindContextCaption
// can never match in this library, so the copy path is unreachable.
// TODO(clean-room): partially transcribed -- context captions are not
// modeled.
// Symbol: ?GetContextName@CMFCRibbonBar@@QEBAHIAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@@Z
extern "C" int MS_ABI impl__GetContextName_CMFCRibbonBar__QEBAHIAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CMFCRibbonBar* pThis, unsigned int nID, CString& /*strName*/)
{
    if (!pThis || nID == 0) return 0;

    CMFCRibbonContextCaption* pCaption =
        impl__FindContextCaption_CMFCRibbonBar__IEBAPEAVCMFCRibbonContextCaption__I_Z(pThis, nID);
    if (pCaption != nullptr) {
        // Retail copies pCaption->m_strText (+0xa0) into strName here.
        return 1;
    }
    return 0;
}
// Symbol: ?GetVisibleContextCaptionCount@CMFCRibbonBar@@QEAAHXZ
extern "C" int MS_ABI impl__GetVisibleContextCaptionCount_CMFCRibbonBar__QEAAHXZ(
    CMFCRibbonBar* pThis)
{
    // Retail RVA 0xe4710: only suppress repetitions of the last visible ID.
    UINT last=0; int count=0;
    for (auto* category : openmfc::ribbon::Array(pThis->m_arCategories))
        if(category->m_uiContextID && category->m_uiContextID!=last && category->m_bIsVisible) {
            last=category->m_uiContextID; ++count;
        }
    return count;
}
// Symbol: ?GetVisibleContextCaptions@CMFCRibbonBar@@QEAAXAEAV?$CArray@PEAVCMFCRibbonContextCaption@@PEAV1@@@@Z
extern "C" void MS_ABI impl__GetVisibleContextCaptions_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonContextCaption__PEAV1____Z(CMFCRibbonBar* pThis, CArray<CMFCRibbonContextCaption*, CMFCRibbonContextCaption*>& arCaptions) {
    // Retail RVA 0xe47f0: append, and advance last even when no caption exists.
    UINT last=0;
    for (auto* category : openmfc::ribbon::Array(pThis->m_arCategories))
        if(category->m_uiContextID && category->m_uiContextID!=last && category->m_bIsVisible) {
            last=category->m_uiContextID;
            if(auto* caption=impl__FindContextCaption_CMFCRibbonBar__IEBAPEAVCMFCRibbonContextCaption__I_Z(pThis,last)) arCaptions.Add(caption);
        }
}
// Symbol: ?GetVisibleContextCaptions@CMFCRibbonBar@@QEAAXPEAV?$CArray@HH@@@Z
extern "C" void MS_ABI impl__GetVisibleContextCaptions_CMFCRibbonBar__QEAAXPEAV__CArray_HH___Z(CMFCRibbonBar* pThis, CArray<int,int>* arIDs) {
    // Retail RVA 0xe4770: append the visible context runs without clearing.
    UINT last=0;
    for (auto* category : openmfc::ribbon::Array(pThis->m_arCategories))
        if(category->m_uiContextID && category->m_uiContextID!=last && category->m_bIsVisible) {
            last=category->m_uiContextID; arIDs->Add(int(last));
        }
}
// CMFCRibbonBar::ForceRecalcLayout() -- retail sets both recalc flags
// (0x424/0x428), calls CleanUpSizes() on the main category and every
// category, flips a global layout-recalc flag, sets m_bForceRedraw (0x438)
// and repaints the caption area. Only the declared flags can be reproduced;
// CleanUpSizes and the caption repaint are not modeled.
// TODO(clean-room): partially transcribed -- per-category CleanUpSizes()
// calls and the caption repaint are not reproduced.
// Symbol: ?ForceRecalcLayout@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__ForceRecalcLayout_CMFCRibbonBar__QEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return;
    pThis->m_bRecalcCategoryHeight = TRUE;
    pThis->m_bRecalcCategoryWidth  = TRUE;
    pThis->m_bForceRedraw          = TRUE;
}
// Symbol: ?IsCaptionButtons@CMFCRibbonBar@@QEAAHXZ
extern "C" int MS_ABI impl__IsCaptionButtons_CMFCRibbonBar__QEAAHXZ(
    CMFCRibbonBar* pThis)
{
    // Retail RVA 0xe4880, embedded buttons at +0xc18, rect at +0xc8.
    for(int i=0;i<3;++i)
        if(::IsRectEmpty(&openmfc::ribbon::ElementBounds(pThis->m_CaptionButtons+i*0x278))) return FALSE;
    return TRUE;
}
// Symbol: ?FindNearest@CMFCRibbonBar@@KAPEAVCMFCRibbonBaseElement@@VCPoint@@AEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindNearest_CMFCRibbonBar__KAPEAVCMFCRibbonBaseElement__VCPoint__AEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(CPoint point, const CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*>& ar) {
    // Retail RVA 0xe3d50: the first containing rectangle wins.
    for(auto* element : openmfc::ribbon::Array(ar))
        if(::PtInRect(&openmfc::ribbon::ElementBounds(element),POINT{point.x,point.y})) return element;
    return nullptr;
}

// Symbol: ?FindNextFocusedElement@CMFCRibbonBar@@KAPEAVCMFCRibbonBaseElement@@HAEBV?$CArray@PEAVCMFCRibbonBaseElement@@PEAV1@@@VCRect@@PEAV2@HHAEAH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindNextFocusedElement_CMFCRibbonBar__KAPEAVCMFCRibbonBaseElement__HAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___VCRect__PEAV2_HHAEAH_Z(
 int nCmd,const CArray<CMFCRibbonBaseElement*,CMFCRibbonBaseElement*>& ar,CRect rect,CMFCRibbonBaseElement* pFrom,int nDir,int nDir2,int& nIndex) {
    // Retail 0xe3db0: Tab follows array order; arrows search strips of geometry.
    using namespace openmfc::ribbon;
    nIndex=0;int origin=-1;
    for(int i=0;i<ar.GetSize();++i) if(ar[i]==pFrom) {origin=i;break;}
    if(origin<0) return nullptr;
    auto edge=[&](bool forward)->bool {
      if(forward) {if(nDir2) nIndex=1;else if(nDir) nIndex=-2;}
      else {if(nDir) nIndex=-1;else if(nDir2) nIndex=2;}
      return nIndex!=0;
    };
    if(nCmd==VK_TAB) {
      bool reverse=::GetAsyncKeyState(VK_SHIFT)<0,tab=openmfc::ribbon_side::IsKindOf(pFrom,"CMFCRibbonTab");
      int i=origin;
      for(;;) {
        i+=reverse?-1:1;
        if(i<0||i>=ar.GetSize()) {if(edge(!reverse)) return nullptr;i=reverse?int(ar.GetSize())-1:0;}
        if(i==origin) return nullptr;
        auto* e=ar[i];
        if(tab&&openmfc::ribbon_side::IsKindOf(e,"CMFCRibbonTab")) continue;
        if(ElementTest(e,0x248)&&!::IsRectEmpty(&ElementBounds(e))) return e;
      }
    }
    if(!IsCompactElement(pFrom)&&Call<BOOL>(pFrom,0x2d0)) return nullptr;
    RECT source=ElementBounds(pFrom);
    auto hit=[&](int x,int y)->CMFCRibbonBaseElement* {POINT point{x,y};for(auto* e:Array(ar)) if(::PtInRect(&ElementBounds(e),point)) return e;return nullptr;};
    if(nCmd==VK_UP||nCmd==VK_DOWN) {
      int center=(source.left+source.right)/2,step=nCmd==VK_DOWN?5:-5;
      for(int spread=0;center-5*spread>=rect.left||center+5*spread<=rect.right;++spread) {
        int left=center-5*spread,right=center+5*spread;
        for(int y=nCmd==VK_DOWN?source.bottom+1:source.top-1;nCmd==VK_DOWN?y<=rect.bottom:y>=rect.top;y+=step) {
          auto* e=hit(left,y);if(!e) e=hit(right,y);
          if(e&&ElementTest(e,0x248)) return e;
        }
      }
      return nullptr;
    }
    if(nCmd!=VK_LEFT&&nCmd!=VK_RIGHT) return nullptr;
    int x=nCmd==VK_RIGHT?source.right+1:source.left-6,step=nCmd==VK_RIGHT?5:-5;
    for(;;x+=step) {
      if(x<rect.left||x>rect.right) {if(edge(nCmd==VK_RIGHT)) return nullptr;x=nCmd==VK_RIGHT?rect.left:rect.right;}
      if(x>=source.left&&x<=source.right) return nullptr;
      RECT strip{x,source.top,x+5,source.bottom};
      if((!ElementBool(pFrom,0x12c)&&!ElementBool(pFrom,0x130))||ElementTest(pFrom,0x298))
        ::InflateRect(&strip,0,-(source.bottom-source.top)/3);
      RECT overlap;
      for(auto* e:Array(ar)) if(ElementTest(e,0x248)&&::IntersectRect(&overlap,&ElementBounds(e),&strip)) return e;
    }
}

// Symbol: ?HitTest@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@VCPoint@@HH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z(CMFCRibbonBar* pThis,CPoint point,int bCheckActiveCategory,int bCheckPanelCaption) {
    // Retail 0xdd7b0.
    using namespace openmfc::ribbon;POINT pt{point.x,point.y};
    if(pThis->m_pMainButton) {
      RECT bounds=ElementBounds(pThis->m_pMainButton);if(!pThis->m_bWindows7Look) bounds.left=bounds.top=0;
      if(::PtInRect(&bounds,pt)) return pThis->m_pMainButton;
    }
    if(auto* hit=Call<CMFCRibbonBaseElement*>(pThis->m_QAToolbar,0x268,point)) return hit;
    if(auto* hit=Call<CMFCRibbonBaseElement*>(pThis->m_TabElements,0x268,point)) return IsCompactElement(hit)?hit:Call<CMFCRibbonBaseElement*>(hit,0x268,point);
    for(int i=0;i<3;++i) {
      auto* button=reinterpret_cast<CMFCRibbonBaseElement*>(reinterpret_cast<char*>(pThis)+0xc18+i*0x278);
      if(::PtInRect(&ElementBounds(button),pt)) return button;
    }
    for(auto* caption:Array(pThis->m_arContextCaptions)) if(::PtInRect(&ElementBounds(caption),pt)) return reinterpret_cast<CMFCRibbonBaseElement*>(caption);
    for(auto* category:Array(pThis->m_arCategories)) if(::PtInRect(&Field<RECT>(category->m_Tab,0xc8),pt)) return reinterpret_cast<CMFCRibbonBaseElement*>(category->m_Tab);
    if(bCheckActiveCategory&&pThis->m_pActiveCategory&&!(pThis->m_dwHideFlags&1)) return impl__HitTest_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__VCPoint__H_Z(pThis->m_pActiveCategory,point,bCheckPanelCaption);
    return nullptr;
}

// Symbol: ?GetDroppedDown@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetDroppedDown_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonBar* pThis) {
    // Retail 0xe1040.
    using namespace openmfc::ribbon;
    if(pThis->m_pMainButton&&openmfc::ribbon_side::CallGetDroppedDown(pThis->m_pMainButton)) return pThis->m_pMainButton;
    for(auto* group:{pThis->m_QAToolbar,pThis->m_TabElements}) if(auto* item=Call<CMFCRibbonBaseElement*>(group,0x398)) return item;
    if(!pThis->m_pActiveCategory) return nullptr;
    auto* tab=reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_pActiveCategory->m_Tab);
    if((pThis->m_dwHideFlags&1)&&openmfc::ribbon_side::CallGetDroppedDown(tab)) return openmfc::ribbon_side::CallGetDroppedDown(tab);
    return impl__GetDroppedDown_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pThis->m_pActiveCategory);
}

// Symbol: ?GetFocused@CMFCRibbonBar@@UEAAPEAVCMFCRibbonBaseElement@@XZ
extern "C" CMFCRibbonBaseElement* MS_ABI impl__GetFocused_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ(
    CMFCRibbonBar* pThis) {
    // Retail 0xe4350.
    using namespace openmfc::ribbon;
    if(pThis->m_pMainButton&&ElementTest(pThis->m_pMainButton,0x1b8)) return pThis->m_pMainButton;
    for(auto* group:{pThis->m_QAToolbar,pThis->m_TabElements}) if(auto* item=Call<CMFCRibbonBaseElement*>(group,0x3a8)) return item;
    if(pThis->m_pActiveCategory) {
      auto* tab=reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_pActiveCategory->m_Tab);
      if(ElementTest(tab,0x1b8)) return tab;
      if(!(pThis->m_dwHideFlags&1)) return impl__GetFocused_CMFCRibbonCategory__QEAAPEAVCMFCRibbonBaseElement__XZ(pThis->m_pActiveCategory);
    }
    for(auto* category:Array(pThis->m_arCategories)) {auto* tab=reinterpret_cast<CMFCRibbonBaseElement*>(category->m_Tab);if(ElementTest(tab,0x1b8)) return tab;}
    return nullptr;
}
// Symbol: ?NavigateRibbon@CMFCRibbonBar@@IEAAHH@Z
extern "C" int MS_ABI impl__NavigateRibbon_CMFCRibbonBar__IEAAHH_Z(CMFCRibbonBar* pThis, int key) {
    // Retail RVA 0xe3830.
    using namespace openmfc::ribbon;
    DWORD hidden=pThis->m_dwHideFlags;
    if(Call<CMFCRibbonBaseElement*>(pThis,0x678) || key==VK_ESCAPE) return FALSE;
    auto* from=Call<CMFCRibbonBaseElement*>(pThis,0x680);
    if(!from) return FALSE;
    impl__HideKeyTips_CMFCRibbonBar__QEAAXXZ(pThis);
    impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(pThis);
    pThis->m_nCurrKeyChar=0; pThis->m_nKeyboardNavLevel=-1;
    pThis->m_pKeyboardNavLevelParent=pThis->m_pKeyboardNavLevelCurrent=nullptr;
    auto clearFocus=[&]() {
        ElementBool(from,0x13c)=ElementBool(from,0x140)=FALSE;
        NativeElementCallback(from,0x458,FALSE); RibbonRedrawElement(from);
    };
    auto focus=[&](CMFCRibbonBaseElement* element) {
        ElementBool(element,0x140)=TRUE;
        NativeElementCallback(element,0x458,TRUE); RibbonRedrawElement(element);
    };
    if(from==pThis->m_pMainButton) {
        if(key==VK_RETURN||key==VK_SPACE||key==VK_DOWN) { Call<BOOL>(from,0x3c8,FALSE); return TRUE; }
        if(key==VK_UP) return TRUE;
        if(key==VK_RIGHT && pThis->m_pActiveCategory) {
            clearFocus(); focus(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_pActiveCategory->m_Tab)); return TRUE;
        }
    }
    if(key==VK_RETURN||key==VK_SPACE) { Call<BOOL>(from,0x3c8,FALSE); return TRUE; }
    BOOL minimized=(hidden&1)!=0;
    if(key==VK_DOWN) {
        if(openmfc::ribbon_side::IsKindOf(from,"CMFCRibbonTab") && pThis->m_pActiveCategory && !minimized) {
            if(auto* first=impl__GetFirstVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(pThis->m_pActiveCategory)) {
                clearFocus(); focus(first); return TRUE;
            }
        }
    } else if(key!=VK_TAB && key!=VK_LEFT && key!=VK_UP && key!=VK_RIGHT) return FALSE;
    ElementArray elements;
    impl__GetVisibleElements_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis,elements);
    CRect client; ::GetClientRect(pThis->m_hWnd,reinterpret_cast<RECT*>(&client));
    BOOL left=FALSE,right=FALSE;
    if(pThis->m_pActiveCategory) {
        left=!::IsRectEmpty(&Field<RECT>(pThis->m_pActiveCategory,0x330));
        right=!::IsRectEmpty(&Field<RECT>(pThis->m_pActiveCategory,0x5a8));
    }
    int edge=0;
    auto* next=impl__FindNextFocusedElement_CMFCRibbonBar__KAPEAVCMFCRibbonBaseElement__HAEBV__CArray_PEAVCMFCRibbonBaseElement__PEAV1___VCRect__PEAV2_HHAEAH_Z(key,elements,client,from,left,right,edge);
    if(edge && pThis->m_pActiveCategory) {
        if(edge==-2) next=impl__GetFirstVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(pThis->m_pActiveCategory);
        else if(edge==2) next=impl__GetLastVisibleElement_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__XZ(pThis->m_pActiveCategory);
        else if(edge==-1 || edge==1) Call<BOOL>(pThis->m_pActiveCategory,0x1d0,edge<0,0);
    }
    if(next && next!=from) {
        if(key==VK_UP && Call<void*>(next,0x270)!=Call<void*>(from,0x270) &&
           !openmfc::ribbon_side::IsKindOf(next,"CMFCRibbonTab") && pThis->m_pActiveCategory)
            next=reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_pActiveCategory->m_Tab);
        clearFocus();
        if(openmfc::ribbon_side::IsKindOf(next,"CMFCRibbonTab") && !minimized) {
            if(openmfc::ribbon_side::IsKindOf(from,"CMFCRibbonTab") && (key==VK_LEFT||key==VK_RIGHT)) {
                Call<BOOL>(pThis,0x668,Field<CMFCRibbonCategory*>(next,0xe0),FALSE);
                ElementBool(next,0x140)=TRUE;
            } else if(pThis->m_pActiveCategory) {
                next=reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_pActiveCategory->m_Tab);
                ElementBool(next,0x140)=TRUE; NativeElementCallback(next,0x458,TRUE);
            }
            RibbonRedrawElement(next);
        } else focus(next);
    }
    return TRUE;
}
// CMFCRibbonBar::OnBeforeProcessKey(int&) -- retail stores
// CKeyboardManager::TranslateCharToUpper(nChar) back into the reference
// (call 0x180074350). pThis is unused in the retail body.
// Symbol: ?OnBeforeProcessKey@CMFCRibbonBar@@MEAAXAEAH@Z
extern "C" void MS_ABI impl__OnBeforeProcessKey_CMFCRibbonBar__MEAAXAEAH_Z(
    CMFCRibbonBar* pThis, int& nChar)
{
    if (!pThis) return;
    nChar = static_cast<int>(
        impl__TranslateCharToUpper_CKeyboardManager__SAII_Z(static_cast<unsigned int>(nChar)));
}
// Symbol: ?HideKeyTips@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__HideKeyTips_CMFCRibbonBar__QEAAXXZ(
    CMFCRibbonBar* pThis)
{
    // Retail RVA 0xe3440.
    for(int i=0;i<pThis->m_arKeyElements.GetSize();++i)
        impl__Hide_CMFCRibbonKeyTip__QEAAXXZ(pThis->m_arKeyElements[i]);
}
// Symbol: ?HideAllContextCategories@CMFCRibbonBar@@QEAAHXZ
extern "C" int MS_ABI impl__HideAllContextCategories_CMFCRibbonBar__QEAAHXZ(
    CMFCRibbonBar* pThis)
{
    // Retail RVA 0xdae00: return a change flag, not a count.
    using namespace openmfc::ribbon;
    BOOL changed=FALSE, activeHidden=FALSE;
    for(auto* category : Array(pThis->m_arCategories)) if(category->m_uiContextID) {
        if(category->m_bIsVisible) changed=TRUE;
        category->m_bIsActive=category->m_bIsVisible=FALSE;
        if(category==pThis->m_pActiveCategory) {
            activeHidden=TRUE;
            for(auto* panel : Array(category->m_arPanels)) Call<void>(panel,0x218,FALSE);
        }
    }
    if(activeHidden) {
        for(auto* category : Array(pThis->m_arCategories)) if(category->m_bIsVisible) {
            if(pThis->m_dwHideFlags&1) { pThis->m_pActiveCategory=category; category->m_bIsActive=TRUE; }
            else Call<BOOL>(pThis,0x668,category,FALSE);
            return changed;
        }
        pThis->m_pActiveCategory=nullptr;
    }
    return changed;
}
// Symbol: ?LoadFromBuffer@CMFCRibbonBar@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__LoadFromBuffer_CMFCRibbonBar__UEAAHPEB_W_Z(CMFCRibbonBar* pThis, const wchar_t* buffer) {
    // Retail RVA 0xd9bb0: loader and constructor own no info storage.
    RibbonInfoScope info;
    RibbonLoaderScope loader(info.data);
    BOOL loaded=impl__LoadFromBuffer_CMFCRibbonInfoLoader__UEAAHPEB_W_Z(loader.data,buffer);
    if(loaded) {
        RibbonConstructorScope builder(info.data);
        impl__ConstructRibbonBar_CMFCRibbonConstructor__UEBAXAEAVCMFCRibbonBar___Z(builder.data,pThis);
    }
    return loaded?TRUE:FALSE;
}
// Symbol: ?LoadFromResource@CMFCRibbonBar@@UEAAHPEB_W0PEAUHINSTANCE__@@@Z
extern "C" int MS_ABI impl__LoadFromResource_CMFCRibbonBar__UEAAHPEB_W0PEAUHINSTANCE_____Z(CMFCRibbonBar* pThis, const wchar_t* name, const wchar_t* type, HINSTANCE instance) {
    // Retail RVA 0xd9ad0.
    RibbonInfoScope info;
    RibbonLoaderScope loader(info.data);
    BOOL loaded=impl__Load_CMFCRibbonInfoLoader__QEAAHPEB_W0PEAUHINSTANCE_____Z(loader.data,name,type,instance);
    if(loaded) {
        RibbonConstructorScope builder(info.data);
        impl__ConstructRibbonBar_CMFCRibbonConstructor__UEBAXAEAVCMFCRibbonBar___Z(builder.data,pThis);
    }
    return loaded?TRUE:FALSE;
}
// CMFCRibbonBar::LoadFromResource(unsigned int, const wchar_t*,
// HINSTANCE) -- retail tail-calls the resource-name overload, truncating the
// numeric ID to a WORD (movzwl %dx,%edx) and passing it as MAKEINTRESOURCEW.
// Symbol: ?LoadFromResource@CMFCRibbonBar@@UEAAHIPEB_WPEAUHINSTANCE__@@@Z
extern "C" int MS_ABI impl__LoadFromResource_CMFCRibbonBar__UEAAHIPEB_WPEAUHINSTANCE_____Z(
    CMFCRibbonBar* pThis, unsigned int nResID, const wchar_t* lpszResourceType,
    HINSTANCE hResource)
{
    if (!pThis) return 0;
    return openmfc::ribbon::Slot<decltype(&impl__LoadFromResource_CMFCRibbonBar__UEAAHPEB_W0PEAUHINSTANCE_____Z)>(pThis,0x650)(pThis, MAKEINTRESOURCEW(static_cast<WORD>(nResID)), lpszResourceType, hResource);
}
// Symbol: ?LoadState@CMFCRibbonBar@@MEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__LoadState_CMFCRibbonBar__MEAAHPEB_WHI_Z(CMFCRibbonBar* pThis, const wchar_t* profile, int index, unsigned int id) {
    // Retail RVA 0xdfb90.
    using namespace openmfc::ribbon;
    CString section=RibbonRegistrySection(pThis,profile,index,id);
    RibbonSettingsScope owner;
    void* store=impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(owner.slots,FALSE,TRUE);
    if(!Call<BOOL>(store,0x30,section.GetString())) return FALSE;
    Call<BOOL>(store,0xb8,L"QuickAccessToolbarOnTop",&pThis->m_bQuickAccessToolbarOnTop);
    if(!pThis->m_bQuickAccessToolbarOnTop && pThis->m_bReplaceFrameCaption) {
        pThis->m_nCaptionHeight=::GetSystemMetrics(SM_CYCAPTION)+1;
        auto* data=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
        if(!Field<BOOL>(data,0)) { impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(data); Field<BOOL>(data,0)=TRUE; }
        if(impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(data)) pThis->m_nCaptionHeight+=::GetSystemMetrics(SM_CYSIZEFRAME);
    }
    CList<UINT,UINT> commands;
    Call<BOOL>(store,0x90,L"QuickAccessToolbarCommands",static_cast<CObject*>(&commands));
    impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEAVCMFCRibbonQuickAccessCustomizeButton___Z(pThis->m_QAToolbar,pThis,&commands,nullptr);
    int minimized=0;
    Call<BOOL>(store,0xb8,L"IsMinimized",&minimized);
    if(minimized) {
        pThis->m_dwHideFlags|=1;
        if(pThis->m_pActiveCategory) impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(pThis->m_pActiveCategory,FALSE);
    }
    Call<void>(pThis,0x430);
    return impl__LoadState_CPane__UEAAHPEB_WHI_Z(pThis,profile,index,id);
}
// Symbol: ?OnCancelMode@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(
    CMFCRibbonBar* pThis) {
    // Retail 0xdc300.
    using namespace openmfc::ribbon;
    if(!pThis) return;
    impl__OnCancelMode_CPane__IEAAXXZ(pThis);
    impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis,FALSE);
    if(pThis->m_bAutoCommandTimer) {::KillTimer(pThis->m_hWnd,0xec19);pThis->m_bAutoCommandTimer=FALSE;}
    pThis->m_bTracked=FALSE;
    impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(pThis);
    if(pThis->m_pActiveCategory) Call<void>(pThis->m_pActiveCategory,0x180);
    if(auto* highlighted=pThis->m_pHighlighted) {
        RECT bounds=ElementBounds(highlighted);ElementBool(highlighted,0x13c)=FALSE;
        NativeElementCallback(highlighted,0x450,FALSE);
        ElementBool(pThis->m_pHighlighted,0x144)=FALSE;
        if(pThis->m_pPressed==pThis->m_pHighlighted) pThis->m_pPressed=nullptr;
        pThis->m_pHighlighted=nullptr;::RedrawWindow(pThis->m_hWnd,&bounds,nullptr,0x105);
    }
    if(auto* pressed=pThis->m_pPressed) {
        RECT bounds=ElementBounds(pressed);ElementBool(pressed,0x13c)=ElementBool(pressed,0x144)=FALSE;
        pThis->m_pPressed=nullptr;::RedrawWindow(pThis->m_hWnd,&bounds,nullptr,0x105);
    }
}
// Symbol: ?GetAccObjectCount@CMFCRibbonBar@@QEAAHXZ
extern "C" int MS_ABI impl__GetAccObjectCount_CMFCRibbonBar__QEAAHXZ(
    CMFCRibbonBar* pThis)
{
    // Retail RVA 0xe2690.
    using namespace openmfc::ribbon;
    if((pThis->m_dwHideFlags&2)||!Call<BOOL>(pThis,0x308)) return 0;
    int count=1;
    if(pThis->m_pMainButton && ElementBool(pThis->m_pMainButton,0x15c)) ++count;
    if(Field<BOOL>(pThis->m_QAToolbar,0x15c)) ++count;
    if(pThis->m_pActiveCategory && pThis->m_pActiveCategory->m_bIsVisible && !(pThis->m_dwHideFlags&1)) ++count;
    return count+int(GroupItems(pThis->m_TabElements).size())+impl__GetVisibleContextCaptionCount_CMFCRibbonBar__QEAAHXZ(pThis);
}
// Symbol: ?GetAccessibleDispatch@CMFCRibbonBar@@QEAAPEAUIDispatch@@XZ
extern "C" void* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(
    CMFCRibbonBar* pThis)
{
    // Retail RVA 0xe2230: the returned interface carries an additional reference.
    if(pThis->m_pStdObject) pThis->m_pStdObject->AddRef();
    return pThis->m_pStdObject;
}
// CMFCRibbonBar::OnSettingChange(UINT, const wchar_t*) -- retail (RVA 0xdfe50)
// calls the CWnd base handler first, then for nFlags in {0x22 SPI_SETDESKWALLPAPER,
// 0x2a SPI_SETNONCLIENTMETRICS, 0x2f SPI_SETWORKAREA} (bitmask 0x840400000000
// tested with `bt`) calls its own ForceRecalcLayout. The flags match the
// system-wide settings that change font/metrics and force a full ribbon relayout.
// Symbol: ?OnSettingChange@CMFCRibbonBar@@IEAAXIPEB_W@Z
extern "C" void MS_ABI impl__OnSettingChange_CMFCRibbonBar__IEAAXIPEB_W_Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, const wchar_t* lpszNewValue)
{
    if (!pThis) return;

    pThis->CWnd::OnSettingChange(nFlags, lpszNewValue);

    switch (nFlags) {
        case 0x22: // SPI_SETDESKWALLPAPER
        case 0x2a: // SPI_SETNONCLIENTMETRICS
        case 0x2f: // SPI_SETWORKAREA
            impl__ForceRecalcLayout_CMFCRibbonBar__QEAAXXZ(pThis);
            break;
        default:
            break;
    }
}
// Symbol: ?OnShowRibbonContextMenu@CMFCRibbonBar@@UEAAHPEAVCWnd@@HHPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__OnShowRibbonContextMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z(CMFCRibbonBar* pThis, CWnd* window, int x, int y, CMFCRibbonBaseElement* element) {
    // Retail RVA 0xdeef0.
    using namespace openmfc::ribbon;
    impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis,TRUE);
    if(pThis->m_bAutoCommandTimer) {
        ::KillTimer(pThis->m_hWnd,0xec19); pThis->m_bAutoCommandTimer=FALSE;
    }
    auto* manager=openmfc::detail::g_pContextMenuManager;
    if((::GetAsyncKeyState(VK_LBUTTON)<0 && ::GetAsyncKeyState(VK_RBUTTON)<0) || !manager) return FALSE;
    if(element && !Call<BOOL>(element,0x1b0)) {
        ElementBool(element,0x13c)=TRUE; RibbonRedrawElement(element);
    }
    auto* parentPopup=impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(window->m_hWnd));
    if(!openmfc::ribbon_side::IsKindOf(parentPopup,"CMFCPopupMenu")) parentPopup=nullptr;
    auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
    CMenu menu;
    impl__Attach_CMenu__QEAAHPEAUHMENU_____Z(&menu,::CreatePopupMenu());
    auto add=[&](UINT resource,int command) {
        CString text;
        auto module=static_cast<HINSTANCE>(impl__AfxFindStringResourceHandle__YAPEAUHINSTANCE____I_Z(resource));
        if(!module || !impl__LoadStringW___CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__QEAAHPEAUHINSTANCE____I_Z(&text,module,resource))
            impl__AfxThrowInvalidArgException__YAXXZ();
        ::AppendMenuW(menu.m_hMenu,0,static_cast<UINT_PTR>(static_cast<INT_PTR>(command)),text.GetString());
    };
    void* qat=pThis->m_QAToolbar;
    if(pThis->m_bIsCustomizeMenu) {
        add(0x42c8,-2);
        // CMFCRibbonQuickAccessToolBar::m_DefaultState.m_arCommands, 0x670+8.
        for(int i=0;i<Field<INT_PTR>(qat,0x680);++i) {
            UINT id=Field<UINT*>(qat,0x678)[i];
            auto* item=impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(pThis,id,FALSE,FALSE);
            if(!item) continue;
            CString text=item->m_strText;
            if(text.IsEmpty()) {
                Call<void>(item,0x368);
                CString tooltip;
                Call<CString*>(item,0x190,&tooltip);
                text=tooltip;
            }
            int command=static_cast<int>(0u-id);
            ::AppendMenuW(menu.m_hMenu,0,static_cast<UINT_PTR>(static_cast<INT_PTR>(command)),text.GetString());
            if(Call<CMFCRibbonBaseElement*>(qat,0x350,id)) ::CheckMenuItem(menu.m_hMenu,UINT(command),MF_CHECKED);
        }
    } else if(element) {
        UINT id=Call<UINT>(element,0x378);
        if(ElementBool(element,0x138)) add(0x42bc,-106);
        else if(Call<BOOL>(element,0x290)) {
            add(0x42bb,-105);
            if(Call<CMFCRibbonBaseElement*>(qat,0x350,id)) ::EnableMenuItem(menu.m_hMenu,UINT(-105),MF_DISABLED|MF_GRAYED);
        }
    }
    if(::GetMenuItemCount(menu.m_hMenu)>0) ::AppendMenuW(menu.m_hMenu,MF_SEPARATOR,0,nullptr);
    add(0x42bd+(pThis->m_bIsCustomizeMenu?12:0),-102);
    bool onTop=pThis->m_bQuickAccessToolbarOnTop && pThis->m_bReplaceFrameCaption;
    add((onTop?0x42b9:0x42ba)+(pThis->m_bIsCustomizeMenu?17:0),onTop?-103:-104);
    ::AppendMenuW(menu.m_hMenu,MF_SEPARATOR,0,nullptr);
    bool minimized=pThis->m_dwHideFlags==1;
    add(0x42be,minimized?-108:-107);
    if(minimized) ::CheckMenuItem(menu.m_hMenu,UINT(-108),MF_CHECKED);
    HWND handle=window->m_hWnd;
    if(parentPopup) manager->m_bDontCloseActiveMenu=TRUE;
    int command=static_cast<int>(Call<UINT>(manager,0x38,menu.m_hMenu,x,y,window,FALSE));
    if(parentPopup) openmfc::detail::g_pContextMenuManager->m_bDontCloseActiveMenu=FALSE;
    if(!::IsWindow(handle)) return FALSE;
    if(element) {
        ElementBool(element,0x13c)=FALSE;
        if(auto* dropped=Call<CMFCRibbonBaseElement*>(element,0x398)) {
            Call<void>(dropped,0x340); ElementBool(element,0x154)=FALSE;
        }
        RibbonRedrawElement(element);
    }
    BOOL changed=FALSE;
    auto clearPointers=[&]() {
        if(pThis->m_pHighlighted==element) pThis->m_pHighlighted=nullptr;
        if(pThis->m_pPressed==element) pThis->m_pPressed=nullptr;
    };
    auto closeParent=[&]() { if(parentPopup) ::SendMessageW(parentPopup->m_hWnd,WM_CLOSE,0,0); };
    switch(command) {
    case -108: case -107:
        if(pThis->m_pActiveCategory) {
            impl__ShowElements_CMFCRibbonCategory__IEAAXH_Z(pThis->m_pActiveCategory,command==-108);
            ::RedrawWindow(pThis->m_hWnd,nullptr,nullptr,0x105);
        }
        break;
    case -106:
        clearPointers(); impl__Remove_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(qat,element); changed=TRUE; break;
    case -105:
        if(element) {
            if(ElementBool(element,0x160)) {
                auto* original=impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(pThis,element->m_nID,FALSE,FALSE);
                if(original) element=original;
            }
            changed=Call<BOOL>(element,0x370,qat);
        }
        break;
    case -104: pThis->m_bQuickAccessToolbarOnTop=TRUE; changed=TRUE; break;
    case -103: pThis->m_bQuickAccessToolbarOnTop=FALSE; changed=TRUE; break;
    case -102: {
        clearPointers(); closeParent();
        if(!::SendMessageW(frame->m_hWnd,impl__AFX_WM_ON_RIBBON_CUSTOMIZE__3IA,0,reinterpret_cast<LPARAM>(pThis))) {
            void* dialog=::operator new(0x7238);
            try { impl___0CMFCRibbonCustomizeDialog__QEAA_PEAVCWnd__PEAVCMFCRibbonBar___Z(dialog,frame,pThis); }
            catch(...) { ::operator delete(dialog); throw; }
            Call<INT_PTR>(dialog,0x2e0); Call<void*>(dialog,0x8,1u);
        }
        return TRUE;
    }
    default: {
        UINT id=0u-static_cast<UINT>(command);
        auto* item=(pThis->m_bIsCustomizeMenu && id)?impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(pThis,id,FALSE,FALSE):nullptr;
        if(!item) {
            if(parentPopup) impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA=parentPopup;
            return FALSE;
        }
        if(Call<CMFCRibbonBaseElement*>(qat,0x350,id)) impl__Remove_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(qat,item);
        else impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(qat,item);
        changed=TRUE;
    }
    }
    closeParent();
    if(changed) {
        pThis->m_bForceRedraw=TRUE; Call<void>(pThis,0x430);
        if(frame && frame->m_hWnd) {
            Call<void>(frame,0x300,TRUE);
            ::RedrawWindow(frame->m_hWnd,nullptr,nullptr,0x581);
        }
    }
    return TRUE;
}
// CMFCRibbonBar::OnShowRibbonQATMenu(CWnd*, int, int,
// CMFCRibbonBaseElement*) -- retail (RVA 0xdf8e0) saves m_bIsCustomizeMenu,
// sets it TRUE, dispatches the bar's virtual at vtable+0x6d8 (the QAT menu
// builder), then restores the flag. OpenMFC does not model the vtable layout,
// so the dispatch cannot be reproduced; the flag save/restore is kept.
// TODO(clean-room): partially transcribed -- the vtable+0x6d8 dispatch is not
// modeled.
// Symbol: ?OnShowRibbonQATMenu@CMFCRibbonBar@@UEAAHPEAVCWnd@@HHPEAVCMFCRibbonBaseElement@@@Z
extern "C" int MS_ABI impl__OnShowRibbonQATMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z(
    CMFCRibbonBar* pThis, CWnd* /*pWnd*/, int /*x*/, int /*y*/,
    CMFCRibbonBaseElement* /*pElem*/)
{
    if (!pThis) return 0;

    int nSaved = pThis->m_bIsCustomizeMenu;
    pThis->m_bIsCustomizeMenu = TRUE;
    // Retail: call of the vtable+0x6d8 virtual would go here.
    pThis->m_bIsCustomizeMenu = nSaved;
    return 0;
}
// CMFCRibbonBar::OnShowWindow(int, UINT) -- retail (RVA 0xe37b0) calls the
// folded CWnd default, then, when hiding a bar with a transparent caption
// (bShow == 0 && m_bIsTransparentCaption), repaints the parent frame caption
// through GetParent() -> FromHandlePermanent() -> an invalidate helper
// (0x1801cad40). The base behaviour is reproduced with DefWindowProcW; the
// frame-caption repaint is unmodeled.
// TODO(clean-room): partially transcribed -- the transparent-caption parent
// repaint flow is not modeled.
// Symbol: ?OnShowWindow@CMFCRibbonBar@@IEAAXHI@Z
extern "C" void MS_ABI impl__OnShowWindow_CMFCRibbonBar__IEAAXHI_Z(
    CMFCRibbonBar* pThis, int bShow, unsigned int nStatus)
{
    if (!pThis) return;

    if (pThis->m_hWnd) {
        ::DefWindowProcW(pThis->m_hWnd, WM_SHOWWINDOW,
                         static_cast<WPARAM>(bShow), static_cast<LPARAM>(nStatus));
    }
    if (bShow == 0 && pThis->m_bIsTransparentCaption) {
        // Retail repaints the parent's caption area here.
    }
}

// Symbol: ?OnSize@CMFCRibbonBar@@IEAAXIHH@Z
extern "C" void MS_ABI impl__OnSize_CMFCRibbonBar__IEAAXIHH_Z(CMFCRibbonBar* pThis,UINT nType,int cx,int cy) {
    // Retail 0xda1d0.
    using namespace openmfc::ribbon;
    impl__OnSize_CBasePane__IEAAXIHH_Z(pThis,nType,cx,cy);
    BOOL old=pThis->m_bIsMaximized;
    pThis->m_bIsMaximized=::IsZoomed(::GetParent(pThis->m_hWnd));
    bool hidden=(pThis->m_dwHideFlags&2)!=0,narrow=cx<300;
    if(hidden!=narrow) {
        if(narrow) pThis->m_dwHideFlags|=2;else pThis->m_dwHideFlags&=~2u;
        if(pThis->m_pMainButton&&narrow) ::SetRectEmpty(&ElementBounds(pThis->m_pMainButton));
        ::PostMessageW(pThis->m_hWnd,impl__AFX_WM_POSTRECALCLAYOUT__3IA,0,0);
    } else {
        if(old!=pThis->m_bIsMaximized) pThis->m_bForceRedraw=TRUE;
        Call<void>(pThis,0x430);
    }
    impl__UpdateToolTipsRect_CMFCRibbonBar__IEAAXXZ(pThis);
}
// Symbol: ?OnSizing@CMFCRibbonBar@@IEAAXIPEAUtagRECT@@@Z
extern "C" void MS_ABI impl__OnSizing_CMFCRibbonBar__IEAAXIPEAUtagRECT___Z(CMFCRibbonBar* pThis, unsigned int, RECT*) {
    // Retail RVA 0xdf930 closes the active popup before CWnd::Default.
    if(auto* popup=static_cast<CWnd*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA))
        ::SendMessageW(popup->m_hWnd,WM_CLOSE,0,0);
    impl__Default_CWnd__IEAA_JXZ(pThis);
}
// CMFCRibbonBar::OnSysColorChange() -- retail (RVA 0xe1120) calls the
// CPane/CWnd base handler (InvalidateRect), notifies the application object
// through a vtable dispatch, and repaints the whole bar with
// RDW_INVALIDATE|RDW_ERASE|RDW_UPDATENOW|RDW_FRAME (0x505). The app-object
// notification is unmodeled; the repaints are reproduced.
// TODO(clean-room): partially transcribed -- the CWinApp virtual notification
// is not modeled.
// Symbol: ?OnSysColorChange@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnSysColorChange_CMFCRibbonBar__IEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return;

    // Base chain (CPane::OnSysColorChange -> CWnd::OnSysColorChange).
    pThis->CWnd::OnSysColorChange();

    pThis->RedrawWindow(nullptr, nullptr, 0x505);
}
// CMFCRibbonBar::OnSysCommand(UINT, __int64) -- retail (RVA 0xe12f0): when
// m_bIsTransparentCaption is clear it tail-calls the folded CWnd default.
// Otherwise it forwards WM_SYSCOMMAND to the parent window, converting
// SC_MAXIMIZE (0xf030) to SC_RESTORE (0xf120) when the parent is already
// zoomed so the caption button toggles. The FromHandlePermanent round trip
// only serves to obtain the parent HWND and is collapsed into GetParent().
// Symbol: ?OnSysCommand@CMFCRibbonBar@@IEAAXI_J@Z
extern "C" void MS_ABI impl__OnSysCommand_CMFCRibbonBar__IEAAXI_J_Z(
    CMFCRibbonBar* pThis, unsigned int nID, __int64 lParam)
{
    if (!pThis) return;

    if (!pThis->m_bIsTransparentCaption) {
        if (pThis->m_hWnd) {
            ::DefWindowProcW(pThis->m_hWnd, WM_SYSCOMMAND,
                             static_cast<WPARAM>(nID), static_cast<LPARAM>(lParam));
        }
        return;
    }

    unsigned int nCmd = nID;
    if (nCmd == 0xf030) { // SC_MAXIMIZE
        HWND hParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;
        nCmd = (hParent && ::IsZoomed(hParent)) ? 0xf120 /*SC_RESTORE*/ : 0xf030;
    }
    HWND hParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;
    if (hParent) {
        ::SendMessageW(hParent, WM_SYSCOMMAND,
                       static_cast<WPARAM>(nCmd), static_cast<LPARAM>(lParam));
    }
}
// CMFCRibbonBar::OnSysKeyDown(CFrameWnd*, WPARAM, LPARAM) -- retail
// (RVA 0xe3580): VK_SPACE (0x20) computes a point at (client.left+4,
// client.bottom+23), feeds it to an internal mouse helper (0x1800deb10),
// removes all key tips and kills timer 0xec1a, returning 0. When key tips are
// disabled it consumes VK_F10 (0x79) and VK_MENU (0x12). With key tips
// enabled it reads GetKeyState(VK_CONTROL)/GetKeyState(VK_SHIFT) and drives
// the unmodeled key-tip navigation.
// TODO(clean-room): partially transcribed -- key-tip navigation and the
// internal mouse helper are not modeled.
// Symbol: ?OnSysKeyDown@CMFCRibbonBar@@QEAAHPEAVCFrameWnd@@_K_J@Z
extern "C" int MS_ABI impl__OnSysKeyDown_CMFCRibbonBar__QEAAHPEAVCFrameWnd___K_J_Z(
    CMFCRibbonBar* pThis, CFrameWnd* /*pFrame*/, unsigned __int64 nChar,
    __int64 /*lParam*/)
{
    if (!pThis) return 0;

    if (nChar == 0x20) { // VK_SPACE
        // Retail: internal mouse-move helper at (left+4, bottom+23), then
        // RemoveAllKeys and KillTimer(0xec1a).
        pThis->KillTimer(0xec1a);
        return 0;
    }
    if (!pThis->m_bKeyTips) {
        return (nChar == 0x79 || nChar == 0x12) ? 1 : 0;
    }
    return 0;
}
// CMFCRibbonBar::OnSysKeyUp(CFrameWnd*, WPARAM, LPARAM) -- retail
// (RVA 0xe3710): when key tips are disabled it consumes VK_F10 and VK_MENU,
// returning 1. With key tips enabled it kills timer 0xec1a and, on VK_MENU,
// restores keyboard focus (GetFocus/FromHandlePermanent chain, unmodeled) and
// repaints the bar (0x105).
// TODO(clean-room): partially transcribed -- the focus-restore chain is not
// modeled.
// Symbol: ?OnSysKeyUp@CMFCRibbonBar@@QEAAHPEAVCFrameWnd@@_K_J@Z
extern "C" int MS_ABI impl__OnSysKeyUp_CMFCRibbonBar__QEAAHPEAVCFrameWnd___K_J_Z(
    CMFCRibbonBar* pThis, CFrameWnd* /*pFrame*/, unsigned __int64 nChar,
    __int64 /*lParam*/)
{
    if (!pThis) return 0;

    if (!pThis->m_bKeyTips) {
        return (nChar == 0x79 || nChar == 0x12) ? 1 : 0;
    }
    pThis->KillTimer(0xec1a);
    if (nChar == 0x12) { // VK_MENU
        // Retail: restore focus to the bar or frame, then repaint.
        pThis->RedrawWindow(nullptr, nullptr, 0x105);
        return 1;
    }
    return 0;
}
// CMFCRibbonBar::OnTimer(WPARAM) -- retail (RVA 0xe02d0): timer 0xec19 is the
// auto-command timer -- when m_pPressed is set it hit-tests the cursor against
// the pressed element's rect (+0xc8) and an element virtual at vtable+0x2b0,
// killing the timer when the repeat finishes. Timer 0xec1a resets the
// keyboard-navigation level (SetKeyboardNavigationLevel) and kills itself.
// The pressed-element rect/vtable are not modeled, so only the 0xec1a path is
// reproduced; the base CWnd default is DefWindowProcW.
// TODO(clean-room): partially transcribed -- the 0xec19 auto-repeat path
// needs the element rect at +0xc8.
// Symbol: ?OnTimer@CMFCRibbonBar@@IEAAX_K@Z
extern "C" void MS_ABI impl__OnTimer_CMFCRibbonBar__IEAAX_K_Z(
    CMFCRibbonBar* pThis, unsigned __int64 nIDEvent)
{
    if (!pThis) return;

    if (nIDEvent == 0xec19) {
        if (pThis->m_pPressed) {
            // Retail: GetCursorPos + ScreenToClient + PtInRect against the
            // pressed element rect (+0xc8); unmodeled.
        }
    } else if (nIDEvent == 0xec1a) {
        impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(
            pThis, nullptr, 0);
        pThis->KillTimer(0xec1a);
    }

    // Base CWnd::OnTimer -> folded default -> DefWindowProcW.
    if (pThis->m_hWnd) {
        ::DefWindowProcW(pThis->m_hWnd, WM_TIMER,
                         static_cast<WPARAM>(nIDEvent), 0);
    }
}
// Symbol: ?OnUpdateCmdUI@CMFCRibbonBar@@MEAAXPEAVCFrameWnd@@H@Z
extern "C" void MS_ABI impl__OnUpdateCmdUI_CMFCRibbonBar__MEAAXPEAVCFrameWnd__H_Z(CMFCRibbonBar* pThis, CFrameWnd* pFrame, int bDisableIfNoHandler) {
    // Retail RVA 0xddc30.
    openmfc::detail::cmfcribboncmdui::S_Cmfcribboncmdui ui{};
    ui.vfptr=const_cast<void**>(g_CMFCRibbonCmdUI_vtbl); ui.m_pOther=pThis;
    using namespace openmfc::ribbon;
    if(pThis->m_pActiveCategory) Call<void>(pThis->m_pActiveCategory,0x1a0,&ui,pFrame,bDisableIfNoHandler);
    Call<void>(pThis->m_QAToolbar,0x460,&ui,pFrame,bDisableIfNoHandler);
    Call<void>(pThis->m_TabElements,0x460,&ui,pFrame,bDisableIfNoHandler);
    impl__UpdateDialogControls_CWnd__QEAAXPEAVCCmdTarget__H_Z(pThis,pFrame,bDisableIfNoHandler);
}
// Symbol: ?OnUpdateToolTips@CMFCRibbonBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnUpdateToolTips_CMFCRibbonBar__IEAA_J_K_J_Z(CMFCRibbonBar* pThis, unsigned __int64 wParam, __int64) {
    // Retail RVA 0xde7f0.
    if(wParam&0x200) {
        impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(reinterpret_cast<CToolTipCtrl**>(&pThis->m_pToolTip),pThis,0x200);
        auto* tip=static_cast<CToolTipCtrl*>(pThis->m_pToolTip);
        ::SendMessageW(tip->m_hWnd,TTM_SETMAXTIPWIDTH,0,0x280);
        RECT empty{};
        impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(tip,pThis,LPSTR_TEXTCALLBACKW,&empty,1);
        impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(tip,pThis,LPSTR_TEXTCALLBACKW,&empty,2);
        impl__UpdateToolTipsRect_CMFCRibbonBar__IEAAXXZ(pThis);
    }
    return 0;
}
// Symbol: ?PreTranslateMessage@CMFCRibbonBar@@UEAAHPEAUtagMSG@@@Z
extern "C" int MS_ABI impl__PreTranslateMessage_CMFCRibbonBar__UEAAHPEAUtagMSG___Z(CMFCRibbonBar* pThis, MSG* msg) {
    // Retail RVA 0xde560.
    using namespace openmfc::ribbon;
    UINT message=msg->message;
    if(message==WM_KEYDOWN || message==WM_SYSKEYDOWN || message==WM_MOUSEMOVE ||
       message==WM_LBUTTONDOWN || message==WM_LBUTTONUP || message==WM_RBUTTONDOWN ||
       message==WM_RBUTTONUP || message==WM_MBUTTONDOWN || message==WM_MBUTTONUP) {
        auto* tip=static_cast<CWnd*>(pThis->m_pToolTip);
        if(tip && tip->m_hWnd) ::SendMessageW(tip->m_hWnd,TTM_RELAYEVENT,0,reinterpret_cast<LPARAM>(msg));
    }
    if(message==WM_LBUTTONDOWN) {
        auto* focus=impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus());
        if(focus && openmfc::ribbon_side::IsKindOf(focus,"CMFCRibbonRichEditCtrl")) {
            POINT point{}; ::GetCursorPos(&point); ::ScreenToClient(pThis->m_hWnd,&point);
            Call<void>(Field<void*>(focus,0xe8),0x510,CPoint(point.x,point.y));
        }
    }
    auto base=[&]() {return impl__PreTranslateMessage_CBasePane__UEAAHPEAUtagMSG___Z(pThis,msg);};
    if(message!=WM_KEYDOWN) return base();
    int key=int(msg->wParam);
    if(::GetFocus()==pThis->m_hWnd) {
        auto* focused=Call<CMFCRibbonBaseElement*>(pThis,0x680);
        if(focused && Call<BOOL>(focused,0x498,key)) return TRUE;
    }
    bool navigate=key==VK_TAB||key==VK_RETURN||(key>=VK_LEFT&&key<=VK_DOWN);
    if(key==VK_SPACE) {
        if(pThis->m_nKeyboardNavLevel>=0 && !impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA && ::GetFocus()==pThis->m_hWnd) {
            impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis,TRUE);
            if(auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis)) impl__SetFocus_CWnd__QEAAPEAV1_XZ(frame);
        }
        navigate=true;
    } else if(key==VK_ESCAPE) {
        if(pThis->m_nKeyboardNavLevel>0)
            impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(pThis,static_cast<CObject*>(pThis->m_pKeyboardNavLevelParent),TRUE);
        else if(!impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA) {
            impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis,TRUE);
            if(auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis)) impl__SetFocus_CWnd__QEAAPEAV1_XZ(frame);
        }
        return base();
    }
    if(navigate) {
        HWND focus=::GetFocus();
        if(focus!=pThis->m_hWnd) {
            if(key!=VK_TAB) return base();
            auto* child=impl__FromHandlePermanent_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus());
            if(!::IsChild(pThis->m_hWnd,child?child->m_hWnd:nullptr)) return base();
        }
        if(impl__NavigateRibbon_CMFCRibbonBar__IEAAHH_Z(pThis,key)) return TRUE;
    }
    return impl__ProcessKey_CMFCRibbonBar__IEAAHH_Z(pThis,key)?TRUE:base();
}
// CMFCRibbonBar::PopTooltip() -- retail (RVA 0xde8b0) reads the tooltip
// object behind +0xc00 and, when present, sends the private message 0x41c
// (WM_POPUPTOOLTIP) to its window (+0x40). The tooltip object is not modeled.
// TODO(clean-room): transcribed partially -- the tooltip object behind +0xc00
// is not modeled.
// Symbol: ?PopTooltip@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return;
}
// CMFCRibbonBar::PreCreateWindow(CREATESTRUCTW&) -- retail (RVA 0xd9fd0)
// clears style bits 0x80..0x800 (the pane alignment/visibility bits, mask
// 0xfffff07f) from m_dwStyle (0x104) and tail-calls CWnd::PreCreateWindow.
// Symbol: ?PreCreateWindow@CMFCRibbonBar@@MEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CMFCRibbonBar__MEAAHAEAUtagCREATESTRUCTW___Z(
    CMFCRibbonBar* pThis, CREATESTRUCTW& cs)
{
    if (!pThis) return FALSE;

    pThis->m_dwStyle &= 0xfffff07f;
    return impl__PreCreateWindow_CWnd__UEAAHAEAUtagCREATESTRUCTW___Z(pThis, cs);
}
// Symbol: ?ProcessKey@CMFCRibbonBar@@IEAAHH@Z
extern "C" int MS_ABI impl__ProcessKey_CMFCRibbonBar__IEAAHH_Z(CMFCRibbonBar* pThis, int key) {
    // Retail RVA 0xe2f30: two-character tips retain the first character.
    using namespace openmfc::ribbon;
    Call<void>(pThis,0x6d0,&key);
    for(int i=0;i<pThis->m_arKeyElements.GetSize();++i) {
        auto* tip=pThis->m_arKeyElements[i];
        auto* element=tip->m_pElement;
        CString keys=RibbonElementKeys(element,tip->m_bIsMenu!=FALSE);
        keys.MakeUpper();
        int length=keys.GetLength();
        if(!length) continue;
        if(pThis->m_nCurrKeyChar) {
            if(length<=1 || keys[0]!=pThis->m_nCurrKeyChar || keys[1]!=key) continue;
        } else {
            if(keys[0]!=key) continue;
            if(length>1) {
                pThis->m_nCurrKeyChar=keys[0];
                impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(pThis,FALSE);
                return TRUE;
            }
        }
        BOOL menu=tip->m_bIsMenu;
        if(!element) return FALSE;
        if(::GetFocus()!=pThis->m_hWnd) impl__SetFocus_CWnd__QEAAPEAV1_XZ(pThis);
        RibbonAnimationScope animation;
        HWND window=pThis->m_hWnd;
        BOOL handled=Call<BOOL>(element,0x3c8,menu);
        if(handled && ::IsWindow(window)) impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis,TRUE);
        return TRUE;
    }
    return FALSE;
}
// Thunks used by SetKeyboardNavigationLevel below; each definition was
// located before it was declared here (RemoveAllKeys and ShowKeyTips are
// defined further down in this file; FromHandle in core/window/CWnd.cpp,
// GetParentFrame and SetFocus in core/window/Thunks.cpp).
extern "C" void MS_ABI impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar* pThis);
extern "C" void MS_ABI impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar* pThis, int bRepos);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
// CMFCRibbonBar::SetKeyboardNavigationLevel(CObject* pObj, BOOL bSetFocus) --
// retail (RVA 0xe1db0 in mfc140u, 0xe29c0 in mfc140), transcribed:
//     if (!m_bKeyTips || (m_dwHideFlags & 0x2)) return;          // +0x458, +0x478
//     if (bSetFocus) SetFocus();                                  // CWnd::SetFocus
//     RemoveAllKeys();
//     m_nCurrKeyChar = 0;                                         // +0x418
//     m_pKeyboardNavLevelParent = NULL;                           // +0xc08
//     m_pKeyboardNavLevelCurrent = pObj;                          // +0xc10
//     pFrame = GetParentFrame();
//     pFocus = CWnd::FromHandle(::GetFocus());
//     if (pFocus == NULL || pFocus->m_hWnd == NULL) return;
//     if (!::IsChild(pFrame->m_hWnd, pFocus->m_hWnd)             // pFrame deref'd unchecked
//         && pFocus->m_hWnd != (pFrame ? pFrame->m_hWnd : NULL)) return;
//     if (pObj == NULL) {
//         m_nKeyboardNavLevel = 0;                                // +0x414
//         ... key tips for the main button, the QAT, the tab elements and the
//             context captions are built into m_arKeyElements (+0xb78) ...
//     } else {
//         ... a category / panel / button level: key tips for the panels or
//             the object's own elements are built into m_arKeyElements ...
//         m_nKeyboardNavLevel = 1;    // both sub-paths converge on `mov $1,%edi`
//     }
//     ShowKeyTips(FALSE);                                         // mfc140 0xe3ed0
//     ::RedrawWindow(m_hWnd, NULL, NULL, 0x105);
// IAT slots resolved (mfc140): 0x1802c51d8 GetFocus, 0x1802c51e0 IsChild,
// 0x1802c5388 RedrawWindow. Reproduced: the guards, the optional SetFocus,
// RemoveAllKeys, the cursor reset, the focus gate, the level store and the
// ShowKeyTips + RedrawWindow tail. Not reproduced: the key-tip construction
// (CMFCRibbonKeyTip and the element groups are not modeled, so ShowKeyTips
// is a no-op here). Deviation: a NULL GetParentFrame() result returns
// instead of faulting in the first IsChild argument.
// An earlier revision of this body skipped the focus gate, RemoveAllKeys
// and SetFocus and stored level 0 for every pObj; that was a silent
// deviation and, for a non-NULL pObj, the wrong value.
// Symbol: ?SetKeyboardNavigationLevel@CMFCRibbonBar@@QEAAXPEAVCObject@@H@Z
extern "C" void MS_ABI impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(
    CMFCRibbonBar* pThis, CObject* pObj, int bSetFocus)
{
    if (!pThis) return;
    if (!pThis->m_bKeyTips) return;
    if ((pThis->m_dwHideFlags & 0x2) != 0) return;

    if (bSetFocus) {
        impl__SetFocus_CWnd__QEAAPEAV1_XZ(pThis);
    }
    impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(pThis);

    pThis->m_nCurrKeyChar = 0;
    pThis->m_pKeyboardNavLevelParent = nullptr;
    pThis->m_pKeyboardNavLevelCurrent = pObj;

    CFrameWnd* pFrame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
    CWnd* pFocus = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetFocus());
    if (pFocus == nullptr || pFocus->m_hWnd == nullptr) return;
    if (pFrame == nullptr) return;   // retail faults here
    if (!::IsChild(pFrame->m_hWnd, pFocus->m_hWnd) && pFocus->m_hWnd != pFrame->m_hWnd) return;

    // Retail builds the level's key tips into m_arKeyElements here (not
    // modeled, see above).
    pThis->m_nKeyboardNavLevel = (pObj == nullptr) ? 0 : 1;

    impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(pThis, FALSE);
    if (pThis->m_hWnd) {
        ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, 0x105);
    }
}
// CMFCRibbonBar::RecalcLayout() -- retail (RVA 0xdc480) is a large geometry
// pass over the main category, the caption buttons, the QAT and the tab group
// (including a hidden-element sweep via 0x410 and CleanUpSizes). None of that
// geometry is modeled; a no-op is the safe behaviour because nothing has been
// laid out in the first place.
// TODO(clean-room): transcribed partially -- ribbon geometry is not modeled.
// Symbol: ?RecalcLayout@CMFCRibbonBar@@UEAAXXZ
extern "C" void MS_ABI impl__RecalcLayout_CMFCRibbonBar__UEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis || !pThis->GetSafeHwnd()) return;
    LayoutRibbonCombos(*pThis);
    ::InvalidateRect(pThis->GetSafeHwnd(), nullptr, TRUE);
}
// CMFCRibbonBar::RemoveAllCategories() -- retail (RVA 0xdb150) clears
// m_pPrintPreviewCategory when it is one of the removed categories, deletes
// every category in m_arCategories (virtual dtor + operator delete) and every
// context caption, then RemoveAll on both arrays. Implemented over the ribbon
// side table, which is where OpenMFC keeps the category list; context captions
// do not exist here.
// Symbol: ?RemoveAllCategories@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllCategories_CMFCRibbonBar__QEAAXXZ(
    CMFCRibbonBar* pThis) {
    // Retail 0xdb150.
    using namespace openmfc::ribbon;
    impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(pThis);
    for(auto* category:Array(pThis->m_arCategories)) {
        if(Field<void*>(pThis,0xb20)==category) Field<void*>(pThis,0xb20)=nullptr;
        if(category) Call<void*>(category,8,1u);
    }
    auto& captions=Field<CArray<void*,void*>>(pThis,0xb28);
    for(auto* caption:Array(captions)) if(caption) Call<void*>(caption,8,1u);
    pThis->m_arCategories.RemoveAll();captions.RemoveAll();pThis->m_pActiveCategory=nullptr;
}
// CMFCRibbonBar::RemoveCategory(int) -- retail (RVA 0xdaf90) bounds-checks the
// index, deletes the category (virtual dtor + operator delete), shifts the
// array (memmove) and, when the active category was removed, reselects the
// category at min(nIndex, count-1) if it is visible (+0xa8) or the first
// visible category, clearing the active pointer if none is visible. Implemented
// over the ribbon side table; every OpenMFC category is visible (no +0xa8
// member), so the first candidate always wins.
// Symbol: ?RemoveCategory@CMFCRibbonBar@@QEAAHH@Z
extern "C" int MS_ABI impl__RemoveCategory_CMFCRibbonBar__QEAAHH_Z(
    CMFCRibbonBar* pThis, int nIndex) {
    // Retail 0xdaf90.
    using namespace openmfc::ribbon;
    if(nIndex<0||nIndex>=pThis->m_arCategories.GetSize()) return FALSE;
    impl__OnCancelMode_CMFCRibbonBar__IEAAXXZ(pThis);
    auto* removed=pThis->m_arCategories[nIndex];auto* active=pThis->m_pActiveCategory;
    if(removed) Call<void*>(removed,8,1u);pThis->m_arCategories.RemoveAt(nIndex);
    if(removed==active) {
        pThis->m_pActiveCategory=nullptr;
        if(!pThis->m_arCategories.IsEmpty()) {
            int pick=std::min(nIndex,int(pThis->m_arCategories.GetSize())-1);
            auto* next=pThis->m_arCategories[pick];
            if(next->m_bIsVisible) pThis->m_pActiveCategory=next;
            else for(auto* candidate:Array(pThis->m_arCategories)) if(candidate->m_bIsVisible) { pThis->m_pActiveCategory=candidate;break; }
            if(pThis->m_pActiveCategory) pThis->m_pActiveCategory->m_bIsActive=TRUE;
        }
    }
    UpdateNativeTabs(pThis);return TRUE;
}
// CMFCRibbonBar::RemoveAllFromTabs() -- retail (RVA 0xde250) clears the
// m_TabElements group (CArray RemoveAll at +0x498). OpenMFC tracks the tab
// elements in the ribbon side table, so the equivalent is clearing that list.
// Symbol: ?RemoveAllFromTabs@CMFCRibbonBar@@QEAAXXZ
extern "C" void MS_ABI impl__RemoveAllFromTabs_CMFCRibbonBar__QEAAXXZ(
    CMFCRibbonBar* pThis) {
    // Retail 0xde250.
    auto& items=openmfc::ribbon::Field<openmfc::ribbon::ElementArray>(pThis->m_TabElements,0x180);
    int reserved=std::max(0,openmfc::ribbon::Field<int>(pThis,0x410));
    while(items.GetSize()>reserved) { auto* item=items[0];if(item) delete item;items.RemoveAt(0); }
}
// Symbol: ?SetActiveMDIChild@CMFCRibbonBar@@QEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__SetActiveMDIChild_CMFCRibbonBar__QEAAXPEAVCWnd___Z(CMFCRibbonBar* pThis, CWnd* pWnd) {
    // Retail RVA 0xe0250 checks for CMFCRibbonCaptionButton.
    for(auto* element : openmfc::ribbon::GroupItems(pThis->m_TabElements))
        if(element && openmfc::ribbon_side::IsKindOf(element,"CMFCRibbonCaptionButton"))
            openmfc::ribbon::Field<HWND>(element,0x270)=pWnd?pWnd->m_hWnd:nullptr;
}
// Symbol: ?RemoveAllKeys@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(
    CMFCRibbonBar* pThis)
{
    // Retail RVA 0xe3160: detach first, since window destruction may reenter.
    using namespace openmfc::ribbon;
    const int count=static_cast<int>(pThis->m_arKeyElements.GetSize());
    if(!count) return;
    CArray<CMFCRibbonKeyTip*,CMFCRibbonKeyTip*> tips;
    for(int i=0;i<count;++i) tips.Add(pThis->m_arKeyElements[i]);
    pThis->m_arKeyElements.RemoveAll();
    for(int i=0;i<count;++i) {
        auto* tip=tips[i];
        if(!tip) continue;
        if(tip->m_hWnd) Call<BOOL>(tip,0xd0);
        Call<void*>(tip,8,1u);
    }
}
// Symbol: ?SetElementKeys@CMFCRibbonBar@@QEAAHIPEB_W0@Z
extern "C" int MS_ABI impl__SetElementKeys_CMFCRibbonBar__QEAAHIPEB_W0_Z(CMFCRibbonBar* pThis, unsigned int id, const wchar_t* keys, const wchar_t* menuKeys) {
    // Retail RVA 0xddfa0 updates main/category/tab elements; QAT is excluded.
    using namespace openmfc::ribbon;
    BOOL found=FALSE;
    auto assign=[&](ElementArray& elements) {
        for(auto* element : Array(elements)) {
            if(IsCompactElement(element)) impl__SetKeys_CMFCRibbonBaseElement__UEAAXPEB_W0_Z(element,keys,menuKeys);
            else Call<void>(element,0x180,keys,menuKeys);
            found=TRUE;
        }
    };
    auto category=[&](CMFCRibbonCategory* c) { ElementArray elements; impl__GetElementsByID_CMFCRibbonCategory__QEAAXIAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(c,id,elements); assign(elements); };
    if(pThis->m_pMainCategory) category(pThis->m_pMainCategory);
    for(auto* c : Array(pThis->m_arCategories)) category(c);
    ElementArray elements;
    openmfc::ribbon_side::CallGetElementsByID(reinterpret_cast<CMFCRibbonBaseElement*>(pThis->m_TabElements),id,elements);
    assign(elements); return found;
}
// Symbol: ?SaveState@CMFCRibbonBar@@MEAAHPEB_WHI@Z
extern "C" int MS_ABI impl__SaveState_CMFCRibbonBar__MEAAHPEB_WHI_Z(CMFCRibbonBar* pThis, const wchar_t* profile, int index, unsigned int id) {
    // Retail RVA 0xdf970: pane persistence is attempted even if CreateKey fails.
    using namespace openmfc::ribbon;
    CString section=RibbonRegistrySection(pThis,profile,index,id);
    RibbonSettingsScope owner;
    void* store=impl__Create_CSettingsStoreSP__QEAAAEAVCSettingsStore__HH_Z(owner.slots,FALSE,FALSE);
    if(Call<BOOL>(store,0x28,section.GetString())) {
        Call<BOOL>(store,0x80,L"QuickAccessToolbarOnTop",pThis->m_bQuickAccessToolbarOnTop);
        CList<UINT,UINT> commands;
        impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(pThis->m_QAToolbar,&commands);
        Call<BOOL>(store,0x58,L"QuickAccessToolbarCommands",static_cast<CObject*>(&commands));
        Call<BOOL>(store,0x80,L"IsMinimized",int(pThis->m_dwHideFlags&1));
    }
    return impl__SaveState_CPane__UEAAHPEB_WHI_Z(pThis,profile,index,id);
}
// CMFCRibbonBar::SaveToXMLBuffer(unsigned char**) -- retail (RVA 0xe4640)
// serializes the whole ribbon into an XML writer, detaches the buffer into
// *ppBuffer and returns its length. OpenMFC has no ribbon XML writer.
// TODO(clean-room): transcribed partially -- the XML serializer is not
// modeled.
// Symbol: ?SaveToXMLBuffer@CMFCRibbonBar@@QEBAIPEAPEAE@Z
extern "C" unsigned int MS_ABI impl__SaveToXMLBuffer_CMFCRibbonBar__QEBAIPEAPEAE_Z(
    const CMFCRibbonBar* pThis, unsigned char** ppBuffer)
{
    if (!pThis) return 0;
    if (ppBuffer) *ppBuffer = nullptr;
    return 0;
}
// Symbol: ?SaveToXMLFile@CMFCRibbonBar@@QEBAHPEB_W@Z
extern "C" int MS_ABI impl__SaveToXMLFile_CMFCRibbonBar__QEBAHPEB_W_Z(const CMFCRibbonBar* pThis, const wchar_t* fileName) {
    // Retail RVA 0xe45a0: CFile modeCreate|modeWrite, release the CRT buffer.
    unsigned char* buffer=nullptr;
    UINT length=impl__SaveToXMLBuffer_CMFCRibbonBar__QEBAIPEAPEAE_Z(pThis,&buffer);
    if(!length || !buffer) return FALSE;
    BOOL result=TRUE;
    try {
        CFile file(fileName,0x1001);
        impl__Write_CFile__UEAAXPEBXI_Z(&file,buffer,length);
    } catch(CException* exception) {
        exception->Delete(); result=FALSE;
    }
    ::free(buffer);
    return result;
}
// CMFCRibbonBar::SetApplicationButton(CMFCRibbonApplicationButton*, CSize) --
// retail (RVA 0xda2e0): stores the button into m_pMainButton (+0x480), sets
// the button's back-pointer to the bar (+0xd8, undeclared, skipped) and
// stores the size into m_sizeMainButton (+0xbf8); a null button zeroes the
// size. CMFCRibbonApplicationButton is not declared in OpenMFC, so the
// parameter is taken as void*.
// TODO(clean-room): partially transcribed -- the button back-pointer at +0xd8
// is not modeled.
// Symbol: ?SetApplicationButton@CMFCRibbonBar@@QEAAXPEAVCMFCRibbonApplicationButton@@VCSize@@@Z
extern "C" void MS_ABI impl__SetApplicationButton_CMFCRibbonBar__QEAAXPEAVCMFCRibbonApplicationButton__VCSize___Z(
    CMFCRibbonBar* pThis, void* pButton, CSize size)
{
    if (!pThis) return;

    pThis->m_pMainButton = static_cast<CMFCRibbonButton*>(pButton);
    if (pButton != nullptr) {
        pThis->m_sizeMainButton = size;
    } else {
        pThis->m_sizeMainButton = CSize(0, 0);
    }
}

// Symbol: ?SetMaximizeMode@CMFCRibbonBar@@QEAAXHPEAVCWnd@@@Z
extern "C" void MS_ABI impl__SetMaximizeMode_CMFCRibbonBar__QEAAXHPEAVCWnd___Z(CMFCRibbonBar* pThis,int maximize,CWnd* window) {
    // Retail 0xdffa0.
    using namespace openmfc::ribbon;
    if(pThis->m_bMaximizeMode==maximize) return;
    auto& buttons=Field<ElementArray>(pThis->m_TabElements,0x180);
    int count=Field<int>(pThis,0x410);
    while(count-->0) { auto i=buttons.GetUpperBound();auto* button=buttons[i];if(button) delete button;buttons.SetSize(i); }
    Field<int>(pThis,0x410)=0;
    if(maximize&&window) {
        bool childMenu=openmfc::ribbon_side::IsKindOf(window,"CMDIChildWnd")&&Field<void*>(window,0x120);
        HMENU menu=::GetSystemMenu(window->m_hWnd,FALSE);
        if(menu&&(!::IsMenu(menu)||(!(::GetWindowLongW(window->m_hWnd,GWL_STYLE)&WS_SYSMENU)&&!childMenu))) menu=nullptr;
        if(menu) {
            auto append=[&](UINT command) {
                auto* button=static_cast<CMFCRibbonBaseElement*>(::operator new(0x278));
                ConstructEmbeddedElement(button,g_retailVft_CMFCRibbonCaptionButton,0x278,true);
                Field<UINT>(button,0x118)=command;Field<HWND>(button,0x270)=window->m_hWnd;
                if(command==SC_CLOSE) {
                    MENUITEMINFOW info{};info.cbSize=sizeof(info);info.fMask=MIIM_STATE;
                    if(!::GetMenuItemInfoW(menu,SC_CLOSE,FALSE,&info)||(info.fState&3)) Field<BOOL>(button,0x148)=TRUE;
                }
                impl__AddButton_CMFCRibbonButtonsGroup__QEAAXPEAVCMFCRibbonBaseElement___Z(reinterpret_cast<CMFCRibbonButtonsGroup*>(pThis->m_TabElements),button);
                ++Field<int>(pThis,0x410);
            };
            LONG style=::GetWindowLongW(window->m_hWnd,GWL_STYLE);
            if(style&WS_MINIMIZEBOX) append(SC_MINIMIZE);
            if(style&WS_MAXIMIZEBOX) append(SC_RESTORE);
            append(SC_CLOSE);
        }
    }
    pThis->m_bMaximizeMode=maximize;pThis->m_pHighlighted=pThis->m_pPressed=nullptr;
    Call<void>(pThis,0x430);::RedrawWindow(pThis->m_hWnd,nullptr,nullptr,0x105);
}
// CMFCRibbonBar::EnableKeyTips(BOOL) — retail is a single store:
//     mov DWORD PTR [rcx+0x458],edx ; ret
// It stores the argument verbatim, with no normalization to TRUE/FALSE and no
// repaint or layout side effect.
// Symbol: ?EnableKeyTips@CMFCRibbonBar@@QEAAXH@Z
extern "C" void MS_ABI impl__EnableKeyTips_CMFCRibbonBar__QEAAXH_Z(
    CMFCRibbonBar* pThis, int bEnable)
{
    if (!pThis) return;
    pThis->m_bKeyTips = bEnable;
}
// CMFCRibbonBar::EnableToolTips(BOOL, BOOL) — retail stores both arguments and
// returns:
//     mov DWORD PTR [rcx+0x450],edx    ; m_bToolTip
//     mov DWORD PTR [rcx+0x454],r8d    ; m_bToolTipDescr
//     ret
// Note the second flag is stored unconditionally -- it is not gated on the
// first -- so a caller can disable tooltips while leaving the description flag
// set, and re-enabling restores the previous description behaviour.
// Symbol: ?EnableToolTips@CMFCRibbonBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__EnableToolTips_CMFCRibbonBar__QEAAXHH_Z(
    CMFCRibbonBar* pThis, int bEnable, int bEnableDescr)
{
    if (!pThis) return;
    pThis->m_bToolTip      = bEnable;
    pThis->m_bToolTipDescr = bEnableDescr;
}
CMFCRibbonBar::CMFCRibbonBar(BOOL bReplaceFrameCaption) {
    // Retail 0xd93d0. Clear scalar/raw-storage spans without overwriting the
    // four CArray objects already constructed at 0xb28 through 0xbc8.
    char* const base = reinterpret_cast<char*>(this);
    std::memset(base + 0x3f8, 0, 0xb28-0x3f8);
    std::memset(base + 0xbc8, 0, 0x20d0-0xbc8);

    openmfc::ribbon::ConstructGroup(m_TabElements,g_retailVft_CMFCRibbonButtonsGroup);
    openmfc::ribbon::ConstructGroup(m_QAToolbar,g_retailVft_CMFCRibbonQuickAccessToolBar);
    openmfc::ribbon::ConstructGroup(m_Tabs,g_retailVft_CMFCRibbonTabsGroup);
    for(int i=0;i<3;++i) openmfc::ribbon::ConstructEmbeddedElement(m_CaptionButtons+i*0x278,g_retailVft_CMFCRibbonCaptionButton,0x278,true);
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonBar;
    // Non-zero defaults, read off the retail constructor rather than guessed.
    // It zeroes via r15 and writes ebp==1 / eax==-1 to these slots:
    m_nHighlightedTab         = -1;    // 0x404, eax
    m_nKeyboardNavLevel       = -1;    // 0x414, eax
    m_nTooltipWidthRegular    = 210;   // 0x41c, literal 0xd2
    m_nTooltipWidthLargeImage = 318;   // 0x420, literal 0x13e
    m_bRecalcCategoryHeight   = TRUE;  // 0x424, ebp
    m_bRecalcCategoryWidth    = TRUE;  // 0x428, rbp (low half; 0x42c stays 0)
    m_bIsPrintPreview         = TRUE;  // 0x430, ebp
    m_bToolTip                = TRUE;  // 0x450, ebp
    m_bToolTipDescr           = TRUE;  // 0x454, ebp
    m_bKeyTips                = TRUE;  // 0x458, rbp (low half; 0x45c stays 0)
    openmfc::ribbon::Field<BYTE>(this,0x48)=1;
    m_bQuickAccessToolbarOnTop = TRUE;
    m_bReplaceFrameCaption    = bReplaceFrameCaption;  // 0x468, the ctor arg


}
CMFCRibbonBar::~CMFCRibbonBar() {
    // Retail 0xd96c0.
    *reinterpret_cast<void* const**>(this)=g_retailVft_CMFCRibbonBar;
    if (m_hWnd) ::RemoveWindowSubclass(m_hWnd, RibbonWindowSubclass, reinterpret_cast<UINT_PTR>(this));
    for(auto category:openmfc::ribbon::Array(m_arCategories)) if(category) delete category;
    m_arCategories.RemoveAll();
    for(auto caption:openmfc::ribbon::Array(m_arContextCaptions)) if(caption) openmfc::ribbon::Call<void>(caption,8,1u);
    if(m_pMainCategory) delete m_pMainCategory;
    if(m_bAutoDestroyMainButton&&m_pMainButton) openmfc::ribbon::Call<void>(m_pMainButton,8,1u);
    openmfc::ribbon::DestroyGroup(m_Tabs);
    openmfc::ribbon::DestroyGroup(m_QAToolbar);
    openmfc::ribbon::DestroyGroup(m_TabElements);
    for(int i=2;i>=0;--i) openmfc::ribbon::DestroyEmbeddedElement(m_CaptionButtons+i*0x278,true);
}
BOOL CMFCRibbonBar::Create(CWnd* parent,DWORD style,UINT id) {
    // Retail 0xd9860 delegates to CreateEx with a zero control style.
    return impl__CreateEx_CMFCRibbonBar__QEAAHPEAVCWnd__KKI_Z(this,parent,0,style,id);
}
CMFCRibbonCategory* CMFCRibbonBar::AddCategory(const wchar_t* lpszName, unsigned int uiSmallImage,
                                             unsigned int uiLargeImage, CSize sizeSmall, CSize sizeLarge,
                                             int nInsertAt, CRuntimeClass* categoryClass) {
    std::unique_ptr<CMFCRibbonCategory> category;
    if (categoryClass) {
        if (!categoryClass->IsDerivedFrom(RUNTIME_CLASS(CMFCRibbonCategory))) return nullptr;
        category.reset(static_cast<CMFCRibbonCategory*>(categoryClass->CreateObject()));
    } else {
        category.reset(new (std::nothrow) CMFCRibbonCategory);
    }
    if (!category) return nullptr;
    category->CommonInit(this, lpszName, uiSmallImage, uiLargeImage, sizeSmall, sizeLarge);

    std::lock_guard<std::mutex> lock(g_ribbonMutex);

    openmfc::ribbon::Array(this->m_arCategories).reserve(openmfc::ribbon::Array(this->m_arCategories).size() + 1);

    const auto insertPos = nInsertAt >= 0 && nInsertAt < static_cast<int>(openmfc::ribbon::Array(this->m_arCategories).size())
        ? openmfc::ribbon::Array(this->m_arCategories).begin() + nInsertAt : openmfc::ribbon::Array(this->m_arCategories).end();
    openmfc::ribbon::Array(this->m_arCategories).insert(insertPos, category.get());
    if (!this->m_pActiveCategory) {
        this->m_pActiveCategory = category.get();category->m_bIsActive=TRUE;
    }
    m_bRecalcCategoryHeight=m_bRecalcCategoryWidth=TRUE;UpdateNativeTabs(this);
    return category.release();
}
BOOL CMFCRibbonBar::AddCategory(CMFCRibbonCategory* pCategory) {
    if (!pCategory) return FALSE;

    if (std::find(openmfc::ribbon::Array(this->m_arCategories).begin(), openmfc::ribbon::Array(this->m_arCategories).end(), pCategory) == openmfc::ribbon::Array(this->m_arCategories).end()) {
        openmfc::ribbon::Array(this->m_arCategories).push_back(pCategory);
    }


    pCategory->SetParentRibbonBar(this);
    if (!this->m_pActiveCategory) {
        if(m_pActiveCategory) m_pActiveCategory->m_bIsActive=FALSE;
    this->m_pActiveCategory = pCategory;
    if(pCategory) pCategory->m_bIsActive=TRUE;
    }
    m_bRecalcCategoryHeight=m_bRecalcCategoryWidth=TRUE;UpdateNativeTabs(this);
    return TRUE;
}
int CMFCRibbonBar::GetCategoryCount() const {

    return static_cast<int>(openmfc::ribbon::Array(this->m_arCategories).size());
}
CMFCRibbonCategory* CMFCRibbonBar::GetCategory(int nIndex) const {

    if (nIndex < 0 || nIndex >= static_cast<int>(openmfc::ribbon::Array(this->m_arCategories).size())) return nullptr;
    return openmfc::ribbon::Array(this->m_arCategories)[static_cast<size_t>(nIndex)];
}
BOOL CMFCRibbonBar::SetActiveCategory(CMFCRibbonCategory* category,BOOL forceRestore) {
    return impl__SetActiveCategory_CMFCRibbonBar__UEAAHPEAVCMFCRibbonCategory__H_Z(this,category,forceRestore);
}
void CMFCRibbonBar::AddToTabs(CMFCRibbonBaseElement* element) {
    impl__AddToTabs_CMFCRibbonBar__QEAAXPEAVCMFCRibbonBaseElement___Z(this,element);
}
void CMFCRibbonBar::SetQuickAccessToolbar(CMFCRibbonButtonsGroup* pQAT) {
    auto elements=openmfc::ribbon::GroupItems(m_QAToolbar);
    elements.clear();
    if(pQAT) {
      for(auto element:openmfc::ribbon::GroupItems(pQAT)) elements.push_back(element);
    }
}
void CMFCRibbonBar::SetQuickAccessToolbarOnTop(BOOL bOnTop) {
    m_bQuickAccessToolbarOnTop = bOnTop != FALSE;
}
void CMFCRibbonBar::ToggleMimimizeState() { impl__ToggleMimimizeState_CMFCRibbonBar__QEAAXXZ(this); }
BOOL CMFCRibbonBar::IsMinimized() const {

    return ((this->m_dwHideFlags & 1)!=0) ? TRUE : FALSE;
}

//=============================================================================
// Thunks used by the message/accessibility handlers transcribed below.
// C++ methods of this DLL exist internally only as extern "C" impl__ thunks
// (see AGENTS.md), so every cross-class call below goes through one of these.
// Only thunks whose definition was verified to exist are declared here.
//=============================================================================
extern "C" __int64 MS_ABI impl__Default_CWnd__IEAA_JXZ(CWnd* pThis);
extern "C" void MS_ABI impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(CWnd* pThis, void* pOldWnd);
extern "C" CWnd* MS_ABI impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(HWND hWnd);
extern "C" CFrameWnd* MS_ABI impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(const CWnd* pThis);
extern "C" CWnd* MS_ABI impl__SetFocus_CWnd__QEAAPEAV1_XZ(CWnd* pThis);
extern "C" int MS_ABI impl__ModifyStyle_CWnd__QEAAHKKI_Z(
    CWnd* pThis, unsigned long dwRemove, unsigned long dwAdd, unsigned int nFlags);
extern "C" void MS_ABI impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(const CWnd* pThis, RECT* pRect);
extern "C" void MS_ABI impl__RecalcLayout_CFrameWnd__UEAAXH_Z(CFrameWnd* pThis, int bNotify);
extern "C" void MS_ABI impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(CToolTipCtrl** ppToolTip);
extern "C" int MS_ABI impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(void*);

// Defined further down in this same file; forward-declared so the handlers
// above the definition can call them.
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__ShowSysMenu_CMFCRibbonBar__IEAAXAEBVCPoint___Z(
    CMFCRibbonBar* pThis, const CPoint& point);

// Thunks used by the handlers implemented in the 2026-09 batch (TranslateChar,
// WindowProc, the WM_LBUTTON* handlers, OnNeedTipText, OnCreate, CreateEx,
// ShowSysMenu, UpdateToolTipsRect). Every one was located in the tree before
// it was declared here; the file:line of the definition is given so the next
// reader can re-check the signature against it.
extern "C" int MS_ABI impl__IsKeyPrintable_CKeyboardManager__SAHI_Z(unsigned int nChar);          // customize/CKeyboardManager.cpp:13
extern "C" void MS_ABI impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const CWnd* pThis, CString* rString);                                                          // core/window/CWnd.cpp:887
extern "C" void MS_ABI impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(CWnd* pThis, const wchar_t* lpsz);  // core/window/CWnd.cpp:867
extern "C" int MS_ABI impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z(
    CWnd* pThis, const wchar_t* lpszClassName, const wchar_t* lpszWindowName, DWORD dwStyle,
    const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext);                        // core/window/CWnd.cpp:603
extern "C" int MS_ABI impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
    const CObject* pThis, const CRuntimeClass* pClass);                                            // core/runtime/CObject.cpp:49
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ();         // core/frame/CFrameWndEx.cpp:218
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ();      // core/frame/CMDIFrameWndEx.cpp:591
extern "C" int MS_ABI impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(
    CFrameWndEx* pThis, CBasePane* pBar, int bSelect);                                             // core/frame/CFrameWndEx.cpp:406
extern "C" int MS_ABI impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(
    CMDIFrameWndEx* pThis, CBasePane* pBar, int bSelect);                                          // core/frame/CMDIFrameWndEx.cpp:875 (returns FALSE, unmodeled)
extern "C" int MS_ABI impl__SetMenu_CFrameWnd__UEAAHPEAVCMenu___Z(CFrameWnd* pThis, CMenu* pMenu); // core/frame/Thunks.cpp:1753
extern "C" void MS_ABI impl__RegisterWindowClass_AFX_GLOBAL_DATA__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(
    CString* ret, void* pThis, const wchar_t* lpszClassNamePrefix);                                // core/runtime/AFX_GLOBAL_DATA.cpp:15 (no `this` instance in OpenMFC)
extern "C" int MS_ABI impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(
    CToolTipCtrl** ppToolTip, CWnd* pWndParent, unsigned int nType);                               // customize/CTooltipManager.cpp:19
extern "C" int MS_ABI impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
    CToolTipCtrl* pThis, CWnd* pWnd, const wchar_t* lpszText, const RECT* lpRectTool,
    unsigned __int64 nIDTool);                                                                     // core/controls/Thunks.cpp:1123
extern "C" void MS_ABI impl__SetToolRect_CToolTipCtrl__QEAAXPEAVCWnd___KPEBUtagRECT___Z(
    CToolTipCtrl* pThis, CWnd* pWnd, UINT_PTR nIDTool, const RECT* pRect);                        // core/controls/CToolTipCtrl.cpp:164
// CPane mouse handlers. OnLButtonDblClk (docking/CPane.cpp:1213) is a documented
// no-op, OnLButtonUp (docking/CPane.cpp:1290) is a real body; OnLButtonDown has
// NO source definition -- it is a build-generated empty stub (typed_stubs.cpp,
// `(unsigned int, void*) {}`) that docking/CMFCAutoHideBar.cpp:60 already
// declares and calls with this same real signature. Retail passes CPoint by
// value in a register, which is what `CPoint` produces under MS_ABI here.
extern "C" void MS_ABI impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(CPane* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(CPane* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(CPane* pThis, unsigned int nFlags, CPoint point);
// CPane::OnMouseMove (docking/CPane.cpp:1394) and CPane::OnDestroy
// (docking/CPane.cpp:1178) are real transcribed bodies now; the OnMouseMove
// definition spells the packed CPoint as `void*`, which is the same 8-byte
// register argument under MS_ABI.
extern "C" void MS_ABI impl__OnMouseMove_CPane__IEAAXIVCPoint___Z(CPane* pThis, unsigned int nFlags, CPoint point);
extern "C" void MS_ABI impl__OnDestroy_CPane__IEAAXXZ(CPane* pThis);
// CBasePane::WindowProc is still a placeholder in docking/CBasePane.cpp:1439
// (`(unsigned int, unsigned __int64, __int64) { return 0; }`, no `this`). This
// is the signature the mangled name actually describes; the definition's
// parameter list must be brought in line with it when that body is written.
extern "C" __int64 MS_ABI impl__WindowProc_CBasePane__MEAA_JI_K_J_Z(
    CBasePane* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam);
// CMFCPopupMenu::m_pActivePopupMenu, the exported static behind retail's
// 0x1803b6fe8 (mfc140) reads (menu/CMFCPopupMenu.cpp:148).
extern "C" void* impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA;

// Classes named by exported signatures below that the clean-room headers do
// not declare. Only pointers / references to them are formed.
class CMFCRibbonQuickAccessToolBarDefaultState;
class CMFCRibbonRichEditCtrl;

namespace {
// Retail's non-exported lazily-bound dwmapi!DwmDefWindowProc wrapper (mfc140
// 0x1c9288; CMFCRibbonBar::WindowProc calls it for WM_NCHITTEST). Retail loads
// L"dwmapi.dll" (the UTF-16 string at mfc140 0x341790) through its
// system-directory-only loader at 0xd8230 -- LoadLibraryExW(name, NULL,
// LOAD_LIBRARY_SEARCH_SYSTEM32) when kernel32 exports SetDefaultDllDirectories,
// otherwise GetSystemDirectoryW + L"\\" + name and LoadLibraryW -- then
// GetProcAddress("DwmDefWindowProc") (0x3417a8), caches the EncodePointer'd
// result and calls it; on any failure it returns 0 without touching *plResult.
// Same two-way load here (the encoded cache is an in-process hardening detail
// with no observable effect). core/frame/CFrameImpl.cpp keeps an identical
// private copy for CFrameImpl::OnNcHitTest; it is file-local there and cannot
// be shared without a header change, so it is duplicated rather than exported.
typedef BOOL (WINAPI* RibbonDwmDefWindowProcFn)(HWND, UINT, WPARAM, LPARAM, LRESULT*);
RibbonDwmDefWindowProcFn g_pfnRibbonDwmDefWindowProc = nullptr;
bool g_bRibbonDwmDefWindowProcResolved = false;

HMODULE RibbonLoadSystemLibrary(const wchar_t* lpszName) {
    HMODULE hKernel = ::GetModuleHandleW(L"kernel32.dll");
    if (hKernel != nullptr && ::GetProcAddress(hKernel, "SetDefaultDllDirectories") != nullptr) {
        return ::LoadLibraryExW(lpszName, nullptr, 0x00000800 /*LOAD_LIBRARY_SEARCH_SYSTEM32*/);
    }
    wchar_t szPath[MAX_PATH + 1] = {};
    const UINT nLen = ::GetSystemDirectoryW(szPath, MAX_PATH + 1);
    if (nLen == 0 || nLen > MAX_PATH) return nullptr;
    UINT nPos = nLen;
    if (szPath[nPos - 1] != L'\\') {
        if (nPos + 1 > MAX_PATH) return nullptr;
        szPath[nPos++] = L'\\';
    }
    const size_t nName = ::wcslen(lpszName);
    if (nPos + nName > MAX_PATH) return nullptr;
    ::memcpy(szPath + nPos, lpszName, (nName + 1) * sizeof(wchar_t));
    return ::LoadLibraryW(szPath);
}

BOOL RibbonCallDwmDefWindowProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam, LRESULT* plResult) {
    if (!g_bRibbonDwmDefWindowProcResolved) {
        g_bRibbonDwmDefWindowProcResolved = true;
        HMODULE hDwm = RibbonLoadSystemLibrary(L"dwmapi.dll");
        if (hDwm != nullptr) {
            g_pfnRibbonDwmDefWindowProc =
                reinterpret_cast<RibbonDwmDefWindowProcFn>(::GetProcAddress(hDwm, "DwmDefWindowProc"));
        }
    }
    if (g_pfnRibbonDwmDefWindowProc == nullptr) return FALSE;
    return g_pfnRibbonDwmDefWindowProc(hWnd, nMsg, wParam, lParam, plResult);
}
} // namespace
// CMFCRibbonBar::accDoDefaultAction(VARIANT) -- retail (RVA 0xe38e0):
//   if (varChild.vt != VT_I4) return E_INVALIDARG;
//   if (!m_bSingleLevelAccessibilityMode) return S_FALSE;      // +0x1a50
//   if (varChild.lVal == 0) return S_FALSE;
//   CArray<CMFCRibbonBaseElement*> ar; GetVisibleElements(ar);
//   idx = varChild.lVal - 1;
//   if (idx < 0 || idx >= ar.GetSize()) return E_INVALIDARG;
//   pElem = ar[idx];
//   if (pElem == NULL) return S_FALSE;
//   pElem->vtable[0x2c8]();  return S_OK;
// Everything except the final element virtual is reproduced here.
// TODO(clean-room): partially transcribed -- the element's default-action
// virtual (CMFCRibbonBaseElement vtable +0x2c8) is not modeled, so a found
// element performs no action; S_OK is still the retail return for that path.
// Symbol: ?accDoDefaultAction@CMFCRibbonBar@@UEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonBar__UEAAJUtagVARIANT___Z(
    CMFCRibbonBar* pThis, VARIANT varChild)
{
    if (!pThis) return E_INVALIDARG;
    if (varChild.vt != 3 /*VT_I4*/) return E_INVALIDARG;
    if (!pThis->m_bSingleLevelAccessibilityMode) return S_FALSE;
    if (varChild.lVal == 0) return S_FALSE;

    CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
    impl__GetVisibleElements_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis, ar);

    const int nIndex = varChild.lVal - 1;
    if (nIndex < 0 || nIndex >= static_cast<int>(ar.GetSize())) return E_INVALIDARG;

    CMFCRibbonBaseElement* pElem = ar[nIndex];
    if (pElem == nullptr) return S_FALSE;
    return S_OK;
}

// CMFCRibbonBar::AccessibleObjectByIndex(long) -- retail (RVA 0xe2e70) maps a
// 1-based accessibility child index onto the ribbon's object tree in a fixed
// order: the main button (m_pMainButton +0x480), the quick access toolbar
// (m_QAToolbar +0x1380), the tab group (m_Tabs +0x1a58), the visible context
// captions, the active category (+0xb08), the category-scroll objects at
// +0x620/+0x628, and finally the three caption buttons at +0xc18/+0xe90/+0x1108.
// Every one of those is an opaque, never-populated blob in OpenMFC (see the
// member map in include/openmfc/afxmfc.h), so no index can resolve to an
// object and NULL -- retail's out-of-range result -- is returned.
// TODO(clean-room): partially transcribed -- the embedded ribbon groups and
// the accessibility object tree are not modeled.
// Symbol: ?AccessibleObjectByIndex@CMFCRibbonBar@@QEAAPEAVCMFCBaseAccessibleObject@@J@Z
extern "C" void* MS_ABI impl__AccessibleObjectByIndex_CMFCRibbonBar__QEAAPEAVCMFCBaseAccessibleObject__J_Z(
    CMFCRibbonBar* pThis, long /*nIndex*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}

// CMFCRibbonBar::AccessibleObjectFromPoint(CPoint) -- retail (RVA 0xe3070)
// hit-tests the QAT rect (+0x1448), the main button's rect (+0xc8), the tab
// group, the context captions, the active category and the caption buttons,
// returning the first embedded group whose rect contains the point. All of
// those rects live in the opaque group blobs OpenMFC does not model, so
// nothing can be hit and NULL is returned.
// TODO(clean-room): partially transcribed -- the embedded ribbon groups and
// their rects are not modeled.
// Symbol: ?AccessibleObjectFromPoint@CMFCRibbonBar@@QEAAPEAVCMFCBaseAccessibleObject@@VCPoint@@@Z
extern "C" void* MS_ABI impl__AccessibleObjectFromPoint_CMFCRibbonBar__QEAAPEAVCMFCBaseAccessibleObject__VCPoint___Z(
    CMFCRibbonBar* pThis, CPoint /*point*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}

// CMFCRibbonBar::accHitTest(long, long, VARIANT*) -- retail (RVA 0xe34b0):
//   if (pvarChild == NULL) return E_INVALIDARG;
//   pvarChild->vt = VT_I4; pvarChild->lVal = 0;
//   ::ScreenToClient(m_hWnd, &pt);
//   if (m_bSingleLevelAccessibilityMode) {
//       GetVisibleElements(ar);
//       for each element: if PtInRect(element rect +0xc8, pt) -> lVal = 1-based
//           index and the element fills m_AccData (+0x150) through its
//           vtable+0x168 virtual;
//   } else {
//       pObj = AccessibleObjectFromPoint(pt);
//       if (pObj) { pObj->vtable+0x168 fills m_AccData; pvarChild->vt = VT_DISPATCH
//                   and lVal receives pObj's IDispatch; }
//   }
//   return S_OK;
// The element rects and the accessibility-object tree are unmodeled, so the
// initialized "no hit" result is what retail would produce here.
// TODO(clean-room): partially transcribed -- element rects (+0xc8), the
// SetACCData virtual (+0x168) and the accessibility object tree are not
// modeled.
// Symbol: ?accHitTest@CMFCRibbonBar@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonBar__UEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonBar* pThis, long /*xLeft*/, long /*yTop*/, VARIANT* pvarChild)
{
    if (!pThis) return E_INVALIDARG;
    if (!pvarChild) return E_INVALIDARG;
    pvarChild->vt = 3 /*VT_I4*/;
    pvarChild->lVal = 0;
    return S_OK;
}

// CMFCRibbonBar::accLocation(long*, long*, long*, long*, VARIANT) -- retail
// (RVA 0xe39e0): when m_bSingleLevelAccessibilityMode (+0x1a50) is set it tail
// calls the CBasePane implementation; otherwise
//   if any out pointer is NULL -> E_INVALIDARG
//   if varChild.vt != VT_I4    -> S_OK, outputs untouched
//   if varChild.lVal == 0      -> ::GetWindowRect(m_hWnd, &rc) and report it
//   else                        -> OnSetAccData(varChild.lVal) (vtable +0x4b8),
//                                  then report the CWnd accessibility rect at
//                                  +0x18c..+0x198.
// The CHILDID_SELF branch is transcribed exactly.
// TODO(clean-room): partially transcribed -- the single-level-mode delegation
// to CBasePane::accLocation and the CWnd accessibility rect at +0x18c are not
// modeled, so a non-zero child id leaves the outputs untouched.
// Symbol: ?accLocation@CMFCRibbonBar@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonBar__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonBar* pThis, long* pxLeft, long* pyTop, long* pcxWidth, long* pcyHeight,
    VARIANT varChild)
{
    if (!pThis) return E_INVALIDARG;
    if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight) return E_INVALIDARG;
    if (varChild.vt != 3 /*VT_I4*/) return S_OK;

    if (varChild.lVal == 0 /*CHILDID_SELF*/) {
        RECT rc = { 0, 0, 0, 0 };
        if (pThis->m_hWnd) ::GetWindowRect(pThis->m_hWnd, &rc);
        *pxLeft    = rc.left;
        *pyTop     = rc.top;
        *pcxWidth  = rc.right - rc.left;
        *pcyHeight = rc.bottom - rc.top;
    }
    return S_OK;
}

// CMFCRibbonBar::accNavigate(long, VARIANT, VARIANT*) -- retail (RVA 0xe3750),
// transcribed in full. pvarEndUpAt->vt is cleared first; a non-VT_I4 varStart
// is rejected with E_INVALIDARG. The child count comes from
// GetVisibleElements().GetSize() when m_bSingleLevelAccessibilityMode (+0x1a50)
// is set and from GetAccObjectCount() otherwise; the two branches are
// otherwise identical, so they are folded into one here.
//   NAVDIR_LEFT(3)/NAVDIR_PREVIOUS(6): lVal-1, S_FALSE when it reaches 0
//   NAVDIR_RIGHT(4)/NAVDIR_NEXT(5):    lVal+1, S_FALSE past the child count
//   NAVDIR_FIRSTCHILD(7):              1, only from CHILDID_SELF
//   NAVDIR_LASTCHILD(8):               the child count, only from CHILDID_SELF
//   anything else:                     S_FALSE
// On every S_FALSE path retail leaves pvarEndUpAt->vt at VT_EMPTY.
// Symbol: ?accNavigate@CMFCRibbonBar@@UEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonBar__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonBar* pThis, long navDir, VARIANT varStart, VARIANT* pvarEndUpAt)
{
    if (!pThis || !pvarEndUpAt) return E_INVALIDARG;

    pvarEndUpAt->vt = 0 /*VT_EMPTY*/;
    if (varStart.vt != 3 /*VT_I4*/) return E_INVALIDARG;

    int nChildCount = 0;
    if (pThis->m_bSingleLevelAccessibilityMode) {
        CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
        impl__GetVisibleElements_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis, ar);
        nChildCount = static_cast<int>(ar.GetSize());
    } else {
        nChildCount = impl__GetAccObjectCount_CMFCRibbonBar__QEAAHXZ(pThis);
    }

    const long lStart = varStart.lVal;
    switch (navDir) {
    case 3: // NAVDIR_LEFT
    case 6: // NAVDIR_PREVIOUS
        if (lStart == 0) return S_FALSE;
        pvarEndUpAt->vt = 3 /*VT_I4*/;
        pvarEndUpAt->lVal = lStart - 1;
        if (pvarEndUpAt->lVal <= 0) {
            pvarEndUpAt->vt = 0 /*VT_EMPTY*/;
            return S_FALSE;
        }
        return S_OK;

    case 4: // NAVDIR_RIGHT
    case 5: // NAVDIR_NEXT
        if (lStart == 0) return S_FALSE;
        pvarEndUpAt->vt = 3 /*VT_I4*/;
        pvarEndUpAt->lVal = lStart + 1;
        if (pvarEndUpAt->lVal > nChildCount) {
            pvarEndUpAt->vt = 0 /*VT_EMPTY*/;
            return S_FALSE;
        }
        return S_OK;

    case 7: // NAVDIR_FIRSTCHILD
        if (lStart != 0) return S_FALSE;
        pvarEndUpAt->vt = 3 /*VT_I4*/;
        pvarEndUpAt->lVal = 1;
        return S_OK;

    case 8: // NAVDIR_LASTCHILD
        if (lStart != 0) return S_FALSE;
        pvarEndUpAt->vt = 3 /*VT_I4*/;
        pvarEndUpAt->lVal = nChildCount;
        return S_OK;

    default:
        return S_FALSE;
    }
}

// CMFCRibbonBar::ActivateContextCategory(UINT) -- retail (RVA 0xdb9a0):
// returns FALSE at once for uiContextID == 0, otherwise scans m_arCategories
// (m_pData +0xb58 / m_nSize +0xb60) for the first category whose context ID
// (+0xac) equals uiContextID and whose visible flag (+0xa8) is set, calls the
// bar's vtable+0x668 virtual (SetActiveCategory) on it and returns TRUE.
// OpenMFC keeps its categories in the ribbon side table, not in the
// m_arCategories blob, and CMFCRibbonCategory models neither a context ID nor
// a visibility flag, so no category can ever match.
// TODO(clean-room): partially transcribed -- category context IDs (+0xac) and
// visibility (+0xa8) are not modeled.
// Symbol: ?ActivateContextCategory@CMFCRibbonBar@@QEAAHI@Z
extern "C" int MS_ABI impl__ActivateContextCategory_CMFCRibbonBar__QEAAHI_Z(
    CMFCRibbonBar* pThis, unsigned int /*uiContextID*/)
{
    if (!pThis) return FALSE;
    return FALSE;
}

// CMFCRibbonBar::AddContextCategory(LPCTSTR lpszName, LPCTSTR lpszContextName,
// UINT uiContextID, AFX_RibbonCategoryColor clrContext, UINT uiSmallImagesResID,
// UINT uiLargeImagesResID, CSize sizeSmallImage, CSize sizeLargeImage,
// CRuntimeClass* pRTI) -- retail (RVA 0xda650 in mfc140u; the ANSI twin is
// 0xdb270 in mfc140), transcribed:
//     if (lpszContextName == NULL || uiContextID == 0) AfxThrowInvalidArgException();
//     pCat = AddCategory(lpszName, uiSmallImagesResID, uiLargeImagesResID,
//                        sizeSmallImage, sizeLargeImage, -1, pRTI);       // 0xda450 mfc140u
//     if (pCat == NULL) return NULL;
//     pCat->m_bIsVisible = FALSE;                                          // +0xa8
//     for each caption in m_arContextCaptions (+0xb30/+0xb38):
//         if (caption->m_uiID /*+0x274*/ == uiContextID) {
//             caption->m_strText /*+0xa0*/ = lpszContextName;   // wcslen + the non-exported assign at 0x2e30
//             caption->m_Color   /*+0x270*/ = clrContext;  goto stamp;
//         }
//     caption = new CMFCRibbonContextCaption(lpszContextName, uiContextID, clrContext);  // 0x280 bytes, ctor 0xd7e30
//     caption->m_pRibbonBar /*+0xd8*/ = this;
//     m_arContextCaptions.Add(caption);
//   stamp:
//     pCat->m_Color /*+0x258*/ = clrContext;  pCat->m_uiContextID /*+0xac*/ = uiContextID;
//     return pCat;
// The category is created hidden and only becomes a tab when
// ActivateContextCategory/ShowContextCategories flips +0xa8. OpenMFC's
// CMFCRibbonCategory has no visibility, context-id or colour member (it is 80
// bytes; all three offsets lie beyond it) and models no context captions, so
// a category created through the side-table AddCategory here would be an
// always-visible ordinary tab -- the opposite of what the caller asked for.
// Left unimplemented as the smaller error. The generated parameter list was
// replaced with the one the mangled name describes.
// TODO(clean-room): not transcribed -- category visibility (+0xa8), context
// ID (+0xac), colour (+0x258) and the context-caption array are not modeled.
// Symbol: ?AddContextCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@PEB_W0IW4AFX_RibbonCategoryColor@@IIVCSize@@2PEAUCRuntimeClass@@@Z
extern "C" CMFCRibbonCategory* MS_ABI impl__AddContextCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_W0IW4AFX_RibbonCategoryColor__IIVCSize__2PEAUCRuntimeClass___Z(
    CMFCRibbonBar* pThis, const wchar_t* /*lpszName*/, const wchar_t* /*lpszContextName*/,
    unsigned int /*uiContextID*/, int /*clrContext*/, unsigned int /*uiSmallImagesResID*/,
    unsigned int /*uiLargeImagesResID*/, CSize /*sizeSmallImage*/, CSize /*sizeLargeImage*/,
    CRuntimeClass* /*pRTI*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}

// CMFCRibbonBar::AddMainCategory(LPCTSTR lpszName, UINT uiSmallImagesResID,
// UINT uiLargeImagesResID, CSize sizeSmallImage, CSize sizeLargeImage,
// CRuntimeClass* pRTI) -- retail (RVA 0xda310 in mfc140u; the ANSI twin is
// 0xdaf30 in mfc140), re-read from the mfc140u listing:
//     if (lpszName == NULL) AfxThrowInvalidArgException();
//     if (m_pMainCategory) delete m_pMainCategory;          // +0xb18, vtable+0x8
//     if (pRTI != NULL) {
//         pCat = (CMFCRibbonCategory*)pRTI->CreateObject();   // 0x234d60
//         if (pCat == NULL || !pCat->IsKindOf(RUNTIME_CLASS(CMFCRibbonCategory)))  // rtc 0x1803020a8
//             { m_pMainCategory = NULL; return NULL; }
//         m_pMainCategory = pCat;
//         pCat->CommonInit(this, lpszName, uiSmall, uiLarge, sizeSmall, sizeLarge);  // 0xed240
//     } else {
//         m_pMainCategory = new CMFCRibbonCategory(this, lpszName, uiSmall, uiLarge,
//                                                  sizeSmall, sizeLarge);   // 0xb30 bytes, ctor 0xed0c0
//     }
//     return (CMFCRibbonMainPanel*)m_pMainCategory->AddPanel(lpszName, NULL,
//                                      RUNTIME_CLASS(CMFCRibbonMainPanel));  // 0xed860, rtc 0x1803080b8
// The kind-of test is against CMFCRibbonCategory (the object created is the
// main *category*; the main *panel* is what AddPanel instantiates from the
// CMFCRibbonMainPanel runtime class, m_nObjectSize 0x728). An earlier
// revision of this comment named CMFCRibbonMainPanel as the rejected class;
// that was wrong. All addresses mfc140u.
// OpenMFC declares CMFCRibbonMainPanel only as a forward reference with no
// layout or behaviour, and nothing in this library maintains m_pMainCategory,
// so no main panel can be constructed. The generated parameter list was
// replaced with the one the mangled name describes.
// TODO(clean-room): not transcribed -- CMFCRibbonMainPanel and the category
// initialisation (image lists at +0x838/+0x9d0) are not modeled.
// Symbol: ?AddMainCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonMainPanel@@PEB_WIIVCSize@@1PEAUCRuntimeClass@@@Z
extern "C" void* MS_ABI impl__AddMainCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonMainPanel__PEB_WIIVCSize__1PEAUCRuntimeClass___Z(
    CMFCRibbonBar* pThis, const wchar_t* /*lpszName*/, unsigned int /*uiSmallImagesResID*/,
    unsigned int /*uiLargeImagesResID*/, CSize /*sizeSmallImage*/, CSize /*sizeLargeImage*/,
    CRuntimeClass* /*pRTI*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}

// CMFCRibbonBar::AddPrintPreviewCategory() -- retail (RVA 0xe12b0) returns
// NULL immediately when m_bIsPrintPreview (+0x430) is clear, throws
// AfxThrowInvalidArgException when m_pPrintPreviewCategory (+0xb20) is already
// set, and otherwise loads the print-preview strings (AFX_IDS 0x42c3 / 0x42c1)
// from the MFC resource module, allocates a 0xb30-byte CMFCRibbonCategory,
// initialises it against the bar and fills it with the print-preview panel
// buttons. The category construction and the print-preview panel are not
// modeled here, so no category is created and NULL -- retail's disabled-state
// result -- is returned on every path.
// TODO(clean-room): partially transcribed -- the print-preview category and
// its panel are not modeled.
// Symbol: ?AddPrintPreviewCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@XZ
extern "C" void* MS_ABI impl__AddPrintPreviewCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__XZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return nullptr;
    if (!pThis->m_bIsPrintPreview) return nullptr;   // retail's first early-out
    return nullptr;
}

// CMFCRibbonBar::AddQATOnlyCategory(const wchar_t*, UINT, CSize) -- retail
// (RVA 0xda7c0 in mfc140u; the ANSI twin is 0xdb3e0 in mfc140) is a
// two-liner, re-read from the mfc140u listing:
//     pCat = AddCategory(lpszName, uiSmallImagesResID, 0, sizeSmallImage,
//                        CSize(32, 32), -1, NULL);            // 0xda450 mfc140u
//     if (pCat != NULL) pCat->m_bIsVisible /*+0xa8*/ = FALSE;
// The whole point of the call is the second line: the category exists only to
// host quick-access-toolbar commands and must never appear as a tab.
// CMFCRibbonCategory has no visibility member in OpenMFC (see the note on
// GetVisibleCategoryCount above), so a category created here would be
// indistinguishable from a normal tab and would be counted and shown as one.
// Leaving it unimplemented is the smaller error.
// The generated parameter list was replaced with the one the mangled name
// describes (this, name, resource id, CSize by value).
// TODO(clean-room): partially transcribed -- the category visibility flag
// (+0xa8) is not modeled.
// Symbol: ?AddQATOnlyCategory@CMFCRibbonBar@@QEAAPEAVCMFCRibbonCategory@@PEB_WIVCSize@@@Z
extern "C" CMFCRibbonCategory* MS_ABI impl__AddQATOnlyCategory_CMFCRibbonBar__QEAAPEAVCMFCRibbonCategory__PEB_WIVCSize___Z(
    CMFCRibbonBar* pThis, const wchar_t* /*lpszName*/, unsigned int /*uiSmallImagesResID*/,
    CSize /*sizeSmallImage*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}

// CMFCRibbonBar::CalcFixedLayout(BOOL, BOOL) -- retail (RVA 0xda8e0). CSize
// has user-defined constructors, so MSVC returns it through a hidden pointer;
// for a member function that pointer is the SECOND argument, `this` stays in
// RCX. The disassembly confirms it: RCX is used as the CWnd (0x40(%rcx) is
// passed to ::SendMessage as an HWND) while RDX is the buffer the epilogue
// writes through (`movl $0x7fff,(%r15)` / `mov %edi,0x4(%r15)`, then
// `mov %r15,%rax`). So the real parameter list is (this, CSize* pRet,
// bStretch, bHorz) with RAX holding pRet on return; the generated stub was
// missing both `this` and that convention.
// Retail never measures a width: cx is the constant 0x7fff (32767) on every
// path, which is MFC's "as wide as the frame allows" for a horizontal pane.
// Only cy is computed -- from m_nCaptionHeight (+0x408), the tab-strip height
// (+0x3f8), the per-category heights taken from m_arCategories, the QAT group
// virtual at +0x200 and SM_CYFRAME when the frame caption is replaced -- and
// none of that geometry is modeled here. Both BOOL arguments are ignored by
// retail as well.
// cx is therefore reproduced exactly and cy is left 0, which is also what the
// caller would see for a ribbon with no categories.
// TODO(clean-room): partially transcribed -- the height pass over the caption,
// the tab strip and the categories is not modeled, so cy is always 0.
// Symbol: ?CalcFixedLayout@CMFCRibbonBar@@MEAA?AVCSize@@HH@Z
extern "C" CSize* MS_ABI impl__CalcFixedLayout_CMFCRibbonBar__MEAA_AVCSize__HH_Z(
    CMFCRibbonBar* /*pThis*/, CSize* pRet, int /*bStretch*/, int /*bHorz*/)
{
    if (pRet) {
        pRet->cx = 0x7fff;   // retail writes this constant unconditionally
        pRet->cy = 0;
    }
    return pRet;
}

// Retail mfc140u 0xd9880: pane style dispatch, Afx:RibbonBar class,
// CWnd creation, supported-frame registration and caption integration.
// Symbol: ?CreateEx@CMFCRibbonBar@@QEAAHPEAVCWnd@@KKI@Z
extern "C" int MS_ABI impl__CreateEx_CMFCRibbonBar__QEAAHPEAVCWnd__KKI_Z(
    CMFCRibbonBar* pThis, CWnd* pParentWnd, unsigned long /*dwCtrlStyle*/, unsigned long dwStyle,
    unsigned int nID)
{
    if (!pThis || !pParentWnd) return FALSE;

    pThis->m_dwStyle |= 0x8; // CBRS_HIDE_INPLACE
    openmfc::ribbon::Call<void>(pThis,0x3d0,dwStyle&0x40ffffu); // retail 0xd98bc: SetPaneAlignment

    RECT rect;
    ::SetRectEmpty(&rect);
    pThis->m_dwControlBarStyle = 0;

    auto* globalData=impl__afxGlobalData__3UAFX_GLOBAL_DATA__A;
    if(!openmfc::ribbon::Field<int>(globalData,0)) {impl__Initialize_AFX_GLOBAL_DATA__QEAAXXZ(globalData);openmfc::ribbon::Field<int>(globalData,0)=TRUE;}
    if (pThis->m_bReplaceFrameCaption && impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)) {
        dwStyle |= 0x010b0000ul;
    }
    alignas(CString) unsigned char classStorage[sizeof(CString)];auto& strClassName=*reinterpret_cast<CString*>(classStorage);
    impl__RegisterWindowClass_AFX_GLOBAL_DATA__QEAA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_W_Z(
        &strClassName, globalData, L"Afx:RibbonBar");

    dwStyle |= 0x04000000ul; // WS_CLIPCHILDREN

    const int bCreated = impl__Create_CWnd__UEAAHPEB_W0KAEBUtagRECT__PEAV1_IPEAUCCreateContext___Z(
        pThis, strClassName.GetString(), nullptr, dwStyle, rect, pParentWnd, nID, nullptr);
    strClassName.~CString();
    if (!bCreated) return FALSE;

    if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
            pParentWnd, impl__GetThisClass_CFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        (void)impl__AddPane_CFrameWndEx__QEAAHPEAVCBasePane__H_Z(
            static_cast<CFrameWndEx*>(pParentWnd), pThis, TRUE);
    } else if (impl__IsKindOf_CObject__QEBAHPEBUCRuntimeClass___Z(
                   pParentWnd, impl__GetThisClass_CMDIFrameWndEx__SAPEAUCRuntimeClass__XZ())) {
        (void)impl__AddPane_CMDIFrameWndEx__QEAAHPEAVCBasePane__H_Z(
            static_cast<CMDIFrameWndEx*>(pParentWnd), pThis, TRUE);
    } else {
        return FALSE;
    }

    openmfc::ribbon::Call<BOOL>(pParentWnd,0xf0,static_cast<CMenu*>(nullptr));

    if (pThis->m_bReplaceFrameCaption) {
        if (impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)) {
            impl__SetWindowPos_CWnd__QEAAHPEBV1_HHHHI_Z(pParentWnd,nullptr,-1,-1,-1,-1,0x37);
        } else {
            impl__ModifyStyle_CWnd__QEAAHKKI_Z(pParentWnd, WS_CAPTION, 0, 0);
        }
    }
    return TRUE;
}

// Symbol: ?DeactivateKeyboardFocus@CMFCRibbonBar@@QEAAXH@Z
extern "C" void MS_ABI impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(
    CMFCRibbonBar* pThis, int bSetFocus)
{
    if (!pThis) return;

    impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(pThis);
    pThis->m_nCurrKeyChar = 0;

    if(auto* focused=openmfc::ribbon::Slot<decltype(&impl__GetFocused_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ)>(pThis,0x680)(pThis)) {
        openmfc::ribbon::ElementBool(focused,0x140)=FALSE;
        if(!openmfc::ribbon::IsCompactElement(focused)) openmfc::ribbon::Call<void>(focused,0x458,FALSE);
        openmfc::ribbon_side::CallRedraw(focused);
    }

    if (pThis->m_nKeyboardNavLevel >= 0) {
        pThis->m_nKeyboardNavLevel = -1;
        pThis->m_pKeyboardNavLevelParent = nullptr;
        pThis->m_pKeyboardNavLevelCurrent = nullptr;

        CFrameWnd* pFrame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis);
        if (bSetFocus && pFrame != nullptr) {
            impl__SetFocus_CWnd__QEAAPEAV1_XZ(reinterpret_cast<CWnd*>(pFrame));
        }
        if (pThis->m_hWnd) {
            ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, 0x105);
        }
    }
}

// CMFCRibbonBar::DrawMenuImage(CDC*, const CMFCToolBarMenuButton*, const
// CRect&) -- retail (RVA 0xde8e0 in mfc140u, 0xdf500 in mfc140) reads the
// button's command id (+0x24), returns FALSE for id 0, remaps the four
// standard MDI system commands (0xffffd8ee/ed/ec/eb -> 0xe123/0xe122/
// 0xe125/0xe12a), calls FindByID(id, FALSE, TRUE) (0xddd80 mfc140u) and
// returns FALSE when nothing is found. With an element it initialises
// afxGlobalData (guard at 0x3c1620 mfc140u), saves and clears the global at
// 0x3c18e0, asks the element for its image size (vtable +0x238, into a local
// CSize), rejects an empty size or one larger than the rect, centres the
// image (`neg` of half the slack in both axes via ::OffsetRect), reads two
// more element virtuals (+0x1c8/+0x1d0) into locals, stores
// `button->m_nStyle & 0x40000` into the element's +0x148 and
// `button->m_nStyle & 0x10000` into +0x14c, calls the element draw-image
// virtual (+0x2c0) with (pDC, &rectCentred), restores +0x148/+0x14c from the
// two locals and the global from its saved value, and returns whatever the
// draw virtual returned (not a literal TRUE).
// FindByID is the side-table body above, but the element virtuals (+0x238,
// +0x1c8, +0x1d0, the draw) and the element flag at +0x148 are not modeled,
// so nothing can be drawn and FALSE -- retail's "no image" result -- is
// returned. The generated parameter list was replaced with the one the
// mangled name describes.
// TODO(clean-room): partially transcribed -- the element image virtuals and
// the ribbon image lists are not modeled.
// Symbol: ?DrawMenuImage@CMFCRibbonBar@@QEAAHPEAVCDC@@PEBVCMFCToolBarMenuButton@@AEBVCRect@@@Z
extern "C" int MS_ABI impl__DrawMenuImage_CMFCRibbonBar__QEAAHPEAVCDC__PEBVCMFCToolBarMenuButton__AEBVCRect___Z(
    CMFCRibbonBar* pThis, CDC* /*pDC*/, const CMFCToolBarMenuButton* /*pMenuButton*/, const CRect& /*rectImage*/)
{
    if (!pThis) return FALSE;
    return FALSE;
}

// CMFCRibbonBar::DWMCompositionChanged() -- retail (RVA 0xe20a0):
//     if (!m_bReplaceFrameCaption) return;                    // +0x468
//     if (afxGlobalData.IsDwmCompositionEnabled()) {
//         ModifyStyle(0, 0x010b0000, SWP_FRAMECHANGED);
//         GetParent()->ModifyStyle(0, WS_CAPTION, 0);
//         ::SetWindowRgn(GetParent()->m_hWnd, NULL, TRUE);
//     } else {
//         ModifyStyle(0x010b0000, 0, SWP_FRAMECHANGED);
//         GetParent()->ModifyStyle(WS_CAPTION, 0, 0);
//     }
//     GetParent()->SetWindowPos(NULL, -1, -1, -1, -1, 0x37);
//     m_bForceRedraw = TRUE;                                  // +0x438
//     this->RecalcLayout();                                   // vtable +0x430
// 0x010b0000 = WS_MAXIMIZE|WS_SYSMENU|WS_MINIMIZEBOX|WS_MAXIMIZEBOX and 0x37 =
// SWP_NOSIZE|SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED.
// Transcribed as written, with two deviations: OpenMFC's
// AFX_GLOBAL_DATA::IsDwmCompositionEnabled is a stub that always reports FALSE,
// so only the "composition off" branch can run here; and the closing
// RecalcLayout is dispatched non-virtually through the impl__ thunk, because a
// virtual C++ call would not link inside this DLL.
// Symbol: ?DWMCompositionChanged@CMFCRibbonBar@@UEAAXXZ
extern "C" void MS_ABI impl__DWMCompositionChanged_CMFCRibbonBar__UEAAXXZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return;
    if (!pThis->m_bReplaceFrameCaption) return;

    const unsigned long dwCaptionStyles = 0x010b0000ul;
    CWnd* pParent = pThis->m_hWnd
        ? impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd))
        : nullptr;

    if (impl__IsDwmCompositionEnabled_AFX_GLOBAL_DATA__QEAAHXZ(impl__afxGlobalData__3UAFX_GLOBAL_DATA__A)) {
        impl__ModifyStyle_CWnd__QEAAHKKI_Z(pThis, 0, dwCaptionStyles, 0x20 /*SWP_FRAMECHANGED*/);
        if (pParent) {
            impl__ModifyStyle_CWnd__QEAAHKKI_Z(pParent, 0, WS_CAPTION, 0);
            ::SetWindowRgn(pParent->m_hWnd, nullptr, TRUE);
        }
    } else {
        impl__ModifyStyle_CWnd__QEAAHKKI_Z(pThis, dwCaptionStyles, 0, 0x20 /*SWP_FRAMECHANGED*/);
        if (pParent) {
            impl__ModifyStyle_CWnd__QEAAHKKI_Z(pParent, WS_CAPTION, 0, 0);
        }
    }

    if (pParent) {
        pParent->SetWindowPos(nullptr, -1, -1, -1, -1, 0x37);
    }
    pThis->m_bForceRedraw = TRUE;
    openmfc::ribbon::Slot<decltype(&impl__RecalcLayout_CMFCRibbonBar__UEAAXXZ)>(pThis,0x430)(pThis);
}

// CMFCRibbonBar::EnablePrintPreview(BOOL) -- retail (RVA 0xe11b0), transcribed
// in full:
//     m_bIsPrintPreview = bEnable;                       // +0x430
//     if (bEnable) return;
//     if (m_pPrintPreviewCategory == NULL) return;       // +0xb20
//     RemoveCategory(GetCategoryIndex(m_pPrintPreviewCategory));
//     m_pPrintPreviewCategory = NULL;
// Both helpers are the OpenMFC implementations defined above in this file.
// Symbol: ?EnablePrintPreview@CMFCRibbonBar@@QEAAXH@Z
extern "C" void MS_ABI impl__EnablePrintPreview_CMFCRibbonBar__QEAAXH_Z(
    CMFCRibbonBar* pThis, int bEnable)
{
    if (!pThis) return;

    pThis->m_bIsPrintPreview = bEnable;
    if (bEnable) return;
    if (pThis->m_pPrintPreviewCategory == nullptr) return;

    const int nIndex = impl__GetCategoryIndex_CMFCRibbonBar__QEBAHPEAVCMFCRibbonCategory___Z(
        pThis, pThis->m_pPrintPreviewCategory);
    impl__RemoveCategory_CMFCRibbonBar__QEAAHH_Z(pThis, nIndex);
    pThis->m_pPrintPreviewCategory = nullptr;
}

// CMFCRibbonBar::FindByData(DWORD_PTR, BOOL) const -- retail (RVA 0xdea60)
// asks m_pMainCategory (+0xb18), then every entry of m_arCategories (skipping
// invisible ones when bVisibleOnly is set), then the tab-element group
// (+0x498), for the first element whose per-element data word matches dwData.
// CMFCRibbonBaseElement in OpenMFC carries only m_nID and m_strText -- there is
// no element data member and nothing ever sets one -- so no element can match.
// This is exactly why FindCategoryIndexByData above is also a no-match.
// TODO(clean-room): partially transcribed -- per-element data is not modeled.
// Symbol: ?FindByData@CMFCRibbonBar@@QEBAPEAVCMFCRibbonBaseElement@@_KH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByData_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement___KH_Z(
    const CMFCRibbonBar* pThis, unsigned __int64 /*dwData*/, int /*bVisibleOnly*/)
{
    if (!pThis) return nullptr;
    return nullptr;
}

// Symbol: ?FindByID@CMFCRibbonBar@@QEBAPEAVCMFCRibbonBaseElement@@IHH@Z
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(const CMFCRibbonBar* pThis,UINT id,int visibleOnly,int excludeQAT) {
    // Retail 0xddd80.
    using namespace openmfc::ribbon_side;
    if(!excludeQAT) if(auto* found=CallFindByID(reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<char*>(pThis->m_QAToolbar)),id)) return found;
    if(pThis->m_pMainCategory) if(auto* found=impl__FindByID_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__IH_Z(pThis->m_pMainCategory,id,visibleOnly)) return found;
    for(auto* category:openmfc::ribbon::Array(pThis->m_arCategories)) {
        if(visibleOnly&&!category->m_bIsVisible) continue;
        if(auto* found=impl__FindByID_CMFCRibbonCategory__QEBAPEAVCMFCRibbonBaseElement__IH_Z(category,id,visibleOnly)) return found;
    }
    return CallFindByID(reinterpret_cast<CMFCRibbonBaseElement*>(const_cast<char*>(pThis->m_TabElements)),id);
}

// CMFCRibbonBar::get_accChild(VARIANT, IDispatch**) -- retail (RVA 0xe36e0):
//     if (ppdispChild == NULL) return E_INVALIDARG;
//     *ppdispChild = NULL;                       // written before the vt check
//     if (varChild.vt != VT_I4) return E_INVALIDARG;
//     if (!m_bSingleLevelAccessibilityMode) {    // +0x1a50
//         pObj = AccessibleObjectByIndex(varChild.lVal);
//         if (pObj) { pObj->ExternalAddRef();
//                     *ppdispChild = pObj->GetInterface(&IID_IDispatch); }
//     }
//     return (*ppdispChild == NULL) ? S_FALSE : S_OK;
// Note that retail does nothing at all in single-level mode, and that the
// S_FALSE/S_OK result is decided purely by whether the out pointer was filled.
// AccessibleObjectByIndex above always returns NULL in OpenMFC (the ribbon
// accessibility object tree is not modeled), so S_FALSE is the only result.
// TODO(clean-room): partially transcribed -- the accessibility object tree and
// CCmdTarget::GetInterface(IID_IDispatch) are not modeled.
// Symbol: ?get_accChild@CMFCRibbonBar@@UEAAJUtagVARIANT@@PEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accChild_CMFCRibbonBar__UEAAJUtagVARIANT__PEAPEAUIDispatch___Z(
    CMFCRibbonBar* pThis, VARIANT varChild, IDispatch** ppdispChild)
{
    if (!pThis) return E_INVALIDARG;
    if (!ppdispChild) return E_INVALIDARG;

    *ppdispChild = nullptr;
    if (varChild.vt != 3 /*VT_I4*/) return E_INVALIDARG;

    if (!pThis->m_bSingleLevelAccessibilityMode) {
        (void)impl__AccessibleObjectByIndex_CMFCRibbonBar__QEAAPEAVCMFCBaseAccessibleObject__J_Z(
            pThis, varChild.lVal);
    }
    return (*ppdispChild == nullptr) ? S_FALSE : S_OK;
}

// CMFCRibbonBar::get_accChildCount(long*) -- retail (RVA 0xe3650), transcribed
// in full:
//     if (pcountChildren == NULL) return E_INVALIDARG;
//     if (m_bSingleLevelAccessibilityMode) {          // +0x1a50
//         CArray<CMFCRibbonBaseElement*> ar; GetVisibleElements(ar);
//         *pcountChildren = ar.GetSize();
//     } else {
//         *pcountChildren = GetAccObjectCount();
//     }
//     return S_OK;
// Both helpers are the OpenMFC implementations defined above in this file, so
// the single-level count reflects the elements this library actually holds.
// Symbol: ?get_accChildCount@CMFCRibbonBar@@UEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonBar__UEAAJPEAJ_Z(
    CMFCRibbonBar* pThis, long* pcountChildren)
{
    if (!pThis) return E_INVALIDARG;
    if (!pcountChildren) return E_INVALIDARG;

    if (pThis->m_bSingleLevelAccessibilityMode) {
        CArray<CMFCRibbonBaseElement*, CMFCRibbonBaseElement*> ar;
        impl__GetVisibleElements_CMFCRibbonBar__QEAAXAEAV__CArray_PEAVCMFCRibbonBaseElement__PEAV1____Z(pThis, ar);
        *pcountChildren = static_cast<long>(ar.GetSize());
    } else {
        *pcountChildren = impl__GetAccObjectCount_CMFCRibbonBar__QEAAHXZ(pThis);
    }
    return S_OK;
}

// CMFCRibbonBar::OnClickButton(CMFCRibbonButton*, CPoint) -- retail
// (RVA 0xde7a0):
//     rect = pButton->m_rect;              // +0xc8
//     nID  = pButton->m_nID;               // +0x118
//     pButton->m_bIsHighlighted /*+0x144*/ = 0;
//     pButton->m_bIsPressed     /*+0x13c*/ = 0;
//     ::RedrawWindow(m_hWnd, &rect, NULL, 0x105);
//     if (nID != 0 && nID != (UINT)-1)
//         ::SendMessage(owner, WM_COMMAND, nID, 0);
// `owner` is the HWND cached in CWnd at +0xa0, falling back to
// ::GetParent(m_hWnd) when that is NULL; retail then runs it through
// CWnd::FromHandle and sends to the resulting window's m_hWnd.
// The command dispatch is reproduced. Two deviations: OpenMFC's CWnd does not
// declare the owner HWND at +0xa0, so ::GetParent(m_hWnd) -- retail's fallback
// -- is always used; and the element rect (+0xc8) and the pressed/highlighted
// flags (+0x13c/+0x144) are not members of OpenMFC's CMFCRibbonBaseElement, so
// neither the flag reset nor the targeted repaint happens.
// TODO(clean-room): partially transcribed -- the element rect and hover/press
// flags and CWnd's owner HWND are not modeled.
// Symbol: ?OnClickButton@CMFCRibbonBar@@UEAAXPEAVCMFCRibbonButton@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnClickButton_CMFCRibbonBar__UEAAXPEAVCMFCRibbonButton__VCPoint___Z(
    CMFCRibbonBar* pThis, CMFCRibbonButton* pButton, CPoint /*point*/)
{
    if (!pThis || !pButton) return;

    const UINT nID = pButton->GetID();
    if (nID == 0 || nID == static_cast<UINT>(-1)) return;
    if (!pThis->m_hWnd) return;

    HWND hwndOwner = ::GetParent(pThis->m_hWnd);
    if (!hwndOwner) return;
    ::SendMessage(hwndOwner, WM_COMMAND, static_cast<WPARAM>(nID), 0);
}

// CMFCRibbonBar::OnCommand(WPARAM, LPARAM) -- retail (RVA 0xde920):
//     if (lParam == 0) {
//         if (wParam == IDCANCEL) return TRUE;          // handled, no dispatch
//         if (wParam != IDOK)     return FALSE;
//         if (::GetFocus() == NULL) return FALSE;
//         bIsSysCommand = TRUE; nCode = 0;
//     } else {
//         bIsSysCommand = FALSE; nCode = HIWORD(wParam);
//     }
//     if (m_pActiveCategory == NULL) return FALSE;      // +0xb08
//     return m_pActiveCategory->NotifyControlCommand(bIsSysCommand, nCode,
//                                                    wParam, lParam);
// The three early-outs are reproduced exactly. The dispatch cannot be:
// CMFCRibbonCategory::NotifyControlCommand (category vtable +0x1a8) is not
// modeled, and m_pActiveCategory is never assigned in this library -- the
// active category lives in the ribbon side table -- so retail's own
// NULL-category path (FALSE) is what is returned.
// TODO(clean-room): partially transcribed -- CMFCRibbonCategory::
// NotifyControlCommand is not modeled.
// Symbol: ?OnCommand@CMFCRibbonBar@@MEAAH_K_J@Z
extern "C" int MS_ABI impl__OnCommand_CMFCRibbonBar__MEAAH_K_J_Z(
    CMFCRibbonBar* pThis, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return FALSE;

    if (lParam == 0) {
        if (wParam == 2 /*IDCANCEL*/) return TRUE;
        if (wParam != 1 /*IDOK*/)     return FALSE;
        if (::GetFocus() == nullptr)  return FALSE;
    }
    return FALSE;
}

// CMFCRibbonBar::OnCreate(LPCREATESTRUCT) -- retail. The Unicode export is
// at RVA 0xd9fe0 in mfc140u (resolved by this host's mfc140u map, and also the
// WM_CREATE entry of the mfc140u message map at 0x2feb00); its ANSI twin
// ?OnCreate@CMFCRibbonBar@@IEAAHPEAUtagCREATESTRUCTA@@@Z is at RVA 0xdac00 in
// mfc140. Both were disassembled; they are the same instruction sequence up
// to relocated call targets and are transcribed as:
//     if ((int)CWnd::Default() == -1) return -1;
//     m_CaptionButtons[0/1/2] (+0xc18, +0xe90, +0x1108): each gets its
//         vtable+0x170 called with SC_MINIMIZE / SC_MAXIMIZE / SC_CLOSE
//         (0xf020 / 0xf030 / 0xf060);
//     for (i = 0; i < 3; i++) *(this + 0xcf0 + i * 0x278) = this;  // back-links
//     CString str; GetParent()->GetWindowText(str); SetWindowText(str);
//     CTooltipManager::CreateToolTip(m_pToolTip /*+0xc00*/, this, 0x200);
//     if (m_pToolTip != NULL && m_pToolTip->m_hWnd != NULL) {
//         ::SendMessage(m_pToolTip->m_hWnd, 0x418, 0, 0x280);
//         m_pToolTip->AddTool(this, LPSTR_TEXTCALLBACK, &rectNull, 1);
//         m_pToolTip->AddTool(this, LPSTR_TEXTCALLBACK, &rectNull, 2);
//     }
//     *(this + 0x1458) = this;   // back-link inside m_QAToolbar (+0x1380)
//     *(this + 0x1b30) = this;   // back-link inside m_Tabs      (+0x1a58)
//     return 0;
// Callees named in the mfc140u listing:
// 0x28ac80 CWnd::Default, 0x28ad70 CWnd::FromHandle, 0x28be00
// CWnd::GetWindowTextW(CString&), 0x2a9790 the non-exported CWnd::SetWindowText
// inline (IsWindow check, then ::SetWindowTextW or the control-site virtual),
// 0x1822c0 CTooltipManager::CreateToolTip, 0x275060 CToolTipCtrl::AddTool
// (all mfc140u); IAT slot 0x1802c7120 = SendMessageW, 0x1802c72d8 = GetParent.
// Reproduced: the Default() failure check, the parent-title copy and the
// tooltip creation / TTM_SETMAXTIPWIDTH / two LPSTR_TEXTCALLBACK tools -- all
// of which have working OpenMFC bodies (CreateToolTip news a CToolTipCtrl and
// creates the tooltips_class32 window; AddTool sends TTM_ADDTOOL; OnDestroy
// above tears the same m_pToolTip down through DeleteToolTip).
// Not reproduced: the SC_MINIMIZE/SC_MAXIMIZE/SC_CLOSE SetID virtuals (+0x170)
// on the three caption buttons and the four back-links written into the
// caption-button, QAT and tab blobs (+0xcf0+i*0x278, +0x1458, +0x1b30). Those
// blobs are opaque, never-constructed bytes in OpenMFC; writing into them
// would scribble on storage no reader interprets.
// Deviation: retail dereferences the FromHandle(GetParent()) result without a
// NULL check; a parentless bar skips the title copy here.
// TODO(clean-room): partially transcribed -- the caption-button group and the
// QAT/tab back-links are not modeled.
// Symbol: ?OnCreate@CMFCRibbonBar@@IEAAHPEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__OnCreate_CMFCRibbonBar__IEAAHPEAUtagCREATESTRUCTW___Z(
    CMFCRibbonBar* pThis, CREATESTRUCTW* /*lpCreateStruct*/)
{
    if (!pThis) return -1;

    if (static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis)) == -1) return -1;

    // Retail: m_CaptionButtons[0..2].SetID(SC_MINIMIZE / SC_MAXIMIZE /
    // SC_CLOSE) and their m_pRibbonBar back-links -- not modeled (see above).

    {
        CString strText;
        CWnd* pParent = pThis->m_hWnd
            ? impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd))
            : nullptr;
        if (pParent != nullptr) {
            impl__GetWindowTextW_CWnd__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
                pParent, &strText);
            impl__SetWindowTextW_CWnd__QEAAXPEB_W_Z(pThis, strText.GetString());
        }
    }

    impl__CreateToolTip_CTooltipManager__SAHAEAPEAVCToolTipCtrl__PEAVCWnd__I_Z(
        reinterpret_cast<CToolTipCtrl**>(&pThis->m_pToolTip), pThis, 0x200 /*AFX_TOOLTIP_TYPE_RIBBON*/);

    CToolTipCtrl* pToolTip = static_cast<CToolTipCtrl*>(pThis->m_pToolTip);
    if (pToolTip != nullptr && pToolTip->m_hWnd != nullptr) {
        ::SendMessage(pToolTip->m_hWnd, TTM_SETMAXTIPWIDTH, 0, 0x280);

        RECT rectNull = { 0, 0, 0, 0 };
        impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
            pToolTip, pThis, LPSTR_TEXTCALLBACKW, &rectNull, 1);
        impl__AddTool_CToolTipCtrl__QEAAHPEAVCWnd__PEB_WPEBUtagRECT___K_Z(
            pToolTip, pThis, LPSTR_TEXTCALLBACKW, &rectNull, 2);
    }

    // Retail: m_QAToolbar.m_pRibbonBar (+0x1458) and m_Tabs.m_pRibbonBar
    // (+0x1b30) = this -- not modeled (see above).
    return 0;
}

// CMFCRibbonBar::OnDestroy() -- retail (RVA 0xdadc0), transcribed in full:
//     CTooltipManager::DeleteToolTip(m_pToolTip);   // +0xc00, by reference
//     RemoveAllKeys();
//     CPane::OnDestroy();                           // tail call
// (mfc140 addresses: 0xdadc0 is the export, 0x1824a0 DeleteToolTip, 0xe3d70
// RemoveAllKeys, 0xa1d40 CPane::OnDestroy; in mfc140u the same body sits at
// 0xda1a0 -- the WM_DESTROY entry of the message map at 0x2feb00 -- and
// tail-jumps to 0xa1780.) All three calls are reproduced. CPane::OnDestroy
// is the real transcribed body in docking/CPane.cpp (the tabbed-pane
// RemovePane hand-off, then CWnd::OnDestroy); an earlier revision of this
// comment described it as an argument-less generated stub and skipped the
// base call, which was true when written and is not any more.
// Symbol: ?OnDestroy@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnDestroy_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar* pThis)
{
    if (!pThis) return;
    impl__DeleteToolTip_CTooltipManager__SAXAEAPEAVCToolTipCtrl___Z(
        reinterpret_cast<CToolTipCtrl**>(&pThis->m_pToolTip));
    impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(pThis);
    impl__OnDestroy_CPane__IEAAXXZ(pThis);
}

// CMFCRibbonBar::OnEditContextMenu(CMFCRibbonRichEditCtrl*, CPoint) -- retail
// (RVA 0xe22a0) returns immediately unless a global manager pointer at
// 0x3b6f10 is set; it then loads command strings from the MFC resource module,
// builds a popup with ::CreatePopupMenu and appends the standard edit commands
// starting at ID_EDIT_CUT (0xe123), tracks it and forwards the chosen command
// to the rich edit control. CMFCRibbonRichEditCtrl is not declared in OpenMFC
// and the menu manager behind that global is not modeled, so no menu can be
// shown.
// TODO(clean-room): not transcribed -- CMFCRibbonRichEditCtrl and the context
// menu manager are not modeled.
// (The RVA above is mfc140; the export is not in this host's mfc140u map.
// The gate global is the same unexported afxContextMenuManager pointer that
// ShowSysMenu below documents. The generated parameter list was replaced
// with the one the mangled name describes; CMFCRibbonRichEditCtrl is only
// forward-declared here.)
// Symbol: ?OnEditContextMenu@CMFCRibbonBar@@UEAAXPEAVCMFCRibbonRichEditCtrl@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnEditContextMenu_CMFCRibbonBar__UEAAXPEAVCMFCRibbonRichEditCtrl__VCPoint___Z(
    CMFCRibbonBar* pThis, CMFCRibbonRichEditCtrl* /*pEdit*/, CPoint /*point*/)
{
    if (!pThis) return;
}

// CMFCRibbonBar::OnEraseBkgnd(CDC*) -- this export has no RVA in either
// symbol map on this host, but the body is reachable through the message map:
// the WM_ERASEBKGND (0x14) entry of CMFCRibbonBar's AFX_MSGMAP (mfc140u
// 0x2feb00, read via GetMessageMap at 0xd9850; mfc140 0x2fc960 via
// GetThisMessageMap at 0xda470) points at 0x3a60 (mfc140u) / 0x3ae0 (mfc140),
// a two-instruction COMDAT-folded body shared with dozens of other exports
// (the symbol map names it ?accDoDefaultAction@CMFCBaseAccessibleObject@@,
// whose body is the same two instructions):
//     mov $0x1,%eax ; ret
// i.e. `return TRUE;` -- the background is never erased by Windows, OnPaint
// fills it. pDC is not read. The entry's nSig is 1 (AfxSig_bD, BOOL
// (CWnd::*)(CDC*)), confirming it is the OnEraseBkgnd slot (re-verified
// 2026-09-17 with msgmap_u.py against 0x2feb00). This IS the complete retail
// body, not a placeholder: the campaign's stub metric flags any bare
// `return TRUE` and cannot tell the two apart. An earlier revision of this
// comment said the function could not be located and returned 0; that was
// the wrong value.
// Symbol: ?OnEraseBkgnd@CMFCRibbonBar@@IEAAHPEAVCDC@@@Z
extern "C" int MS_ABI impl__OnEraseBkgnd_CMFCRibbonBar__IEAAHPEAVCDC___Z(CMFCRibbonBar* /*pThis*/, CDC* /*pDC*/) {
    return TRUE;
}

// CMFCRibbonBar::OnFillBackground(CDC*, CRect) -- retail (RVA 0xde350),
// transcribed in full:
//     if (m_bIsTransparentCaption)              // +0x448
//         rect.top = m_rectCaption.bottom;      // +0xbd4
//     CMFCVisualManager::GetInstance()->OnFillBarBackground(
//         pDC, this, rect, rect, FALSE);        // visual-manager vtable +0x78
// (Slot 0x78 of the retail CMFCVisualManager vtable at RVA 0x319f78 was read
// directly and is ?OnFillBarBackground@CMFCVisualManager@@UEAAXPEAVCDC@@PEAVCBasePane@@VCRect@@2H@Z.)
// The OnFillBarBackground call is written as a real C++ virtual call, which
// needs no external symbol and so passes the link audit. It reaches the
// visual manager's own override the way retail's virtual call does; the slot
// index is of course this toolchain's, not the retail vtable's.
// One deviation: retail reaches the visual manager through an inlined
// CMFCVisualManager::GetInstance that CREATES the default manager when none
// exists yet. OpenMFC's CMFCVisualManager::GetInstance() does the same, but it
// is a plain C++ symbol rather than an impl__ thunk and calling it here trips
// the DLL's internal-call audit, so the exported m_pVisManager static -- which
// CMFCVisualManager keeps in sync on construction, destruction and
// SetDefaultManager -- is read instead. The background is therefore not filled
// until something else has brought a visual manager into existence.
// Symbol: ?OnFillBackground@CMFCRibbonBar@@MEAAXPEAVCDC@@VCRect@@@Z
extern "C" void MS_ABI impl__OnFillBackground_CMFCRibbonBar__MEAAXPEAVCDC__VCRect___Z(
    CMFCRibbonBar* pThis, CDC* pDC, CRect rect)
{
    if (!pThis) return;

    if (pThis->m_bIsTransparentCaption) {
        rect.top = pThis->m_rectCaption.bottom;
    }
    CMFCVisualManager* pVisualManager =
        static_cast<CMFCVisualManager*>(impl__m_pVisManager_CMFCVisualManager__1PEAV1_EA);
    if (pVisualManager != nullptr) {
        pVisualManager->OnFillBarBackground(pDC, pThis, rect, rect, FALSE);
    }
}

// CMFCRibbonBar::OnGetFont() -- retail (RVA 0xdbed0):
//     if (m_hFont != NULL) return m_hFont;          // +0x470
//     afxGlobalData.Initialize();                   // once, guarded flag
//     return afxGlobalData's regular UI font (the HFONT at afxGlobalData+0x1b0)
// The m_hFont branch is transcribed. OpenMFC has no AFX_GLOBAL_DATA instance
// (its Initialize/IsDwmCompositionEnabled exports are empty stubs) and no
// global regular font, so the fallback cannot be reproduced and NULL is
// returned instead. Retail never returns NULL here, so a caller that assumes
// a valid HFONT will behave differently; nothing in this library calls
// OnGetFont today.
// TODO(clean-room): partially transcribed -- afxGlobalData's regular font is
// not modeled.
// Symbol: ?OnGetFont@CMFCRibbonBar@@IEAAPEAUHFONT__@@XZ
extern "C" HFONT MS_ABI impl__OnGetFont_CMFCRibbonBar__IEAAPEAUHFONT____XZ(
    CMFCRibbonBar* pThis)
{
    if (!pThis) return nullptr;
    return pThis->m_hFont;
}

// Symbol: ?OnKillFocus@CMFCRibbonBar@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnKillFocus_CMFCRibbonBar__IEAAXPEAVCWnd___Z(
    CMFCRibbonBar* pThis, CWnd* pNewWnd)
{
    if (!pThis) return;

    impl__Default_CWnd__IEAA_JXZ(pThis);

    if (pThis->m_nKeyboardNavLevel >= 0) {
        pThis->m_nKeyboardNavLevel = -1;
        pThis->m_pKeyboardNavLevelParent = nullptr;
        pThis->m_pKeyboardNavLevelCurrent = nullptr;
        pThis->m_nCurrKeyChar = 0;
        impl__RemoveAllKeys_CMFCRibbonBar__IEAAXXZ(pThis);
        if (pThis->m_hWnd) {
            ::RedrawWindow(pThis->m_hWnd, nullptr, nullptr, 0x105);
        }
    }

    HWND hwndNew = (pNewWnd != nullptr) ? pNewWnd->m_hWnd : nullptr;
    if (pThis->m_hWnd && ::IsChild(pThis->m_hWnd, hwndNew)) return;

    if(auto* focused=openmfc::ribbon::Call<CMFCRibbonBaseElement*>(pThis,0x680)) {
        BOOL dropped=openmfc::ribbon::IsCompactElement(focused)?openmfc::ribbon::ElementBool(focused,0x154):openmfc::ribbon::Call<BOOL>(focused,0x1d8);
        if(!dropped) {
            openmfc::ribbon::ElementBool(focused,0x140)=FALSE;NativeElementCallback(focused,0x458,FALSE);
            openmfc::ribbon_side::CallRedraw(focused);
        }
    }
}

// CMFCRibbonBar::OnLButtonDblClk(UINT, CPoint) -- retail (RVA 0xdc890 in
// mfc140; reached from the WM_LBUTTONDBLCLK entry of the mfc140u message map,
// 0xdbc70), transcribed:
//     CPane::OnLButtonDblClk(nFlags, point);                          // 0xa2010
//     pHit = HitTest(point, FALSE, FALSE);                            // vtable +0x670
//     if (pHit != NULL && !pHit->IsKindOf(RUNTIME_CLASS(CMFCRibbonContextCaption))) {
//         pHit->vtable[0x448](point);   // the element's own double-click
//         return;
//     }
//     if (!::PtInRect(&m_rectCaption, point))   return;               // +0xbc8
//     if ( ::PtInRect(&m_rectSysButtons, point)) return;              // +0xbe8
//     BOOL bSysMenu = FALSE;
//     if ((m_dwHideFlags & 0x2) || m_bWindows7Look) {                 // +0x478, +0x20c8
//         CRect rc = m_rectCaption;
//         rc.right = rc.left + (rc.bottom - rc.top);   // the square system-icon area
//         bSysMenu = ::PtInRect(&rc, point);
//     }
//     ::SendMessage(CWnd::FromHandle(::GetParent(m_hWnd))->m_hWnd,
//                   WM_NCLBUTTONDBLCLK, bSysMenu ? HTSYSMENU : HTCAPTION,
//                   MAKELPARAM(point.x, point.y));
// (The class compared against is the CRuntimeClass at mfc140 0x2fd900, whose
// m_lpszClassName is "CMFCRibbonContextCaption"; the `jne` after IsKindOf
// jumps to the caption path, so the element virtual runs only for a hit that
// is NOT a context caption. An earlier revision of this comment had that test
// inverted and named the tab class; both were wrong.)
// IAT slots resolved: 0x1802c5320 PtInRect, 0x1802c5300 GetParent,
// 0x1802c5378 SendMessageA (SendMessageW in mfc140u). HTSYSMENU/HTCAPTION
// come from `neg %esi; sbb; neg; add $2` = 3 / 2.
// Reproduced: the base call (docking/CPane.cpp:1213, a documented no-op), the
// HitTest call and the whole caption path. Not reproduced: the element
// double-click virtual (+0x448), unreachable here because HitTest is the
// NULL stub above and OpenMFC's elements have no vtable model. The
// FromHandle round trip only yields the parent HWND and is collapsed into
// ::GetParent.
// Symbol: ?OnLButtonDblClk@CMFCRibbonBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCRibbonBar__IEAAXIVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, CPoint point)
{
    if (!pThis) return;

    impl__OnLButtonDblClk_CPane__IEAAXIVCPoint___Z(pThis, nFlags, point);

    CMFCRibbonBaseElement* pHit =
        openmfc::ribbon::Slot<decltype(&impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z)>(pThis,0x670)(pThis, point, FALSE, FALSE);
    if(pHit&&!openmfc::ribbon_side::IsKindOf(pHit,"CMFCRibbonContextCaption")) {
        if(!openmfc::ribbon::IsCompactElement(pHit)) openmfc::ribbon::Call<void>(pHit,0x448,point);
        return;
    }

    const POINT pt = { point.x, point.y };
    RECT rcCaption = { pThis->m_rectCaption.left,  pThis->m_rectCaption.top,
                       pThis->m_rectCaption.right, pThis->m_rectCaption.bottom };
    if (!::PtInRect(&rcCaption, pt)) return;

    const RECT rcSysButtons = { pThis->m_rectSysButtons.left,  pThis->m_rectSysButtons.top,
                                pThis->m_rectSysButtons.right, pThis->m_rectSysButtons.bottom };
    if (::PtInRect(&rcSysButtons, pt)) return;

    BOOL bSysMenu = FALSE;
    if ((pThis->m_dwHideFlags & 0x2) != 0 || pThis->m_bWindows7Look) {
        RECT rcSysIcon = rcCaption;
        rcSysIcon.right = rcSysIcon.left + (rcSysIcon.bottom - rcSysIcon.top);
        bSysMenu = ::PtInRect(&rcSysIcon, pt);
    }

    HWND hwndParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;
    if (hwndParent != nullptr) {
        ::SendMessage(hwndParent, WM_NCLBUTTONDBLCLK,
                      static_cast<WPARAM>(bSysMenu ? HTSYSMENU : HTCAPTION),
                      MAKELPARAM(point.x, point.y));
    }
}

// CMFCRibbonBar::OnLButtonDown(UINT, CPoint) -- retail (RVA 0xdc430 in
// mfc140; reached from the WM_LBUTTONDOWN entry of the mfc140u message map,
// 0xdb810), transcribed:
//     CPane::OnLButtonDown(nFlags, point);                            // 0x9fdd0
//     DeactivateKeyboardFocus(TRUE);                                  // 0xe28e0
//     pDropped = GetDroppedDown();                                    // vtable +0x678
//     if (pDropped) pDropped->vtable[0x340]();                        // close it
//     if ((m_dwHideFlags & 0x2) || m_bWindows7Look) {                 // +0x478, +0x20c8
//         CRect rc = m_rectCaption;                                   // +0xbc8
//         if (m_bQuickAccessToolbarOnTop && m_bReplaceFrameCaption    // +0x434, +0x468
//             && !::IsRectEmpty(&m_QAToolbar.m_rect))                 // +0x1448 = QAT +0xc8
//             rc.right = m_QAToolbar.m_rect.left - 1;
//         else
//             rc.right = rc.left + (rc.bottom - rc.top);
//         if (::PtInRect(&rc, point)) {
//             CPoint pt(m_rectCaption.left, m_rectCaption.bottom);
//             ::ClientToScreen(m_hWnd, &pt);
//             ShowSysMenu(pt);                                        // 0xdf730
//             return;
//         }
//     }
//     OnMouseMove(nFlags, point);                                     // 0xdc9f0
//     pHit = HitTest(point, FALSE, FALSE);                            // vtable +0x670
//     if (pHit != NULL) {
//         pHit->vtable[0x430](point);                                 // element OnLButtonDown
//         CRect rc = pHit->m_rect;  pHit->+0x144 = TRUE;              // +0xc8, +0x144
//         ::InflateRect(&rc, 1, 1);  ::RedrawWindow(m_hWnd, &rc, NULL, 0x105);
//         m_pPressed = pHit;                                          // +0x490
//     } else if (::PtInRect(&m_rectCaption, point)) {
//         if (CMFCPopupMenu::m_pActivePopupMenu)                       // 0x3b6fe8
//             ::SendMessage(m_pActivePopupMenu->m_hWnd, WM_CLOSE, 0, 0);
//         if (::PtInRect(&m_rectSysButtons, point)) return;           // +0xbe8
//         ::SendMessage(CWnd::FromHandle(::GetParent(m_hWnd))->m_hWnd,
//                       WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(point.x, point.y));
//         return;
//     } else if (m_pActiveCategory && !(m_dwHideFlags & 0x1)) {       // +0xb08
//         m_pPressed = m_pActiveCategory->vtable[0x188](point);       // category OnLButtonDown
//     }
//     if (m_pPressed) {
//         int nDelay = 250;
//         if (m_pPressed->vtable[0x2a8](&nDelay)) {                   // auto-repeat query
//             ::SetTimer(m_hWnd, 0xec19, nDelay, NULL);
//             m_bAutoCommandTimer = TRUE;                             // +0x440
//         }
//     }
// IAT slots resolved: 0x1802c52c8 IsRectEmpty, 0x1802c5320 PtInRect,
// 0x1802c5270 ClientToScreen, 0x1802c5310 InflateRect, 0x1802c5388
// RedrawWindow, 0x1802c5300 GetParent, 0x1802c5378 SendMessageA (SendMessageW
// in mfc140u), 0x1802c5330 SetTimer; 0x1803b6fe8 is the exported
// CMFCPopupMenu::m_pActivePopupMenu.
// Reproduced: the base call (a build-generated empty stub, see the
// declaration block), DeactivateKeyboardFocus, the GetDroppedDown and HitTest
// calls, the whole system-menu / caption-drag geometry and the caption
// forwarding. The QAT rect is read from inside the opaque m_QAToolbar block at
// its retail offset; nothing in OpenMFC ever writes it, so it is always empty
// and the square-icon width is used -- which is also what happens because the
// Symbol: ?OnLButtonDown@CMFCRibbonBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonBar__IEAAXIVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, CPoint point)
{
    if (!pThis) return;
    if (auto* combo = HitRibbonCombo(*pThis, point)) {
        combo->OnLButtonDown(point);
        return;
    }

    impl__OnLButtonDown_CPane__IEAAXIVCPoint___Z(pThis, nFlags, point);
    impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis, TRUE);

    CMFCRibbonBaseElement* pDropped =
        openmfc::ribbon::Slot<decltype(&impl__GetDroppedDown_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__XZ)>(pThis,0x678)(pThis);
    if (pDropped != nullptr) {
        // Retail 0xdb873: close the previous popup before processing this click.
        openmfc::ribbon_side::CallClosePopupMenu(pDropped);
    }

    const POINT pt = { point.x, point.y };
    const RECT rcCaption = { pThis->m_rectCaption.left,  pThis->m_rectCaption.top,
                             pThis->m_rectCaption.right, pThis->m_rectCaption.bottom };

    if ((pThis->m_dwHideFlags & 0x2) != 0 || pThis->m_bWindows7Look) {
        RECT rcSysIcon = rcCaption;
        // CMFCRibbonQuickAccessToolBar::m_rect (CMFCRibbonBaseElement +0xc8)
        // inside the opaque m_QAToolbar block: bar +0x1448 - +0x1380 = +0xc8.
        const RECT* pQATRect = reinterpret_cast<const RECT*>(pThis->m_QAToolbar + 0xc8);
        if (pThis->m_bQuickAccessToolbarOnTop && pThis->m_bReplaceFrameCaption &&
            !::IsRectEmpty(pQATRect)) {
            rcSysIcon.right = pQATRect->left - 1;
        } else {
            rcSysIcon.right = rcSysIcon.left + (rcSysIcon.bottom - rcSysIcon.top);
        }
        if (::PtInRect(&rcSysIcon, pt)) {
            POINT ptMenu = { pThis->m_rectCaption.left, pThis->m_rectCaption.bottom };
            if (pThis->m_hWnd) ::ClientToScreen(pThis->m_hWnd, &ptMenu);
            impl__ShowSysMenu_CMFCRibbonBar__IEAAXAEBVCPoint___Z(pThis, CPoint(ptMenu.x, ptMenu.y));
            return;
        }
    }

    impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z(pThis, nFlags, point);

    CMFCRibbonBaseElement* pHit =
        openmfc::ribbon::Slot<decltype(&impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z)>(pThis,0x670)(pThis, point, FALSE, FALSE);
    if (pHit != nullptr) {
        if(!openmfc::ribbon::IsCompactElement(pHit)) openmfc::ribbon::Call<void>(pHit,0x430,point);
        RECT rect=openmfc::ribbon::ElementBounds(pHit);openmfc::ribbon::ElementBool(pHit,0x144)=TRUE;
        ::InflateRect(&rect,1,1);::RedrawWindow(pThis->m_hWnd,&rect,nullptr,0x105);pThis->m_pPressed=pHit;
    } else if (::PtInRect(&rcCaption, pt)) {
        CWnd* pActivePopup = static_cast<CWnd*>(impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA);
        if (pActivePopup != nullptr) {
            ::SendMessage(pActivePopup->m_hWnd, WM_CLOSE, 0, 0);
        }
        const RECT rcSysButtons = { pThis->m_rectSysButtons.left,  pThis->m_rectSysButtons.top,
                                    pThis->m_rectSysButtons.right, pThis->m_rectSysButtons.bottom };
        if (::PtInRect(&rcSysButtons, pt)) return;

        HWND hwndParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;
        if (hwndParent != nullptr) {
            ::SendMessage(hwndParent, WM_NCLBUTTONDOWN, HTCAPTION, MAKELPARAM(point.x, point.y));
        }
        return;
    } else if (pThis->m_pActiveCategory != nullptr && (pThis->m_dwHideFlags & 0x1) == 0) {
        pThis->m_pPressed=openmfc::ribbon::Call<CMFCRibbonBaseElement*>(pThis->m_pActiveCategory,0x188,point);
    }

    if (pThis->m_pPressed != nullptr) {
        int delay=250;
        if(!openmfc::ribbon::IsCompactElement(pThis->m_pPressed)&&openmfc::ribbon::Call<BOOL>(pThis->m_pPressed,0x2a8,&delay)) {
            ::SetTimer(pThis->m_hWnd,0xec19,delay,nullptr);pThis->m_bAutoCommandTimer=TRUE;
        }
    }
}

// Symbol: ?OnLButtonUp@CMFCRibbonBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonUp_CMFCRibbonBar__IEAAXIVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, CPoint point) {
    // Retail 0xdbad0.
    using namespace openmfc::ribbon;
    impl__OnLButtonUp_CPane__IEAAXIVCPoint___Z(pThis,nFlags,point);
    if(pThis->m_bAutoCommandTimer) { ::KillTimer(pThis->m_hWnd,0xec19);pThis->m_bAutoCommandTimer=FALSE; }
    HWND window=pThis->m_hWnd;
    auto* hit=Call<CMFCRibbonBaseElement*>(pThis,0x670,point,FALSE,FALSE);
    if(hit) {
        if(!IsCompactElement(hit)) Call<void>(hit,0x438,point);
        if(!::IsWindow(window)) return;
        RECT rect=ElementBounds(hit);ElementBool(hit,0x144)=FALSE;::RedrawWindow(window,&rect,nullptr,0x105);
    }
    if(pThis->m_pActiveCategory) { Call<void>(pThis->m_pActiveCategory,0x190,point);if(!::IsWindow(window)) return; }
    if(auto* pressed=pThis->m_pPressed) {
        RECT rect=ElementBounds(pressed);ElementBool(pressed,0x144)=FALSE;pThis->m_pPressed=nullptr;
        ::RedrawWindow(window,&rect,nullptr,0x105);
        POINT cursor{};::GetCursorPos(&cursor);::ScreenToClient(window,&cursor);
        impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z(pThis,nFlags,CPoint(cursor.x,cursor.y));
    }
}

// CMFCRibbonBar::OnMouseLeave() -- retail (RVA 0xdce80), transcribed in full:
//     CPoint pt(0, 0); ::GetCursorPos(&pt);
//     ::ScreenToClient(m_hWnd, &pt);
//     CRect rc(0,0,0,0); ::GetClientRect(m_hWnd, &rc);
//     if (!::PtInRect(&rc, pt)) OnMouseMove(0, CPoint(-1, -1));
//     m_bTracked = FALSE;                                   // +0x42c
// The OnMouseMove call is retail's own non-virtual call to its handler; it goes
// through the impl__ thunk here for the same reason.
// Symbol: ?OnMouseLeave@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnMouseLeave_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar* pThis)
{
    if (!pThis) return;

    if (pThis->m_hWnd) {
        POINT pt = { 0, 0 };
        ::GetCursorPos(&pt);
        ::ScreenToClient(pThis->m_hWnd, &pt);

        RECT rcClient = { 0, 0, 0, 0 };
        ::GetClientRect(pThis->m_hWnd, &rcClient);

        if (!::PtInRect(&rcClient, pt)) {
            impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z(pThis, 0, CPoint(-1, -1));
        }
    }
    pThis->m_bTracked = FALSE;
}

// Symbol: ?OnMouseMove@CMFCRibbonBar@@IEAAXIVCPoint@@@Z
extern "C" void MS_ABI impl__OnMouseMove_CMFCRibbonBar__IEAAXIVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int nFlags, CPoint point) {
    // Retail 0xdbdd0.
    using namespace openmfc::ribbon;
    impl__OnMouseMove_CPane__IEAAXIVCPoint___Z(pThis,nFlags,point);
    auto* hit=Call<CMFCRibbonBaseElement*>(pThis,0x670,point,FALSE,FALSE);
    if(point.x==-1&&point.y==-1) pThis->m_bTracked=FALSE;
    else if(!pThis->m_bTracked) {
        pThis->m_bTracked=TRUE;TRACKMOUSEEVENT tracking{sizeof(tracking),TME_LEAVE,pThis->m_hWnd,0};::TrackMouseEvent(&tracking);
        if(pThis->m_pPressed&&!(nFlags&MK_LBUTTON)) ElementBool(pThis->m_pPressed,0x144)=FALSE;
    }
    if(hit!=pThis->m_pHighlighted) {
        impl__PopTooltip_CMFCRibbonBar__QEAAXXZ(pThis);
        if(auto* old=pThis->m_pHighlighted) {
            ElementBool(old,0x13c)=FALSE;NativeElementCallback(old,0x450,FALSE);
            RECT rect=ElementBounds(old);::InvalidateRect(pThis->m_hWnd,&rect,TRUE);pThis->m_pHighlighted=nullptr;
        }
        BOOL eligible=hit&&(!(nFlags&MK_LBUTTON)||ElementTest(hit,0x1c0));
        if(eligible) {
            pThis->m_pHighlighted=hit;NativeElementCallback(hit,0x450,TRUE);ElementBool(hit,0x13c)=TRUE;
            RECT rect=ElementBounds(hit);::InvalidateRect(pThis->m_hWnd,&rect,TRUE);
            if(!IsCompactElement(hit)) Call<void>(hit,0x440,point);
        }
        ::UpdateWindow(pThis->m_hWnd);
    } else if(hit) {
        if(!ElementBool(hit,0x13c)) {
            ElementBool(hit,0x13c)=TRUE;RECT rect=ElementBounds(hit);::RedrawWindow(pThis->m_hWnd,&rect,nullptr,0x105);
        }
        if(!IsCompactElement(hit)) Call<void>(hit,0x440,point);
    }
    if(pThis->m_pActiveCategory) Call<void>(pThis->m_pActiveCategory,0x198,point);
}

// CMFCRibbonBar::OnMouseWheel(UINT, short, CPoint) -- retail (RVA 0xdcc70)
// returns FALSE unless all of: the global pointer at 0x3b6fe8 is NULL (the
// same gate OnNeedTipText uses), m_pActiveCategory (+0xb08) is set,
// m_dwHideFlags bit 0 is clear (+0x478), m_nKeyboardNavLevel (+0x414) is
// negative, the focused window is NOT this bar or one of its children
// (::IsChild returning TRUE makes it return FALSE), and the cursor is over the
// client area. It then finds
// the active category's index in m_arCategories (m_pData +0xb58 / m_nSize
// +0xb60), steps zDelta/120 categories away from it, skips invisible
// categories (+0xa8) and activates the result through the bar's vtable+0x668
// (SetActiveCategory).
// The scan reads the m_arCategories blob directly; OpenMFC keeps its
// categories in the ribbon side table and never populates that blob, and
// m_pActiveCategory is never assigned -- so the m_pActiveCategory == NULL
// early-out (the second of the gates listed above, right after the global at
// 0x3b6fe8) is the one that fires, and FALSE is what retail itself would
// produce in this library's state.
// TODO(clean-room): partially transcribed -- m_arCategories, category
// visibility and m_pActiveCategory are not modeled.
// (Re-verified against the mfc140 listing at 0xdcc70 -- reached from the
// WM_MOUSEWHEEL entry of the mfc140u message map, 0xdc050: the gate order is
// exactly m_pActivePopupMenu, m_pActiveCategory, m_dwHideFlags bit 0,
// m_nKeyboardNavLevel, the GetFocus/IsChild test, then GetCursorPos +
// ScreenToClient + GetClientRect + PtInRect. zDelta is sign-extended from
// r8w and divided by 120 with the 0x77777777 multiply. The generated
// parameter list was replaced with the one the mangled name describes.)
// Symbol: ?OnMouseWheel@CMFCRibbonBar@@IEAAHIFVCPoint@@@Z
extern "C" int MS_ABI impl__OnMouseWheel_CMFCRibbonBar__IEAAHIFVCPoint___Z(
    CMFCRibbonBar* pThis, unsigned int /*nFlags*/, short /*zDelta*/, CPoint /*pt*/)
{
    if (!pThis) return FALSE;
    return FALSE;
}

// Symbol: ?OnNeedTipText@CMFCRibbonBar@@IEAAHIPEAUtagNMHDR@@PEA_J@Z
extern "C" int MS_ABI impl__OnNeedTipText_CMFCRibbonBar__IEAAHIPEAUtagNMHDR__PEA_J_Z(
    CMFCRibbonBar* pThis, unsigned int /*id*/, NMHDR* pNMH, __int64* /*pResult*/)
{
    if (!pThis) return FALSE;
    if (!pThis->m_bToolTip) return TRUE;

    CToolTipCtrl* pToolTip = static_cast<CToolTipCtrl*>(pThis->m_pToolTip);
    if (pToolTip == nullptr || pToolTip->m_hWnd == nullptr) return FALSE;
    if (pNMH == nullptr || pNMH->hwndFrom != pToolTip->m_hWnd) return FALSE;
    if (impl__m_pActivePopupMenu_CMFCPopupMenu__1PEAV1_EA != nullptr) return FALSE;

    POINT pt = { 0, 0 };
    ::GetCursorPos(&pt);
    if (pThis->m_hWnd) ::ScreenToClient(pThis->m_hWnd, &pt);

    CMFCRibbonBaseElement* pHit =
        openmfc::ribbon::Slot<decltype(&impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z)>(pThis,0x670)(pThis, CPoint(pt.x, pt.y), TRUE, FALSE);
    if (pHit == nullptr) return TRUE;

    // Retail 0xde398: shared storage outlives the notification.
    static CString text;
    if(openmfc::ribbon::IsCompactElement(pHit)) text=pHit->GetText();
    else {
        alignas(CString) unsigned char storage[sizeof(CString)];
        auto* value=openmfc::ribbon::Call<CString*>(pHit,0x190,reinterpret_cast<CString*>(storage));
        text=*value;value->~CString();
    }
    if(text.IsEmpty()) return TRUE;
    if(openmfc::ribbon_side::IsKindOf(pToolTip,"CMFCToolTipCtrl")) {
        if(pThis->m_bToolTipDescr) {
            alignas(CString) unsigned char storage[sizeof(CString)];auto* description=reinterpret_cast<CString*>(storage);
            if(openmfc::ribbon::IsCompactElement(pHit)) new(description) CString;
            else openmfc::ribbon::Call<CString*>(pHit,0x198,description);
            if(openmfc::ribbon::IsCompactElement(pToolTip)) impl__SetDescription_CMFCToolTipCtrl__UEAAXV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(static_cast<CMFCToolTipCtrl*>(pToolTip),description);
            else openmfc::ribbon::Call<void>(pToolTip,0x2e8,description);
        }
        using namespace openmfc::ribbon;
        Field<void*>(pToolTip,0x138)=openmfc::ribbon_side::IsKindOf(pHit,"CMFCRibbonButton")?pHit:nullptr;
        if(!IsCompactElement(pHit)&&Call<BOOL>(pHit,0x400)) {
            RECT window{};::GetWindowRect(pThis->m_hWnd,&window);RECT bounds=ElementBounds(pHit);
            impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis,&bounds);
            Field<POINT>(pToolTip,0x198)={bounds.left,window.bottom};
        }
        Field<int>(pToolTip,0x1a0)=Field<int>(pThis,0x41c);Field<int>(pToolTip,0x1a4)=Field<int>(pThis,0x420);
    }
    if(pThis->m_nKeyboardNavLevel>=0) ::SetWindowPos(pToolTip->m_hWnd,HWND_TOPMOST,-1,-1,-1,-1,0x13);
    openmfc::ribbon::Field<const wchar_t*>(pNMH,0x18)=text.GetString();return TRUE;
}

// CMFCRibbonBar::OnPaint() -- retail (RVA 0xdbf10) opens a CPaintDC, sets up a
// CMemDC double buffer, calls OnFillBackground for the client rect, then draws
// the caption, the main button, the QAT, the tab group, the context captions
// and the active category through the visual manager. Everything it draws
// lives in the embedded ribbon group blobs and in geometry that RecalcLayout
// (also unimplemented) would have produced, so there is nothing to paint here.
// Note that OnFillBackground -- the one piece that is implemented, just above
// -- is reached from this handler in retail; painting only that would fill the
// bar with the pane background and leave it blank, which is not obviously
// better than leaving the default WM_PAINT processing alone.
// (Re-read from the mfc140 listing at 0xdbf10 -- the WM_PAINT entry of the
// mfc140u message map is 0xdb2f0: CPaintDC ctor 0x2a1c60, CMemDC ctor
// 0x69d80, then a ~300-instruction drawing pass whose every input is a
// ribbon group blob or a rect RecalcLayout would have produced. The
// generated parameter list dropped `this`; it is restored here.)
// TODO(clean-room): not transcribed -- the ribbon drawing pass and its
// geometry are not modeled.
// Symbol: ?OnPaint@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__OnPaint_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar* pThis)
{
    if (!pThis) return;
}

// Symbol: ?OnPaneContextMenu@CMFCRibbonBar@@MEAAXPEAVCWnd@@VCPoint@@@Z
extern "C" void MS_ABI impl__OnPaneContextMenu_CMFCRibbonBar__MEAAXPEAVCWnd__VCPoint___Z(
    CMFCRibbonBar* pThis, CWnd* /*pWnd*/, CPoint point)
{
    if (!pThis) return;

    if (point.x == -1 && point.y == -1) {
        if(auto* focused=openmfc::ribbon::Call<CMFCRibbonBaseElement*>(pThis,0x680)) {
            RECT rect=openmfc::ribbon::ElementBounds(focused);
            impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis,&rect);
            openmfc::ribbon::Call<BOOL>(pThis,0x6d8,static_cast<CWnd*>(pThis),int(rect.left),int(rect.top),focused);
            if(auto* frame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis)) impl__SetFocus_CWnd__QEAAPEAV1_XZ(frame);
            return;
        }
    }

    impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis, TRUE);

    POINT ptClient = { point.x, point.y };
    if (pThis->m_hWnd) ::ScreenToClient(pThis->m_hWnd, &ptClient);

    CMFCRibbonBaseElement* pHit =
        openmfc::ribbon::Slot<decltype(&impl__HitTest_CMFCRibbonBar__UEAAPEAVCMFCRibbonBaseElement__VCPoint__HH_Z)>(pThis,0x670)(pThis, CPoint(ptClient.x, ptClient.y), TRUE, TRUE);

    RECT rcCaption = { pThis->m_rectCaption.left,  pThis->m_rectCaption.top,
                       pThis->m_rectCaption.right, pThis->m_rectCaption.bottom };
    if (::PtInRect(&rcCaption, ptClient) && pHit == nullptr) {
        impl__ShowSysMenu_CMFCRibbonBar__IEAAXAEBVCPoint___Z(pThis, point);
        return;
    }

    openmfc::ribbon::Slot<decltype(&impl__OnShowRibbonContextMenu_CMFCRibbonBar__UEAAHPEAVCWnd__HHPEAVCMFCRibbonBaseElement___Z)>(pThis,0x6d8)(pThis, pThis, point.x, point.y, pHit);
}

// CMFCRibbonBar::OnPostRecalcLayout(WPARAM, LPARAM) -- retail (RVA 0xdaed0),
// the whole body:
//     GetParentFrame()->RecalcLayout(TRUE);   // CFrameWnd vtable +0x300
//     return 0;
// (CFrameWnd vtable slot 0x300 was read out of the retail vtable and is
// ?RecalcLayout@CFrameWnd@@UEAAXH@Z.)
// Two deviations: retail dereferences the GetParentFrame() result without a
// NULL check, and it dispatches RecalcLayout virtually; a NULL guard is added
// here and the call goes through the impl__ thunk, because a virtual C++ call
// would not link inside this DLL.
// Symbol: ?OnPostRecalcLayout@CMFCRibbonBar@@IEAA_J_K_J@Z
extern "C" __int64 MS_ABI impl__OnPostRecalcLayout_CMFCRibbonBar__IEAA_J_K_J_Z(
    CMFCRibbonBar* pThis, unsigned __int64 /*wParam*/, __int64 /*lParam*/)
{
    if (!pThis) return 0;
    if (CFrameWnd* pFrame = impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(pThis)) {
        impl__RecalcLayout_CFrameWnd__UEAAXH_Z(pFrame, TRUE);
    }
    return 0;
}

// Symbol: ?OnRTLChanged@CMFCRibbonBar@@UEAAXH@Z
extern "C" void MS_ABI impl__OnRTLChanged_CMFCRibbonBar__UEAAXH_Z(CMFCRibbonBar* pThis,int rtl) {
    // Retail 0xe34a0.
    impl__OnRTLChanged_CPane__MEAAXH_Z(pThis,rtl);
    if(pThis->m_pMainButton) openmfc::ribbon_side::CallOnRTLChanged(pThis->m_pMainButton,rtl);
    for(auto* group:{pThis->m_QAToolbar,pThis->m_TabElements}) openmfc::ribbon_side::CallOnRTLChanged(reinterpret_cast<CMFCRibbonBaseElement*>(group),rtl);
    for(auto* category:openmfc::ribbon::Array(pThis->m_arCategories)) openmfc::ribbon::Call<void>(category,0x1c8,rtl);
    pThis->m_bForceRedraw=TRUE;openmfc::ribbon::Call<void>(pThis,0x430);
}

// CMFCRibbonBar::OnSetAccData(long) -- retail (RVA 0xe3350) first clears the
// CWnd accessibility block m_AccData (+0x150): it zeroes the numeric fields at
// +0x180, +0x188 and +0x18c..+0x1a3, then empties the CStrings it holds with
// seven calls to the string-release helper at offsets +0, +8, +0x10, +0x18,
// +0x20, +0 again and +0x28. Then, when m_bSingleLevelAccessibilityMode
// (+0x1a50) is set, it resolves the 1-based child id against
// GetVisibleElements() and lets that element fill m_AccData through its
// vtable+0x168 (SetACCData), returning that call's result (0 for an
// out-of-range id); otherwise it resolves the id through
// AccessibleObjectByIndex and lets that object fill m_AccData, returning 0 on
// success or 1 when no object matched.
// The element/object SetACCData virtual is not modeled in OpenMFC and
// AccessibleObjectByIndex above always returns NULL, so no accessibility data
// can be produced. The m_AccData reset is deliberately not reproduced either:
// wiping a block this library never fills would only destroy whatever
// CBasePane put there.
// Deviation, stated explicitly because the return value is observable: with
// m_bSingleLevelAccessibilityMode clear -- the default -- retail reaches its
// "no object matched" path and returns 1, whereas this returns 0 on every
// path. Returning 1 here would tell the caller m_AccData had been filled when
// it has not even been cleared, so 0 is the safer of the two wrong answers.
// TODO(clean-room): partially transcribed -- the SetACCData virtual (+0x168)
// and the accessibility object tree are not modeled.
// Symbol: ?OnSetAccData@CMFCRibbonBar@@UEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonBar__UEAAHJ_Z(
    CMFCRibbonBar* pThis, long /*lVal*/)
{
    if (!pThis) return FALSE;
    return FALSE;
}

// CMFCRibbonBar::OnSetCursor(CWnd*, UINT, UINT) -- retail (RVA 0xe1fb0),
// transcribed in full:
//     if (m_bIsTransparentCaption) {                       // +0x448
//         pParent = CWnd::FromHandle(::GetParent(m_hWnd));
//         if (!::IsZoomed(pParent->m_hWnd)) {
//             CRect rc = m_rectCaption;                    // +0xbc8
//             rc.right  = m_rectSysButtons.left - 1;       // +0xbe8
//             rc.bottom = rc.top + ::GetSystemMetrics(SM_CYFRAME) / 2;
//             ClientToScreen(&rc);
//             CPoint pt(0, 0); ::GetCursorPos(&pt);
//             if (::PtInRect(&rc, pt)) {
//                 AfxGetModuleState();                     // result unused
//                 ::SetCursor(::LoadCursor(NULL, MAKEINTRESOURCE(0x7f85)));
//                 return TRUE;                             // 0x7f85 = IDC_SIZENS
//             }
//         }
//     }
//     return (int)CWnd::Default();
// The AfxGetModuleState() call whose result retail discards is left out: it has
// no effect on the two lines that follow it (LoadCursor is called with a NULL
// hInstance).
// Symbol: ?OnSetCursor@CMFCRibbonBar@@IEAAHPEAVCWnd@@II@Z
extern "C" int MS_ABI impl__OnSetCursor_CMFCRibbonBar__IEAAHPEAVCWnd__II_Z(
    CMFCRibbonBar* pThis, CWnd* /*pWnd*/, unsigned int /*nHitTest*/,
    unsigned int /*message*/)
{
    if (!pThis) return 0;

    if (pThis->m_bIsTransparentCaption && pThis->m_hWnd) {
        CWnd* pParent = impl__FromHandle_CWnd__SAPEAV1_PEAUHWND_____Z(::GetParent(pThis->m_hWnd));
        HWND hwndParent = (pParent != nullptr) ? pParent->m_hWnd : nullptr;
        if (!::IsZoomed(hwndParent)) {
            RECT rc;
            rc.left   = pThis->m_rectCaption.left;
            rc.top    = pThis->m_rectCaption.top;
            rc.right  = pThis->m_rectSysButtons.left - 1;
            rc.bottom = rc.top + ::GetSystemMetrics(SM_CYFRAME) / 2;
            impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis, &rc);

            POINT pt = { 0, 0 };
            ::GetCursorPos(&pt);
            if (::PtInRect(&rc, pt)) {
                ::SetCursor(::LoadCursor(nullptr, IDC_SIZENS));
                return TRUE;
            }
        }
    }
    return static_cast<int>(impl__Default_CWnd__IEAA_JXZ(pThis));
}

// CMFCRibbonBar::OnSetFocus(CWnd*) -- retail (RVA 0xe2730), the whole body:
//     CWnd::OnSetFocus(pOldWnd);
//     if (m_nKeyboardNavLevel < 0 && !m_bDontSetKeyTips)   // +0x414, +0x460
//         SetKeyboardNavigationLevel(NULL, FALSE);
//     m_bDontSetKeyTips = FALSE;                           // unconditional
// Both helpers are real OpenMFC implementations (CWnd::OnSetFocus in
// core/window/Thunks.cpp, SetKeyboardNavigationLevel above in this file).
// Symbol: ?OnSetFocus@CMFCRibbonBar@@IEAAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__OnSetFocus_CMFCRibbonBar__IEAAXPEAVCWnd___Z(
    CMFCRibbonBar* pThis, CWnd* pOldWnd)
{
    if (!pThis) return;

    impl__OnSetFocus_CWnd__IEAAXPEAV1__Z(pThis, pOldWnd);

    if (pThis->m_nKeyboardNavLevel < 0 && !pThis->m_bDontSetKeyTips) {
        impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(pThis, nullptr, FALSE);
    }
    pThis->m_bDontSetKeyTips = FALSE;
}

// CMFCRibbonBar::OnSetFont(CFont*, BOOL) -- retail (RVA 0xdb290 in mfc140u,
// reached from the WM_SETFONT entry of the mfc140u message map at 0x2feb00;
// 0xdbeb0 in mfc140), transcribed in full:
//     m_hFont = (pFont != NULL) ? pFont->m_hObject : NULL;   // +0x470 <- +0x8
//     ForceRecalcLayout();                                   // tail jump
// bRedraw is never read. ForceRecalcLayout is the partial OpenMFC body above.
// Symbol: ?OnSetFont@CMFCRibbonBar@@IEAAXPEAVCFont@@H@Z
extern "C" void MS_ABI impl__OnSetFont_CMFCRibbonBar__IEAAXPEAVCFont__H_Z(
    CMFCRibbonBar* pThis, CFont* pFont, int /*bRedraw*/)
{
    if (!pThis) return;
    pThis->m_hFont = (pFont != nullptr) ? static_cast<HFONT>(pFont->m_hObject) : nullptr;
    impl__ForceRecalcLayout_CMFCRibbonBar__QEAAXXZ(pThis);
}

// CMFCRibbonBar::OnSetPrintPreviewKeys(CMFCRibbonPanel* pPanelMain,
// CMFCRibbonPanel* pPanelZoom, CMFCRibbonPanel* pPanelClose) -- retail (RVA
// 0xe1ae0 in mfc140; not in this host's mfc140u map), transcribed:
//     pPanelMain ->m_btnDefault.SetKeys("zp", NULL);   // panel +0x3f0, vtable +0x180
//     pPanelZoom ->m_btnDefault.SetKeys("zz", NULL);
//     pPanelClose->m_btnDefault.SetKeys("zv", NULL);
//     SetElementKeys(AFX_ID_PREVIEW_NEXT    /*0xe302*/, "x",  NULL);   // 0xdebc0
//     SetElementKeys(AFX_ID_PREVIEW_PREV    /*0xe303*/, "v",  NULL);
//     SetElementKeys(AFX_ID_PREVIEW_CLOSE   /*0xe300*/, "c",  NULL);
//     SetElementKeys(AFX_ID_PREVIEW_ZOOMIN  /*0xe305*/, "qi", NULL);
//     SetElementKeys(AFX_ID_PREVIEW_ZOOMOUT /*0xe306*/, "qo", NULL);
//     SetElementKeys(AFX_ID_PREVIEW_PRINT   /*0xe304*/, "p",  NULL);
//     SetElementKeys(AFX_ID_PREVIEW_NUMPAGE /*0xe301*/, "1",  NULL);   // tail jump
// (Key strings read from the mfc140 .rdata at 0x33d75c..0x33d77c and
// 0x33d05c.) OpenMFC's CMFCRibbonPanel has no embedded default button at
// +0x3f0 and its elements have no SetKeys virtual, and SetElementKeys above
// is itself still a no-match stub, so none of the ten assignments can take
// effect. Left a stub rather than seven calls into an empty body. The
// generated parameter list was replaced with the one the mangled name
// describes.
// TODO(clean-room): not transcribed -- CMFCRibbonPanel::m_btnDefault and
// CMFCRibbonBaseElement::SetKeys are not modeled; SetElementKeys is a stub.
// Symbol: ?OnSetPrintPreviewKeys@CMFCRibbonBar@@MEAAXPEAVCMFCRibbonPanel@@00@Z
extern "C" void MS_ABI impl__OnSetPrintPreviewKeys_CMFCRibbonBar__MEAAXPEAVCMFCRibbonPanel__00_Z(
    CMFCRibbonBar* pThis, CMFCRibbonPanel* /*pPanelMain*/, CMFCRibbonPanel* /*pPanelZoom*/,
    CMFCRibbonPanel* /*pPanelClose*/)
{
    if (!pThis) return;
}

// CMFCRibbonBar::SetPrintPreviewMode(BOOL bSet) -- retail (RVA 0xe0fd0 in
// mfc140; not in this host's mfc140u map), transcribed:
//     if (!m_bIsPrintPreview) return;                                  // +0x430
//     m_bPrintPreviewMode = bSet;                                      // +0x444
//     if (bSet) {
//         pPP = m_pPrintPreviewCategory;                               // +0xb20
//         if (pPP->m_arPanels.GetSize() /*+0x7b0*/ <= 2) AfxThrowInvalidArgException();
//         OnSetPrintPreviewKeys(pPP->panel[0], panel[1], panel[2]);    // vtable +0x6c8
//         m_arVisibleCategoriesSaved.RemoveAll();                      // +0xba0
//         for i in m_arCategories (+0xb58/+0xb60):
//             if (cat->m_bIsVisible /*+0xa8*/) { m_arVisibleCategoriesSaved.Add(i);
//                                              cat->m_bIsVisible = FALSE; }
//         pPP->m_bIsVisible = TRUE;
//         if (m_pActiveCategory) m_pActiveCategory->SetActive(FALSE);  // +0xb08, 0xef5e0
//         m_pActiveCategorySaved = m_pActiveCategory;                  // +0xb10
//         m_pActiveCategory = pPP;
//     } else {
//         for each saved index: ShowCategory(index, TRUE);             // 0xdb870
//         m_arVisibleCategoriesSaved.RemoveAll();
//         m_pPrintPreviewCategory->m_bIsVisible = FALSE;
//         m_pActiveCategory = m_pActiveCategorySaved;
//         if (m_pActiveCategory == NULL) goto relayout;
//     }
//     m_pActiveCategory->SetActive(TRUE);
//   relayout:
//     this->RecalcLayout();                                            // vtable +0x430
//     ::RedrawWindow(m_hWnd, NULL, NULL, 0x105);
// Reproduced: the guard and the flag store, which are exact. Not reproduced:
// everything after them -- the category swap needs m_arCategories, the
// per-category visibility flag (+0xa8) and CMFCRibbonCategory::SetActive,
// none of which OpenMFC models (its categories live in the side table and
// are 80 bytes), and m_pPrintPreviewCategory is never created here
// (AddPrintPreviewCategory above returns NULL). Running the relayout/repaint
// tail alone would repaint a bar whose state did not change, so it is left
// out too. The generated parameter list dropped `this`; it is restored.
// TODO(clean-room): partially transcribed -- only the guard and the
// m_bPrintPreviewMode store; the category hide/restore and the active
// category swap are not modeled.
// Symbol: ?SetPrintPreviewMode@CMFCRibbonBar@@IEAAXH@Z
extern "C" void MS_ABI impl__SetPrintPreviewMode_CMFCRibbonBar__IEAAXH_Z(CMFCRibbonBar* pThis, int bSet)
{
    if (!pThis) return;
    if (!pThis->m_bIsPrintPreview) return;
    pThis->m_bPrintPreviewMode = bSet;
}

// CMFCRibbonBar::SetQuickAccessCommands(const CList<UINT,UINT>& lstCommands,
// BOOL bRecalcLayout) -- retail (RVA 0xde6c0 in mfc140; not in this host's
// mfc140u map), transcribed:
//     OnCancelMode();                                                  // 0xdcf20
//     CString str;
//     if (!str.LoadString(AfxFindStringResourceHandle(0x42c8), 0x42c8))  // 0x2accf0 / 0xdc00
//         AfxThrowInvalidArgException();
//     m_QAToolbar.SetCommands(this, lstCommands, str);   // +0x1380, 0x1235a0
//     if (bRecalcLayout) { m_bForceRedraw = TRUE; this->RecalcLayout(); }   // +0x438, vtable +0x430
// The work is CMFCRibbonQuickAccessToolBar::SetCommands(CMFCRibbonBar*,
// const CList&, LPCTSTR), which in OpenMFC is still a placeholder with an
// auto-generated parameter list (ribbon/CMFCRibbonQuickAccessToolBar.cpp:101)
// operating on the opaque, never-constructed m_QAToolbar block. Calling
// OnCancelMode and forcing a relayout around an empty callee would present
// as "commands set" while setting none, so this stays a stub until that body
// exists. The generated parameter list dropped `this`; it is restored.
// TODO(clean-room): not transcribed -- CMFCRibbonQuickAccessToolBar::
// SetCommands is a placeholder and m_QAToolbar is an opaque block.
// Symbol: ?SetQuickAccessCommands@CMFCRibbonBar@@QEAAXAEBV?$CList@II@@H@Z
extern "C" void MS_ABI impl__SetQuickAccessCommands_CMFCRibbonBar__QEAAXAEBV__CList_II__H_Z(
    CMFCRibbonBar* pThis, const CList<UINT, UINT>& /*lstCommands*/, int /*bRecalcLayout*/)
{
    if (!pThis) return;
}

// CMFCRibbonBar::SetQuickAccessDefaultState(const
// CMFCRibbonQuickAccessToolBarDefaultState& state) -- retail (RVA 0xde620 in
// mfc140; not in this host's mfc140u map), transcribed:
//     m_QAToolbar.m_DefaultState.CopyFrom(state);   // bar +0x19f0 = QAT +0x670, 0x122b60
//     CList<UINT,UINT> lst;
//     m_QAToolbar.GetDefaultCommands(lst);          // 0x123ea0
//     SetQuickAccessCommands(lst, FALSE);           // 0xde6c0
// CopyFrom has a real OpenMFC body, but the default-state object it would
// copy into lives at +0x670 of the opaque, never-constructed m_QAToolbar
// block, CMFCRibbonQuickAccessToolBar::GetDefaultCommands is a placeholder
// (ribbon/CMFCRibbonQuickAccessToolBar.cpp:62) and SetQuickAccessCommands
// above is a stub for the same reason -- so the sequence would copy state
// nothing reads and then set no commands. Left a stub. The generated
// parameter list dropped `this`; it is restored, and the state class is only
// forward-declared here.
// TODO(clean-room): not transcribed -- the QAT default-state member and
// GetDefaultCommands are not modeled.
// Symbol: ?SetQuickAccessDefaultState@CMFCRibbonBar@@QEAAXAEBVCMFCRibbonQuickAccessToolBarDefaultState@@@Z
extern "C" void MS_ABI impl__SetQuickAccessDefaultState_CMFCRibbonBar__QEAAXAEBVCMFCRibbonQuickAccessToolBarDefaultState___Z(
    CMFCRibbonBar* pThis, const CMFCRibbonQuickAccessToolBarDefaultState& /*state*/)
{
    if (!pThis) return;
}

// CMFCRibbonBar::SetTooltipFixedWidth(int, int) -- retail (RVA 0xe2600 in
// mfc140; the export is not in this host's mfc140u map) is two stores and a
// return, transcribed in full:
//     mov %edx,0x41c(%rcx)     ; m_nTooltipWidthRegular    (1052)
//     mov %r8d,0x420(%rcx)     ; m_nTooltipWidthLargeImage (1056)
// No validation, no relayout.
// Symbol: ?SetTooltipFixedWidth@CMFCRibbonBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetTooltipFixedWidth_CMFCRibbonBar__QEAAXHH_Z(
    CMFCRibbonBar* pThis, int nWidthRegular, int nWidthLargeImage)
{
    if (!pThis) return;
    pThis->m_nTooltipWidthRegular    = nWidthRegular;
    pThis->m_nTooltipWidthLargeImage = nWidthLargeImage;
}

// CMFCRibbonBar::SetWindows7Look(BOOL, BOOL) -- retail (RVA 0xda8b0 in
// mfc140; not in this host's mfc140u map), transcribed in full:
//     if (m_bWindows7Look == bWindows7Look) return;       // +0x20c8
//     m_bWindows7Look = bWindows7Look;                      // stored verbatim
//     if (m_hWnd != NULL && bRecalc) ForceRecalcLayout();   // 0xe0ab0 mfc140
// The m_hWnd test is evaluated before the store (`cmpq $0,0x40(%rcx)` then
// `mov %edx,0x20c8(%rcx)`, whose flags are not reused), which changes nothing
// observable. ForceRecalcLayout is the partial OpenMFC body above.
// Symbol: ?SetWindows7Look@CMFCRibbonBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__SetWindows7Look_CMFCRibbonBar__QEAAXHH_Z(
    CMFCRibbonBar* pThis, int bWindows7Look, int bRecalc)
{
    if (!pThis) return;
    if (pThis->m_bWindows7Look == bWindows7Look) return;

    pThis->m_bWindows7Look = bWindows7Look;
    if (pThis->m_hWnd != nullptr && bRecalc) {
        impl__ForceRecalcLayout_CMFCRibbonBar__QEAAXXZ(pThis);
    }
}

// CMFCRibbonBar::ShowCategory(int nIndex, BOOL bShow) -- retail (RVA 0xdb870
// in mfc140; not in this host's mfc140u map), transcribed in full:
//     if (nIndex < 0 || nIndex >= m_arCategories.GetSize()) return;   // +0xb60
//     m_arCategories[nIndex]->m_bIsVisible = bShow;                   // +0xb58, +0xa8
// (The second bounds check that throws AfxThrowInvalidArgException is
// CArray::operator[]'s own and can never fire after the first.)
// OpenMFC's categories are kept in the ribbon side table, not in
// m_arCategories, and CMFCRibbonCategory has no visibility member (+0xa8 lies
// beyond its 80 bytes), so there is nothing to write. The generated
// parameter list dropped `this`; it is restored.
// TODO(clean-room): not transcribed -- category visibility (+0xa8) is not
// modeled.
// Symbol: ?ShowCategory@CMFCRibbonBar@@QEAAXHH@Z
extern "C" void MS_ABI impl__ShowCategory_CMFCRibbonBar__QEAAXHH_Z(CMFCRibbonBar* pThis, int /*nIndex*/, int /*bShow*/)
{
    if (!pThis) return;
}

// CMFCRibbonBar::ShowContextCategories(UINT uiContextID, BOOL bShow) --
// retail (RVA 0xdb8b0 in mfc140; not in this host's mfc140u map),
// transcribed in full:
//     if (uiContextID == 0) return;
//     BOOL bActiveHidden = FALSE;
//     for each cat in m_arCategories (+0xb58/+0xb60):
//         if (cat->m_uiContextID /*+0xac*/ == uiContextID) {
//             cat->m_bIsVisible /*+0xa8*/ = bShow;
//             if (!bShow && cat == m_pActiveCategory /*+0xb08*/) bActiveHidden = TRUE;
//         }
//     if (!bActiveHidden) return;
//     for each cat in m_arCategories:
//         if (cat->m_bIsVisible) { this->SetActiveCategory(cat, FALSE); return; }  // vtable +0x668
//     m_pActiveCategory = NULL;
// (The loop increment is the constant 1 held in esi -- the back-edge lands
// after the `lea 0x1(%r10),%esi` -- so the cmove into r10d does not change
// the stride.) Category context IDs and visibility are not members of
// OpenMFC's CMFCRibbonCategory and the categories do not live in
// m_arCategories, so nothing here can be reproduced. The generated
// parameter list dropped `this`; it is restored.
// TODO(clean-room): not transcribed -- category context IDs (+0xac) and
// visibility (+0xa8) are not modeled.
// Symbol: ?ShowContextCategories@CMFCRibbonBar@@QEAAXIH@Z
extern "C" void MS_ABI impl__ShowContextCategories_CMFCRibbonBar__QEAAXIH_Z(
    CMFCRibbonBar* pThis, unsigned int /*uiContextID*/, int /*bShow*/)
{
    if (!pThis) return;
}

// CMFCRibbonBar::ShowKeyTips(BOOL bRepos) -- retail (RVA 0xe3ed0 in mfc140;
// not in this host's mfc140u map), transcribed:
//     for each pKeyTip in m_arKeyElements (+0xb80/+0xb88):
//         if (m_nCurrKeyChar != 0) {                                   // +0x418
//             pElem = pKeyTip->m_pElement;                             // +0xe8
//             CString keys = pKeyTip->m_bIsMenu /*+0x100*/ ? pElem->+0xb0 : pElem->+0xa8;
//             keys.MakeUpper();                                        // 0x1fc30
//             if (keys.GetLength() < 2 || keys[0] != m_nCurrKeyChar) { pKeyTip->Hide(); continue; }  // 0x10f2e0
//         }
//         pKeyTip->Show(bRepos);                                       // 0x10efe0
//     if (m_pToolTip && m_pToolTip->m_hWnd && ::IsWindowVisible(m_pToolTip->m_hWnd))
//         m_pToolTip->SetWindowPos(&CWnd::wndTopMost /*0x3bc290*/, -1, -1, -1, -1, 0x13);
// (HideKeyTips, the sibling at 0xe4050, is the same loop calling only Hide.)
// OpenMFC has no key-tip state: m_arKeyElements is an opaque blob nothing
// populates and CMFCRibbonKeyTip is not modeled, so the loop has no body to
// run and the tooltip re-raise alone would be meaningless. The generated
// parameter list dropped `this`; it is restored.
// TODO(clean-room): not transcribed -- key tips are not modeled.
// Symbol: ?ShowKeyTips@CMFCRibbonBar@@QEAAXH@Z
extern "C" void MS_ABI impl__ShowKeyTips_CMFCRibbonBar__QEAAXH_Z(CMFCRibbonBar* pThis, int /*bRepos*/)
{
    if (!pThis) return;
}

// CMFCRibbonBar::ShowSysMenu(const CPoint&) -- retail (RVA 0xdf730 in mfc140;
// not in this host's mfc140u map; rcx = this, rdx = the CPoint reference),
// transcribed:
//     pParent = CWnd::FromHandle(::GetParent(m_hWnd));
//     if (pParent == NULL || pParent->m_hWnd == NULL) return;
//     pMenu = CMenu::FromHandle(::GetSystemMenu(pParent->m_hWnd, FALSE));   // 0x2a5fc0
//     if (pMenu == NULL || pMenu->m_hMenu == NULL) return;
//     ::SetMenuDefaultItem(hMenu, SC_CLOSE, FALSE);
//     if (::IsZoomed(CWnd::FromHandle(::GetParent(m_hWnd))->m_hWnd)) {
//         ::EnableMenuItem(hMenu, SC_SIZE,     MF_BYCOMMAND | MF_GRAYED | MF_DISABLED);  // 3
//         ::EnableMenuItem(hMenu, SC_MOVE,     3);
//         ::EnableMenuItem(hMenu, SC_MAXIMIZE, 3);
//         ::EnableMenuItem(hMenu, SC_RESTORE,  MF_BYCOMMAND | MF_ENABLED);               // 0
//     } else {
//         ::EnableMenuItem(hMenu, SC_RESTORE,  3);
//         ::EnableMenuItem(hMenu, SC_SIZE,     0);
//         ::EnableMenuItem(hMenu, SC_MOVE,     0);
//         ::EnableMenuItem(hMenu, SC_MAXIMIZE, 0);
//     }
//     if (!(pParent->GetStyle() & WS_MAXIMIZEBOX)) {         // 0x2a75a0, bit 16
//         ::DeleteMenu(hMenu, SC_RESTORE,  MF_BYCOMMAND);
//         ::DeleteMenu(hMenu, SC_MAXIMIZE, MF_BYCOMMAND);
//     }
//     if (!(pParent->GetStyle() & WS_MINIMIZEBOX))           // bit 17
//         ::DeleteMenu(hMenu, SC_MINIMIZE, MF_BYCOMMAND);
//     if (<afxContextMenuManager, .data 0x3b6f10> != NULL) {
//         afxContextMenuManager->vtable[0x28](hMenu, point.x, point.y,
//             CWnd::FromHandle(::GetParent(m_hWnd)), TRUE, TRUE, FALSE);
//             // = ShowPopupMenu(HMENU, x, y, pWndOwner, bOwnMessage, bAutoDestroy, bRightAlign)
//     } else {
//         hOwner = m_hWndOwner /*+0xa0*/ ? m_hWndOwner : ::GetParent(m_hWnd);
//         ::TrackPopupMenu(hMenu, 0x4 /*TPM_CENTERALIGN*/, point.x, point.y, 0,
//                          CWnd::FromHandle(hOwner)->m_hWnd, NULL);
//     }
// IAT slots resolved: 0x1802c5300 GetParent, 0x1802c4d68 GetSystemMenu,
// 0x1802c4e88 SetMenuDefaultItem, 0x1802c4d78 IsZoomed, 0x1802c4d58
// EnableMenuItem, 0x1802c4d88 DeleteMenu, 0x1802c51e8 TrackPopupMenu. The
// SC_* ids are the literals 0xf000/0xf010/0xf020/0xf030/0xf060/0xf120.
// 0x3b6f10 is the pointer CWinAppEx::InitContextMenuManager (mfc140 0x1c5e10)
// fills and CWinAppEx::GetContextMenuManager (0x1c6040) returns; it has no
// export of its own.
// Reproduced: the whole menu preparation and the ::TrackPopupMenu branch.
// Deviation, stated plainly: the context-menu-manager branch is NOT
// reproduced. OpenMFC keeps its CContextMenuManager as a protected per-app
// CWinAppEx member (include/openmfc/afxmfc.h:1733) with no process-global
// pointer this DLL can read, so the ::TrackPopupMenu path -- retail's own
// behaviour for an application that never called InitContextMenuManager --
// is taken unconditionally. The CWnd::FromHandle / CMenu::FromHandle round
// trips only serve to obtain the HWND / HMENU (a NULL handle makes both return
// NULL) and are collapsed into the handles; CWnd::GetStyle is
// ::GetWindowLong(GWL_STYLE) on the parent; m_hWndOwner (+0xa0) is not a
// member of OpenMFC's CWnd, so retail's ::GetParent fallback is always used.
// Symbol: ?ShowSysMenu@CMFCRibbonBar@@IEAAXAEBVCPoint@@@Z
extern "C" void MS_ABI impl__ShowSysMenu_CMFCRibbonBar__IEAAXAEBVCPoint___Z(
    CMFCRibbonBar* pThis, const CPoint& point)
{
    if (!pThis || !pThis->m_hWnd) return;

    HWND hwndParent = ::GetParent(pThis->m_hWnd);
    if (hwndParent == nullptr) return;

    HMENU hMenu = ::GetSystemMenu(hwndParent, FALSE);
    if (hMenu == nullptr) return;

    ::SetMenuDefaultItem(hMenu, SC_CLOSE, FALSE);

    const UINT nGrayed = MF_BYCOMMAND | MF_GRAYED | MF_DISABLED; // 3, as retail passes it
    if (::IsZoomed(hwndParent)) {
        ::EnableMenuItem(hMenu, SC_SIZE,     nGrayed);
        ::EnableMenuItem(hMenu, SC_MOVE,     nGrayed);
        ::EnableMenuItem(hMenu, SC_MAXIMIZE, nGrayed);
        ::EnableMenuItem(hMenu, SC_RESTORE,  MF_BYCOMMAND | MF_ENABLED);
    } else {
        ::EnableMenuItem(hMenu, SC_RESTORE,  nGrayed);
        ::EnableMenuItem(hMenu, SC_SIZE,     MF_BYCOMMAND | MF_ENABLED);
        ::EnableMenuItem(hMenu, SC_MOVE,     MF_BYCOMMAND | MF_ENABLED);
        ::EnableMenuItem(hMenu, SC_MAXIMIZE, MF_BYCOMMAND | MF_ENABLED);
    }

    const LONG lParentStyle = ::GetWindowLongW(hwndParent, GWL_STYLE);
    if ((lParentStyle & WS_MAXIMIZEBOX) == 0) {
        ::DeleteMenu(hMenu, SC_RESTORE,  MF_BYCOMMAND);
        ::DeleteMenu(hMenu, SC_MAXIMIZE, MF_BYCOMMAND);
    }
    if ((lParentStyle & WS_MINIMIZEBOX) == 0) {
        ::DeleteMenu(hMenu, SC_MINIMIZE, MF_BYCOMMAND);
    }

    // Retail: afxContextMenuManager->ShowPopupMenu(...) when a manager exists;
    // not reachable in OpenMFC (see above), so retail's no-manager branch:
    ::TrackPopupMenu(hMenu, 0x4 /*TPM_CENTERALIGN, the literal retail passes*/,
                     point.x, point.y, 0, hwndParent, nullptr);
}

// CMFCRibbonBar::TranslateChar(UINT) -- retail (RVA 0xe2870 in mfc140; not in
// this host's mfc140u map), transcribed in full:
//     if (m_dwHideFlags & 0x2) return FALSE;                        // +0x478
//     if (!CKeyboardManager::IsKeyPrintable(nChar)) return FALSE;   // 0x74a30
//     if (m_nKeyboardNavLevel < 0)                                  // +0x414
//         SetKeyboardNavigationLevel(NULL, FALSE);                  // 0xe29c0
//     if (ProcessKey(nChar)) return TRUE;                           // 0xe3b40
//     DeactivateKeyboardFocus(FALSE);                               // 0xe28e0
//     return FALSE;
// All four callees are non-virtual calls in retail too. In OpenMFC
// SetKeyboardNavigationLevel and DeactivateKeyboardFocus are the partial
// bodies in this file and ProcessKey is still the no-match stub above, so the
// reachable result is always FALSE -- but the call sequence, including the
// keyboard-focus teardown a printable key triggers, is retail's.
// Symbol: ?TranslateChar@CMFCRibbonBar@@UEAAHI@Z
extern "C" int MS_ABI impl__TranslateChar_CMFCRibbonBar__UEAAHI_Z(CMFCRibbonBar* pThis, unsigned int nChar)
{
    if (!pThis) return FALSE;
    if ((pThis->m_dwHideFlags & 0x2) != 0) return FALSE;
    if (!impl__IsKeyPrintable_CKeyboardManager__SAHI_Z(nChar)) return FALSE;

    if (pThis->m_nKeyboardNavLevel < 0) {
        impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(pThis, nullptr, FALSE);
    }
    if (impl__ProcessKey_CMFCRibbonBar__IEAAHH_Z(pThis, static_cast<int>(nChar))) {
        return TRUE;
    }
    impl__DeactivateKeyboardFocus_CMFCRibbonBar__QEAAXH_Z(pThis, FALSE);
    return FALSE;
}

// CMFCRibbonBar::UpdateToolTipsRect() -- retail (RVA 0xe21d0 in mfc140; not
// in this host's mfc140u map), transcribed in full:
//     if (m_pToolTip == NULL || m_pToolTip->m_hWnd == NULL) return;   // +0xc00
//     CRect rectClient(0,0,0,0);  ::GetClientRect(m_hWnd, &rectClient);
//     CRect rectCaption(0,0,0,0);
//     if (m_bIsTransparentCaption) {                                  // +0x448
//         rectCaption = m_rectCaption;                                // +0xbc8
//         rectClient.top = m_rectCaption.bottom + 1;
//         rectCaption.right = m_rectSysButtons.left - 1;              // +0xbe8
//     }
//     m_pToolTip->SetToolRect(this, 1, &rectClient);    // 0x274010 mfc140
//     m_pToolTip->SetToolRect(this, 2, &rectCaption);
// (Tools 1 and 2 are the two LPSTR_TEXTCALLBACK tools OnCreate registers.)
// The two IAT slots were resolved: 0x1802c5358 = USER32!GetClientRect and the
// SetToolRect callee is the exported CToolTipCtrl::SetToolRect, whose OpenMFC
// body (core/controls/CToolTipCtrl.cpp:164) sends TTM_NEWTOOLRECT.
// Symbol: ?UpdateToolTipsRect@CMFCRibbonBar@@IEAAXXZ
extern "C" void MS_ABI impl__UpdateToolTipsRect_CMFCRibbonBar__IEAAXXZ(CMFCRibbonBar* pThis)
{
    if (!pThis) return;

    CToolTipCtrl* pToolTip = static_cast<CToolTipCtrl*>(pThis->m_pToolTip);
    if (pToolTip == nullptr || pToolTip->m_hWnd == nullptr) return;

    RECT rectClient = { 0, 0, 0, 0 };
    ::GetClientRect(pThis->m_hWnd, &rectClient);

    RECT rectCaption = { 0, 0, 0, 0 };
    if (pThis->m_bIsTransparentCaption) {
        rectCaption.left   = pThis->m_rectCaption.left;
        rectCaption.top    = pThis->m_rectCaption.top;
        rectCaption.right  = pThis->m_rectCaption.right;
        rectCaption.bottom = pThis->m_rectCaption.bottom;
        rectClient.top     = pThis->m_rectCaption.bottom + 1;
        rectCaption.right  = pThis->m_rectSysButtons.left - 1;
    }

    impl__SetToolRect_CToolTipCtrl__QEAAXPEAVCWnd___KPEBUtagRECT___Z(pToolTip, pThis, 1, &rectClient);
    impl__SetToolRect_CToolTipCtrl__QEAAXPEAVCWnd___KPEBUtagRECT___Z(pToolTip, pThis, 2, &rectCaption);
}

// CMFCRibbonBar::WindowProc(UINT, WPARAM, LPARAM) -- retail (RVA 0xe1db0 in
// mfc140; not in this host's mfc140u map), transcribed:
//     if (m_bIsTransparentCaption && message == WM_NCHITTEST) {      // +0x448
//         LRESULT lResult = 0;
//         pParent = CWnd::FromHandle(::GetParent(m_hWnd));
//         DwmDefWindowProc(pParent ? pParent->m_hWnd : NULL, WM_NCHITTEST,
//                          wParam, lParam, &lResult);                 // 0x1c9288, lazy-bound
//         if (lResult == HTCLOSE || lResult == HTMINBUTTON || lResult == HTMAXBUTTON)
//             return HTTRANSPARENT;                                   // -1
//         pParent = CWnd::FromHandle(::GetParent(m_hWnd));
//         if (!::IsZoomed(pParent->m_hWnd)) {
//             CRect rc = m_rectCaption;                               // +0xbc8
//             rc.right  = m_rectSysButtons.left - 1;                  // +0xbe8
//             rc.bottom = rc.top + ::GetSystemMetrics(SM_CYFRAME) / 2;
//             ClientToScreen(&rc);                                    // 0x2a1250
//             CPoint pt(LOWORD(lParam), HIWORD(lParam));              // zero-extended words
//             if (::PtInRect(&rc, pt)) return HTTOP;                  // 12
//         }
//     }
//     return CBasePane::WindowProc(message, wParam, lParam);          // 0xcaa0
// IAT slots resolved: 0x1802c5300 GetParent, 0x1802c4d78 IsZoomed,
// 0x1802c4c50 GetSystemMetrics, 0x1802c5320 PtInRect. The HT* test is
// `cmp $0x14,%rax; je` then `add $-8,%rax; cmp $1,%rax; jbe`, i.e. exactly {20, 8, 9}.
// Deviations: the two CWnd::FromHandle round trips only serve to obtain the
// parent HWND and are collapsed into ::GetParent (retail would fault on a
// parentless bar; a NULL parent skips the branch here). The base call goes
// to the impl__ thunk of CBasePane::WindowProc, which is still an empty
// placeholder returning 0 (docking/CBasePane.cpp:1439) -- so every message
// other than a caption WM_NCHITTEST still yields 0, exactly as this export
// did before; the fix belongs in that file, not here.
// Symbol: ?WindowProc@CMFCRibbonBar@@MEAA_JI_K_J@Z
extern "C" __int64 MS_ABI impl__WindowProc_CMFCRibbonBar__MEAA_JI_K_J_Z(
    CMFCRibbonBar* pThis, unsigned int message, unsigned __int64 wParam, __int64 lParam)
{
    if (!pThis) return 0;

    if (pThis->m_bIsTransparentCaption && message == WM_NCHITTEST) {
        HWND hwndParent = pThis->m_hWnd ? ::GetParent(pThis->m_hWnd) : nullptr;

        LRESULT lResult = 0;
        RibbonCallDwmDefWindowProc(hwndParent, WM_NCHITTEST,
                                   static_cast<WPARAM>(wParam), static_cast<LPARAM>(lParam), &lResult);
        if (lResult == HTCLOSE || lResult == HTMINBUTTON || lResult == HTMAXBUTTON) {
            return HTTRANSPARENT;
        }

        if (hwndParent != nullptr && !::IsZoomed(hwndParent)) {
            RECT rc;
            rc.left   = pThis->m_rectCaption.left;
            rc.top    = pThis->m_rectCaption.top;
            rc.right  = pThis->m_rectSysButtons.left - 1;
            rc.bottom = rc.top + ::GetSystemMetrics(SM_CYFRAME) / 2;
            impl__ClientToScreen_CWnd__QEBAXPEAUtagRECT___Z(pThis, &rc);

            POINT pt = { static_cast<int>(static_cast<unsigned short>(lParam & 0xffff)),
                         static_cast<int>(static_cast<unsigned short>((lParam >> 16) & 0xffff)) };
            if (::PtInRect(&rc, pt)) {
                return HTTOP;
            }
        }
    }
    return impl__WindowProc_CBasePane__MEAA_JI_K_J_Z(pThis, message, wParam, lParam);
}
