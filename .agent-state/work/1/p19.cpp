#define NOPOS
#include "h.h"
struct K:FP{ K(const char*s):FP(s){} using CPane::m_pDockSite; }; struct TB:Log<CMFCToolBar>{ TB():Log("tb"){} };
BEGIN
  Frame f; g_log=0; f.Make(); g_names[(CWnd*)&f]="frame"; CWnd plain; plain.CreateEx(0,L"STATIC",L"",WS_POPUP,CRect(100,100,400,300),NULL,0); g_names[&plain]="plain"; g_log=1;
  K a("a"); T(a.Make(&plain,100)) puts("made"); T(a.CalcRecentDockedRect()) puts("crd"); a.Dump("crd"); T(a.StoreRecentDockSiteInfo()) a.Dump("st"); T(printf("%d\n",a.SaveState(L"Zz"))) a.Dump("save"); T(printf("%d\n",a.LoadState(L"Zz"))) T(printf("tabdoc %d\n",a.CanBeTabbedDocument())) T(a.SetDockState(&f.m_dockManager)) T(a.UndockPane(TRUE)) T(a.UndockPane(FALSE)) T(printf("dock %d\n",a.DockPane(&a,NULL,DM_DBL_CLICK))) a.Dump("z");
  K b("b"); b.Make(&f,101); b.EnableDocking(CBRS_ALIGN_ANY); T(printf("float %d\n",b.FloatPane(CRect(10,10,200,200),DM_UNKNOWN,true))) b.Dump("no manager sites"); T(printf("dock %d\n",b.DockPane(&b,NULL,DM_DBL_CLICK))) b.Dump("y"); 
  K c("c"); T(printf("float nowin %d\n",c.FloatPane(CRect(10,10,200,200),DM_UNKNOWN,true)))
  puts("end"); END; }
