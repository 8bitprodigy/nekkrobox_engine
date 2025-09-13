

#pragma once

#include "../mdx/xMeshLib.h"

struct xBeamBatch
{
  gamex::xVec3f p0,p1,p2;  //bezier 3 points
  gamex::xVec3f * vec; //predefined points;
  float vec_t; //0.0f - 1.0f -- path between points
  float size;   //base size 
  float sine_size;  //sine pump
  float sine_phase;  //sine angle
  float sine_ratio; 
  float rand_pow;   //dont remember
  float base_u; //starting texture u
  float uv_ratio; //1.0f  -- line is single uv (num-1 for all stripes)
  int num;  //number of parts (num-1 stripes, need 2 for a single straight laser)
  int seed; //random seed
  int skin;   //texture id
  float rgba[4];  //color
  bool fadeStart;
  bool fadeEnd;
  bool autoNoise; //ignore p1, generate noise based on num
  //nah add manually just xb = addBatch(); *xb = *prevBatch;
//  bool whiteStreak; //draw a full white one in the middle (for monochrome texture)
};//xsolid


extern void resetBeamBatch(void);
extern xBeamBatch * addBeamBatch(void);
extern void renderBeamBatch(void);
