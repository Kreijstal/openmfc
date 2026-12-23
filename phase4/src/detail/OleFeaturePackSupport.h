#pragma once

#include "detail/COleCntrFrameWndSupport.h"
#include "openmfc/afxmfc.h"

class COleCntrFrameWndEx : public COleCntrFrameWnd {
public:
    explicit COleCntrFrameWndEx(COleIPFrameWnd* frame);
    ~COleCntrFrameWndEx() override;
    CRuntimeClass* GetRuntimeClass() const override;
    void RecalcLayout(BOOL notify) override;
    static CRuntimeClass* AFXAPI GetThisClass();

    CDockingManager m_dockManager;
    BYTE m_managerPadding[0x368 - sizeof(CDockingManager)]{};

public:
    // Virtual functions in the order of the public headers.
    virtual BOOL OnShowPanes(BOOL);
    virtual void AdjustDockingLayout(HDWP);
    virtual BOOL OnMoveMiniFrame(CWnd *);
    const AFX_MSGMAP *GetMessageMap() const override;
    BOOL PreCreateWindow(CREATESTRUCTW&) override;
};
static_assert(sizeof(COleCntrFrameWndEx) == 0x548);
static_assert(offsetof(COleCntrFrameWndEx, m_dockManager) == 0x1e0);

namespace openmfc::detail::olecore {

// Both extended in-place frame types use the same storage for their docking manager.
class FeaturePackInPlaceFrame : public COleIPFrameWnd {
public:
    explicit FeaturePackInPlaceFrame(CRuntimeClass* type);
    ~FeaturePackInPlaceFrame() override;
    CRuntimeClass* GetRuntimeClass() const override { return type_; }
    void OnSetPreviewMode(BOOL preview, CPrintPreviewState* state) override;
    BOOL LoadFrame(UINT resource, DWORD style, CWnd* parent, CCreateContext* context) override;
    void RecalcLayout(BOOL notify = TRUE) override;
    BOOL PreTranslateMessage(MSG* message) override;
    int OnCmdMsg(UINT id, int code, void* extra, AFX_CMDHANDLERINFO* info) override;
    BOOL OnCommand(WPARAM wParam, LPARAM lParam) override;
    void WinHelpW(ULONG_PTR data, UINT command) override;
    void HtmlHelpW(ULONG_PTR data, UINT command) override;

    // Message handlers shared by the exports of both classes.
    void HandleActivate(UINT state, CWnd* other, BOOL minimized);
    void HandleClose();
    void HandleDestroy();
    void HandleContextHelp();
    LRESULT HandleIdleUpdate();
    LRESULT HandleMenuChar(UINT character, UINT flags, CMenu* menu);
    LRESULT HandleCreateToolBar(LPCWSTR name);
    LRESULT OnSetMenuMessage(WPARAM menu, LPARAM windowMenu);
    LRESULT OnIdleUpdateMessage(WPARAM, LPARAM);
    LRESULT OnCreateToolBarMessage(WPARAM, LPARAM name);
    LRESULT OnDeleteToolBarMessage(WPARAM, LPARAM toolBar);
    LRESULT OnToolBarMenuMessage(WPARAM, LPARAM);
    COleCntrFrameWndEx* ContainerFrame();
    void* FrameImpl();
    CBasePane* FindPane(UINT id);
    BOOL TogglePane(UINT id);
    void UpdatePaneMenu(CCmdUI* command);

    BYTE m_frameStorage[0x428 - sizeof(COleIPFrameWnd)]{};
    CDockingManager m_dockManager;
    BYTE m_managerPadding[0x368 - sizeof(CDockingManager) - sizeof(CRuntimeClass*)]{};
    CRuntimeClass* type_;

    DECLARE_MESSAGE_MAP()
public:
    // The exported maps of both classes; client frames chain to it.
    static const AFX_MSGMAP* MessageMap() { return GetThisMessageMap(); }
private:
    bool IsDocFrame() const;
    BOOL& ContextHelpFlag();
    HWND& LastTopLevelFrame();
    void RestoreTopLevelFrame();
    static void CloseActivePopup();
};
static_assert(sizeof(FeaturePackInPlaceFrame) == 0x790);
static_assert(offsetof(FeaturePackInPlaceFrame, m_dockManager) == 0x428);

extern "C" CRuntimeClass* AFXAPI impl__GetThisClass_COleIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" CRuntimeClass* AFXAPI impl__GetThisClass_COleDocIPFrameWndEx__SAPEAUCRuntimeClass__XZ();
extern "C" int AFXAPI impl__ShowPanes_CDockingManager__UEAAHH_Z(CDockingManager*, int);
extern "C" int AFXAPI impl__InsertPane_CDockingManager__QEAAHPEAVCBasePane__0H_Z(
    CDockingManager*, CBasePane*, CBasePane*, int);
}
