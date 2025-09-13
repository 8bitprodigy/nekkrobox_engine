

#pragma once

#include <string>

#include "xMdx4.h"
#include "xSkel.h"

#define XANIMMESH_H

//store(calc) min max for each sub?
//including distance to pivot? (center)
struct xSubMesh
{
  int startFace;
  int numFace;
};//xSubMesh

//todo -- store names?

//in the end the problem with this mesh method
//is that each drawelement call is costly
// so its better to draw a single large tri count mesh
// on the other hand they are very easy to animate and make

struct xAnimMesh
{
public:
  xSubMesh * vecSub;
  int numSub;

public:
  xAnimMesh(void);
  void clear(void);

   // xSkel * skel; -- from mesh?
  void loadFile(std::string fname);
  void loadMem(char * data);

  xSubMesh * getSub(int i);
   
};//xAnimMesh


struct xAnimObj
{
  xMdx4  mesh;
  xSkel  skel;
  xBoneAnim anim;
  xAnimMesh obj;

  xMdx4 cacheBody; //dead body cache .. duh
  
  int muzzleId;
   int muzzle2Id; 
   int muzzle3Id; 
   int muzzle4Id; 
  int headId;
  int ribId;
  int gunId;
  int gun2Id;
  int gun3Id;
  int gun4Id;

  int extra;

  bool perm;

  xAnimObj(void);
  void clear(void);
};//xanimobj


//skipflag -- set flag of bit of skeleton to skip 
extern void drawMeshSkel(xAnimMesh * amesh, xSkel * skel, xMdx4 * mesh , int skipFlag);

extern void drawMeshSub(xAnimMesh * amesh, xSkel * skel, xMdx4 * mesh , int sub);

extern void drawAnimObj(xAnimObj * obj, float frame, gamex::xVec3f p, gamex::xQuat q, int skipFlag);

extern void drawAnimPart(xAnimObj * obj, int part, gamex::xVec3f p, gamex::xQuat q, float scale);

extern void drawAnimObjBlend(xAnimObj * obj, float frame, gamex::xVec3f p, gamex::xQuat q, int skipFlag, float bframe, float t);

//hack for cadavers
//void drawAnimObjStiff(xAnimObj * obj, float frame, gamex::xVec3f p, gamex::xQuat q);
extern void drawMeshSkelNorm(xAnimMesh * amesh, xSkel * skel, xMdx4 * mesh, int skipFlag, float factor );


