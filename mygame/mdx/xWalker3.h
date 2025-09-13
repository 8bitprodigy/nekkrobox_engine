

#pragma once 

//new walker class
#include "../../gamex/xMath.h"
#include "xMdx4.h"
#include "xColOb.h"


#define WHIT_ZMIN    1
#define WHIT_ZPOS    2
#define WHIT_XMIN    4
#define WHIT_XPOS    8
#define WHIT_YMIN    16
#define WHIT_YPOS    32
#define WHIT_STUCK   64





class xWalker3
{
public:
  gamex::xVec3f pos;
  gamex::xVec3f nuPos;
  float vx, vy, vz;
  float rad, feetRad;
  float fh, ch; //floor ceil height
  int whit;
  gamex::xVec3f groundNorm;
  
public:
  xWalker3(void) ;
  
   void resetBox(void);
  
   void slideMove(xColOb * colob, bool isMover);
   
  
    void doMove(xColOb * colob);


};//walker3