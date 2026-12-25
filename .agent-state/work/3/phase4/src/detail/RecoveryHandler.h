#pragma once

#include "openmfc/afxwin.h"

namespace openmfc::detail::recovery {
CDataRecoveryHandler* Create(DWORD flags, int interval);
CDataRecoveryHandler* Current(CWinApp* app);
void SetRestartIdentifier(CDataRecoveryHandler*, const CString&);
void SetSaveOnIdle(CDataRecoveryHandler*, BOOL);
void SetShutdownByRestartManager(CDataRecoveryHandler*, BOOL);
BOOL SaveDocuments(CDataRecoveryHandler*);
BOOL Restart(CDataRecoveryHandler*);
}
