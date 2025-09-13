
#pragma once

//special pregenerated bvh for mdx

// todo -- need to regenerate for every frame

#include "../../gamex/xMath.h"
#include "xMdx4.h"


struct xLumpBox
{
  gamex::xVec3f min, max;
  int * vecTri;
  int numTri;
  
  xLumpBox(void);
  ~xLumpBox(void);
  void clear(void);
};//lumpbox


struct xLumpMesh
{
  xLumpBox * vecBox;
  int numBox;
  
  xLumpMesh(void);
  ~xLumpMesh(void);
  void clear(void);

  //void init(int num) { clear(); vecBox = new xLumpBox[num]; }
};//xlumpmesh


extern void genLumpMesh(xLumpMesh * m, xMdx4 * mesh, gamex::xVec3f * altVert = 0);





