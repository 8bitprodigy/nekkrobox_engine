
#pragma once 

#include "../../gamex/xMath.h"

#include "../mdx/xMdx4.h"
#include "../spr/xSprite.h"
#include "../spr/xPart.h"

#include <string>

#define BULK_NONE   0 
#define BULK_LINE   1 
#define BULK_MESH   2 
#define BULK_PART   3 
#define BULK_SPRITE 4

//todo -- dont render solid with this one?
#define B_BLEND_NONE     0
#define B_BLEND_ADD      1
#define B_BLEND_TRANSP   2


struct xBulk
{
  int bulkType;
  int sortCode;

  int blendType;
  
  int skin;
  float rgba[4];

  gamex::xVec3f wpos;
  gamex::xQuat  wori;
  float scale;

  float ang;
  float rad;
 
  xPart * part;

  xMdx4 * mesh;
  gamex::xVec3f * altVert; 
  int * altFace;
  int startIndex;
  int numIndex;
};//xbulk


extern  xBulk * addBulk(void);
extern  xBulk * addBulkLine(float ax, float ay, float az,  float bx, float by, float bz,  float r);
extern  xBulk * addBulkMesh(xMdx4 * mesh, float ax, float ay, float az, gamex::xQuat * ori, float scale);
extern  xBulk * addBulkSprite(float ax, float ay, float az, float r, float ang);

extern  void addBulkVecPart(xPart * vec, int num);


extern  void resetBulk(void);
extern  void sortBulk(void);
extern  void renderBulk(void);


