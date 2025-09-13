

#pragma once


#include "xMdx4.h"

struct xDynMesh
{
public:
 xMdx4 mesh;
 int maxIndex, maxVert;
 int itFace, itVert;
public:
  xDynMesh(void);
  xDynMesh(int ntri);
  xDynMesh(int nf, int nv);
  void clear(void);
  void init(int nf, int nv);
 void initTri(int ntri);

  void reset(void);
  void addQuad(mVertx & v0, mVertx & v1, mVertx & v2, mVertx & v3 );

  void addTri(mVertx & v0, mVertx & v1, mVertx & v2);
  void addVert(mVertx & v0);

  void addMesh(xMdx4 * mesh, float ax, float ay, float az);

public:
  void addMeshBlock(xMdx4 * mesh, float ax, float ay, float az, float u0, float v0, float uw, float vw);

public:
  void setMesh(xMdx4 & m);

public:
  unsigned int getCol(float rc, float gc, float bc, float ac);

};//xdynmesh
