#include "dos.h"
DOS_IMPL
App app;
int main(){ Init(); Host h; h.Attach(); h.State(); h.ov->SetInPlaceSite(&h.ip); g_quiet=false; for(int i=0;i<2;i++){ CALL(h.ov->UIActivate(TRUE)); h.State(); CALL(h.ov->UIActivate(FALSE)); h.State(); CALL(h.ov->UIActivate(TRUE)); h.State(); CALL(h.ov->Show(FALSE)); h.State(); } CALL(h.ov->Show(TRUE)); h.State(); CALL(h.ov->Show(FALSE)); h.State(); CALL(h.ov->Open()); h.State(); CALL(h.ov->Show(TRUE)); h.State(); CALL(h.ov->UIActivate(TRUE)); h.State(); CALL(h.ov->Show(FALSE)); h.State(); CALL(h.ov->UIActivate(TRUE)); h.State(); CALL(h.ov->CloseView(0)); h.State(); DONE; }
