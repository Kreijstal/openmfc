#pragma once
// A module with a menu resource: "In&place"[x], separator, "Window"[y], made at run time.
inline HINSTANCE MenuModule(UINT id){
  std::vector<WORD> t={0,0}; auto text=[&](const wchar_t*s){do t.push_back((WORD)*s);while(*s++);};
  t.push_back(MF_POPUP); text(L"In&place"); t.push_back(MF_END); t.push_back(200); text(L"x");
  t.push_back(0); t.push_back(0); text(L"");
  t.push_back(MF_POPUP|MF_END); text(L"Window"); t.push_back(MF_END); t.push_back(201); text(L"y");
  wchar_t self[MAX_PATH],dir[MAX_PATH],file[MAX_PATH]; GetModuleFileNameW(0,self,MAX_PATH); GetTempPathW(MAX_PATH,dir); GetTempFileNameW(dir,L"mnu",0,file); CopyFileW(self,file,FALSE);
  HANDLE u=BeginUpdateResourceW(file,TRUE); BOOL ok=UpdateResourceW(u,(LPCWSTR)RT_MENU,MAKEINTRESOURCEW(id),MAKELANGID(LANG_NEUTRAL,SUBLANG_NEUTRAL),t.data(),(DWORD)(t.size()*2)); ok=EndUpdateResourceW(u,FALSE)&&ok;
  return ok?LoadLibraryExW(file,0,LOAD_LIBRARY_AS_DATAFILE|LOAD_LIBRARY_AS_IMAGE_RESOURCE):nullptr; }
