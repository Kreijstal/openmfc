// CMFCRibbonTab — OpenMFC implementation.
// Sources: mfccore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/MfccoreSupport.h"
#include "detail/RibbonElementSideState.h"
#include "detail/RibbonState.h"

extern "C" void MS_ABI impl__AfxThrowMemoryException__YAXXZ();
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(
    CMFCRibbonBaseElement* pThis, const CMFCRibbonBaseElement& src);

#include <cstring>
#include <atomic>
#include <oleacc.h>

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" void MS_ABI impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(
    CMFCRibbonBar*, CObject*, int);
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonTab__UEAAXPEAVCDC___Z(CMFCRibbonTab*, CDC*);

namespace rs = openmfc::ribbon_side;
using openmfc::ribbon_state::RibbonCategoryStates;

namespace {
CMFCRibbonTab* CategoryTab(CMFCRibbonCategory* category) {
    auto it = RibbonCategoryStates().find(category);
    return it != RibbonCategoryStates().end() ? it->second.tab.get() : nullptr;
}

CMFCRibbonBar* ParentBar(const CMFCRibbonTab* tab) {
    auto* category = tab ? tab->GetParentCategory() : nullptr;
    return category ? category->GetParentRibbonBar() : nullptr;
}

bool Activate(CMFCRibbonTab* tab, BOOL restore) {
    auto* bar = ParentBar(tab);
    if (!bar || rs::State(tab).bIsDisabled) return false;
    return bar->SetActiveCategory(tab->GetParentCategory(), restore) != FALSE;
}
} // namespace

namespace openmfc::ribbon_side {
void LayoutTabs(CMFCRibbonBar& bar, CDC& dc, const RECT& client) {
    const int count = bar.GetCategoryCount();
    bar.m_nTabsHeight = 0;
    if (!count) return;
    TEXTMETRICW metrics{};
    ::GetTextMetricsW(dc.m_hDC, &metrics);
    bar.m_nTabsHeight = (std::min)(client.bottom, (std::max)(22L, metrics.tmHeight + 8));
    LONG left = client.left;
    for (int i = 0; i < count; ++i) {
        auto* tab = CategoryTab(bar.GetCategory(i));
        if (!tab) continue;
        const CString title = tab->GetText();
        SIZE text{};
        ::GetTextExtentPoint32W(dc.m_hDC, title.GetString(), title.GetLength(), &text);
        auto& state = State(tab);
        state.tabFullWidth = text.cx + 20;
        const int room = (client.right - left) / (count - i);
        const int width = (std::min)(room, state.tabFullWidth);
        state.tabTruncated = width < state.tabFullWidth;
        state.rect = {left, client.top, left + width, bar.m_nTabsHeight};
        left += width;
    }
}

CMFCRibbonTab* HitTab(CMFCRibbonBar& bar, CPoint point) {
    for (int i = 0; i < bar.GetCategoryCount(); ++i) {
        auto* tab = CategoryTab(bar.GetCategory(i));
        const RECT bounds = Rect(tab);
        if (tab && ::PtInRect(&bounds, point)) return tab;
    }
    return nullptr;
}

void DrawTabs(CMFCRibbonBar& bar, CDC& dc) {
    for (int i = 0; i < bar.GetCategoryCount(); ++i) {
        if (auto* tab = CategoryTab(bar.GetCategory(i)))
            impl__OnDraw_CMFCRibbonTab__UEAAXPEAVCDC___Z(tab, &dc);
    }
}
} // namespace openmfc::ribbon_side

CMFCRibbonTab::CMFCRibbonTab() { memset(_pad, 0, sizeof(_pad)); }
CMFCRibbonTab::~CMFCRibbonTab() {}

// Retail mfc140u RVA 0xeca40 checks the output pointer, then writes VT_I4 / 0.
// The coordinates and this pointer do not affect the result.
// Symbol: ?accHitTest@CMFCRibbonTab@@UEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonTab__UEAAJJJPEAUtagVARIANT___Z(
    CMFCRibbonTab* /*pThis*/, long /*xLeft*/, long /*yTop*/, VARIANT* pvarChild)
{
    if (!pvarChild) return E_INVALIDARG;
    pvarChild->vt = VT_I4;
    pvarChild->lVal = 0;
    return S_OK;
}

// Symbol: ?accLocation@CMFCRibbonTab@@UEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonTab__UEAAJPEAJ000UtagVARIANT___Z(
    CMFCRibbonTab* pThis, long* pxLeft, long* pyTop, long* pcxWidth,
    long* pcyHeight, VARIANT varChild)
{
    auto* bar = ParentBar(pThis);
    if (!pxLeft || !pyTop || !pcxWidth || !pcyHeight || varChild.vt != VT_I4 ||
        varChild.lVal != CHILDID_SELF || !bar || !bar->GetSafeHwnd()) return E_INVALIDARG;
    RECT rect = rs::Rect(pThis);
    ::MapWindowPoints(bar->GetSafeHwnd(), nullptr, reinterpret_cast<POINT*>(&rect), 2);
    *pxLeft = rect.left;
    *pyTop = rect.top;
    *pcxWidth = rect.right - rect.left;
    *pcyHeight = rect.bottom - rect.top;
    return S_OK;
}

extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonTab*, CWnd*, CAccessibilityData&);
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTabsGroup__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    void*, CWnd*, CAccessibilityData&);
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonTabsGroup__MEAAJJJPEAUtagVARIANT___Z(
    void*, long, long, VARIANT*);
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonTabsGroup__MEAAJJUtagVARIANT__PEAU2__Z(
    void*, long, VARIANT, VARIANT*);
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonTabsGroup__MEAAJPEAPEAUIDispatch___Z(void*, IDispatch**);
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonTab__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonTab*, long, VARIANT, VARIANT*);

namespace {
// The bar and its categories own the UI objects. A client can keep the COM
// interface alive after category deletion or window destruction, so resolve
// the tab against the live category list before each access.
class TabAccessible final : public IAccessible {
    std::atomic<ULONG> references{1};
    CMFCRibbonBar* bar;
    HWND window;
    CMFCRibbonTab* tab; // null denotes the group

    bool Connected() const {
        const auto& bars = openmfc::ribbon_state::RibbonBarStates();
        if (!bars.count(bar) || bar->GetSafeHwnd() != window || !::IsWindow(window)) return false;
        if (!tab) return true;
        for (auto* category : bars.at(bar).categories)
            if (CategoryTab(category) == tab) return true;
        return false;
    }

    CMFCRibbonTab* Child(long id) const {
        if (id == CHILDID_SELF) return tab;
        if (tab || id < 1) return nullptr;
        return CategoryTab(bar->GetCategory(id - 1));
    }

    HRESULT Data(VARIANT child, CAccessibilityData& data) const {
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (child.vt != VT_I4) return E_INVALIDARG;
        if (auto* element = Child(child.lVal))
            return impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
                element, bar, data) ? S_OK : S_FALSE;
        if (child.lVal != CHILDID_SELF) return E_INVALIDARG;
        return impl__SetACCData_CMFCRibbonTabsGroup__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
            bar->m_Tabs, bar, data) ? S_OK : S_FALSE;
    }

    HRESULT String(VARIANT child, BSTR* result, CString CAccessibilityData::* member) const {
        if (!result) return E_POINTER;
        *result = nullptr;
        CAccessibilityData data;
        auto hr = Data(child, data);
        if (hr != S_OK) return hr;
        const auto& text = data.*member;
        if (text.IsEmpty()) return S_FALSE;
        *result = ::SysAllocStringLen(text.GetString(), text.GetLength());
        return *result ? S_OK : E_OUTOFMEMORY;
    }

    HRESULT Current(VARIANT* result, bool focus) const {
        if (!result) return E_POINTER;
        result->vt = VT_EMPTY;
        if (!Connected()) return RPC_E_DISCONNECTED;
        for (int i = 0; i < bar->GetCategoryCount(); ++i) {
            auto* category = bar->GetCategory(i);
            auto* element = CategoryTab(category);
            if (!element || (tab && element != tab)) continue;
            if (focus ? !rs::State(element).bIsFocused : bar->m_pActiveCategory != category) continue;
            result->vt = VT_I4;
            result->lVal = tab ? CHILDID_SELF : i + 1;
            return S_OK;
        }
        return S_FALSE;
    }

public:
    TabAccessible(CMFCRibbonBar* owner, CMFCRibbonTab* element)
        : bar(owner), window(owner->GetSafeHwnd()), tab(element) {}

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (!out) return E_POINTER;
        *out = nullptr;
        if (iid != IID_IUnknown && iid != IID_IDispatch && iid != __uuidof(IAccessible)) return E_NOINTERFACE;
        *out = static_cast<IAccessible*>(this);
        AddRef();
        return S_OK;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++references; }
    ULONG STDMETHODCALLTYPE Release() override {
        const auto count = --references;
        if (!count) delete this;
        return count;
    }

    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* count) override {
        if (!count) return E_POINTER;
        *count = 1;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT index, LCID locale, ITypeInfo** info) override {
        if (!info) return E_POINTER;
        *info = nullptr;
        if (index) return DISP_E_BADINDEX;
        constexpr GUID library = {0x1ea4dbf0, 0x3c3b, 0x11cf, {0x81,0x0c,0x00,0xaa,0x00,0x38,0x9b,0x71}};
        ITypeLib* types = nullptr;
        HRESULT hr = ::LoadRegTypeLib(library, 1, 1, locale, &types);
        if (FAILED(hr)) return hr;
        hr = types->GetTypeInfoOfGuid(__uuidof(IAccessible), info);
        types->Release();
        return hr;
    }
    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR* names, UINT count, LCID locale, DISPID* ids) override {
        ITypeInfo* info = nullptr;
        HRESULT hr = GetTypeInfo(0, locale, &info);
        if (FAILED(hr)) return hr;
        hr = ::DispGetIDsOfNames(info, names, count, ids);
        info->Release();
        return hr;
    }
    HRESULT STDMETHODCALLTYPE Invoke(DISPID id, REFIID, LCID locale, WORD flags, DISPPARAMS* args,
                                     VARIANT* result, EXCEPINFO* exception, UINT* error) override {
        ITypeInfo* info = nullptr;
        HRESULT hr = GetTypeInfo(0, locale, &info);
        if (FAILED(hr)) return hr;
        hr = ::DispInvoke(static_cast<IAccessible*>(this), info, id, flags, args, result, exception, error);
        info->Release();
        return hr;
    }

    HRESULT STDMETHODCALLTYPE get_accParent(IDispatch** result) override {
        if (!result) return E_POINTER;
        *result = nullptr;
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (!tab) return impl__get_accParent_CMFCRibbonTabsGroup__MEAAJPEAPEAUIDispatch___Z(bar->m_Tabs, result);
        *result = new (std::nothrow) TabAccessible(bar, nullptr);
        return *result ? S_OK : E_OUTOFMEMORY;
    }
    HRESULT STDMETHODCALLTYPE get_accChildCount(long* count) override {
        if (!count) return E_POINTER;
        if (!Connected()) return RPC_E_DISCONNECTED;
        *count = tab ? 0 : bar->GetCategoryCount();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_accChild(VARIANT child, IDispatch** result) override {
        if (!result) return E_POINTER;
        *result = nullptr;
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (child.vt != VT_I4 || child.lVal <= 0) return E_INVALIDARG;
        auto* element = Child(child.lVal);
        if (!element) return S_FALSE;
        *result = new (std::nothrow) TabAccessible(bar, element);
        return *result ? S_OK : E_OUTOFMEMORY;
    }
    HRESULT STDMETHODCALLTYPE get_accName(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strAccName);
    }
    HRESULT STDMETHODCALLTYPE get_accDescription(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strDescription);
    }
    HRESULT STDMETHODCALLTYPE get_accKeyboardShortcut(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strAccKeys);
    }
    HRESULT STDMETHODCALLTYPE get_accDefaultAction(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strAccDefAction);
    }
    HRESULT STDMETHODCALLTYPE get_accValue(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strAccValue);
    }
    HRESULT STDMETHODCALLTYPE get_accHelp(VARIANT child, BSTR* out) override {
        return String(child, out, &CAccessibilityData::m_strAccHelp);
    }
    HRESULT STDMETHODCALLTYPE get_accRole(VARIANT child, VARIANT* out) override {
        if (!out) return E_POINTER;
        CAccessibilityData data;
        auto hr = Data(child, data);
        if (hr != S_OK) return hr;
        out->vt = VT_I4;
        out->lVal = data.m_nAccRole;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_accState(VARIANT child, VARIANT* out) override {
        if (!out) return E_POINTER;
        CAccessibilityData data;
        auto hr = Data(child, data);
        if (hr != S_OK) return hr;
        out->vt = VT_I4;
        out->lVal = data.m_bAccState;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE get_accHelpTopic(BSTR* file, VARIANT, long* topic) override {
        if (!file || !topic) return E_POINTER;
        *file = nullptr;
        *topic = 0;
        return S_FALSE;
    }
    HRESULT STDMETHODCALLTYPE get_accFocus(VARIANT* out) override { return Current(out, true); }
    HRESULT STDMETHODCALLTYPE get_accSelection(VARIANT* out) override { return Current(out, false); }
    HRESULT STDMETHODCALLTYPE accSelect(long flags, VARIANT child) override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        auto* element = child.vt == VT_I4 ? Child(child.lVal) : nullptr;
        if (!element || !(flags & (SELFLAG_TAKEFOCUS | SELFLAG_TAKESELECTION))) return E_INVALIDARG;
        if (flags & SELFLAG_TAKEFOCUS) {
            ::SetFocus(window);
            for (int i = 0; i < bar->GetCategoryCount(); ++i) {
                if (auto* candidate = CategoryTab(bar->GetCategory(i)))
                    rs::State(candidate).bIsFocused = element == candidate;
            }
            ::InvalidateRect(window, nullptr, FALSE);
        }
        return !(flags & SELFLAG_TAKESELECTION) || Activate(element, TRUE) ? S_OK : S_FALSE;
    }
    HRESULT STDMETHODCALLTYPE accLocation(long* x, long* y, long* w, long* h, VARIANT child) override {
        if (!x || !y || !w || !h) return E_POINTER;
        CAccessibilityData data;
        auto hr = Data(child, data);
        if (hr != S_OK) return hr;
        *x = data.m_rectAccLocation.left;
        *y = data.m_rectAccLocation.top;
        *w = data.m_rectAccLocation.Width();
        *h = data.m_rectAccLocation.Height();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE accNavigate(long direction, VARIANT start, VARIANT* out) override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        return tab ? impl__accNavigate_CMFCRibbonTab__UEAAJJUtagVARIANT__PEAU2__Z(tab, direction, start, out)
                   : impl__accNavigate_CMFCRibbonTabsGroup__MEAAJJUtagVARIANT__PEAU2__Z(bar->m_Tabs, direction, start, out);
    }
    HRESULT STDMETHODCALLTYPE accHitTest(long x, long y, VARIANT* out) override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        return tab ? impl__accHitTest_CMFCRibbonTab__UEAAJJJPEAUtagVARIANT___Z(tab, x, y, out)
                   : impl__accHitTest_CMFCRibbonTabsGroup__MEAAJJJPEAUtagVARIANT___Z(bar->m_Tabs, x, y, out);
    }
    HRESULT STDMETHODCALLTYPE accDoDefaultAction(VARIANT child) override {
        if (!Connected()) return RPC_E_DISCONNECTED;
        if (child.vt != VT_I4) return E_INVALIDARG;
        return Activate(Child(child.lVal), TRUE) ? S_OK : S_FALSE;
    }
    HRESULT STDMETHODCALLTYPE put_accName(VARIANT, BSTR) override { return E_ACCESSDENIED; }
    HRESULT STDMETHODCALLTYPE put_accValue(VARIANT, BSTR) override { return E_ACCESSDENIED; }
};
} // namespace

// Symbol: ?accNavigate@CMFCRibbonTab@@UEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonTab__UEAAJJUtagVARIANT__PEAU2__Z(
    CMFCRibbonTab* pThis, long navDir, VARIANT varStart, VARIANT* pvarEndUpAt)
{
    if (!pvarEndUpAt) return E_INVALIDARG;
    pvarEndUpAt->vt = VT_EMPTY;
    if (varStart.vt != VT_I4 || varStart.lVal != CHILDID_SELF) return E_INVALIDARG;
    auto* bar = ParentBar(pThis);
    if (!bar || !bar->GetSafeHwnd()) return S_FALSE;
    const bool next = navDir == NAVDIR_NEXT || navDir == NAVDIR_RIGHT;
    if (!next && navDir != NAVDIR_PREVIOUS && navDir != NAVDIR_LEFT) return S_FALSE;
    for (int i = 0; i < bar->GetCategoryCount(); ++i) {
        if (CategoryTab(bar->GetCategory(i)) != pThis) continue;
        auto* sibling = CategoryTab(bar->GetCategory(i + (next ? 1 : -1)));
        if (!sibling) break;
        auto* accessible = new (std::nothrow) TabAccessible(bar, sibling);
        if (!accessible) return E_OUTOFMEMORY;
        pvarEndUpAt->vt = VT_DISPATCH;
        pvarEndUpAt->pdispVal = accessible;
        return S_OK;
    }
    return S_FALSE;
}

// Symbol: ?CopyFrom@CMFCRibbonTab@@UEAAXAEBVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__CopyFrom_CMFCRibbonTab__UEAAXAEBVCMFCRibbonBaseElement___Z(
    CMFCRibbonTab* pThis, const CMFCRibbonBaseElement& src)
{
    if (!pThis || pThis == &src) return;
    impl__CopyFrom_CMFCRibbonBaseElement__UEAAXAEBV1__Z(pThis, src);
    if (const auto* from = rs::Find(&src)) rs::State(pThis).tabFullWidth = from->tabFullWidth;
}

// Retail RVA 0xecbc0 (mfc140u) accepts only VT_I4/CHILDID_SELF (otherwise
// S_FALSE), allocates the literal "Switch" with OLEAUT32 #4 (SysAllocStringLen),
// and throws the MFC memory exception if allocation fails.
// IAT slot 0x1802c6b50 (mfc140u) resolves to OLEAUT32 #4 via iatu.py.
// Symbol: ?get_accDefaultAction@CMFCRibbonTab@@UEAAJUtagVARIANT@@PEAPEA_W@Z
extern "C" long MS_ABI impl__get_accDefaultAction_CMFCRibbonTab__UEAAJUtagVARIANT__PEAPEA_W_Z(
    CMFCRibbonTab* /*pThis*/, VARIANT varChild, wchar_t** pszDefaultAction)
{
    if (!pszDefaultAction) return E_INVALIDARG;
    if (varChild.vt != VT_I4 || varChild.lVal != CHILDID_SELF) return S_FALSE;
    BSTR action = ::SysAllocStringLen(L"Switch", 6);
    if (action == nullptr) impl__AfxThrowMemoryException__YAXXZ();
    *pszDefaultAction = action;
    return S_OK;
}

// Symbol: ?get_accParent@CMFCRibbonTab@@UEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonTab__UEAAJPEAPEAUIDispatch___Z(
    CMFCRibbonTab* pThis, IDispatch** ppdispParent)
{
    if (!ppdispParent) return E_INVALIDARG;
    *ppdispParent = nullptr;
    auto* bar = ParentBar(pThis);
    if (!bar || !bar->GetSafeHwnd()) return E_INVALIDARG;
    *ppdispParent = new (std::nothrow) TabAccessible(bar, nullptr);
    return *ppdispParent ? S_OK : E_OUTOFMEMORY;
}

// Symbol: ?GetKeyTipRect@CMFCRibbonTab@@UEAA?AVCRect@@PEAVCDC@@H@Z
extern "C" CRect* MS_ABI impl__GetKeyTipRect_CMFCRibbonTab__UEAA_AVCRect__PEAVCDC__H_Z(
    CMFCRibbonTab* pThis, CRect* pRet, CDC* pDC, int bIsMenu)
{
    if (!pRet) return nullptr;
    const auto size = rs::MeasureKeys(pThis, pDC, bIsMenu);
    const auto rect = rs::Rect(pThis);
    if (::IsRectEmpty(&rect) || size.cx <= 0 || size.cy <= 0) return new (pRet) CRect(0, 0, 0, 0);
    const int left = (rect.left + rect.right - size.cx) / 2;
    return new (pRet) CRect(CPoint(left, rect.bottom - size.cy / 2), size);
}

// Retail RVA 0x88e0 (mfc140u, identical-code-folded with
// CMFCVisualManager::GetNcBtnSize): stores CSize(0, 0) in the hidden return
// buffer (RDX, after `this`) and returns it.
// Symbol: ?GetRegularSize@CMFCRibbonTab@@UEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonTab__UEAA_AVCSize__PEAVCDC___Z(
    CMFCRibbonTab* /*pThis*/, CSize* pRet, CDC* /*pDC*/)
{
    pRet->cx = 0;
    pRet->cy = 0;
    return pRet;
}

// Symbol: ?GetToolTipText@CMFCRibbonTab@@UEBA?AV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@XZ
extern "C" CString* MS_ABI impl__GetToolTipText_CMFCRibbonTab__UEBA_AV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__XZ(
    const CMFCRibbonTab* pThis, CString* pRet)
{
    if (!pRet) return nullptr;
    const auto* state = rs::Find(pThis);
    return new (pRet) CString(state && state->tabTruncated ? pThis->GetText() : CString());
}

// Symbol: ?IsSelected@CMFCRibbonTab@@QEBAHXZ
extern "C" int MS_ABI impl__IsSelected_CMFCRibbonTab__QEBAHXZ(
    const CMFCRibbonTab* pThis)
{
    const auto* state = rs::Find(pThis);
    return state && state->bIsFocused;
}

// Symbol: ?OnAccDefaultAction@CMFCRibbonTab@@UEAAXXZ
extern "C" void MS_ABI impl__OnAccDefaultAction_CMFCRibbonTab__UEAAXXZ(
    CMFCRibbonTab* pThis)
{
    auto* bar = ParentBar(pThis);
    if (bar && bar->GetSafeHwnd()) Activate(pThis, TRUE);
}

// Symbol: ?OnDraw@CMFCRibbonTab@@UEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnDraw_CMFCRibbonTab__UEAAXPEAVCDC___Z(
    CMFCRibbonTab* pThis, CDC* pDC)
{
    RECT rect = rs::Rect(pThis);
    auto* bar = ParentBar(pThis);
    if (!pDC || !pDC->m_hDC || !bar || ::IsRectEmpty(&rect)) return;
    const auto& state = rs::State(pThis);
    const bool active = bar->m_pActiveCategory == pThis->GetParentCategory() || state.bIsDroppedDown;
    HDC dc = pDC->m_hDC;
    const auto color = active ? COLOR_WINDOW : state.bIsHighlighted ? COLOR_3DLIGHT : COLOR_BTNFACE;
    ::FillRect(dc, &rect, ::GetSysColorBrush(color));
    if (active) ::FrameRect(dc, &rect, ::GetSysColorBrush(COLOR_3DSHADOW));
    if (state.bIsFocused) ::DrawFocusRect(dc, &rect);
    ::InflateRect(&rect, -4, 0);
    const auto title = pThis->GetText();
    const auto oldMode = ::SetBkMode(dc, TRANSPARENT);
    const auto oldColor = ::SetTextColor(dc, ::GetSysColor(state.bIsDisabled ? COLOR_GRAYTEXT : COLOR_BTNTEXT));
    ::DrawTextW(dc, title.GetString(), title.GetLength(), &rect,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
    ::SetTextColor(dc, oldColor);
    ::SetBkMode(dc, oldMode);
}

// Symbol: ?OnKey@CMFCRibbonTab@@UEAAHH@Z
extern "C" int MS_ABI impl__OnKey_CMFCRibbonTab__UEAAHH_Z(
    CMFCRibbonTab* pThis, int bIsMenuKey)
{
    if (!pThis || rs::State(pThis).bIsDisabled) return FALSE;
    if (rs::State(pThis).pParentMenu) return TRUE;
    auto* bar = ParentBar(pThis);
    if (bar && Activate(pThis, FALSE) && !bar->IsMinimized()) {
        impl__SetKeyboardNavigationLevel_CMFCRibbonBar__QEAAXPEAVCObject__H_Z(
            bar, pThis->GetParentCategory(), TRUE);
    }
    return FALSE;
}

// Symbol: ?OnLButtonDblClk@CMFCRibbonTab@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDblClk_CMFCRibbonTab__UEAAXVCPoint___Z(
    CMFCRibbonTab* pThis, CPoint /*point*/)
{
    auto* bar = ParentBar(pThis);
    if (!bar || bar->m_pActiveCategory != pThis->GetParentCategory()) return;
    const auto activated = RibbonCategoryStates().at(bar->m_pActiveCategory).activationTime;
    if (::GetTickCount() - activated <= ::GetDoubleClickTime()) bar->ToggleMimimizeState();
}

// Symbol: ?OnLButtonDown@CMFCRibbonTab@@UEAAXVCPoint@@@Z
extern "C" void MS_ABI impl__OnLButtonDown_CMFCRibbonTab__UEAAXVCPoint___Z(
    CMFCRibbonTab* pThis, CPoint /*point*/)
{
    Activate(pThis, FALSE);
}

// Symbol: ?Redraw@CMFCRibbonTab@@UEAAXXZ
extern "C" void MS_ABI impl__Redraw_CMFCRibbonTab__UEAAXXZ(
    CMFCRibbonTab* pThis)
{
    auto* bar = ParentBar(pThis);
    RECT bounds = rs::Rect(pThis);
    if (!bar || !bar->GetSafeHwnd() || ::IsRectEmpty(&bounds)) return;
    ::InflateRect(&bounds, 10, 10);
    ::RedrawWindow(bar->GetSafeHwnd(), &bounds, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME);
}

// Symbol: ?SetACCData@CMFCRibbonTab@@UEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonTab__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonTab* pThis, CWnd* pParentWnd, CAccessibilityData& data)
{
    auto* bar = ParentBar(pThis);
    if (!bar || !bar->GetSafeHwnd() ||
        !impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
            pThis, pParentWnd ? pParentWnd : bar, data)) return FALSE;
    data.m_nAccRole = 0x25; // ROLE_SYSTEM_PAGETAB
    data.m_bAccState |= STATE_SYSTEM_SELECTABLE;
    if (bar->m_pActiveCategory == pThis->GetParentCategory()) data.m_bAccState |= STATE_SYSTEM_SELECTED;
    if (bar->IsMinimized()) data.m_bAccState |= STATE_SYSTEM_COLLAPSED;
    data.m_strAccDefAction = L"Switch";
    return TRUE;
}
