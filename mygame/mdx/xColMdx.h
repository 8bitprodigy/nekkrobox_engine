#pragma once

#include "../../gamex/xMath.h"
#include "xMdx4.h"
#include "xLumpBox.h"

class xColMdx
{
public:
  xMdx4 * mdx; 
  gamex::xVec3f * altVert;
  gamex::xVec3f min, max;
  xLumpMesh * mbox;
  
  gamex::xMat transMat;
  gamex::xVec3f lastNorm;
  gamex::xVec3f colPos;  
  float t;
  float scale; //only uniform scale is supported but it should be fine for now
  bool bHit;
  bool bBack; //hit tri from backside

  float yaw, nyaw;
  gamex::xVec3f pos, npos;
  gamex::xQuat ori, nori;

  int lastTriId;
 // float lastu, lastv;
  float lastbu, lastbv;
public:
  xColMdx(void);

  void updateMatrix(void); 
  //todo -- doesnt check if hit backface yet (ignored)
  float lineTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad, bool bIgnoreBack = true, float sret=999.0f);

  //todo -- use the lumpbox here as well
  //find tris around p with rad sized aabb, put tri index in vec (until reaching vmax) return number found
  int findTriCube(gamex::xVec3f * p, float rad, mVertx * vec, int vmax);
 

  //only test against part of mdx4 -- used by animated obj
  float lineTestRange(gamex::xVec3f * start, gamex::xVec3f * end, float rad, int startTri, int numTri,  bool bIgnoreBack = true, float sret=999.0f);

};//classend


extern void fromBary(gamex::xVec3f * tri, float u, float  v, gamex::xVec3f * ret);
extern void getTri(int i, xMdx4 * a, float m[16], gamex::xVec3f * tri);
//extern void bulletTest(gamex::xVec3f * v0, gamex::xVec3f * v1, float r,
 //gamex::xVec3f * pos, gamex::xQuat * ori, xMdx4 * mesh);
















