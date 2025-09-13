

#pragma once



class xGrenade : public xBlob // xSprCan
{
public:
  xGrenade(void);
  void onKilled(void);
  void update(void);
  void init(void);
  void onDecal(void);

  bool handCol(xActor * a);

};//xgrenade

REG_ACT_FOR_LOAD(xGrenade)

xGrenade::xGrenade(void)
{
  crad = 16.0f;
  crad = 8.0f;
  xrad = crad;
  yrad = zrad = xrad;
  wstr="grenade";
  //wstr="wspark3";
   //drawPass = 2;

  //crad = 8.0f;

  hp = 8;
  wait = 100; 
  wait = 30;
  wait = 60 + 60 + 30; //2.5 seconds
  inWater = 0;
  flags  = 0;
  //flags = FR_EXPLOABLE;
  walk.adot = 1.15f;
}//grenade




extern void explodeCheck(float ax, float ay, float az, float r, float pow, float dmg, int ownerid, int team);
extern xPart * exploFx(float ax, float ay, float az, int partId);
extern xActor * addDecal(float ax, float ay, float az,  float bx, float by, float bz, float r, bool perm);

extern int getBoxMover(float ax, float ay, float az, float rad);



void 
xGrenade::init(void)
{
  xBlob::init();

}//init




void 
xGrenade::onKilled(void)
{

  //todo -- make an explode checker sphere or something

    playSound3Name("explo",cx,cy,cz, 0.85f);

//    explodeCheck(cx,cy,cz, 600, 9, 128, ownerid, team);
//    explodeCheck(cx,cy,cz, 380, 9, 128, targid, team);
    explodeCheck(cx,cy,cz, 256, 5, 128+32, ownerid, team);
   //exploFx(cx,cy,cz, -1);
 
    rocketExploFx(gamex::xVec3f(cx,cy,cz), 0.0f);

    xActor * a;
    a = addDecal(cx,cy,cz,  cx,cy-64.0f,cz , 128.0f+mrand.getRand()*32.0f, true);
    if (a!=0) 
    {
      a->skin = 21;
      //a->xrad = 128.0f;
      a->rgba[3] = 0.5f;
      //a->ang = fxrand.getRand()*6.28f;
    }//endif
   
}//onkilled


void 
xGrenade::onDecal(void)
{

  if (vy>1.0f || vy < -1.0f)
  {
//   playSound3Name("plank",cx,cy,cz, 0.3f);
   playSound3Name("grenade_bounce",cx,cy,cz, 0.3f);
  }

}//ondecal


extern void waterFx(float ax, float ay, float az);

void 
xGrenade::update(void)
{

 // xBlob::update();
  vx *= 0.99f;  vy *= 0.99f;  vz *= 0.99f;

  checkCol();

 
  walk.clampGround = false;
  walk.vx= vx; walk.vy= vy; walk.vz=vz;
     walk.fall(0.3f); 
   if (walk.onGround) { walk.decel(0.1f); }
    //  walk.update();
     walk.adot = 1.25f;
     walk.ballUpdate();
      walk.updateDraw();
   onMoverId = walk.onMoverId;

  vx=walk.vx; vy=walk.vy; vz=walk.vz;
 if (walk.wallHit && (getMagx3(vx,vy,vz) > 0.5f) && reload < gt )  
 {  onDecal();  reload = gt + 5; }
 
 if (walk.hasGroundFlag(SF_LAVA))
 {
   vy = 3;
    //todo -- make smoke?
  wait -= 28;
 }//endif

 // if (walk.wallHit) { wallhit = 1; }

  //it doesnt work right.. 
  // i guess the ownerid trick could be used for a boss though.. ?
  // but then it would be better to attach those into the animation
 // if (onMoverId > 0) { ownerid = onMoverId;  wallhit = 1;  }


  pos = walk.pos;
//  pos = walk.drawPos; //still not good with elevators

  cx = pos.x;  cy = pos.y;  cz = pos.z;

  putInGrid();

//todo -- need to stick to things in a different way
 // if (wallhit==1 )
 // { vx=0;vy=0;vz=0;  flags |= FR_SHOOTABLE;       }

 // if (walk.onGround)
  { wait -= 1; if (wait<=0){ kill(); return; }  }

   if (cy < wmap.min.y) { dead = true; return; } //fallen off map 
  
  putInGrid();





   if ( isWaterAt(pos.x,pos.y-yrad,pos.z) )
    { 
      vx *= 0.99f;
      vy *= 0.96f;
      vz *= 0.99f;

      if (inWater != 1)
      {
        float ay;
        ay = getWaterHeightAt(pos.x,pos.y-yrad,pos.z); 
        bigSplashFx(pos.x, ay, pos.z); 
      }
      inWater = 1;     
    } 
    else 
    { 
      if (inWater != 0)
      {
        float ay;
        ay = getWaterHeightAt(pos.x,pos.y-yrad-8.0f,pos.z); 
        bigSplashFx(pos.x, ay, pos.z); 
      }
      inWater = 0;
    }//endif



  grenadeTrailFx(gamex::xVec3f(cx,cy,cz));


  float d;
  d = getMagx3(vx,vy,vz);

   ori.ballRot(vx, vz, crad*8.0f);
  ori.normalise();


}//update


bool 
xGrenade::handCol(xActor * a) 
{

  //todo -- for grenades change grenade mode with alt mode
  // (add pipe bomb mode?)
  if (cmd == 13) //grenademode 0
  if (a->hasFlag(FR_SHOOTABLE))
  if (a->hasFlag(FR_MOVER)==false)
  if (a->hasFlag(FR_TARGET))
 // if (a->defeat == false) //ignore dead bodies
  if (a->team != team)
  {
    kill();
    return false;
  }//endif
  

  return xBlob::handCol(a);

}//handcol

