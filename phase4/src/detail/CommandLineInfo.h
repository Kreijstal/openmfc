#pragma once

#include "openmfc/afxwin.h"

class CCommandLineInfo : public CObject {
public:
    virtual void ParseParam(LPCWSTR token, BOOL flag, BOOL last);
    virtual void ParseParam(LPCSTR token, BOOL flag, BOOL last);

    BOOL m_bShowSplash = TRUE;
    BOOL m_bRunEmbedded = FALSE;
    BOOL m_bRunAutomated = FALSE;
    BOOL m_bRegisterPerUser = FALSE;
    enum Command {
        FileNew, FileOpen, FilePrint, FilePrintTo, FileDDE, FileDDENoShow,
        AppRegister, AppUnregister, RestartByRestartManager, FileNothing = -1
    };
    Command m_nShellCommand = FileNew;
    CString m_strFileName;
    CString m_strPrinterName;
    CString m_strDriverName;
    CString m_strPortName;
    CString m_strRestartIdentifier;

    void ParseFlag(LPCWSTR flag);
    void ParseArgument(LPCWSTR token);
    void ParseLast(BOOL last);
};
static_assert(sizeof(CCommandLineInfo) == 0x48 && offsetof(CCommandLineInfo, m_nShellCommand) == 0x18);
static_assert(offsetof(CCommandLineInfo, m_strRestartIdentifier) == 0x40);

// FileDDENoShow temporarily stores the previous show command in m_pCmdInfo.
inline CCommandLineInfo* ActiveCommand(const CWinApp* app) {
    return app && reinterpret_cast<UINT_PTR>(app->m_pCmdInfo) > 0xffff ? app->m_pCmdInfo : nullptr;
}
