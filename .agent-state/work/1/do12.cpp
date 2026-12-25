#include "dos.h"
DOS_IMPL
App app; Host*H;
const char*nm(HWND w){ return !w?"0":View::last&&w==View::last->m_hWnd?"view":IPF::last&&w==IPF::last->m_hWnd?"ipf":w==H->top?"top":w==H->inner?"inner":View::last&&w==::GetParent(View::last->m_hWnd)?"viewparent":"other"; }
LRESULT CALLBACK hk(int c,WPARAM w,LPARAM l){ if(c==HCBT_SETFOCUS) P("    focus -> %s from %s\n",nm((HWND)w),nm((HWND)l)); if(c==HCBT_DESTROYWND) P("    destroy %s\n",nm((HWND)w)); return 0; }
LRESULT CALLBACK cw(int c,WPARAM w,LPARAM l){ auto*m=(CWPSTRUCT*)l; if(m->message==WM_SHOWWINDOW) P("    show %d %s\n",(int)m->wParam,nm(m->hwnd)); return CallNextHookEx(0,c,w,l); }
int main(){ Init(); Host h; H=&h; h.Attach(); h.ov->SetInPlaceSite(&h.ip); h.ov->UIActivate(TRUE); P("======\n"); SetWindowsHookEx(WH_CBT,hk,0,GetCurrentThreadId()); SetWindowsHookEx(WH_CALLWNDPROC,cw,0,GetCurrentThreadId()); h.ov->Show(FALSE); P("== act\n"); h.ov->UIActivate(TRUE); P("== ui\n"); h.ov->UIActivate(FALSE); P("== close\n"); h.ov->Show(FALSE); P("== show\n"); h.ov->Show(TRUE); P("== hide\n"); h.ov->Show(FALSE); DONE; }
