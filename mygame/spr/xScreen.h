
#pragma once 

#include "../../gamex/xMath.h"

#include <string>

class xAdvFont;

class xScreen
{
public:
  gamex::xVec3f pos;
  gamex::xQuat ori;
  float screenw, screenh;
  float scalex, scaley;

  float ratx, raty;

  gamex::xVec3f hitPos;
  bool bHit;

public:
  xScreen(void);
  ~xScreen(void);

//drawn in screen coordinates
//need to disable depth test, enable blending etc to draw layers
  void drawRect(float ax, float ay, float aw, float ah, float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);

  void drawSpr(xSprite * spr, float ax, float ay, float scale = 1.0f);
  void drawSprRot(xSprite * spr, float ax, float ay, float ang = 1.0f, float scale = 1.0f);

//setskin to font skin before using
  void writeStr(xAdvFont * font, float cx, float cy, std::string str, float size=8.0f, int maxchar=-1);
  
  bool lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, float * t);

};//xscreen




