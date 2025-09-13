
#pragma once

#include "../gamex/xMath.h"



extern float testSegmentAABB(gamex::xVec3f *v0, gamex::xVec3f *v1,  
 gamex::xVec3f *bmin, gamex::xVec3f * bmax, float rad);

extern bool pointObbTest(gamex::xVec3f * p, float rad,
 float scale, gamex::xVec3f * bpos, gamex::xQuat * bori, gamex::xVec3f  * bmin, gamex::xVec3f * bmax);

extern float lineObbTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad,
   float scale, gamex::xVec3f * bpos, gamex::xQuat * bori, gamex::xVec3f  * bmin, gamex::xVec3f * bmax);

extern void drawObb(float scale, gamex::xVec3f  bpos, gamex::xQuat bori, 
             gamex::xVec3f bmin, gamex::xVec3f  bmax);


extern gamex::xVec3f pointObbDist(gamex::xVec3f * p,  float scale, gamex::xVec3f * bpos, gamex::xQuat * bori);

