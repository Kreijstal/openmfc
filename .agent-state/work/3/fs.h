#include "common.h"
App app; bool on=false;
struct Fs : CMFCToolBarFontSizeComboBox { friend int main(); typedef CMFCToolBarFontSizeComboBox B; Fs(){} Fs(UINT i,int im,DWORD s=CBS_DROPDOWN,int w=0):B(i,im,s,w){}
 using B::m_nLogVert; using B::TwipsToPointString; using B::InsertSize; using B::EnumSizeCallBack; using B::m_strEdit; using B::m_iSelIndex; using B::m_lstItems; using B::m_lstItemData; using B::m_pWndCombo; using B::m_pWndEdit; using B::m_dwStyle; using B::m_iWidth;
 INT_PTR AddItem(LPCTSTR s,DWORD_PTR d) override { if(on)P(" AddItem '%ls' %d",s?s:L"(null)",(int)d); return B::AddItem(s,d);} 
 INT_PTR AddSortedItem(LPCTSTR s,DWORD_PTR d) override { if(on)P(" AddSortedItem '%ls' %d",s,(int)d); return B::AddSortedItem(s,d);} 
 int Compare(LPCTSTR a,LPCTSTR b) override { if(on)P(" Compare %ls %ls",a,b); return B::Compare(a,b);} 
 void ClearData() override { if(on)P(" ClearData"); B::ClearData(); } void DuplicateData() override { if(on)P(" DuplicateData"); }
 BOOL NotifyCommand(int c) override { if(on)P(" Notify %d",c); return B::NotifyCommand(c);} 
 void Dump(){ printf(" n=%d sel=%d edit='%ls' text='%ls' log=%d twip=%d:",(int)GetCount(),m_iSelIndex,(LPCTSTR)m_strEdit,GetText()?GetText():L"",m_nLogVert,GetTwipSize()); for(int i=0;i<GetCount();++i) printf(" %ls/%d",GetItem(i),(int)GetItemData(i)); puts(""); } };
