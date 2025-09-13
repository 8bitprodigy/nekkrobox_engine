

#pragma once

#include "mdx/xDynMesh.h"
#include "mdx/xColMesh.h"
#include "mdx/xColOb.h"
#include "xMeshGrid.h"



//use short instead?
//flags could be just calc during rebuild 
//but maybe it could come in handy for light fx?
#pragma pack(1)  //align by 1 byte
struct xCube 
{
  unsigned char wall; //doubles as texture 
  //unsigned char flag_removed; //which walls visible 
 // unsigned char water;
  unsigned char spec;
  //4byte per cube
  xCube(void);
};//xtile
#pragma pack()  //restore byte align

#define MAXSPECTRI 16

//collision and texture spec
struct xCubeSpec
{
  int spec;
  xMdx4 mesh; //for debug only
  xTri vecTri[MAXSPECTRI];
  int numTri;

  float u0, v0;
  float uw, vw;
  int ut; //scale factor 

  //floor
  float fu0, fv0;  float fuw, fvw; int ft;

  //ceiling
  float cu0, cv0;  float cuw, cvw; int ct;

  xCubeSpec(void);
  void fromFile(std::string fname);
};//xcubespec


class xCubeMap : public xColOb
{
public:
  xCube * vecCube;
  int mw, mh, md;
  float cw,ch,cd;
  bool dirty;
public:
  xCubeSpec vecSpec[256];

public:
  xCubeMap(void);
  ~xCubeMap(void);
  void clear(void);
  void init(void);
  
  void render(void); //debug

public:
  void setSpecSkin(int i, float u0, float v0, float uw, float vw, int ut);
  void setSpecSpecial(int i, int sp); //now i really feel special
  void setSpecFloor(int i, float u0, float v0, float uw, float vw, int ft);
  void setSpecCeil(int i, float u0, float v0, float uw, float vw, int ct);


public:
  xCube * getCube(int ax, int ay, int az);
  bool isWall(int ax, int ay, int az);

  int getFlag(int ax, int ay, int az);

  void setSpec(int ax, int ay, int az, unsigned char spec);

  int getCubeSpec(int ax, int ay, int az);

public:
  void addMesh(xDynMesh * dyn);
  void addMeshPart(xDynMesh * dyn, int ax, int ay, int az, int aw, int ah, int ad);
  void updateDirty(xMeshColumn * mc);

  void genGrid(xMeshGrid * grid);

  float debLineTest(float ax, float ay, float az,    float bx, float by, float bz, float rad);

public:
  void setWall(int t, int ax, int ay, int az, int aw, int ah, int ad);

public:
   float lineTest3(float ax, float ay, float az,    float bx, float by, float bz, float rad);
 
   //bool closeMove(gamex::xVec3f*p, float rad, float adot, float *vx, float * vy, float * vz );
   bool closeMove(gamex::xVec3f * pp, float rad, float adot, float *vx, float * vy, float * vz );
 //  virtual bool closeMove(gamex::xVec3f*p, float rad, float adot, float *vx, float * vy, float * vz );

public: 
   //xcolob hack
   float lineTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad,
    bool bIgnoreBack = true, int specIgnore = -1, bool normHack = false);

};//xcubemap
