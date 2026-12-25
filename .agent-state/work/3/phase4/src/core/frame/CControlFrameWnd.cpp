// CControlFrameWnd: the window around an OLE control that is open outside of its
// container. It ends with its window.
#include "detail/ManualSmallStubImplementationsSupport.h"

extern "C" int MS_ABI impl__AfxEndDeferRegisterClass__YAHJ_Z(long);
extern "C" const AFX_MSGMAP* MS_ABI impl__GetThisMessageMap_CControlFrameWnd__KAPEBUAFX_MSGMAP__XZ();
extern "C" CWnd* MS_ABI impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(COleControl*);
extern "C" void MS_ABI impl__GetUserType_COleControl__IEAAXPEA_W_Z(COleControl*, wchar_t*);

namespace {
class ControlFrame : public CWnd {
public:
    explicit ControlFrame(COleControl* control) : m_pCtrl(control) {}

    // After the virtual functions of CWnd.
    virtual BOOL Create(const wchar_t* title) {
        return CWnd::CreateEx(0, nullptr, title, WS_CAPTION | WS_SYSMENU, CW_USEDEFAULT, CW_USEDEFAULT,
                              CW_USEDEFAULT, CW_USEDEFAULT, nullptr, nullptr, nullptr);
    }

    BOOL PreCreateWindow(CREATESTRUCTW& create) override {
        if (!create.lpszClass) {
            impl__AfxEndDeferRegisterClass__YAHJ_Z(1);   // AFX_WND_REG
            create.lpszClass = L"AfxWnd140u";
        }
        return TRUE;
    }

    const AFX_MSGMAP* GetMessageMap() const override {
        return impl__GetThisMessageMap_CControlFrameWnd__KAPEBUAFX_MSGMAP__XZ();
    }

    void PostNcDestroy() override { delete this; }

    void OnActivate() {
        Default();
        if (m_pCtrl) impl__SetFocus_COleControl__QEAAPEAVCWnd__XZ(m_pCtrl);
    }

    void OnClose() {
        const HWND window = m_hWnd;
        if (m_pCtrl) m_pCtrl->OnFrameClose();
        if (::IsWindow(window)) DestroyWindow();
    }

private:
    COleControl* m_pCtrl;
};

ControlFrame* Frame(void* frame) { return static_cast<ControlFrame*>(static_cast<CWnd*>(frame)); }
}

// Symbol: ??0CControlFrameWnd@@QEAA@PEAVCOleControl@@@Z
extern "C" void* MS_ABI impl___0CControlFrameWnd__QEAA_PEAVCOleControl___Z(
    void* pThis, void* pControl) {
    return pThis ? ::new(pThis) ControlFrame(static_cast<COleControl*>(pControl)) : nullptr;
}
// Symbol: ?Create@CControlFrameWnd@@UEAAHPEB_W@Z
extern "C" int MS_ABI impl__Create_CControlFrameWnd__UEAAHPEB_W_Z(
    void* pThis, const wchar_t* pszFrameTitle) { return Frame(pThis)->ControlFrame::Create(pszFrameTitle); }

// Symbol: ?OnActivate@CControlFrameWnd@@IEAAXIPEAVCWnd@@H@Z
extern "C" void MS_ABI impl__OnActivate_CControlFrameWnd__IEAAXIPEAVCWnd__H_Z(
    void* pThis, unsigned int, void*, int) { Frame(pThis)->OnActivate(); }

// Symbol: ?OnClose@CControlFrameWnd@@IEAAXXZ
extern "C" void MS_ABI impl__OnClose_CControlFrameWnd__IEAAXXZ(void* pThis) { Frame(pThis)->OnClose(); }

// Symbol: ?PostNcDestroy@CControlFrameWnd@@MEAAXXZ
extern "C" void MS_ABI impl__PostNcDestroy_CControlFrameWnd__MEAAXXZ(void* pThis) { delete static_cast<CWnd*>(pThis); }

// Symbol: ?PreCreateWindow@CControlFrameWnd@@UEAAHAEAUtagCREATESTRUCTW@@@Z
extern "C" int MS_ABI impl__PreCreateWindow_CControlFrameWnd__UEAAHAEAUtagCREATESTRUCTW___Z(
    void* pThis, CREATESTRUCTW& cs) { return Frame(pThis)->ControlFrame::PreCreateWindow(cs); }

CWnd* OpenMfcCreateControlFrame(COleControl* control) {
    wchar_t title[256] = {};
    impl__GetUserType_COleControl__IEAAXPEA_W_Z(control, title);
    auto* frame = new ControlFrame(control);
    return frame->Create(title) ? frame : nullptr;   // it deletes itself after a failure
}
