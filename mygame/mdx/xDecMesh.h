
#pragma once


#include "../../gamex/xMath.h"

#define XDECMESH_H

//todo - need to have same bone array as the skvert
struct xDecVert
{
  gamex::xVec3f pos;
  gamex::xVec3f wpos;
  //int bone;
  float u, v;

  int id;
   
  //todo -- update save
  int numbone;
  int vbone[4];
  float weight[4];
};//xdecvert

//32 * 3 
//#define MAXDVERT 96
//64 * 3 (should be enough)
//#define MAXDVERT 192 
//128*3
//#define MAXDVERT 384 

struct xDecMesh
{
  xDecVert * vecVert;
  int numVert;
  int maxVert;

  int * vecIndex; 
  int numFace;

  bool bRigid;
  
  xDecMesh(void);
  ~xDecMesh(void);
  void clear(void);
  void init(void);

  void optMesh(void);

};//xdecmesh






