
#include "detail/RibbonCustomizeSupport.h"

#include <cstddef>

using namespace openmfc::ribbon_customize;
namespace {
struct S_RibbonKeyboardCustomizeDialog {
    std::byte m_base[0x170];
    std::byte m_strDescription[8];
    std::byte m_strAssignedTo[8];
    std::byte m_wndAssignedToTitle[0xe8];
    std::byte m_wndViewIcon[0xe8];
    std::byte m_wndRemoveButton[0xe8];
    std::byte m_wndAssignButton[0xe8];
    std::byte m_wndCurrentKeysList[0xe8];
    std::byte m_wndCategoryList[0xe8];
    std::byte m_wndViewTypeList[0xe8];
    std::byte m_wndNewKey[0x110];
    std::byte m_wndCommandsList[0x108];
    HACCEL m_hAccelTable;
    LPACCEL m_lpAccel;
    void* m_pSelEntry;
    int m_nAccelSize;
    int m_flagA0C;
    void* m_pParentFrame;
    void* m_pRibbonBar;
    void* m_pSelTemplate;
    void* m_pSelButton;
};

static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_strDescription) == 0x170,
              "DoDataExchange: description CString at +0x170");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_strAssignedTo) == 0x178,
              "DoDataExchange: assigned-to CString at +0x178");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_wndAssignedToTitle) == 0x180,
              "DoDataExchange: assigned-to title control at +0x180");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_wndViewIcon) == 0x268,
              "DoDataExchange: view icon control at +0x268");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_wndRemoveButton) == 0x350,
              "DoDataExchange: remove button at +0x350");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_wndAssignButton) == 0x438,
              "DoDataExchange: assign button at +0x438");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_wndCurrentKeysList) == 0x520,
              "DoDataExchange: current-keys list at +0x520");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_wndCategoryList) == 0x608,
              "DoDataExchange: category list at +0x608");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_wndViewTypeList) == 0x6f0,
              "DoDataExchange: view-type list at +0x6f0");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_wndNewKey) == 0x7d8,
              "DoDataExchange: new-key control at +0x7d8");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_wndCommandsList) == 0x8e8,
              "DoDataExchange: commands list at +0x8e8");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_hAccelTable) == 0x9f0,
              "constructor: accelerator table at +0x9f0");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_lpAccel) == 0x9f8,
              "OnAssign: accelerator array at +0x9f8");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_pSelEntry) == 0xa00,
              "constructor: selected entry at +0xa00");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_nAccelSize) == 0xa08,
              "OnAssign: accelerator count at +0xa08");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_flagA0C) == 0xa0c,
              "OnInitDialog: 32-bit flag read at +0xa0c");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_pParentFrame) == 0xa10,
              "constructor: parent frame at +0xa10");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_pRibbonBar) == 0xa18,
              "constructor: ribbon bar at +0xa18");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_pSelTemplate) == 0xa20,
              "OnAssign: selected template at +0xa20");
static_assert(offsetof(S_RibbonKeyboardCustomizeDialog, m_pSelButton) == 0xa28,
              "OnAssign: selected button at +0xa28");
static_assert(sizeof(S_RibbonKeyboardCustomizeDialog)==0xa30);
static_assert(offsetof(CWnd, m_hWnd) == 0x40,
              "AddKeyEntry: CWnd HWND at +0x40 inside the current-keys list");

constexpr int kIdcAssignedToTitle = 0x4090;
constexpr int kIdcNewShortcutKey = 0x4104;
constexpr int kIdcViewType = 0x4102;
constexpr int kIdcViewIcon = 0x408e;
constexpr int kIdcRemove = 0x4106;
constexpr int kIdcCurrentKeysList = 0x4103;
constexpr int kIdcCommandsList = 0x4101;
constexpr int kIdcCategory = 0x40d9;
constexpr int kIdcAssign = 0x4105;
constexpr int kIdcCommandDescription = 0x4082;
constexpr int kIdcAssignedTo = 0x408f;
} // namespace

extern "C" void MS_ABI impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(
    void* pDX, int nIDC, void* pWnd);
extern "C" void MS_ABI impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    void* pDX, int nIDC, void* pValue);
extern "C" void MS_ABI impl__AfxThrowInvalidArgException__YAXXZ();
extern "C" int MS_ABI impl__EnableWindow_CWnd__QEAAHH_Z(CWnd* pThis, int bEnable);
extern "C" void* MS_ABI impl___0CMFCAcceleratorKey__QEAA_PEAUtagACCEL___Z(
    void* pThis, LPACCEL pAccel);
extern "C" void MS_ABI impl__Format_CMFCAcceleratorKey__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
    const void* pThis, CString* str);


extern "C" {
void OpenMfcReleaseDialogExBackground(CDialogEx*);
void* MS_ABI impl___0CDialogEx__QEAA_IPEAVCWnd___Z(CDialogEx*,UINT,CWnd*);
void MS_ABI impl___1CDialogImpl__MEAA_XZ(void*);
void MS_ABI impl___1CDialog__UEAA_XZ(CDialog*);
int MS_ABI impl__OnInitDialog_CDialog__UEAAHXZ(CDialog*);
void* MS_ABI impl___0CMFCAcceleratorKeyAssignCtrl__QEAA_XZ(void*);
void MS_ABI impl___1CMFCAcceleratorKeyAssignCtrl__UEAA_XZ(void*);
void MS_ABI impl__ResetKey_CMFCAcceleratorKeyAssignCtrl__QEAAXXZ(void*);
int MS_ABI impl__UpdateAccelTable_CKeyboardManager__QEAAHPEAVCMultiDocTemplate__PEAUtagACCEL__HPEAVCFrameWnd___Z(void*,void*,LPACCEL,int,CFrameWnd*);
void MS_ABI impl__ResetAll_CKeyboardManager__QEAAXXZ(CKeyboardManager*);
extern void* impl__afxKeyboardManager__3PEAVCKeyboardManager__EA;
extern unsigned int impl__AFX_WM_RESETKEYBOARD__3IA;
CMFCRibbonCategory* MS_ABI impl__GetCategory_CMFCRibbonBar__QEBAPEAVCMFCRibbonCategory__H_Z(const CMFCRibbonBar*,int);
int MS_ABI impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(CString*,const wchar_t*,int,wchar_t);
void MS_ABI impl__AddKeyEntry_CMFCRibbonKeyboardCustomizeDialog__IEAAXPEAUtagACCEL___Z(void*,LPACCEL);
void MS_ABI impl__OnSelchangeCurrentKeysList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
void MS_ABI impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
void MS_ABI impl__OnSelchangeCategory_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
void MS_ABI impl__OnSelchangeViewType_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
void MS_ABI impl__OnUpdateNewShortcutKey_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void*);
}
namespace {
CString& Description(S_RibbonKeyboardCustomizeDialog* s) { return *reinterpret_cast<CString*>(s->m_strDescription); }
CString& Assigned(S_RibbonKeyboardCustomizeDialog* s) { return *reinterpret_cast<CString*>(s->m_strAssignedTo); }
ACCEL& NewKey(S_RibbonKeyboardCustomizeDialog* s) { return Field<ACCEL>(s->m_wndNewKey,0xec); }
BOOL Defined(S_RibbonKeyboardCustomizeDialog* s) { return Field<BOOL>(s->m_wndNewKey,0xe8); }
void RetargetEntry(S_RibbonKeyboardCustomizeDialog* s,ACCEL* oldEntry,ACCEL* newEntry,int rows) {
    for(int row=0;row<rows;++row) if(Msg(s->m_wndCurrentKeysList,LB_GETITEMDATA,row)==reinterpret_cast<LPARAM>(oldEntry)) {
        Msg(s->m_wndCurrentKeysList,LB_SETITEMDATA,row,reinterpret_cast<LPARAM>(newEntry));
        break;
    }
}
void UpdateTable(S_RibbonKeyboardCustomizeDialog* s) {
    impl__UpdateAccelTable_CKeyboardManager__QEAAHPEAVCMultiDocTemplate__PEAUtagACCEL__HPEAVCFrameWnd___Z(impl__afxKeyboardManager__3PEAVCKeyboardManager__EA,s->m_pSelTemplate,s->m_lpAccel,s->m_nAccelSize,nullptr);
}
}

// Symbol: ??0CMFCRibbonKeyboardCustomizeDialog@@QEAA@PEAVCMFCRibbonBar@@PEAVCWnd@@@Z
extern "C" void* MS_ABI impl___0CMFCRibbonKeyboardCustomizeDialog__QEAA_PEAVCMFCRibbonBar__PEAVCWnd___Z(
    void* pThis, void* ribbonBar, void* parent) {
    // Retail 0x10cc20; the auto-populate flag at +0xa0c is intentionally untouched.
    impl___0CDialogEx__QEAA_IPEAVCWnd___Z(static_cast<CDialogEx*>(pThis),0x42b4,static_cast<CWnd*>(parent));
    Install(pThis,g_retailVft_CMFCRibbonKeyboardCustomizeDialog);
    auto* self=static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    new(self->m_strDescription) CString;
    new(self->m_strAssignedTo) CString;
    Control(self->m_wndAssignedToTitle,g_retailVft_CStatic);
    Control(self->m_wndViewIcon,g_retailVft_CStatic);
    Control(self->m_wndRemoveButton,g_retailVft_CButton);
    Control(self->m_wndAssignButton,g_retailVft_CButton);
    Control(self->m_wndCurrentKeysList,g_retailVft_CListBox);
    Control(self->m_wndCategoryList,g_retailVft_CListBox);
    Control(self->m_wndViewTypeList,g_retailVft_CComboBox);
    impl___0CMFCAcceleratorKeyAssignCtrl__QEAA_XZ(self->m_wndNewKey);
    Install(self->m_wndNewKey,g_retailVft_CMFCAcceleratorKeyAssignCtrl);
    impl___0CMFCRibbonCommandsListBox__QEAA_PEAVCMFCRibbonBar__HHH_Z(self->m_wndCommandsList,ribbonBar,FALSE,FALSE,TRUE);
    Description(self)=L"";
    Assigned(self)=L"";
    self->m_pRibbonBar=ribbonBar;
    self->m_pParentFrame=impl__GetParentFrame_CWnd__QEBAPEAVCFrameWnd__XZ(static_cast<CWnd*>(ribbonBar));
    self->m_hAccelTable=nullptr;
    self->m_lpAccel=nullptr;
    self->m_nAccelSize=0;
    self->m_pSelTemplate=nullptr;
    self->m_pSelButton=nullptr;
    self->m_pSelEntry=nullptr;
    return pThis;
}

// Symbol: ??1CMFCRibbonKeyboardCustomizeDialog@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonKeyboardCustomizeDialog__UEAA_XZ(void* pThis) {
    // Retail 0x10ce40: the accelerator handle is borrowed, the copied array is owned.
    Install(pThis,g_retailVft_CMFCRibbonKeyboardCustomizeDialog);
    auto* self=static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    std::free(self->m_lpAccel);
    impl___1CMFCRibbonCommandsListBox__UEAA_XZ(self->m_wndCommandsList);
    impl___1CMFCAcceleratorKeyAssignCtrl__UEAA_XZ(self->m_wndNewKey);
    impl___1CComboBox__UEAA_XZ(reinterpret_cast<CComboBox*>(self->m_wndViewTypeList));
    impl___1CListBox__UEAA_XZ(reinterpret_cast<CListBox*>(self->m_wndCategoryList));
    impl___1CListBox__UEAA_XZ(reinterpret_cast<CListBox*>(self->m_wndCurrentKeysList));
    impl___1CButton__UEAA_XZ(reinterpret_cast<CButton*>(self->m_wndAssignButton));
    impl___1CButton__UEAA_XZ(reinterpret_cast<CButton*>(self->m_wndRemoveButton));
    impl___1CStatic__UEAA_XZ(reinterpret_cast<CStatic*>(self->m_wndViewIcon));
    impl___1CStatic__UEAA_XZ(reinterpret_cast<CStatic*>(self->m_wndAssignedToTitle));
    Assigned(self).~CString();
    Description(self).~CString();
    // CDialogEx's inline teardown destroys its brush and CDialogImpl before CDialog.
    if(auto brush=Field<HBRUSH>(pThis,0x148)) ::DeleteObject(brush);
    OpenMfcReleaseDialogExBackground(static_cast<CDialogEx*>(pThis));
    impl___1CDialogImpl__MEAA_XZ(static_cast<char*>(pThis)+0x158);
    impl___1CDialog__UEAA_XZ(static_cast<CDialog*>(pThis));
}

// Symbol: ?AddKeyEntry@CMFCRibbonKeyboardCustomizeDialog@@IEAAXPEAUtagACCEL@@@Z
extern "C" void MS_ABI impl__AddKeyEntry_CMFCRibbonKeyboardCustomizeDialog__IEAAXPEAUtagACCEL___Z(
    void* pThis, LPACCEL pEntry) {
    if (pEntry == nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }

    auto* self = static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    struct {
        void* vfptr;
        LPACCEL m_lpAccel;
    } helper;
    impl___0CMFCAcceleratorKey__QEAA_PEAUtagACCEL___Z(&helper, pEntry);

    CString text;
    impl__Format_CMFCAcceleratorKey__QEBAXAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        &helper, &text);

    HWND hKeys = reinterpret_cast<CWnd*>(self->m_wndCurrentKeysList)->m_hWnd;
    const int index = static_cast<int>(::SendMessage(
        hKeys, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(text.GetString())));
    ::SendMessage(hKeys, LB_SETITEMDATA,
                  static_cast<WPARAM>(static_cast<INT_PTR>(index)),
                  reinterpret_cast<LPARAM>(pEntry));
}

// Symbol: ?DoDataExchange@CMFCRibbonKeyboardCustomizeDialog@@MEAAXPEAVCDataExchange@@@Z
extern "C" void MS_ABI impl__DoDataExchange_CMFCRibbonKeyboardCustomizeDialog__MEAAXPEAVCDataExchange___Z(
    void* pThis, void* pDX) {
    auto* self = static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcAssignedToTitle, self->m_wndAssignedToTitle);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcNewShortcutKey, self->m_wndNewKey);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcViewType, self->m_wndViewTypeList);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcViewIcon, self->m_wndViewIcon);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcRemove, self->m_wndRemoveButton);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcCurrentKeysList, self->m_wndCurrentKeysList);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcCommandsList, self->m_wndCommandsList);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcCategory, self->m_wndCategoryList);
    impl__DDX_Control__YAXPEAVCDataExchange__HAEAVCWnd___Z(pDX, kIdcAssign, self->m_wndAssignButton);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        pDX, kIdcCommandDescription, self->m_strDescription);
    impl__DDX_Text__YAXPEAVCDataExchange__HAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL___Z(
        pDX, kIdcAssignedTo, self->m_strAssignedTo);
}

// Symbol: ?OnAssign@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnAssign_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void* pThis) {
    // Retail 0x10d430.
    auto* self=static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    Ensure(self->m_lpAccel && self->m_pSelButton && Defined(self));
    auto& key=NewKey(self);
    key.cmd=static_cast<WORD>(static_cast<CMFCRibbonBaseElement*>(self->m_pSelButton)->m_nID);
    ACCEL* old=self->m_lpAccel;
    self->m_lpAccel=static_cast<LPACCEL>(impl___2_YAPEAX_K_Z(std::size_t(self->m_nAccelSize+1)*sizeof(ACCEL)));
    Ensure(self->m_lpAccel!=nullptr);
    std::memcpy(self->m_lpAccel,old,std::size_t(self->m_nAccelSize)*sizeof(ACCEL));
    int rows=static_cast<int>(Msg(self->m_wndCurrentKeysList,LB_GETCOUNT));
    for(int i=0;i<self->m_nAccelSize;++i) RetargetEntry(self,old+i,self->m_lpAccel+i,rows);
    self->m_lpAccel[self->m_nAccelSize++]=key;
    std::free(old);
    UpdateTable(self);
    impl__AddKeyEntry_CMFCRibbonKeyboardCustomizeDialog__IEAAXPEAUtagACCEL___Z(pThis,self->m_lpAccel+self->m_nAccelSize-1);
    impl__ResetKey_CMFCAcceleratorKeyAssignCtrl__QEAAXXZ(self->m_wndNewKey);
    impl__OnUpdateNewShortcutKey_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(pThis);
    ::SetFocus(W(self->m_wndCommandsList)->m_hWnd);
}

// Symbol: ?OnInitDialog@CMFCRibbonKeyboardCustomizeDialog@@MEAAHXZ
extern "C" int MS_ABI impl__OnInitDialog_CMFCRibbonKeyboardCustomizeDialog__MEAAHXZ(void* pThis) {
    // Retail 0x10d080.
    impl__OnInitDialog_CDialog__UEAAHXZ(static_cast<CDialog*>(pThis));
    Ensure(impl__afxKeyboardManager__3PEAVCKeyboardManager__EA!=nullptr);
    auto* self=static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    auto* bar=static_cast<CMFCRibbonBar*>(self->m_pRibbonBar);
    if(bar->m_pMainCategory) Msg(self->m_wndCategoryList,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(bar->m_pMainCategory->m_strName.GetString()));
    for(auto* category:openmfc::ribbon::Array(bar->m_arCategories)) Msg(self->m_wndCategoryList,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(category->m_strName.GetString()));
    if(Msg(self->m_wndCategoryList,LB_GETCOUNT)>0) {
        Msg(self->m_wndCategoryList,LB_SETCURSEL,0);
        impl__OnSelchangeCategory_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(pThis);
    }
    auto* module=impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ();
    if(self->m_flagA0C) {
        auto* app=Field<CWinApp*>(module,8);
        void* manager=app->m_pDocManager;
        if(manager) {
            void* pos=VSlot<void* (MS_ABI*)(void*)>(manager,0x30)(manager);
            while(pos) {
                void* doc=VSlot<void* (MS_ABI*)(void*,void**)>(manager,0x38)(manager,&pos);
                if(!openmfc::ribbon_side::IsKindOf(doc,"CMultiDocTemplate") || !Field<HACCEL>(doc,0xf8)) continue;
                bool duplicate=false;
                for(int i=0;i<Msg(self->m_wndViewTypeList,CB_GETCOUNT);++i) {
                    void* prior=reinterpret_cast<void*>(Msg(self->m_wndViewTypeList,CB_GETITEMDATA,i));
                    if(prior && Field<UINT>(prior,0x98)==Field<UINT>(doc,0x98)) { duplicate=true; break; }
                }
                if(duplicate) continue;
                CString name;
                VSlot<BOOL (MS_ABI*)(void*,CString*,int)>(doc,0xd8)(doc,&name,2);
                int index=static_cast<int>(Msg(self->m_wndViewTypeList,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(name.GetString())));
                Msg(self->m_wndViewTypeList,CB_SETITEMDATA,index,reinterpret_cast<LPARAM>(doc));
            }
        }
    }
    void* frame=self->m_pParentFrame;
    if(frame && openmfc::ribbon_side::IsKindOf(frame,"CFrameWnd") && Field<HACCEL>(frame,0xf8)) {
        CString name;
        Ensure(Load(name,0x3ef2));
        int index=static_cast<int>(Msg(self->m_wndViewTypeList,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(name.GetString())));
        Msg(self->m_wndViewTypeList,CB_SETITEMDATA,index,0);
        Msg(self->m_wndViewTypeList,CB_SETCURSEL,index);
        impl__OnSelchangeViewType_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(pThis);
    }
    if(Msg(self->m_wndViewTypeList,CB_GETCURSEL)==CB_ERR) {
        Msg(self->m_wndViewTypeList,CB_SETCURSEL,0);
        impl__OnSelchangeViewType_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(pThis);
    }
    return TRUE;
}

// Symbol: ?OnRemove@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnRemove_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void* pThis) {
    // Retail 0x10d8b0: refresh rebuilds the key list after replacing the array.
    auto* self=static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    Ensure(self->m_pSelEntry && self->m_lpAccel);
    ACCEL* old=self->m_lpAccel;
    self->m_lpAccel=static_cast<LPACCEL>(impl___2_YAPEAX_K_Z(std::size_t(self->m_nAccelSize-1)*sizeof(ACCEL)));
    Ensure(self->m_lpAccel!=nullptr);
    int rows=static_cast<int>(Msg(self->m_wndCurrentKeysList,LB_GETCOUNT));
    int destination=0;
    for(int i=0;i<self->m_nAccelSize;++i) if(old+i!=self->m_pSelEntry) {
        self->m_lpAccel[destination]=old[i];
        RetargetEntry(self,old+i,self->m_lpAccel+destination,rows);
        ++destination;
    }
    std::free(old);
    --self->m_nAccelSize;
    UpdateTable(self);
    impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(pThis);
    ::SetFocus(W(self->m_wndCommandsList)->m_hWnd);
}

// Symbol: ?OnResetAll@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnResetAll_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void* pThis) {
    // Retail 0x10da50.
    CString prompt;
    Ensure(Load(prompt,0x3ef3));
    if(impl__AfxMessageBox__YAHPEB_WII_Z(prompt,0x24,0)!=IDYES) return;
    auto* self=static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    impl__ResetAll_CKeyboardManager__QEAAXXZ(static_cast<CKeyboardManager*>(impl__afxKeyboardManager__3PEAVCKeyboardManager__EA));
    if(self->m_pParentFrame) Msg(self->m_pParentFrame,impl__AFX_WM_RESETKEYBOARD__3IA);
    impl__OnSelchangeViewType_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(pThis);
    impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(pThis);
}

// Symbol: ?OnSelchangeCategory@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeCategory_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void* pThis) {
    // Retail 0x10d640.
    impl__UpdateData_CWnd__QEAAHH_Z(W(pThis),TRUE);
    auto* self=static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    int index=static_cast<int>(Msg(self->m_wndCategoryList,LB_GETCURSEL));
    auto* bar=static_cast<CMFCRibbonBar*>(self->m_pRibbonBar);
    CMFCRibbonCategory* category=bar->m_pMainCategory;
    if(!category || --index>=0) category=impl__GetCategory_CMFCRibbonBar__QEBAPEAVCMFCRibbonCategory__H_Z(bar,index);
    impl__FillFromCategory_CMFCRibbonCommandsListBox__QEAAXPEAVCMFCRibbonCategory___Z(self->m_wndCommandsList,category);
    Enable(self->m_wndNewKey,FALSE);
    if(Msg(self->m_wndCommandsList,LB_GETCOUNT)>0) {
        Msg(self->m_wndCommandsList,LB_SETCURSEL,0);
        impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(pThis);
    }
}

// Symbol: ?OnSelchangeCommandsList@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void* pThis) {
    // Retail 0x10d6f0.
    auto* self=static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    Description(self).Empty();
    Msg(self->m_wndCurrentKeysList,LB_RESETCONTENT);
    impl__OnSelchangeCurrentKeysList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(pThis);
    int index=static_cast<int>(Msg(self->m_wndCommandsList,LB_GETCURSEL));
    BOOL enabled=index!=LB_ERR;
    if(!enabled) self->m_pSelButton=nullptr;
    else {
        auto* element=reinterpret_cast<CMFCRibbonBaseElement*>(Msg(self->m_wndCommandsList,LB_GETITEMDATA,index));
        self->m_pSelButton=element;
        auto* frame=impl__GetTopLevelFrame_CWnd__QEBAPEAVCFrameWnd__XZ(W(pThis));
        if(frame && frame->m_hWnd) VSlot<void (MS_ABI*)(void*,UINT,CString*)>(frame,0x2f8)(frame,element->m_nID,&Description(self));
        if(self->m_lpAccel) for(int i=0;i<self->m_nAccelSize;++i) if(self->m_lpAccel[i].cmd==element->m_nID)
            impl__AddKeyEntry_CMFCRibbonKeyboardCustomizeDialog__IEAAXPEAUtagACCEL___Z(pThis,self->m_lpAccel+i);
    }
    Enable(self->m_wndNewKey,enabled);
    impl__UpdateData_CWnd__QEAAHH_Z(W(pThis),FALSE);
}

// Symbol: ?OnSelchangeCurrentKeysList@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeCurrentKeysList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(
    void* pThis) {
    auto* self = static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    auto* keys = reinterpret_cast<CWnd*>(self->m_wndCurrentKeysList);
    const int index = static_cast<int>(::SendMessage(keys->m_hWnd, LB_GETCURSEL, 0, 0));
    if (index == LB_ERR) {
        self->m_pSelEntry = nullptr;
        impl__EnableWindow_CWnd__QEAAHH_Z(
            reinterpret_cast<CWnd*>(self->m_wndRemoveButton), FALSE);
        return;
    }

    self->m_pSelEntry = reinterpret_cast<void*>(::SendMessage(
        keys->m_hWnd, LB_GETITEMDATA, static_cast<WPARAM>(index), 0));
    if (self->m_pSelEntry == nullptr) {
        impl__AfxThrowInvalidArgException__YAXXZ();
        return;
    }
    impl__EnableWindow_CWnd__QEAAHH_Z(
        reinterpret_cast<CWnd*>(self->m_wndRemoveButton), TRUE);
}

// Symbol: ?OnSelchangeViewType@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnSelchangeViewType_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void* pThis) {
    // Retail 0x10db40.
    auto* self=static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    self->m_hAccelTable=nullptr;
    self->m_pSelTemplate=nullptr;
    if(self->m_lpAccel) { std::free(self->m_lpAccel); self->m_lpAccel=nullptr; }
    int index=static_cast<int>(Msg(self->m_wndViewTypeList,CB_GETCURSEL));
    if(index==CB_ERR) { Msg(self->m_wndViewIcon,STM_SETICON,0); return; }
    void* doc=reinterpret_cast<void*>(Msg(self->m_wndViewTypeList,CB_GETITEMDATA,index));
    HICON icon=nullptr;
    if(doc) {
        auto id=MAKEINTRESOURCEW(Field<WORD>(doc,0x98));
        icon=::LoadIconW(impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(id,RT_GROUP_ICON),id);
        self->m_hAccelTable=Field<HACCEL>(doc,0xf8);
    } else if(self->m_pParentFrame && openmfc::ribbon_side::IsKindOf(self->m_pParentFrame,"CFrameWnd")) {
        icon=reinterpret_cast<HICON>(::GetClassLongPtrW(W(self->m_pParentFrame)->m_hWnd,GCLP_HICON));
        self->m_hAccelTable=Field<HACCEL>(self->m_pParentFrame,0xf8);
    }
    if(!icon) icon=::LoadIconW(nullptr,IDI_APPLICATION);
    Msg(self->m_wndViewIcon,STM_SETICON,reinterpret_cast<WPARAM>(icon));
    Ensure(self->m_hAccelTable!=nullptr);
    self->m_nAccelSize=::CopyAcceleratorTableW(self->m_hAccelTable,nullptr,0);
    self->m_lpAccel=static_cast<LPACCEL>(impl___2_YAPEAX_K_Z(std::size_t(self->m_nAccelSize)*sizeof(ACCEL)));
    Ensure(self->m_lpAccel!=nullptr);
    ::CopyAcceleratorTableW(self->m_hAccelTable,self->m_lpAccel,self->m_nAccelSize);
    self->m_pSelTemplate=doc;
    impl__OnSelchangeCommandsList_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(pThis);
}

// Symbol: ?OnUpdateNewShortcutKey@CMFCRibbonKeyboardCustomizeDialog@@IEAAXXZ
extern "C" void MS_ABI impl__OnUpdateNewShortcutKey_CMFCRibbonKeyboardCustomizeDialog__IEAAXXZ(void* pThis) {
    // Retail 0x10ddc0: only FVIRTKEY/FSHIFT/FCONTROL/FALT participate in matching.
    auto* self=static_cast<S_RibbonKeyboardCustomizeDialog*>(pThis);
    Assigned(self).Empty();
    impl__ShowWindow_CWnd__QEAAHH_Z(W(self->m_wndAssignedToTitle),SW_HIDE);
    Enable(self->m_wndAssignButton,FALSE);
    if(Defined(self)) {
        Ensure(self->m_lpAccel!=nullptr);
        auto& key=NewKey(self);
        ACCEL* match=nullptr;
        for(int i=0;i<self->m_nAccelSize;++i) if(self->m_lpAccel[i].key==key.key && ((self->m_lpAccel[i].fVirt^key.fVirt)&0x1d)==0) { match=self->m_lpAccel+i; break; }
        if(match) {
            auto* element=impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(static_cast<CMFCRibbonBar*>(self->m_pRibbonBar),match->cmd,FALSE,FALSE);
            if(element) {
                Assigned(self)=element->m_strText;
                if(Assigned(self).IsEmpty()) {
                    VSlot<void (MS_ABI*)(void*)>(element,0x368)(element);
                    // CString is returned by value in a hidden result slot.
                    alignas(CString) unsigned char storage[sizeof(CString)];
                    auto* tooltip=reinterpret_cast<CString*>(storage);
                    VSlot<CString* (MS_ABI*)(void*,CString*)>(element,0x190)(element,tooltip);
                    Assigned(self)=*tooltip;
                    tooltip->~CString();
                }
            } else {
                Assigned(self)=L"????";
                CString resource;
                Load(resource,match->cmd);
                if(!resource.IsEmpty()) impl__AfxExtractSubString__YAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__PEB_WH_W_Z(&Assigned(self),resource,1,L'\n');
            }
        } else {
            Ensure(Load(Assigned(self),0x3e89));
            Enable(self->m_wndAssignButton,TRUE);
        }
        impl__ShowWindow_CWnd__QEAAHH_Z(W(self->m_wndAssignedToTitle),SW_SHOW);
    }
    impl__UpdateData_CWnd__QEAAHH_Z(W(pThis),FALSE);
}
