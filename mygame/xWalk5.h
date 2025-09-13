

#pragma once

#include "../gamex/xMath.h"

class xColOb;


extern gamex::xQuat quatToVec(gamex::xVec3f v1, gamex::xVec3f v2);
extern int gatherColob(float ax, float ay, float az, float r);
extern xColOb * lineVecTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad,
                 bool bIgnoreBack, int specIgnore, bool normHack, int ignoreid);
extern bool inVecTest(gamex::xVec3f & v);

struct xWalk5
{

  gamex::xQuat drawOri;
  gamex::xVec3f drawPos;

  gamex::xQuat ori;
  //gamex::xVec3f fallNorm; replaced with default y -1.0f

  gamex::xVec3f pos;  
  gamex::xVec3f nuPos;
  
  //gamex::xVec3f prevPos;

  

  float standHeight;
  float crouchHeight;
  float rad;
  float feetRad;

  //extra clamp height for short actors
  float clampExtra; 

  //1.0f scale
  float base_standHeight;
  float base_crouchHeight;
  float base_rad;
  float base_feetRad;


  float height;

  float miny, maxy;
  
  int maxMove;


  float vx,vy,vz;
  
  
  int holdCrouch; //counter for crouch
  //bool holdCrouch; //key for crouch is held
  bool onGround;
  bool clampGround; //clamp to ground
  bool autoCrouch; //autocrouch in small areas
  bool wallHit;
  bool skyHit; //hit sky wall

  int onSlide; //last slide gt // todo -- check if saved
  int slideTime; 

  bool canJump; //todo -- check if saved

  bool useVator; //set true for player
  bool useDoor; //check if saved 
  bool smashDeco; //check if saved

  int onMoverId; //mover id its standing on 

  float adot; //bounciness  1.0 slide 2.0 bounce

  int groundTime;
  float groundPosY; //non saved -- helper -- store ground y found

  //new 
  int ownerid; //check if saved
  int groundSpec; //check if saved  // surface flag of triangle touched by feet

  //new
  int ymode; //0 normal (sphere)    1 no crouch     2 xz only (cylinder)

  int ceilmode; //0 normal (sphere)  1 fpsmove (hit head on ceiling)

  //new 
  float slideSpeed; // for sliding down too steep slopes
public:
  int fallCount; //extra counter for falling form edges (only used by beast) (make sure its saved)


  //todo -- only used for 1 frame -- should it be saved?
  float slopeValue; //store last triangley normal Y
  gamex::xVec3f slopeNorm; //store last triangley normal Y

public:
//temp
  xColOb * ob; 

  xColOb * lastHitOb; //used to check last wall hit


  //todo -- add a pure spheremove update
public: 
  xWalk5(void);

  void updateDraw(void);
  void update(void);

  //todo -- need better name for these
  void fall(float ms); //fall on fallNorm dir * ms   // e.g. 0.2f
  void decel(float ms); //decelrate on fallNorm plane //eg. 0.06f  vx = vx - ms;

  bool isCrouch(void); //is actually crouched down

  void warpPos(float ax, float ay, float az);

  //dont move faster than radius
  void limitSpeed(void);

  bool hasGroundFlag(int f);
public:
  xColOb * ceilTest(float h);

public:
  bool move(void); //internal  use only
  //void bounceMove(void);
 // void slideMove(void);
  void ballMove(void); //internal  use only

public:
  void ballUpdate(void);

public:
  void setSize(float crad, float frad,  float sheight, float cheight);
  void setScale(float s);

 
public:
  bool edgeTest(float ang);

};//xWalk5

