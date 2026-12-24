#include "tb.h"
#include "res.h"
int main(){ CFrameWnd*f=Init(); f->ShowWindow(SW_SHOW); HMODULE h=Res(); AfxSetResourceHandle((HINSTANCE)h); gLog=true;
 { TB t; puts("## create nonflat"); t.CreateEx(f,0); UINT ids[]={100,0,102}; puts("--buttons"); t.SetButtons(ids,3); t.State(); puts("--null"); t.SetButtons(NULL,2); t.State(); puts("--0"); printf("%d\n",t.SetButtons(ids,0)); t.State(); puts("--neg"); TRY(printf("%d\n",t.SetButtons(ids,-1)));
   puts("--get bad"); UINT a=77,b=78;int c=79; t.SetButtons(ids,3); TRY(t.GetButtonInfo(5,a,b,c)); printf("%u %x %d\n",a,b,c); TRY(printf("id %d\n",t.GetItemID(-1))); TRY(printf("style %x\n",t.GetButtonStyle(9))); CRect r(1,2,3,4); TRY(t.GetItemRect(9,&r)); TRY(t.SetButtonStyle(9,TBBS_CHECKED)); TRY(t.SetButtonInfo(9,1,0,0)); TRY(printf("text %d\n",t.SetButtonText(9,L"q"))); TRY(wprintf(L"%ls\n",(const wchar_t*)t.GetButtonText(9)));t.State(); }
 { TB t; puts("## create transparent"); t.CreateEx(f,TBSTYLE_TRANSPARENT|TBSTYLE_FLAT|TBSTYLE_LIST); t.State(); }
 { TB t; puts("## toolbar"); t.CreateEx(f); for(int id:{200,201,202,203,204,205,206,1000}){ printf("--Load %d\n",id); int r=-1; TRY(r=t.LoadToolBar(id)); printf("= %d\n",r); t.State(); }
   for(int id:{200,203,205,207,1000}){ printf("--Bitmap %d\n",id); int r=-1; TRY(r=t.LoadBitmap(id)); printf("= %d\n",r); t.State(); } puts("--syscolor"); t.SendMessage(WM_SYSCOLORCHANGE); t.State(); puts("--SetBitmap"); printf("%d\n",t.SetBitmap(Bmp(32,15))); t.State(); t.SendMessage(WM_SYSCOLORCHANGE); t.State(); puts("--SetBitmap null"); TRY(printf("%d\n",t.SetBitmap(0))); TRY(printf("%d\n",t.AddReplaceBitmap(0))); TRY(printf("bad %d\n",t.SetBitmap((HBITMAP)0x1234))); t.State(); TRY(printf("%d\n",t.LoadToolBar((LPCTSTR)0))); TRY(printf("%d\n",t.LoadBitmap((LPCTSTR)0))); }
 END; }
