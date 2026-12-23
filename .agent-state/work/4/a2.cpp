#include "vmrec.h"
TheApp app;
int main(){ START; KnownColors(); char n[99]; CSize z=CMenuImages::Size(); printf("size %d %d\n",(int)z.cx,(int)z.cy);
 for(int id=0;id<36;id+=7) for(int st=0;st<6;++st) S(FMT("img %d %d",id,st), CMenuImages::Draw(d,(CMenuImages::IMAGES_IDS)id,CRect(10,12,40,31),(CMenuImages::IMAGE_STATE)st));
 S("img size", CMenuImages::Draw(d,CMenuImages::IdClose,CRect(10,12,40,31),CMenuImages::ImageBlack,CSize(16,16)));
 S("img pt", CMenuImages::Draw(d,CMenuImages::IdClose,CPoint(10,12)));
 S("img odd", CMenuImages::Draw(d,CMenuImages::IdClose,CRect(10,12,13,14)));
 DONE }
