// COleTemplateServer — OpenMFC implementation.
// Sources: olecore.cpp

#define OPENMFC_APPCORE_IMPL

#include "detail/OlecoreSupport.h"
#include "detail/OleDialogAbi.h"

extern "C" int MS_ABI impl__AfxOleGetUserCtrl__YAHXZ();
extern "C" void MS_ABI impl__AfxOleSetUserCtrl__YAXH_Z(int);

COleTemplateServer::COleTemplateServer()
    : m_pDocTemplate(nullptr) {
    openmfc::ole_dialog_abi::Install(this, g_retailVft_COleTemplateServer);
}
COleTemplateServer::~COleTemplateServer() {
}
void COleTemplateServer::ConnectTemplate(REFCLSID clsid, CDocTemplate* pDocTemplate, BOOL bMultiInstance) {
    m_clsid = clsid;
    m_pRuntimeClass = nullptr;
    m_bMultiInstance = bMultiInstance;
    m_pDocTemplate = pDocTemplate;
    COleObjectFactory::ConnectTemplate(this);
}
BOOL COleTemplateServer::Register() {
    return COleObjectFactory::Register();
}
BOOL COleTemplateServer::Unregister() {
    return COleObjectFactory::Unregister();
}
extern "C" int MS_ABI impl__AfxOleRegisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3H11_Z(const GUID*,const wchar_t*,const wchar_t*,const wchar_t*,int,const wchar_t**,const wchar_t**,int,const wchar_t*,const wchar_t*);
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT,UINT,UINT);
void COleTemplateServer::UpdateRegistry(OLE_APPTYPE nAppType,
                                         const wchar_t** rglpszRegister,
                                         const wchar_t** rglpszOverwrite,
                                         BOOL bRegister) {
    m_bOAT=static_cast<BYTE>(nAppType);
    if(!bRegister)return;
    CString className,shortType,longType,filterName,filterExt;
    if(!openmfc::ole_dialog_abi::Call<27,BOOL>(m_pDocTemplate,&className,5) || className.IsEmpty())return;
    if(!openmfc::ole_dialog_abi::Call<27,BOOL>(m_pDocTemplate,&longType,6))longType=className;
    if(!openmfc::ole_dialog_abi::Call<27,BOOL>(m_pDocTemplate,&shortType,2))shortType=longType;
    openmfc::ole_dialog_abi::Call<27,BOOL>(m_pDocTemplate,&filterName,3);
    openmfc::ole_dialog_abi::Call<27,BOOL>(m_pDocTemplate,&filterExt,4);
    int icon=0;
    auto* app=AfxGetApp();
    if(app && app->m_pDocManager) {
        void* pos=openmfc::ole_dialog_abi::Call<6,void*>(app->m_pDocManager);
        int index=1;
        while(pos) {
            auto* docTemplate=openmfc::ole_dialog_abi::Call<7,CDocTemplate*>(app->m_pDocManager,&pos);
            if(docTemplate==m_pDocTemplate){icon=index;break;}
            ++index;
        }
    }
    if(!impl__AfxOleRegisterServerClass__YAHAEBU_GUID__PEB_W11W4OLE_APPTYPE__PEAPEB_W3H11_Z(&m_clsid,className,shortType,longType,nAppType,rglpszRegister,rglpszOverwrite,icon,filterName,filterExt))
        impl__AfxMessageBox__YAHIII_Z(0xf18a,0,UINT(-1)); // retail 0x26bb90
}
CCmdTarget* COleTemplateServer::OnCreateObject() {
    // Retail RVA 0x26bef0: open an invisible, new document through slot 34.
    if(!m_pDocTemplate)return nullptr;
    BOOL user=impl__AfxOleGetUserCtrl__YAHXZ();
    auto* document=openmfc::ole_dialog_abi::Call<34,CDocument*>(m_pDocTemplate,static_cast<LPCWSTR>(nullptr),FALSE,FALSE);
    impl__AfxOleSetUserCtrl__YAXH_Z(user);
    if(document)openmfc::ole_dialog_abi::Call<27,void>(document,TRUE);
    return document;
}

BOOL COleTemplateServer::OnCmdMsg(UINT nID, int nCode, void* pExtra,
                                  AFX_CMDHANDLERINFO* pHandlerInfo) {
    if (m_pDocTemplate && m_pDocTemplate->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) {
        return TRUE;
    }
    return COleObjectFactory::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}

// === Moved from ManualThunks.cpp ===
// Retail mfc140u RVA 0x26bb00 writes through retail-specific object offsets and conditionally creates rich-preview metadata. Use the OpenMFC member implementation for its declared layout; rich-preview metadata is not modeled here.
// Symbol: ?ConnectTemplate@COleTemplateServer@@QEAAXAEBU_GUID@@PEAVCDocTemplate@@HH@Z
extern "C" void MS_ABI impl__ConnectTemplate_COleTemplateServer__QEAAXAEBU_GUID__PEAVCDocTemplate__HH_Z(
    COleTemplateServer* pThis, REFCLSID clsid, CDocTemplate* pDocTemplate,
    BOOL bMultiInstance, BOOL bRegisterRichPreviewHandler) {
    (void)bRegisterRichPreviewHandler;
    pThis->ConnectTemplate(clsid, pDocTemplate, bMultiInstance);
}


extern "C" void __cdecl openmfcDestroyCOleTemplateServer(void* p) { static_cast<COleTemplateServer*>(p)->COleTemplateServer::~COleTemplateServer(); }
