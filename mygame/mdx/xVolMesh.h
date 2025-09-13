

#pragma once

#include <string>
#include "../../gamex/xMath.h"

#define XVOLMESH_H

//  16 bytes
struct xEdgeTri
{ int v0, v1, v2; int face; }; //xedgetri

//  16 bytes
struct xEdge
{ int v0, v1; int f0, f1; };//xedge

class xMdx4;

struct xVolMesh
{
public:
  int numTri;
  int numEdge;
  xEdgeTri * vecTri;
  xEdge * vecEdge;

public:
  xVolMesh(void);
  ~xVolMesh(void);
  void clear(void);

  void loadFile(std::string fname);
  void readMem(void * mem, int i);

  void genForMesh(xMdx4 * mesh);

public:
  void drawVolMesh(xMdx4 * mesh, float nx, float ny, float nz, float nd);

  void drawVolVert(gamex::xVec3f * vec, float nx, float ny, float nz, float nd);

public:
  int buildVolMesh(gamex::xVec3f * out, int maxVert, bool cap, float miny, gamex::xVec3f * vec, float nx, float ny, float nz, float nd); 


};//xvolmesh

