#pragma once
// CDocManager of afxwin.h: the document types of the program. Programs derive from it.
#include "openmfc/afxwin.h"

class CDocManager : public CObject {
public:
    CDocManager() = default;
    ~CDocManager() override;
    CRuntimeClass* GetRuntimeClass() const override;

    virtual void AddDocTemplate(CDocTemplate* type);
    virtual void* GetFirstDocTemplatePosition() const;
    virtual CDocTemplate* GetNextDocTemplate(void*& position) const;
    virtual void RegisterShellFileTypes(BOOL compatibility);
    void UnregisterShellFileTypes();
    virtual CDocument* OpenDocumentFile(LPCWSTR path);
    virtual CDocument* OpenDocumentFile(LPCWSTR path, BOOL addToMRU);
    virtual BOOL SaveAllModified();
    virtual void CloseAllDocuments(BOOL endSession);
    virtual int GetOpenDocumentCount();
    virtual CDocTemplate* GetBestTemplate(LPCWSTR path);
    virtual BOOL DoPromptFileName(CString& path, UINT title, DWORD flags, BOOL open, CDocTemplate* type);
    virtual BOOL OnDDECommand(LPWSTR command);
    virtual void OnFileNew();
    virtual void OnFileOpen();

private:
    template<class Visitor>
    void ForEachTemplate(Visitor visit) const {
        for (void* position = CDocManager::GetFirstDocTemplatePosition(); position;) visit(*CDocManager::GetNextDocTemplate(position));
    }
    CDocTemplate* FindTemplate(LPCWSTR path, CDocument*& open);

    CPtrList m_templateList;
};

inline CDocManager* DocManager(const CWinApp* app) { return app ? static_cast<CDocManager*>(app->m_pDocManager) : nullptr; }
