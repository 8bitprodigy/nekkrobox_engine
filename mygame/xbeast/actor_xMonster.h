

#pragma once

#define STATE_STIFF      -3
#define STATE_DEFEAT     -1
#define STATE_ROAM        0
#define STATE_LOOKTARGET  1
#define STATE_NOTICE      3
#define STATE_DORMANT     500
#define STATE_DEAF        501
#define STATE_AWARE       502 //dormant but can see in 360 deg


class xMonster : public xActor 
{
public:
  xWalk5 walk; 
  gamex::xVec3f targPos;
  bool targValid; //can see target
  bool targMove; //move towards targpos
  float drawAng; 
  int bumpTime; 
  int stateCount; //state counter

  xMdx4 * meshPtr;

public:
  void setExtra(xSaveInfo * xs);
public:
  xMonster(void);
  void init(void);
  void update(void);
  void think(void);

  void onYawPush(float yp);
  void onPush(float ax, float ay, float az);

  void setPos(float ax, float ay, float az);

  void handBlock(xActor * a);
  bool handCol(xActor * a);

  void advHit(float d, int aid, int mid);

  void gotImp(float ax, float ay, float az);
  
  void onKilled(void);

public:
  void render(void);

public:
  void findTarget(void);
public:
  void gotCmd(std::string str);

public:
  virtual void updateState(void);
  virtual void handFire(void);
  virtual bool isFireBlocked(void);
  virtual void onTouch(xActor * a) {}
  virtual void onLand(xActor * a) {}
};//xMonster

REG_ACT_FOR_LOAD(xMonster)


void 
xMonster::setPos(float ax, float ay, float az) 
{
  cx=ax;cy=ay;cz=az;
  pos.setValue(cx,cy,cz);
  walk.pos=pos;
  walk.drawPos = pos;
}//setpos

void 
xMonster::onYawPush(float yp)
{
 // printf("yawpush %0.5f \n", yp);
  ang += yp;
  drawAng += yp;
  //asleep = false; 
  //if(asleep) { wakeUp(); }
}//onyawpush

void 
xMonster::onPush(float ax, float ay, float az)
{
//  asleep = false; 

  float kx,ky,kz;
  kx=ax-pos.x; ky=ay-pos.y; kz=az-pos.z;

  pos.setValue(ax,ay,az);
  walk.pos = pos;

  
  //fix for getting defeated on elevator camera bug
  //if (defeat) { return; }
  
  walk.drawPos.x += kx;
  walk.drawPos.y += ky;
  walk.drawPos.z += kz;

  //if(asleep) { wakeUp(); }
  if (state == STATE_DORMANT)
  { gotCmd("wake"); }


}//onpush


void 
xMonster::setExtra(xSaveInfo * xs)
{
 xs->setWalk5("walk", walk);

 xs->setFloat("drawAng", drawAng);
 xs->setVec3f("targPos", targPos);
 xs->setBool("targValid", targValid);
 xs->setBool("targMove", targMove);

 xs->setInt("bumpTime", bumpTime);
 xs->setInt("stateCount", stateCount);

 xs->setMdxPtr("meshPtr", &meshPtr);

}//setextra

xMonster::xMonster(void)
{

  drawAng = 0.0f;
  targValid = false;
  targMove = false;

  bumpTime = 0;
  stateCount = 0;

  walk.feetRad = 24.0f; 
  walk.standHeight = 96.0f;
  walk.clampExtra = 128.0f - walk.standHeight;
  walk.ceilmode = 1; 
  walk.rad = 32.0f;
  walk.crouchHeight = 43.0f;
  walk.clampGround = true;
  walk.autoCrouch = false;
  walk.useVator = false;
  walk.useDoor = true;

  crad = walk.rad;

  xrad=yrad=zrad=crad;
  yrad = walk.standHeight; // 64.0f + walk.rad;
  drawOffy = -yrad;


  team = 3;
  flags |= FR_SHOOTABLE;
  flags |= FR_BLOCK;
  flags |= FR_TARGET;
  flags |= FR_USEDOOR;
  flags |= FR_TRIGABLE;

  matter = MATTER_FLESH;

  

  specType = ST_BEAST;

  group = 3;

  requestMesh("monster_defeat");
  requestMesh("monster");
  meshPtr = getMeshByName("monster");
  hp = 100.0f;
  dmg = 25.0f; //bullet damage

  state = STATE_DORMANT;

}//ctor

void 
xMonster::init(void)
{
  cy += yrad +1;
  pos.setValue(cx,cy,cz);
  walk.pos = pos;
  walk.drawPos = pos;

  ang = atan2f(ori.getFrontZ(), ori.getFrontX() );
  drawAng = ang;

  walk.ownerid = id;
  
  getLmapRgba(pos, rgbax);
}//init


void 
xMonster::updateState(void)
{
 float ms; ms = 1.0f;

  ms = 0.99f;
  vx*=ms; vz*=ms; vy-=0.3f;


 if (state == STATE_ROAM)
 {
   if (walk.onGround || onActorId > 0)
   { 
    wallhit = 0;
    onActorId = -1;
     checkCol();
     if (wallhit > 0)
     { ang = atan2f(vz,vx); ang += 0.5f; bumpTime = gt + 20; }

     walk.adot = 2.0f;

     if (walk.wallHit)
     { ang = atan2f(vz,vx); ang += 0.5f; bumpTime = gt + 20; }

     if (walk.onGround   &&  walk.edgeTest(ang))
     { vx = 0; vz = 0;  ang += 1.57f + 0.5f; bumpTime = gt + 20; }

     
     ms = 5.0f;
    vx = cosf(ang) * ms;
    vz = sinf(ang) * ms;
    walkFrame += ms * 0.1f;

     drawAng = angLerp(drawAng, ang, 0.1f, 0.1f);

   }//endif3


   stateCount += 1;
   if (targValid) { stateCount += mrand.getRand() * 5; }
   if (stateCount >= 200)
   { state = STATE_LOOKTARGET; stateCount = 0; }
   return;
 }//endif
 

 if (state == STATE_LOOKTARGET)
 {
   ms = 0.9f;
   vx *= ms; vz *= ms;
   ang = atan2f(targPos.z-pos.z, targPos.x-pos.x);
   drawAng = angLerp(drawAng, ang, 0.1f, 0.1f);

   stateCount += 1;
   if (targValid == false) { state = STATE_ROAM; return; }
   if (stateCount >= 150)
   { state = STATE_ROAM; stateCount = 0; }

   if (stateCount == 50)
   {
     if (isFireBlocked())
     { state = STATE_ROAM; stateCount = 180; return; }

     handFire();
   }//endif

   return;
 }//endif

 if (state == STATE_DEFEAT)
 {
    vx = 0.0f;    vz = 0.0f;
    vy = 5.0f;
    flags = FR_EXPLOABLE;
    state = STATE_STIFF;
    meshPtr = getMeshByName("monster_defeat");
    return;
 }//endif

 if (state == STATE_NOTICE)
 {
   state = STATE_ROAM;
   stateCount = mrand.getRand()*100;
   return;
 }//endif

 if (state == STATE_STIFF)
 {
   return;
 }//endif

}//updatestate


bool
xMonster::isFireBlocked(void)
{
  xActor * a;

  a = getActLine(pos.x,pos.y,pos.z, targPos.x,targPos.y,targPos.z, 
    32.0f, id, -1, -1, FR_TARGET | FR_BLOCKAIM, 0);
  if (a == 0) { return false; }
  if (a->hasFlag(FR_BLOCKAIM)) { return true; }
  if (a->team==team && a->id!=targid) { return true; }
  return false;
}//isfireblocked

void 
xMonster::handFire(void)
{
     float ms;
     xActor * a;
     gamex::xVec3f p;
     gamex::xQuat q;
     ms = 20.0f;
     p = pos;
     q.lookAtXYZ(pos.x,pos.y,pos.z, targPos.x,targPos.y,targPos.z);
     q.normalise();

     a = new xPurpBall();
         a->cx=p.x; a->cy=p.y; a->cz=p.z;
          a->punchx=2.0f;  a->punchy=0.5f;
         a->vx=q.getFrontX()*ms;
         a->vy=q.getFrontY()*ms;
         a->vz=q.getFrontZ()*ms;
         a->team=team;
         a->ownerid=id;
         a->group = group;
         a->ori = q;
         a->dmg = dmg; //27.0f;
         a->scale = 1.0f;
         a->hp=300;
        addAct(a);

    int i;
    for (i=0;i<4;i+=1)
    {
      a->update(); if (a->dead){break;}
    }//nexti

    xActor * b;
      b = new xLight();
      b->ownerid = a->id;
      b->rgba[0] = a->rgba[0]; 
      b->rgba[1] = a->rgba[1]; 
      b->rgba[2] = a->rgba[2];
      b->xrad=200.0f;
    addAct(b);
}//handfire

void 
xMonster::update(void)
{
 float ms;



 //printf("%d xmonster update %0.2f \n", gt, vy);

 //ms = 0.99f;
 //vx*=ms; vz*=ms; vy-=0.3f;
 onMoverId = -1;

 updateState();

 walk.vx = vx; walk.vy = vy; walk.vz = vz;
  walk.update();
  walk.updateDraw();
 vx = walk.vx; vy = walk.vy; vz = walk.vz;
 if (onMoverId < 0)
 { onMoverId = walk.onMoverId; }

 if (getMagx3(punchx,punchy,punchz)>0.1f)
 {
  ms = 0.95f;
  punchx *= ms; punchy *= ms; punchz *= ms;
  walk.vx = punchx; walk.vy = punchy; walk.vz = punchz;
  walk.update();
  punchx = walk.vx; punchy = walk.vy; punchz = walk.vz;
 }//endif

 pos = walk.pos;
 cx = pos.x; cy = walk.drawPos.y; cz = pos.z;
 



 putInGrid();
}//update


void
xMonster::findTarget(void)
{
  xActor * a;
  a = getAct(targid);

  targValid = false;
  if (a == 0) { targid = playerId;  return; }
  if (a->hp <= 0.0f) { targid =  targid==playerId ? -1 : playerId;  return; }


  if (state == STATE_DORMANT || state == STATE_DEAF || state == STATE_AWARE)
  {
    float dot; float dx, dz; float d;

    dx = (a->pos.x - pos.x);
    dz = (a->pos.z - pos.z);
    d = sqrtf(dx*dx+dz*dz);
    if (d==0.0f) { d = 0.001f; }
    dx /= d; dz /= d;
    dot = cosf(ang) * dx  + sinf(ang) * dz;
    //printf("%d %d dot %0.2f  ---- %0.2f  %0.2f %0.2f \n",gt,id, dot, ang, cosf(ang), sinf(ang));

    //player made a loud sound nearby 
    if (state != STATE_DEAF && lastAlert > gt) { dot = 9.0f; } 
    if (state == STATE_AWARE) { dot = 9.0f; }

    if (dot < 0.0f) { return; }
  }//endif

  //check for center or top of head with raycast
  float h;
  h = mrand.getRand()<0.5f ? 0.0f : yrad;
  
  if (seeCast(pos.x,pos.y+h,pos.z,  a->pos.x, a->pos.y+h, a->pos.z))
  {
   // printf("%d seecast %d   state  %d   ang %0.2f \n", gt, id, state, ang);
     targValid = true; targMove = true; 
     targPos = a->pos;
     
     //correct height
     //target position on floor + our height
     targPos.y =  a->cy - a->yrad;
     targPos.y += walk.standHeight;
  }//endif

  if (targValid && state >= STATE_DORMANT) { state = STATE_NOTICE; }

}//findtarget

void 
xMonster::think(void)
{
  if (state < 0) { return; }


  findTarget();

 
  //move towards target
  if (targMove && bumpTime < gt && mrand.getRand()<0.25f )
  {
    //printf("%d %d  wtf  %d \n",gt,id, (targMove?1:0));
    ang = atan2f(targPos.z-pos.z, targPos.x-pos.x);
    if (getMagx(targPos.x-pos.x, targPos.z-pos.z)<128.0f)
    { targMove = false; }
  }//endif


  //if (walk.onGround) { vy = 6.0f; }

  //vy = 6.0f;

}//think



void 
xMonster::handBlock(xActor * a)
{

  float d; float dot;
  gamex::xVec3f norm;

  norm  = pos - a->pos;

 // printf("%d monster handblock  %d \n ", gt, id);

    d = getMag(norm.x, norm.z); 
    if (d > (crad+a->crad)) { return; }


    //on top of blocker
    if (cy-yrad+16.0f > a->cy + a->yrad)
    { if (vy<0.0f) {vy=0.0f;  } 
      onMoverId = a->onMoverId; onLand(a);
      onActorId = a->id;
      return; 
    }
   


    //below blocker
    if (a->cy - a->yrad >= cy + yrad ) { return; } 

    if (d==0.0f) { return; }
     norm.x /= d;
     norm.z /= d;
    dot = norm.x*vx + norm.z*vz; 
   
    if (dot < 0.0f) 
    { 
      if (a->state == STATE_DORMANT)  {  a->gotCmd("wake");  }

      onTouch(a);
      wallhit = 1;
      vx -= norm.x * dot;  
      vz -= norm.z * dot;
    }//endif

}//handblock


bool 
xMonster::handCol(xActor * a)
{

  if (a->hasFlag(FR_BLOCK)) { handBlock(a); }

  return true;
}//handcol


void 
xMonster::advHit(float d, int aid, int mid)
{

  hp -= d;
  if (hp <= 0.0f && state >= 0) 
  {
    if (state != STATE_DEFEAT)
    {
       sendTagMsg(dtag, id, "open");
    }//endif3

    state = STATE_DEFEAT; 
  
  }//endif

  if (hp < -50.0f) { kill(); }

  if (state >= STATE_DORMANT) { state = STATE_ROAM; }

}//advhit

void 
xMonster::gotImp(float ax, float ay, float az)
{
  if (ay < 0.0f ) { ay = 0.0f; }

  punchx += ax;
  punchy += ay;
  punchz += az;

}//gotimp



void 
xMonster::render(void)
{
  //xActor::render();

   if (isVisible(cx,cy,cz, yrad+yrad)==false) { return; }

  if (state >= 0) { addShadow(id, pos.x,pos.y,pos.z, 8.0f, 64.0f, 0, 1.0f);  }

  if (debugView)
  {
    setSkin(0); 
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
     xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
   
   glColor4f(1,0,0,1);
     xDraw::drawCube3(walk.pos.x,walk.pos.y,walk.pos.z, walk.rad,walk.rad,walk.rad);

    setSkin(0);
      if (targValid) { glColor4f(0,1,0,1); }
      else { glColor4f(1,1,0,1);  }
      xDraw::drawCube3(targPos.x,targPos.y, targPos.z, 16,16,16);
  }//endif   

  xMdx4 * mesh;
//   mesh = getMeshByName("monster");
   mesh = meshPtr;
  if (mesh == 0) { return; }

  if ((id+gt)%15==0) { getLmapRgba(pos, rgbax); }

  enableLight();
     
    //glColor4f(0.5,0.5,0.5,1);
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f);
    gamex::xQuat q;
     q.rotYaw(-drawAng-1.57f);
    
     setSkin(mesh->skin);
      drawMesh(mesh, pos.x, walk.drawPos.y+drawOffy, pos.z, &q, 1.0f,0,0);
    
  disableLight();




}//render


void 
xMonster::onKilled(void)
{
  gameSound3Name("gib",cx,cy,cz, 0.5f);

  bloodSplash(this, pos);

 xActor * a; int i;

  for (i=0;i<8;i+=1)
  {
     a = new xGib();
       a->cx = cx;
       a->cy = cy;
       a->cz = cz;
       a->vx = mrand.getRand2()*18;
       a->vy = mrand.getRand()*9+5;
       a->vz = mrand.getRand2()*18;
       a->cx += a->vx * 5.0f;
       a->cy += a->vy * 5.0f;
       a->cz += a->vz * 5.0f;
       a->hp = 1.0f + mrand.getRand()*3.0f;

       a->scale = 0.50f;
       a->scale +=  mrand.getRand()*0.5f;

       //a->rgba[0] = rgba[0] * rgbax[0];
       //a->rgba[1] = rgba[1] * rgbax[1];
       //a->rgba[2] = rgba[2] * rgbax[2];
       a->hp = 1.0f + mrand.getRand()*3.0f;
        a->ori.rotYaw(mrand.getRand()*6.28f);
        a->ori.rotPitch(mrand.getRand()*6.28f);
      addAct(a);
      gibList.addId(a->id);
  }//nexti
}//onkilled


  
void 
xMonster::gotCmd(std::string str)
{
  printf("%d  monster %d got cmd %s \n",gt,id, str.c_str() );
  state = STATE_ROAM;
  targPos.x = pos.x + cosf(ang) * 128;
  targPos.z = pos.z + sinf(ang) * 128;
  targPos.y = pos.y;
  asleep = false;
  targMove = true;

}//gotcmd


