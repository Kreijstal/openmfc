#define OPENMFC_APPCORE_IMPL
#include "openmfc/afxwin.h"

// Symbol: ??0CPrintInfo@@QEAA@XZ
CPrintInfo::CPrintInfo()
    : m_pPD(new CPrintDialog(FALSE, PD_USEDEVMODECOPIES | PD_NOSELECTION)) {
    SetMinPage(1);
    SetMaxPage(0xffff);
}

// Symbol: ??1CPrintInfo@@QEAA@XZ
CPrintInfo::~CPrintInfo() {
    if (!m_pPD) return;
    if (m_pPD->m_pd.hDC) {
        ::DeleteDC(m_pPD->m_pd.hDC);
        m_pPD->m_pd.hDC = nullptr;
    }
    delete m_pPD;
}
