#pragma once
// CDocManager of afxwin.h: the document types of the program. Programs derive from it.
#include "openmfc/afxwin.h"
#include <algorithm>
#include <vector>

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

// Document types that a program defines as global objects. They exist before the
// application starts, and it takes them over without deleting them.
struct StaticDocTemplates {
    bool collecting = true;
    std::vector<CDocTemplate*> types;
    void Remove(CDocTemplate* type) { types.erase(std::remove(types.begin(), types.end(), type), types.end()); }
};
inline StaticDocTemplates g_staticDocTemplates;

inline CDocManager* DocManager(const CWinApp* app) { return app ? static_cast<CDocManager*>(app->m_pDocManager) : nullptr; }
