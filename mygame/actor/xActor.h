
#pragma once 

#include <vector>
#include <map>

#include "../../gamex/xMath.h"



class xColOb;
class xSkel;
class xMdx4;
struct xSaveInfo;
struct xCell;
struct xMultiGrid;




#define FR_NONE 0
#define FR_SHOOTABLE 1  // 1<<0
#define FR_TARGET 2   //1<<1
//4 // (1<<2)
//#define FR_TOUCH (1<<3)
//#define FR_INWATER (1<<3)
#define FR_PICKUP (1<<3) //8
#define FR_MOVER (1<<4)
//#define FR_PICKED (1<<5)  //notused in this game?
#define FR_NOTRAVEL (1<<5) //for mover  
#define FR_TRIGABLE (1<<6) 
#define FR_BLOCK (1<<7)
#define FR_NODECAL (1<<8)
#define FR_NOMOVE (1<<9)

//#define FR_TRIGABLE   (1<<19)
#define FR_BLOCKVIEW  (1<<20)



#define MATTER_NOHIT   -1 
#define MATTER_NONE     0 
#define MATTER_FLESH    1 
#define MATTER_LAVA     3
#define MATTER_WORLD    5  //hit the map (not mover, not actor)
#define MATTER_ICE      8 
#define MATTER_ROBOT    15 
#define MATTER_WOOD     20 
#define MATTER_GRATE    25 
#define MATTER_GLASS    30 
#define MATTER_ROCK     35 
#define MATTER_PLASTIC  40 
#define MATTER_VENT     45
#define MATTER_CRATE    45 //same as vent just different name
#define MATTER_BARREL   50 
#define MATTER_CRUNK    55  //little triangles fly away on hit
#define MATTER_PLAYER   69 
#define MATTER_PORTAL   99 

     //3 - additive
     //2 - transparent
     //1 - decal
     //0 - solid
#define DP_SOLID   0
#define DP_DECAL   1
#define DP_BLEND   2
#define DP_ADD     3
#define DP_WATER   6
#define DP_LIGHTDECAL   7


#define ST_BULLET 1
#define ST_ITEM 4
#define ST_DECO 8
#define ST_PORTAL -30

#define PASS_SOLID 0
#define PASS_PART  4


struct xHitInfo
{
  float t;
  int mesh, tri;
  float mscale;
  float u, v;
  gamex::xVec3f hitPos; //new -- only for bonetest
  gamex::xVec3f lastNorm; //new -- last normal
  int matter;
  bool normHack;

  xHitInfo(void)
  { t=0.0f; mesh=tri=0;u=v=0.0f; mscale=1.0f; matter=0; 
    normHack = false;
  }//ctor
};//hitinfo

class xActor
{
public:  xCell * cell;  int cellid; 
public:
  float cx, cy, cz;  float vx, vy, vz; float xrad, yrad, zrad;
  float hp; float armor;  
  int id;  int team;   int flags; int specType;
   int group; //group within team
  bool dead; bool visible; bool asleep; bool canJump;
  float ang;   
  int reload;  int fireTime;
  float dmg;  int dmgTime;   
  float gx, gy, gz;
  //todo -- rename to not clash with mouse mx my
  float nx, ny, nz, na;



  //int drawMir; 
  float drawOffy; 
  int drawPass;

  int skin;

  int targid, ownerid;
  //int parentid;
  //int boxid; //box actor is inside

  int onActorId; //actor id its standing on 
  int onMoverId; //mover id its standing on
  float crad; //collision radius 
  //float yheight; //height from ground

  //todo -- mgroup
  //monsters of the same group to not hurt each other
  int mgroup;

  //id of fireactor attached to this actor
  //0 not on fire  -1 cannot set on fire
  int onFireId;

//puppetry
  float walkFrame;
  float yaw; float pitch;
  float punchx, punchy, punchz;    

  //todo -- endframe, animspeed etc
   float curFrame;
   float startFrame, endFrame;
   float animSpeed;
   bool animDone;
   bool defeat; bool gibbed; 
   bool forceSamp;  //force multisample (for transparent)


   //int puppetId;  //or pupeteer id
  
  //special -- will be used later
  float scale; //check if saved
  

  //last gt it got trggered
  int lastTrig; //check if saved
  
  //used for world coordinates
  gamex::xVec3f pos; 
  gamex::xQuat ori; 

  int overWarp;
  int mtag; //wtf i use this for
  int cmd; int wait;
  int state;
  int wallhit;
  int matter; //wood stone etc
  float rgba[4];
  float rgbax[4]; //lightmap

  std::string wstr;
  std::string wname; 

  int wtag;
  int dtag; //destination tag

  //used for local coordinates
  gamex::xVec3f mpos;
  gamex::xQuat mori;

  int value; //generic value for triggers
public:
  //tells decals if whole actor is visible
  int rendState; //non saved -- 1 rendered 0 not 


public:
  xActor(void);
  virtual ~xActor(void) {}
  virtual void init(void) {}
  
  virtual void think(void) {}
  virtual void update(void) {}
  
  virtual void render(void);

  virtual void targHit(int aid, int agroup);
  virtual void advHit(float d, int aid, int mid);
  virtual void gotHit(float d);
  virtual void kill(void);
  virtual void onKilled(void) {  } 
  virtual void onRemove(void) {}
  
  // 3 update: framestart ->  update  -> frameend 
  virtual void frameStart(void) {}
  virtual void frameEnd(void) {}

  virtual void onMapStart(void) {}

//skel
  virtual bool lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh);
  virtual xSkel * getSkel(void) { return 0; }
  virtual xMdx4 * getMesh(void) { return 0; } 

//xcolob
  virtual void onLightMap(void) { } //lightmap changed
  virtual xColOb * getColob(void) { return 0; }
  //todo -- seperate getcolob for walker 
  virtual xColOb * getWalkColob(void) { return getColob(); }

  virtual void onPush(float ax, float ay, float az);
  //virtual void onBump(void) {}
  
  virtual void onBumpAdv(int aid) {}
  virtual void onStandAdv(int uid) {  }

  virtual void onImpAdv(int aid, xColOb * ob) {}

  virtual void onSmash(void) {}
  virtual void onDecal(void) {} //onWallHit actually

  //experimental -- player only (mover orientation)
  virtual void onYawPush(float yp) {}

  //experimental -- for mover only
  virtual void linkToActor(xActor * a) {} 

//command
  //virtual void goPos(float ax, float ay, float az, float qx, float qy, float qz, float qw) {}
  virtual void setAnim(std::string name) {}
  virtual void updateAnim(void) {}
  virtual void setAttId(int i, int aid) {}
//  virtual void setAnimWalk(float wstart, float wnum) {}
  virtual void setPos(float ax, float ay, float az) {}
  virtual void setPosFeet(float ax, float ay, float az) {} //axayaz is ground pos
  virtual void setOri(gamex::xQuat q) {}
  virtual void respawn(void) {}
  virtual void gotCmd(std::string str) {}
  //virtual int getState(std::string str) { return 0; } 

  virtual void setScale(float s) {}

  virtual void setPosDemo(float ax, float ay, float az) {}

//ext
  virtual void setGrav(float ax, float ay, float az) {}
//  virtual void setSkinExt(int skinid, int mid, int start, int num) {}  
  virtual void setFrameExt(int frame, float ax, float ay, float az, float qx, float qy, float qz, float qw) {}
  virtual void shadRender(void) {} 
  virtual void focusRender(void);
  virtual void handBounce(xActor * a);

  //boxmover only
  virtual void pushChunk(gamex::xVec3f & p) {}

//ext
  virtual void wakeUp(void) {}

//mgrid
  virtual void putInGridXZ(xMultiGrid * mgrid);
  virtual void takeOutOfGrid(void);
  virtual void checkColXZ(xMultiGrid * m);
  //virtual void putInGridXY(xMultiGrid * mgrid);
  //virtual void checkColXY(xMultiGrid * m);
  virtual bool handCol(xActor * a) { return false; }
  virtual bool isOverXYZ(xActor * a);
//ext
  virtual void checkMoverXZ(xMultiGrid * m);
  virtual bool handMover(xActor * a) { return false; }
  virtual void checkMover(void);

  virtual void gotImp(float ax, float ay, float az);

  virtual void putInGrid(void);
  virtual void checkCol(void);

  virtual gamex::xVec3f getFirePos(void) { return pos; }

  virtual gamex::xVec3f getRandVert(void) { return pos; }
  virtual void freezeBody(void) {}
  virtual void downSize(void) {}

  virtual bool isInside(float ax, float ay, float az);
  virtual float getHeightAt(float ax, float ay, float az) { return cy; }

  virtual void gotUsed(int uid) {}
  virtual void advUsed(int useHold) {}

  virtual void handBlock(xActor * a);

  virtual bool hasFlag(int f);
  virtual void remFlag(int f);

public:
  virtual void knockOut(void) {}

public:
  //saving
  virtual std::string getType(void);
  virtual void setExtra(xSaveInfo * xs) {}
 

};//xActor


typedef std::vector <xActor * > tdVecAct;
typedef std::map <int, xActor *> tdMapAct;

extern tdMapAct mapAct;

extern void clearAct(tdVecAct * vec);
extern void updateAct(tdVecAct * vec);
extern void renderAct(tdVecAct * vec, int pass = 0);
extern void debRenderAct(tdVecAct * vec);
extern void debRenderActXY(tdVecAct * vec, float sx, float sy);

extern void thinkAct(tdVecAct * vec, int t, int f = 30);

extern void frameStartAct(tdVecAct * vec);
extern void frameEndAct(tdVecAct * vec);

extern void mapStartAct(tdVecAct * vec);

extern void upAct(xActor * a, int n);


