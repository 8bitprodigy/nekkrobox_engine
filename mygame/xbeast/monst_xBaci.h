

#pragma once

//flying enemy

class xBaci : public xMonster 
{
public:
  gamex::xVec3f targRgb;
public:
  void setExtra(xSaveInfo * xs);
public:
  xBaci(void);

public:
  virtual void updateState(void);

  void render(void);

  void handFire(void);

};//xBaci

REG_ACT_FOR_LOAD(xBaci)





void 
xBaci::setExtra(xSaveInfo * xs)
{
  xMonster::setExtra(xs);

  xs->setVec3f("targRgb", targRgb);

}//setextra

xBaci::xBaci(void)
{

  matter = MATTER_FLESH;

  group = 3;

  //hp = 100.0f;
  hp = 290.0f;
 // hp = 1;

  state = STATE_DORMANT;

  drawOffy = 0.0f;

    crad = 64;
    xrad = crad;
    zrad = crad;

    targRgb = 1.0f;

    dmg = 17.0f;

}//ctor



void 
xBaci::handFire(void)
{

 // rgbax[1] = 1;
//  rgbax[2] = 1;

  fireTime = gt + 5;

     float ms;
     xActor * a;
     gamex::xVec3f p;
     gamex::xQuat q;
     ms = 20.0f;
     p = pos;
     q.lookAtXYZ(pos.x,pos.y,pos.z, targPos.x,targPos.y,targPos.z);
     q.normalise();

     q.rotYaw(mrand.getRand2()*0.1f);
     q.rotPitch(mrand.getRand2()*0.1f);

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
xBaci::updateState(void)
{


  float ms; ms = 1.0f;

  ms = 0.99f;
  vx*=ms; vz*=ms; vy*=ms;

  walkFrame += 1.0f;
 
  rgba[0] += (targRgb.x - rgba[0]) * 0.025f;
  rgba[1] += (targRgb.y - rgba[1]) * 0.025f;
  rgba[2] += (targRgb.z - rgba[2]) * 0.025f;

 if (state == STATE_ROAM)
 {
   if (true) //walk.onGround)
   { 
    wallhit = 0;
     checkCol();
     if (wallhit > 0)
     { ang = atan2f(vz,vx); ang += 0.5f; bumpTime = gt + 20; }

     walk.adot = 2.0f;
     if (walk.wallHit)
     { ang = atan2f(vz,vx); ang += 0.5f; bumpTime = gt + 20; }

     ms = 5.0f;
    vx = cosf(ang) * ms;
    vz = sinf(ang) * ms;

     drawAng = angLerp(drawAng, ang, 0.1f, 0.1f);

   }//endif3

   if (targMove && bumpTime < gt)
   {
     if (targPos.y - yrad > pos.y) { vy = 3.0f; }
     else if (targPos.y + yrad < pos.y) { vy = -3.0f; }
     else { vy *= 0.8f; }
   }

   stateCount += 1;
   if (targValid) { stateCount += mrand.getRand() * 5; }
   if (stateCount >= 200)
   { 
     state = STATE_LOOKTARGET; stateCount = 0; 
     targRgb.x = mrand.getRand();
     targRgb.y = mrand.getRand();
     targRgb.z = mrand.getRand();
   }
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

   if (stateCount >= 50 && stateCount < 100 && stateCount%10 ==0)
   {
     if (isFireBlocked())
     { state = STATE_ROAM; stateCount = 180; return; }
 
     gameSound3Name("slime_fire",cx,cy,cz, 1.0f);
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
   gameSound3Name("slime_notice",cx,cy,cz, 1.0f);
   state = STATE_ROAM;
   stateCount = mrand.getRand()*100;
   return;
 }//endif

 if (state == STATE_STIFF)
 {

   //todo -- check if in water?
   vy -= 0.3f;
    if (walk.onGround)    { kill(); }
   return;
 }//endif

}//updatestate







//mygame_drawhelp.h
extern void drawMonst(std::string meshName, float frame,  float ax, float ay, float az, gamex::xQuat q, gamex::xVec3f scale);



void 
xBaci::render(void)
{
  //xActor::render();

   if (isVisible(cx,cy,cz, yrad+yrad)==false) { return; }

    addShadow(id, pos.x,pos.y,pos.z, 8.0f, 64.0f, 0, 1.0f);  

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

  gamex::xVec3f scale(1,1,1);
  float ta;
  ta = float(gt+id)*0.1f;
  float t;
  scale.x = sinf(ta) * 0.05f + 0.95f;
  scale.z = scale.x;
  scale.y = sinf(ta+3.1415f) * 0.05f + 0.95f;


  enableLight();
     xMdx4 * mesh;
//   mesh = getMeshByName("monster");
 //  mesh = meshPtr;
    //setSkin(0); 
    //glColor4f(0.5,0.5,0.5,1);
     if (fireTime > gt)
     { glColor4f(0,1, 1, 1.0f); }
     else { glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f); }
    
    gamex::xQuat q;
    q.rotPitch(float(id+gt)*0.01f);
    // q.rotYaw(-drawAng-1.57f);

     //if(mesh!=0)
     //{drawMesh(mesh, pos.x, walk.drawPos.y+drawOffy, pos.z, &q, 1.0f,0,0); }

   
//    drawMonst("biter", gt%25,  pos.x, walk.drawPos.y+drawOffy, pos.z, q, 1.0f);
    drawMonst("baci", int(walkFrame)%99,  pos.x, walk.drawPos.y+drawOffy, pos.z, q, scale);

  disableLight();




}//render

