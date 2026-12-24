#include "tb.h"
int main(){ CFrameWnd*f=Init(); 
 { TB t; t.State("ctor"); printf("borders %d %d %d %d gap %d\n",t.m_cxLeftBorder,t.m_cyTopBorder,t.m_cxRightBorder,t.m_cyBottomBorder,t.m_cxDefaultGap); 
  gLog=true; UINT ids[]={100,101,0,102,103}; TRY(printf("SetButtons without window %d\n",0));
  t.SetSizes(CSize(30,28),CSize(20,18)); t.State("SetSizes before"); t.SetHeight(50); t.State("SetHeight before");
  printf("Create %d\n",t.CreateEx(f)); t.State("created"); gLog=false; t.DestroyWindow(); }
 { TB t; gLog=true; printf("CreateEx %d\n",t.CreateEx(f,TBSTYLE_FLAT,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_TOOLTIPS|CBRS_FLYBY|CBRS_SIZE_DYNAMIC,CRect(1,2,3,4))); t.State("created2"); t.Hook();
  UINT ids[]={100,101,0,102,103};
  puts("--SetButtons"); printf("%d\n",t.SetButtons(ids,5)); t.State();
  puts("--SetBitmap"); printf("%d\n",t.SetBitmap(Bmp(64,15))); t.State();
  puts("--SetBitmap2"); printf("%d\n",t.SetBitmap(Bmp(80,15))); t.State();
  puts("--AddReplace"); printf("%d\n",t.AddReplaceBitmap(Bmp(96,15))); t.State();
  puts("--GetItemRect"); CRect r; t.GetItemRect(1,&r); t.State();
  puts("--SetButtonStyle"); t.SetButtonStyle(1,TBBS_CHECKBOX|TBBS_CHECKED); t.State();
  puts("--same"); t.SetButtonStyle(1,TBBS_CHECKBOX|TBBS_CHECKED); 
  puts("--SetButtonInfo"); t.SetButtonInfo(2,200,TBBS_SEPARATOR,120); t.State();
  puts("--same"); t.SetButtonInfo(2,200,TBBS_SEPARATOR,120); 
  puts("--GetButtonInfo"); UINT a,b;int c; t.GetButtonInfo(2,a,b,c); printf("%u %x %d\n",a,b,c); t.GetButtonInfo(1,a,b,c); printf("%u %x %d\n",a,b,c);
  puts("--style"); printf("%x\n",t.GetButtonStyle(1)); printf("%d\n",t.GetItemID(1)); printf("%d\n",t.CommandToIndex(102)); printf("%d\n",t.CommandToIndex(999));
  puts("--SetButtonText"); printf("%d\n",t.SetButtonText(0,L"hello")); t.State();  puts("--again"); printf("%d\n",t.SetButtonText(1,L"hello")); printf("%d\n",t.SetButtonText(3,L"wor&ld"));
  puts("--GetButtonText"); wprintf(L"%ls\n",(const wchar_t*)t.GetButtonText(0)); wprintf(L"%ls|\n",(const wchar_t*)t.GetButtonText(4));
  puts("--SetSizes"); t.SetSizes(CSize(40,38),CSize(16,15)); t.State();
  puts("--SetHeight"); t.SetHeight(45); t.State();
  puts("--CalcFixed"); t.CalcFixedLayout(TRUE,TRUE); t.State(); puts("--CalcDyn"); t.CalcDynamicLayout(100,LM_HORZ); puts("--mru"); t.CalcDynamicLayout(-1,LM_HORZ|LM_MRUWIDTH); puts("--commit"); t.CalcDynamicLayout(100,LM_HORZ|LM_COMMIT); t.State();
  puts("--SetOwner"); t.SetOwner(f); 
  puts("--SetButtons NULL"); printf("%d\n",t.SetButtons(NULL,3)); t.State();
 }
 END; }
