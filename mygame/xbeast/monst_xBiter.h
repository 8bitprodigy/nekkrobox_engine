

#pragma once


class xBiter : public xMonster 
{
public:
public:
  void setExtra(xSaveInfo * xs);
public:
  xBiter(void);

public:
  void gotImp(float ax, float ay, float az);

public:
  void render(void);

  void updateState(void);

  void onTouch(xActor * a);
  void onLand(xActor * a);

};//xBiter

REG_ACT_FOR_LOAD(xBiter)



void 
xBiter::gotImp(float ax, float ay, float az)
{
 
}//gotimp


void 
xBiter::setExtra(xSaveInfo * xs)
{
  xMonster::setExtra(xs);

}//setextra

xBiter::xBiter(void)
{

  matter = MATTER_FLESH;

  group = 3;

  hp = 100.0f;

  state = STATE_DORMANT;
  

  /*
  
  float ws;
//  ws = 2.0f;
  ws = 1.0f;
  
  walk.feetRad = 24.0f * ws; 
  walk.standHeight = 96.0f * ws * 0.5f; 
  walk.clampExtra = 128.0f - walk.standHeight;
  walk.ceilmode = 1; 
  walk.rad = 32.0f * ws; 
  walk.crouchHeight = 43.0f * ws; 
  walk.clampGround = true;
  walk.autoCrouch = false;
  walk.useVator = false;
  walk.useDoor = true;

  crad = walk.rad;
*/
  xrad=yrad=zrad=crad;
  yrad = walk.standHeight; 
  drawOffy = -yrad;

  //walk.rad = 128.0f;
  xrad = 64;
  zrad = 64;
  crad = 64;

  hp = 123.0f;
  //hp = 1.0f;

  dmg = 19.0f;

  requestMesh("biter");
  meshPtr = getMeshByName("biter");

}//ctor



void xBiter::onLand(xActor * a)
{
 // printf("%d biter onland %d \n", gt,id);

}//onland

void xBiter::onTouch(xActor * a) 
{

 
 // if (walk.onGround) { return; } //already landed
//  if (wallhit > 0) { return; }  //already hit something
//  a->gotImp(vx, 0.0f, vz);
//  a->gotImp(ori.getFrontX()*9, 11, ori.getFrontZ()*9);
  
  if (a->team == team && a->id != targid) { return; }

  a->gotImp(cosf(drawAng)*9, 11, sinf(drawAng)*9);
  bumpTime = gt + 20;

  a->advHit(dmg, id, -1);
   
  if (a->id == playerId)
  { gameSound3Name("biter_bite", cx,cy,cz, 0.5f); }

}//ontouch


//mygame_drawhelp.h
extern void drawMonst(std::string meshName, float frame,  float ax, float ay, float az, gamex::xQuat q, gamex::xVec3f scale);



void 
xBiter::render(void)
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

  if ((id+gt)%15==0) { getLmapRgba(pos, rgbax); }

  enableLight();
     xMdx4 * mesh;
//   mesh = getMeshByName("monster");
 //  mesh = meshPtr;
    //setSkin(0); 
    //glColor4f(0.5,0.5,0.5,1);
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f);
    
    gamex::xQuat q;
     q.rotYaw(-drawAng-1.57f);

     //if(mesh!=0)
     //{drawMesh(mesh, pos.x, walk.drawPos.y+drawOffy, pos.z, &q, 1.0f,0,0); }

   
//    drawMonst("biter", gt%25,  pos.x, walk.drawPos.y+drawOffy, pos.z, q, 1.0f);
    drawMonst("biter", int(walkFrame)%25,  pos.x, walk.drawPos.y+drawOffy, pos.z, q, 1.0f);

  disableLight();




}//render



void 
xBiter::updateState(void)
{
 float ms; ms = 1.0f;

  ms = 0.99f;
  vx*=ms; vz*=ms; vy-=0.3f;


 if (state == STATE_ROAM)
 {
  wallhit = 0;  
  onActorId = -1;
   checkCol();

   if (walk.onGround || onActorId > 0)
   { 
     if (wallhit > 0)
     { ang = atan2f(vz,vx); ang += 1.57f + 0.5f; bumpTime = gt + 20; }

     walk.adot = 2.0f;

     if (walk.wallHit)
     { ang = atan2f(vz,vx); ang += 1.57f + 0.5f; bumpTime = gt + 20; }

     //if (walk.onSlide>=gt){printf("%d biter slide %d \n", gt,id);}

     //they should ignore edge on slide .. but they dont .. ?
     // update -- no they just get stuck on each other
     if (walk.onGround   && walk.onSlide < gt && walk.edgeTest(ang))
     { vx = 0; vz = 0;  ang += 1.57f + 0.5f; bumpTime = gt + 20; }

     
     ms = 5.0f;
     if (bumpTime < gt && targValid)
     { ms = 8.0f; }

     vx = cosf(ang) * ms;
     vz = sinf(ang) * ms;

    walkFrame += ms * 0.1f;

     drawAng = angLerp(drawAng, ang, 0.1f, 0.1f);

   }//endif3

   if (walk.onGround) { stateCount += mrand.getRand()*3; }

   if ( stateCount >= 70)
   { 
     ang = atan2f(targPos.z-pos.z, targPos.x-pos.x);
     stateCount = 0;

     //jump
     if (mrand.getRand()<0.3f)
     {
       ms = 13.0f;
        vy = 8.0f;
     
        vx = cosf(drawAng) * ms;
        vz = sinf(drawAng) * ms;
     }
   }

/*
   stateCount += 1;
   if (targValid) { stateCount += mrand.getRand() * 5; }
   if (stateCount >= 200)
   { state = STATE_LOOKTARGET; stateCount = 0; }

   */
   return;
 }//endif
 
/*
 if (state == STATE_LOOKTARGET)
 {
   ms = 0.9f;
   vx *= ms; vz *= ms;
   ang = atan2f(targPos.z-pos.z, targPos.x-pos.x);
   drawAng = angLerp(drawAng, ang, 0.1f, 0.1f);
   
   walkFrame = 5.0f;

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
 */

 if (state == STATE_DEFEAT)
 {
   kill();
    return;

    //vx = 0.0f;    vz = 0.0f;
   // vy = 5.0f;
   // flags = FR_EXPLOABLE;
   // state = STATE_STIFF;
  //  meshPtr = getMeshByName("monster_defeat");
    return;
 }//endif

 if (state == STATE_NOTICE)
 {
   gameSound3Name("biter_notice",cx,cy,cz,0.5f);
   state = STATE_ROAM;
   stateCount = mrand.getRand()*100;
   return;
 }//endif


}//updatestate

