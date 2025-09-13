

#pragma once


#include "xSurf.h"
#include "xZone.h"
#include "xVis.h"
#include "xRaw.h"
#include "xSurfSkin.h"
#include "xBox.h"
#include "xLightGrid.h"
#include "xPath.h"

extern xFrust wfrust;

xRaw rawLmap;
int skinLight = 16;
int showSky = 1;

xMdx4 wmap;
xColMesh wcol;
xColOb wob;

xVecMdx4 vecMover;
xVecPath vecPath;

xBoxGrid waterGrid;

xLightGrid wlight;

#include "xMap_getlmaprgba.h"

extern void drawMap(void);
extern void loadMap(void);

//draw all viszones
extern void debDrawVis(void);

//is inside aabb of map
extern bool isInsideMap(float ax, float ay, float az);

extern float getWaterHeightAt(float ax, float ay, float az);
extern bool isWaterAt(float ax, float ay, float az);
extern bool isWaterAt3(float ax, float ay, float az, float * rgba=0, int * spec=0);
extern bool isVisible(float ax, float ay, float az, float r);
extern bool isLineVisible(float ax, float ay, float az,
                   float bx, float by, float bz,
                   float r);

xBox * getWaterBoxAt(float ax, float az)
{ return waterGrid.getBoxAt5(ax,az); }


extern gamex::xVec3f camPos;
extern gamex::xQuat camOri;
extern float sprMat[16];

//for infinite columns e.g. shadow on ground
//still need ay to see if we are in a visible sector at least
bool isVisXZ(float ax, float ay, float az, float r)
{
  if (inVisRad(ax,ay,az, r)==false) { return false; }

  //we could just use sprmat for these?

//  float dot = (camOri.getFrontX()*(camPos.x-ax)) + (camOri.getFrontZ()*(camPos.z-az));
  float dot = (-sprMat[8]*(camPos.x-ax)) + (-sprMat[10]*(camPos.z-az));
  // printf("dot %0.2f \n", dot );

//   printf("sprmat [%0.2f][%0.2f][%0.2f] \n", sprMat[0], sprMat[1], sprMat[2]);
 //  printf("sprmat [%0.2f][%0.2f][%0.2f] \n", sprMat[8], sprMat[9], sprMat[10]);
 //  printf("camfrt [%0.2f][%0.2f][%0.2f] \n", camOri.getFrontX(), camOri.getFrontY(), camOri.getFrontZ() );

   return dot < 0.0f;

  //i just keep missing something
  /*
  //so need to either dot prod to ax-az to campos xz
  //or get angle to camera and compare it to camera yaw?
  float ta; float tb;
   ta = getAng(camPos.z-ax, camPos.x-ax);
   tb = getAng(-camOri.getFrontZ(), -camOri.getFrontX()); //cache this?
  printf("angdiff  %0.2f  %0.2f    %0.2f \n", ta, tb, angDiff(ta,tb) );
   ta = angDiff(ta, tb);
   ta = ta < 0 ? -ta : ta;
  return  ta < 1.57f; //using full 180 deg now
  */
}///isvis

bool isVisible(float ax, float ay, float az, float r)
{
  if (inVisRad(ax,ay,az, r)==false) { return false; }
  return wfrust.isPointIn2(ax,ay,az, r);
}//isvis

bool isVisible3(gamex::xVec3f * bmin, gamex::xVec3f * bmax)
{
 // return inVisRad3(bmin, bmax);
  if (inVisRad3(bmin, bmax)==false) { return false; }
  return wfrust.isBoxIn(bmin, bmax); //doesnt seem to work right
}//isvis


bool isLineVisible(float ax, float ay, float az,
                   float bx, float by, float bz,
                   float r)
{
  gamex::xVec3f v0, v1;
  v0.x = ax < bx ? ax : bx;
  v0.y = ay < by ? ay : by;
  v0.z = az < bz ? az : bz;
  v1.x = ax > bx ? ax : bx;
  v1.y = ay > by ? ay : by;
  v1.z = az > bz ? az : bz;
  v0 -= r; v1 += r;
  if (inVisRad3(&v0, &v1)==false) { return false; }
  return wfrust.isBoxIn(&v0, &v1);
}//isvis

bool isWaterAt(float ax, float ay, float az)
{
  return waterGrid.getBoxAt(ax,ay,az) != 0;
}//iswater


// 0 water  1  top water     3 no gravity zone
int getZoneSpecAt(float ax, float ay, float az)
{
  xBox * a;
  a = waterGrid.getBoxAt(ax,ay,az);
  if (a == 0) { return -1; }
  return a->spec;
}//getzonespecat


bool isTopWaterAt(float ax, float ay, float az)
{
  xBox * a;
  a = waterGrid.getBoxAt(ax,ay,az);
  if (a == 0) { return false; }
  return (a->spec == 1);
}//iswater

float getWaterLineTest(float x0, float y0, float z0, float x1, float y1, float z1)
{ return waterGrid.getRayCast(x0,y0,z0, x1,y1,z1); }


bool isWaterAt3(float ax, float ay, float az, float * rgba, int * spec)
{
  xBox * a;
  a = waterGrid.getBoxAt(ax,ay,az);

  if (a!=0) 
  {
   if (rgba!=0)
   { 
    rgba[0] = a->rgba[0];
    rgba[1] = a->rgba[1];
    rgba[2] = a->rgba[2];
    rgba[3] = a->rgba[3];
   }
  if (spec != 0) { *spec = a->spec;  }
  }//endif


  return a!=0;
}//iswater


float getWaterHeightAt(float ax, float ay, float az)
{
  xBox * a;
  a = waterGrid.getHighestBoxAt(ax,ay,az);
  if(a==0){ return 16384.0f; }
  return a->cy + a->ch;
}//getwaterh


bool isInsideMap(float ax, float ay, float az)
{
  if (ax < wmap.min.x) { return false; }
  if (ax > wmap.max.x) { return false; }
  if (ay < wmap.min.y) { return false; }
  if (ay > wmap.max.y) { return false; }
  if (az < wmap.min.z) { return false; }
  if (az > wmap.max.z) { return false; }

  return true;
}//isinsidemap


extern std::string dataDir;

std::string mapDir = "none";

extern void resetMesh(void);
extern xMdx4 * requestMesh(std::string meshName);

extern void loadSky(void);

#include "xMap_loadmap.h"

void debDrawVis(void)
{
  int i; xVis * a;
  glColor4f(1,1,1,1);
  for (i=0;i<numOver;i+=1)
  { a = vecOver[i]; xDraw::drawCube(a->cx,a->cy,a->cz,a->cw,a->ch,a->cd); }
  glColor4f(1,0,0,1);
  for (i=0;i<numVis;i+=1)
  { a= &vecVis[i];  xDraw::drawCube(a->cx,a->cy,a->cz,a->cw,a->ch,a->cd);}
}//debdrawvis

#include "xMap_drawmap.h"



     

     