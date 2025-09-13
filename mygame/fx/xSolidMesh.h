

#pragma once

#include "../actor/xActLib.h"
#include "../mdx/xMeshLib.h"

struct xSolid
{
  gamex::xVec3f pos;
  gamex::xQuat ori;
  gamex::xVec3f scale;
  xMdx4 * mesh;
  int skin;
  float rgba[4];
};//xsolid

extern void resetSolidMesh(void);


extern xSolid * addSolidMesh(xMdx4 * mesh);
extern xSolid * addSolidAdd(xMdx4 * mesh);

extern void renderSolidMesh(void);
extern void renderSolidAdd(void);

extern xSolid * batchMuzzle(gamex::xVec3f & p, gamex::xQuat & o);


