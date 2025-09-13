

#pragma once


extern int gatherColobExt(float ax, float ay, float az, float r, int noFlag);

extern gamex::xVec3f quickTest(float ax, float ay, float az, float bx, float by, float bz);
extern gamex::xVec3f mapTest(float ax, float ay, float az, float bx, float by, float bz);
extern bool wallTest(float ax, float ay, float az, float bx, float by, float bz, float r);

extern void enableLight(void);
extern void disableLight(void);

extern void enableAdvLight(gamex::xVec3f pos);
extern void enableAdvLight3(gamex::xVec3f pos, xLightData * xd);
extern void disableAdvLight(void);

void getBloodColor(xActor * aptr, float * rgba);
void makeBlood(xActor * aptr, gamex::xVec3f p);

void waterFx(float ax, float ay, float az);

extern void enableBeastLight(void);
extern void setLightDiffuse(float rc, float gc, float bc);
extern void setLightSpec(float rc, float gc, float bc);

extern void nextMap(void);

extern void addHudMsg(std::string str);

extern void addShadow(int aid, float ax, float ay, float az, 
               float rad = 8.0f, float srad = 256.0f, int spec=0, float alpha = 1.0f, float height = 1.0f);
               //float rad, float srad, int spec, float alpha, float height);

extern float waterWarp;
//extern void warpFx(float ax, float ay, float az);

#define MAXTRAIL 1024
static xDynMesh trailMesh(MAXTRAIL*6, MAXTRAIL*4);

#include "xBoneTest.h"


void clampAct(xActor * a)
{
  gamex::xVec3f v0, v1;
  v0 = a->pos;
  v1 = v0; v1.y -= 2048;
  wob.lineTest(&v0, &v1, 8.0f, true, -1, false);
  if (wob.bHit)
  {
    a->pos = wob.colPos;
  }//endif

}//clampact


//chunk fx 
extern void addBubble(float ax, float ay, float az);
extern void feetSplashFx(float ax, float ay, float az);
extern void bigSplashFx(float ax, float ay, float az);
extern xChunk * smallBloodFx(gamex::xVec3f p);
extern void secCamExplo(gamex::xVec3f p);
extern void rocketTrailFx(gamex::xVec3f p);
extern void  grenadeTrailFx(gamex::xVec3f p);
extern void rocketExploFx(gamex::xVec3f p, gamex::xVec3f norm);
extern void makeCrunk(xActor * aptr, gamex::xVec3f p);
extern void teleFx(gamex::xVec3f p);
extern void bloodSplash(xActor * aptr, gamex::xVec3f p);
extern void smallBloodSplash(xActor * aptr, gamex::xVec3f p);
extern void  grenadeTrailFxAdv(gamex::xVec3f p, gamex::xVec3f rgb, float r);

//helper
extern xActor * addItem(std::string type, gamex::xVec3f p);
extern xActor * addEnemy(std::string type, gamex::xVec3f p);

#include "wactor/wxactor_include.h"

#include "xactor/xactor_include.h"

#include "xitem/xitem_include.h"


#include "xbull/xbull_include.h"

#include "xbeast/xbeast_include.h"


#include "xgame/actor_xFpsMove.h"

#include "xmover/xmover_include.h"


#include "fx_barrel.h"
#include "fx_blood.h"
#include "fx_water.h"
#include "fx_teleport.h"
#include "fx_rocket.h"
#include "fx_seccam.h"


inline static void setActPos(xActor * a, xZone * xz)
{
  a->wname = xz->name; //is this used for anything?
  a->wtag = xz->wtag;
  a->dtag = xz->dtag;
  a->cx = xz->pos.x;
  a->cy = xz->pos.y;
  a->cz = xz->pos.z;
  a->pos = xz->pos;
  a->ori = xz->ori;    

  a->value = xz->value;

  //todo use define
  if ((xz->skill & 128) == 0)
  { a->state = 501; }

}//setactpos


#include "mygame_loadactor_actdeco.h"
#include "mygame_loadactor_mover.h"
#include "mygame_loadactor_screen.h"
#include "mygame_loadactor_sharedeco.h"
#include "mygame_loadactor_zone.h"



xActor * addItem(std::string type, gamex::xVec3f p)
{
  xActor * a;
  
  a = new xItem();
    a->wstr = type;
    a->cx = p.x;
    a->cy = p.y;
    a->cz = p.z;
    a->cy -= a->yrad;
  addAct(a);

  return a;
}//additem


xActor * addEnemy(std::string type, gamex::xVec3f p)
{
  xActor * a;

  if (type == "slime")
  { a = new xSlime(); }
  else {a = new xActor(); }
    a->cx = p.x;
    a->cy = p.y;
    a->cz = p.z;
   // a->cy -= a->yrad;
  addAct(a);
  a->gotCmd("wakeup");

  return a;
}//addenemy



xActor * createPlayerAt(float ax, float ay, float az)
{
  //only test for player at start
  //rem: dont start maps on movers 
  gamex::xVec3f p;
//  p = quickTest(ax,ay,az, ax,ay-128,az);
  p = mapTest(ax,ay,az, ax,ay-128,az);
//  printf("ay p.y %0.2f %0.2f \n", ay, p.y);
  if (wob.bHit) { ay = p.y + 144.0f; } //hack on hack


  xActor * a;
  a = getAct(playerId);
  if (a==0)
  //{ a = new xThirdMove();   a->cx = ax; a->cy=ay; a->cz=az;   addAct(a); showGun = 0; }
  //{ a = new xCamMove();   a->cx = ax; a->cy=ay; a->cz=az;   addAct(a); showGun = 0; }
  { a = new xFpsMove();   a->cx = ax; a->cy=ay; a->cz=az;   addAct(a); showGun = 1; }
  a->setPos(ax,ay,az);
    playerId = a->id;
    playerStart.setValue(a->cx, a->cy, a->cz);
    setActName("player", a->id);

  return a;
}//createplayerat

void loadActor(xZone * xz)
{
  xActor * a;

// if (xz->spec == "monster" || xz->spec == "invade" || xz->spec == "actor")  
// { if (loadActor_Monst(xz)) { return; } }

 if (xz->spec == "mover")  { loadActor_Mover(xz);  return;}
 if (xz->spec == "screen") { loadActor_Screen(xz); return; }
 if (xz->spec == "zone")   { loadActor_Zone(xz);  return; }
 if (xz->spec == "actdeco")  { loadActor_ActDeco(xz); return; }
 if (xz->spec == "sharedeco")  { loadActor_ShareDeco(xz); return; }

 if (xz->spec == "light") { wlight.addLight(xz->pos,xz->rgb,xz->rad); return; }


  if (xz->type == "start" )
  { 
    if (playerId<=0) { a = createPlayerAt(xz->pos.x, xz->pos.y, xz->pos.z); a->setOri( xz->ori ); return; }
  }

  if (xz->type == "fakestart" &&  mapName.find("preview")!=-1 )
  { a = createPlayerAt(xz->pos.x, xz->pos.y, xz->pos.z); a->setOri( xz->ori ); return; }



//  if (xz->spec == "item")   
 // { a = new xItem(); a->wstr = xz->type;   setActPos(a, xz); addAct(a);   setActName(xz->name, a->id);  return; }


    //ambient sound
      if (xz->spec == "ambient")
      {
        a = new xAmbient();
         setActPos(a, xz);
          a->wstr = xz->type;
          a->crad = xz->hp;
          a->armor = xz->armor; //volume
         addAct(a);
          setActName(xz->name, a->id);
        return;
      }//endif



      //necrobox actors
       if (xz->type == "biter") { a = new xBiter(); setActPos(a, xz);    addAct(a); return; }
       if (xz->type == "slime") { a = new xSlime(); setActPos(a, xz);    addAct(a); return; }
       if (xz->type == "eye") { a = new xEye(); setActPos(a, xz);    addAct(a); return; }
       if (xz->type == "baci") { a = new xBaci(); setActPos(a, xz);    addAct(a); return; }
       if (xz->type == "boss") { a = new xBoss(); setActPos(a, xz);    addAct(a); return; }

       if (xz->type == "phone") { a = new xPhone(); setActPos(a, xz);    addAct(a); return; }

       if (xz->type == "quakegen") { a = new xQuakeGen(); setActPos(a, xz);    addAct(a); return; }

       //health
       if (xz->type == "bottle") { a = new xItem(); a->wstr=xz->type; setActPos(a, xz);    addAct(a); return; }

       //ammo
       if (xz->type == "bulletbox") { a = new xItem(); a->wstr=xz->type; setActPos(a, xz);    addAct(a); return; }
       if (xz->type == "outofbulletbox") { a = new xOutOfBulletBox(); a->wstr=xz->type; setActPos(a, xz);    addAct(a); return; }

  //new editor actors
 //    if (xz->type == "tripmine")    { a = new xTrip(); setMonstPos(a, xz);  addAct(a); setActName(xz->name, a->id);  addLink(a->id, xz->linkName);  return;   }   

  //   if (xz->type == "smokevent") { a = new xSmokeVent(); setActPos(a, xz);  addAct(a);  addLink(a->id, xz->linkName); return;   }
     
   //  if (xz->type == "metrolight") { a = new xMetroLight(); setActPos(a, xz);  addAct(a);   setActName(xz->name, a->id);  addLink(a->id, xz->linkName);  return; }
  
//      if (xz->type == "animdoor") { a = new xAnimDoor(); setActPos(a, xz);   a->wname=xz->type;   addAct(a); return; }

//      if (xz->type == "switch")  { a = new xSwitch(); setActPos(a, xz); a->wname=xz->type;   addAct(a);   setActName(xz->name, a->id); addLink(a->id, xz->linkName);   return;   }

      if (xz->type == "monster") { a = new xMonster(); setActPos(a, xz);    addAct(a); return; }
       if (xz->type == "snowman") { a = new xSnowMan(); setActPos(a, xz);    addAct(a); return; }
       if (xz->type == "flyer") { a = new xFlyer(); setActPos(a, xz);    addAct(a); return; }
       if (xz->type == "frog") { a = new xFrog(); setActPos(a, xz);    addAct(a); return; }
       if (xz->type == "hugemonster") { a = new xHugeMonst(); setActPos(a, xz);    addAct(a); return; }

      if (xz->type == "barrel") { a = new xBarrel(); setActPos(a, xz);    addAct(a); return; }
      if (xz->type == "explobarrel") { a = new xExploBarrel(); setActPos(a, xz);    addAct(a); return; }

      if (xz->type == "sparker") { a = new xSparkGen(); setActPos(a, xz);    addAct(a); return; }

      if (xz->type == "trigcounter") { a = new xTrigCounter(); setActPos(a, xz);    addAct(a); return; }
      if (xz->type == "trigcounter_silent") { a = new xTrigCounter(); a->cmd = 1; setActPos(a, xz);    addAct(a); return; }



      if (xz->type == "glue")      { a = new xGlued();      setActPos(a, xz); addAct(a);   setActName(xz->name, a->id);  return; }


//      if (xz->type == "sprite")    { a = new xActSpr();     setActPos(a, xz); addAct(a);   setActName(xz->name, a->id);  return; }

      //test boxmover
      if (xz->type == "boxtester")      { a = new xBoxTester();    setActPos(a, xz); addAct(a);    return; }
  
      

      if (xz->type == "timed")     
      {  a = new xTimed();     
          setActPos(a, xz); 
          a->reload = atoi(xz->extra.c_str() );
         addAct(a);  
         setActName(xz->name, a->id); 
        return; 
      }//endif

 



      
      if (xz->type == "flare")
      {
        a = new xFlareTest();
         setActPos(a, xz);
         //a->wstr=xz->extra;
         a->rgba[0] = xz->rgb.x;
         a->rgba[1] = xz->rgb.y;
         a->rgba[2] = xz->rgb.z;
         a->wstr = xz->extra;
        addAct(a);
        //setActName(xz->name, a->id);
        return;                 
      }//endif

      if (xz->type == "lensflare")
      {
        a = new xLensFlare();
         setActPos(a, xz);
         a->cmd = 1;
         a->rgba[0] = xz->rgb.x;
         a->rgba[1] = xz->rgb.y;
         a->rgba[2] = xz->rgb.z;
         //a->wstr=xz->extra;
         if (xz->spec == "sun") { a->cmd = 2; }
        addAct(a);
        //setActName(xz->name, a->id);
        return;                 
      }//endif



      if (xz->type == "marker")
      { 
        if (xz->linkName != "none")
        { a = new xGlued(); } 
        else { a = new xMarker(); }
         setActPos(a, xz);
        addAct(a);
        a->specType = ST_MARKER;
        setActName(xz->name, a->id);
        return;                 
      }//endif

    


      if (xz->type == "unknown")   { a = new xCan(); setActPos(a, xz);  addAct(a);   return;  }      


      printf("\n actor type not defined: [%s][%s] \n", xz->spec.c_str(), xz->type.c_str());


}//loadactor

