// CXMLParserCollection — OpenMFC implementation.
// Sources: manual_small_stub_implementations.cpp

#include "detail/ManualSmallStubImplementationsSupport.h"

struct IXMLDOMNodeList;
extern void* OpenMfcConstructXmlParserCollection(void*, IXMLDOMNodeList*);

// Retail mfc140u RVA 0x10a140: CArray of node parsers; retain the list while enumerating.
// Symbol: ??0CXMLParserCollection@@IEAA@PEAUIXMLDOMNodeList@@@Z
extern "C" void* MS_ABI impl___0CXMLParserCollection__IEAA_PEAUIXMLDOMNodeList___Z(void* pThis, IXMLDOMNodeList* list) {
    return OpenMfcConstructXmlParserCollection(pThis, list);
}
