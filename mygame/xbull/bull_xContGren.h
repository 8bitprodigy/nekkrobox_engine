

#pragma once


//contact grenade for machine gun 

class xContGren : public xBlob // xSprCan
{
public:
  xContGren(void);
  void onKilled(void);
  void update(void);
  void init(void);


  bool handCol(xActor * a);

};//xContGren

REG_ACT_FOR_LOAD(xContGren)

xContGren::xContGren(void)
{
  crad = 16.0f;
  xrad = 16.0f;
  yrad=zrad= xrad;
  wstr="grenade";
  //wstr="wspark3";
   //drawPass = 2;

  crad = 8.0f;

  hp = 8;
  wait = 100; 
  wait = 30;
  wait = 60 + 60 + 30; //2.5 seconds
  inWater = 0;
  flags  = 0;

  walk.rad = crad;
  walk.standHeight = crad;
  walk.crouchHeight = crad;

  
}//grenade




extern void explodeCheck(float ax, float ay, float az, float r, float pow, float dmg, int ownerid, int team);
extern xPart * exploFx(float ax, float ay, float az, int partId);
extern xActor * addDecal(float ax, float ay, float az,  float bx, float by, float bz, float r, bool perm);

extern int getBoxMover(float ax, float ay, float az, float rad);



void 
xContGren::init(void)
{
  xBlob::init();
reload = gt;
}//init


void 
xContGren::onKilled(void)
{

  //todo -- make an explode checker sphere or something

    playSound3Name("explo",cx,cy,cz, 0.85f);

//    explodeCheck(cx,cy,cz, 600, 9, 128, ownerid, team);
//    explodeCheck(cx,cy,cz, 380, 9, 128, targid, team);
    explodeCheck(cx,cy,cz, 580, 9, 128, ownerid, team);
   //exploFx(cx,cy,cz, -1);
 
  xActor * a;
  xPart * p; int i;
//  p = wpart.addPart(getAnim("flame"),cx,cy,cz,0,0,0);
//  p->scale = 4.0f;
//  p->vy = 1.0f;


 /*
  a = new xLongSparkChunk();
   a->cx=cx; a->cy=cy; a->cz=cz;
   a->cmd = 16+32;
   a->vy=15;
   a->my=8;
   a->mx=23;
   a->mz=23;
   a->rgba[0] = 1.0f;
   a->rgba[1] = 0.93f;
   a->rgba[2] = 0.63f;
  addAct(a);
*/
  a = new xLight();
   a->cx=cx; a->cy=cy; a->cz=cz;
   a->rgba[0] = 1.0f;
   a->rgba[1] = 0.93f;
   a->rgba[2] = 0.63f;
   a->xrad=512.0f;
  addAct(a);

    a = addDecal(cx,cy,cz,  cx,cy-64.0f,cz , 128.0f+mrand.getRand()*32.0f, true);
    if (a!=0) 
    {
      a->skin = 21;
      a->rgba[3] = 0.5f;
    }//endif


  xChunk * xc;
  xc = addGlobChunkExplo(cx,cy,cz);
  xc->size = 128.0f;
   
}//onkilled





extern void waterFx(float ax, float ay, float az);

void 
xContGren::update(void)
{

  if (reload + 5 < gt)
  {
    xChunk * xc; xChunk * bc;
     xc = addGlobChunkCustom("flame11",cx,cy,cz);
       xc->pos.x += fxrand.getRand2()*16.0f;
       xc->pos.y += fxrand.getRand2()*16.0f;
       xc->pos.z += fxrand.getRand2()*16.0f;
       xc->vel.x = fxrand.getRand2()*0.3f;
       xc->vel.y = fxrand.getRand2()*0.3f + 0.6f;
       xc->vel.z = fxrand.getRand2()*0.3f;

       xc->alpha = 0.5f;
       xc->ang = fxrand.getRand()*6.28f;
       xc->fade = 0.03f;
       xc->grow = 0.225f;
       xc->size = 18.0f;
       xc->hp = 500.0f;
       getLmapRgba(xc->pos, xc->rgba);
       xc->rgba[0] *= 0.1f;
       xc->rgba[1] *= 0.1f;
       xc->rgba[2] *= 0.1f;
       xc->rgba[3] = 1.0f;
  }//endif

 // xBlob::update();
  vx *= 0.99f;  vy *= 0.99f;  vz *= 0.99f;

  checkCol();

  //sometimes it stops on collision.. ??
  //update -- it was the stuck check on closemove

  walk.clampGround = false;
  walk.vx= vx; walk.vy= vy; walk.vz=vz;
     walk.fall(0.3f); 
     walk.ballUpdate();
     //walk.ballUpdate();
    // walk.update();
   onMoverId = walk.onMoverId;


  vx=walk.vx; vy=walk.vy; vz=walk.vz;


  pos = walk.pos;
  cx = pos.x;  cy = pos.y;  cz = pos.z;

 if (walk.wallHit)
  { kill(); return; }




  //{ wait -= 1; if (wait<=0){ kill(); return; }  }

   if (cy < wmap.min.y) { dead = true; return; } //fallen off map 
  
  putInGrid();



  inWater = isWaterAt(cx,cy,cz);
  if (inWater)
  {
    vx*=0.98f;
    vy*=0.98f;
    vz*=0.98f;

    /*
    float ms; 
     xPart * p;
       p = wpart.addPartSpr(getSpr("bubble"),cx,cy,cz,
          fxrand.getRand2(),fxrand.getRand2(), fxrand.getRand2(), 400.0f);
          p->grow= -0.02f;
          p->fade = 0.01f + fxrand.getRand()*0.03f ;
          ms = 3.0f + 2.0f*fxrand.getRand();
          p->vx*=ms; p->vy*=ms; p->vz*=ms;
          */
  }//inwater



 // float d;
 // d = getMagx3(vx,vy,vz);

  //ori.ballRot(vx, vz, crad * 2.0f);
  //ori.normalise();
  ori.rotPitch(0.35f);




}//update


bool 
xContGren::handCol(xActor * a) 
{


  if (a->hasFlag(FR_SHOOTABLE))
  if (a->hasFlag(FR_MOVER)==false)
  if (a->hasFlag(FR_TARGET))
  if (a->team != team)
  {
    kill();
    return false;
  }//endif
  

  return xBlob::handCol(a);

}//handcol

