// CXMLParserCollection uses the same node wrappers as the ribbon reader.
#include "detail/ManualSmallStubImplementationsSupport.h"
#include <msxml6.h>

void* OpenMfcInitXmlParserCollection(void*, IXMLDOMNodeList*);

// Symbol: ??0CXMLParserCollection@@IEAA@PEAUIXMLDOMNodeList@@@Z
extern "C" void* MS_ABI impl___0CXMLParserCollection__IEAA_PEAUIXMLDOMNodeList___Z(
    void* memory, IXMLDOMNodeList* nodes) {
    return memory ? OpenMfcInitXmlParserCollection(memory, nodes) : nullptr;
}
