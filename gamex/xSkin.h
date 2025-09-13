

#pragma once

#include <string>

#define XSKIN_H

extern void setSkin(int id);
extern int getSkinId(int id); 
extern void setVecSkin(int id, int handle); //only use for loading
extern void clearSkin(int id);

extern void swapSkin(int id, int handle);

//use alt skin for animation
extern void resetAltSkin(void);
extern void swapAltSkin(int id, int altid);

extern unsigned int makeEmptySkin(int width, int height);

//0 no mipmap 1 trilinear 2 bilinear  - anything else nearest

extern unsigned int loadSkinFile(std::string fname, bool clamp = true, int mip = 1);

extern unsigned int loadSkinMem(unsigned char * data, int size, bool clamp = true, int mip = 1);

//32bit rgba 
extern unsigned int makeSkin(unsigned char * data, int width, int height, bool clamp = true, int mip = 1);

