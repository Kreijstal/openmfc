#include "dos.h"
DOS_IMPL
App app;
int main(){ Init(); Host h; h.Attach(); auto*it=h.doc->GetEmbeddedItem(); STGMEDIUM m={}; P("embed\n"); it->GetEmbedSourceData(&m); ReleaseStgMedium(&m); m={}; P("desc\n"); it->GetObjectDescriptorData(nullptr,nullptr,&m); ReleaseStgMedium(&m); m={}; P("other\n"); COleDataSource s; it->AddOtherClipboardData(&s); P("link\n"); it->GetLinkSourceData(&m); DONE; }
