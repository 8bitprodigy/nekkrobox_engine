

#pragma once

//diy single surface particles
#include "../../gamex/xMath.h"
#include "../spr/xSprite.h"

extern int wireChunkDraw;

#define CSPEC_SPARK    1   //long particle based on velocity
#define CSPEC_OLDSPARK 2   //long particle older method
#define CSPEC_FLAT     3   //xz particle
#define CSPEC_SPLASH   4   //check for water zone
#define CSPEC_BEAM     7   //1 frame alive beam between points
#define CSPEC_BUBBLE   50  //bubble animation on width and height
#define CSPEC_BIGSMOKE 100  //hide if close to camera



#define XCHUNK_H

struct xChunk
{
  float hp;
  gamex::xVec3f pos;
  gamex::xVec3f vel;
  float dec; //deccelration 1.0f = dont change vel
  float gy; //gravity accel 
    float adot; //bounce back 
  float size; //drawsize
   float length; //drawlength(new) check if saved
  float rad;  //collision size
  float ang; //drawing angle
    float spin; 
    float alpha; //multiply overall alpha
    float fally; 
  float rgba[4]; 
  float grow;
   float antigrow; //added to grow every frame
  float fade;
  float ox, oy; // sprite offset  
  float ow, oh; // orig sprite size   
  gamex::xVec3f vert[4]; //for triangles (futureproofing)
  float uv[8]; //for sprites u,v,u,v..

  int spec;
  int moveSpec;
  int curAnim;
 // int hackAnim; //water hack -- unused for now
  float curFrame; 
  float animSpeed;

  int boxId; //moved by this box mover 
 // int ownerid; //owned by actor with this id

  int sortCode; //not saved

};//xchunk


struct xChunkFrame
{
 float u0,v0, u1,v1;
 float ox,oy;
 float ow,oh;
};//xchunkframe

struct xAnim;

struct xChunkAnim
{
  xChunkFrame * vecFrame;
  int numFrame;

  xChunkAnim(void);
  ~xChunkAnim(void);
  void clear(void);
  void initFromAnim(xAnim * m);
};//xchunkanim


#define MAXCHUNKFRAME 32
#define MAXCHUNKANIM 32

extern xChunkAnim * getChunkAnim(int i);
extern void setChunkAnim(int i, xAnim * m);


extern void setChunkSpr(xChunk * a, xSprite * xs);


//max chunk added this frame
//used by boxmovers
//#define MAXCHUNKADDED 256
//increased as deco triangle explo might use it 
#define MAXCHUNKADDED 2048
struct xChunkList
{
  xChunk * vecChunk[MAXCHUNKADDED];
  int it;

  void reset(void);
  void addChunk(xChunk * a);
};//chunklist

extern xChunkList chunkList; //not saved





struct xVecChunk
{
public:
  xChunk * vecChunk;
  int maxChunk;
  int numChunk;
  int it;
  int skin; //used in loadframe to get sprite skin
public:
  //animation module
  //not saved -- fill it up on load
  xChunkFrame vecFrame[MAXCHUNKFRAME];
  float numFrame;

public:
  xVecChunk(void);
  xVecChunk(int num);
  ~xVecChunk(void);
  void clear(void);
  void init(int num);
  
    void loadFrame(xAnim * anim);

  xChunk * addChunk(void);
  xChunk * addChunkSpr(xSprite * xs);

  void reset(void);
  
  void renderChunk(void);
  void updateChunk(float dp, float grav);
  
  void updatePart(float grav);
  void updatePartAnim(float grav);

  void updateSplatAnim(float grav);

  //todo -- sortchunk, drawsortedchunk

  //special -- for chunks where the rendering order matters
  void fakeSortChunk(void); 
  void sortChunk(void);
  void drawSortedChunk(void); //only use once per frame


  void renderChunkSpark(void); //elongated particles

  void debRender(void);

  //special -- rendering triangles
  void renderTri(void);

};//xvecchunk


