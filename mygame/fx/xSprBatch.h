

#pragma once


#include "../spr/xSprite.h"
#include "../spr/xPart.h"

//this one is used to batch additive sprites now 
//where the order also doesnt matter 

//batching (alpha tested) sprites by skin id used 
//only useful for pixelly games where due to alpha testing
//the drawing order doesnt matter 

struct xSprBatch
{
  float cx,cy,cz;
  float cw, ch;
  float ang;
  float scale;
  xSprite * xs;
  float rgba[4];
  int skin; //sorting
};//xsbatch

extern void resetSprBatch(void);
extern xSprBatch * addSprBatch(xSprite * xs, float ax, float ay, float az);
extern void addPartBatch(xPartMan * pman);
extern void renderSprBatch(float * mat);



