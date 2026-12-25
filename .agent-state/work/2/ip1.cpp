#include "ip.h"
int main(int, char**) {
    Init();
    for (int k = 0; k < 4; ++k) {
        printf("======== kind %d\n", k); Setup s(k); s.State("start"); trace.clear();
        BOOL ok = s.item->DoVerb(OLEIVERB_SHOW, s.view); printf("verb %d\n", ok); Flush("activate"); s.State("active");
        s.item->DeactivateUI(); Flush("deactivateUI"); s.State("ui off");
        s.item->Deactivate(); Flush("deactivate"); s.State("off");
        s.item->DoVerb(OLEIVERB_SHOW, s.view); trace.clear(); s.item->Close(); Flush("close"); s.State("closed");
        logFrames = false; 
    }
    Done();
}
