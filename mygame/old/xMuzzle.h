

#pragma once

#include "mdx/xMeshLib.h"

//todo -- just use additive mesh for these 

struct xMuzzle
{
  gamex::xVec3f pos;
  gamex::xQuat ori;
  //gamex::xVec3f scale;
  float scale;
  //int skin;
  float rgba[4];
};//xMuzzle

extern void resetMuzzle(void);
extern xMuzzle * addMuzzle(gamex::xVec3f & pos, gamex::xQuat & ori);
extern void renderMuzzle(void);
