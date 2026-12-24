#include "pch.h"
#include <cstddef>
int main(){ setvbuf(stdout,0,_IONBF,0); P("%d %d %d %d\n",(int)offsetof(AFX_GLOBAL_DATA,clrActiveCaption),(int)offsetof(AFX_GLOBAL_DATA,m_nBitsPerPixel),(int)offsetof(AFX_GLOBAL_DATA,brBtnFace),(int)offsetof(AFX_GLOBAL_DATA,clrBtnFace)); END; }
