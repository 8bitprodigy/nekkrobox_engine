
#pragma once

#include <vector>

//specflag for tris
// -1  ignore collision 
//what 16 was .. ??
#define SF_STICKY  2
#define SF_NOBUL  16  //does this still work?
#define SF_NODECAL  (1<<7) //128
//#define SF_UNLIT    256 //covered by surface //free flag
#define SF_GLASS    (1<<8)  //info for bullet
#define SF_NOLIGHT  (1<<9) //512 
#define SF_REMBULL (1<<10)
#define SF_LAVA    (1<<11)
#define SF_SLIDE   (1<<12)
#define SF_MUD     (1<<13)
#define SF_ICE     (1<<14)
#define SF_RAIL     (1<<15)
#define SF_SKYBULL  (1<<16)
#define SF_HARDSLIDE   (1<<17)  //no jump
#define SF_ENERGY     (1<<18)  //energy door


#include "../../gamex/xMath.h"
#include "xMdx4.h"
#include "xFrust.h"

class xTri;
typedef std::vector <xTri * > tdVecTri;

class xCutMan;
class xCutter;
class xColMesh;
class xQuadNode;
class xColRect;
class xColOb;

//~84byte per tri .. is that a lot?
class xTri
{
public:
  float x0, y0, z0;  
  float x1, y1, z1;  
  float x2, y2, z2;  
  float nx, ny, nz;
  float u0, v0, u1, v1, u2, v2;
 

  int test;  

  int spec;  // -1 is ignore 

  int grpid;
   
  //TODO -- this can be done anytime
  //bool bBackHit; //used for inside test // (todo -- shouldnt this be static .. or just  a return value)
  //reserve 3 bytes for padding?
//todo -- remove bBackhit and add option for 2sided surfaces (thru spec?)
  
public:
  xTri(void);
  void setValue(gamex::xVec3f * a, gamex::xVec3f * b, gamex::xVec3f * c);
  void setValue2(mVertx * a, mVertx * b, mVertx * c);
  void calcNormal(void);
  
  //0-1 point is on line
  //negative (-999) -- tri was not hit
  float lineTest(float ax, float ay, float az,    float bx, float by, float bz, float rad, bool bIgnoreBack=false);

  //returns squared distance from point to triangle
  float getDist(float wx, float wy, float wz, gamex::xVec3f * ret=0);

  //p is a 3D point on the triangle -- writes the resulting uv coordinats into the values pointed at
  void getUv(gamex::xVec3f p, float * ret_u, float * ret_v);

  void getBary(gamex::xVec3f p, float * ret_u, float * ret_v);

};//xtri



//quadtree was replaced with grid 
//in flash the quadtree was too slow because it didnt store the tris in leafs

class xQuadNode
{
public:
  xTri** vecTri;
  int numTri;
  int maxTri;

  float miny, maxy;
public:
  xQuadNode(void);
  ~xQuadNode(void);
  void clear(void);
  void extendVec(void);
  void addTri(xTri * a);


/*
public:
  tdVecTri vecTri; //ptr to tris
  int numTri;
  xTri ** vtri;
public:
  xQuadNode(void) { numTri = -1; vtri = 0; }
  ~xQuadNode(void) { clear(); }
  void clear(void) { if (vtri!=0) { delete [] vtri; } vtri = 0; numTri = -1; }
  */
};//xQuadNode


class xColRect
{
public:
  xTri * lastTri;
  bool bBackHit;
  int curTest;
  float cx, cy, cw, ch;
  int mw, mh;
  xQuadNode * vecNode; //array of xQuadNode (mw*mh)
  xQuadNode * topNode; //for ceiling

public:  
  xColRect(void);
  ~xColRect(void);
  void clear(void);
  void initQuad(float ax, float ay, float aw, float ah);

  //void bakeQuad(void); //set numtris

  bool addTriXZ(xTri * a);
  float lineTestXZ(gamex::xVec3f * start, gamex::xVec3f * end, float rad=1.0f,
    bool bIgnoreBack=true, int specIgnore = -1 , bool normHack = false );


  void getDecalMesh(xCutMan * cman, gamex::xVec3f smin, gamex::xVec3f smax, xMdx4 * mesh, gamex::xVec3f * norm = 0,
    int onlyGrp = -1, int noSpecFlag=0);

 //new -- in a box set spec for tris of grp
  void setSpec(float ax, float ay,  float aw, float ah, int grp, int spec);

 //new -- get closest tri to a point
  xTri * getClosest(gamex::xVec3f p, float rad, gamex::xVec3f * ret);
 // xTri * getClosestXZ(gamex::xVec3f p, float rad, gamex::xVec3f * ret, float dy);

  int getGroupInDist(gamex::xVec3f p, float rad, int maxret, int * ret);

  //obrot -- object rotation matrix float[16]
  bool closeMoveAdv(gamex::xVec3f p, float * obRot, gamex::xVec3f worldVel, float rad, float adot,  
    bool bIgnoreBack, int ymode, int ceilmode, float * vx, float * vy, float * vz);

  bool closeMove(gamex::xVec3f p, float rad, float adot,  
    bool bIgnoreBack, float * vx, float * vy, float * vz);

  gamex::xVec3f closePushXZ(gamex::xVec3f p, float rad);

};//xcolrect




class xColMesh
{
public:
  std::string name; //ext for saving

  tdVecTri vecTri; //real storage -- delete on clear
  xColRect rect; //make sure starting rect is big enough
  xTri * lastTri; //last triangle linetest hit
  bool bBackHit;

public:
  xColMesh(void);
  ~xColMesh(void);
  
//rem  ay is also az as grid is 2D
  void initRect(float ax, float ay, float aw, float ah, float cw = 128.0f, float ch = 128.0f);
  void addMesh(xMdx4 * mdx, int spec, int grpId,  int start=0, int end=-1);

  void initMesh(xMdx4 * mdx, int spec=0, int grpId=0);

  xTri * getClosest(gamex::xVec3f p, float rad, gamex::xVec3f * ret);
  xTri * getClosestXZ(gamex::xVec3f p, float rad, gamex::xVec3f * ret, float dy);

  int getGroupInDist(gamex::xVec3f p, float rad, int maxret, int * ret);

  void clear(void);
  float lineTest(gamex::xVec3f * start, gamex::xVec3f  * end, float rad = 1.0f, 
    bool bIgnoreBack = true, int specIgnore = -1 , bool normHack = false);


 

  void setGrp(int start, int num, int grp);
  void setSpec(int start, int num, int spec);

  void makeTwoSided(int start, int num); //hack

  //used for debugging
  void render(void);
  void renderNormCol(void);
  void uvRender(void);
 
};//xcolmesh




class xCutter
{
public:
  xTri ret1, ret2;
  gamex::xVec3f pos;
  gamex::xVec3f norm;
public:
  int cutTri(xTri * tri);
};//cutplane



class xCutMan
{
public:
  xCutter vecCut[6];  
public:
  void setBox(gamex::xVec3f smin, gamex::xVec3f smax);
  //void setBox2(float ax, float ay, float az, float size);

  void setFrust(xFrust * frust);
  
  void putTri(xTri * tri, xMdx4 * mesh);
  void getCut(xTri * tri, int d, xMdx4 * mesh);
  
};//cutman









