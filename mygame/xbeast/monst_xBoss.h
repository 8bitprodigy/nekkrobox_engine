

#pragma once

//boss spider thing

class xBoss : public xMonster 
{
public:
public:
  void setExtra(xSaveInfo * xs);
public:
  xBoss(void);

public:
  void gotImp(float ax, float ay, float az);

  void render(void);

  void updateState(void);

  void onTouch(xActor * a); 

  void handFire(void);

};//xBoss

REG_ACT_FOR_LOAD(xBoss)



void 
xBoss::gotImp(float ax, float ay, float az)
{
 
}//gotimp


void 
xBoss::setExtra(xSaveInfo * xs)
{
  xMonster::setExtra(xs);

}//setextra

xBoss::xBoss(void)
{

  matter = MATTER_FLESH;

  group = 3;

  hp = 100.0f;
  hp = 3000.0f;

  state = STATE_AWARE;
  

  
  float ws;
  ws = 1.5f;
  
  walk.feetRad = 24.0f * ws; 
  walk.standHeight = 96.0f * ws; 
  walk.clampExtra = 128.0f - walk.standHeight;
  walk.ceilmode = 1; 
  walk.rad = 32.0f * ws; 
  walk.crouchHeight = 43.0f * ws; 
  walk.clampGround = true;
  walk.autoCrouch = false;
  walk.useVator = false;
  walk.useDoor = true;

  crad = walk.rad;


  

  crad = 128.0f;
  xrad=yrad=zrad=crad;
  yrad = walk.standHeight; 
  drawOffy = -yrad;
  yrad *= 0.5f;

  walk.rad = 128.0f;  
  walk.rad = 64.0f;

  dmg = 31;

}//ctor





//mygame_drawhelp.h
extern void drawMonst(std::string meshName, float frame,  float ax, float ay, float az, gamex::xQuat q, gamex::xVec3f scale);



void 
xBoss::render(void)
{
  //xActor::render();

   if (isVisible(cx,cy,cz, yrad+yrad)==false) { return; }

  if (state >= 0) { addShadow(id, pos.x,pos.y,pos.z, 16.0f, 128.0f, 0, 8.0f);  }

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

  if ((id+gt)%15==0) { getLmapRgba(pos, rgbax); }

  enableLight();
     xMdx4 * mesh;
//   mesh = getMeshByName("monster");
 //  mesh = meshPtr;
    //setSkin(0); 
    //glColor4f(0.5,0.5,0.5,1);
    //glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f);
       
     if (fireTime > gt)
     { glColor4f(0,1, 1, 1.0f); }
     else { glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f); }
    
    gamex::xQuat q;
     q.rotYaw(-drawAng-1.57f);

     //if(mesh!=0)
     //{drawMesh(mesh, pos.x, walk.drawPos.y+drawOffy, pos.z, &q, 1.0f,0,0); }

   //boss walk 15-34
//    drawMonst("biter", gt%25,  pos.x, walk.drawPos.y+drawOffy, pos.z, q, 1.0f);
    drawMonst("boss", 15+int(walkFrame)%19,  pos.x, walk.drawPos.y+drawOffy, pos.z, q, 1.0f);

  disableLight();




}//render





void 
xBoss::updateState(void)
{
 float ms; ms = 1.0f;

  ms = 0.99f;
  vx*=ms; vz*=ms; vy-=0.3f;

  //update -- it was not moving right
  //because the collision radius was too big
  //kept getting caught in the ground

 if (state == STATE_ROAM)
 {
   if (walk.onGround)
   { 
    wallhit = 0;
     //checkCol();

     if (wallhit > 0 && state == STATE_ROAM)
     { ang = atan2f(vz,vx); ang += 1.57f+0.5f; bumpTime = gt + 30; }

     walk.adot = 2.0f;

     if (walk.wallHit && state == STATE_ROAM)
     { ang = atan2f(vz,vx); ang += 1.57f+0.5f; bumpTime = gt + 30; }

     if (walk.edgeTest(ang))
     { vx = 0; vz = 0;  ang += 1.57f + 0.75f; bumpTime = gt + 30; }

      if (bumpTime < gt)
      { ang += mrand.getRand2() * 0.1f; }

     drawAng = angLerp(drawAng, ang, 0.05f, 0.05f);

   }//endif3


   stateCount += 1;
   if (targValid) { stateCount += mrand.getRand() * 5; }
   if (stateCount >= 200)
   { state = STATE_LOOKTARGET; stateCount = 0; }
  
 }//endif
 
 if (targMove)
 {
   //printf("%d boss ang %0.2f \n",gt, ang);
   ms = 3.0f;
    vx = cosf(ang) * ms;
    vz = sinf(ang) * ms;
    walkFrame += ms * 0.1f;
 }//endif

 if (state == STATE_LOOKTARGET)
 {
   ms = 0.9f;
   vx *= ms; vz *= ms;
   ang = atan2f(targPos.z-pos.z, targPos.x-pos.x);
   drawAng = angLerp(drawAng, ang, 0.05f, 0.05f);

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
    return;
 }//endif

 if (state == STATE_NOTICE)
 { 
   gameSound3Name("boss_fire",cx,cy,cz,1.0f);
   state = STATE_ROAM;
   stateCount = mrand.getRand()*100;
   return;
 }//endif

 if (state == STATE_STIFF)
 {
   kill();
   return;
 }//endif

}//updatestate


void xBoss::onTouch(xActor * a) 
{


  if (a->team == team && a->id != targid) { return; }

  a->gotImp(cosf(drawAng)*9, 11, sinf(drawAng)*9);
  bumpTime = gt + 20;

  a->advHit(dmg, id, -1);
   
}//ontouch


void 
xBoss::handFire(void)
{
     float ms;
     xActor * a;
     gamex::xVec3f p;
     gamex::xQuat q;
     ms = 20.0f;
     p = pos;
     q.lookAtXYZ(pos.x,pos.y,pos.z, targPos.x,targPos.y,targPos.z);
     q.normalise();

    // ms = 10.0f;

     fireTime = gt + 10;
     gameSound3Name("boss_fire",cx,cy,cz,1.0f);

     gamex::xQuat tq;

  int k;
  for (k=0;k<3;k+=1)
  {
    tq = q;
    tq.rotPitch(mrand.getRand2()*1.5f);
    tq.rotYaw(mrand.getRand2()*1.5f);

    
//    ms = mrand.getRand() * 10 + 10;
    ms = 5 +  mrand.getRand()  *6;

  //     a = new xPurpBall();
       a = new xHoming();
      
           a->cx=p.x; a->cy=p.y; a->cz=p.z;
            a->punchx=2.0f;  a->punchy=0.5f;
           a->vx=q.getFrontX()*ms;
           a->vy=q.getFrontY()*ms;
           a->vz=q.getFrontZ()*ms;
           a->team=team;
           a->ownerid=id;
           a->group = group;
           a->ori = q;
           a->dmg = 17.0f; //dmg; //27.0f;
           a->scale = 1.0f;
           a->hp=300;
           a->visible = false;
           a->rgba[0] = mrand.getRand();
           a->rgba[1] = mrand.getRand();
           a->rgba[2] = mrand.getRand();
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



          //b = new xTrail();
          b = new xHomeTrail();
          b->ownerid = a->id;
          b->ang = fxrand.getRand()*6.28f;
          b->drawPass = DP_ADD;
          b->crad = 1.0f;
          b->skin = 84;
           b->rgba[0] = a->rgba[0];
           b->rgba[1] = a->rgba[1];
           b->rgba[2] = a->rgba[2];
        addAct(b);

  }//nextk

}//handfire

