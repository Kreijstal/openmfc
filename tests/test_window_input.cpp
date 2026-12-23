// Independent x64 client for the touch, gesture and accessibility entry points
// of a window, for the window procedure and for the centring of dialogs. The
// library has to call the overrides of the client.
#define _AFX_NOFORCE_LIBS
#define _ATL_NO_DEFAULT_LIBS
#include <afxwin.h>
#include <afxole.h>
#include <oleacc.h>
#include <tpcshrd.h>

#include <cstdio>
#include <cstdlib>
#include <cwchar>

#pragma comment(lib, "oleacc.lib")

// Exported, but not in the public headers.
extern LRESULT AFXAPI AfxCallWndProc(CWnd*, HWND, UINT, WPARAM, LPARAM);

namespace {
#define CHECK(test) do { if (!(test)) std::printf("DIFF line %d: %s\n", __LINE__, #test); } while (0)

class App : public CWinApp {
public:
    LRESULT ProcessWndProcException(CException*, const MSG* message) override {
        ++exceptions;
        failed = *message;
        return 4321;
    }
    int exceptions = 0;
    MSG failed{};
} app;

class Failure : public CException {
public:
    ~Failure() override { ++deleted; }
    static int deleted;
};
int Failure::deleted;

VARIANT Number(long value) {
    VARIANT result;
    ::VariantInit(&result);
    result.vt = VT_I4;
    result.lVal = value;
    return result;
}

VARIANT Text(LPCWSTR value) {
    VARIANT result;
    ::VariantInit(&result);
    result.vt = VT_BSTR;
    result.bstrVal = ::SysAllocString(value);
    return result;
}

VARIANT Output(long& value) {
    VARIANT result;
    ::VariantInit(&result);
    result.vt = VT_BYREF | VT_I4;
    result.plVal = &value;
    return result;
}

class Window : public CWnd {
public:
    // Handlers of input messages.
    ULONG GetGestureStatus(CPoint point) override {
        touched = point;
        return TABLET_DISABLE_FLICKS;
    }
    BOOL OnTouchInputs(UINT count, PTOUCHINPUT inputs) override {
        ++batches;
        return CWnd::OnTouchInputs(count, inputs);
    }
    BOOL OnTouchInput(CPoint point, int, int count, PTOUCHINPUT) override {
        ++touches;
        touched = point;
        total = count;
        return accept;
    }
    BOOL OnGestureZoom(CPoint, long) override { return ++gestures; }
    BOOL OnGesturePan(CPoint, CPoint) override { return ++gestures; }
    BOOL OnGestureRotate(CPoint, double) override { return ++gestures; }
    BOOL OnGestureTwoFingerTap(CPoint) override { return ++gestures; }
    BOOL OnGesturePressAndTap(CPoint, long) override { return ++gestures; }
    // Messages inside messages.
    LRESULT WindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        switch (message) {
        case kOuter: {
            CHECK(IsCurrent(kOuter, wp, lp));
            CHECK(SendMessage(kInner, 5, 6) == 56);
            CHECK(IsCurrent(kOuter, wp, lp));
            const LRESULT failure = SendMessage(kThrow, 7, 8);
            CHECK(IsCurrent(kOuter, wp, lp));
            return failure;
        }
        case kInner:
            CHECK(IsCurrent(kInner, 5, 6));
            return 56;
        case kThrow:
            THROW(new Failure);
        }
        return CWnd::WindowProc(message, wp, lp);
    }
    bool IsCurrent(UINT message, WPARAM wp, LPARAM lp) const {
        const MSG* current = GetCurrentMessage();
        return current->hwnd == m_hWnd && current->message == message && current->wParam == wp && current->lParam == lp;
    }
    enum { kOuter = WM_APP + 1, kInner, kThrow };

    LRESULT DefWindowProc(UINT message, WPARAM wp, LPARAM lp) override {
        if (message == WM_GESTURE || message == WM_TOUCH) {
            ++defaults;
            return 77;
        }
        return CWnd::DefWindowProc(message, wp, lp);
    }

    // Accessibility.
    HRESULT get_accChildCount(long* count) override {
        *count = 5;
        return S_OK;
    }
    HRESULT get_accName(VARIANT which, BSTR* name) override {
        child = which.lVal;
        *name = ::SysAllocString(L"Client name");
        return S_OK;
    }
    HRESULT get_accRole(VARIANT which, VARIANT* role) override {
        child = which.lVal;
        *role = Number(ROLE_SYSTEM_CLOCK);
        return S_OK;
    }
    HRESULT accSelect(long flags, VARIANT which) override {
        first = flags;
        child = which.lVal;
        return S_OK;
    }
    HRESULT accLocation(long* left, long* top, long* width, long* height, VARIANT which) override {
        *left = 1;
        *top = 2;
        *width = 3;
        *height = 4;
        child = which.lVal;
        return S_OK;
    }
    HRESULT accNavigate(long direction, VARIANT which, VARIANT* end) override {
        first = direction;
        child = which.lVal;
        *end = Number(9);
        return S_OK;
    }
    HRESULT accHitTest(long x, long y, VARIANT* hit) override {
        first = x;
        second = y;
        *hit = Number(6);
        return S_OK;
    }
    HRESULT accDoDefaultAction(VARIANT which) override {
        ++actions;
        child = which.lVal;
        return S_OK;
    }
    HRESULT put_accValue(VARIANT which, BSTR value) override {
        child = which.lVal;
        written = value;
        return S_OK;
    }

    // The proxy refuses assignments, so they are tested on the embedded interface.
    HRESULT PutValue(long which, LPCWSTR value) {
        XAccessible& accessible = m_xAccessible;
        CComBSTR text(value);
        return accessible.put_accValue(Number(which), text);
    }
    HRESULT GetServerWindow(HWND* result) {
        XAccessibleServer& server = m_xAccessibleServer;
        return server.GetHWND(result);
    }
    BOOL SendTouches(UINT count, PTOUCHINPUT inputs) { return CWnd::OnTouchInputs(count, inputs); }

    void EnableAccessibility() { m_bEnableActiveAccessibility = true; }
    // Not an IAccessible: the public headers declare its functions in another order.
    auto* Accessible() { return &m_xAccessible; }

    CPoint touched;
    BOOL accept = TRUE;
    int batches = 0, touches = 0, total = 0, gestures = 0, defaults = 0, actions = 0;
    long child = -1, first = 0, second = 0;
    CString written;
};

void Create(CWnd& window) {
    CHECK(window.CreateEx(0, AfxRegisterWndClass(0), L"Input", WS_OVERLAPPEDWINDOW, CRect(100, 120, 400, 360), nullptr, 0));
}

void CheckGestureStatus(Window& window) {
    // The message has a point of the screen, the function one of the client area.
    CPoint origin(0, 0);
    window.ClientToScreen(&origin);
    CHECK(window.SendMessage(WM_TABLET_QUERYSYSTEMGESTURESTATUS, 0, MAKELPARAM(origin.x + 7, origin.y + 9)) == TABLET_DISABLE_FLICKS);
    CHECK(window.touched == CPoint(7, 9));
    CHECK(window.SendMessage(WM_TABLET_QUERYSYSTEMGESTURESTATUS, 0, MAKELPARAM(-20, -30)) == TABLET_DISABLE_FLICKS);
    CHECK(window.touched == CPoint(-20 - origin.x, -30 - origin.y));

    // Microsoft documents that CWnd turns press-and-hold off (KB 2846829).
    CWnd plain;
    Create(plain);
    CHECK(plain.SendMessage(WM_TABLET_QUERYSYSTEMGESTURESTATUS, 0, 0) == TABLET_DISABLE_PRESSANDHOLD);
    plain.DestroyWindow();
}

// Windows itself drops these messages when their handle is not valid.
LRESULT Deliver(Window& window, UINT message, WPARAM wp, LPARAM lp) {
    return AfxCallWndProc(&window, window.m_hWnd, message, wp, lp);
}

void CheckInvalidHandles(Window& window) {
    CHECK(Deliver(window, WM_GESTURE, 0, 0) == 77);
    CHECK(window.defaults == 1 && window.gestures == 0);
    CHECK(Deliver(window, WM_TOUCH, MAKEWPARAM(1, 0), 0) == 77);
    CHECK(window.defaults == 2 && window.batches == 0 && window.touches == 0);
    CHECK(Deliver(window, WM_TOUCH, 0, 0) == 77);
    CHECK(window.defaults == 3 && window.batches == 0);
}

void CheckTouches(Window& window) {
    CPoint origin(0, 0);
    window.ClientToScreen(&origin);
    TOUCHINPUT inputs[2]{};
    for (int i = 0; i < 2; ++i) {
        // Touch coordinates are hundredths of a pixel of the screen.
        inputs[i].x = (origin.x + 10 + i) * 100;
        inputs[i].y = (origin.y + 20) * 100;
    }
    window.touches = 0;
    CHECK(window.SendTouches(2, inputs));
    CHECK(window.touches == 2 && window.total == 2 && window.touched == CPoint(11, 20));
    window.accept = FALSE;
    CHECK(!window.SendTouches(2, inputs));
    window.accept = TRUE;
}

void CheckRegistration(Window& window) {
    for (int f = 0; f < 2; ++f) for (int on = 1; on >= 0; --on) { ::SetLastError(0); int r = window.RegisterTouchWindow(on, f ? TWF_WANTPALM : 0); int e = ::GetLastError(); ULONG q = 0; int s = ::IsTouchWindow(window.m_hWnd, &q); printf("touch flags %d on %d: result %d error %d mfc %d system %d %lu\n", f, on, r, e, window.IsTouchWindow(), s, q); }
    printf("touch digitizer %d\n", ::GetSystemMetrics(94));
    // Wine may not support touch, but the state follows the result.
    CHECK(!window.IsTouchWindow());
    const BOOL registered = window.RegisterTouchWindow(TRUE, TWF_WANTPALM);
    CHECK(!window.IsTouchWindow() == !registered);
    window.RegisterTouchWindow(FALSE);
    CHECK(!window.IsTouchWindow());
}

void CheckMessages(Window& window) {
    app.exceptions = Failure::deleted = 0;
    CHECK(window.SendMessage(Window::kOuter, 3, 4) == 4321);
    CHECK(app.exceptions == 1);
    CHECK(app.failed.hwnd == window.m_hWnd && app.failed.message == Window::kThrow);
    CHECK(app.failed.wParam == 7 && app.failed.lParam == 8);
    CHECK(Failure::deleted == 1);
}

class Dialog : public CDialog {
public:
    enum Action { kNothing, kMove, kResize, kShow };
    explicit Dialog(Action action, BOOL automatic = TRUE) : action_(action), automatic_(automatic) {}
    BOOL OnInitDialog() override {
        CDialog::OnInitDialog();
        if (action_ == kMove) SetWindowPos(nullptr, 31, 37, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        if (action_ == kResize) SetWindowPos(nullptr, 0, 0, 60, 44, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        if (action_ == kShow) ShowWindow(SW_SHOWNA);
        GetWindowRect(&initial);
        return FALSE;
    }
    BOOL CheckAutoCenter() override { return automatic_; }
    CRect Open(CWnd& owner) {
        // An empty template: no controls, menu, class or title.
        struct { DLGTEMPLATE header; WORD menu, type, title; } data{};
        data.header.style = WS_POPUP | WS_BORDER;
        data.header.cx = 40;
        data.header.cy = 20;
        // Only a dialog that blocks its owner is centred.
        if (modal) owner.EnableWindow(FALSE);
        CHECK(CreateIndirect(&data.header, &owner));
        owner.EnableWindow(TRUE);
        CRect bounds;
        GetWindowRect(&bounds);
        DestroyWindow();
        return bounds;
    }
    CRect initial;
    bool modal = true;

private:
    Action action_;
    BOOL automatic_;
};

// Rounding is up to the library.
bool IsCentred(const CRect& bounds, const CRect& reference) {
    const CPoint distance = bounds.CenterPoint() - reference.CenterPoint();
    return std::abs(distance.x) <= 1 && std::abs(distance.y) <= 1;
}

void CheckCentring(CWnd& owner) {
    owner.ShowWindow(SW_SHOWNA);
    CRect reference;
    owner.GetWindowRect(&reference);
    {
        Dialog dialog(Dialog::kNothing);
        const CRect bounds = dialog.Open(owner);
        CHECK(IsCentred(bounds, reference));
        CHECK(bounds.Size() == dialog.initial.Size());
    }
    {
        Dialog dialog(Dialog::kNothing);
        dialog.modal = false;
        const CRect bounds = dialog.Open(owner);
        CHECK(bounds == dialog.initial);
    }
    {
        Dialog dialog(Dialog::kMove);
        const CRect bounds = dialog.Open(owner);
        CHECK(bounds.TopLeft() == CPoint(31, 37));
    }
    {
        Dialog dialog(Dialog::kNothing, FALSE);
        const CRect bounds = dialog.Open(owner);
        CHECK(bounds == dialog.initial);
    }
    {
        Dialog dialog(Dialog::kShow);
        const CRect bounds = dialog.Open(owner);
        CHECK(bounds == dialog.initial);
    }
    {
        // A new size is not a new position.
        Dialog dialog(Dialog::kResize);
        const CRect bounds = dialog.Open(owner);
        CHECK(IsCentred(bounds, reference));
    }
    owner.ShowWindow(SW_HIDE);
    {
        Dialog dialog(Dialog::kNothing);
        const CRect bounds = dialog.Open(owner);
        CHECK(bounds.TopLeft() != dialog.initial.TopLeft());
        CHECK(!IsCentred(bounds, reference));
    }
}

template<class Object>
HRESULT Invoke(Object* object, DISPID id, WORD flags, VARIANT* arguments, UINT count, VARIANT* result) {
    DISPPARAMS params{arguments, nullptr, count, 0};
    return object->Invoke(id, IID_NULL, LOCALE_USER_DEFAULT, flags, &params, result, nullptr, nullptr);
}

template<class Object>
void CheckNames(Object* object) {
    const struct { LPCWSTR name; DISPID id; } members[] = {
        {L"accParent", DISPID_ACC_PARENT}, {L"accName", DISPID_ACC_NAME}, {L"accHelpTopic", DISPID_ACC_HELPTOPIC},
        {L"accSelect", DISPID_ACC_SELECT}, {L"accDoDefaultAction", DISPID_ACC_DODEFAULTACTION},
    };
    for (const auto& member : members) {
        LPOLESTR name = const_cast<LPOLESTR>(member.name);
        DISPID id = 0;
        CHECK(object->GetIDsOfNames(IID_NULL, &name, 1, LOCALE_USER_DEFAULT, &id) == S_OK && id == member.id);
    }
    LPOLESTR unknown = const_cast<LPOLESTR>(L"accNothing");
    DISPID id = 0;
    CHECK(object->GetIDsOfNames(IID_NULL, &unknown, 1, LOCALE_USER_DEFAULT, &id) == DISP_E_UNKNOWNNAME);
}

template<class Object>
void CheckInvoke(Window& window, Object* object) {
    CComVariant result;
    VARIANT child = Number(3);
    CHECK(Invoke(object, DISPID_ACC_NAME, DISPATCH_PROPERTYGET, &child, 1, &result) == S_OK);
    CHECK(result.vt == VT_BSTR && std::wcscmp(result.bstrVal, L"Client name") == 0 && window.child == 3);
    result.Clear();
    CHECK(Invoke(object, DISPID_ACC_ROLE, DISPATCH_PROPERTYGET, &child, 1, &result) == S_OK);
    CHECK(result.vt == VT_I4 && result.lVal == ROLE_SYSTEM_CLOCK);
    result.Clear();
    CHECK(Invoke(object, DISPID_ACC_CHILDCOUNT, DISPATCH_PROPERTYGET, nullptr, 0, &result) == S_OK);
    CHECK(result.vt == VT_I4 && result.lVal == 5);
    result.Clear();

    // The arguments are in reverse order.
    VARIANT point[]{Number(22), Number(11)};
    CHECK(Invoke(object, DISPID_ACC_HITTEST, DISPATCH_METHOD, point, 2, &result) == S_OK);
    CHECK(window.first == 11 && window.second == 22 && result.vt == VT_I4 && result.lVal == 6);
    result.Clear();
    VARIANT navigation[]{Number(4), Number(NAVDIR_NEXT)};
    CHECK(Invoke(object, DISPID_ACC_NAVIGATE, DISPATCH_METHOD, navigation, 2, &result) == S_OK);
    CHECK(window.first == NAVDIR_NEXT && window.child == 4 && result.vt == VT_I4 && result.lVal == 9);
    VARIANT selection[]{Number(2), Number(SELFLAG_TAKEFOCUS)};
    CHECK(Invoke(object, DISPID_ACC_SELECT, DISPATCH_METHOD, selection, 2, nullptr) == S_OK);
    CHECK(window.first == SELFLAG_TAKEFOCUS && window.child == 2);
    CHECK(Invoke(object, DISPID_ACC_DODEFAULTACTION, DISPATCH_METHOD, &child, 1, nullptr) == S_OK);
    CHECK(window.actions == 1 && window.child == 3);

    long left = 0, top = 0, width = 0, height = 0;
    VARIANT location[]{Number(8), Output(height), Output(width), Output(top), Output(left)};
    CHECK(Invoke(object, DISPID_ACC_LOCATION, DISPATCH_METHOD, location, 5, nullptr) == S_OK);
    CHECK(left == 1 && top == 2 && width == 3 && height == 4 && window.child == 8);
}

template<class Object>
void CheckInvokeErrors(Window& window, Object* object) {
    CComVariant result;
    VARIANT numbers[]{Number(1), Number(2), Number(3)};
    CHECK(Invoke(object, 12345, DISPATCH_PROPERTYGET | DISPATCH_METHOD, nullptr, 0, &result) == DISP_E_MEMBERNOTFOUND);
    CHECK(Invoke(object, DISPID_ACC_NAME, DISPATCH_PROPERTYGET, numbers, 2, &result) == DISP_E_BADPARAMCOUNT);
    result.Clear();
    CHECK(Invoke(object, DISPID_ACC_HITTEST, DISPATCH_METHOD, numbers, 1, &result) == DISP_E_BADPARAMCOUNT);
    result.Clear();
    CHECK(Invoke(object, DISPID_ACC_HITTEST, DISPATCH_METHOD, numbers, 3, &result) == DISP_E_BADPARAMCOUNT);
    result.Clear();

    window.first = window.second = 0;
    VARIANT point[]{Number(22), Text(L"left")};
    CHECK(Invoke(object, DISPID_ACC_HITTEST, DISPATCH_METHOD, point, 2, &result) == DISP_E_TYPEMISMATCH);
    CHECK(window.first == 0 && window.second == 0);
    ::VariantClear(&point[1]);
}

void CheckServer(Window& window) {
    HWND handle = nullptr;
    CHECK(window.GetServerWindow(&handle) == S_OK);
    CHECK(handle == window.m_hWnd);
}

void CheckAccessibility(Window& window) {
    window.EnableAccessibility();
    auto* object = window.Accessible();
    long count = 0;
    CHECK(object->get_accChildCount(&count) == S_OK && count == 5);
    CheckNames(object);
    CheckInvoke(window, object);
    CheckInvokeErrors(window, object);

    CHECK(window.PutValue(4, L"direct") == S_OK && window.child == 4 && window.written == L"direct");
    CheckServer(window);

    // Last, because Wine cannot create the system proxy that Microsoft's library
    // asks for, and the window is unusable for accessibility after that.
    void* found = nullptr;
    if (FAILED(::AccessibleObjectFromWindow(window.m_hWnd, static_cast<DWORD>(OBJID_CLIENT), __uuidof(IAccessible), &found)))
        return;
    CComPtr<IAccessible> system;
    system.Attach(static_cast<IAccessible*>(found));
    CComBSTR name;
    CHECK(system->get_accName(Number(CHILDID_SELF), &name) == S_OK && name == L"Client name" &&
          window.child == CHILDID_SELF);
    CheckNames(system.p);
}
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    CHECK(AfxWinInit(::GetModuleHandle(nullptr), nullptr, ::GetCommandLine(), 0));
    CHECK(AfxOleInit());
    Window window;
    Create(window);
    CheckMessages(window);
    CheckCentring(window);
    CheckGestureStatus(window);
    CheckInvalidHandles(window);
    CheckTouches(window);
    CheckRegistration(window);
    CheckAccessibility(window);
    window.DestroyWindow();
    std::puts("Window input tests passed");
    std::fflush(stdout);
    ::TerminateProcess(::GetCurrentProcess(), 0);
}
