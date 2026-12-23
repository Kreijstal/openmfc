// CMFCRibbonQuickAccessToolBar — the bar owns its command copies and the
// trailing customize button. The SDK reads the array and defaults inline.
#define OPENMFC_APPCORE_IMPL
#include "detail/ManualSmallStubImplementationsSupport.h"
#include "detail/RibbonElementSideState.h"
#include <oleacc.h>
#include "detail/ClassTables.h"
#include "detail/VirtualCall.h"

namespace rs = openmfc::ribbon_side;
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonQuickAccessToolBar__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CMFCRibbonQuickAccessCustomizeButton__SAPEAUCRuntimeClass__XZ();
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    CMFCRibbonBaseElement*, CWnd*, CAccessibilityData&);
extern "C" int MS_ABI impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(CMFCRibbonBaseElement*, int);
extern "C" void* MS_ABI impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(CMFCRibbonBar*);
extern "C" CMFCRibbonBaseElement* MS_ABI impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(
    const CMFCRibbonBar*, UINT, int, int);
extern "C" void MS_ABI impl__SetToolTipText_CMFCRibbonBaseElement__UEAAXPEB_W_Z(CMFCRibbonBaseElement*, LPCWSTR);
void OpenMfcRibbonGroupRemoveAll(CMFCRibbonButtonsGroup*);

namespace {
struct CustomizeButton final : CMFCRibbonButton {
    RibbonElementArray hidden;
    BYTE tail[8]{};

    CustomizeButton() : CMFCRibbonButton(0, L"\x25be", -1, -1) {}
    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonQuickAccessCustomizeButton__SAPEAUCRuntimeClass__XZ();
    }
};
static_assert(offsetof(CustomizeButton, hidden) == 0x270);
static_assert(sizeof(CustomizeButton) == 0x2a0);

struct QuickAccess final : CMFCRibbonButtonsGroup {
    CArray<UINT, UINT> commands;
    CArray<BOOL, BOOL> visible;
    RECT commandsRect{};

    CRuntimeClass* GetRuntimeClass() const override {
        return impl__GetThisClass_CMFCRibbonQuickAccessToolBar__SAPEAUCRuntimeClass__XZ();
    }

    auto Children() { return rs::Items(this); }

    CMFCRibbonBaseElement* Customize() {
        const auto children = Children();
        if (children.empty() || !rs::IsKindOf(children.back(), "CMFCRibbonQuickAccessCustomizeButton"))
            return nullptr;
        return children.back();
    }

    void Rebuild() {
        const auto elements = Children();
        for (size_t i = 0; i < elements.size(); ++i) {
            auto* element = elements[i];
            if (i == elements.size() - 1 && Customize()) continue;
            CString keys;
            if (i < 9) keys.Format(L"%d", int(i + 1));
            else if (i < 18) keys.Format(L"0%d", int(18 - i));
            else if (i < 44) {
                const wchar_t value[] = {L'0', wchar_t(L'a' + (i - 18)), 0};
                keys = value;
            }
            element->m_strKeys = keys;
        }
    }

    void RebuildHidden() {
        auto* button = Customize();
        if (!button || !rs::IsOwnObject(button)) return;
        auto& hidden = static_cast<CustomizeButton*>(button)->hidden;
        hidden.RemoveAll();
        for (auto* element : Children()) {
            if (element != button && rs::RectIsEmpty(rs::Rect(element))) hidden.Add(element);
        }
        if (!hidden.IsEmpty() && !rs::State(this).pParentMenu) hidden.Add(button);
    }

    void Insert(std::unique_ptr<CMFCRibbonBaseElement> copy) {
        if (!copy) return;
        rs::CallSetParentRibbonBar(copy.get(), pRibbonBar);
        auto& state = rs::State(copy.get());
        state.pParentGroup = this;
        state.bQuickAccessMode = TRUE;
        const auto elements = Children();
        elements.insert(elements.end() - (Customize() ? 1 : 0), copy.get());
        copy.release();
    }

    void Clone(CMFCRibbonBaseElement* source) {
        if (!source) return;
        auto copy = rs::CloneElement(source);
        if (!copy) return;
        auto* original = source->GetOriginal();
        rs::CallSetOriginal(copy.get(), original ? original : source);
        Insert(std::move(copy));
    }

    void SetCommands(CMFCRibbonBar* parent, const CUIntList& ids, CMFCRibbonBaseElement* customize) {
        CMFCRibbonBaseElement::SetParentRibbonBar(parent);
        auto* previous = Customize();
        if (previous && (!customize || previous == customize)) {
            customize = previous;
            m_arButtons.SetSize(m_arButtons.GetSize() - 1);
        }
        std::unique_ptr<CMFCRibbonBaseElement> last(customize ? customize : new CustomizeButton);
        OpenMfcRibbonGroupRemoveAll(this);
        auto position = ids.GetHeadPosition();
        while (position.pNode) {
            const UINT id = ids.GetNext(position);
            if (!id) {
                Insert(std::make_unique<CMFCRibbonSeparator>());
            } else if (parent) {
                Clone(impl__FindByID_CMFCRibbonBar__QEBAPEAVCMFCRibbonBaseElement__IHH_Z(parent, id, FALSE, TRUE));
            }
        }
        Insert(std::move(last));
        Rebuild();
    }

    CSize Measure(CDC* dc) {
        CSize size(0, 0);
        for (auto* element : Children()) {
            const auto part = rs::MeasureElement(element, dc);
            size.cx += part.cx;
            size.cy = (std::max)(size.cy, part.cy);
        }
        return size;
    }

    void Layout(CDC* dc) {
        auto* customize = Customize();
        const int right = customize ? rs::MeasureElement(customize, dc).cx : 0;
        LONG left = rect.left;
        LONG limit = (std::max)(left, rect.right - right);
        for (auto* element : Children()) {
            if (element == customize) continue;
            const auto width = rs::MeasureElement(element, dc).cx;
            RECT bounds{};
            if (left + width <= limit && rect.bottom > rect.top) {
                bounds = {left, rect.top, left + width, rect.bottom};
                left += width;
            }
            rs::PlaceElement(element, dc, bounds);
        }
        commandsRect = {rect.left, rect.top, left, rect.bottom};
        if (customize) rs::PlaceElement(customize, dc,
            {left, rect.top, (std::min)(left + right, rect.right), rect.bottom});
        RebuildHidden();
    }

    HWND Window() const { return pRibbonBar ? pRibbonBar->GetSafeHwnd() : nullptr; }

    void Visible(RibbonElementArray& result) {
        for (auto* element : Children()) rs::CallGetVisibleElements(element, result);
    }

    // The virtual functions that this class overrides.
    BOOL IsQuickAccessToolBar() const override { return TRUE; }
    HRESULT get_accParent(IDispatch** parent) override;
    HRESULT get_accChildCount(long* count) override;
    HRESULT accLocation(long* x, long* y, long* width, long* height, VARIANT child) override;
    HRESULT accNavigate(long direction, VARIANT start, VARIANT* end) override;
    HRESULT accHitTest(long x, long y, VARIANT* child) override;
    HRESULT accDoDefaultAction(VARIANT child) override;
    BOOL OnSetAccData(long child) override;
    BOOL SetACCData(CWnd* parent, CAccessibilityData& data) override;
    CSize GetRegularSize(CDC* dc) override;
    void OnAfterChangeRect(CDC* dc) override;
};
static_assert(offsetof(QuickAccess, rect) == 0xc8);
static_assert(offsetof(QuickAccess, commands) == 0x670);
static_assert(offsetof(QuickAccess, visible) == 0x698);
static_assert(offsetof(QuickAccess, commandsRect) == 0x6c0);
static_assert(sizeof(QuickAccess) == 0x6d0);
} // namespace

CMFCRibbonButtonsGroup* OpenMfcCreateQuickAccess(CMFCRibbonBar& bar) {
    auto* group = new (bar.m_QAToolbar) QuickAccess;
    group->CMFCRibbonBaseElement::SetParentRibbonBar(&bar);
    return group;
}

void OpenMfcLayoutQuickAccess(CMFCRibbonBar& bar, CDC& dc, RECT& available) {
    auto& qat = *reinterpret_cast<QuickAccess*>(bar.m_QAToolbar);
    const auto size = qat.Measure(&dc);
    if (size.cx == 0) return;
    if (bar.m_bQuickAccessToolbarOnTop) {
        qat.rect = {available.left, available.top, (std::min)(available.right, available.left + size.cx),
                    (std::min)(available.bottom, available.top + size.cy)};
        available.left = qat.rect.right;
    } else {
        qat.rect = {available.left, (std::max)(available.top, available.bottom - size.cy),
                    (std::min)(available.right, available.left + size.cx), available.bottom};
        available.bottom = qat.rect.top;
    }
    qat.Layout(&dc);
}

CMFCRibbonBaseElement* OpenMfcHitQuickAccess(CMFCRibbonBar& bar, CPoint point) {
    const auto* state = rs::Find(rs::Element(bar.m_QAToolbar));
    if (!state || !::PtInRect(&state->rect, point)) return nullptr;
    for (auto* element : rs::Items(rs::Element(bar.m_QAToolbar))) {
        const RECT bounds = rs::Rect(element);
        if (::PtInRect(&bounds, point)) return element;
    }
    return nullptr;
}

// Symbol: ??0CMFCRibbonQuickAccessToolBar@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMFCRibbonQuickAccessToolBar__QEAA_XZ(void* pThis) {
    const openmfc::detail::tables::InstallOnReturn installTable(pThis, openmfc::detail::tables::of::CMFCRibbonQuickAccessToolBar);
    return pThis ? new (pThis) QuickAccess : nullptr;
}

// Symbol: ??1CMFCRibbonQuickAccessToolBar@@UEAA@XZ
extern "C" void MS_ABI impl___1CMFCRibbonQuickAccessToolBar__UEAA_XZ(QuickAccess* qat) {
    if (qat) qat->QuickAccess::~QuickAccess();
}

// Symbol: ?CreateObject@CMFCRibbonQuickAccessCustomizeButton@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonQuickAccessCustomizeButton__SAPEAVCObject__XZ() {
    return new (std::nothrow) CustomizeButton;
}

// Symbol: ?CreateObject@CMFCRibbonQuickAccessToolBar@@SAPEAVCObject@@XZ
extern "C" CObject* MS_ABI impl__CreateObject_CMFCRibbonQuickAccessToolBar__SAPEAVCObject__XZ() {
    return new QuickAccess;
}

// Symbol: ?Add@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Add_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    QuickAccess* qat, CMFCRibbonBaseElement* source) {
    if (!qat || !source) return;
    qat->Clone(source);
    qat->Rebuild();
}

// Symbol: ?Remove@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBaseElement@@@Z
extern "C" void MS_ABI impl__Remove_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBaseElement___Z(
    QuickAccess* qat, CMFCRibbonBaseElement* source) {
    if (!qat || !source) return;
    const auto elements = qat->Children();
    auto it = std::find_if(elements.begin(), elements.end(), [&](auto* element) {
        return element != qat->Customize() && source->GetID() == element->GetID();
    });
    if (it == elements.end()) return;
    auto* old = *it;
    elements.erase(it);
    delete old;
    qat->Rebuild();
    qat->RebuildHidden();
}

// Symbol: ?GetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(
    QuickAccess* qat, CUIntList& commands) {
    commands.RemoveAll();
    if (!qat) return;
    for (auto* button : qat->Children()) {
        // mfc140u RVA 0x122b45 tests the CMFCRibbonSeparator descriptor.
        if (button->GetID() || rs::IsKindOf(button, "CMFCRibbonSeparator")) commands.AddTail(button->GetID());
    }
}

// Symbol: ?GetDefaultCommands@CMFCRibbonQuickAccessToolBar@@IEAAXAEAV?$CList@II@@@Z
extern "C" void MS_ABI impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(
    QuickAccess* qat, CUIntList& ids) {
    ids.RemoveAll();
    if (!qat) return;
    for (INT_PTR i = 0; i < qat->commands.GetCount(); ++i)
        if (qat->visible[i]) ids.AddTail(qat->commands[i]);
}

// Symbol: ?SetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBar@@AEBV?$CList@II@@PEAVCMFCRibbonQuickAccessCustomizeButton@@@Z
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEAVCMFCRibbonQuickAccessCustomizeButton___Z(
    QuickAccess* qat, CMFCRibbonBar* bar, const CUIntList& commands, CMFCRibbonBaseElement* customize) {
    if (qat) qat->SetCommands(bar, commands, customize);
}

// Symbol: ?SetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXPEAVCMFCRibbonBar@@AEBV?$CList@II@@PEB_W@Z
extern "C" void MS_ABI impl__SetCommands_CMFCRibbonQuickAccessToolBar__IEAAXPEAVCMFCRibbonBar__AEBV__CList_II__PEB_W_Z(
    QuickAccess* qat, CMFCRibbonBar* bar, const CUIntList& commands, LPCWSTR tooltip) {
    if (!qat) return;
    auto customize = std::make_unique<CustomizeButton>();
    openmfc::detail::Virtual<52>(impl__SetToolTipText_CMFCRibbonBaseElement__UEAAXPEB_W_Z)(customize.get(), tooltip);
    qat->SetCommands(bar, commands, customize.release());
}

// Symbol: ?ReplaceCommands@CMFCRibbonQuickAccessToolBar@@IEAAXAEBV?$CList@II@@@Z
extern "C" void MS_ABI impl__ReplaceCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEBV__CList_II___Z(
    QuickAccess* qat, const CUIntList& commands) {
    if (qat) qat->SetCommands(qat->pRibbonBar, commands, nullptr);
}

// Symbol: ?ResetCommands@CMFCRibbonQuickAccessToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__ResetCommands_CMFCRibbonQuickAccessToolBar__IEAAXXZ(QuickAccess* qat) {
    if (!qat) return;
    CUIntList commands;
    impl__GetDefaultCommands_CMFCRibbonQuickAccessToolBar__IEAAXAEAV__CList_II___Z(qat, commands);
    qat->SetCommands(qat->pRibbonBar, commands, nullptr);
}

// Symbol: ?RebuildKeys@CMFCRibbonQuickAccessToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildKeys_CMFCRibbonQuickAccessToolBar__IEAAXXZ(QuickAccess* qat) {
    if (qat) qat->Rebuild();
}

// Symbol: ?RebuildHiddenItems@CMFCRibbonQuickAccessToolBar@@IEAAXXZ
extern "C" void MS_ABI impl__RebuildHiddenItems_CMFCRibbonQuickAccessToolBar__IEAAXXZ(QuickAccess* qat) {
    if (qat) qat->RebuildHidden();
}

// Symbol: ?GetRegularSize@CMFCRibbonQuickAccessToolBar@@MEAA?AVCSize@@PEAVCDC@@@Z
extern "C" CSize* MS_ABI impl__GetRegularSize_CMFCRibbonQuickAccessToolBar__MEAA_AVCSize__PEAVCDC___Z(
    QuickAccess* qat, CSize* result, CDC* dc) {
    if (result) *result = qat ? qat->Measure(dc) : CSize(0, 0);
    return result;
}

// Symbol: ?GetActualWidth@CMFCRibbonQuickAccessToolBar@@IEBAHXZ
extern "C" int MS_ABI impl__GetActualWidth_CMFCRibbonQuickAccessToolBar__IEBAHXZ(
    const QuickAccess* qat) {
    if (!qat || qat->m_arButtons.IsEmpty()) return 0;
    return rs::Rect(qat->m_arButtons[qat->m_arButtons.GetUpperBound()]).right - qat->rect.left;
}

// Symbol: ?OnAfterChangeRect@CMFCRibbonQuickAccessToolBar@@MEAAXPEAVCDC@@@Z
extern "C" void MS_ABI impl__OnAfterChangeRect_CMFCRibbonQuickAccessToolBar__MEAAXPEAVCDC___Z(
    QuickAccess* qat, CDC* dc) {
    if (!qat) return;
    qat->Layout(dc);
}

// Symbol: ?OnSetAccData@CMFCRibbonQuickAccessToolBar@@MEAAHJ@Z
extern "C" int MS_ABI impl__OnSetAccData_CMFCRibbonQuickAccessToolBar__MEAAHJ_Z(
    QuickAccess* qat, long child) {
    if (!qat || child <= 0 || !qat->Window()) return FALSE;
    RibbonElementArray elements;
    qat->Visible(elements);
    if (child > elements.GetCount()) return FALSE;
    return openmfc::detail::Virtual<45>(impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z)(
        elements[child - 1], qat->pRibbonBar, qat->m_AccData);
}

// Symbol: ?SetACCData@CMFCRibbonQuickAccessToolBar@@MEAAHPEAVCWnd@@AEAVCAccessibilityData@@@Z
extern "C" int MS_ABI impl__SetACCData_CMFCRibbonQuickAccessToolBar__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
    QuickAccess* qat, CWnd* parent, CAccessibilityData& data) {
    if (!qat || !impl__SetACCData_CMFCRibbonBaseElement__UEAAHPEAVCWnd__AEAVCAccessibilityData___Z(
            qat, parent, data)) return FALSE;
    if (data.m_strAccName.IsEmpty()) data.m_strAccName = L"Quick Access Toolbar";
    data.m_strAccValue = data.m_strAccName;
    data.m_nAccRole = ROLE_SYSTEM_TOOLBAR;
    data.m_bAccState = 0;
    return TRUE;
}

// Symbol: ?get_accChildCount@CMFCRibbonQuickAccessToolBar@@MEAAJPEAJ@Z
extern "C" long MS_ABI impl__get_accChildCount_CMFCRibbonQuickAccessToolBar__MEAAJPEAJ_Z(
    QuickAccess* qat, long* count) {
    if (!qat || !count) return E_INVALIDARG;
    RibbonElementArray elements;
    qat->Visible(elements);
    *count = static_cast<long>(elements.GetCount());
    return S_OK;
}

// Symbol: ?get_accParent@CMFCRibbonQuickAccessToolBar@@MEAAJPEAPEAUIDispatch@@@Z
extern "C" long MS_ABI impl__get_accParent_CMFCRibbonQuickAccessToolBar__MEAAJPEAPEAUIDispatch___Z(
    QuickAccess* qat, IDispatch** result) {
    if (!qat || !result) return E_INVALIDARG;
    *result = static_cast<IDispatch*>(impl__GetAccessibleDispatch_CMFCRibbonBar__QEAAPEAUIDispatch__XZ(qat->pRibbonBar));
    return *result ? S_OK : S_FALSE;
}

// Symbol: ?accDoDefaultAction@CMFCRibbonQuickAccessToolBar@@MEAAJUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accDoDefaultAction_CMFCRibbonQuickAccessToolBar__MEAAJUtagVARIANT___Z(
    QuickAccess* qat, VARIANT child) {
    if (!qat || child.vt != VT_I4 || child.lVal < 0) return E_INVALIDARG;
    if (!child.lVal) return S_FALSE;
    RibbonElementArray elements;
    qat->Visible(elements);
    if (child.lVal > elements.GetCount()) return E_INVALIDARG;
    auto* element = elements[child.lVal - 1];
    if (!element) return S_FALSE;
    impl__NotifyCommand_CMFCRibbonBaseElement__QEAAHH_Z(element, TRUE);
    return S_OK;
}

// Symbol: ?accHitTest@CMFCRibbonQuickAccessToolBar@@MEAAJJJPEAUtagVARIANT@@@Z
extern "C" long MS_ABI impl__accHitTest_CMFCRibbonQuickAccessToolBar__MEAAJJJPEAUtagVARIANT___Z(
    QuickAccess* qat, long x, long y, VARIANT* child) {
    if (!qat || !child) return E_INVALIDARG;
    if (!qat->Window()) return S_FALSE;
    POINT point{x, y};
    ::ScreenToClient(qat->Window(), &point);
    child->vt = VT_I4;
    child->lVal = CHILDID_SELF;
    RibbonElementArray elements;
    qat->Visible(elements);
    for (long i = 0; i < elements.GetCount(); ++i) {
        const auto bounds = rs::Rect(elements[i]);
        if (::PtInRect(&bounds, point)) {
            child->lVal = i + 1;
            openmfc::detail::Virtual<44>(impl__OnSetAccData_CMFCRibbonQuickAccessToolBar__MEAAHJ_Z)(qat, i + 1);
            break;
        }
    }
    return S_OK;
}

// Symbol: ?accLocation@CMFCRibbonQuickAccessToolBar@@MEAAJPEAJ000UtagVARIANT@@@Z
extern "C" long MS_ABI impl__accLocation_CMFCRibbonQuickAccessToolBar__MEAAJPEAJ000UtagVARIANT___Z(
    QuickAccess* qat, long* x, long* y, long* width, long* height, VARIANT child) {
    if (!qat || !x || !y || !width || !height) return E_INVALIDARG;
    if (child.vt != VT_I4 || !qat->Window()) return S_OK;
    CRect rect;
    if (child.lVal == CHILDID_SELF) {
        RECT bounds = qat->rect;
        ::MapWindowPoints(qat->Window(), nullptr, reinterpret_cast<POINT*>(&bounds), 2);
        rect = CRect(bounds);
    } else {
        if (!openmfc::detail::Virtual<44>(impl__OnSetAccData_CMFCRibbonQuickAccessToolBar__MEAAHJ_Z)(qat, child.lVal)) return S_FALSE;
        rect = qat->m_AccData.m_rectAccLocation;
    }
    *x = rect.left;
    *y = rect.top;
    *width = rect.Width();
    *height = rect.Height();
    return S_OK;
}

// Symbol: ?accNavigate@CMFCRibbonQuickAccessToolBar@@MEAAJJUtagVARIANT@@PEAU2@@Z
extern "C" long MS_ABI impl__accNavigate_CMFCRibbonQuickAccessToolBar__MEAAJJUtagVARIANT__PEAU2__Z(
    QuickAccess* qat, long direction, VARIANT start, VARIANT* end) {
    if (!qat || !end) return E_INVALIDARG;
    end->vt = VT_EMPTY;
    if (start.vt != VT_I4) return E_INVALIDARG;
    long count = 0;
    openmfc::detail::Virtual<23>(impl__get_accChildCount_CMFCRibbonQuickAccessToolBar__MEAAJPEAJ_Z)(qat, &count);
    long child = start.lVal;
    if (!count || child < 0 || child > count) return S_FALSE;
    if (!child && direction == NAVDIR_FIRSTCHILD) child = 1;
    else if (!child && direction == NAVDIR_LASTCHILD) child = count;
    else if (child > 1 && (direction == NAVDIR_PREVIOUS || direction == NAVDIR_LEFT)) --child;
    else if (child > 0 && child < count && (direction == NAVDIR_NEXT || direction == NAVDIR_RIGHT)) ++child;
    else return S_FALSE;
    end->vt = VT_I4;
    end->lVal = child;
    return S_OK;
}

void OpenMfcRibbonQuickAccessChoices(CMFCRibbonBar& bar, CUIntList& ids) {
    auto& qat = *reinterpret_cast<QuickAccess*>(bar.m_QAToolbar);
    for (INT_PTR i = 0; i < qat.commands.GetCount(); ++i)
        if (qat.commands[i]) ids.AddTail(qat.commands[i]);
}

namespace {
HRESULT QuickAccess::get_accParent(IDispatch** parent) {
    return impl__get_accParent_CMFCRibbonQuickAccessToolBar__MEAAJPEAPEAUIDispatch___Z(this, parent);
}

HRESULT QuickAccess::get_accChildCount(long* count) {
    return impl__get_accChildCount_CMFCRibbonQuickAccessToolBar__MEAAJPEAJ_Z(this, count);
}

HRESULT QuickAccess::accLocation(long* x, long* y, long* width, long* height, VARIANT child) {
    return impl__accLocation_CMFCRibbonQuickAccessToolBar__MEAAJPEAJ000UtagVARIANT___Z(this, x, y, width, height, child);
}

HRESULT QuickAccess::accNavigate(long direction, VARIANT start, VARIANT* end) {
    return impl__accNavigate_CMFCRibbonQuickAccessToolBar__MEAAJJUtagVARIANT__PEAU2__Z(this, direction, start, end);
}

HRESULT QuickAccess::accHitTest(long x, long y, VARIANT* child) {
    return impl__accHitTest_CMFCRibbonQuickAccessToolBar__MEAAJJJPEAUtagVARIANT___Z(this, x, y, child);
}

HRESULT QuickAccess::accDoDefaultAction(VARIANT child) {
    return impl__accDoDefaultAction_CMFCRibbonQuickAccessToolBar__MEAAJUtagVARIANT___Z(this, child);
}

BOOL QuickAccess::OnSetAccData(long child) {
    return impl__OnSetAccData_CMFCRibbonQuickAccessToolBar__MEAAHJ_Z(this, child);
}

BOOL QuickAccess::SetACCData(CWnd* parent, CAccessibilityData& data) {
    return impl__SetACCData_CMFCRibbonQuickAccessToolBar__MEAAHPEAVCWnd__AEAVCAccessibilityData___Z(this, parent, data);
}

CSize QuickAccess::GetRegularSize(CDC* dc) {
    CSize result;
    impl__GetRegularSize_CMFCRibbonQuickAccessToolBar__MEAA_AVCSize__PEAVCDC___Z(this, &result, dc);
    return result;
}

void QuickAccess::OnAfterChangeRect(CDC* dc) {
    impl__OnAfterChangeRect_CMFCRibbonQuickAccessToolBar__MEAAXPEAVCDC___Z(this, dc);
}
}
