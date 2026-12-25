#pragma once
#include <afxwin.h>
#include <afxole.h>
#include <afxocc.h>
#include <afxpriv.h>
#include <afxpriv2.h>
#include <atlcom.h>
#include <cstdio>
#include <vector>
#include <string>
typedef std::vector<BYTE> Bytes;
struct Item{ const wchar_t*cls; const wchar_t*text; DWORD style; int x,y,cx,cy; DWORD id; WORD ord; DWORD ex; DWORD help; int extra; };
struct Tmpl{ Bytes b; bool ex; int n=0; size_t cntpos;
 void w(WORD v){ b.push_back((BYTE)v); b.push_back((BYTE)(v>>8)); } void d(DWORD v){ w(LOWORD(v)); w(HIWORD(v)); } void s(const wchar_t*p){ do w(*p); while(*p++); } void al(){ while(b.size()&3) b.push_back(0); }
 Tmpl(bool e,DWORD style=WS_POPUP|WS_CAPTION|WS_SYSMENU|DS_SETFONT,bool font=true,int cx=200,int cy=150,const wchar_t*title=L"dlg"):ex(e){ if(font) style|=DS_SETFONT; else style&=~DS_SETFONT; if(ex){ w(1);w(0xffff);d(0x99);d(0);d(style);cntpos=b.size();w(0);}else{d(style);d(0);cntpos=b.size();w(0);} w(0);w(0);w(cx);w(cy); w(0);w(0);s(title); if(font){ w(8); if(ex){w(400);w(0);} s(L"MS Shell Dlg"); } }
 void add(const Item&i){ al(); if(ex){d(i.help);d(i.ex);d(i.style);w(i.x);w(i.y);w(i.cx);w(i.cy);d(i.id);}else{d(i.style);d(i.ex);w(i.x);w(i.y);w(i.cx);w(i.cy);w((WORD)i.id);} if(i.ord){w(0xffff);w(i.ord);}else s(i.cls); if(i.text&&i.text[0]==0xffff){w(0xffff);w(i.text[1]);}else s(i.text?i.text:L""); w(i.extra); for(int k=ex?0:2;k<i.extra;k++) b.push_back(0xE0+k); b[cntpos]=(BYTE)++n; }
 LPCDLGTEMPLATE p(){ return (LPCDLGTEMPLATE)b.data(); } };
struct Init{ Bytes b; void w(WORD v){ b.push_back((BYTE)v); b.push_back((BYTE)(v>>8)); } void d(DWORD v){ w(LOWORD(v)); w(HIWORD(v)); } void rec(WORD id,WORD msg,const Bytes&x){ w(id);w(msg);d((DWORD)x.size()); b.insert(b.end(),x.begin(),x.end()); } void*p(){ w(0); return b.data(); } };
