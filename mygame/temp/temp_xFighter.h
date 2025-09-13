

#pragma once


class xFighter : public xBeast
{
public:
  xFighter(void);
  void update(void);
  void control(void);
  void think(void);
  bool handCol(xActor * a);

  void advHit(float d, int aid, int mid);
  void wakeUp(void);

public:
  void handFire(void);  
  
public:
  void render(void);

};//xFighter

REG_ACT_FOR_LOAD(xFighter)

xFighter::xFighter(void)
{
  skin = 0;
  team = 5;

  flags = FR_SHOOTABLE;
  flags |= FR_BLOCK;
  flags |= FR_TARGET;
  flags |= FR_USEDOOR;


  hp = 150.0f;

  crad = 24;
    walk.rad = crad;
    walk.standHeight = crad+8;
    walk.crouchHeight = crad;
    walk.feetRad = crad*0.5f;

  walk.useDoor = true;

  walk.clampGround = false;

  xrad=yrad=zrad=crad;
//  yrad = 128*0.5f;
  yrad = 32.0f;


  //dmg = 12.0f;
  dmg = 38.0f;

  matter = 1;

  moveAng = 0.0f;
  moveMode = 0;

  moveMode = -1;
  asleep = true;

  //wstr = "sphere64";
  wstr = "flyhead";

//  mgroup = 5;
  //mgroup = 13;
  mgroup = -1;

}//ctor

void 
xFighter::wakeUp(void) 
{
  if (asleep == false) { return;}
  asleep = false;
  targid = playerId;
  moveMode = 0;

  //they still get stuck at glasses.. but why??
  printf("%d wakeup %s - %0.2f %0.2f %0.2f \n", gt, wname.c_str(), gx,gy,gz);

  xActor * a;
  a = getAct(targid);
  if (a!=0)
  {
    gx = a->pos.x;
    gy = a->pos.y; 
    gz = a->pos.z;
  }//endif

}//wakeup


void 
xFighter::think(void)
{ 
  if (defeat) {return; }

  if (moveMode == 1 ) { return; }

  int prevtargid;
  prevtargid = targid;

  int i;
  i = 0;
  if (targid<=0) { i = playerId; }
  if (i>0) { targid = i; }

  xActor * a;
  a = getAct(targid);
  if (a==0){ targid=0; return; }

  //dont lose target if cannot see 
  
  float ta;
  ta = atan2f(a->cz-cz, a->cx-cx);
  if (prevtargid == 0 && angDot(ang, ta) < 0.0f) {   return; }
  if (canSee(a->pos.x,a->pos.y,a->pos.z, pos.x,pos.y,pos.z)==false){ angry = false; return; }

  //check if there is a mover blocking activation
  if (asleep)
  {
    xActor * b;
     b = getActLine(a->pos.x,a->pos.y,a->pos.z, pos.x,pos.y,pos.z, 2.0f, -1, -1, -1, FR_BLOCKVIEW, 0);
      if (b!=0 ) { targid=0;return;}
  }//asleep

  if (moveMode < 0) { moveMode = 0; }
  if (asleep) { playSound3Name("notice", pos.x, pos.y, pos.z, 1.0f); }
  if (asleep) { printf("%d activating %s \n", gt, wname.c_str()); }
  asleep = false;

  gx = a->pos.x;  gy = a->pos.y;   gz = a->pos.z;
  angry = true;

  float d;
  d = getMag3(a->cx-cx, a->cy-cy, a->cz-cz);
  if (d > 1024)  {  moveAng = ta; if(d<2048){ moveAng += mrand.getRand()<0.5f?-0.5f:0.5f; } }
  if (d < 256)  {  moveAng = ta + 3.1415f; moveAng += mrand.getRand2()*0.6f; }

}//think


void 
xFighter::advHit(float d, int aid, int mid)
{
 if (asleep) { noiseAlertXZ(pos.x, pos.y, pos.z, 4096, team, 8); } asleep = false;
 

 hp -= d;
 if (hp<=0) { kill(); printf("%d smoked %s \n", gt, wname.c_str()); return; }
 if (hp<=0 && defeat == false)
 { 
   noiseAlertXZ(pos.x, pos.y, pos.z, 1024, team, 8); 
   curFrame=0.0f; wstr = "torso_defeat4"; flags=0; defeat = true; 
    playSound3Name("splat", pos.x, pos.y, pos.z, 1.0f);
  return;
 }//endif

 if (d <=0.0f) { if (moveMode<0){moveMode=0;} return; }
 if (defeat) { return; }

 
   // if (dmgTime < gt && moveMode != 2)
  { playSound3Name("gothit", pos.x, pos.y, pos.z, 1.0f); }
  //wstr = "torso_pain"; 
  dmgTime = gt+10;  moveMode = 2; 


 xActor * a;
 //hack -- player team to not attack each other
  a = getAct(aid);
  if (a!=0) { if(mgroup>0&&a->mgroup==mgroup){return;} if (a->team==1 && team == 1) { aid = targid; } }
//  if (a!=0) {  if (a->team==1 && team == 1) { aid = targid; } }
  targid = aid;


}//advhit


    
void 
xFighter::control(void)
{ 

  if (defeat) { return; }

  vx*=0.99f;
  vz*=0.99f;


  gamex::xQuat tq;
  tq.lookAtXYZ(pos.x,pos.y,pos.z, gx,gy,gz);  
  ori.nlerp(ori, tq, 0.1f);
  ori.normalise();

   //ta = getAng(vz,vx);
  float ta;
  float ms; 
  float dot;

  if (moveMode == 2)
  { if (dmgTime <gt) {moveMode=0;} }

  if (moveMode == 1)
  { 
    vx*=0.95f; vz*=0.95f;
    wait += 1; if (wait>=160){ moveMode = 0; wait = 0;}
    if (wait < 20)
    { moveAng = getAng(gz-cz, gx-cx);
      ang = angLerp(ang,moveAng,0.2,0.2); 
    }
    //if (wait == 21) {  ori.lookAtXYZ(pos.x,pos.y,pos.z, gx,gy,gz); }
    //move backward before shooting forward
    if (wait>21&&wait<50){vx=cosf(moveAng)*-3.0f;vz=sinf(moveAng)*-3.0f; }
    //if (wait > 30 && wait < 60 && reload < gt) 
    //if (wait==50)
    if (wait > 50 && wait < 150 && reload < gt)
    {
     // why does  glass acts like flypaper on these guys??
     //  any mover acts like flypaper.. 
      //update: its the movers pushmove, it also does it on the player
     

       handFire();
      //ori.rotRoll(0.1f);
     
    }//endif2
  }//endif

/*
  if (moveMode == 0)
  {
    ms = 0.1f;
    vx += ori.getFrontX()*ms;
    vy += ori.getFrontY()*ms;
    vz += ori.getFrontZ()*ms;
 
    wait += mrand.getRand()*3;
    if (wait>=150) {wait = 0; moveMode=1;}

    return;
  }//endif
*/

  if (moveMode == 0)
  {
    ta = moveAng;

 
    ms = 0.1f;
    
     vx += cosf(ta)*ms;
     vz += sinf(ta)*ms;
     //printf("%d id %d  ang %0.2f vxvz %0.2f %0.2f \n",gt,id,moveAng,vx,vz);

     if (gy> pos.y+10){vy+=0.13f;}
     else if (gy<pos.y-10) { vy+=-0.13f;}
     else { vy-=0.1f; if (vy<-0.3f){vy+=0.5f;}}
     //else { vy*=0.8f; if (mrand.getRand()<0.3f) {vy+=mrand.getRand2()*0.3f;} }



    wallhit=0;

    ang = angLerp(ang,moveAng,0.1,0.1);
      if (targid > 0) // && angDot(ang, ta)>0.5f)
      { 
        //wait += 1;
        wait += mrand.getRand()*3;
        if (wait>=150) { wait =0; moveMode = 1; } 
        /*
        {
          xActor * b;

          //dont start shooting if there is a door in the way
          //todo -- special getactline (ignores glass, checks for doors in the way)
          //update -- just use a different flag ?
          b = getActLine(pos.x,pos.y,pos.z, gx,gy,gz, 2.0f, -1, -1, -1, FR_MOVER, 0);
          if (b!=0 && (b->hasFlag(FR_GLASS)==false)) { wait = 110; }
          else 
          { wait =0; moveMode = 1; }
        } 
        */
      }//endif


        gamex::xVec3f v0, v1;
        ta = getAng(vz,vx);
        v0 = walk.pos;
        v1 = walk.pos;
        v1.x += cosf(ang) * (walk.rad + 32.0f);
        v1.z += sinf(ang) * (walk.rad + 32.0f);

        //todoopt
        //only do actor or world test if walk reports a wallhit?
        //update: works alright thats good

        //test against world and edge mesh
        xColOb * ob;
        xActor * a;
         //test against a mover first
        ob = 0;
        if (walk.wallHit)
        {
          //printf("%d %d wallhit test \n", gt, id);
         a = getActLine(&v0, &v1, walk.rad, -1, -1, FR_MOVER, -1, 0);
         if (a==0){ob=0;} else { ob = a->getColob(); }         
         if (ob == 0) 
         {
          ob = &wob;
          ob->lineTest(&v0, &v1, walk.rad, true, -1, false);
         }//endif
        }//endif

          if (ob!=0 && ob->bHit)
          {
            dot = vx*ob->lastNorm.x+vz*ob->lastNorm.z;
            if (dot < 0.0f)
            {
              dot *= 2.0f;
              vx -= ob->lastNorm.x*dot;
              vz -= ob->lastNorm.z*dot;
              moveAng = getAng(vz,vx);
              //printf("%d wallhit %d  %0.2f %0.2f \n", gt, id, dot, moveAng);
            }//endif2
          }//endif


  }//endifmovemode


 // if (walk.wallHit){ ang = getAng(vz,vx); }
  
}//control




void 
xFighter::handFire(void)
{ 

 if (reload >gt){return; }
    reload = gt + 8;

  xActor * a;
  gamex::xVec3f apos;
  gamex::xQuat aori;
  float ms;
  apos = pos;
  aori = ori;
  aori.rotPitch(mrand.getRand2()*0.13f);
  aori.rotYaw(mrand.getRand2()*0.13f);
  int turretTurn;
  turretTurn = mrand.getRand() < 0.5 ? 0 : 1;
  //apos += ori.getUp()*-16;
  apos += ori.getSide()*(turretTurn == 1 ? 24 : -24);
  ms = 50;
  ms = 25;

  a = new xSphere();
   a->cx = apos.x;       a->cy = apos.y;       a->cz = apos.z;
   a->vx = aori.getFrontX()*ms;
   a->vy = aori.getFrontY()*ms;
   a->vz = aori.getFrontZ()*ms;
   a->ori = aori;
   a->hp = 200;
    a->team = team;
    a->ownerid = id;
    a->dmg = 13;
    a->rgbax[3] = ms; //reused as speed
    a->rgba[0] = 1;
    a->rgba[1] = 0.1;
    a->rgba[2] = 0.1;
  addAct(a);

 int i;
  for (i=0;i<2;i+=1)
  { a->update(); if (a->dead){ break; }}

  xActor * b;
    b = new xLight();
      b->ownerid = a->id;
      b->rgba[0] = a->rgba[0];
      b->rgba[1] = a->rgba[1];
      b->rgba[2] = a->rgba[2];
      b->xrad=196;
    addAct(b);


}//handfire








void 
xFighter::update(void)
{

  control();

  if (dmgTime > gt)
  { vx *= 0.98f;  vy *= 0.98f;  vz *= 0.98f; }

  if (hp > 0) { checkCol(); }

  walk.clampGround = false;
  walk.vx= vx; walk.vy= vy; walk.vz=vz;
//    walk.fallNorm.setValue(0,-1,0);
    //walk.fall(0.3f);
    //walk.decel(0.03f);
      //walk.update();
    
  if (hp < 0) { walk.fall(0.3f);  walk.adot=2.0f; walk.update(); }
  else {  walk.adot = 2.0f; walk.ballUpdate();   } 
     
      walk.updateDraw();
   onMoverId = walk.onMoverId;

  if (walk.onGround && hp<0&& vy < 0) 
  {  kill(); return;  }

  vx=walk.vx; vy=walk.vy; vz=walk.vz;


  //maybe its punch that got them suck?s


  pos = walk.pos;
  cx = pos.x;  cy = pos.y;  cz = pos.z;

  putInGrid();


}//update


/*
void 
xFighter::update(void)
{

  control();


  float ms;

  checkCol();

  //walk.fall(0.03f); //pretty cool but doesnt makes things clearer
  //happens with ballupdate as well.. doesnt happen with bouncetest
  walk.vx= vx; walk.vy= vy; walk.vz=vz;
   
    if (defeat && walk.onGround) { walk.decel(0.08f); }
    if (defeat) { walk.fall(0.3f); }
      walk.updateDraw();
      walk.update();
      // walk.adot = 2.0f; walk.ballUpdate();
   onMoverId = walk.onMoverId;
  vx=walk.vx; vy=walk.vy; vz=walk.vz;

  if (getMagx3(punchx, punchy, punchz) > 0.1f)
  {
    ms = 0.98f;
    if (defeat) { ms = 0.95f; }
    punchx *= ms;    punchy *= ms;    punchz *= ms;
    //i forgot to make punch lose power
    //but then it seems they go through walls now
    walk.vx= punchx; walk.vy= punchy; walk.vz=punchz;
    //  walk.bounceMove();
     walk.update();
    punchx=walk.vx; punchy=walk.vy; punchz=walk.vz;
    onMoverId = walk.onMoverId;
    pos = walk.pos;
  }//endif

  //pos = walk.pos;
  pos = walk.drawPos;
  cx = pos.x; cy= pos.y; cz= pos.z;
  cy -= walk.standHeight; cy += yrad;
 

  putInGrid();

}//update
*/

bool 
xFighter::handCol(xActor * a)
{ 

 
  if (a->hasFlag(FR_BLOCK)==false) { return true; }

  //check distance to player
  //if (a->id == playerId && moveMode ==1)
  //if (a->hasFlag(FR_SHOOTABLE) && moveMode == 1) { a->advHit(dmg, id, 0); moveMode=0; }

  //todo -- use block from fpsbox

    if (a->hp<=0.0f){return true;}
    float nx, nz, ny; float dot;
    gamex::xVec3f p;
    p = a->pos;
    nx = pos.x - p.x;
    ny = pos.y - p.y;
    nz = pos.z - p.z;
    float d;  d = getMag3(nx,ny,nz);
    if (d > (crad+a->crad)) { return true; }
    if (d==0.0f) { return true; }
    nx/=d; ny/=d; nz/=d;  
    dot = nx*vx + nz*vz + ny * vy;
    dot *= 2.0f;
    if (dot < 0.0f) 
    { vx -= nx * dot;  vz -= nz * dot;  vy -= ny * dot; }


  return true;
}//handcol





void 
xFighter::render(void)
{
 
  if (isVisible(cx,cy,cz, yrad+yrad)==false) { return; }

 // addShadow(id, pos.x,pos.y,pos.z, 8.0f, 64.0f, 0, 1.0f); 
 
  gamex::xQuat bori;
  xMdx4 * mesh;
 
  bori.reset();
  bori.rotYaw(-ang-1.57f); 

  bori = ori;

  mesh = getMeshByName(wstr);
  setSkin(0); glColor4f(0.5,0.5,0.5,1);
//  drawMesh(mesh, pos.x,pos.y-walk.standHeight,pos.z, &bori, 1.0f,0,0); 
  startChromeDraw();
    drawMesh(mesh, pos.x,pos.y,pos.z, &bori, 1.0f,0,0);
  endChromeDraw();

 // setSkin(0); glColor4f(1,1,1,1);
 //  xDraw::drawLine3(cx,cy,cz, gx,gy,gz, 2);
 //  xDraw::drawCube3(cx,cy,cz,8,8,8);

  if (bDebug && isKeyDown(KEY_G))
  {  
    setSkin(0); glColor3f(1,1,1);
  xDraw::drawCube3(pos.x,pos.y,pos.z, crad,crad,crad);
 
  setSkin(0); glColor3f(0.9f, 0.8f, 0.2f);
   xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);



  
  gamex::xVec3f bmin, bmax;
  gamex::xVec3f bpos;
 
  bpos = pos;

  bmin = -3;
  bmax = 3;
  bmax.z=12;

 
  {  bpos+=bori.getFront()*(crad+(fireTime<gt?3:12)); }

  setSkin(0);   glColor4f(1,1,1,1);
  drawObb(1.0f, bpos, bori, bmin, bmax);


  }//endif

}//render


