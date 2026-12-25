#include "ipm.h"
int main(int, char**) {
    Init();
    Kinds([](Setup& s) { VARS s.doc->logItems = true; logFrames = false;
        Doc* two = new Doc; two->tag = "two"; two->logItems = true; 
        CMultiDocTemplate* mt = new CMultiDocTemplate(2, RUNTIME_CLASS(Doc), RUNTIME_CLASS(CMDIChildWnd), RUNTIME_CLASS(View)); mt->AddDocument(two); app.AddDocTemplate(mt); mt->m_hMenuInPlace = MakeMenu({L"2File"}, 2000);
        FrameT<CMDIChildWnd>* c = new FrameT<CMDIChildWnd>; c->who = "doc2"; CCreateContext x; x.m_pCurrentDoc = two; x.m_pNewViewClass = RUNTIME_CLASS(View); x.m_pNewDocTemplate = 0; x.m_pLastView = 0; x.m_pCurrentFrame = 0; logFrames = true; c->Create(0, L"Two", WS_CHILD | WS_VISIBLE | WS_OVERLAPPEDWINDOW, CRect(50, 50, 200, 200), (CMDIFrameWnd*)main, &x); frame2 = c; Flush("child 2"); POSITION p = two->GetFirstViewPosition(); View* v2 = (View*)two->GetNextView(p); c->SetActiveView(v2);
        printf("main hook %d\n", main->m_pNotifyHook != 0); trace.clear();
        logFrames = false; 
        VCALL(hook->OnEnableModeless(FALSE)); VCALL(hook->OnEnableModeless(TRUE)); ICALL(hook->OnContextHelp(TRUE));
        Srv o("two"); Item* it = new Item(two); it->m_lpObject = &o; o.AddRef(); o.SetClientSite(&it->m_xOleClientSite); it->DoVerb(OLEIVERB_SHOW, v2); Flush("activate 2"); COleFrameHook* h2 = it->m_pInPlaceFrame; printf("main hook is %d, own frame hook %d\n", main->m_pNotifyHook == h2 ? 2 : main->m_pNotifyHook == hook ? 1 : 0, h2 != hook); 
        f->SetActiveObject(0, 0); trace.clear(); s.item->m_pInPlaceFrame = 0; VCALL(hook->OnEnableModeless(FALSE)); VCALL(hook->OnEnableModeless(TRUE)); ICALL(hook->OnContextHelp(TRUE)); ICALL(hook->NotifyAllInPlace(1, &COleFrameHook::DoContextSensitiveHelp)); s.item->m_pInPlaceFrame = hook; f->SetActiveObject(&v, L"n"); trace.clear();
        { COleFrameHook* q = it->m_pInPlaceFrame; it->m_pInPlaceFrame = 0; puts("hook1 active, other item without hook"); ICALL(hook->OnContextHelp(TRUE)); it->m_pInPlaceFrame = q; auto st = it->m_nItemState; it->m_nItemState = COleClientItem::loadedState; ICALL(hook->OnContextHelp(TRUE)); it->m_nItemState = st; o.frame->SetActiveObject(0, 0); if (0) ICALL(hook->OnContextHelp(TRUE)); trace.clear(); VCALL(h2->OnEnableModeless(FALSE)); VCALL(h2->OnEnableModeless(TRUE)); ICALL(h2->OnContextHelp(TRUE)); o.frame->SetActiveObject(&o, L"n"); trace.clear(); }
        VCALL(hook->OnEnableModeless(FALSE)); VCALL(hook->OnEnableModeless(TRUE)); VCALL(h2->OnEnableModeless(FALSE)); VCALL(h2->OnEnableModeless(TRUE)); ICALL(hook->OnContextHelp(TRUE)); v.help = E_FAIL; ICALL(h2->OnContextHelp(TRUE)); v.help = S_OK; o.help = E_FAIL; ICALL(h2->OnContextHelp(TRUE)); o.help = S_OK; ICALL(h2->NotifyAllInPlace(5, &COleFrameHook::DoContextSensitiveHelp));
        CALL(it->m_pInPlaceDoc != 0); VCALL(it->m_pInPlaceDoc->OnEnableModeless(FALSE)); ICALL(it->m_pInPlaceDoc->NotifyAllInPlace(0, &COleFrameHook::DoContextSensitiveHelp)); ICALL(it->m_pInPlaceDoc->OnContextHelp(TRUE));
        // two items in a document
        logFrames = true; ((CMDIFrameWnd*)main)->MDIActivate(doc); Flush("to first"); printf("main hook is %d\n", main->m_pNotifyHook == h2 ? 2 : main->m_pNotifyHook == hook ? 1 : 0); ((CMDIFrameWnd*)main)->MDIActivate(c); Flush("to second"); printf("main hook is %d\n", main->m_pNotifyHook == h2 ? 2 : main->m_pNotifyHook == hook ? 1 : 0); ((CMDIFrameWnd*)main)->MDIActivate(doc);
        main->m_pNotifyHook = h2; dh->OnDocActivate(FALSE); printf("cleared other %d\n", main->m_pNotifyHook == 0); v.hook = [&](const char* w) { Log("notify%d", main->m_pNotifyHook == hook); }; main->m_pNotifyHook = 0; trace.clear(); logNotify = true; ICALL(dh->OnDocActivate(TRUE)); s.f1 ? s.f1->negotiate = 1 : 0; ICALL(dh->OnDocActivate(FALSE)); v.hook = nullptr; logNotify = false;
        app.m_pMainWnd = doc; logFrames = false; VCALL(hook->OnEnableModeless(FALSE)); app.m_pMainWnd = main; s.item->Close(); trace.clear(); VCALL(h2->OnEnableModeless(FALSE)); it->DeactivateUI(); trace.clear(); 
    }, {1});
    Done();
}
