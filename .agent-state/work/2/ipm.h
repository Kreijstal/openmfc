#pragma once
#include "ip.h"
#define CALL(x) do { HRESULT h_ = (x); Flush((std::string("  " #x " ") + Fmt("%08lx", h_)).c_str()); } while (0)
#define VCALL(x) do { x; Flush("  " #x); } while (0)
#define ICALL(x) do { int h_ = (int)(x); Flush((std::string("  " #x " ") + Fmt("%d", h_)).c_str()); } while (0)

template<class F> void Kinds(F f, std::vector<int> kinds) { for (int k : kinds) { printf("======== kind %d\n", k); auto* s = new Setup(k); s->item->DoVerb(OLEIVERB_SHOW, s->view); trace.clear(); f(*s); trace.clear(); logFrames = false; } }
#define VARS CFrameWnd* main = mainFrame; CFrameWnd* doc = docFrame; Srv& v = s.srv; IOleInPlaceFrame* f = v.frame; IOleInPlaceUIWindow* d = v.doc; COleFrameHook* hook = main->m_pNotifyHook; COleFrameHook* dh = doc ? doc->m_pNotifyHook : 0; (void)d; (void)dh; (void)f; (void)hook; (void)v;
