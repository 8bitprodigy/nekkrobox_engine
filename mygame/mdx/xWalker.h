

#pragma once 

//new walker class
#include "../../gamex/xMath.h"
#include "xMdx4.h"
#include "xColOb.h"

//todo -- to be part of mdx


class xWalker
{
public:
  gamex::xVec3f walkPos; 
  gamex::xVec3f nuPos;
  
  float cubeRad;
  float feetRad;
  float standh;

  float maxz, minz;
  float maxx, minx;
  float maxy, miny;

  float ceilh, floorh;

  float groundh;

  int whit;
  int lastWhit;

  //gamex::xVec3f safePos;
//  int stuckc;
  gamex::xVec3f groundNorm;
  int groundSpec;

  float lmu, lmv;
  bool checkLmap; 
//  xColOb * worldOb;
  
  float fdist, cdist;
  float gnx, gny, gnz;
  
public:
  xWalker(void);

  void resetBox(void);
  void slideMove(xColOb * colob, bool noopt=true);
  
  void doMove(void);
  
  void moveByColob(xColOb * a);

  //todo -- bouncemove
};//classend


