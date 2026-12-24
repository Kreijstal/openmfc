#pragma once
#include "img.h"
#include "res.h"
struct B : CMFCToolBarButton { typedef CMFCToolBarButton P; B(){} B(UINT id,int im,LPCTSTR t=0,BOOL u=0,BOOL l=0):P(id,im,t,u,l){} using P::Initialize; using P::FillInterior; using P::m_iImage;using P::m_iUserImage;using P::m_bLocked;using P::m_bIsHidden;using P::m_bDisableFill;using P::m_bExtraSize;using P::m_bHorz;using P::m_bVisible;using P::m_rect;using P::m_sizeText;using P::m_pWndParent; using P::m_lstProtectedCommands; };
static void BD(const char*t,CMFCToolBarButton&c){ B&b=(B&)c; printf("%s: id%u st%x txt'%S' cust'%S'",t,b.m_nID,b.m_nStyle,(LPCWSTR)b.m_strText,(LPCWSTR)b.m_strTextCustom);
#define G(m,d,n) if(b.m!=d)printf(" " n "%d",(int)b.m);
 G(m_bUserButton,0,"user")G(m_bText,0,"text")G(m_bImage,1,"image")G(m_bWrap,0,"wrap")G(m_bWholeText,1,"whole")G(m_bTextBelow,0,"below")G(m_bDragFromCollection,0,"coll")G(m_dwdItemData,0,"data")G(m_iImage,-1,"img")G(m_iUserImage,-1,"uimg")G(m_bLocked,0,"locked")G(m_bIsHidden,0,"hidden")G(m_bDisableFill,0,"nofill")G(m_bExtraSize,0,"extra")G(m_bHorz,1,"horz")G(m_bVisible,1,"vis") if(b.m_rect!=CRect(0,0,0,0))printf(" rc%ld,%ld,%ld,%ld",b.m_rect.left,b.m_rect.top,b.m_rect.right,b.m_rect.bottom); if(b.m_sizeText!=CSize(0,0))printf(" st%ld,%ld",b.m_sizeText.cx,b.m_sizeText.cy); if(b.m_pWndParent)printf(" parent"); puts(""); }
struct Fr:CFrameWndEx{ Fr(){Create(0,_T("frame"),WS_OVERLAPPEDWINDOW,CRect(0,0,600,400));} virtual void GetMessageString(UINT id,CString&s)const{ if(id==500)s=_T("status text\ntip 500"); else if(id==501)s=_T("only status"); else CFrameWndEx::GetMessageString(id,s);} };
struct TB:CMFCToolBar{ using CMFCToolBar::m_bLocked; using CMFCToolBar::InsertButton; };
static TB* Bar(Fr*f,int id=77){ TB*t=new TB; t->Create(f,WS_CHILD|WS_VISIBLE|CBRS_TOP|CBRS_TOOLTIPS|CBRS_FLYBY,id); return t; }
