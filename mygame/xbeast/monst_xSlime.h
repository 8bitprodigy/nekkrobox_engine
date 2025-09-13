

#pragma once


class xSlime : public xMonster 
{
public:
public:
  void setExtra(xSaveInfo * xs);
public:
  xSlime(void);

public:
  void gotImp(float ax, float ay, float az);

public:
  void render(void);

  void updateState(void);

  void onTouch(xActor * a);

};//xSlime

REG_ACT_FOR_LOAD(xSlime)



void 
xSlime::gotImp(float ax, float ay, float az)
{
 
}//gotimp


void 
xSlime::setExtra(xSaveInfo * xs)
{
  xMonster::setExtra(xs);

}//setextra

xSlime::xSlime(void)
{

  matter = MATTER_FLESH;

  group = 3;

  hp = 100.0f;

 // state = STATE_DORMANT;
 
  //see in 360 all around it
  //only blocked by wall
  state = STATE_AWARE;
  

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

  hp = 123.0f;
  //hp = 1.0f;

  dmg = 27.0f;

  //requestMesh("biter");
  //meshPtr = getMeshByName("biter");
  
  requestMesh("slime");
  meshPtr = getMeshByName("slime");
  
}//ctor


void xSlime::onTouch(xActor * a) 
{

 // if (walk.onGround) { return; } //already landed
//  if (wallhit > 0) { return; }  //already hit something
//  a->gotImp(vx, 0.0f, vz);
  a->gotImp(ori.getFrontX()*9, 11, ori.getFrontZ()*9);

  if (a->team == team && a->id != targid) { return; }
  a->advHit(9, id, -1);
  
}//ontouch





void 
xSlime::render(void)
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


  gamex::xVec3f scale(1,1,1);
  float ta;
  ta = float(gt+id)*0.1f;
  float t;
  scale.x = sinf(ta) * 0.15f + 0.85f;
  scale.z = scale.x;
  scale.y = sinf(ta+3.1415f) * 0.15f + 0.85f;

     xMdx4 * mesh;
//   mesh = getMeshByName("monster");
   mesh = meshPtr;
   if (mesh==0){return; }

  glEnable(GL_NORMALIZE);
  enableLight();
   
    //glColor4f(0.5,0.5,0.5,1);
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f);
    gamex::xQuat q;
     q.rotYaw(-drawAng-1.57f);

     setSkin(mesh->skin);
      drawMesh(mesh, pos.x, walk.drawPos.y+drawOffy, pos.z, &q, scale, 0,0); 
  disableLight();
  glDisable(GL_NORMALIZE);



}//render



void 
xSlime::updateState(void)
{
 float ms; ms = 1.0f;

  ms = 0.99f;
  vx*=ms; vz*=ms; vy-=0.3f;


 if (state == STATE_ROAM)
 {
   if (walk.onGround)
   { 
    wallhit = 0;
     checkCol();
     if (wallhit > 0)
     { ang = atan2f(vz,vx); ang += 1.57f + 0.5f; bumpTime = gt + 20; }

     walk.adot = 2.0f;

     if (walk.wallHit)
     { ang = atan2f(vz,vx); ang += 1.57f + 0.5f; bumpTime = gt + 20; }

     if (walk.edgeTest(ang))
     { vx = 0; vz = 0;  ang += 1.57f + 0.5f; bumpTime = gt + 20; }

     
     ms = 5.0f;
    vx = cosf(ang) * ms;
    vz = sinf(ang) * ms;

    //walkFrame += 0.50f;

    // drawAng = angLerp(drawAng, ang, 0.1f, 0.1f);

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
   //drawAng = angLerp(drawAng, ang, 0.1f, 0.1f);

  // walkFrame = 5.0f;

   stateCount += 1;
   if (targValid == false) { state = STATE_ROAM; return; }
   if (stateCount >= 150)
   { state = STATE_ROAM; stateCount = 0; }

   if (stateCount > 20 && stateCount < 70)
   {  walkFrame += (0.33f - walkFrame) * 0.10f;   }
   else { walkFrame *= 0.97f; }
   
   drawAng += walkFrame;

  // else {  drawAng = angLerp(drawAng, ang, 0.1f, 0.1f); }

   if (stateCount == 50)
   {
    // if (isFireBlocked())
    // { state = STATE_ROAM; stateCount = 180;  return; }

     gameSound3Name("slime_fire",cx,cy,cz, 1.0f);
     handFire();
    
   }//endif

   return;
 }//endif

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
   gameSound3Name("slime_notice",cx,cy,cz,1.0f);
   state = STATE_ROAM;
   stateCount = mrand.getRand()*100;
   return;
 }//endif


}//updatestate

