#include "ipm.h"
struct Hk : COleFrameHook { using COleFrameHook::COleFrameHook; };
int main(int, char**) {
    Init(); { Setup s(1); CFrameWnd* main = mainFrame; logFrames = false; trace.clear();
        COleFrameHook* h = new COleFrameHook(main, s.item); Flush("ctor"); printf("refs %ld notify %d item frame %d can agg %d class %s\n", h->m_dwRef, main->m_pNotifyHook != 0, s.item->m_pInPlaceFrame != 0, h->m_pOuterUnknown != 0, h->GetRuntimeClass()->m_lpszClassName);
        CComPtr<IOleInPlaceFrame> f; printf("%08lx ", h->ExternalQueryInterface(&IID_IOleInPlaceFrame, (void**)&f)); printf("refs %ld\n", h->m_dwRef); HWND w; CALL(f->GetWindow(&w)); printf("%d\n", w == main->m_hWnd);
        puts("no active object"); VCALL(h->OnActivate(TRUE)); ICALL(h->OnDocActivate(FALSE)); MSG m{main->m_hWnd, WM_KEYDOWN, 'Q'}; ICALL(h->OnPreTranslateMessage(&m)); VCALL(h->OnRecalcLayout()); ICALL(h->OnUpdateFrameTitle()); VCALL(h->OnEnableModeless(0)); ICALL(h->OnContextHelp(TRUE)); VCALL(h->OnPaletteChanged(main)); ICALL(h->OnQueryNewPalette());
        ICALL(f->SetActiveObject(&s.srv, L"x")); printf("srv refs %ld\n", s.srv.refs);
        VCALL(h->OnActivate(TRUE)); s.item->m_pInPlaceFrame = h; VCALL(h->OnActivate(TRUE)); ICALL(h->OnDocActivate(FALSE)); ICALL(h->OnPreTranslateMessage(&m)); VCALL(h->OnRecalcLayout()); ICALL(h->OnUpdateFrameTitle()); VCALL(h->OnEnableModeless(0)); ICALL(h->OnContextHelp(TRUE));
        s.item->m_pInPlaceFrame = 0; main->m_pNotifyHook = h; docFrame->m_pNotifyHook = h; f.Release(); printf("refs %ld\n", h->m_dwRef); h->InternalRelease(); printf("after delete notify %d doc %d srv %ld\n", main->m_pNotifyHook != 0, docFrame->m_pNotifyHook != 0, s.srv.refs); docFrame->m_pNotifyHook = 0; main->m_pNotifyHook = 0;
        // null frame/item
        printf("hWnd-less frame\n"); CFrameWnd* raw = new CFrameWnd; COleFrameHook* e = new COleFrameHook(raw, s.item); IOleInPlaceFrame* ef = 0; e->ExternalQueryInterface(&IID_IOleInPlaceFrame, (void**)&ef); w = (HWND)5; HRESULT hr = ef->GetWindow(&w); printf("%08lx %p\n", hr, w); raw->m_pNotifyHook = e; delete raw; hr = ef->GetWindow(&w); printf("%08lx %p\n", hr, w); ef->Release(); e->InternalRelease(); puts("released after frame");
    }
    for (int k : {0, 1, 2, 3}) { printf("==== close %d\n", k); Setup s(k); s.item->DoVerb(OLEIVERB_SHOW, s.view); trace.clear(); CFrameWnd* main = mainFrame; CComPtr<IOleInPlaceFrame> f(s.srv.frame); 
        if (k & 1) { docFrame->DestroyWindow(); Flush("doc destroyed"); printf("state%d frames %d %d refs %ld\n", s.item->GetItemState(), main->m_pNotifyHook != 0, s.item->m_pInPlaceFrame != 0, s.srv.refs); }
        main->DestroyWindow(); Flush("destroyed"); printf("state%d item frame %d refs %ld\n", s.item->GetItemState(), s.item->m_pInPlaceFrame != 0, s.srv.refs); HWND w = 0; printf("%08lx\n", f->GetWindow(&w)); logFrames = false; f.Release(); trace.clear(); s.item->Close(); Flush("closed"); }
    Done();
}
