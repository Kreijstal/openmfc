#pragma once
// a copy of this program with a toolbar and a bitmap
static std::vector<BYTE> Dib(int w,int h,int bpp=4){ int st=((w*bpp+31)/32)*4; int pal=1<<bpp; std::vector<BYTE> v(40+pal*4+st*h); BITMAPINFOHEADER*b=(BITMAPINFOHEADER*)v.data(); b->biSize=40;b->biWidth=w;b->biHeight=h;b->biPlanes=1;b->biBitCount=bpp;b->biSizeImage=st*h; static const DWORD c[16]={0,0x800000,0x8000,0x808000,0x80,0x800080,0x8080,0xc0c0c0,0x808080,0xff0000,0xff00,0xffff00,0xff,0xff00ff,0xffff,0xffffff}; memcpy(v.data()+40,c,__min(16,pal)*4); for(int i=0;i<st*h;++i)v[40+pal*4+i]=(BYTE)(i*37+i/st*11); return v; }
static HMODULE Res(){ wchar_t s[MAX_PATH],d[MAX_PATH]; GetModuleFileNameW(0,s,MAX_PATH); GetTempPathW(MAX_PATH,d); wcscat(d,L"tbres.dll"); CopyFileW(s,d,FALSE); HANDLE u=BeginUpdateResourceW(d,TRUE);
 auto tb=[&](int id,std::vector<WORD> v,size_t cut=0){ UpdateResourceW(u,MAKEINTRESOURCEW(241),MAKEINTRESOURCEW(id),1033,v.data(),v.size()*2-cut); };
 auto bm=[&](int id,int w,int h,int bpp=4){ auto v=Dib(w,h,bpp); UpdateResourceW(u,RT_BITMAP,MAKEINTRESOURCEW(id),1033,v.data(),v.size()); };
 tb(200,{1,16,15,6,100,101,0,102,103,104}); bm(200,80,15); tb(201,{1,24,20,3,200,0,201}); bm(201,48,20); tb(202,{1,16,15,2,5,6}); /*no bitmap*/ bm(203,64,16); tb(204,{2,16,15,2,7,8}); bm(204,32,15); bm(205,32,15,8); tb(206,{1,16,15,0}); bm(206,16,15); bm(207,100,15);
 EndUpdateResourceW(u,FALSE); HMODULE m=LoadLibraryExW(d,0,LOAD_LIBRARY_AS_DATAFILE); if(!m)printf("no resources %d\n",GetLastError()); return m; }
