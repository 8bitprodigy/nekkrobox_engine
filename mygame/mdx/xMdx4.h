#pragma once

#include <string>
#include <stdio.h>
#include <vector>
#include <algorithm>


#include "../../gamex/xMath.h"

#define  XMDX4_H

//32  bytes
struct mVertx
{
  gamex::xVec3f pos;
  float u, v;
  float u2, v2;
  int rgba;
};//mvert


struct xLumpMesh; //colob exclusive
class xSkel;
class xBoneAnim;
class xColMesh;
struct xAnimMesh;

//todo -- mdx3 compatbility loader?
//.. not much point i dont have meshes for it

//todo these four new helper functions are untested
extern void intToNorm(int rgba, gamex::xVec3f &out);
extern int normToInt(gamex::xVec3f &in);

//need float rgba[4] to work
extern unsigned int floatToRgba(float * rgba);
extern void rgbaToFloat(int rgba, float * out);

#define MAXMDXSURF 8
struct xMdxSurf
{
  int skin; int start; int num;
};//xmovskin


class xMdx4
{
public:
  int numFace;
  int numVert;
  
  float rad;
  gamex::xVec3f min;
  gamex::xVec3f max;
  gamex::xVec3f off;
  
  int * vecIndex;
  mVertx * vecVert;



  int drawFace; //number of faces to draw (used by renderer)

  unsigned int indexBuf;
  unsigned int vertBuf;
  
  float lastFrame;

  //ext
  std::string name; //used for loading
  xLumpMesh * mbox; //collision data a -- destroys in clear
  xColMesh * cmesh; //collision data b -- destroys in clear
  xColMesh * wcmesh; //collision data c -- destroys in clear
  int skin; //default skinid

  xSkel * skel;
  xBoneAnim * anim;
  xAnimMesh * aobj;
  //also store runframe0 and legflag here?


  //ext
    xMdxSurf vecSkin[MAXMDXSURF];
    int numSkin;

public:
   xMdx4(void);
  ~xMdx4(void);
 
 void clear(void);

 void loadFile(std::string fname); 
 int readMem(void * mem, int i);
 void saveFile(std::string fname);
 void writeFile(FILE * file);
 
 
 void render(bool bColor = false); //debug render


 void initEmpty(int num); //empty mesh with num faces (3 vert per face)
 void initEmpty2(int numf, int numv); //doesnt set faces
 void decalClean(int numf, int numv); //set new number of faces and verts
 void initBox(float scale = 1.0f);
 void initPlaneXZ(float scale = 1.0f, float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);
 void initPlaneXY(float scale = 1.0f, float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);

 void initCylinder(float r, float h);
 
  void calcMinMax(int maxv=-1);


 void setSubMesh(xMdx4 * base, int start, int num);

 //warning: a copy is a deepcopy, doesnt have vbo by default (even if the copied has)
 void copyMesh(xMdx4 * mesh); 

 void uniScale(float s);

 void moveMesh(float mx, float my, float mz);
 void scaleMesh(float sx, float sy, float sz);
 void transMesh(float * mat);

 void flipMesh(void);
 
 //important: stores normal in v2 
 void calcNormal(void);

 void getAvgRgba(float * out);

// void calcNormalFlat(void);

 //new -- for debug
  int getByteSize(void);


 void planeUvXZ(float cx, float cz, float rad, int maxv=-1);

 void planarUvXZ(gamex::xVec3f smin, gamex::xVec3f smax, int maxv);

 void projectUv(float cx,float cy,float cz, 
   float ux, float uy, float uz,  float sx, float sy, float sz,  
   float urad, float srad, int maxv);
 

  void perspUv(float * m, int maxv, gamex::xVec3f cp);

  void fakePhongUv(float cx, float cy, float cz, float rad, int maxv, gamex::xVec3f * vcrgb, float va);



 void scaleUV(float sx, float sy);
 void moveUV(float mx, float my);
 

 bool hasVbo(void);
 void clearVbo(void);
 void makeVbo(void);
 void renderVbo(void);
 void updateVboVertex(void);

 //ext
  void setSkinExt(int skinid, int mid, int start, int num);


};//classend