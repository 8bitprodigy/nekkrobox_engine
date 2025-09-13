

#pragma once

#include "xColMesh.h"


//todo -- move colob to seperate .h .cpp (debugging reasons mostly)
class xColOb
{
public:
  gamex::xMat transMat;
  xColMesh * colMesh; //only ptr,  can be shared among colob
  gamex::xVec3f lastNorm; 
  int lastSpec; //new -- spec flag of tri last hit
  gamex::xVec3f colPos;
  float t;
  float scale; //only uniform scale is supported but it should be fine for now
  bool bHit;
  bool bBack; //hit tri from backside
  //int id; //.. is this used? 

  bool bTwoSided; // force test for backside in linetest

    bool bDeskHack; //only allow to be jumped over (y > 6.0f)

  float yaw, nyaw;
  gamex::xVec3f pos, npos;
  gamex::xQuat ori, nori;

  int ownerid; //actor id of owner of the colob
    
  gamex::xVec3f min, max; //only used in isinbox (mover metro special)

public:
  xColOb(void);

  void updateMatrix(gamex::xVec3f * pos, gamex::xQuat * ori);

  bool isInside(gamex::xVec3f & pos); //note: same as doing 2 linetest, affects members

  bool getClosest(gamex::xVec3f * p, float rad);
 // bool getClosestXZ(gamex::xVec3f * p, float rad, float dy);
  bool isClose(float ax, float ay, float az, float r);


  //return surface id close to point
  int getGroupInDist(gamex::xVec3f * p, float rad, int maxret, int * ret);

  void getLocalPos(float ax, float ay, float az, gamex::xVec3f * ret=0);

  void getLastTri(xTri * out);

  
  bool isInBox(float ax, float ay, float az);

  //linetest but only against OBB
  float lineBoxTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad);

  //hack -- for wob only
  bool isFreeZoneWorld(gamex::xVec3f & pos);

public:
  virtual float lineTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad,
    bool bIgnoreBack = true, int specIgnore = -1, bool normHack = false);

  virtual bool closeMoveAdv(gamex::xVec3f*p, float rad, float adot,
    int ymode, int ceilmode, float *vx, float * vy, float * vz );

  virtual bool closeMove(gamex::xVec3f*p, float rad, float adot,
    float *vx, float * vy, float * vz );


  virtual void getDecal(xMdx4 * out, gamex::xVec3f * p, float rad, float yrad=-1.0f, gamex::xVec3f * nrm=0,int onlyGrp=-1, int noSpecFlag=0);
  virtual void getDecalAdv(xCutMan * xc, xMdx4 * out, gamex::xVec3f nrm, int onlyGrp, int noSpecFlag);

};//classend

