// CMDITabInfo — OpenMFC implementation.

#include "detail/CMDITabInfoSupport.h"
#include <new>

// Symbol: ??0CMDITabInfo@@QEAA@XZ
extern "C" void* MS_ABI impl___0CMDITabInfo__QEAA_XZ(void* pThis) {
    auto* info = ::new (pThis) CMDITabInfo();
    info->m_nTabBorderSize = CMFCVisualManager::GetInstance()->GetMDITabsBordersSize();
    return info;
}

void CMDITabInfo::Serialize(CArchive& archive) {
    // The members of later versions are not part of the stored state.
    if (archive.IsLoading()) {
        int location, style;
        archive >> location;
        m_tabLocation = static_cast<CMFCBaseTabCtrl::Location>(location);
        archive >> style;
        m_style = static_cast<CMFCTabCtrl::Style>(style);
        archive >> m_bTabCloseButton >> m_bTabIcons >> m_bAutoColor >> m_bDocumentMenu >> m_bEnableTabSwap >> m_nTabBorderSize;
    } else {
        archive << static_cast<int>(m_tabLocation) << static_cast<int>(m_style) << m_bTabCloseButton << m_bTabIcons
                << m_bAutoColor << m_bDocumentMenu << m_bEnableTabSwap << m_nTabBorderSize;
    }
}

// Symbol: ?Serialize@CMDITabInfo@@QEAAXAEAVCArchive@@@Z
extern "C" void MS_ABI impl__Serialize_CMDITabInfo__QEAAXAEAVCArchive___Z(void* pThis, void* archive) {
    static_cast<CMDITabInfo*>(pThis)->Serialize(*static_cast<CArchive*>(archive));
}
