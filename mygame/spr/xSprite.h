#pragma once

#include <vector>
#include <string>


#define MAXSPR 8192



//also store skinw skinh
struct xSprite
{
  int skin;
  float u0,v0, u1,v1;
  float w, h;
  std::string name;
  float offx, offy; //offset
  float ow, oh; //original size
 // xSprite * next;
 // int last;
 // xSprite(void) { next = 0; last = 0; }
  xSprite(void);
};//xsprite


struct xSprite;

extern xSprite * getSpr(std::string wname);
extern xSprite * getSprite(std::string wname);
extern xSprite * getSprNull(std::string wname); //returns 0 if sprite not found

//add xms 
extern void addSprite(std::string fname, std::string skinname, int skinid, int filter=-1);

extern xSprite * makeSpr(std::string wname);

//add full texture as sprite
extern void addSingleSprite(std::string wname, std::string fname, int skinid, int filter, float aw=64.0f, float ah=64.0f);

extern void drawSpr(xSprite * xs, float ax, float ay);

extern void drawSprAdv(xSprite * xs, float ax, float ay, float ang=0.0f, float sx=1.0f, float sy=1.0f);

extern void drawSprDepth(xSprite * xs, float ax, float ay, float az, float ang=0.0f, float sx=1.0f, float sy=1.0f);


extern void drawSprRect(xSprite * xs, float ax, float ay, float aw, float ah);

extern void drawSprSize(xSprite * xs, float ax, float ay, float ang, float aw, float ah);


extern void drawImage(xSprite * xs, float ax, float ay);

extern void drawTiledPattern(xSprite * xs, int sx, int sy, int aw, int ah);

extern void drawTiledXAxis(xSprite * xs, int sx, int sy, int aw, int ah);



extern void drawCamSprRect(float * mat, xSprite * xs, float ax, float ay, float az, float aw, float ah, float ang);



//xanim



typedef std::vector <std::string> tdVecStr;
struct xAnim
{
  tdVecStr vecFrame;
  float speed;
  float repframe;
  std::string name;
  xAnim(void);
};//xanim



//add xma
void addAnim(std::string fname);



//frames:  "frame0,frame1,frame2,framex,frameetc"
xAnim * setAnim(std::string wname, std::string wframe, float speed=0.2f, float rep = 0.0f);

//e.g. puff0->puff4   puff puff 5 0
xAnim * setAnimx(std::string wname, std::string wframea, int numFrame, int startFrame=0, float speed=0.2f, float rep=0.0f);



xSprite * getAnimSpr(xAnim * a, float curFrame);

xAnim * getAnim(std::string wname);


xAnim * getAnim2(int i);
int getAnimSlot(std::string wname);

bool updateAnim(xAnim * a, float * curFrame, float sp = 1.0f);

std::string getAnimFrame(xAnim * a, float curFrame);

void setAnimFrame(xAnim * a, std::string strFrame);






















