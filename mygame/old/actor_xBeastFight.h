

#pragma once



//walk layer 

class xBeastFight : public xBeastAnim
{
public:
//  xWalk5 walk; //part of beastanim
public:
  int seeTime;
  int bumpTime;
  int huntState;
  int fireCount;
  int fireState;
public:
  int hurtTurn;
public:
  void setExtra(xSaveInfo * xs);
public:
  xBeastFight(void);

  void think(void);
  void init(void);
  void update(void);

  void onPush(float ax, float ay, float az);
  void onYawPush(float yp);

  bool handCol(xActor * a);

  void advHit(float d, int aid, int mid);

  void wakeUp(void);

  void setOri(gamex::xQuat q);
  
  void gotImp(float ax, float ay, float az);

  void onMapStart(void);
public:
  void render(void);
public:
  virtual void clampToGround(float d); //move to beastanim
  virtual void handPush(xActor * a);
public:
  void knockOut(void);
  void respawn(void);
public:
  virtual void sprMove(float speed, float wf);
  virtual void jumpMove(float speed, float wf, float climbh);
  
  virtual void huntMove(void);
  virtual void walkMove(void);
  virtual void punchMove(void);

  virtual bool checkSafeJump3(gamex::xVec3f targ, float maxd, float grav, float speed, float maxdown, bool makeTheJump);
  virtual bool checkSafeJump(float d, float grav, float speed, float maxdown, bool makeTheJump);
  virtual bool checkCanClip(float d, float up, float down);

  virtual void onFire(void);
};//xBeastFight

REG_ACT_FOR_LOAD(xBeastFight)


xBeastFight::xBeastFight(void)
{
  skin = 0;

  xrad=zrad=64;
  yrad=128;

  crad=64;

  flags |= FR_SHOOTABLE; 
  flags |= FR_BLOCK;
  flags |= FR_TARGET;
  flags |= FR_USEDOOR;
  flags |= FR_WAKEABLE;
  flags |= FR_KNOCKABLE;

  specType = ST_BEAST;

//  group = 13;
  group = -1;

  

  //3 - additive
  //2 - transparent
  //1 - decal
  //0 - solid
  drawPass = 0;

  matter = MATTER_FLESH;

  walk.rad = 32.0f; 
  walk.feetRad = 24.0f; // 16.0f;
  walk.standHeight = 96.0f;
  walk.crouchHeight = walk.standHeight;
  walk.height = walk.standHeight;
  walk.clampGround = true;
  walk.fallNorm.setValue(0, -1.0f, 0);
  walk.useDoor = true;

  huntState = 0;
  seeTime = 0;
  bumpTime = 0;
  fireState = 0;
  fireCount = 0;

  hurtTurn = 0;

  asleep = true;

}//ctor

void 
xBeastFight::init(void)
{
  xBeastAnim::init();

  pos.setValue(cx,cy,cz);
  walk.pos = pos;

  

  update();
  putInGrid();

  
}//init


 
void 
xBeastFight::onMapStart(void)
{
  printf("%d onmapstart \n",id);
  clampToGround(256.0f);
  update();
  putInGrid();
}//onmapstart


extern gamex::xVec3f quickTest(float ax, float ay, float az, float bx, float by, float bz);

void 
xBeastFight::clampToGround(float d)
{

  gamex::xVec3f p;
  p = quickTest(cx,cy,cz, cx,cy-d,cz);
 // printf("%d clamptoground %0.2f %0.2f \n", id, cy, p.y);
  walk.pos.y = p.y + walk.standHeight;
  cy = walk.pos.y;
  walk.drawPos.y = cy;
}//clamptoground



void 
xBeastFight::setExtra(xSaveInfo * xs)
{
  xBeastAnim::setExtra(xs);

  xs->setInt("seeTime", seeTime);
  xs->setInt("bumpTime", bumpTime);
  xs->setInt("huntState", huntState);
  xs->setInt("fireCount", fireCount);
  xs->setInt("fireState", fireState);

  xs->setInt("hurtTurn", hurtTurn);
  
}//setextra

void 
xBeastFight::onYawPush(float yp)
{
 // printf("yawpush %0.5f \n", yp);
  ang += yp;
  //asleep = false; 
  if(asleep) { wakeUp(); }
}//onyawpush




//need this to be affected by movers
void 
xBeastFight::onPush(float ax, float ay, float az)
{
//  asleep = false; 

  float kx,ky,kz;
  kx=ax-pos.x; ky=ay-pos.y; kz=az-pos.z;

  pos.setValue(ax,ay,az);
  walk.pos = pos;

  //fix for getting defeated on elevator camera bug
  if (defeat) { return; }
  
  walk.drawPos.x += kx;
  walk.drawPos.y += ky;
  walk.drawPos.z += kz;

  if(asleep) { wakeUp(); }

}//onpush


void 
xBeastFight::walkMove(void)
{
  //todo -- those who dont walkmove
  //will need a seperate test now 
  //(so far all beasts use this one though)
   if (hp<=0.0f) { kill(); return; }


  //seperate knockmove? 
  if (knockCount > 0) 
  {
      wait = gt + 30; 
      reload = gt + 30;
      if (walk.onGround) { knockCount -= 1;  }
      if (vy > 8) { knockCount -= 1; } //jumppadhack
    if (knockCount <= 0)
    { 
      knockCount = 0;
      setAnim("getup"); 
      flags |= FR_BLOCK;
    }//endif2
  }//endif

 bool  inWater = isWaterAt(cx,cy,cz);
 if (inWater) { float ms; ms=0.91f; vx*=ms; vy*=ms; vz*=ms; }

 walk.vx= vx; walk.vy= vy; walk.vz=vz;

    walk.fall(0.3f);
     walk.decel(0.08f);
     walk.limitSpeed();
      walk.update();
      walk.updateDraw();
  onMoverId = walk.onMoverId;
  pos = walk.pos;
  vx=walk.vx; vy=walk.vy; vz=walk.vz;
  cx = pos.x; cy= pos.y; cz= pos.z;

  if (cy < wmap.min.y) { dead = true; return; } //fallen off map 
}//walkmove


void alertNear(int skipId, int team, float ax, float ay, float az, float r)
{
  xMultiGrid * m;  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1; 

  m = &mgrid;

  x0 = ax - r;   x1 = ax + r; 
  z0 = az - r;   z1 = az + r;
  y0 = ay - r;   y1 = ay + r;
  num = m->rectQuery(x0, z0, r+r, r+r);

  vcell = m->vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
      if (a->dead) { continue; }
       if (a->team != team){continue; }
          if (a->id==skipId) { continue; } 
        if (a->cx + a->xrad < x0) { continue; }         if (a->cx - a->xrad > x1) { continue; }           
        if (a->cz + a->zrad < z0) { continue; }        if (a->cz - a->zrad > z1) { continue; }
        if (a->cy + a->yrad < y0) { continue; }        if (a->cy - a->yrad > y1) { continue; } 
      
        if (a->hasFlag(FR_TARGET)==false){continue; }

        if ( seeCast(ax,ay,az,  a->cx, a->cy, a->cz) == false){continue;}
        a->wakeUp();
  }}//nextki
}//alertNear

 void 
 xBeastFight::think(void)
 {

  xActor * a;
  float dot;

  if (asleep)
  {
      a = getAct(playerId);
      if (a!=0)
      {
//        dot = (ori.getFrontX()*(a->pos.x-pos.x))+
//              (ori.getFrontY()*(a->pos.y-pos.y))+
 //             (ori.getFrontZ()*(a->pos.z-pos.z));
   
        dot = (ori.getFrontX()*(a->pos.x-pos.x)) + (ori.getFrontZ()*(a->pos.z-pos.z));
              
        if (lastAlert > gt) { dot = 9.0f; } //player made a loud sound nearby 
        if (dot > 0.5f)
        { 
          //check if reach head
          
          if ( seeCast(pos.x,pos.y+walk.standHeight-8.0f,pos.z,  a->pos.x, a->pos.y+48.0f, a->pos.z)) 
          { 
            targid = playerId; asleep = false; 
            seeTime = gt + 60;
            huntState = 1;
            gx = a->pos.x; gy = a->pos.y; gz = a->pos.z; 
            playSound3Name(wstr+"_notice",pos.x,pos.y,pos.z, 1.0f);
            alertNear(id, team, cx,cy,cz, 512);
            //fireCount = 200; //nah
            ang = getAng(gz-pos.z, gx-pos.x);
         } //endif5
        }//endif3
      }//endif
    return;
  }//endif

  if (wait > gt || reload > gt ) { return; } //firing -- dont change target pos

  //if (targid != playerId)  { if (mrand.getRand()<0.35f) { targid=0; }}
  
  a = getAct(targid);
  if (a == 0) { targid = playerId; return; }
  if (a->hp <= 0) { targid =0; return; } //target defeated

  //todo -- check lastalert
  //and see if its in fov view before setting seetime

  
  //todo -- for mechs this happens with walk direction
  //but it should with look direction

//nah this check should only happen if the seecast fails
  dot = (ori.getFrontX()*(a->pos.x-pos.x)) + (ori.getFrontZ()*(a->pos.z-pos.z));
  if (lastAlert > gt) { dot = 9.0f; } //player made a loud sound nearby 
  if (seeTime > gt) { dot = 9.0f; } //last seen was succesful
 
  if (dot > 0.25f) //use larger fov than first detect
// if ( seeCast(pos.x,pos.y,pos.z,  a->pos.x, a->pos.y, a->pos.z))
   if ( seeCast(pos.x,pos.y+walk.standHeight-8.0f,pos.z,  a->pos.x, a->pos.y+48.0f, a->pos.z)) 
   { gx = a->pos.x; gy = a->pos.y; gz = a->pos.z; huntState = 1; seeTime = gt + 60; } 
   else { if (targid!=playerId){targid=0;} } //dont follow enemy if not player
 
  //huntState: try to reach gx gy gz  if 1
 
 }//think





//more like huntthink but whatevers
void 
xBeastFight::huntMove(void)
{

  if (knockCount > 0) { ribPitch*=0.8f; fireCount = -150; fireState = 0; huntState = 0; return; }

  

 // printf("%d huntmove %d \n",gt, fireCount);

  //wait for aim before firing
  //wait a little more 
  if (fireState < 0){ fireState -= 1; if (fireState<-25){ fireState=1; } } 
  if (fireState > 0) { onFire(); wait=gt+50; return; }
  //if (walk.onGround == false) { return; }

  //if (wait > gt) { ribPitch*=0.9f; }
  if (fireState == 0 && wait < gt) {  ribPitch*=0.9f; }

  if ((gt+id)%80==0)
  {
    if (huntState == 1 && bumpTime < gt)
    {
      float d;
      d = getMagx(gx-pos.x, gz-pos.z);
      
      //dont look at player if too close
      if (seeTime > gt && d < 1024) {huntState = 0; }
      else 
      {
       ang = atan2f(gz-pos.z, gx-pos.x);
       if (d<128)
       { huntState = 0; }
      }
    }//endif2
  }//endif
  

//  if (bumpTime>gt && fireCount>0){fireCount-=1;}
  if (seeTime > gt) // && bumpTime < gt)
  {

        fireCount += mrand.getRand() * 5 + 1;

        if (fireCount < 330 && (gt+id)%16==0) { if (mrand.getRand()<0.1f) { fireCount = 330; printf("%d randfire %d  \n",gt,id); } }

        float d;
        d = getMagx(gx-pos.x, gz-pos.z);
        if (d > 2048 && fireCount<350 ) { fireCount += 3; } //fire more if far
        if (d < 512 && fireCount<350)  { fireCount += 15; if(fireCount>350){fireCount=350;} } //fire more if close
       
    
         if (fireCount > 350  ) 
         {
          xActor * a;
          a = getAct(targid);
          if (a==0){targid=0;fireCount=0;}
           gx = a->cx; gy= a->cy; gz= a->cz;
         }//endif3


         {
          //wait = gt+15;  
          //if (fireCount<378) //68) 
          { 
          ang = atan2f(gz-pos.z, gx-pos.x);
          pitch = getPitch(ang, cx,cy,cz, gx,gy-32,gz);

          if (pitch < -1.35f) { pitch = -1.35f; }
          else if (pitch > 1.35f) { pitch = 1.35f; }
          ribPitch +=  (pitch-ribPitch)*0.3f;

          } //endif5
        }//endif3

          if (fireCount >= 385) //95) //430)
          { 
            //printf("%d firecount %d  firestate %d   \n", gt, fireCount, fireState);
            if(fireState == 0) 
            { fireState = -1; setAnim("aim"); }
            fireCount=0; wait=gt+50;
          }//endif
         
    }//endif

}//huntmove



void 
xBeastFight::sprMove(float speed, float wf)
{

 
  if (knockCount > 0) { return; }

  //check walk onground?
  //check if not in pain? (but that might lose its current feel)
  gamex::xQuat tq;
  tq.rotYaw(-ang-1.57f);
//  ori.nlerp(ori, tq, 0.1f);
  ori.nlerp(ori, tq, 0.5f);
  ori.normalise();

  // ori.reset();
  // ori.rotYaw(-ang-1.57f);


  gamex::xVec3f v0, v1;
  float ms; ms = speed;
  if (dmgTime > gt || wait > gt) { vx*=0.8f; vz*=0.8f; return; }
  if (wait > gt) { return; }
  
   vx = cosf(ang)*ms;
   vz = sinf(ang)*ms;

//    walkFrame += 0.015f;
    walkFrame += wf;
     if (walkFrame >= 1.0f) { walkFrame = 0.0f;}



//bounce from walls
//and holes

  v0 = pos;
  v1 = v0;
  ms = walk.standHeight; //seems best
  v1.x += cosf(ang) * ms;
  v1.z += sinf(ang) * ms;
  v1.y += ms;

  if ((id+gt)%8==0)
  {
    xColOb * ob;
     // gatherColob(cx,cy,cz, walk.standHeight+80);
      gatherColobExt(cx,cy,cz, walk.standHeight+80, FR_DOOR); 
        ob = lineVecTest(&v0,&v1,1,true,-1,false,-1);
      if (ob!=0)
      {
        float dot;
           dot = cosf(ang)*ob->lastNorm.x + sinf(ang) * ob->lastNorm.z;
           dot *= 2.0f;
           ang = atan2f(sinf(ang)-(ob->lastNorm.z*dot), cosf(ang)-(ob->lastNorm.x * dot));
           bumpTime = gt + 50;
          // ang += mrand.getRand2();
      }//endif
  }//endif

  //check for ledge
   if (walk.onGround)
      {
        v0 = walk.pos;
        v1 = v0;
    
        v1.x += cosf(ang) * (walk.rad+64);
        v1.z += sinf(ang) * (walk.rad+64);
        v1.y -= walk.standHeight+80;
        wob.lineTest(&v0, &v1, 1.0f, true, -1, false);
        if (wob.bHit == false && walk.fallCount < gt)
        {

          xColOb * ob;
          gatherColob(cx,cy,cz, walk.standHeight+80);
          ob = lineVecTest(&v0,&v1,1,true,-1,false,-1);
          if (ob==0)
          {
           walk.fallCount = gt + 5;
           vx = 0; vz = 0;
           ang += 1.57f + 0.5f;
           bumpTime = gt + 50;
          }//endif3
        }//endif2
      }//endif


}//sprmove







static int jtest(gamex::xVec3f v0, gamex::xVec3f v1, float r, gamex::xVec3f &ret)
{
  float u;
  u = wcol.lineTest(&v0, &v1, r, true, -1, false);
  xActor * b;    xHitInfo xh;

  b = getActLine(v0.x,v0.y,v0.z, v1.x,v1.y,v1.z, r, playerId, playerId, -1, FR_MOVER, &xh);
  if (b!=0) 
  {   if (xh.t < u){ ret = xh.hitPos;  if (xh.lastNorm.y>0.5f) { return 1; } return 2; } }

  ret = v0 + (v1-v0)*u;
  if  ((u>=0.0f && u <= 1.0f) == false) { return 0; }
  if (wcol.lastTri != 0 && wcol.lastTri->ny > 0.5f) { return 1; }
  return 2; //hit wall
}//jtest





void 
xBeastFight::jumpMove(float speed, float wf, float climbh)
{
 if (knockCount > 0) { cmd = 0; return; }

 if (walk.onGround)
 {
  gamex::xQuat tq;
  tq.rotYaw(-ang-1.57f);
  ori.nlerp(ori, tq, 0.1f);
  ori.normalise();
 }//endif
  
 
 if (cmd==2)
  {
    vx = ori.getFrontX() * speed;
    vz = ori.getFrontZ() * speed;
    if (walk.onGround){cmd=0;}
  }//endif
  if (cmd == 1)
  {
    if (vy<=1.0f){ cmd=0; return; } //hit ceiling (elevator or something)
    vy = 10;
    gamex::xVec3f p0, p1;
    p0 = pos;
    p1 = p0; p1+= ori.getFront()*256;
    if (jtest(p0,p1, walk.rad, p0)==0)
    { cmd = 2; }
    return;
  }//endif

  
  gamex::xVec3f v0, v1;
  float ms; ms = speed;

  if (dmgTime > gt || wait > gt) { vx*=0.8f; vz*=0.8f; return; }
  if (wait > gt) { return; }

     vx = cosf(ang)*ms;
     vz = sinf(ang)*ms;
     
     if (walk.onGround)
     {
       if (animSpec == 2) { setAnim("land"); animSpec = 0; }
      walkFrame += wf; 
      if (walkFrame >= 1.0f) { walkFrame = 0.0f;}
     }//endif

/*
   if (walk.onGround && mrand.getRand()<0.01f)
   { vy=8; this->canJump = false; }
*/

  v0 = pos;
  v1 = v0;
  ms = walk.standHeight; //seems best
  v1.x += cosf(ang) * ms;
  v1.z += sinf(ang) * ms;
  v1.y += ms;

  if (walk.onGround)
  if ((id+gt)%8==0)
  {
    xColOb * ob;
 //     gatherColob(cx,cy,cz, walk.standHeight+80);
      gatherColobExt(cx,cy,cz, walk.standHeight+80, FR_DOOR); 
        ob = lineVecTest(&v0,&v1,1,true,-1,false,-1);
      if (ob!=0)
      {

        //todo
           //set jump based on distance to gy

          //if (walk.onGround && ( gy - 64 > pos.y) )
          
      
            float d;
            bool clipJump;
            clipJump = false;
            d = gy-pos.y+64;
            if (d > climbh) { d = climbh; }
            if (d<256){d=256; }
            
            if (checkCanClip(256.0f, d, d-128)) {clipJump=true;} else 
            {
              d = climbh;
              if (checkCanClip(256.0f, d, d-256)) {clipJump=true;}
            }//endif5

            if (climbh < 0.0f) { clipJump = false; }

            if (clipJump)
            { vy = 10; cmd = 1; setAnim("jump"); animSpec = 2; }

             /*
            //vy = 17;
             //dont jump if there is wall above
             float d;
              gamex::xVec3f p;
                p = quickTest(cx,cy,cz, cx,cy+800,cz);
                if (p.y >= cy+790){  vy = 17; setAnim("jump"); animSpec = 2; }
                */

           
           if (clipJump == false) // || vy<=-1.0f)
           {
              float dot;
             dot = cosf(ang)*ob->lastNorm.x + sinf(ang) * ob->lastNorm.z;
             dot *= 2.0f;
             ang = atan2f(sinf(ang)-(ob->lastNorm.z*dot), cosf(ang)-(ob->lastNorm.x * dot));
             bumpTime = gt + 50;
           }
          
          // ang += mrand.getRand2();
      }//endif
  }//endif

  //check for ledge
   if (walk.onGround)
      {
        v0 = walk.pos;
        v1 = v0;
    
        v1.x += cosf(ang) * (walk.rad+64);
        v1.z += sinf(ang) * (walk.rad+64);
        v1.y -= walk.standHeight+80;
        wob.lineTest(&v0, &v1, 1.0f, true, -1, false);
        if (wob.bHit == false && walk.fallCount < gt)
        {

          xColOb * ob;
          gatherColob(cx,cy,cz, walk.standHeight+80);
          ob = lineVecTest(&v0,&v1,1,true,-1,false,-1);
          if (ob==0)
          {
           walk.fallCount = gt + 5;
          //  if (walk.onGround) { vy = 13; setAnim("jump"); animSpec = 2; }
           //works better than the old one i guess
           if (checkSafeJump(1024, 0.3f, speed, 1024, true)) { }
           else if (checkSafeJump(768, 0.3f, speed, 1024, true)) { }
           else if (checkSafeJump(512, 0.3f, speed, 1024, true)) { }
           else
           {
             vx = 0; vz = 0;
             ang += 1.57f + 0.5f;
             bumpTime = gt + 50;
             
           }//endif5

          }//endif3
        }//endif2
      }//endif


}//jumpmove







//note -- goes up all way to ceiling 
//doesnt check possible holes in the way
 //idea: just use gy to see if there is a hole there
//linetest up, front, down 
//256.0f  2048.0f  (2048-256)
bool 
xBeastFight::checkCanClip(float d, float up, float down)
{

   gamex::xVec3f ret;
   gamex::xVec3f p0, p1;
   p0 = pos;   p1 = pos;
//   p1.y += 2048;
   p1.y += up;

   //setSkin(0); glColor4f(1,0,0,1);
   //drawLine5(p0.x,p0.y,p0.z, p1.x,p1.y, p1.z, 3);

   if (jtest(p0, p1, 3, ret) > 0)
   { p1 = ret; p1.y -= 128.0f; } //todo -- use standh?

   p0 = p1; 
   p1 += ori.getFront() * d; //256;
   //drawLine5(p0.x,p0.y,p0.z, p1.x,p1.y, p1.z, 3);
   if (jtest(p0, p1, 3, ret) > 0)
   { return false; } 

   p0 = p1; 
  // p1.y -= 2048;
//   p1.y -= (2048-256); //dont go all the way down (avoid small jumps)
   p1.y -= down;
   if (jtest(p0, p1, 3, ret) > 0)
   { 
     p1 = ret; p1.y += walk.standHeight; 
     //ok 
     //so.. how to come up?
     //just walk up wall?
     //jump up?
     //important -- need start velocity for jump
   //  if (p1.y > cy) { vy = 10; cmd = 1; setAnim("jump"); animSpec = 2; }
   // if (p1.y > cy) { vy = 9; }
     if (p1.y > cy) { return true;}
   }//endif
   return false;
 }//checkClip




//512  0.3f  9.0f  512
//checks forward by d distance  
bool 
xBeastFight::checkSafeJump(float d, float grav, float speed, float maxdown, bool makeTheJump)
{
  gamex::xVec3f dt;
  gamex::xVec3f p0, p1;
  float dx,dy;
  float kx, ky, kz;

  p0 = pos;  dt = pos;   
  dt += ori.getFront() * d;
  //    setSkin(0); glColor4f(1,0,0,1);
  //    drawLine5(p0.x,p0.y,p0.z, dt.x,dt.y,dt.z, 3);

  d = getMag(cx-dt.x, cz-dt.z);
  dx = speed;
  dy = (d/dx); //dist / speed
  dy *= grav; //0.3f; 
  dy *= 0.5f; //half

  ky = cy + (d / abs(dx)*0.5f)* dy * 0.5f;
  kx = cx + ori.getFrontX() * d * 0.5f;
  kz = cz + ori.getFrontZ() * d * 0.5f;

  /*
      glColor4f(0,0,1,1);
      drawLine5(p0.x,p0.y, p0.z, kx,ky,kz, 3);
      drawLine5( kx,ky,kz, dt.x,dt.y,dt.z, 3);
      drawLine5( dt.x,dt.y,dt.z, dt.x,dt.y-512,dt.z, 3);
  */
  gamex::xVec3f ret;
  bool safeLand;
      safeLand = false;

      //need to test first for going forward and up  
      p1.setValue(kx,ky,kz); 
      if (jtest(p0, p1, 3, ret) > 0) { /*ang += mrand.getRand()<0.5f?-1.3f:1.3f;*/ return false ; } 

      //reach land going down?
      //make sure its hitting ground though
      p0.setValue(kx,ky,kz); p1 = dt;
      if (jtest(p0, p1, 3, ret) == 1) { safeLand = true; }

      //no? -- test down
      if (safeLand == false)
      {
       p0 = dt; p1 = dt;      p1.y -= maxdown;
       if (jtest(p0, p1, 3, ret) > 0){ safeLand = true; }
      }//endif

      if (safeLand && makeTheJump) // && walk.groundTime > 30)
      {

         vy = dy; 
           if (ret.y < pos.y - (maxdown*0.5f)) { vy *= 0.5f; } //hack -- jumping down
         setAnim("jump"); animSpec = 2; 
      }//endif
      
  return safeLand;
}//isSafeJump





bool 
xBeastFight::checkSafeJump3(gamex::xVec3f targ, float maxd, float grav, float speed, float maxdown, bool makeTheJump)
{
  float d;
  gamex::xVec3f dt;
  gamex::xVec3f p0, p1;
  float dx,dy;
  float kx, ky, kz;
  gamex::xQuat q;
  
  d = (targ - pos).getMag();
  if (d > maxd) { d = maxd; }
  q.lookAtXYZ(pos.x,pos.y, pos.z, targ.x,targ.y,targ.z);

  p0 = pos;  dt = pos;   
  dt += q.getFront() * d;

  d = getMag(cx-dt.x, cz-dt.z);
  dx = speed;
  dy = (d/dx); //dist / speed
  dy *= grav; //0.3f; 
  dy *= 0.5f; //half

  ky = cy + (d / abs(dx)*0.5f)* dy * 0.5f;
  kx = cx + q.getFrontX() * d * 0.5f;
  kz = cz + q.getFrontZ() * d * 0.5f;

  gamex::xVec3f ret;
  bool safeLand;
      safeLand = false;

      //need to test first for going forward and up  
      p1.setValue(kx,ky,kz); 
      if (jtest(p0, p1, 3, ret) > 0) { return false ; } 

      //reach land going down?
      //make sure its hitting ground though
      p0.setValue(kx,ky,kz); p1 = dt;
      if (jtest(p0, p1, 3, ret) == 1) { safeLand = true; }

      //no? -- test down
      if (safeLand == false)
      {
       p0 = dt; p1 = dt;      p1.y -= maxdown;
       if (jtest(p0, p1, 3, ret) > 0){ safeLand = true; }
      }//endif

      if (safeLand && makeTheJump) // && walk.groundTime > 30)
      {

         vy = dy; 
           if (ret.y < pos.y - (maxdown*0.5f)) { vy *= 0.5f; } //hack -- jumping down
         setAnim("jump"); animSpec = 2; 
      }//endif
      
  return safeLand;
}//isSafeJump3


void 
xBeastFight::gotImp(float ax, float ay, float az)
{
  punchx += ax; punchz += az;
  vy += ay;
//  if (walk.onGround==false) { vx+=ax;vy+=ay; vz+=az; }
//  punchx += ax;  punchy += ay;  punchz += az;
  //vy=0;
}//gotimp


void 
xBeastFight::punchMove(void)
{
  if (getMagx3(punchx, punchy, punchz) <= 0.01f) { return; } 

  if (punchy < 0.1f && punchy > -0.1f) { punchy = 0.0f; }

  float ms;
    ms = 0.99f;
    //if (defeat) { ms = 0.95f; }
    punchx *= ms;    punchy *= ms;    punchz *= ms;
    //i forgot to make punch lose power
    //but then it seems they go through walls now
    walk.vx= punchx; walk.vy= punchy; walk.vz=punchz;
     walk.limitSpeed();  
        if (walk.onGround) { walk.decel(0.05f); }
     walk.update();
    punchx=walk.vx; punchy=walk.vy; punchz=walk.vz;
    onMoverId = walk.onMoverId;
    pos = walk.pos;
    cx = pos.x; cy= pos.y; cz= pos.z;

  if (cy < wmap.min.y) { dead = true; return; } //fallen off map 
}//punchmove



void 
xBeastFight::handPush(xActor * a)
{

   float d;
   float nx, nz, ny; float dot;

    nx = a->pos.x - pos.x;    
    ny = a->pos.y - pos.y;
    nz = a->pos.z - pos.z;
    
    d = sqrtf(nx*nx+ny*ny+nz*nz);
    if (d > (crad+a->crad)) { return; }
    if (d==0.0f) { return; }
    d = 1.0f / d;
  
    nx *= d;     ny *= d;     nz *= d;  
  float ms;
  ms = 3;
  nx*=ms; ny*=ms; nz*=ms;
    a->gotImp(nx,ny,nz);

}//handpush

void 
xBeastFight::setOri(gamex::xQuat q) 
{
  float ta;
  ta = atan2f(q.getFrontZ(), q.getFrontX());
 // ta = -ta-1.57f;
  walk.ori.reset();
  walk.ori.rotYaw(ta);
  ori = walk.ori;
  ang = ta;

}//setori


bool 
xBeastFight::handCol(xActor * a)
{ 

  if (a->specType == ST_WARP || a->specType == ST_WARP_MONSTONLY )
  { if (warpAct(this, a->id, a->wtag)) { /* wait = gt+30;*/ } return true; } 

  if (a->hasFlag(FR_PUSHABLE)) 
  { handPush(a); }

  if (a->hasFlag(FR_KNOCKABLE) && a->hasFlag(FR_BLOCK) )
  {

     if (knockCount > 0)
     {
       if (walk.onGround == false)
       if (getMagx3(punchx, punchy, punchz) > 3.0f)
       {
        // printf("%d %d knockother %0.2f \n",gt,id,getMagx3(punchx, punchy, punchz) );
         a->gotImp(punchx, 0.0f, punchz);
         punchx *= 0.2f;
         punchz *= 0.2f;
         a->knockOut();
       }//endif5
     }//endif3
   }//endif

  if (a->hasFlag(FR_BLOCK)) {
     if (wait > gt) { return true;}
     if (a->hp<=0.0f){return true;}
      float nx, nz; float dot;
      gamex::xVec3f p;
      p = a->pos;
      nx = pos.x - p.x;
      nz = pos.z - p.z;
      float d;  d = getMag(nx,nz);
      if (d > (crad+a->crad)) { return true; }
      if (d==0.0f) { return true; }
      //if (d<8.0f){return true;} //warped onto
      nx/=d; nz/=d;  
      dot = nx*vx + nz*vz;
      dot *= 2.0f;
      if (dot < 0.0f) 
      { vx -= nx * dot;  vz -= nz * dot;
        ang = atan2f(vz,vx);
       // printf("beast bounce %d %d  \n", id, a->id);
      }
      if(a->hasFlag(FR_WAKEABLE)) { a->wakeUp(); }
   }//endif


  return true;
}//handcol


void 
xBeastFight::advHit(float d, int aid, int mid)
{

//  if (hp < 0.0f ) { return; }

/*
//ok this works
  xBone * xb;
  xb = mySkel.getBone(mid);
  xb->scale = 0.0f;
*/

  //some bones take more damage, some less
  //but if you defeat it any way dont add that extra
   //(dont gib on head shot)
  float t; 
  t = getBoneDmg(mid);

// if (specType == ST_AKIMBOMAN)
// { printf("hit bone %d  mid %d  head %d  d %0.2f  t %0.2f \n",id, mid, obj->headId, d, t);}

  //sniper shot hacked in with exact damage for now
  if (mid == obj->headId && (d > 25.050f && d < 25.053f) ) 
  { 
     dmgTime = gt + 80;  headHp -= d * t; 
   // printf("head shot %d %d %0.2f \n", gt,id,headHp);
    if (headHp <= 0.0f)
    {
      if (bFatalHeadShot) {hp = -1.0f;} 
      d=0.0f; 
      group = -1; //attack back anything
      team = 13; //attack anything
      if (knockCount<=0){onHeadShot();} 
      if (bFatalHeadShot == false) { knockOut(); }
    }//endif3
  }//endif


  if (hp - d < 0.0f)   {     t = 1.0f; }
  d *= t; 

  //printf("%d advhit %0.2f %0.2f  mid:%d \n",gt,d, getBoneDmg(mid), mid);

  hp -= d; 

  //remove head on headshot
  //also means removing head parts with headshot
  //aka the antennas and such
  //new -- seperate hp for head 
    dmgTime = gt+20; 
   

   if (hp<=0.0f) { asleep = false; return; }
  //if the monster is defeated here
  //rest of the shotgun bullets
  //wont affect its speed
 //  if (hp<=0.0f) { kill(); return; }

  
  asleep = false;

  if (knockCount <= 0) 
  { 
   if (hurtTurn == 0)
   { setAnim("hurt"); } 
   else { setAnimAlt("hurtb", "hurt"); }
   hurtTurn = (hurtTurn == 1) ? 0:1;
   //blendTime = 0.5f;
  }//endif

  xActor * a;
  a = getAct(aid);
  if (a!=0)
  {  
    if(a->group<0||group<0){ targid = aid; }
    else if (a->group != group) {  targid = aid;  } 
  }//endif

  if (knockCount<=0)
  {
   if (lastAccum > gt) { accumDmg += d;  }
   else { lastAccum = gt+1; accumDmg = d; }
  }//endif

     //on kick wait more before attacking
//    if (d > 40.0f) { printf("%d %d knockout damage %0.2f \n",gt,id, d); knockOut(); }

  //stop firing on too much damage
   if (accumDmg > 19.0f) { fireState = 0; fireCount = 0;     dmgTime = gt + 60;  this->animSpeed*=0.5f; }

   if (mid != obj->headId)//dont get knocked out from headshot
   if (accumDmg > 43.0f) { /*printf("%d %d knockout damage %0.2f %0.2f \n",gt,id, d, accumDmg);*/ knockOut(); }

}//advhit


void 
xBeastFight::respawn(void)
{
  knockCount = 100;
  setAnim("dland");
  curFrame = endFrame;
   blendTime = 0.0f;
   dmgTime = gt + 60; 
   reload =  gt + 60;
   wait = gt + 50;

   remFlag(FR_BLOCK);
   asleep = false;
}//respawn


void xBeastFight::knockOut(void)
{
  if (hasFlag(FR_KNOCKABLE)==false){return;}
  if ( knockCount > 0) { return; }

  remFlag(FR_BLOCK);

  setAnim("knockout");


 // wait = gt + 100;
//  printf("%d knockout %d ",gt, id); 
  dmgTime = gt + 60; 
  reload =  gt + 60;
  wait = gt + 50;
//  knockCount = 60;
//  if (vy<0){vy=1;}
  vy = punchy; if (vy < 7) { vy = 7; }
  punchy = 0.0f;
  knockCount = 3;
  knockCount = 50;
  seeTime = 0;
  ang = atan2f(ori.getFrontZ(), ori.getFrontX());

}//knockout

void 
xBeastFight::wakeUp(void)
{
  remFlag(FR_WAKEABLE);
  if (asleep== false){return;}
 // printf("%d wakeup %d \n", gt, id);
  asleep = false;
  targid = playerId;
//  flags &= ~FR_WAKEABLE;
  // fireCount = 150; //nah
   seeTime = gt+80;
   wait = gt+60;
   xActor * a;
   a = getAct(playerId);
   if (a!=0)
   { gx=a->pos.x; gy=a->pos.y; gz=a->pos.z; 
      ang = getAng(gz-pos.z, gx-pos.x);
   }//endif
   //gy=pos.y; //dont look up

}//wakeup



void 
xBeastFight::render(void)
{
  /*
  //rendering the characters seem to be a mayor speed problem 
  //does skeleton ones really faster?
  setSkin(0); 
   glColor4f(1, 1, 1, 1);
  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  return;
  */

  xBeastAnim::render();

  if (bDebug && isKeyDown(KEY_G))
  {
    setSkin(0); glColor4f(1,0,0,1);
      xDraw::drawCube3(walk.pos.x,walk.pos.y,walk.pos.z, walk.rad,walk.rad,walk.rad);
      xDraw::drawCube(walk.pos.x-4,walk.pos.y,walk.pos.z-4,8,-walk.standHeight,8);
  }//endif
}//render

void 
xBeastFight::onFire(void)
{
  fireState = 0; 
}//onfire


void 
xBeastFight::update(void)
{
 

    huntMove();
    sprMove(3.0f, 0.015f);

    punchMove();
    walkMove();
    updateAnim();

 
   checkCol(); 

  putInGrid();
  
  
  drawPos = walk.drawPos;
  drawPos.y += drawOffy;

  
}//update


