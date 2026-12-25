// CDocManager — the document types of a program: new documents, files and DDE commands.
#define OPENMFC_APPCORE_IMPL
#include "detail/CWinAppSupport.h"
#include "detail/CommandLineInfo.h"
#include "detail/DocManager.h"

extern "C" BOOL impl__AfxFullPath__YAHPEA_WPEB_W_Z(wchar_t* output, const wchar_t* input);
extern "C" int MS_ABI impl__AfxResolveShortcut__YAHPEAVCWnd__PEB_WPEA_WH_Z(CWnd* window, const wchar_t* link, wchar_t* path, int count);
extern "C" int MS_ABI impl__AfxMessageBox__YAHIII_Z(UINT text, UINT type, UINT help);

namespace {
enum : UINT {   // afxres.h
    PrintDirectCommand = 0xE108,        // ID_FILE_PRINT_DIRECT
    OpenFileTitle = 0xF000,             // AFX_IDS_OPENFILE
    AllFilesFilter = 0xF002,            // AFX_IDS_ALLFILTER
    OpenFailedText = 0xF101,            // AFX_IDP_FAILED_TO_OPEN_DOC
    CreateFailedText = 0xF104,          // AFX_IDP_FAILED_TO_CREATE_DOC
    NewTypeDialog = 30721,              // AFX_IDD_NEWTYPEDLG
};
constexpr int TypeList = 100;           // AFX_IDC_LISTBOX
constexpr int kFileNewName = 2, kFilterName = 3, kFilterExtension = 4;   // CDocTemplate::DocStringIndex
enum { NoAttempt, AlreadyOpen = 5 };    // CDocTemplate::Confidence

// "New": the choice among several document types.
class NewDocumentDialog : public CDialog {
public:
    explicit NewDocumentDialog(const CPtrList& types) : CDialog(static_cast<UINT>(NewTypeDialog)), types_(types) {}
    CDocTemplate* chosen = nullptr;

protected:
    BOOL OnInitDialog() override {
        CDialog::OnInitDialog();
        CListBox& list = List();
        for (auto position = types_.GetHeadPosition(); position.pNode;) {
            auto* type = static_cast<CDocTemplate*>(types_.GetNext(position));
            CString name;
            if (!type->GetDocString(name, kFileNewName) || name.IsEmpty()) continue;
            const int index = list.AddString(name.GetString());
            if (index < 0) break;
            list.SetItemData(index, reinterpret_cast<uintptr_t>(type));
        }
        if (!list.GetCount()) EndDialog(-1);   // no type has a name for the list
        else list.SetCurSel(0);
        return TRUE;
    }
    BOOL OnCommand(WPARAM command, LPARAM control) override {
        if (LOWORD(command) == TypeList && HIWORD(command) == LBN_DBLCLK) {
            OnOK();
            return TRUE;
        }
        return CDialog::OnCommand(command, control);
    }
    void OnOK() override {
        const int index = List().GetCurSel();
        if (index >= 0) chosen = reinterpret_cast<CDocTemplate*>(List().GetItemData(index));
        CDialog::OnOK();
    }

private:
    CListBox& List() { return *static_cast<CListBox*>(GetDlgItem(TypeList)); }
    const CPtrList& types_;
};

// Brings the window of an open document to the front.
void Activate(CDocument& document) {
    void* position = document.GetFirstViewPosition();
    CView* view = position ? document.GetNextView(position) : nullptr;
    CFrameWnd* frame = view ? view->GetParentFrame() : nullptr;
    if (!frame) return;
    frame->ActivateFrame();
    CWnd* main = AfxGetMainWnd();
    if (main && main != frame && main->IsKindOf(RUNTIME_CLASS(CFrameWnd))) static_cast<CFrameWnd*>(main)->ActivateFrame();
}

// The commands that the Explorer sends, like [printto("file","printer","driver","port")].
struct ShellCommand {
    enum Kind { None, Open, Print, PrintTo } kind = None;
    CString arguments[4];

    explicit ShellCommand(LPCWSTR text) {
        constexpr struct { LPCWSTR prefix; Kind kind; int count; } commands[] = {
            {L"[open(\"", Open, 1}, {L"[print(\"", Print, 1}, {L"[printto(\"", PrintTo, 4}};
        for (const auto& command : commands) {
            const auto length = std::wcslen(command.prefix);
            if (std::wcsncmp(text, command.prefix, length)) continue;
            text += length;
            for (int i = 0; i < command.count; ++i) {
                constexpr LPCWSTR separator = L"\",\"";
                const bool last = i + 1 == command.count;
                const wchar_t* end = std::wcsstr(text, last ? L"\"" : separator);
                if (!end) return;
                arguments[i] = CString(text, static_cast<int>(end - text));
                text = end + (last ? 1 : std::wcslen(separator));
            }
            kind = command.kind;
            return;
        }
    }
};

// A program that was started for DDE shows its window with the first document.
void ShowForUser(CWinApp& app) {
    if (!app.m_pMainWnd) return;
    int show = SW_SHOW;
    if (!ActiveCommand(&app) && app.m_pCmdInfo) show = static_cast<int>(reinterpret_cast<INT_PTR>(std::exchange(app.m_pCmdInfo, nullptr)));
    if (show == -1 || show == SW_SHOWNORMAL || show == SW_SHOW) show = ::IsIconic(app.m_pMainWnd->GetSafeHwnd()) ? SW_RESTORE : SW_SHOW;
    app.m_pMainWnd->ShowWindow(show);
    if (show != SW_MINIMIZE) ::SetForegroundWindow(app.m_pMainWnd->GetSafeHwnd());
}
}

CDocManager::~CDocManager() {
    while (!m_templateList.IsEmpty()) {
        auto* type = static_cast<CDocTemplate*>(m_templateList.RemoveHead());
        if (type->m_bAutoDelete) delete type;
    }
}
CRuntimeClass* CDocManager::GetRuntimeClass() const { return &g_classCDocManager; }

void CDocManager::AddDocTemplate(CDocTemplate* type) {
    if (!type) {
        // The application is initialized: from now on, types are created for it.
        g_staticDocTemplates.collecting = false;
        for (auto* early : std::exchange(g_staticDocTemplates.types, {})) CDocManager::AddDocTemplate(early);
        return;
    }
    g_staticDocTemplates.Remove(type);
    type->LoadTemplate();
    m_templateList.AddTail(type);
}
void* CDocManager::GetFirstDocTemplatePosition() const { return m_templateList.GetHeadPosition().pNode; }
CDocTemplate* CDocManager::GetNextDocTemplate(void*& position) const {
    CPtrList::POSITION current;
    current.pNode = static_cast<decltype(current.pNode)>(position);
    auto* type = static_cast<CDocTemplate*>(m_templateList.GetNext(current));
    position = current.pNode;
    return type;
}

BOOL CDocManager::SaveAllModified() {
    BOOL saved = TRUE;
    ForEachTemplate([&saved](CDocTemplate& type) { saved = saved && type.SaveAllModified(); });
    return saved;
}
void CDocManager::CloseAllDocuments(BOOL endSession) {
    ForEachTemplate([endSession](CDocTemplate& type) { type.CloseAllDocuments(endSession); });
}
int CDocManager::GetOpenDocumentCount() {
    int count = 0;
    ForEachTemplate([&count](CDocTemplate& type) { count += CountTemplateDocuments(&type); });
    return count;
}

void CDocManager::OnFileNew() {
    if (m_templateList.IsEmpty()) {
        impl__AfxMessageBox__YAHIII_Z(CreateFailedText, MB_OK, UINT(-1));
        return;
    }
    auto* type = static_cast<CDocTemplate*>(m_templateList.GetHead());
    if (m_templateList.GetCount() > 1) {
        NewDocumentDialog dialog(m_templateList);
        if (dialog.DoModal() != IDOK || !dialog.chosen) return;
        type = dialog.chosen;
    }
    type->OpenDocumentFile(nullptr);
}

void CDocManager::OnFileOpen() {
    CString path;
    if (DoPromptFileName(path, OpenFileTitle, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, TRUE, nullptr))
        AfxGetApp()->OpenDocumentFile(path.GetString());
}

// The type that fits best, or the type of the document if the file is already open.
CDocTemplate* CDocManager::FindTemplate(LPCWSTR path, CDocument*& open) {
    CDocTemplate* best = nullptr;
    int confidence = NoAttempt;
    open = nullptr;
    for (void* position = CDocManager::GetFirstDocTemplatePosition(); position;) {
        auto* type = CDocManager::GetNextDocTemplate(position);
        CDocument* document = nullptr;
        const int match = type->MatchDocType(path, document);
        if (match > confidence) {
            confidence = match;
            best = type;
        }
        if (match == AlreadyOpen) {
            open = document;
            break;
        }
    }
    return best;
}
CDocTemplate* CDocManager::GetBestTemplate(LPCWSTR path) {
    if (!path) AfxThrowInvalidArgException();
    CDocument* open = nullptr;
    return FindTemplate(path, open);
}

CDocument* CDocManager::OpenDocumentFile(LPCWSTR path) { return OpenDocumentFile(path, TRUE); }

CDocument* CDocManager::OpenDocumentFile(LPCWSTR path, BOOL addToMRU) {
    if (!path) AfxThrowInvalidArgException();
    CString name(path);
    if (!name.IsEmpty() && name[0] == L'"') name = name.Mid(1);
    if (!name.IsEmpty() && name[name.GetLength() - 1] == L'"') name = name.Left(name.GetLength() - 1);
    // One file has one spelling, so that the types find documents that are open already.
    wchar_t full[MAX_PATH], target[MAX_PATH];
    if (name.IsEmpty() || name.GetLength() >= MAX_PATH || !impl__AfxFullPath__YAHPEA_WPEB_W_Z(full, name.GetString())) return nullptr;
    if (impl__AfxResolveShortcut__YAHPEAVCWnd__PEB_WPEA_WH_Z(AfxGetMainWnd(), full, target, MAX_PATH)) ::lstrcpynW(full, target, MAX_PATH);

    CDocument* open = nullptr;
    auto* type = FindTemplate(full, open);
    if (open) {
        Activate(*open);
        return open;
    }
    if (!type) {
        impl__AfxMessageBox__YAHIII_Z(OpenFailedText, MB_OK, UINT(-1));
        return nullptr;
    }
    return type->OpenDocumentFile(full, addToMRU, TRUE);
}

BOOL CDocManager::DoPromptFileName(CString& path, UINT titleId, DWORD flags, BOOL open, CDocTemplate* single) {
    // The types of documents that the list offers, and all files at the end.
    std::vector<CDocTemplate*> types;
    if (single) types.push_back(single);
    else ForEachTemplate([&types](CDocTemplate& type) { types.push_back(&type); });
    std::wstring filter;
    CString firstExtension;
    const auto add = [&filter](const wchar_t* name, const wchar_t* pattern) {
        filter.append(name).push_back(L'\0');
        filter.append(pattern).push_back(L'\0');
    };
    for (auto* type : types) {
        CString name, extension;
        if (!type->GetDocString(extension, kFilterExtension) || extension.IsEmpty() ||
            !type->GetDocString(name, kFilterName) || name.IsEmpty()) continue;
        std::wstring pattern;
        int start = 0;
        for (CString part = extension.Tokenize(L";", start); !part.IsEmpty(); part = extension.Tokenize(L";", start)) {
            if (part[0] != L'.') continue;
            if (firstExtension.IsEmpty()) firstExtension = part.Mid(1);
            if (!pattern.empty()) pattern += L';';
            pattern += L'*';
            pattern += part;
        }
        if (!pattern.empty()) add(name, pattern.c_str());
    }
    CString allFiles, title;
    allFiles.LoadString(AllFilesFilter);
    add(allFiles, L"*.*");
    title.LoadString(titleId);

    CFileDialog dialog(open, nullptr, nullptr, flags, nullptr, nullptr);
    std::wstring name(static_cast<const wchar_t*>(path));
    name.resize((std::max)(name.size() + 1, static_cast<size_t>(MAX_PATH)));
    auto& options = dialog.GetOFN();
    options.lpstrFilter = filter.c_str();
    options.nFilterIndex = 1;
    options.lpstrTitle = title;
    options.lpstrFile = name.data();
    options.nMaxFile = static_cast<DWORD>(name.size());
    if (!firstExtension.IsEmpty()) options.lpstrDefExt = firstExtension;
    if (dialog.DoModal() != IDOK) return FALSE;
    path = name.c_str();
    return TRUE;
}

BOOL CDocManager::OnDDECommand(LPWSTR text) {
    auto* app = AfxGetApp();
    if (!text || !app) return FALSE;
    const ShellCommand command(text);
    const wchar_t* file = command.arguments[0].GetString();
    if (command.kind == ShellCommand::None) return FALSE;
    if (command.kind == ShellCommand::Open) {
        ShowForUser(*app);
        app->OpenDocumentFile(file);
        return TRUE;
    }

    const int openBefore = CDocManager::GetOpenDocumentCount();
    auto* document = app->OpenDocumentFile(file, FALSE);
    if (!document || !app->m_pMainWnd) return TRUE;
    CCommandLineInfo info;
    info.m_strFileName = file;
    info.m_nShellCommand = CCommandLineInfo::FilePrint;
    if (command.kind == ShellCommand::PrintTo) {
        info.m_nShellCommand = CCommandLineInfo::FilePrintTo;
        info.m_strPrinterName = command.arguments[1];
        info.m_strDriverName = command.arguments[2];
        info.m_strPortName = command.arguments[3];
    }
    auto* previous = std::exchange(app->m_pCmdInfo, &info);
    ::SendMessageW(app->m_pMainWnd->GetSafeHwnd(), WM_COMMAND, PrintDirectCommand, 0);
    app->m_pCmdInfo = previous;
    // The document was opened for printing only.
    if (CDocManager::GetOpenDocumentCount() > openBefore) document->OnCloseDocument();
    return TRUE;
}

void CDocManager::RegisterShellFileTypes(BOOL) { g_docManagerStates[this].shellFileTypesRegistered = true; }
void CDocManager::UnregisterShellFileTypes() { g_docManagerStates.erase(this); }

namespace {
CDocManager& Manager(CDocManager* manager) {
    if (!manager) AfxThrowInvalidArgException();
    return *manager;
}
const CDocManager& Manager(const CDocManager* manager) { return Manager(const_cast<CDocManager*>(manager)); }
}

// Symbol: ??0CDocManager@@QEAA@XZ
extern "C" void* MS_ABI impl___0CDocManager__QEAA_XZ(void* pThis) { return pThis ? ::new (pThis) CDocManager : nullptr; }
// Symbol: ??1CDocManager@@UEAA@XZ
extern "C" void MS_ABI impl___1CDocManager__UEAA_XZ(CDocManager* pThis) {
    if (pThis) pThis->CDocManager::~CDocManager();
}
// Symbol: ?AddDocTemplate@CDocManager@@UEAAXPEAVCDocTemplate@@@Z
extern "C" void MS_ABI impl__AddDocTemplate_CDocManager__UEAAXPEAVCDocTemplate___Z(CDocManager* pThis, CDocTemplate* pTemplate) {
    Manager(pThis).CDocManager::AddDocTemplate(pTemplate);
}
// Symbol: ?GetBestTemplate@CDocManager@@UEAAPEAVCDocTemplate@@PEB_W@Z
extern "C" CDocTemplate* MS_ABI impl__GetBestTemplate_CDocManager__UEAAPEAVCDocTemplate__PEB_W_Z(CDocManager* pThis, const wchar_t* pathName) {
    return Manager(pThis).CDocManager::GetBestTemplate(pathName);
}
// Symbol: ?GetFirstDocTemplatePosition@CDocManager@@UEBAPEAU__POSITION@@XZ
extern "C" void* MS_ABI impl__GetFirstDocTemplatePosition_CDocManager__UEBAPEAU__POSITION__XZ(const CDocManager* pThis) {
    return Manager(pThis).CDocManager::GetFirstDocTemplatePosition();
}
// Symbol: ?GetNextDocTemplate@CDocManager@@UEBAPEAVCDocTemplate@@AEAPEAU__POSITION@@@Z
extern "C" CDocTemplate* MS_ABI impl__GetNextDocTemplate_CDocManager__UEBAPEAVCDocTemplate__AEAPEAU__POSITION___Z(const CDocManager* pThis, void** pos) {
    if (!pos || !*pos) AfxThrowInvalidArgException();
    return Manager(pThis).CDocManager::GetNextDocTemplate(*pos);
}
// Symbol: ?GetOpenDocumentCount@CDocManager@@UEAAHXZ
extern "C" int MS_ABI impl__GetOpenDocumentCount_CDocManager__UEAAHXZ(CDocManager* pThis) { return Manager(pThis).CDocManager::GetOpenDocumentCount(); }
// Symbol: ?GetDocumentCount@CDocManager@@IEAAHXZ
extern "C" int MS_ABI impl__GetDocumentCount_CDocManager__IEAAHXZ(CDocManager* pThis) { return Manager(pThis).CDocManager::GetOpenDocumentCount(); }
// Symbol: ?GetRuntimeClass@CDocManager@@UEBAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetRuntimeClass_CDocManager__UEBAPEAUCRuntimeClass__XZ(const CDocManager*) { return &g_classCDocManager; }
// Symbol: ?GetThisClass@CDocManager@@SAPEAUCRuntimeClass@@XZ
extern "C" CRuntimeClass* MS_ABI impl__GetThisClass_CDocManager__SAPEAUCRuntimeClass__XZ() { return &g_classCDocManager; }
// Symbol: ?OpenDocumentFile@CDocManager@@UEAAPEAVCDocument@@PEB_W@Z
extern "C" CDocument* MS_ABI impl__OpenDocumentFile_CDocManager__UEAAPEAVCDocument__PEB_W_Z(CDocManager* pThis, const wchar_t* pathName) {
    return Manager(pThis).CDocManager::OpenDocumentFile(pathName);
}
// Symbol: ?OpenDocumentFile@CDocManager@@UEAAPEAVCDocument@@PEB_WH@Z
extern "C" CDocument* MS_ABI impl__OpenDocumentFile_CDocManager__UEAAPEAVCDocument__PEB_WH_Z(CDocManager* pThis, const wchar_t* pathName, int bAddToMRU) {
    return Manager(pThis).CDocManager::OpenDocumentFile(pathName, bAddToMRU);
}
// Symbol: ?OnFileNew@CDocManager@@UEAAXXZ
extern "C" void MS_ABI impl__OnFileNew_CDocManager__UEAAXXZ(CDocManager* pThis) { Manager(pThis).CDocManager::OnFileNew(); }
// Symbol: ?OnFileOpen@CDocManager@@UEAAXXZ
extern "C" void MS_ABI impl__OnFileOpen_CDocManager__UEAAXXZ(CDocManager* pThis) { Manager(pThis).CDocManager::OnFileOpen(); }
// Symbol: ?SaveAllModified@CDocManager@@UEAAHXZ
extern "C" int MS_ABI impl__SaveAllModified_CDocManager__UEAAHXZ(CDocManager* pThis) { return Manager(pThis).CDocManager::SaveAllModified(); }
// Symbol: ?CloseAllDocuments@CDocManager@@UEAAXH@Z
extern "C" void MS_ABI impl__CloseAllDocuments_CDocManager__UEAAXH_Z(CDocManager* pThis, int bEndSession) {
    Manager(pThis).CDocManager::CloseAllDocuments(bEndSession);
}
// Symbol: ?DoPromptFileName@CDocManager@@UEAAHAEAV?$CStringT@_WV?$StrTraitMFC_DLL@_WV?$ChTraitsCRT@_W@ATL@@@@@ATL@@IKHPEAVCDocTemplate@@@Z
extern "C" int MS_ABI impl__DoPromptFileName_CDocManager__UEAAHAEAV__CStringT__WV__StrTraitMFC_DLL__WV__ChTraitsCRT__W_ATL_____ATL__IKHPEAVCDocTemplate___Z(
    CDocManager* pThis, CString* fileName, unsigned int idTitle, unsigned long flags, int bOpenFileDialog, CDocTemplate* pTemplate) {
    if (!fileName) AfxThrowInvalidArgException();
    return Manager(pThis).CDocManager::DoPromptFileName(*fileName, idTitle, flags, bOpenFileDialog, pTemplate);
}
// Symbol: ?OnDDECommand@CDocManager@@UEAAHPEA_W@Z
extern "C" int MS_ABI impl__OnDDECommand_CDocManager__UEAAHPEA_W_Z(CDocManager* pThis, wchar_t* command) {
    return Manager(pThis).CDocManager::OnDDECommand(command);
}
// Symbol: ?RegisterShellFileTypes@CDocManager@@UEAAXH@Z
extern "C" void MS_ABI impl__RegisterShellFileTypes_CDocManager__UEAAXH_Z(CDocManager* pThis, int bCompat) {
    Manager(pThis).CDocManager::RegisterShellFileTypes(bCompat);
}
// Symbol: ?UnregisterShellFileTypes@CDocManager@@QEAAXXZ
extern "C" void MS_ABI impl__UnregisterShellFileTypes_CDocManager__QEAAXXZ(CDocManager* pThis) { Manager(pThis).UnregisterShellFileTypes(); }
