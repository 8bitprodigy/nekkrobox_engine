

#pragma once

//based on the http://www.lighthouse3d.com/
//frustum tutorial (geometric approach)
//sources
//http://www.lighthouse3d.com/tutorials/view-frustum-culling/geometric-approach-extracting-the-planes/
//http://www.lighthouse3d.com/tutorials/view-frustum-culling/geometric-approach-implementation/
//http://www.lighthouse3d.com/tutorials/view-frustum-culling/geometric-approach-testing-boxes-ii/

#include "../../gamex/xMath.h"

/*
enum
{
  FRUST_NEAR = 0,
  FRUST_FAR = 1,
  FRUST_LEFT = 2,
  FRUST_RIGHT = 3,
  FRUST_UP = 4,
  FRUST_DOWN = 5
};
*/




class xFrust
{
public:
  float nearWidth, nearHeight;
  float farWidth, farHeight;

  float fov;
  float aspect;
  float nearDist, farDist;

  gamex::xVec3f farTopLeft, farTopRight;
  gamex::xVec3f farBotLeft, farBotRight;
  gamex::xVec3f nearTopLeft, nearTopRight;
  gamex::xVec3f nearBotLeft, nearBotRight;
  
  gamex::xVec3f farUp, farSide;
  gamex::xVec3f nearUp, nearSide;
  gamex::xVec3f farCenter, nearCenter;
  
  gamex::xVec3f vecPoint[6];
  gamex::xVec3f vecNorm[6];
  

public:
  void setPersp(float vfov= 60, float asp=1.33f, float neard=1, float fard=300);
  void setOrtho(float w, float h, float neard=1.0f, float fard=300.0f);

  void makeFrust(gamex::xVec3f pos, gamex::xVec3f front, gamex::xVec3f up,  gamex::xVec3f side);
  void makeFrust2(gamex::xVec3f pos, gamex::xQuat ori);
  
  bool isPointIn(gamex::xVec3f * p, float rad = 0.0f);
  //just use pointer to float and assume float[3] ?
  bool isPointIn2(float ax, float ay, float az, float rad = 0.0f);

  bool isBoxIn(gamex::xVec3f * bmin, gamex::xVec3f * bmax);
  bool isBoxIn2(float ax, float ay, float az,  float aw, float ah,  float ad);




  void getMouseLine(float umx, float umy, gamex::xVec3f * retNear, gamex::xVec3f * retFar);


  void debRender(void);
  

  //a b  -- points of line you want to test
//p plane position
//n plane normal
//you get -999.0f if the line is parallel to the plane
//or the position on the line (so the coordinate is  a +(b-a)* ret  )
  //todo -- this should be static or somewhere else
  float getPlaneInter(gamex::xVec3f a, gamex::xVec3f b, gamex::xVec3f p, gamex::xVec3f n);
  
 void getMinMax(gamex::xVec3f * rmin, gamex::xVec3f * rmax);

};//classend


