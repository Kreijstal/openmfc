#include "fs.h"
int main(){ Start(); Fs a(5,3); P("%d",(int)a.AddItem(L"5",1)); P("%d",(int)a.AddItem(L"6",2)); P("%d",(int)a.AddItem(L"5",9)); P("%d",(int)a.AddItem(L"",9)); P("%d",(int)a.AddSortedItem(L"5",9)); P("%d",(int)a.AddSortedItem(L"55",9)); a.Dump(); a.SelectItem(1); a.Dump(); on=true; a.RemoveAllItems(); a.Dump(); a.RemoveAllItems(); on=false; a.m_strEdit=L"q"; a.AddItem(L"7",1); a.Dump(); 
 a.SelectItem(0,TRUE); a.Dump(); a.SelectItem((DWORD_PTR)1); a.Dump(); a.SelectItem(L"7"); a.Dump(); a.SetText(L"7"); a.Dump(); Stop(); }
