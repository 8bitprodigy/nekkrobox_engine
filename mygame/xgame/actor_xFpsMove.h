

#pragma once


//water problems to fix
//you get stuck at the top of water
 //be able to jump out anytime
//being in water should turn off clamp
//water waves dont work well with non-lightmap places


//bug -- if you crouch in water
// it thinks now you are under water
//and we are talking absolute shallow water

//why the slide is broken on this one .. ??

extern float hudWalk;
extern float hudUp;
extern float hudJump;
extern float hudStrafe;

static float playerGrav = 0.5f; //const 

class xFpsMove : public xActor
{
public:
  xWalk5 walk;
public:
  bool prevWater;
  bool inWater;
  bool topWater;
  bool feetWater;
  float fwy; //feet water y coordinate
  float fwFrame; //feet water frame
  
  bool swimMode;

  int bubbleTime;

  bool wallDebug;
public:
  int lavaTime;
public:
  int onLadderId;
  int prevLadderId;
public:
  float accumDmg; //all dmg accumulated in a single frame
public:
  int djump; //double jump counter


  float jetfuel; 
  bool hasJetPack;
  bool hasDoubleJump;
public:
  float fallCam;  
  float fallCamy;

public:
  float waterCamRoll;
  float kickRoll;
  float strafeRoll;

public:  
  int shakeTime;
  float shakeRoll;

public:
  int overTrig;

public:
  int lastWaterSound; //dont save

public:
  xActor * lavaAct; //not saved

public:
  void setExtra(xSaveInfo * xs);
public:
  xFpsMove(void);
  void init(void);
  void update(void);
  void control(void);
  bool handCol(xActor * a);
  void kill(void);
  
public:
  void updateLadder(void);
  void updateSwim(void);
  void updateHealth(void);
  void updateDefeat(void);
  void updateFallOffMap(void);
  void updateJump(void);

  void updateDebug(void);

public:
  void camUpdate(void);
  void onPush(float ax, float ay, float az);
  void onYawPush(float yp);
  void setPos(float ax, float ay, float az);
  void setPosFeet(float ax, float ay, float az);
  void setOri(gamex::xQuat q);

  void setPosDemo(float ax, float ay, float az);

  void advHit(float d, int aid, int mid);
  void gotHit(float d);
  void gotImp(float ax, float ay, float az);

public:
   void gotCmd(std::string str);

public:
   void frameEnd(void);

public:
  gamex::xVec3f getFirePos(void);


public:
  void handBlock(xActor * a);
  void handTrig(xActor * a);
  void handPush(xActor * a);
public:
  void render(void);

};//xFpsMove

REG_ACT_FOR_LOAD(xFpsMove)



void 
xFpsMove::setExtra(xSaveInfo * xs)
{
  xs->setWalk5("walk", walk);

  xs->setBool("inWater", inWater);
  xs->setBool("swimMode", swimMode);
  xs->setBool("prevWater", prevWater);
  xs->setBool("topWater", topWater);
  xs->setBool("feetWater", feetWater);
  xs->setFloat("fwy", fwy);
  xs->setFloat("fwFrame", fwFrame);

  xs->setInt("bubbleTime", bubbleTime);
  xs->setInt("onLadderId", onLadderId);
  xs->setInt("prevLadderId", prevLadderId);

  xs->setInt("lavaTime", lavaTime);


  xs->setFloat("accumDmg", accumDmg);

  xs->setInt("djump", djump);
  xs->setFloat("jetfuel", jetfuel);
  xs->setBool("hasJetPack", hasJetPack);
  xs->setBool("hasDoubleJump", hasDoubleJump);

  

  xs->setInt("shakeTime", shakeTime);
  xs->setFloat("shakeRoll", shakeRoll);

  xs->setFloat("fallCam", fallCam);
  xs->setFloat("fallCamy", fallCamy);

  xs->setInt("overTrig", overTrig);


  xs->setFloat("waterCamRoll", waterCamRoll);
  xs->setFloat("kickRoll", kickRoll);
  xs->setFloat("strafeRoll", strafeRoll);

}//setextra


void 
xFpsMove::gotHit(float d)
{
  advHit(d, 0, 0);
}//gothit

void 
xFpsMove::advHit(float d, int aid, int mid)
{
//  printf("fpsmove advhit %0.2f %d %d  -- %d %d \n",d,aid,mid, gt, dmgTime);
  if (hp < 0.0f) { return; }

   gameSoundName("player_hurt", 0.5f);
 
  if (dmgTime > gt+10) { return; }
  if (d > 20.0f && dmgTime > gt) { return; }
 // if (d > 10.0f && dmgTime > gt) { return; }

  if (accumDmg > 30.0f  && dmgTime > gt) { return; } 



  printf("advhit %d %0.2f \n",gt, d);
  if (d > 5.0f || accumDmg > 10.0f)
  { shakeTime = gt +20; shakeRoll = 0.15f; }

   
  if (armor > 0.0f)
  { 
    d *= 0.50f;
    armor -= d; 
    if (armor<0.0f){armor=0.0f;} 
  }//endif

  accumDmg += d;

  if (hp < 30.0f) { d *= 0.7f; } //low on hp? get less dmg

   hp -= d;
  


  dmgTime = gt+20;//  printf("fpsmove dmgtime set %d \n", dmgTime);
  if (accumDmg > 30.0f) 
  { dmgTime = gt + 60;  shakeRoll = 0.35f; }
  if (hp<=0.0f) { kill();}

  if (hp < 1.0f && hp > 0.0f ){ hp = 1.0f; }

  //i wonder if we can indicate which direction we got hit
  //maybe send it back with mid 
  //(like left, right, front , back 1-2-3-4   0-dunno)
  //and the hud to somehow read that out?
}//advhit

void 
xFpsMove::gotImp(float ax, float ay, float az)
{
  punchx += ax;  
  //punchy += ay;  
  punchz += az;
  vy += ay;
  //vy=0;
  printf("fpsmove gotimp [%0.2f][%0.2f][%0.2f] \n ",ax,ay,az);
}//gotimp


xFpsMove::xFpsMove(void)
{
  skin = 0;
  team = 1;

  flags = FR_SHOOTABLE;
  flags |= FR_BLOCK;
  flags |= FR_TARGET;
  flags |= FR_USEDOOR;

  specType = ST_FPSMOVE;

 // hp = 150.0f;
//  armor = 50.0f;

  hp = 100.0f;
  armor = 0.0f;

  jetfuel = 0;
  hasJetPack = false;
  hasDoubleJump = false;

 // walk.fallNorm.setValue(0,-1,0);

 // walk.crouchHeight = 48.0f; //tricky
   walk.clampGround = true;
   walk.autoCrouch = true;
 // walk.rad = 32.0f;
//  walk.feetRad = 24.0f; 
 // walk.standHeight = 144.0f; //128.0f + 16.0f;

  walk.standHeight = 128.0f;

  walk.ceilmode = 1; //hit head on ceiling


  //rad needs to be at least crouchheight
  //or the slopes are buggy
  //on the other hand 
  //this means you cannot crouch up large stairs
  //update -- now it seems the other way around
   //needs more testing


  //too small feetrad and fell down all the time
  //too big and get stuck on wall edges
    //update 
    //now the raycast starts lower 
    //hopefully wont cause errors

//  walk.rad = walk.crouchHeight = 48.0f;
  walk.rad = walk.crouchHeight = 32.0f;
  walk.crouchHeight = 43.0f;
  walk.feetRad = walk.rad - 1.0f;
//  walk.feetRad = 1.0f; //too small
//  walk.feetRad = 16.0f;
//  walk.feetRad = 24.0f; //best 
//  walk.feetRad = 28.0f;
//  walk.feetRad = 30.0f; //too big

  //cam height is  (standheight + rad/2  - 3)
  //old height was 144 (standheight)

  //note .. q1 is 32x32 48 per char
  // and here we are 96x96 144 exactly 3 times bigger

  walk.useVator = true;
  walk.useDoor = true;

  crad = walk.rad;
   
  xrad=yrad=zrad=crad;
  yrad = walk.standHeight;



  overTrig = 0;
  


  //dmg = 12.0f;
  dmg = 38.0f;


  waterCamRoll = 0.0f; 
  kickRoll = 0.0f;
  strafeRoll = 0.0f; 

     
  //matter = MATTER_FLESH;
  matter = MATTER_PLAYER;

  
  inWater = false;
  prevWater = false;
  topWater = false;
  feetWater = false;
  fwy = 0.0f;
  fwFrame = 0.0f;

  onLadderId = -1;
  bubbleTime = 0;
  prevLadderId = -1;

  lavaTime = 0;

  accumDmg = 0.0f;

  djump = 0;
  
  shakeTime = 0;
  shakeRoll = 0.0f;
  fallCam = 0.0f;
  fallCamy = 0.0f;

  lavaAct = 0;
  lastWaterSound = 0;

  wallDebug = false;
}//ctor

void xFpsMove::setPosFeet(float ax, float ay, float az) 
{
  ay += walk.standHeight;
  cx=ax;cy=ay;cz=az;
  pos.setValue(cx,cy,cz);
  walk.pos=pos;
  walk.drawPos = pos;
}//setposfeet

void 
xFpsMove::setPos(float ax, float ay, float az) 
{
  cx=ax;cy=ay;cz=az;
  pos.setValue(cx,cy,cz);
  walk.pos=pos;
  walk.drawPos = pos;
}//setpos

void 
xFpsMove::setPosDemo(float ax, float ay, float az)
{
  walk.pos.setValue(ax,ay,az);
}//setposdemo


void 
xFpsMove::setOri(gamex::xQuat q) 
{
  walk.ori.reset();
  float ta;
  ta = atan2f(q.getFrontZ(), q.getFrontX());
  ta = -ta-1.57f;
  walk.ori.rotYaw(ta);

  ori = q;

}//setori





void 
xFpsMove::init(void)
{
  //cy += 1.0f;
  pos.setValue(cx,cy,cz);
  walk.pos=pos;

  walk.ownerid = id;

  //dmg is used as multiplier
  dmg = 1.0f; 

  //clamp hack
  int i; for (i=0;i<32;i+=1)
  { update(); }
}//init 

//onkilled
void 
xFpsMove::kill(void)
{
  if (defeat == false)
  {
   gameSoundName("gameover", 1.0f);
  }

  //cancel all powerups
   resetPowerUps();

   shakeTime = 0;

   defeat = true;
   if (hp > 0) { hp = -1; }
  return;
}//kill


extern gamex::xVec3f quickTest(float ax, float ay, float az, float bx, float by, float bz);

void 
xFpsMove::onPush(float ax, float ay, float az)
{
 

  //breaks elevators
  //if (walk.onGround && ay < pos.y)  {ay=pos.y; }

  //this helps if something is falling on you
  //but elevators get in trouble
  //ay = pos.y;
  //nah
/*
  if (ay < 0.0f)
  {
    gamex::xVec3f p;
    p = quickTest(cx,cy,cz, cx,cy+64,cz);
    if (p.y < cy+60){ay=pos.y;}
  }//endif
*/

  float kx,ky,kz;
  kx=ax-pos.x; ky=ay-pos.y; kz=az-pos.z;

  //printf("randy %d orig   %0.2f %0.2f %0.2f \n", gt, pos.x,pos.y,pos.z);
  //printf("randy %d onpush %0.2f %0.2f %0.2f \n", gt, ax,ay,az);

  pos.setValue(ax,ay,az);
  walk.pos = pos;


  //fix for getting defeated on elevator camera bug
  if (defeat) { return; }
 
  //ok this seems to fix it
  //only fix drawpos when travelling on something
  if (walk.onMoverId > 0)
  {
    //fixes elevators -- and fucks up camera when you get crushed
    walk.drawPos.x += kx;
    walk.drawPos.y += ky;
    walk.drawPos.z += kz;
  }//endif

  //the bug was because the vators aabb was too small
 // printf("onpush %d %0.2f %0.2f %0.2f   w:%d  \n",gt, pos.x,pos.y,pos.z, (this->inWater?1:0));

}//onpush

void 
xFpsMove::onYawPush(float yp)
{
 // printf("yawpush %0.5f \n", yp);
//  ang += yp;
  //tricky: for quat it needs to be negative
  //for non quat just use as is
  //printf("%d rotyaw %0.4f \n",gt, yp);
  walk.ori.rotYaw(-yp);

  if (hp <= 0.0f)
  { ori.rotYaw(-yp);  }

  return;
}//onyawpush



void 
xFpsMove::gotCmd(std::string str)
{
  //hack for jumppad
  if (str == "jumppad")
  { 
    djump = 1;
    //if (inWater) { vy *= 5.0f; }
  }
}//gotcmd



void 
xFpsMove::updateDefeat(void)
{
 

  if (defeat == false) { advHit(1,0,0); }
  camId = -1;
  focusId = -1;
   walk.holdCrouch = 3;
   walk.crouchHeight = 16;
   walk.standHeight = 16.0f;
   walk.rad = 18.0f;
   walk.feetRad = 12.0f;
   walk.useVator = false;
   if (vy < -8){vy=-8;}
   if (walk.pos.y < wmap.min.y) { walk.pos.y = wmap.min.y; }

   //vx = 0.0f;
   //vz = 0.0f;
//   fallCam = 0.0f;
   //fallCamy = 0.0f;
   if (fallCamy < -10.0f ) { fallCamy = -10.0f; }

}//updefeat


void 
xFpsMove::updateFallOffMap(void)
{
 if (pos.y < wmap.min.y - 256.0f)
  {
    //todo -- need continues and playerstart to make this effective
    //every time the player is on ground
    //and not on mover
    //and away from previous position (distance check)
    //record a marker?
    printf("fallen off map %d  [%0.2f] [%0.2f]\n", gt, pos.y, wmap.min.y); 

     walk.pos = playerStart; 
     walk.drawPos = walk.pos;
     pos = walk.pos;
     camPos = pos;

     vy=3; //make it looks like you just fallen down
     waterWarp = 1.0f;
//     warpFx(pos.x,pos.y,pos.z);
    return; 
  }//endif
}//upfalloff


void
xFpsMove::updateDebug(void)
{
  if (bDebug == false) { return; }


  if (isKeyDown(KEY_ALT) || isKeyDown(KEY_CTRL))
  {
    swimMode = 1;
    wallDebug = true;
  }
  else
  { wallDebug = false; }

  //fly
  if (isKeyDown(KEY_T)) 
  {
    vy += 2.0f;
  }//endif  

  //make test object
  if (isKeyDown(KEY_Y))
  {
    xActor * a; float ms;
    ms = 5;
   // a = new xCan();
    a = new xGib();
     a->cx = cx; a->cy=cy+60; a->cz=cz;
     a->vx = ori.getFrontX()*ms;
     a->vy = ori.getFrontY()*ms;
     a->vz = ori.getFrontZ()*ms;
     a->flags |= FR_HELDABLE;
    addAct(a);

  }//endif

}//debug



void 
xFpsMove::control(void)
{

  if (hp <= 0.0f || defeat) 
  { updateDefeat();  return; }

  updateFallOffMap();
  updateHealth();
  updateSwim();

  updateDebug();

  

  drawPass = 0;

  //run speed
  //runspeed
  //playerspeed
  float  ms = 0.8f; ms = 0.9f; ms = 1.0f;
//  ms = 1.15f
  //ms = 0.85f; //10 unit per frame
  ms = 0.91f;  //10.5  14 on diag
  //ms = 0.99f;  //12 unit per frame
//  ms = 1.10f;
//  ms = 1.20f; //too fast //14 unit per frame
//  if (wItem.powerSpeed > 0) { ms *= 3.0f; }
  gamex::xQuat walkOri;
  walkOri = walk.ori;

  //aim for the player
  if (camId<=0)
  {
    //can tell if there is a prob with this part
    //or if there is something up with my mouse
    //can hardly reproduce
    float ta;
    //rotate less zoomed in
    //    ta = playerZoom > 0.5f ? 0.25f : 1.0f;
    ta  = 1.0f;
    if (playerZoom > 0.5f)
    {  ta = 1.0f - (zoomFov / 70.0f); }     
     // printf("ta %0.2f \n",ta);

    walk.ori.rotYaw(mvx*0.005f*ta);
    walk.ori.normalise();
    pitch += mvy *0.005f*ta;
      if (pitch <-1.5f) { pitch = -1.5f; }
      if (pitch > 1.5f) { pitch = 1.5f; } 
  }//endif


  //inWater
   if (swimMode) 
   { 
     if (pitch > 0.2f || pitch < -0.2f)
     { walkOri.rotPitch(pitch); } 
     walk.canJump = false;    
     walk.holdCrouch = 3;
     ms = 0.95f; 
     if (inWater) { ms = 0.89f; }
     vx*=ms;  vz*=ms;
     if (inWater && vy > 5.0f) { ms = 0.99f; } //jumppad hack
     vy*=ms; 
     vy*=0.98f;
   }//endif


   updateLadder();
   



  //if (keyRun) { ms = 0.6f; ms = 0.5f;  } //keywalk
   bool dirHeld;
   dirHeld = (keyUp || keyDown || keyLeft || keyRight);

   runMode = 0;
   if (keyRun && dirHeld && swimMode == false && walk.onGround) { ms *= 2.0f; runMode = 1; } 
  if (walk.holdCrouch > 0 && walk.onGround) { ms = 0.33f; }
  if (inWater) { ms = 0.66f; }
  if (inWater == false && walk.onSlide + 3 > gt) { ms = 0.9f; }
  if (walk.hasGroundFlag(SF_MUD)) { ms *= 0.5f; }
//  if (bDebug && isKeyDown(KEY_CTRL)) { ms = 64.0f; }
  if (camId > 0) { ms = 0.0f; } 
  if (onLadderId > 0 ){ ms = 0.0f;}
  if (bDebug && wallDebug) { ms  = 3.0f; }

  //air control
  bool inAir;
  inAir = true;
  if (walk.onGround) { inAir = false; }
  if (onActorId > -1) { inAir = false; }
  if (swimMode) { inAir = false; }
  if (inAir) { ms *= 0.225f; }
 
  if (playerZoom > 0.5f)   
  { 
    if (keyUp){zoomFov+=1.0f;} if (keyDown){zoomFov-=1.0f;} 
    if (zoomFov > 60.0f){zoomFov = 60.0f;}
    if (zoomFov < 25.0f){zoomFov = 25.0f;}
  }//endif


  gamex::xVec3f dv;  gamex::xVec3f sn;  float dot;

//  printf("%d slope %0.5f \n",gt, walk.slopeNorm.y);
  //cancel move when ground is too steep (todo -- dont cancel move to zero unless zoom)
  //update this makes too many bugs -- lets not do it
//  if (walk.slopeNorm.y < 0.5f && walk.hasGroundFlag(SF_STICKY)==false) { ms *= 0.05f; }

  if (keyLeft)  { dv -= walkOri.getSide() * ms; }
  if (keyRight) { dv += walkOri.getSide() * ms; }
  if (playerZoom > 0.5f)   { ms = 0.0f; }  
  if (walk.onSlide > gt) { ms *= 0.5f; }
  if (keyUp)    { dv += walkOri.getFront() * ms; }
  if (keyDown)  { dv -= walkOri.getFront() * ms; }

    //cancel walk on slope
      sn = walk.slopeNorm;
      dot = dv.x * sn.x + dv.y * sn.y + dv.z  * sn.z;

        if (walk.slideTime > 0)
        {
          dv.x -= sn.x * dot;
          dv.z -= sn.z * dot;
        }//endif

      vx += dv.x;  vy += dv.y;  vz += dv.z;

      
  updateJump();

  if (keyCrouch && onLadderId <= 0 && swimMode == false) { walk.holdCrouch = 3;   runMode = 0; }

     ori = walk.ori;
     ori.rotPitch(pitch);
     ori.normalise();

}//control


void xFpsMove::updateJump(void)
{

     // jetfuel = 100; //debug
  //todo -- store jetfuel in item.. ?
  if (hasJetPack)
  {
    if ((keyJump==false||djump==0) && jetfuel < 100.0f )
    { jetfuel += 1.0f; if (jetfuel >= 100.0f) { jetfuel = 100.0f; }  }

        //jetpack
              if (jetfuel > 0 && djump > 0 && holdJump == 1)
              {
                printf("jetpack on %d \n", gt);
               
                //disable doublejump
                djump = 1000;
              }//endif

              if (jetfuel > 0 && keyJump && djump == 1000)
              {
                if (vy < 6) { vy+=1.0f; }
                jetfuel -= 1.0f;
                if (jetfuel <= 0.0f){jetfuel = 0.0f; }
                 printf("jetpack %d  [%0.2f] \n", gt, jetfuel);
              }//endif
  }//endifjetpack

  if (walk.canJump) { djump = 0; }

  if (hasDoubleJump)
  if (holdJump == 1 && djump == 1)
  if (walk.slideTime < 30)
  {
    hudJump = 0.5f;
    if (inWater) {djump=2;}
    else if (onLadderId > -5) //hack for delay with ladder 
    {
      printf("%d doublejump \n",gt);
      //vy = 9.0f;
      vy = 12;
 
//      if (wItem.powerSpeed > 0)
//      { vy = 17.0f; }
 
      djump = 2;
      gameSoundName("jump", 0.95f);
    }//endif3
  }//endif

  //JUMP
  //playerjump
//  if (keyJump && walk.canJump) 
  if (holdJump == 1 && walk.canJump) 
  { 
    printf("%d player jump  \n",gt);
     hudJump = 0.5f;
      djump = 1;
      walk.canJump = false; 
      vy = 12.0f;
//      if (wItem.powerSpeed > 0)
 //     { vy = 18.0f; }

      if (feetWater)
      {   bigSplashFx(pos.x,fwy, pos.z); }

      gameSoundName("jump", 0.95f);
  }//endif

  //falling down -- add an extra double jump
  if (walk.canJump == false && djump == 0 && inWater == false)
  { djump = 1; }



}//updatejump


void 
xFpsMove::updateHealth(void)
{
  
  //count back health 
  if (hp > 400.0f) { hp -= 1.0f; }
  else if (hp > 300.0f) { hp -= 0.25f; }
  else if (hp > 200.0f) { hp -= 0.1f; }
  else if (hp > 151.0f) { hp -= 0.016f; } //0.016f for 1hp per sec

}//uphealth


void 
xFpsMove::updateSwim(void)
{


  //check if feet in water
  feetWater = isWaterAt(pos.x, pos.y - walk.height, pos.z);
  if (walk.onGround == false) { feetWater = false; }



  if(feetWater)  { fwy = getWaterHeightAt(pos.x, pos.y - walk.height, pos.z); }


  if (feetWater)
  {
     // printf("fwy %0.2f   pos.y-fwy  %0.2f \n  ",fwy, pos.y-fwy);
    
      float ms;
      ms = walk.standHeight * 0.25f;

      /*
      //water around waist
        if(pos.y-fwy < ms) 
        {
          xChunk * xc;
          xc = addGlobChunkSplash3(cx,fwy,cz);   
               xc->vel.y =1.03f;
            xc->size*=0.55f;
        }//endif3
        */

     //feet water splash
      if (fwFrame >= 1.0f)
      {
        fwFrame = 0.0f;
        if(pos.y-fwy > ms) { feetSplashFx(pos.x,fwy,pos.z); }
      }//endif3
  }//endif



 // printf("%d feetwater %d \n",gt, feetWater?1:0);

    inWater = isWaterAt(pos.x,pos.y-16.0f,pos.z);

    //printf("%d walk miny %0.2f  -- %0.2f \n", gt, walk.miny, walk.standHeight);

    //shallow water check
//    if (walk.miny <= walk.standHeight && isWaterAt(pos.x,pos.y,pos.z)==false)
    if (walk.miny <= walk.standHeight && isWaterAt(pos.x,pos.y,pos.z)==false)
    { inWater = false; }

    swimMode = inWater;

    //too shallow to swim
    float ay;
    ay = (pos.y-walk.miny) + walk.standHeight;
   // printf("%d posy %0.2f  ay 0.2f   wat %d \n", gt, pos.y, ay, isWaterAt(pos.x, ay ,pos.z)?1:0 );  
    if (walk.miny <= walk.standHeight && 
      isWaterAt(pos.x, ay ,pos.z)==false)
    { swimMode = false; }



    if (inWater)
    {
      xBox * xb;
      xb = waterGrid.getBoxAt(pos.x,pos.y-16.0f,pos.z);
      if (xb!=0)
      { 
        if (xb->dmg > 0.0f) 
        {
          float d; d = xb->dmg;
          if (armor > 0.0f)
          { d *= 0.25f; armor -= d; if (armor<=0.0f){armor=0.0f; } } 
          hp -= d;
          if (hp < 10.0f){ advHit(xb->dmg, -1,-1); }
          if (gt%60==0){dmgTime = gt + 10;}        
        }//endif3
      }//endif2
    }//endif
    
    if (inWater != prevWater)
    {
      prevWater = inWater;
      if (inWater){ bubbleTime = 50;} 
      
      if (vy<-3.0f && onLadderId <= 0)
      {
        if (lastWaterSound < gt)
        { gameSoundName("splash", 0.5f); }
        lastWaterSound = gt + 15;

       float ty;
       ty = getWaterHeightAt(cx,cy,cz);
     //  playerSplashFx(cx,ty,cz);
      }//endif3

    }

    if (bubbleTime > 0)
    {
        bubbleTime -= 1;
    
      if (inWater == false) { bubbleTime = 0; }
      else 
      { 
        float ax,ay,az; float t; float d;
        t = fxrand.getRand()*6.28f;
        d = fxrand.getRand()*30.0f + 32.0f;
        ax = cx + cosf(t) * d + vx*3;  
        az = cz + sinf(t) * d + vz*3;
        ay = cy + fxrand.getRand2()*32;
        addBubble(ax,ay,az); 
      }//endif3
    
    }//endif


  //jumpwater
  if (inWater)
  {
   float h; bool doneJump;
   
    h = getWaterHeightAt(pos.x,pos.y-32,pos.z);

    doneJump = false;

    topWater =  (pos.y > h-20);
    //extra hack because the boxes are crap
    if (isWaterAt(pos.x,pos.y+32,pos.z)) { topWater = false; }
   

    //of course deco keeps pushing you out .. argh
    // it can be turned off for stationary deco
    // but what about moving boats or something
    //so just check if something is in front i guess
    //(after all its only used by player)
      //  printf("wallhit %d %d \n", gt, walk.wallHit);

      if(keyJump)     {  vy += 0.5f; }    
      if(keyCrouch)   {  vy -= 0.5f; }    

        //jump out at edge of pool
       //update: jump out on edge or backwards
       //also fixes going down on edge bug
       bool mk;
         mk = keyUp || keyLeft || keyRight || keyDown;
        if (mk && (pos.y + vy > h+10))
        {

          //check for mover in front
          //to get out of pushed before get to push
          //mover problem
          gamex::xVec3f v0, v1; xActor * a;
            v0 = pos;
          //  v1 = pos; v1 += ori.getFront()*(crad+8.0f);
            gamex::xQuat tq;
            tq.lookAtXYZ(0,0,0,vx,0,vz);
            v1=pos; v1+=tq.getFront()*(crad+8.0f);
            a = getActLineExt(&v0, &v1, 1.0f, playerId, -1, FR_MOVER, -1, 0);
         //   printf("getactline %d %d \n",gt, a);
            if (a!=0){walk.wallHit = true; }

          if( walk.wallHit && vy < 5.0f) 
          {
              vy = 13.0f; 
              vx*=0.3f;
              vz*=0.3f; 
              printf("%d fpsmove jump out of water %0.2f \n",gt, vy);
          }
        }//endif

        //fix height if close to surface
        if (topWater && vy<0.15f && (pos.y > h-16) && (pos.y < h+7.0f))
        { vy+=0.15f; }

        if (topWater && walk.wallHit == false && vy > 0.0f && vy<5.0f && (pos.y + vy)>h+10)
        { vy = 0.0f; }


  }//endif


  if (inWater && topWater == false) 
  { 
   // printf("%d underair %d \n",gt, underAir);
    underAir += 1; 
    if (underAir >= maxUnderAir+50)
    { 
      underAir = maxUnderAir;
      //advHit(5, -1,-1);
      gotHit(5);
      gameSoundName("suffoc", 1.0f);
      painTime = 25;
    }

  }
  else { underAir = 0; }
  
}//updateswim



  
void 
xFpsMove::updateLadder(void)
{
  //ladderupdate

  float ms;
  gamex::xQuat walkOri;
  
  walkOri = walk.ori;

   //ladder handling is rather rough at the moment
   //optimised for  128x128 x whatever height   ladders
   //a ladder is an AABB and always straight up
   // (non moveable)

  //onLadderId  -- member tells us if we are on a ladder actor right now
  //ladderId -- global tell item focus to lower gun if > 0

  xActor * ladder;
   ladder = getAct(onLadderId);
   ladderId = onLadderId; //global
  
   if (onLadderId > 0 && ladder == 0) { prevLadderId = onLadderId; onLadderId = -5; } 

   if (onLadderId < 0) { onLadderId += 1;}

   if (ladder != 0)
   {
        xActor * a;
         a = ladder;

        // printf("%d onladder %d \n",gt, onLadderId);

         vx=0; vz=0;
         punchx=punchy=punchz=0;
         vy = 0;
         ms = 6;

         //check if facing ladder
         //front of ladder faces the wall
         float dot;
          dot = a->ori.getFrontX()*ori.getFrontX() + a->ori.getFrontZ() * ori.getFrontZ();
           //if (dot < 0.0f) { ms = -ms;  } //facing away
          
           //tell weapon that we are not facing the ladder          
          if (dot < 0.3f)  { ladderId = -1;   }

          //we are facing the ladder -- but is there room to fire?
          if (dot >= 0.3f)
          {

             gamex::xVec3f v0, v1;
             //v0 = pos;
             //need to be same as cmapos y fix
             //v0.y += (walk.rad * 0.5f) - 3.0f;
             v0 = this->getFirePos();
             v1 = v0;
             v1 += ori.getFront()*128.0f;
             bool rayTest;
             rayTest = rayCast(v0.x,v0.y,v0.z, v1.x,v1.y,v1.z);

             if (rayTest)  { ladderId = -1;   } 
            // printf("%d ladder facing away  %d \n",gt, rayTest?1:0);

              
           
           }//endif 
     


           //if (pitch < -0.2f ) { ms = -ms; } //looking down
           //this works best
           if (dot >= 0.0f && pitch < -0.2f) { ms = -ms; }
           if ( dot < 0.0f && pitch < 0.2f ) { ms = -ms; }


          //printf("%d ladder dot %0.2f -- p %0.2f \n",gt, dot, pitch);
               
         
          if (keyDown && dot < 0.10f) { ms = 0.0f; }

      
      

         //not facing ladder and going forward -- jump down
         if (keyUp && ((dot < 0.065f) || ( (pitch<1.0f&&pitch>-1.0f)&&dot<0.3f ))  )
         {
           prevLadderId = onLadderId;
           onLadderId=-10;  
           vx = a->ori.getFrontX()*-7;
           vz = a->ori.getFrontZ()*-7;
           if (pitch > -0.20f) { vy = 9.0f; }
           return;
         }//endif

         if (keyCrouch) {  vy -= abs(ms); }
         else
         {
          if (keyUp)   { vy += ms; }
          if (keyDown) { vy -= ms; }
         }//endif3

         if (walk.onGround && ((ms > 0 && keyDown) || (ms<0 && keyUp)) ) 
         { prevLadderId = onLadderId; onLadderId=-40;  }

 


         //ladderjump
         //keyjump need to test for keypress
         //you might jump at a ladder and keep holding it down
            if (holdJump == 1) //keyJump)         
            {
             
              walk.canJump=false;
              djump = 1; //enable double jump

              vy = 12.0f;             
              
              if(dot < 0.3f)
              {
               vx = ori.getFrontX()*15;
               vz = ori.getFrontZ()*15;
              }

              //close to top of ladder -- jump up instead of down
             // if (a->isInside(pos.x,pos.y+64,pos.z)==false && dot >= 0.3f)
              //{ vy=12; vx*=-0.5; vz*=-0.5;}

              prevLadderId = onLadderId;
              onLadderId = -32; //-64; 
              return;
            }//endif2


            ms = 6.5f;
            if (keyLeft){  vx-= walkOri.getSideX()*ms;   vz-=walkOri.getSideZ()*ms;  vy-=walkOri.getSideY()*ms; }
            if (keyRight){ vx+= walkOri.getSideX()*ms;   vz+=walkOri.getSideZ()*ms;  vy+=walkOri.getSideY()*ms;   }

           // if (ladderId > -1)
           // if (false)
            {
     
                 //walk.pos.x = a->cx;
                 //walk.pos.z = a->cz;
                    //second thought its better if you can get off the ladder on sides

                if ((keyLeft || keyRight) == false && dot > 0.30f)
                {
                 // printf("%d stick ladder  onid %d \n",gt, onLadderId);
                   float ax, az;
                   ax = a->cx - walk.pos.x;
                   az = a->cz - walk.pos.z;
                     walk.pos.x += ax * 0.15f;
                     walk.pos.z += az * 0.15f;
                }//endif5
            }//endif3


        if ( a->isInside(pos.x,pos.y,pos.z) == false)
         { 
           onLadderId = -20;
           if (vy<=0.0f) { vy = 8.0f; }
           return;
         }//endif3
 
   }//endifladder

}//updateladder




//mainupdate
//xupdate
void 
xFpsMove::update(void)
{
 
  control();


  //deccelrate 
  //decelration
  //gravity need to be applied before checkcol
  if (onLadderId <=0 && swimMode == false)
  {
    vy -= playerGrav;
    if (walk.slideTime < 30) 
    { 
      if (walk.onGround || onActorId > -1)
      {
        //on ground
       vx *= 0.92f; 
       vz *= 0.92f; 
      }
      else
      {
        //in air
        vx *= 0.98f;
        vz *= 0.98f;
      }
      //printf("%d player speed %0.2f \n", gt, getMag(vx,vz) );
    
    }
    else 
    {
      //slope extra gravity
      //slower deccelration
      vy -= 0.1f;
      vx *= 0.99f;
      vz *= 0.99f;
    }

    //move slower if partly in water
    //but feet still touches ground
    if (inWater && walk.onGround)
    { vx *= 0.9f; vz *= 0.9f; }
    else if (feetWater && walk.onGround)
    { vx *= 0.95f; vz *= 0.95f; }
  }//endif

  onMoverId = -1; 
  onActorId = -1;
  checkCol();
  
  if (wallDebug) 
  {
    pos.x+=vx; pos.y+=vy; pos.z+=vz;
    walk.pos = pos;
    walk.drawPos = pos;

    return;
  }//endif

  bool prevGround;
  prevGround = walk.onGround;
  walk.vx= vx; walk.vy= vy; walk.vz=vz;


      walk.clampGround = (swimMode == false); //(inWater == false);
        //walk.clampGround = false;
        //walk.ymode = 2; //cylinder
      walk.limitSpeed();
      walk.update();
      walk.updateDraw();
      if (onMoverId < 0) { onMoverId = walk.onMoverId; }
  pos = walk.pos;

  if (swimMode) { walk.onGround = false; walk.groundTime=0; }


  //printf("%d vy %0.2f \n", gt, vy);

 // if (prevGround == false && walk.onGround == true && vy < -5.0f && abs(punchy)<1.0f)
 // { playSoundName("feet", 0.25f);  }
    
  //printf("%d player vy [%0.2f] \n",gt,walk.vy);

  //landing check
  //onfall
  if (walk.groundTime == 1 && gt > 30)
  { 
    printf("%d fpsmove on fall %0.2f \n",gt,vy);

    gameSoundName("fall", 0.95f);
   
    fallCam = -64.0f;
    fallCamy = 0.0f;

    feetWater = isWaterAt(pos.x, pos.y - walk.height, pos.z);

    if (feetWater)
    { 
      fwy = getWaterHeightAt(pos.x, pos.y - walk.height, pos.z); 
      bigSplashFx(pos.x,fwy, pos.z);

    }//endif

   // if (vy < -16.0f)
   // { walk.holdCrouch = 25; }

    /*
    if (vy < -3.0f)
    {
      
     fallCam = vy;
     if (fallCam > -11.0f){fallCam = -11.0f; }
    }//endif3
    */

  }//endif

  vx=walk.vx; vy=walk.vy; vz=walk.vz;


  if (walk.onGround && walk.slideTime < 30)
  {
    float t;
    t = getMag(walk.vx, walk.vz);
    if  (walk.isCrouch()) { t *= 3.5f; }
    //else if (keyRun ) {t *= 1.8f; } //walk
    
    if (fallCam < 0.0f) { t*=0.25f; }

    walkFrame += t;
    fwFrame += t / 64.0f; //splash every x distance
  }//endif

  if (inWater)
  {
    float t;
    t = getMag3(vx,vy,vz);  walkFrame += t;
  }//endif

  hudWalk = walkFrame;

 
  //check for lava below feet
  if (walk.groundTime > 0 && hp > 0.0f)
  {
    //if((walk.groundSpec & SF_LAVA) > 0)
    if (walk.hasGroundFlag(SF_LAVA))
    {
      lavaTime += 1;
      if (lavaTime >= 50)
      { 
        lavaTime = 0;
      
        advHit(15,-1,-1);
        
        walk.groundTime=3; 

        painTime = 16;
        
      }
    }
    else 
    {
      lavaTime = 0;
    }//endif3

  }
  else
  {
    lavaTime = 0;
  }//endif




  //slow down when climbing steep stuff
  //but down slow down on slopes though
  //if (walk.onGround && abs(walk.drawPos.y - walk.pos.y) > 16.0f) //slows on landing
   //in the end its more annoying than useful
  /*
  if (walk.onGround && (walk.pos.y - walk.drawPos.y) > 55.0f) //32.0f)
  { vx *=0.8f; vz*=0.8f;  printf("player slope slow %0.2f \n", (walk.pos.y - walk.drawPos.y) ); }
*/
  /*
  //set OBB
  cmin.setValue(-32,0,-32);
  cmax.setValue(32,walk.height,32);
  cori = walk.ori;
  cpos = walk.pos + (walk.fallNorm * (walk.height));
*/

  float ms;

  //set AABB
  gamex::xVec3f p;
//  p = walk.pos + (walk.fallNorm * (walk.height *0.5f));
  p = walk.pos;
  p.y += walk.height * -0.5f;
  cx = p.x; cy= p.y; cz= p.z;

  //warning -- this aabb is not fit for 
  //the mult direction thing
  //everything is needed to checked with an obb for that one
   yrad = walk.isCrouch() ? 32 : 64;
   cy+=16.0f;
  // yrad = walk.isCrouch() ? walk.crouchHeight : walk.standHeight;
    
  //use sphere push on rails when crouched
   walk.ymode = walk.isCrouch() ? 3 : 0;

   //punchy is not needed at all .. 
   //argh .. punch not works as intended
  if (getMagx3(punchx, punchy, punchz) > 0.1f)
  {
    ms = 0.99f;
    if (inWater) { ms = 0.95f; }
    if (walk.onGround){ms=0.97f;}
    if (defeat) { ms = 0.95f; }
    punchx *= ms;    punchy *= ms;    punchz *= ms;
    //printf("punch [%0.2f][%0.2f][%0.2f] \n", punchx, punchy, punchz);
    //fall hack 
    if (punchy > 0.0f ) { punchy -= 0.3f; if (punchy<=0.0f){punchy=0.0f;}} 
    //i forgot to make punch lose power
    //but then it seems they go through walls now
    walk.vx= punchx; walk.vy= punchy; walk.vz=punchz;
     walk.limitSpeed();
     //if (walk.onGround) { walk.decel(0.05f); }
    // walk.decel(0.01f);
    //  walk.bounceMove();
     walk.update();
    punchx=walk.vx; punchy=walk.vy; punchz=walk.vz;
    onMoverId = walk.onMoverId;
    pos = walk.pos;
  }//endif

 

  putInGrid();


  //lightline
  //lightmap
  //lighttest
 //update color
//  float temp[4] = {1.0f, 1.0f, 1.0f, 1.0f};
  float temp[4]  = {rgbax[0], rgbax[1], rgbax[2], rgbax[3]};
  float tempb[4] = {rgbax[0], rgbax[1], rgbax[2], rgbax[3]};
  unsigned int uc;

  if (walk.onMoverId > 0)
  { 
    xActor * a;
    a = getAct(walk.onMoverId);
    if (a!=0)
    {
      //printf("%d onmoverid %d \n",gt, walk.onMoverId);
      temp[0] = a->rgba[0];
      temp[1] = a->rgba[1];
      temp[2] = a->rgba[2];
      temp[3] = a->rgba[3];
    }//endif3
  }
  else if (walk.onGround)
  {
    uc = lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-walk.standHeight-128.0f, pos.z, temp);
  }
  else
  {
    unsigned int bc; float upy, dny; float dt; float ut;
    uc = lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-4096.0f, pos.z, temp);
    dny = lmapPos.y;
    bc = lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y+4096.0f, pos.z, tempb);
    upy = lmapPos.y;

    dt = (upy - dny); if (dt==0.0f){dt=0.1f;}
    dt = (walk.pos.y-dny) / dt;
    if (uc<3||bc<3){ dt = 0.5f; }
    ut = 1.0f - dt;

    //printf("%d dt %0.2f  \n", gt ,dt );
    
    temp[0] = (ut) * temp[0] + (dt) * tempb[0];
    temp[1] = (ut) * temp[1] + (dt) * tempb[1];
    temp[2] = (ut) * temp[2] + (dt) * tempb[2];

    temp[0] = temp[0] < 0.02f ? 0.02f : temp[0];
    temp[1] = temp[1] < 0.02f ? 0.02f : temp[1];
    temp[2] = temp[2] < 0.02f ? 0.02f : temp[2];
  
  }//endif


  int i;
  for(i=0;i<4;i+=1)
  { rgbax[i] += (temp[i]-rgbax[i])*0.25f; }


  //printf("onmoverid %d %d \n", gt, onMoverId);

/*
  //need to set it here to be accurate (but not position)
  camOri = ori;
  if (camId>0)
  {
    xActor * a;
    a = getAct(camId);
    if (a!=0)
    {  camOri = a->ori; }
  }//endif
*/

  if (dmgTime<gt) { accumDmg = 0.0f;} //reset accumulated dmg
 
  if (walk.onSlide > gt)
  {  walk.slideTime += 1; }
  else  {  walk.slideTime = 0; } //if (walk.onGround)

  //printf("%d slidetime %d \n", gt, walk.slideTime);

//  printf("%d playerspeed %0.2f \n",gt , getMag(vx,vz));

  //camUpdate();
}//update


void xFpsMove::frameEnd(void)
{
  //update after pushed by all movers
  camUpdate();
}//frameend


gamex::xVec3f 
xFpsMove::getFirePos(void) 
{ return walk.drawPos; }



extern int holdUse;


extern void randomEncounter(float ax, float ay, float az);

void
xFpsMove::camUpdate(void)
{
  //fixes the jump on the bottom
  //update -- no longer needed 
  //jump was due to the crouch size
 // if (inWater) { walk.drawPos = walk.pos; }
 
  //start camera hack
  if (gt<8)
  {
    walk.drawPos=walk.pos;
    fallCamy = 0.0f;
    fallCam = 0.0f;
    strafeRoll = 0.0f;
    waterCamRoll = 0.0f;
    kickRoll = 0.0f;
    walkFrame = 0.0f;
    shakeTime = 0;
    hudUp = 0.0f;
  }//endif



  camPos = walk.drawPos;
  camOri = ori;



  if (defeat == false && hp > 0.0f)
  {
   if (keyLeft) { strafeRoll -= 0.1f; }
   if (keyRight) { strafeRoll += 0.1f; }
  }//endif

  if (strafeRoll > 1.0f) { strafeRoll = 1.0f;}
  if (strafeRoll < -1.0f) { strafeRoll = -1.0f;}
  if (abs(strafeRoll) > 0.0f ) 
  {
    strafeRoll *= 0.9f;
    camOri.rotRoll(strafeRoll*0.0085f);
  }//endif

  if (inWater && topWater)
  { waterCamRoll += 0.03f; if (waterCamRoll > 1.0f) { waterCamRoll = 1.0f;}} 
  else { waterCamRoll *= 0.9f; if (waterCamRoll < 0.1f) {waterCamRoll = 0.0f; } }
  //else { waterCamRoll -= 0.1f; if (waterCamRoll<=0.0f) { waterCamRoll = 0.0f;} }

  
  if (kickWait > gt+20)
  { kickRoll += 0.23f; if (kickRoll > 1.0f) { kickRoll = 1.0f; } }

  if (kickRoll > 0.0f)
  {
    kickRoll *= 0.81f;
    float t; t = kickRoll;
    camOri.rotRoll(0.1f*t);
    camOri.rotPitch(0.1f*t);
  }//endif
  
  if (waterCamRoll > 0.0f)
  {
    float d;    float ta;
    d = waterCamRoll;
    ta = gt*0.1f;
    ta *= 0.35f;
//    camOri.rotRoll(sinf(ta)*0.05f * d);
    camOri.rotRoll(sinf(ta)*0.0125f * d);
    //tricky -- it can easily get underwater
    camPos.y += sinf(ta*2.0f) * 3.0f * d;
  }

  //bob the camera while walking
  //(make sure its subtle)
  float vbob = 5.0f; //8.0f; //16.0f;
  camPos.y += sinf(walkFrame*0.015f) * vbob; 

  heldPos = camPos;

 
  if (bDebug && isKeyDown(KEY_J))
  {   camPos += camOri.getFront() * -512.0f; }
  

/*
  //printf("%d dmgtime %d \n", gt, dmgTime);
  if (dmgTime>gt) 
  { xRand trand;trand.setSeed((dmgTime+gt)*291); 
      trand.getRand(); 
     camOri.rotRoll(trand.getRand2()*0.25f); 
  }
  */
 
  if (shakeTime > gt) 
  {
    xRand trand;trand.setSeed((shakeTime+gt)*291); 
    trand.getRand(); 
    camOri.rotRoll(trand.getRand2()*shakeRoll); 
  }

  float ms;
  ms = 0.8f;
  if (vy<0.0f && hudUp > -ms)
  { hudUp += vy*0.01f; if (hudUp < -ms) {hudUp = -ms; }  }
  if (vy>0.0f && hudUp < ms)
  { hudUp += vy*0.01f; if (hudUp > ms) {hudUp = ms; }  }

  
 // hudUp += fallCam * -0.015f; //move gun up on fall

  if (fallCam < 0.0f ) { hudUp += 0.15f; }

  fallCamy += (fallCam - fallCamy) * 0.1f;
  fallCam += 2.5f; if (fallCam > 0.0f) { fallCam = 0.0f; }


  camPos.y += fallCamy;
 // printf("%d fallcamy %0.2f   -- %0.2f \n",gt, fallCamy, (walk.pos.y - walk.drawPos.y));

  //camPos.y += sinf(float(gt)*0.1f)*8;
  //now that ceiling hit is fixed
  //camera y can be adjusted
  //standheight + rad/2  - 3
  camPos.y += (walk.rad*0.5f) - 3.0f;


  //crouch hack for lava
  if (lavaAct != 0)
  {
    float h;
    h = lavaAct->getHeightAt(camPos.x, camPos.y, camPos.z);
    h += 64.0f;
    if (camPos.y < h) { camPos.y = h; }

    lavaAct = 0;
  }//endif
 

//  if (defeat || hp <= 0.0f) { return; }

/*
  if (gt>128  && gt % 128 == 0)
  if (mapName == "map_largeroom")
  {
    randomEncounter(cx,cy,cz);
  }
*/


/*
  //waymaker shake
  if (camShake > 0)
  { camShake -= 1;
    camPos.x += mrand.getRand2()*4.5;
    camPos.y += mrand.getRand2()*4.5;
    camPos.z += mrand.getRand2()*4.5;
  }//endif
*/
  /*
  //guided missile 
  if (camId>0)
  {
    xActor * a;
    a = getAct(camId);
    if (a!=0)
    { 
      camPos = a->pos; camOri = a->ori; a->visible=false;
      if (walk.holdCrouch > 0) { walk.holdCrouch = 3; } //stay crouched
      if (isInsideMap(a->cx, a->cy, a->cz)==false) { a->kill(); camId=-1;}
    }
    else { camId = -1; }
  }//endif
  */

  /*
    float ms;  
     xActor * a;
     gamex::xVec3f v0, v1;

     v0 = camPos;
//     v1 = camPos + camOri.getFront() * 128.0f;
     ms = 128.0f + 64.0f;
     v1 = camPos + camOri.getFront() * ms;
     a = 0; focusId = -1;        
     
     a = getActLineExt(&v0, &v1, 1.0f, id, -1, FR_USEABLE, -1, 0);
     if (camId > 0) { a = 0; }
     if (a !=0)
     { 
       focusId = a->id;
       //printf("gt %d   useact %d - %s \n",gt, a->id, a->getType().c_str() );

    
    //   if (holdUse == 1)
    //   { 
    //     if (a->specType == ST_ITEM) { handItem(a); }
    //     else { a->gotUsed(id); }
    //     holdFire = 1;        
    //   }
     

       if (holdUse >= 1 && a->specType != ST_ITEM)
       { a->advUsed(holdUse); }

      // return; 
     }//endif
*/
}//camupdate




void 
xFpsMove::handPush(xActor * a)
{

  //todo -- calc distance
  //only push if close

   float d;
   gamex::xVec3f norm;
    float dot;

   norm = a->pos - pos;

   //standing on top
   if (cy-yrad+16.0f > a->cy + a->yrad) { return; }

    d = sqrtf(norm.x*norm.x+norm.z*norm.z);

    if (d < a->crad) { return; } //too close

    if (d > (crad+a->crad)+8.0f) { return; }

    if (d==0.0f) { d = 0.01f; return; }


    d = 1.0f / d;

    norm *= d;
    norm *= 3.0f;
    
   a->gotImp(norm.x, 0.0f, norm.z);

}//handpush



extern void handGameItem(xActor * a);


void
xFpsMove::handBlock(xActor * a)
{
  if (a == 0) { return; } 
  if (heldAct == a->id)  { return; }

   float nx, nz, ny; float dot;
    nx = pos.x - a->pos.x;
    ny = pos.y - a->pos.y;
    nz = pos.z - a->pos.z;


  float d;
    
//    d = getMag3(nx,ny,nz);
   //problem is that this disables pushing chairs
  //.. check for standheight if its bigger.. ?
  //or aabb?
 // if (a->yrad > yrad){  d = getMag(nx, nz); }
  //else {  d = getMag3(nx,ny,nz); }


  
  //printf("%d handblock %d  %0.2f   %0.2f \n", gt, a->id, d, (crad+a->crad) );

    d = getMag(nx, nz);

    if (d > (crad+a->crad)) { return; }
    if (d == 0.0f) { return; }


    if (a->hasFlag(FR_WAKEABLE))    { a->wakeUp(); }


    //inside blocker (fix for crouch on top)
    if (d < a->crad && cy-yrad +5.0f < a->cy+a->yrad)
    { if (vy<3.0f){vy=3.0f;}  }

    //on top of blocker
    if (cy-yrad+16.0f > a->cy + a->yrad)
    { 
      if (vy<0.0f) {vy=0.0f;  } 
      walk.canJump = true; 
      //walk.onGround = true; //updated by walk after this
      onMoverId = a->onMoverId;
      onActorId = a->id;
     return;
    }//endif

    //below blocker
    if (a->cy - a->yrad >= cy + yrad ) { return; } 


    
    nx /= d; //ny/=d;
    nz /= d;  
    dot = nx*vx + nz*vz; // + ny * vy;

   // printf("dot %0.2f \n", dot);

    if (a->hasFlag(FR_HURTTOUCH))
    { if (dot<0.0f){ vx+=nx*5; vz+=nz*5; advHit(a->dmg,a->id,0); return; } }

    //only add vy if you want to have a non serious blocker
    if (dot < 0.0f) 
    { vx -= nx * dot;  vz -= nz * dot;  }

    //nah dont land of head
  //  vx += nx*3;
   // vz += nz*3;
   // if (pos.y > a->cy+32) {  vy -= ny * dot; if (vy<1){vy=1;} }

   
}//handblock

bool 
xFpsMove::handCol(xActor * a)
{  
  if (a->hp<=0.0f){return true;}
  if (a->defeat){return true;}

  //printf("%d handcol %d \n",gt, a);

   if (a->specType >= ST_TRIG && a->specType < ST_TRIGEND )
  { handTrig(a); return true; }

   if (a->hasFlag(FR_PICKUP) && a->visible)
   { handGameItem(a); return true; }   


  //if (a->specType == ST_WARP)
 // { warpAct(this, a->id, a->wtag); return true; } 

  //close to an egg? wake it up
 // if (a->specType == ST_EGG) { a->wakeUp(); }

  //inside a lava plane
  if (a->specType == ST_LAVA) { lavaAct = a; return true; }

  if (a->specType == ST_LADDER)
  {
    if (a->isInside(pos.x,pos.y,pos.z) )
    {
     // printf("%d inside ladder %d",gt,a->id);
      //prevladderid -- 
      // used so you can jump to other ladders
      // from a starting ladder
      if (onLadderId >=0 || prevLadderId != a->id){ onLadderId = a->id; }
    }//endif
    return true;
  }//endif


  //make this spectype instead?
  if (a->hasFlag(FR_PUSHABLE))  { handPush(a); }

  if (a->hasFlag(FR_BLOCK|FR_HURTTOUCH)==false) { return true; }


  
  handBlock(a);


  return true;
}//handcol


void
xFpsMove::handTrig(xActor * a)
{
 // printf("%d overtrig %d  %d -- %s \n", gt, a->overWarp, a->id, a->wtag.c_str() );

  if (a->specType == ST_TRIGOVER || a->specType == ST_TRIGSCRIPT)
  {
//    printf("%d overtrig %d\n",gt,a->id);
    a->gotUsed(id);
    return;
  }//endif

  if (overTrig > gt) { overTrig = gt + 15; return; }
  overTrig = gt + 15;


  if (a->specType == ST_TRIGONCE || a->specType == ST_TRIG)
  {
    printf("trigonce %d \n",a->id);
     a->gotUsed(id);
     if (a->specType == ST_TRIGONCE) { a->dead=true; }
    return;
  }//return


  //message -- only if doesnt overlap right now 
  if (a->overWarp > gt){  a->overWarp = gt + 30; return; }
  a->overWarp = gt + 30;

  if (a->specType == ST_MULTITRIG)
  {
   addHudMsg("TRIG:");
   addHudMsg(a->wstr);
   a->gotUsed(id);
   return;
  }//enndif

}//handtrig




void 
xFpsMove::render(void)
{
 
//  if (isVisible(cx,cy,cz, yrad+yrad)==false) { return; }
//  if (playerId == id) { return; }
  if ((bDebug && isKeyDown(KEY_J)) == false) { if(hp>0.0f) { showGun = 1; } return; }

  showGun = 0;

  addShadow(id, pos.x,pos.y,pos.z, 8.0f, 64.0f, 0, 1.0f); 

  setSkin(0); glColor4f(1,0,0,1);
  //    xDraw::drawCube3(walk.pos.x,walk.pos.y,walk.pos.z, walk.rad,walk.rad,walk.rad);
//      xDraw::drawCube(walk.pos.x-4,walk.pos.y,walk.pos.z-4,8,-walk.standHeight,8);
      xDraw::drawCube3(walk.drawPos.x,walk.drawPos.y,walk.drawPos.z, walk.rad,walk.rad,walk.rad);
      xDraw::drawCube(walk.drawPos.x-4,walk.drawPos.y,walk.drawPos.z-4,8,-walk.standHeight,8);

  gamex::xQuat bori;
  xMdx4 * mesh;
 
  bori.reset();
  bori.rotYaw(-ang-1.57f); 

  mesh = getMeshByName("monster");
  setSkin(0); glColor4f(0.5,0.5,0.5,1);
//  drawMesh(mesh, pos.x,pos.y-walk.standHeight,pos.z, &bori, 1.0f,0,0); 
  //startChromeDraw();
  drawMesh(mesh, walk.drawPos.x, walk.drawPos.y-walk.standHeight, walk.drawPos.z, &walk.ori, 1.0f,0,0);
  //  drawMesh(mesh, pos.x,pos.y,pos.z, &bori, 1.0f,0,0);
  //endChromeDraw();


  setSkin(0); glColor4f(0.9f, 0.8f, 0.2f,1.0f); 
//     xDraw::drawCube3(pos.x,pos.y,pos.z, crad,crad,crad);
  xDraw::drawCube3(walk.pos.x,walk.pos.y,walk.pos.z, walk.rad,walk.rad,walk.rad);
 
  setSkin(0); glColor4f(1,1,1,1);
   xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  
   /*
  gamex::xVec3f bmin, bmax;
  gamex::xVec3f bpos;
 
  bpos = pos;

  bmin = -3;
  bmax = 3;
  bmax.z=12;

 
  {  bpos+=bori.getFront()*(crad+(fireTime<gt?3:12)); }

  setSkin(0);   glColor4f(1,1,1,1);
  drawObb(1.0f, bpos, bori, bmin, bmax);

*/

}//render


