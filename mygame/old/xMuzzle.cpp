

#pragma once

#include "xMuzzle.h"

/*
struct xMuzzle
{
  gamex::xVec3f pos;
  gamex::xQuat ori;
  gamex::xVec3f scale;
  //int skin;
  float rgba[4];
};//xMuzzle
*/

#define MAXMUZZLE 1024
xMuzzle vecMuz[MAXMUZZLE];
int numMuz = 0;


void resetMuzzle(void)
{
  numMuz = 0;
}//resetmuzzle

xMuzzle * addMuzzle(gamex::xVec3f & pos, gamex::xQuat & ori)
{
  xMuzzle * a;
  a = &vecMuz[numMuz];
  numMuz += 1; if (numMuz >= MAXMUZZLE) { numMuz = MAXMUZZLE - 1; }
    a->pos = pos;
    a->ori = ori;
    a->rgba[0] = 1.0f;
    a->rgba[1] = 1.0f;
    a->rgba[2] = 1.0f;
    a->rgba[3] = 1.0f;
    a->scale = 1.0f;
  return a;
}//addmuzzle

void renderMuzzle(void)
{
  int i; xMuzzle * a;
  for (i=0;i<numMuz;i+=1)
  {    
        
 
  }//nexti  
}//rendermuzzle











