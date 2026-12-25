// COccManager: ActiveX controls in dialog templates, their navigation with the
// keyboard and their events.
//
// Windows cannot create such controls: an item whose class is a CLSID in braces
// is taken out of the template (PreCreateDialog), and the control is created
// when the dialog exists (CreateDlgControls). Its data comes from the DLGINIT
// resource that belongs to the dialog.

#include "openmfc/afxole.h"
#include "detail/OleDataBinding.h"
#include "detail/RegcoreSupport.h"
#include "detail/CControlCreationInfoSupport.h"
#include "detail/CControlSiteFactoryMgrSupport.h"
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/VirtualCall.h"

#include <olectl.h>

#include <algorithm>
#include <cstring>
#include <memory>
#include <vector>

#ifdef __GNUC__
#  define MS_ABI __attribute__((ms_abi))
#else
#  define MS_ABI
#endif

// core/window
extern "C" int MS_ABI impl__InitControlContainer_CWnd__IEAAHH_Z(CWnd* pThis, int bCreateFromResource);
// core/ole/COleControlContainer.cpp
extern "C" int MS_ABI impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
    COleControlContainer* pThis, CWnd* pWndCtrl, const GUID* pClsid, const wchar_t* lpszWindowName,
    unsigned long dwStyle, const RECT* prect, unsigned int nID, CFile* pPersist,
    int bStorage, wchar_t* bstrLicKey, COleControlSite** ppSite);
extern "C" void MS_ABI impl__FreezeAllEvents_COleControlContainer__QEAAXH_Z(
    COleControlContainer* pThis, int bFreeze);
// core/ole/COleControlSite.cpp
extern "C" void MS_ABI impl__FreezeEvents_COleControlSite__QEAAXH_Z(COleControlSite* pThis, int bFreeze);
extern "C" unsigned long MS_ABI impl__GetDefBtnCode_COleControlSite__QEAAKXZ(COleControlSite* pThis);
extern "C" void MS_ABI impl__SendMnemonic_COleControlSite__QEAAXPEAUtagMSG___Z(COleControlSite*, MSG*);
extern "C" int MS_ABI impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(
    COleControlSite* pThis, MSG* pMsg);
extern "C" void MS_ABI impl__SetDefaultButton_COleControlSite__QEAAXH_Z(COleControlSite* pThis, int bDefault);
// core/runtime
extern "C" int MS_ABI impl__OnEvent_CCmdTarget__QEAAHIPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z(
    CCmdTarget* pThis, unsigned int idCtrl, void* pEvent, void* pHandlerInfo);
extern "C" HINSTANCE MS_ABI impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(
    const wchar_t* lpszResource, const wchar_t* lpszType);

extern "C" int MS_ABI impl__CreateDlgControl_COccManager__IEAAHPEAVCWnd__PEAUHWND____HPEAUDLGITEMTEMPLATE__GPEAEKPEAPEAU3__Z(
    void* pThis, CWnd* pWndParent, HWND hwAfter, int bDialogEx, DLGITEMTEMPLATE* pDlgItem,
    unsigned short nMsg, unsigned char* lpData, unsigned long cb, HWND* phWnd);
extern "C" void MS_ABI impl__BindControls_COccManager__IEAAXPEAVCWnd___Z(void* pThis, CWnd* pWndParent);
extern "C" void MS_ABI impl__UIDeactivateIfNecessary_COccManager__KAXPEAVCWnd__0_Z(CWnd* pWndOldFocus, CWnd* pWndNewFocus);

namespace {

// ---- Dialog templates, as the Windows SDK describes them ----

#pragma pack(push, 1)
struct ExtendedTemplate {   // DLGTEMPLATEEX up to its variable part
    WORD version, signature;
    DWORD helpID, exStyle, style;
    WORD items;
    short x, y, cx, cy;
};
struct ExtendedItem {       // DLGITEMTEMPLATEEX, likewise
    DWORD helpID, exStyle, style;
    short x, y, cx, cy;
    DWORD id;
};
#pragma pack(pop)

bool IsExtended(const DLGTEMPLATE* dialog) {
    return reinterpret_cast<const ExtendedTemplate*>(dialog)->signature == 0xFFFF;
}

void SetItemCount(DLGTEMPLATE* dialog, WORD count) {
    if (IsExtended(dialog)) reinterpret_cast<ExtendedTemplate*>(dialog)->items = count;
    else dialog->cdit = count;
}

const WORD* SkipText(const WORD* text) {
    while (*text++) {}
    return text;
}

// A menu, class or title is a text or 0xFFFF and a number.
const WORD* SkipTextOrNumber(const WORD* text) { return *text == 0xFFFF ? text + 2 : SkipText(text); }

const BYTE* Align(const void* position) {
    return reinterpret_cast<const BYTE*>((reinterpret_cast<UINT_PTR>(position) + 3) & ~UINT_PTR{3});
}

// One item of a template of either format.
struct DialogItem {
    DialogItem(const BYTE* position, bool extended) : start(position) {
        if (extended) {
            const auto* item = reinterpret_cast<const ExtendedItem*>(position);
            helpID = item->helpID;
            style = item->style;
            id = item->id;
            units = {item->x, item->y, item->x + item->cx, item->y + item->cy};
            className = reinterpret_cast<const WORD*>(item + 1);
        } else {
            const auto* item = reinterpret_cast<const DLGITEMTEMPLATE*>(position);
            style = item->style;
            id = item->id;
            units = {item->x, item->y, item->x + item->cx, item->y + item->cy};
            className = reinterpret_cast<const WORD*>(item + 1);
        }
        const WORD* extra = SkipTextOrNumber(SkipTextOrNumber(className));
        // Creation data counts its own size only in the old format.
        const WORD size = *extra;
        end = reinterpret_cast<const BYTE*>(extra) + (extended || !size ? sizeof(WORD) + size : size);
    }

    bool IsControl() const { return *className == L'{'; }
    bool IsAutoRadioButton() const {
        constexpr WORD buttonClass = 0x80;
        return className[0] == 0xFFFF && className[1] == buttonClass && (style & BS_TYPEMASK) == BS_AUTORADIOBUTTON;
    }

    const BYTE* start;
    const BYTE* end;
    const WORD* className;
    DWORD helpID = 0;
    DWORD style;
    DWORD id;
    RECT units;
};

std::vector<DialogItem> ItemsOf(const DLGTEMPLATE* dialog) {
    const bool extended = IsExtended(dialog);
    const auto* header = reinterpret_cast<const ExtendedTemplate*>(dialog);
    const WORD* text = extended ? reinterpret_cast<const WORD*>(header + 1) : reinterpret_cast<const WORD*>(dialog + 1);
    const DWORD style = extended ? header->style : dialog->style;
    text = SkipTextOrNumber(text);                    // menu
    text = SkipTextOrNumber(text);                    // class
    text = SkipText(text);                            // title
    if (style & DS_SETFONT) text = SkipText(text + (extended ? 3 : 1));  // size, weight and flags, then the name

    std::vector<DialogItem> items;
    const WORD count = extended ? header->items : dialog->cdit;
    const BYTE* position = Align(text);
    for (WORD i = 0; i < count; ++i) {
        items.emplace_back(position, extended);
        position = Align(items.back().end);
    }
    return items;
}

// m_ppOleDlgItems has an entry for every item of the original template: null
// for a window, else the item of the control. This follows the last one.
DLGITEMTEMPLATE* const kEndOfItems = reinterpret_cast<DLGITEMTEMPLATE*>(-1);

struct FreeTemplate {
    void operator()(DLGTEMPLATE* dialog) const { ::GlobalFree(dialog); }
};

// ---- DLGINIT data ----

struct InitRecord {         // header of a record; its data follows
    WORD id;
    WORD message;
    DWORD size;
};
constexpr WORD kLoadFromStream = 0x376;     // WM_OCC_ messages of afxpriv.h
constexpr WORD kLoadFromStorage = 0x377;
constexpr WORD kInitNew = 0x378;
constexpr WORD kLoadFromStreamEx = 0x37A;   // with data bindings
constexpr WORD kLoadFromStorageEx = 0x37B;

bool IsControlRecord(WORD message) {
    return (message >= kLoadFromStream && message <= kInitNew) ||
           message == kLoadFromStreamEx || message == kLoadFromStorageEx;
}

// Reads values that need not be aligned.
class InitData {
public:
    InitData(const BYTE* data, std::size_t size) : position_(data), end_(data + size) {}

    const BYTE* Position() const { return position_; }
    std::size_t Left() const { return static_cast<std::size_t>(end_ - position_); }

    template<class T> bool Read(T& value) {
        if (Left() < sizeof(T)) return false;
        std::memcpy(&value, position_, sizeof(T));
        position_ += sizeof(T);
        return true;
    }
    bool Skip(std::size_t size) {
        if (size > Left()) return false;
        position_ += size;
        return true;
    }

private:
    const BYTE* position_;
    const BYTE* end_;
};

struct FreeString {
    void operator()(OLECHAR* text) const { ::SysFreeString(text); }
};
using String = std::unique_ptr<OLECHAR, FreeString>;

// The license key: a number of characters, then the characters.
bool ReadLicense(InitData& data, String& license) {
    DWORD length;
    if (!data.Read(length) || length > data.Left() / sizeof(wchar_t)) return false;
    if (length) {
        license.reset(::SysAllocStringLen(nullptr, length));
        if (!license) return false;
        std::memcpy(license.get(), data.Position(), length * sizeof(wchar_t));
    }
    return data.Skip(length * sizeof(wchar_t));
}

// The properties of a control that show data of a data source control.
class DialogBindings {
public:
    // A block with its size and two unused numbers in front of the bindings.
    bool Read(InitData& data) {
        const std::size_t available = data.Left();
        DWORD size;
        if (!data.Read(size) || size < 3 * sizeof(DWORD) || size > available) return false;
        InitData block(data.Position(), size - sizeof(size));
        if (!data.Skip(size - sizeof(size)) || !block.Skip(2 * sizeof(DWORD))) return false;
        while (block.Left()) {
            DISPID id;
            WORD control;
            if (!block.Read(id) || !block.Read(control)) return false;
            if (id != kDataSource) properties_.push_back({id, control});
            else if (!ReadDefault(block, control)) return false;
        }
        return true;
    }

    void Attach(COleControlSite* site) const {
        for (const auto& property : properties_) {
            auto* item = new CDataBoundProperty(site->m_pBindings, property.id, property.source);
            item->SetClientSite(site);
            site->m_pBindings = item;
        }
        if (source_) {
            // The source may occur later in DLGINIT. BindControls resolves the ID.
            site->m_ctlidRowSource = source_;
            site->m_strDataField = field_;
            site->m_defdispid = property_;
            site->m_dwType = type_;
        }
    }

private:
    static constexpr DISPID kDataSource = static_cast<DISPID>(0x80010001);  // DISPID_DATASOURCE of afxocc.h
    struct Property { DISPID id; WORD source; };

    // The property for the field itself also has a type and the name of the field.
    bool ReadDefault(InitData& block, WORD source) {
        if (!block.Read(property_) || !block.Read(type_) || !block.Skip(2 * sizeof(DWORD))) return false;
        const void* zero = std::memchr(block.Position(), 0, block.Left());
        if (!zero) return false;
        field_ = reinterpret_cast<const char*>(block.Position());
        source_ = source;
        return block.Skip(static_cast<const BYTE*>(zero) - block.Position() + 1);
    }

    std::vector<Property> properties_;
    WORD source_ = 0;
    DISPID property_ = DISPID_UNKNOWN;
    DWORD type_ = VT_EMPTY;
    CString field_;
};

// ---- Windows and sites ----

COleControlSite* SiteOf(const CWnd* window) { return window ? window->m_pCtrlSite : nullptr; }

DWORD DefaultButtonCode(HWND window) {
    return static_cast<DWORD>(::SendMessageW(window, WM_GETDLGCODE, 0, 0)) &
           (DLGC_DEFPUSHBUTTON | DLGC_UNDEFPUSHBUTTON);
}

}  // namespace

extern "C" void MS_ABI impl__BindControls_COccManager__IEAAXPEAVCWnd___Z(void*, CWnd* parent) {
    auto* container = parent ? parent->m_pCtrlCont : nullptr;
    if (!container) return;
    auto& list = container->m_listSitesOrWnds;
    for (auto pos = list.GetHeadPosition(); pos != nullptr;) {
        auto* entry = static_cast<COleControlSiteOrWnd*>(list.GetNext(pos));
        auto* site = entry ? entry->m_pSite : nullptr;
        if (!site) continue;
        for (auto* node = site->m_pBindings; node; node = node->GetNext()) {
            if (!node->m_ctlid) continue;
            auto* source = container->FindItem(node->m_ctlid);
            if (node->m_pDSCSite == source) continue;
            if (node->m_pDSCSite && node->m_pDSCSite->m_pDataSourceControl)
                node->m_pDSCSite->m_pDataSourceControl->BindProp(node, FALSE);
            if (source) {
                source->EnableDSC();
                if (source->m_pDataSourceControl) source->m_pDataSourceControl->BindProp(node, TRUE);
            }
            node->SetDSCSite(source);
        }
        auto id = reinterpret_cast<UINT_PTR>(site->m_pDSCSite);
        if (!id || id > MAXWORD) continue;
        site->m_pDSCSite = nullptr;
        if (auto* source = container->FindItem(static_cast<UINT>(id))) {
            source->EnableDSC();
            if (source->m_pDataSourceControl) source->m_pDataSourceControl->BindProp(site, TRUE);
        }
    }
    // Build accessors once, after all the clients have registered their fields.
    for (auto pos = list.GetHeadPosition(); pos != nullptr;) {
        auto* entry = static_cast<COleControlSiteOrWnd*>(list.GetNext(pos));
        if (entry && entry->m_pSite && entry->m_pSite->m_pDataSourceControl)
            entry->m_pSite->m_pDataSourceControl->BindColumns();
    }
}

// Symbol: ?CreateContainer@COccManager@@UEAAPEAVCOleControlContainer@@PEAVCWnd@@@Z
extern "C" COleControlContainer* MS_ABI impl__CreateContainer_COccManager__UEAAPEAVCOleControlContainer__PEAVCWnd___Z(
    void* pThis, CWnd* pWnd) {
    return new COleControlContainer(pWnd);
}

extern "C" int MS_ABI impl__CreateDlgControl_COccManager__IEAAHPEAVCWnd__PEAUHWND____HPEAUDLGITEMTEMPLATE__GPEAEKPEAPEAU3__Z(
    void* pThis, CWnd* pWndParent, HWND hwAfter, int bDialogEx, DLGITEMTEMPLATE* pDlgItem,
    unsigned short nMsg, unsigned char* lpData, unsigned long cb, HWND* phWnd) {
    if (phWnd) *phWnd = nullptr;
    if (!pWndParent || !pDlgItem) return FALSE;
    const DialogItem item(reinterpret_cast<const BYTE*>(pDlgItem), bDialogEx != FALSE);
    CLSID classID;
    if (!item.IsControl() || FAILED(::CLSIDFromString(reinterpret_cast<LPCOLESTR>(item.className), &classID)))
        return FALSE;

    InitData data(lpData, lpData ? cb : 0);
    String license;
    // Too little data for a license key belongs to the control.
    if (data.Left() >= sizeof(DWORD) && !ReadLicense(data, license)) return FALSE;
    DialogBindings bindings;
    if ((nMsg == kLoadFromStreamEx || nMsg == kLoadFromStorageEx) && !bindings.Read(data)) return FALSE;
    const bool storage = nMsg == kLoadFromStorage || nMsg == kLoadFromStorageEx;
    CMemFile state(const_cast<BYTE*>(data.Position()), static_cast<UINT>(data.Left()));

    RECT rect = item.units;
    ::MapDialogRect(pWndParent->m_hWnd, &rect);
    if (!impl__InitControlContainer_CWnd__IEAAHH_Z(pWndParent, TRUE)) return FALSE;
    COleControlSite* site = nullptr;
    if (!impl__CreateControl_COleControlContainer__QEAAHPEAVCWnd__AEBU_GUID__PEB_WKAEBUtagRECT__IPEAVCFile__HPEA_WPEAPEAVCOleControlSite___Z(
            pWndParent->m_pCtrlCont, nullptr, &classID, nullptr, item.style, &rect, LOWORD(item.id),
            nMsg == kInitNew ? nullptr : &state, storage, license.get(), &site) || !site)
        return FALSE;

    // No events until all controls of the dialog are there.
    impl__FreezeEvents_COleControlSite__QEAAXH_Z(site, TRUE);
    bindings.Attach(site);
    if (site->m_hWnd)
        ::SetWindowPos(site->m_hWnd, hwAfter, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    if (phWnd) *phWnd = site->m_hWnd;
    return TRUE;
}

namespace {

// Creates the controls whose records are in data, in the order of the template.
// The IDs in the records do not count.
BOOL CreateControls(COccManager* manager, CWnd* parent, const BYTE* data, const _AFX_OCC_DIALOG_INFO& info) {
    if (!parent || !info.m_ppOleDlgItems) return FALSE;
    const bool extended = IsExtended(info.m_pNewTemplate);
    DLGITEMTEMPLATE* const* next = info.m_ppOleDlgItems;
    HWND after = nullptr;   // a new control goes behind this window
    for (;;) {
        InitRecord record;
        std::memcpy(&record, data, sizeof(record.id));
        if (!record.id) return TRUE;
        std::memcpy(&record, data, sizeof(record));
        data += sizeof(record);
        if (IsControlRecord(record.message)) {
            for (; !*next; ++next)
                after = after ? ::GetWindow(after, GW_HWNDNEXT) : ::GetWindow(parent->m_hWnd, GW_CHILD);
            if (*next == kEndOfItems) return FALSE;   // more data than controls
            DLGITEMTEMPLATE* item = *next++;
            HWND window = nullptr;
            if (!impl__CreateDlgControl_COccManager__IEAAHPEAVCWnd__PEAUHWND____HPEAUDLGITEMTEMPLATE__GPEAEKPEAPEAU3__Z(
                    manager, parent, after, extended, item, record.message, const_cast<BYTE*>(data), record.size, &window))
                return FALSE;
            if (window) {
                if (extended)
                    ::SetWindowContextHelpId(window, DialogItem(reinterpret_cast<const BYTE*>(item), true).helpID);
                if (::GetParent(window) == parent->m_hWnd) after = window;
            }
        }
        data += record.size;
    }
}

}  // namespace

// Symbol: ?CreateDlgControls@COccManager@@UEAAHPEAVCWnd@@PEAXPEAU_AFX_OCC_DIALOG_INFO@@@Z
extern "C" int MS_ABI impl__CreateDlgControls_COccManager__UEAAHPEAVCWnd__PEAXPEAU_AFX_OCC_DIALOG_INFO___Z(
    void* pThis, CWnd* pWndParent, void* lpResource, void* pOccDialogInfo) {
    const auto* info = static_cast<const _AFX_OCC_DIALOG_INFO*>(pOccDialogInfo);
    if (!info || !info->m_pNewTemplate) return TRUE;   // no controls
    if (lpResource && !CreateControls(static_cast<COccManager*>(pThis), pWndParent,
                                      static_cast<const BYTE*>(lpResource), *info))
        return FALSE;
    if (pWndParent && pWndParent->m_pCtrlCont)
        impl__FreezeAllEvents_COleControlContainer__QEAAXH_Z(pWndParent->m_pCtrlCont, FALSE);
    impl__BindControls_COccManager__IEAAXPEAVCWnd___Z(pThis, pWndParent);
    return TRUE;
}

// Symbol: ?CreateDlgControls@COccManager@@UEAAHPEAVCWnd@@PEB_WPEAU_AFX_OCC_DIALOG_INFO@@@Z
extern "C" int MS_ABI impl__CreateDlgControls_COccManager__UEAAHPEAVCWnd__PEB_WPEAU_AFX_OCC_DIALOG_INFO___Z(
    void* pThis, CWnd* pWndParent, const wchar_t* lpszResourceName, void* pOccDialogInfo) {
    void* data = nullptr;
    if (lpszResourceName) {
        const wchar_t* type = MAKEINTRESOURCEW(240);   // RT_DLGINIT
        const HINSTANCE module = impl__AfxFindResourceHandle__YAPEAUHINSTANCE____PEB_W0_Z(lpszResourceName, type);
        if (HRSRC resource = ::FindResourceW(module, lpszResourceName, type)) {
            HGLOBAL loaded = ::LoadResource(module, resource);
            if (!loaded) return FALSE;
            data = ::LockResource(loaded);
        }
    }

    auto* info = static_cast<_AFX_OCC_DIALOG_INFO*>(pOccDialogInfo);
    const BOOL result = !data || static_cast<COccManager*>(pThis)->CreateDlgControls(pWndParent, data, info);
    if (pWndParent && pWndParent->m_pCtrlCont) pWndParent->m_pCtrlCont->FillListSitesOrWnds(info);
    return result;
}

// Symbol: ?CreateSite@COccManager@@UEAAPEAVCOleControlSite@@PEAVCOleControlContainer@@@Z
extern "C" COleControlSite* MS_ABI impl__CreateSite_COccManager__UEAAPEAVCOleControlSite__PEAVCOleControlContainer___Z(
    void* pThis, COleControlContainer* pCtrlCont) {
    return nullptr;   // for programs with a site class of their own; the other function creates the sites
}

extern "C" COleControlSite* MS_ABI impl__CreateSite_COccManager__UEAAPEAVCOleControlSite__PEAVCOleControlContainer__AEBVCControlCreationInfo___Z(
    void* pThis, COleControlContainer* pCtrlCont, const void* pCreationInfo) {
    using namespace openmfc::detail::ccontrolcreationinfo;
    if (!pCreationInfo) return nullptr;
    if (auto* site = static_cast<COccManager*>(pThis)->CreateSite(pCtrlCont)) {
        // Such a site can hold a COM object only, not a managed control.
        if (static_cast<const S_Ccontrolcreationinfo*>(pCreationInfo)->m_hk == NullHandle) return site;
        delete site;
        return nullptr;
    }
    return openmfc::detail::ControlSiteFactories().CreateSite(
        pCtrlCont, *static_cast<const CControlCreationInfo*>(pCreationInfo));
}

// Symbol: ?GetDefBtnCode@COccManager@@SAKPEAVCWnd@@@Z
extern "C" unsigned long MS_ABI impl__GetDefBtnCode_COccManager__SAKPEAVCWnd___Z(CWnd* pWnd) {
    if (!pWnd) return 0;
    if (auto* site = SiteOf(pWnd)) return impl__GetDefBtnCode_COleControlSite__QEAAKXZ(site);
    return DefaultButtonCode(pWnd->m_hWnd);
}

namespace {

// Moves through a dialog with ActiveX controls, for which Windows knows neither
// the tab order nor the mnemonics nor the default button.
class DialogNavigation {
public:
    DialogNavigation(CWnd* dialog, MSG* message)
        : dialog_(dialog), message_(message), old_(::GetFocus()) {}

    BOOL Run() {
        const HWND window = dialog_->m_hWnd;
        const HWND target = message_->hwnd;
        if (target && target != window && !::IsChild(window, target)) return ::IsDialogMessageW(window, message_);
        // The active control sees every message first.
        if (TranslateAccelerator()) return TRUE;
        const bool wasButton = old_ != window && ButtonCode(EntryAt(old_)) != 0;
        BOOL result = HandleMessage();
        if (!Alive()) return TRUE;
        if (!result) result = ::IsDialogMessageW(window, message_);
        if (!Alive()) return TRUE;
        FocusChanged();
        if (Alive()) UpdateDefaultButton(wasButton);
        return result;
    }

private:
    using Entry = COleControlSiteOrWnd;

    // Controls run code of the program, which may close the dialog.
    bool Alive() const { return ::IsWindow(window_) && dialog_->m_hWnd == window_ && dialog_->m_pCtrlCont; }
    COleControlContainer& Host() const { return *dialog_->m_pCtrlCont; }

    std::vector<Entry*> Entries() const {
        std::vector<Entry*> result;
        auto& list = Host().m_listSitesOrWnds;
        for (auto position = list.GetHeadPosition(); position != nullptr;)
            if (auto* entry = static_cast<Entry*>(list.GetNext(position))) result.push_back(entry);
        return result;
    }

    bool Exists(const Entry* entry) const {
        return entry && Alive() && dialog_->FindSiteOrWnd(entry) != nullptr;
    }

    // The control with the focus. For one without a window the dialog has it.
    Entry* EntryAt(HWND focus) const {
        if (!focus) return nullptr;
        for (auto* entry : Entries()) {
            if (focus == dialog_->m_hWnd) {
                if (entry->m_pSite && entry->m_pSite == Host().m_pSiteFocus) return entry;
            } else if (const HWND window = entry->GetSafeHwnd()) {
                if (window == focus || ::IsChild(window, focus)) return entry;
            }
        }
        return nullptr;
    }

    Entry* EntryWithID(UINT id) const {
        for (auto* entry : Entries())
            if (static_cast<UINT>(entry->m_pSite ? entry->m_pSite->GetDlgCtrlID() : ::GetDlgCtrlID(entry->m_hWnd)) == id)
                return entry;
        return nullptr;
    }

    static DWORD ButtonCode(const Entry* entry) {
        if (!entry) return 0;
        return entry->m_pSite ? impl__GetDefBtnCode_COleControlSite__QEAAKXZ(entry->m_pSite)
                              : DefaultButtonCode(entry->m_hWnd);
    }

    static void SetDefault(const Entry* entry, BOOL on) {
        if (entry->m_pSite) impl__SetDefaultButton_COleControlSite__QEAAXH_Z(entry->m_pSite, on);
        else if (DefaultButtonCode(entry->m_hWnd) & (on ? DLGC_UNDEFPUSHBUTTON : DLGC_DEFPUSHBUTTON))
            ::SendMessageW(entry->m_hWnd, BM_SETSTYLE, on ? BS_DEFPUSHBUTTON : BS_PUSHBUTTON, TRUE);
    }

    bool TranslateAccelerator() const {
        const auto* entry = old_ == dialog_->m_hWnd ? nullptr : EntryAt(old_);
        auto* active = entry && entry->m_pSite ? entry->m_pSite->m_pActiveObject : nullptr;
        if (!active) return false;
        active->AddRef();
        const HRESULT result = active->TranslateAccelerator(message_);
        active->Release();
        return result == S_OK || !Alive();
    }

    BOOL HandleMessage() {
        if (message_->message != WM_KEYDOWN && message_->message != WM_CHAR && message_->message != WM_SYSCHAR)
            return FALSE;
        Entry* current = EntryAt(old_);
        // What the window with the focus wants for itself.
        const LRESULT wanted = old_ && old_ != dialog_->m_hWnd
            ? ::SendMessageW(old_, WM_GETDLGCODE, message_->wParam, reinterpret_cast<LPARAM>(message_)) : 0;
        switch (message_->message) {
        case WM_KEYDOWN:
            return HandleKey(current, wanted);
        case WM_CHAR:
            return !(wanted & (DLGC_WANTCHARS | DLGC_WANTALLKEYS)) && HandleMnemonic(current);
        default:
            return HandleMnemonic(current);
        }
    }

    BOOL HandleKey(Entry* current, LRESULT wanted) {
        switch (message_->wParam) {
        case VK_TAB:
            return current && !(wanted & DLGC_WANTTAB) &&
                   Select(dialog_->GetNextDlgTabItem(current, ::GetKeyState(VK_SHIFT) < 0));
        case VK_LEFT:
        case VK_UP:
            return current && !(wanted & DLGC_WANTARROWS) && SelectInGroup(dialog_->GetPrevDlgGroupItem(current));
        case VK_RIGHT:
        case VK_DOWN:
            return current && !(wanted & DLGC_WANTARROWS) && SelectInGroup(dialog_->GetNextDlgGroupItem(current));
        case VK_RETURN:
            if (wanted & DLGC_WANTALLKEYS) return FALSE;
            // Only a button with a window can take the place of the default button.
            return Click(old_ != dialog_->m_hWnd && (ButtonCode(current) & DLGC_DEFPUSHBUTTON)
                             ? current : EntryWithID(DefaultID()));
        case VK_ESCAPE:
            return !(wanted & DLGC_WANTALLKEYS) && Click(EntryWithID(IDCANCEL));
        default:
            return FALSE;
        }
    }

    UINT DefaultID() const {
        const LRESULT id = ::SendMessageW(dialog_->m_hWnd, DM_GETDEFID, 0, 0);
        return HIWORD(id) == DC_HASDEFID ? LOWORD(id) : IDOK;
    }

    BOOL Select(Entry* entry) {
        if (!entry) return FALSE;
        if (entry->m_pSite) {
            entry->m_pSite->SetFocus(message_);
            return TRUE;
        }
        const HWND window = entry->m_hWnd;
        Host().m_pSiteFocus = nullptr;
        ::SetFocus(window);
        if (::SendMessageW(window, WM_GETDLGCODE, 0, 0) & DLGC_HASSETSEL) ::SendMessageW(window, EM_SETSEL, 0, -1);
        return TRUE;
    }

    BOOL SelectInGroup(Entry* entry) {
        if (!entry) return FALSE;
        const HWND radioButton = !entry->m_pSite && entry->m_bAutoRadioButton ? entry->m_hWnd : nullptr;
        const BOOL result = Select(entry);
        if (radioButton) ::SendMessageW(radioButton, BM_CLICK, 0, 0);
        return result;
    }

    // Windows clicks its own buttons.
    BOOL Click(Entry* entry) {
        if (!entry || !entry->m_pSite || !entry->m_pSite->IsWindowEnabled()) return FALSE;
        entry->m_pSite->InvokeHelper(DISPID_DOCLICK, DISPATCH_METHOD, VT_EMPTY, nullptr, nullptr);
        return TRUE;
    }

    // Looks for the key behind the current control first, then from the start.
    BOOL HandleMnemonic(const Entry* current) {
        auto entries = Entries();
        const auto start = std::find(entries.begin(), entries.end(), current);
        if (start != entries.end()) std::rotate(entries.begin(), start + 1, entries.end());
        for (auto* entry : entries) {
            auto* site = entry->m_pSite;
            if (!site || (site->m_hWnd && !::IsWindowEnabled(site->m_hWnd)) ||
                !impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(site, message_)) continue;
            if (site->m_dwMiscStatus & OLEMISC_ACTSLIKELABEL) {
                // The key is for the control behind the label. A window does not get it.
                const auto* next = dialog_->GetNextDlgTabItem(entry, FALSE);
                site = next ? next->m_pSite : nullptr;
                if (!site) return FALSE;
            }
            impl__SendMnemonic_COleControlSite__QEAAXPEAUtagMSG___Z(site, message_);
            return TRUE;
        }
        return FALSE;
    }

    void FocusChanged() const {
        const HWND focus = ::GetFocus();
        if (focus == old_) return;
        const auto* entry = focus == dialog_->m_hWnd ? nullptr : EntryAt(focus);
        if (entry && entry->m_pSite && entry->m_pSite != Host().m_pSiteUIActive) entry->m_pSite->SetFocus();
        if (Alive() && old_)
            impl__UIDeactivateIfNecessary_COccManager__KAXPEAVCWnd__0_Z(CWnd::FromHandle(old_), CWnd::FromHandle(focus));
    }

    // The button with the focus is the default button; without one it is that
    // of the dialog again.
    void UpdateDefaultButton(bool wasButton) const {
        const HWND focus = ::GetFocus();
        const Entry* next = focus == dialog_->m_hWnd ? nullptr : EntryAt(focus);
        const DWORD code = ButtonCode(next);
        if (code ? focus == old_ && (code & DLGC_DEFPUSHBUTTON) : !wasButton) return;
        if (!code) next = EntryWithID(DefaultID());
        for (const auto* entry : Entries())
            if (Exists(entry) && (ButtonCode(entry) & DLGC_DEFPUSHBUTTON)) SetDefault(entry, FALSE);
        if (Exists(next)) SetDefault(next, TRUE);
    }

    CWnd* dialog_;
    MSG* message_;
    HWND old_;
    HWND window_ = dialog_->m_hWnd;
};

}  // namespace

// Symbol: ?IsDialogMessageW@COccManager@@UEAAHPEAVCWnd@@PEAUtagMSG@@@Z
extern "C" int MS_ABI impl__IsDialogMessageW_COccManager__UEAAHPEAVCWnd__PEAUtagMSG___Z(
    void*, CWnd* pWndDlg, MSG* lpMsg) {
    if (!pWndDlg || !lpMsg || !pWndDlg->m_hWnd) return FALSE;
    if (!pWndDlg->m_pCtrlCont) return ::IsDialogMessageW(pWndDlg->m_hWnd, lpMsg);
    return DialogNavigation(pWndDlg, lpMsg).Run();
}

// Symbol: ?IsLabelControl@COccManager@@SAHPEAUCOleControlSiteOrWnd@@@Z
extern "C" int MS_ABI impl__IsLabelControl_COccManager__SAHPEAUCOleControlSiteOrWnd___Z(
    COleControlSiteOrWnd* pSiteOrWnd) {
    auto* site = pSiteOrWnd ? pSiteOrWnd->m_pSite : nullptr;
    if (!site || !(site->m_dwMiscStatus & OLEMISC_ACTSLIKELABEL)) return FALSE;
    // A label that is disabled does not lead to another control.
    return site->m_hWnd ? ::IsWindowEnabled(site->m_hWnd) : !(site->GetStyle() & WS_DISABLED);
}

// Symbol: ?IsLabelControl@COccManager@@SAHPEAVCWnd@@@Z
extern "C" int MS_ABI impl__IsLabelControl_COccManager__SAHPEAVCWnd___Z(CWnd* pWnd) {
    auto* site = SiteOf(pWnd);
    return site && (site->m_dwMiscStatus & OLEMISC_ACTSLIKELABEL) && pWnd->IsWindowEnabled();
}

// Symbol: ?IsMatchingMnemonic@COccManager@@SAHPEAUCOleControlSiteOrWnd@@PEAUtagMSG@@@Z
extern "C" int MS_ABI impl__IsMatchingMnemonic_COccManager__SAHPEAUCOleControlSiteOrWnd__PEAUtagMSG___Z(
    COleControlSiteOrWnd* pSiteOrWnd, MSG* lpMsg) {
    return pSiteOrWnd && pSiteOrWnd->m_pSite &&
           impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(pSiteOrWnd->m_pSite, lpMsg);
}

// Symbol: ?IsMatchingMnemonic@COccManager@@SAHPEAVCWnd@@PEAUtagMSG@@@Z
extern "C" int MS_ABI impl__IsMatchingMnemonic_COccManager__SAHPEAVCWnd__PEAUtagMSG___Z(CWnd* pWnd, MSG* lpMsg) {
    auto* site = SiteOf(pWnd);
    return site && impl__IsMatchingMnemonic_COleControlSite__QEAAHPEAUtagMSG___Z(site, lpMsg);
}

extern "C" int MS_ABI impl__OnEvent_COccManager__UEAAHPEAVCCmdTarget__IPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z(
    void* pThis, CCmdTarget* pCmdTarget, unsigned int idCtrl, void* pEvent, void* pHandlerInfo) {
    (void)pThis;
    return impl__OnEvent_CCmdTarget__QEAAHIPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z(
        pCmdTarget, idCtrl, pEvent, pHandlerInfo);
}

// Symbol: ?PostCreateDialog@COccManager@@UEAAXPEAU_AFX_OCC_DIALOG_INFO@@@Z
extern "C" void MS_ABI impl__PostCreateDialog_COccManager__UEAAXPEAU_AFX_OCC_DIALOG_INFO___Z(
    void* pThis, void* pOccDialogInfo) {
    auto* info = static_cast<_AFX_OCC_DIALOG_INFO*>(pOccDialogInfo);
    if (!info) return;
    if (info->m_pNewTemplate) ::GlobalFree(info->m_pNewTemplate);
    info->m_pNewTemplate = nullptr;
    delete[] info->m_ppOleDlgItems;
    info->m_ppOleDlgItems = nullptr;
    delete[] info->m_pItemInfo;
    info->m_pItemInfo = nullptr;
}

// Symbol: ?PreCreateDialog@COccManager@@UEAAPEBUDLGTEMPLATE@@PEAU_AFX_OCC_DIALOG_INFO@@PEBU2@@Z
extern "C" const DLGTEMPLATE* MS_ABI impl__PreCreateDialog_COccManager__UEAAPEBUDLGTEMPLATE__PEAU_AFX_OCC_DIALOG_INFO__PEBU2__Z(
    void* pThis, void* pOccDialogInfo, const DLGTEMPLATE* pOrigTemplate) {
    auto* info = static_cast<_AFX_OCC_DIALOG_INFO*>(pOccDialogInfo);
    if (!info || !pOrigTemplate) return pOrigTemplate;
    *info = {};
    const auto items = ItemsOf(pOrigTemplate);
    info->m_cItems = static_cast<unsigned>(items.size());
    info->m_ppOleDlgItems = new DLGITEMTEMPLATE*[items.size() + 1]{};
    info->m_pItemInfo = new _AFX_OCC_DIALOG_INFO::ItemInfo[items.size()];
    for (std::size_t i = 0; i < items.size(); ++i)
        info->m_pItemInfo[i] = {items[i].id, items[i].IsAutoRadioButton()};

    // Without controls the original is good enough.
    info->m_pNewTemplate = static_cast<COccManager*>(pThis)->SplitDialogTemplate(pOrigTemplate, info->m_ppOleDlgItems);
    return info->m_pNewTemplate ? info->m_pNewTemplate : pOrigTemplate;
}

// Symbol: ?SetDefaultButton@COccManager@@SAXPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__SetDefaultButton_COccManager__SAXPEAVCWnd__H_Z(CWnd* pWnd, int bDefault) {
    if (!pWnd) return;
    if (auto* site = SiteOf(pWnd)) {
        impl__SetDefaultButton_COleControlSite__QEAAXH_Z(site, bDefault);
        return;
    }
    const DWORD wanted = bDefault ? DLGC_UNDEFPUSHBUTTON : DLGC_DEFPUSHBUTTON;
    if (DefaultButtonCode(pWnd->m_hWnd) & wanted)
        ::SendMessageW(pWnd->m_hWnd, BM_SETSTYLE, bDefault ? BS_DEFPUSHBUTTON : BS_PUSHBUTTON, TRUE);
}

// Symbol: ?SplitDialogTemplate@COccManager@@UEAAPEAUDLGTEMPLATE@@PEBU2@PEAPEAUDLGITEMTEMPLATE@@@Z
extern "C" DLGTEMPLATE* MS_ABI impl__SplitDialogTemplate_COccManager__UEAAPEAUDLGTEMPLATE__PEBU2_PEAPEAUDLGITEMTEMPLATE___Z(
    void* pThis, const DLGTEMPLATE* pTemplate, DLGITEMTEMPLATE** ppOleDlgItems) {
    if (!pTemplate || !ppOleDlgItems) return nullptr;
    const auto items = ItemsOf(pTemplate);
    if (std::none_of(items.begin(), items.end(), [](const DialogItem& item) { return item.IsControl(); })) {
        ppOleDlgItems[0] = kEndOfItems;
        return nullptr;
    }

    const auto* original = reinterpret_cast<const BYTE*>(pTemplate);
    std::vector<BYTE> copy(original, items.front().start);
    WORD windows = 0;
    for (std::size_t i = 0; i < items.size(); ++i) {
        const DialogItem& item = items[i];
        if (item.IsControl()) {
            ppOleDlgItems[i] = reinterpret_cast<DLGITEMTEMPLATE*>(const_cast<BYTE*>(item.start));
            continue;
        }
        ppOleDlgItems[i] = nullptr;
        ++windows;
        copy.insert(copy.end(), item.start, item.end);
        copy.resize(copy.size() + (Align(item.end) - item.end));   // the next one has to be aligned
    }
    ppOleDlgItems[items.size()] = kEndOfItems;

    std::unique_ptr<DLGTEMPLATE, FreeTemplate> result(
        static_cast<DLGTEMPLATE*>(::GlobalAlloc(GMEM_FIXED, copy.size())));
    if (!result) AfxThrowMemoryException();
    std::memcpy(result.get(), copy.data(), copy.size());
    SetItemCount(result.get(), windows);
    return result.release();
}

// Symbol: ?UIActivateControl@COccManager@@KAXPEAVCWnd@@@Z
extern "C" void MS_ABI impl__UIActivateControl_COccManager__KAXPEAVCWnd___Z(CWnd* pWndNewFocus) {
    if (auto* site = SiteOf(pWndNewFocus)) site->SetFocus();
}

// Symbol: ?UIDeactivateIfNecessary@COccManager@@KAXPEAVCWnd@@0@Z
extern "C" void MS_ABI impl__UIDeactivateIfNecessary_COccManager__KAXPEAVCWnd__0_Z(
    CWnd* pWndOldFocus, CWnd* pWndNewFocus) {
    if (!pWndOldFocus || pWndOldFocus == pWndNewFocus || !::IsWindow(pWndOldFocus->m_hWnd)) return;
    CWnd* host = pWndOldFocus;
    while (!host->m_pCtrlCont) {
        host = CWnd::FromHandle(::GetParent(host->m_hWnd));
        if (!host) return;
    }
    // Moving inside of the active control changes nothing.
    const auto* active = host->m_pCtrlCont->m_pSiteUIActive;
    const HWND window = active && !active->m_bIsWindowless ? active->m_hWnd : nullptr;
    const HWND focus = pWndNewFocus ? pWndNewFocus->m_hWnd : nullptr;
    if (window && focus && (window == focus || ::IsChild(window, focus))) return;
    host->m_pCtrlCont->OnUIActivate(nullptr);
}

BOOL COccManager::OnEvent(CCmdTarget* target, UINT id, AFX_EVENT* event, AFX_CMDHANDLERINFO* handler) {
    return impl__OnEvent_COccManager__UEAAHPEAVCCmdTarget__IPEAUAFX_EVENT__PEAUAFX_CMDHANDLERINFO___Z(
        this, target, id, event, handler);
}
COleControlContainer* COccManager::CreateContainer(CWnd* window) {
    return impl__CreateContainer_COccManager__UEAAPEAVCOleControlContainer__PEAVCWnd___Z(this, window);
}
COleControlSite* COccManager::CreateSite(COleControlContainer* parent) {
    return impl__CreateSite_COccManager__UEAAPEAVCOleControlSite__PEAVCOleControlContainer___Z(this, parent);
}
COleControlSite* COccManager::CreateSite(COleControlContainer* parent, const CControlCreationInfo& info) {
    return impl__CreateSite_COccManager__UEAAPEAVCOleControlSite__PEAVCOleControlContainer__AEBVCControlCreationInfo___Z(
        this, parent, &info);
}
const DLGTEMPLATE* COccManager::PreCreateDialog(_AFX_OCC_DIALOG_INFO* info, const DLGTEMPLATE* orig) {
    return impl__PreCreateDialog_COccManager__UEAAPEBUDLGTEMPLATE__PEAU_AFX_OCC_DIALOG_INFO__PEBU2__Z(
        this, info, orig);
}
void COccManager::PostCreateDialog(_AFX_OCC_DIALOG_INFO* info) {
    impl__PostCreateDialog_COccManager__UEAAXPEAU_AFX_OCC_DIALOG_INFO___Z(this, info);
}
DLGTEMPLATE* COccManager::SplitDialogTemplate(const DLGTEMPLATE* orig, DLGITEMTEMPLATE** controls) {
    return impl__SplitDialogTemplate_COccManager__UEAAPEAUDLGTEMPLATE__PEBU2_PEAPEAUDLGITEMTEMPLATE___Z(
        this, orig, controls);
}
BOOL COccManager::CreateDlgControls(CWnd* host, LPCWSTR name, _AFX_OCC_DIALOG_INFO* info) {
    return impl__CreateDlgControls_COccManager__UEAAHPEAVCWnd__PEB_WPEAU_AFX_OCC_DIALOG_INFO___Z(
        this, host, name, info);
}
BOOL COccManager::CreateDlgControls(CWnd* host, void* data, _AFX_OCC_DIALOG_INFO* info) {
    return impl__CreateDlgControls_COccManager__UEAAHPEAVCWnd__PEAXPEAU_AFX_OCC_DIALOG_INFO___Z(
        this, host, data, info);
}
BOOL COccManager::IsDialogMessageW(CWnd* parent, MSG* msg) {
    return impl__IsDialogMessageW_COccManager__UEAAHPEAVCWnd__PEAUtagMSG___Z(this, parent, msg);
}

COccManager* OpenMfcSetOccManager(COccManager* requested) {
    static COccManager defaultManager;
    auto* manager = requested ? requested : &defaultManager;
    impl__AfxGetModuleState__YAPEAVAFX_MODULE_STATE__XZ()->m_pOccManager = manager;
    return manager;
}
