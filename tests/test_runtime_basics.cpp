// Command targets, archive operators, the global data of the feature pack and the
// helpers of its docking windows. Runs against either library.
#include <afxwin.h>
#include <afxcontrolbars.h>
#include <afxdisp.h>
#include <afxdocob.h>
#include <afxglobals.h>
#include <afxglobalutils.h>
#include <afxole.h>
#include <afxpriv2.h>
#include <atlcomcli.h>
#include <atltime.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <initializer_list>
#include <string>
#include <vector>

namespace runtime_basics {
#define CHECK(test) do { if (!(test)) { std::printf("failed line %d: %s\n", __LINE__, #test); ::TerminateProcess(::GetCurrentProcess(), 1); } } while (0)

class App : public CWinAppEx {
public:
    using CWinApp::SetRegistryKey;
} app;

class Frame : public CFrameWndEx {};

template<class Exception, class Call> bool Throws(Call call) {
    try {
        call();
    } catch (Exception* error) {
        error->Delete();
        return true;
    }
    return false;
}

// Archives

template<class Value> std::string Stored(Value value) {
    CMemFile file;
    CArchive archive(&file, CArchive::store);
    archive << value;
    archive.Close();
    const auto size = static_cast<size_t>(file.GetLength());
    BYTE* bytes = file.Detach();
    std::string text;
    for (size_t i = 0; i < size; ++i) {
        char digits[3];
        sprintf_s(digits, "%02x", bytes[i]);
        text += digits;
    }
    std::free(bytes);
    return text;
}

template<class Value> void Load(std::vector<BYTE> bytes, Value& value) {
    CMemFile file(bytes.data(), static_cast<UINT>(bytes.size()));
    CArchive archive(&file, CArchive::load);
    try {
        archive >> value;
    } catch (...) {
        archive.Abort();
        throw;
    }
}

void CheckArchives() {
    COleDateTime date;
    date.m_dt = 1.5;
    date.m_status = COleDateTime::null;
    CHECK(Stored(date) == "02000000" "000000000000f83f");
    COleCurrency money;
    money.m_cur.int64 = 0x123456789abcdefLL;
    money.m_status = COleCurrency::invalid;
    CHECK(Stored(money) == "01000000" "67452301" "efcdab89");
    CHECK(Stored(CTime(static_cast<__time64_t>(5))) == "0a000080" "0500000000000000");
    CHECK(Stored(CTimeSpan(static_cast<__time64_t>(0xffffffff))) == "ffffffff" && Stored(CTimeSpan(static_cast<__time64_t>(-2))) == "feffffff");
    CHECK(Throws<CInvalidArgException>([] { Stored(CTimeSpan(static_cast<__time64_t>(0x100000000))); }));
    CHECK(Stored(CComBSTR()) == "00000000" && Stored(CComBSTR(L"")) == "00000000" && Stored(CComBSTR(L"a\x20ac")) == "02000000" "6100ac20");

    COleDateTime loaded;
    Load({7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xf8, 0x3f}, loaded);
    CHECK(loaded.m_dt == 1.5 && loaded.m_status == 7);
    CTime time;
    Load({1, 0, 0, 0x80}, time);
    CHECK(time.GetTime() == -0x7fffffff);
    Load({0x0a, 0, 0, 0x80, 1, 0, 0, 0, 2, 0, 0, 0}, time);
    CHECK(time.GetTime() == 0x200000001);
    CTimeSpan span;
    Load({0xff, 0xff, 0xff, 0xff}, span);
    CHECK(span.GetTimeSpan() == -1);
    CComBSTR text(L"old");
    Load({2, 0, 0, 0, 'x', 0, 'y', 0}, text);
    CHECK(text == L"xy");
    Load({0xff, 0xff, 0xff, 0xff}, text);
    CHECK(text == L"xy");
    CHECK(Throws<CArchiveException>([&] { Load({3, 0, 0, 0, 'x', 0}, text); }) && !text.m_str);
    text = L"old";
    Load({0, 0, 0, 0}, text);
    CHECK(!text.m_str);
}

// Command targets

const GUID kGroup = {1, 2, 3, {4}};

class Target : public CCmdTarget {
public:
    using CCmdTarget::GetStackSize;
    using CCmdTarget::PushStackArgs;

    afx_msg void OnCommand() { calls += "command "; }
    afx_msg void OnRange(UINT id) { calls += "range" + std::to_string(id) + " "; }
    afx_msg BOOL OnDeclined(UINT) { calls += "declined "; return FALSE; }
    afx_msg void OnNotify(NMHDR*, LRESULT* result) { calls += "notify "; *result = 5; }

    BOOL Clicked() { calls += "clicked "; return handled; }
    BOOL Moved(UINT id, long x, LPCWSTR text) { calls += "moved" + std::to_string(id) + "," + std::to_string(x) + (std::wcscmp(text, L"hi") ? "? " : " "); return handled; }
    BOOL Ask(BOOL* allowed) { calls += *allowed ? "ask " : "ask? "; *allowed = allow; return handled; }
    BOOL Changed(UINT id) { calls += "changed" + std::to_string(id) + " "; return handled; }
    BOOL AskRange(UINT, BOOL*) { return FALSE; }
    BOOL Fail() { if (calls.empty()) AfxThrowOleDispatchException(7, L"text", 9); return TRUE; }

    void OnFinalRelease() override { calls += "final "; }

    std::string Take() { std::string taken; taken.swap(calls); return taken; }
    std::string calls;
    BOOL handled = TRUE, allow = TRUE;

    DECLARE_MESSAGE_MAP()
    DECLARE_OLECMD_MAP()
    DECLARE_EVENTSINK_MAP()
};

BEGIN_MESSAGE_MAP(Target, CCmdTarget)
    ON_COMMAND(100, &Target::OnCommand)
    ON_COMMAND_EX(100, &Target::OnDeclined)
    ON_COMMAND_RANGE(110, 120, &Target::OnRange)
    ON_COMMAND_EX(130, &Target::OnDeclined)
    ON_NOTIFY(77, 300, &Target::OnNotify)
    ON_CONTROL(5, 300, &Target::OnCommand)
END_MESSAGE_MAP()

BEGIN_OLECMD_MAP(Target, CCmdTarget)
    ON_OLECMD(nullptr, 5, 1000)
    ON_OLECMD(&kGroup, 5, 1001)
    ON_OLECMD(&kGroup, 5, 1002)
END_OLECMD_MAP()

BEGIN_EVENTSINK_MAP(Target, CCmdTarget)
    ON_EVENT(Target, 5, 1, Target::Clicked, VTS_NONE)
    ON_EVENT_RANGE(Target, 10, 20, 2, Target::Moved, VTS_I4 VTS_I4 VTS_WBSTR)
    ON_PROPNOTIFY(Target, 5, 4, Target::Ask, Target::Clicked)
    ON_PROPNOTIFY_RANGE(Target, 10, 20, 4, Target::AskRange, Target::Changed)
    ON_EVENT(Target, 5, 8, Target::Fail, VTS_NONE)
    ON_EVENT_REFLECT(Target, 9, Target::Clicked, VTS_NONE)
END_EVENTSINK_MAP()

void CheckCommands() {
    Target target;
    CHECK(target.OnCmdMsg(100, CN_COMMAND, nullptr, nullptr) == TRUE && target.Take() == "command ");
    CHECK(target.OnCmdMsg(100, MAKELONG(0, WM_COMMAND), nullptr, nullptr) == TRUE && target.Take() == "command ");
    CHECK(target.OnCmdMsg(120, CN_COMMAND, nullptr, nullptr) == TRUE && target.Take() == "range120 ");
    CHECK(!target.OnCmdMsg(130, CN_COMMAND, nullptr, nullptr) && target.Take() == "declined ");
    CHECK(!target.OnCmdMsg(121, CN_COMMAND, nullptr, nullptr) && !target.OnCmdMsg(100, CN_UPDATE_COMMAND_UI, nullptr, nullptr));
    CHECK(target.OnCmdMsg(300, 5, nullptr, nullptr) == TRUE && target.Take() == "command ");
    NMHDR header{nullptr, 300, 77};
    LRESULT result = 0;
    AFX_NOTIFY notify{&result, &header};
    CHECK(target.OnCmdMsg(300, MAKELONG(77, WM_NOTIFY), &notify, nullptr) == TRUE && target.Take() == "notify " && result == 5);

    AFX_CMDHANDLERINFO info{};
    CHECK(target.OnCmdMsg(130, CN_COMMAND, nullptr, &info) == TRUE && info.pTarget == &target && info.pmf && target.Take().empty());

    struct {
        const GUID* group;
        UINT expected;
    } groups[] = {{nullptr, 1000}, {&kGroup, 1001}, {&IID_IUnknown, 5}};
    for (const auto& item : groups) {
        OLECMD commands[] = {{5, 0}};
        COleCmdUI state(commands, 1, item.group);
        state.m_nID = 5;
        CHECK(target.OnCmdMsg(5, static_cast<int>(CN_OLECOMMAND), &state, nullptr) == (item.expected != 5) && state.m_nID == item.expected);
    }
    CHECK(Throws<CInvalidArgException>([&] { target.OnCmdMsg(5, static_cast<int>(CN_OLECOMMAND), nullptr, nullptr); }));
    CHECK(Throws<COleDispatchException>([&] { target.GetNotSupported(); }) && Throws<COleDispatchException>([&] { target.SetNotSupported(); }));
}

class Listener : public CCmdTarget {
public:
    AFX_MODULE_STATE* seen = nullptr;
    BOOL OnClicked() { seen = AfxGetModuleState(); return TRUE; }
    BOOL OnRequest(BOOL*) { return TRUE; }
    BOOL OnChanged() { return OnClicked(); }
    DECLARE_EVENTSINK_MAP()
};
BEGIN_EVENTSINK_MAP(Listener, CCmdTarget)
    ON_EVENT(Listener, 5, 1, Listener::OnClicked, VTS_NONE)
    ON_PROPNOTIFY(Listener, 5, 4, Listener::OnRequest, Listener::OnChanged)
END_EVENTSINK_MAP()

void CheckEvents() {
    Target target;
    CComVariant two[] = {L"hi", 42L};
    DISPPARAMS none{}, arguments{two, nullptr, 2, 0};
    AFX_EVENT clicked(AFX_EVENT::event, 1, &none);
    CHECK(target.OnEvent(5, &clicked, nullptr) && target.Take() == "clicked " && clicked.m_hResult == S_OK);
    CHECK(!target.OnEvent(6, &clicked, nullptr) && target.Take().empty());
    AFX_EVENT moved(AFX_EVENT::event, 2, &arguments);
    CHECK(target.OnEvent(12, &moved, nullptr) && target.Take() == "moved12,42 " && !target.OnEvent(21, &moved, nullptr));
    AFX_EVENT reflected(AFX_EVENT::event, 9, &none);
    CHECK(target.OnEvent(static_cast<UINT>(-1), &reflected, nullptr) && target.OnEvent(77, &reflected, nullptr) && target.Take() == "clicked clicked ");

    AFX_EVENT request(AFX_EVENT::propRequest, 4);
    for (const BOOL allow : {TRUE, FALSE}) {
        target.allow = allow;
        CHECK(target.OnEvent(5, &request, nullptr) == TRUE && target.Take() == "ask " && request.m_hResult == (allow ? S_OK : S_FALSE));
    }
    AFX_EVENT changed(AFX_EVENT::propChanged, 4);
    CHECK(target.OnEvent(5, &changed, nullptr) && target.OnEvent(15, &changed, nullptr) && target.Take() == "clicked changed15 ");
    target.handled = FALSE;
    CHECK(!target.OnEvent(5, &clicked, nullptr) && !target.OnEvent(5, &changed, nullptr) && target.Take() == "clicked clicked ");

    EXCEPINFO failure{};
    UINT wrong = 0;
    AFX_EVENT failing(AFX_EVENT::event, 8, &none, &failure, &wrong);
    CHECK(!target.OnEvent(5, &failing, nullptr) && failing.m_hResult == DISP_E_EXCEPTION && failure.wCode == 7 && !std::wcscmp(failure.bstrDescription, L"text"));
    ::SysFreeString(failure.bstrDescription);
    ::SysFreeString(failure.bstrSource);
    ::SysFreeString(failure.bstrHelpFile);
    AFX_CMDHANDLERINFO info{};
    CHECK(target.OnEvent(5, &clicked, &info) == TRUE && info.pTarget == &target && info.pmf && target.Take().empty());
    // Only events run in the module of the target, notifications in the one of the sender.
    {
        AFX_MODULE_STATE* const sender = AfxGetModuleState();
        auto& other = *new AFX_MODULE_STATE(TRUE, AfxWndProc, _MFC_VER);  // Wine blocks when it is deleted
        AfxSetModuleState(&other);
        Listener listener;
        AfxSetModuleState(sender);
        AFX_EVENT event(AFX_EVENT::event, 1, &none), change(AFX_EVENT::propChanged, 4);
        change.m_hResult = E_PENDING;
        CHECK(listener.OnEvent(5, &event, nullptr) && listener.seen == &other && AfxGetModuleState() == sender);
        CHECK(listener.OnEvent(5, &change, nullptr) && listener.seen == sender && change.m_hResult == S_OK);
    }
    // Without support for controls nobody can send an event.
    CHECK(Throws<CInvalidArgException>([&] { target.OnCmdMsg(5, static_cast<int>(CN_EVENT), &clicked, nullptr); }));
}

class Outer : public IUnknown {
public:
    STDMETHOD(QueryInterface)(REFIID, void** object) override { *object = nullptr; return E_NOINTERFACE; }
    STDMETHOD_(ULONG, AddRef)() override { return ++count; }
    STDMETHOD_(ULONG, Release)() override { return --count; }
    ULONG count = 1;
};

void CheckAggregation() {
    Target target;
    CHECK(!target.GetControllingUnknown());
    target.EnableAutomation();
    LPDISPATCH dispatch = target.GetIDispatch(FALSE);
    CHECK(dispatch && target.GetControllingUnknown() == dispatch && !target.m_xInnerUnknown);
    target.EnableAggregation();
    auto* inner = reinterpret_cast<IUnknown*>(&target.m_xInnerUnknown);
    CHECK(target.m_xInnerUnknown && target.GetControllingUnknown() == dispatch);

    Outer outer;
    target.m_pOuterUnknown = &outer;
    CHECK(target.GetControllingUnknown() == &outer);
    void* object = nullptr;
    CHECK(inner->QueryInterface(IID_IUnknown, &object) == S_OK && object == inner && target.m_dwRef == 2 && outer.count == 1);
    CHECK(inner->QueryInterface(IID_IDispatch, &object) == S_OK && object == dispatch && target.m_dwRef == 2 && outer.count == 2);
    CHECK(inner->QueryInterface(IID_IStream, &object) == E_NOINTERFACE && !object);
    CHECK(inner->AddRef() == 3 && inner->Release() == 2 && inner->Release() == 1 && target.calls.empty());
    CHECK(inner->Release() == 0 && target.Take() == "final ");
    target.m_pOuterUnknown = nullptr;
}

void CheckStack() {
    Target target;
    CHECK(Target::GetStackSize(reinterpret_cast<const BYTE*>(""), VT_EMPTY) == 8);
    CHECK(Target::GetStackSize(reinterpret_cast<const BYTE*>(VTS_I2 VTS_R8), VT_VARIANT) == 32);

    const auto push = [&](const char* types, VARIANT* values, UINT count, UINT named, std::vector<LONGLONG>& cells, UINT& wrong) {
        cells.assign(6, 0);
        VARIANT temporary[6]{};
        DISPPARAMS arguments{values, nullptr, count, named};
        const SCODE code = target.PushStackArgs(reinterpret_cast<BYTE*>(cells.data()), reinterpret_cast<const BYTE*>(types),
                                                nullptr, VT_EMPTY, &arguments, &wrong, temporary);
        for (VARIANT& value : temporary) ::VariantClear(&value);
        return code;
    };
    std::vector<LONGLONG> cells;
    UINT wrong = 99;
    CComVariant values[] = {-3L, L"12", 7L};
    CHECK(push(VTS_I4 VTS_I2 VTS_VARIANT, values, 3, 0, cells, wrong) == S_OK && wrong == 99);
    CHECK(cells[0] == reinterpret_cast<LONGLONG>(&target) && cells[1] == 7 && cells[2] == 12 && cells[3] == reinterpret_cast<LONGLONG>(&values[0]));
    CHECK(push(VTS_I4 VTS_I4 VTS_BOOL, values, 3, 0, cells, wrong) == S_OK && cells[3] == TRUE);
    CHECK(push(VTS_I4, values, 3, 0, cells, wrong) == DISP_E_BADPARAMCOUNT && wrong == 2);
    CHECK(push(VTS_I4 VTS_I4 VTS_I4 VTS_I4, values, 3, 0, cells, wrong) == DISP_E_PARAMNOTOPTIONAL && wrong == 3);
    CHECK(push(VTS_I4 VTS_PI4, values, 2, 0, cells, wrong) == DISP_E_TYPEMISMATCH && wrong == 0);
    CHECK(push(VTS_I4 VTS_I4 VTS_I4 VTS_VARIANT, values, 3, 0, cells, wrong) == S_OK);
    const auto* omitted = reinterpret_cast<const VARIANT*>(cells[4]);
    CHECK(omitted->vt == VT_ERROR && omitted->scode == DISP_E_PARAMNOTFOUND);
    CHECK(push("\x03\xff\x03", values, 2, 1, cells, wrong) == S_OK && cells[1] == 12 && cells[2] == -3);
}

// Global data

bool IsSolid(const CBrush& brush, COLORREF color) {
    LOGBRUSH data{};
    return ::GetObject(static_cast<HBRUSH>(brush.GetSafeHandle()), sizeof(data), &data) && data.lbStyle == BS_SOLID && data.lbColor == color;
}

LOGFONT Describe(CFont& font) {
    LOGFONT data{};
    CHECK(font.GetSafeHandle() && font.GetLogFont(&data));
    return data;
}

void CheckGlobalData() {
    AFX_GLOBAL_DATA data;
    CHECK(!data.m_bInitialized && data.m_bUseBuiltIn32BitIcons && data.m_nDragFrameThicknessFloat == 4 && data.m_nDragFrameThicknessDock == 3);
    CHECK(data.m_nAutoHideToolBarSpacing == 14 && data.m_nAutoHideToolBarMargin == 4 && data.m_nCoveredMainWndClientAreaPercent == 50 && data.m_nMaxToolTipWidth == -1);
    CHECK(Throws<CInvalidArgException>([&] { data.SetMenuFont(nullptr, TRUE); }));
    LOGFONT vertical{};
    vertical.lfHeight = -20;
    wcscpy_s(vertical.lfFaceName, L"Arial");
    CHECK(Throws<CInvalidArgException>([&] { data.SetMenuFont(&vertical, FALSE); }));

    data.Initialize();
    CHECK(data.clrBtnFace == ::GetSysColor(COLOR_BTNFACE) && data.clrBarFace == data.clrBtnFace && data.clrHotLinkNormalText == ::GetSysColor(COLOR_HOTLIGHT));
    CHECK(data.clrHotLinkHoveredText == RGB(0, 0, 255) && data.clrHotLinkVisitedText == RGB(128, 0, 128));
    CHECK(data.clrActiveCaptionGradient == ::GetSysColor(COLOR_GRADIENTACTIVECAPTION) && data.hbrBtnShadow == ::GetSysColorBrush(COLOR_BTNSHADOW));
    CHECK(IsSolid(data.brBtnFace, data.clrBtnFace) && IsSolid(data.brBlack, data.clrBtnDkShadow) && IsSolid(data.brHilite, data.clrHilite));
    if (data.m_nBitsPerPixel > 8) {
        const auto middle = [](int a, int b) { return a + (b - a) / 2; };
        const COLORREF from = data.clrBtnFace, to = data.clrBtnHilite;
        CHECK(IsSolid(data.brLight, RGB(middle(GetRValue(from), GetRValue(to)), middle(GetGValue(from), GetGValue(to)), middle(GetBValue(from), GetBValue(to)))));
    }
    LOGPEN pen{};
    CHECK(data.penBarShadow.GetLogPen(&pen) && pen.lopnColor == 0);
    CHECK(!data.m_bInSettingChange && data.m_bRefreshAutohideBars && data.IsAccessibilitySupport() && data.m_sizeSmallIcon.cx == ::GetSystemMetrics(SM_CXSMICON));

    data.clrBtnFace = 1;
    data.clrGrayedText = 2;
    CHECK(data.GetColor(COLOR_BTNFACE) == 1 && data.GetColor(COLOR_GRAYTEXT) == 2 && data.GetColor(COLOR_INFOBK) == ::GetSysColor(COLOR_INFOBK) && data.GetColor(-1) == ::GetSysColor(-1));

    CHECK(Describe(data.fontBold).lfWeight == FW_BOLD && Describe(data.fontUnderline).lfUnderline && !std::wcscmp(Describe(data.fontMarlett).lfFaceName, L"Marlett"));
    const LOGFONT down = Describe(data.fontVert), up = Describe(data.fontVertCaption);
    CHECK(down.lfEscapement == 2700 && down.lfOrientation == 900 && up.lfEscapement == 900 && !std::wcscmp(up.lfFaceName, L"Arial"));
    const LONG height = Describe(data.fontRegular).lfHeight, size = height < 0 ? -height : height;
    CHECK(size >= 11 && std::abs(Describe(data.fontSmall).lfHeight) == (size + 1) * 2 / 3);
    CHECK(data.SetMenuFont(&vertical, TRUE) && Describe(data.fontRegular).lfHeight == -20 && Describe(data.fontBold).lfHeight == -20);

    data.CleanUp();
    CHECK(!data.fontRegular.GetSafeHandle() && !data.brLight.GetSafeHandle() && data.brBtnFace.GetSafeHandle() && data.fontMarlett.GetSafeHandle());
    CHECK(!data.IsAccessibilitySupport() && data.Resume() && !data.IsAccessibilitySupport());
    data.EnableAccessibilitySupport(TRUE);
    CHECK(data.IsAccessibilitySupport() && data.GetHandCursor() == ::LoadCursor(nullptr, IDC_HAND));

    CString text(L"a<t> <t>x</t> LT\\n </t>b"), value;
    CHECK(data.ExcludeTag(text, L"t", value, TRUE) && text == L"ab" && value == L"<t>x</t> <\n");
    CHECK(!data.ExcludeTag(text, L"t", value));
    const CString name = data.RegisterWindowClass(L"Basics");
    WNDCLASS type{};
    CHECK(name.Left(7) == L"Basics:" && ::GetClassInfo(AfxGetInstanceHandle(), name, &type) && type.style == CS_DBLCLKS && data.RegisterWindowClass(L"Basics") == name);
}

// Helpers of the docking windows

class Pane : public CDockablePane {
public:
    void Create(CWnd& frame, CWnd& parent, UINT id, CRect rect) {
        CHECK(CDockablePane::Create(L"Pane", &frame, rect, TRUE, id, WS_CHILD | WS_VISIBLE | CBRS_LEFT | CBRS_FLOAT_MULTI));
        CWnd::SetParent(&parent);
        CWnd::SetWindowPos(nullptr, rect.left, rect.top, rect.Width(), rect.Height(), SWP_NOZORDER);
        EnableDocking(CBRS_ALIGN_ANY);
    }
    int GetCaptionHeight() const override { return caption; }
    void GetTabArea(CRect& top, CRect& bottom) const override { top.SetRect(0, 0, 9, 7); bottom.SetRect(0, 0, 9, tabs); }
    BOOL CanAcceptPane(const CBasePane* pane) const override { return pane != refused; }
    DWORD GetCurrentAlignment() const override { return side; }
    int caption = 20, tabs = 0;
    DWORD side = CBRS_ALIGN_LEFT;
    const CBasePane* refused = nullptr;
};

class Manager : public CPaneContainerManager {
public:
    CDockablePane* PaneFromPoint(CPoint, int, BOOL exact, BOOL& tab, BOOL& caption) override {
        tab = overTab;
        caption = FALSE;
        return exact ? hit : nullptr;
    }
    BOOL CheckForMiniFrameAndCaption(CPoint, CDockablePane**) override { return FALSE; }
    CDockablePane* hit = nullptr;
    BOOL overTab = FALSE;
};

DWORD Side(CPoint point, CBasePane* pane, BOOL outside, DWORD enabled = CBRS_ALIGN_ANY, const RECT* bounds = nullptr) {
    DWORD side = 1;
    return afxGlobalUtils.CheckAlignment(point, pane, 10, nullptr, outside, side, enabled, bounds) ? side : 0;
}

void CheckRectangles() {
    CRect rect(10, 20, 40, 100);
    afxGlobalUtils.FlipRect(rect, 90);
    CHECK(rect.left == 100 && rect.top == 10 && rect.right == 20 && rect.bottom == 40);
    rect.SetRect(10, 20, 40, 100);
    afxGlobalUtils.FlipRect(rect, -90);
    CHECK(rect.left == 20 && rect.top == 40 && rect.right == 100 && rect.bottom == 10);
    rect.SetRect(10, 20, 40, 100);
    afxGlobalUtils.FlipRect(rect, 180);
    CHECK(rect.left == 10 && rect.top == 100 && rect.right == 40 && rect.bottom == 20);
    afxGlobalUtils.FlipRect(rect, 45);
    CHECK(rect.top == 100);
    CHECK(afxGlobalUtils.GetOppositeAlignment(CBRS_ALIGN_LEFT) == CBRS_ALIGN_RIGHT && !afxGlobalUtils.GetOppositeAlignment(CBRS_ALIGN_ANY));

    const CPoint distant(-30000, 30000);
    MONITORINFO monitor{sizeof(monitor)};
    CHECK(::GetMonitorInfo(::MonitorFromPoint(distant, MONITOR_DEFAULTTONEAREST), &monitor));
    CRect margins(3, 5, 7, 11);
    rect = CRect(distant, CSize(40, 20));
    afxGlobalUtils.AdjustRectToWorkArea(rect, &margins);
    CHECK(rect == CRect(CPoint(monitor.rcWork.left + 3 - 40, monitor.rcWork.bottom - 11), CSize(40, 20)));
    const CRect partly(monitor.rcWork.left - 10, monitor.rcWork.top - 10, monitor.rcWork.left + 30, monitor.rcWork.top + 30);
    rect = partly;
    afxGlobalUtils.AdjustRectToWorkArea(rect);
    CHECK(rect == partly);
}

void CheckConversions() {
    CY money;
    DECIMAL number;
    CString text(L"old");
    CHECK(afxGlobalUtils.CyFromString(money, L"15") && money.int64 == 150000 && afxGlobalUtils.StringFromCy(text, money) && text == L"15");
    money.int64 = 7;
    CHECK(!afxGlobalUtils.CyFromString(money, L"x") && money.int64 == 7);
    CHECK(afxGlobalUtils.CyFromString(money, nullptr) && money.int64 == 0);
    CHECK(afxGlobalUtils.DecimalFromString(number, L"-250") && afxGlobalUtils.StringFromDecimal(text, number) && text == L"-250");
    CHECK(!afxGlobalUtils.DecimalFromString(number, L"x") && afxGlobalUtils.DecimalFromString(number, L"") && number.Lo64 == 0);
}

void CheckDocking() {
    Frame frame;
    CHECK(frame.Create(nullptr, L"Frame", WS_OVERLAPPEDWINDOW, CRect(40, 40, 740, 540)));
    CWnd nested;
    CHECK(nested.CreateEx(WS_EX_CLIENTEDGE, AfxRegisterWndClass(0), L"", WS_CHILD | WS_VISIBLE | WS_BORDER | WS_HSCROLL | WS_VSCROLL, CRect(30, 40, 630, 440), &frame, 5));
    Pane pane, other;
    pane.Create(frame, nested, 100, CRect(50, 60, 250, 180));
    other.Create(frame, frame, 101, CRect(0, 0, 90, 70));
    CRect rect;
    pane.GetWindowRect(rect);
    const int x = rect.CenterPoint().x, y = rect.CenterPoint().y;

    // Ten points inside or outside count. The caption belongs to the upper edge.
    CHECK(Side(CPoint(rect.left - 10, y), &pane, FALSE) == CBRS_ALIGN_LEFT && Side(CPoint(rect.left + 9, y), &pane, FALSE) == CBRS_ALIGN_LEFT);
    CHECK(!Side(CPoint(rect.left - 11, y), &pane, FALSE) && !Side(CPoint(rect.left + 10, y), &pane, FALSE));
    CHECK(Side(CPoint(rect.right - 10, y), &pane, FALSE) == CBRS_ALIGN_RIGHT && Side(CPoint(rect.right + 9, y), &pane, FALSE) == CBRS_ALIGN_RIGHT);
    CHECK(Side(CPoint(x, rect.top + 29), &pane, FALSE) == CBRS_ALIGN_TOP && !Side(CPoint(x, rect.top + 30), &pane, FALSE));
    CHECK(Side(CPoint(x, rect.bottom - 10), &pane, FALSE) == CBRS_ALIGN_BOTTOM && !Side(CPoint(x, rect.bottom - 11), &pane, FALSE));
    pane.tabs = 8;
    CHECK(Side(CPoint(x, rect.bottom - 18), &pane, FALSE) == CBRS_ALIGN_BOTTOM && !Side(CPoint(x, rect.bottom - 19), &pane, FALSE));
    CHECK(Side(rect.TopLeft(), &pane, FALSE) == CBRS_ALIGN_TOP && Side(rect.TopLeft(), &pane, FALSE, CBRS_ALIGN_LEFT) == CBRS_ALIGN_LEFT);
    CHECK(Side(CPoint(rect.left, rect.bottom - 1), &pane, FALSE) == CBRS_ALIGN_LEFT);
    CHECK(!Side(CPoint(rect.left, y), &pane, TRUE) && Side(CPoint(rect.left - 1, y), &pane, TRUE) == CBRS_ALIGN_LEFT && Side(CPoint(x, rect.top - 1), &pane, TRUE) == CBRS_ALIGN_TOP);
    const CRect bounds(500, 300, 700, 380);
    CHECK(Side(CPoint(505, 340), nullptr, FALSE, CBRS_ALIGN_ANY, bounds) == CBRS_ALIGN_LEFT && !Side(CPoint(505, 340), nullptr, FALSE));

    Manager manager;
    CDockablePane* target = &other;
    DWORD side = 1;
    BOOL tab = TRUE, caption = TRUE;
    CHECK(afxGlobalUtils.GetPaneAndAlignFromPoint(manager, CPoint(x, y), &target, side, tab, caption) && !target && side == 1 && !tab && !caption);
    manager.hit = &pane;
    CHECK(afxGlobalUtils.GetPaneAndAlignFromPoint(manager, CPoint(x, y), &target, side, tab, caption) && !target && side == 1);
    CHECK(afxGlobalUtils.GetPaneAndAlignFromPoint(manager, CPoint(rect.right - 3, y), &target, side, tab, caption) && target == &pane && side == CBRS_ALIGN_RIGHT);

    const auto expect = [&](CPoint point, CWnd& window, BOOL& asTab) {
        CRect result(1, 2, 3, 4);
        afxGlobalUtils.CalcExpectedDockedRect(manager, &window, point, result, asTab, &target);
        return result;
    };
    BOOL asTab = TRUE;
    CHECK(expect(CPoint(rect.right - 3, y), other, asTab) == CRect(rect.right - 90, rect.top, rect.right, rect.bottom) && !asTab && target == &pane);
    CHECK(expect(CPoint(x, rect.top + 3), other, asTab) == CRect(rect.left, rect.top, rect.right, rect.top + rect.Height() / 2));
    CHECK(expect(CPoint(x, y), other, asTab).IsRectNull() && !target);
    CHECK(expect(CPoint(x, rect.top + 3), pane, asTab).IsRectNull() && target == &pane && expect(CPoint(x, rect.top + 3), nested, asTab).IsRectNull());
    manager.overTab = TRUE;
    CHECK(!expect(CPoint(x, y), other, asTab).IsRectNull() && asTab);
    pane.refused = &other;
    CHECK(expect(CPoint(x, y), other, asTab).IsRectNull() && !asTab);
    pane.refused = nullptr;
    other.EnableDocking(CBRS_ALIGN_LEFT | CBRS_ALIGN_TOP);
    CHECK(expect(CPoint(x, y), other, asTab).IsRectNull() && !asTab);
    manager.overTab = FALSE;
    CHECK(!expect(CPoint(x, rect.top + 3), other, asTab).IsRectNull() && expect(CPoint(rect.right - 3, y), other, asTab).IsRectNull());
    pane.side = CBRS_ALIGN_BOTTOM;
    CHECK(expect(CPoint(x, rect.top + 3), other, asTab).IsRectNull());

    CHECK(afxGlobalUtils.CanBeAttached(&pane) && !afxGlobalUtils.CanBeAttached(&frame) && Throws<CInvalidArgException>([] { afxGlobalUtils.CanBeAttached(nullptr); }));
    CHECK(afxGlobalUtils.CanPaneBeInFloatingMultiPaneFrameWnd(&pane) && !afxGlobalUtils.CanPaneBeInFloatingMultiPaneFrameWnd(&frame));
    other.SetPaneStyle(other.GetPaneStyle() & ~CBRS_FLOAT_MULTI);
    CHECK(!afxGlobalUtils.CanPaneBeInFloatingMultiPaneFrameWnd(&other));

    // Panes wait outside of their new parent. Hidden ones may stay.
    CObList panes;
    panes.AddTail(&pane);
    panes.AddTail(&other);
    other.ShowWindow(SW_HIDE);
    afxGlobalUtils.SetNewParent(panes, &frame, TRUE);
    CHECK(pane.GetParent() == &frame && (pane.GetStyle() & WS_VISIBLE));
    pane.GetWindowRect(rect);
    frame.ScreenToClient(rect);
    CHECK(rect == CRect(-200, -120, 0, 0));
    afxGlobalUtils.SetNewParent(panes, &nested, TRUE);
    CHECK(pane.GetParent() == &nested && other.GetParent() == &frame && !(other.GetStyle() & WS_VISIBLE));
    afxGlobalUtils.SetNewParent(panes, &nested, FALSE);
    CHECK(other.GetParent() == &nested && (other.GetStyle() & WS_VISIBLE));
}
}

int main() {
    using namespace runtime_basics;
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0) && AfxOleInit());
    app.SetRegistryKey(L"OpenMFC runtime tests");
    app.InitKeyboardManager();
    app.InitContextMenuManager();
    CheckArchives();
    CheckCommands();
    CheckEvents();
    CheckAggregation();
    CheckStack();
    CheckGlobalData();
    CheckRectangles();
    CheckConversions();
    CheckDocking();
    std::puts("Runtime basics tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
