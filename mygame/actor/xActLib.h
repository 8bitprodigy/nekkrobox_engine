

#pragma once


#include "xActor.h"
#include "xMultiGrid.h"

extern xMultiGrid mgrid;
extern tdVecAct vecAct;
extern int curId;

extern void addAct(xActor * a);
extern xActor * getAct(int id);

extern float getAbs(float ax);
extern float getMag(float ax, float ay);
extern float getMag3(float ax, float ay, float az);
extern float getMagx(float ax, float ay);
extern float getMagx3(float ax, float ay, float az);
extern float angLerp(float a, float b, float d, float max);
extern float getAng(float ay, float ax);
extern float angDiff(float a, float b);
extern float getRectDist(xActor * a, xActor * b);
extern float getRectDist2(float ax, float ay, xActor * b);
extern float getPitch(float yaw, float ax, float ay, float az,
 float bx, float by, float bz);

//gettargxz
extern int getTargXZ(float ax, float ay, float az, float rad, int notId, int notTeam);

extern int getTargXY(float ax, float ay,  float rad, int notId, int notTeam, int noFlag);

extern xActor * getActLine(float ax, float ay, float az,       float bx, float by, float bz, float r, 
      int notId, int notOwner, int notTeam, int gotFlag,       xHitInfo * xh);

extern bool rayCast(float ax, float ay, float az, float bx, float by, float bz);
extern int getTargXZCast(float ax, float ay, float az, float rad, int notId, int notTeam, gamex::xQuat * ori);

extern int getCloseXZCast(float ax, float ay, float az, float rad, int notId, int notTeam, gamex::xQuat * ori);


struct xVecOpt
{ 
  int * vecOpt;
  int numOpt;
  int maxOpt;
  xVecOpt(void);
  ~xVecOpt(void);
  void clear(void);
  void setSize(int num);
  void incSize(int num);
  void addOpt(int id);
  void update(void);

  void remOpt(int id);
  void remFirst(void);
  void remAt(int i);

  void copyOpt(xVecOpt * a);
};//xvecopt


extern void resetActName(void);
extern xActor * getActByName(std::string name);
extern void setActName(std::string name, int id);

extern xActor * getActByTag(int tag, int flags, int notId);
extern xActor * getActByRandTag(int tag, int notId, int rnum);

extern void sendTagMsg(int tag, int notId, std::string msg);


struct xVecVert
{ 
public:
  gamex::xVec3f * vecVert;
  int numVert;
  int maxVert;
public:
  xVecVert(void);
  ~xVecVert(void);
  void clear(void);
  void setSize(int num);
  void incSize(int num);
  void addVert(int id);
  void update(void);
  void copyVert(xVecVert * a);
  
};//xvecVert

