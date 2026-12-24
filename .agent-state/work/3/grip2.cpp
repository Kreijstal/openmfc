#define main other_main
#define theApp otherApp
#include "grip.cpp"
#undef main
#undef theApp
struct T2:TB{ CSize GetButtonSize()const{return CMFCToolBar::GetButtonSize();} int RowH(){return CalcMaxButtonHeight();} };
int main(){ Start(); M3 m; m.Mark(); Setup(m); CFrameWnd f; f.Create(0,L"f",WS_OVERLAPPEDWINDOW,CRect(0,0,500,300)); TB tb; tb.Create(&f); CMFCMenuBar mb; mb.Create(&f);
 auto go=[&](const char*t){ for(int b=0;b<2;++b){ CBasePane*p=b?(CBasePane*)&mb:&tb; CRect cr; p->GetWindowRect(cr); printf("%s bar%d win %dx%d row %d btn %d menubtn %d img %d menuimg %d:",t,b,cr.Width(),cr.Height(),((CMFCToolBar*)p)->GetRowHeight(),((CMFCToolBar*)p)->GetButtonSize().cy,CMFCToolBar::GetMenuButtonSize().cy,((CMFCToolBar*)p)->GetImageSize().cy,CMFCToolBar::GetMenuImageSize().cy); for(int L=0;L<8;++L){ dots.clear(); CRect r(100,10,300+L,20); CDC d; d.Attach(CreateEnhMetaFile(0,0,0,0)); m.OnDrawBarGripper(&d,r,0,p); HENHMETAFILE e=CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0,e,(ENHMFENUMPROC)R2,0,0); DeleteEnhMetaFile(e); 
   int n=dots.size()/2, fx=dots.size()?dots[1].x:0; for(int k=0;k<80;++k){ int l=200+L-2*k; if(l/4-1==n&&100+k+(l-4*n)/2==fx) printf("%d,",k); } printf(" "); } puts(""); } };
 TB lk; lk.Create(&f,AFX_DEFAULT_TOOLBAR_STYLE,55); struct LK:CMFCToolBar{ void L(){m_bLocked=TRUE;} void En(BOOL b){m_bLargeIconsAreEnbaled=b;} }; TB nl; nl.Create(&f,AFX_DEFAULT_TOOLBAR_STYLE,56); ((LK&)(CMFCToolBar&)nl).En(0);
 CMFCToolBarComboBoxButton*q=0; 
 CBasePane*B[]={&tb,&mb,&lk,&nl}; auto g2=[&](const char*t){ for(int b=0;b<4;++b){ auto*p=(CMFCToolBar*)B[b]; printf("%s bar%d btn %d,%d img %d,%d:",t,b,p->GetButtonSize().cx,p->GetButtonSize().cy,p->GetImageSize().cx,p->GetImageSize().cy); printf(" colw %d rowh %d",p->GetColumnWidth(),p->GetRowHeight()); int ok[90]; for(int&o:ok)o=1; for(int L=0;L<8;++L){ dots.clear(); CRect r(100,10,300+L,20); CDC d; d.Attach(CreateEnhMetaFile(0,0,0,0)); m.OnDrawBarGripper(&d,r,0,p); HENHMETAFILE e=CloseEnhMetaFile(d.Detach()); EnumEnhMetaFile(0,e,(ENHMFENUMPROC)R2,0,0); DeleteEnhMetaFile(e); int n=dots.size()/2, fx=dots.size()?dots[1].x:0; for(int k=-20;k<60;++k){ int l=200+L-2*k; if(!(l/4-1==n&&100+k+(l-4*n)/2==fx))ok[k+20]=0; } } for(int k=-20;k<60;++k)if(ok[k+20])printf(" %d",k); puts(""); } };
 for(int big=0;big<2;++big){ CMFCToolBar::SetLargeIcons(big); CMFCToolBar::SetSizes(CSize(23,22),CSize(16,15)); printf("big %d\n",big); g2("def"); CMFCToolBar::SetSizes(CSize(60,50),CSize(16,15)); g2("60/16"); CMFCToolBar::SetSizes(CSize(30,50),CSize(24,15)); g2("30x50/24x15"); CMFCToolBar::SetSizes(CSize(23,22),CSize(16,15)); lk.SetLockedSizes(CSize(50,40),CSize(20,20)); ((LK&)(CMFCToolBar&)lk).L(); g2("locked 50/20"); lk.SetLockedSizes(CSize(50,40),CSize(20,20),1); g2("locked nomenu"); }
 puts("END"); Quit(); }
