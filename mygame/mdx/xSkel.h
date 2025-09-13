#pragma once

#include <string>

#include "../../gamex/xMath.h"
#include "xMdx4.h"
//#include "xColMesh.h"

#define XSKEL_H

/*
struct xSkVert
{
  gamex::xVec3f pos;
  int numbone;
  int bone[4];
  float weight[4];
};//skvert
*/

//new format also stores normal 
struct xSkVert
{
  gamex::xVec3f pos;
  gamex::xVec3f norm;
  int numbone;
  int bone[4];
  float weight[4];
};//skvert

class xBone
{
public: 
  gamex::xVec3f pos;  gamex::xQuat ori; //local
  gamex::xVec3f wpos;  gamex::xQuat wori; //world

  //gamex::xVec3f scale; 
  gamex::xVec3f scale; gamex::xVec3f wscale;
//  float scale;  float wscale;

  gamex::xVec3f skinPos;  gamex::xQuat skinOri; //frame 0

  gamex::xMat transMat;
  gamex::xMat skinMat;  gamex::xMat vertMat; //used to transform matrices


  gamex::xVec3f min, max; //local min max of obb

  //checkifsaved
  gamex::xVec3f vel; //velocity for breakable ones and particles

  int parent;  
  int id;  
  int depth; 
  
  float hp; //new
  float dmgFactor; //dmg to be done 1.0f is 100%
  int spec;
  int matter; //todo -- save?

  //todo -- set these by the exporter?
  int flag; //flag for animation

public:
  int dmgTime; //only for debug //not saved
 
  //xColMesh * colMesh; //ptr only
public:
  xBone(void);
  
  void makeSkinMat(gamex::xVec3f &p, gamex::xQuat &o);
  //float lineTest(gamex::xVec3f * va, gamex::xVec3f * vb, float r);
  void getLocalPos(float ax, float ay, float az, gamex::xVec3f * ret);

};//xbone


class xSkel
{
public:
  gamex::xVec3f pos; 
  gamex::xQuat ori;
  gamex::xVec3f scale;
//  float scale;

  gamex::xMat baseMat;

  int numBone;  int numVert;

  xBone * vecBone;  xSkVert * vecVert; 

  gamex::xVec3f min, max;
  float rad; //check if saved (minimum size for min max)
  

  bool bRigid; //checked on load if skeleton is rigid (1bone per vertex)
  bool bCopied; //for copied xSkel vecVert is a pointer and not freed when skel is deleted
public:
  xSkel(void);
  ~xSkel(void);

  void clear(void);
  void update(void);


  xBone * getBone(int i);

  //note -- so far the animation is rigid (only 1 bone per vertex)
  void applySkinMesh(xMdx4 * mesh, int numv);
  void applySkin(gamex::xVec3f * vec, int num);
  void applyNorm(gamex::xVec3f * vec, int num);

  //q2 style wobbly vertex anim
  void applySkinWobbly(gamex::xVec3f * vec, int num);
//  void applyNorm(gamex::xVec3f * vecNorm, gamex::xVec3f * vecOut, int num);

  void copySkel(xSkel * skel, bool deepCopy=true);
  void loadFile(std::string fname);

  void readMem(void * mem,int i, int memsize);


  void applyScale(float s);
 void saveFile(std::string fname);

   void convertToRigid(void);

public:
   void setBoneFlag(int num, int * vec, int flag);

public:
  void debRender(void);
  void debBone(int i); //only render bone at index

};//xskel



struct xBoneFrame
{
  gamex::xVec3f pos;  gamex::xQuat ori;
  gamex::xVec3f scale; //reserved for size, not used for now
};//xboneframe


//todo -- store name in anim(?)
class xBoneAnim
{
public:
  std::string name;
  int numBone;  int numFrame;
  xBoneFrame * vecFrame;
  //yet new flaglock -- only apply to those that pass the flag
  int animFlag;
//  int flagLock; //dont apply frame for bones locked by bit
//  int revLock;
public:
  xBoneAnim(void);
  ~xBoneAnim(void);

  void clear(void);
  
  void applyFrame(int frame, xSkel * skel);
  void applyFrame2(float frame, xSkel * skel);  //use this for smooth animation

  void blendFrame(float frame, xSkel * skel, float t);  //use after applyframe

  void loadFile(std::string fname);
  void readAnim(FILE * file);

  void loadMem(void * mem, int i, int memsize);
  void readMem(void * mem, int i, int memsize);

  void applyScale(float s);

  void resetLock(void);



};//xboneanim


