
#pragma once

#include "../../gamex/xMath.h"

#define MAXPART 1024
//#define MAXPART 2048




struct xSprite;
struct xAnim;

//todo -- xpart to use xanim regardless

struct xPart
{
  float cx, cy, cz;
  float vx, vy, vz;
  float dx, dy, dz; //local pos
  float ang; 
  float hp;
  float rgba[4];
  int drawMir;

  xSprite * spr;

  xAnim * anim;
  float animSpeed;
  float frame;
  float maxFrame;

  float gy;
  float fally;
  float scale;
  float sp2_size;  //only for spec2
  float sp2_length; //only for spec2

  int blend; //0 -- add   1 -- blend

  int spec;
    float fade;
    float grow;
    float spin;

    int parentAct; //todo;; not saved yet

   // bool mirv;

  xPart(void) { hp=-1; anim=0; spr =0; drawMir = 0; spec =0;   }
};//xpart


extern void drawPart(xPart * a, float * mat);


class xPartMan
{
  public:
    xPart vecPart[MAXPART];
    int it;
    int numPart; //parts alive
  public:
    xPartMan(void);
    
  void reset(void);
  
  void update(void);
  void render(float * mat, gamex::xVec3f cpos, int blend);

  xPart * addPartx(xAnim * anim,  float ax, float ay, float az, 
   float vx, float vy, float vz, float hp=100.0f);
  
  xPart * addPartSprx(xSprite * spr,  float ax, float ay, float az, 
   float vx, float vy, float vz, float hp=100.0f);


 
  
};//xpartman



extern xPartMan wpart;






