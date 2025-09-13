

#pragma once

//hoppin enemy

class xFrog : public xMonster 
{
public:
public:
  void setExtra(xSaveInfo * xs);
public:
  xFrog(void);

public:
  virtual void updateState(void);

  virtual void onTouch(xActor * a);

};//xFrog

REG_ACT_FOR_LOAD(xFrog)





void 
xFrog::setExtra(xSaveInfo * xs)
{
  xMonster::setExtra(xs);

}//setextra

xFrog::xFrog(void)
{

  matter = MATTER_FLESH;

  group = 3;

  hp = 100.0f;
  //hp = 50.0f;

  state = STATE_DORMANT;

  dmg = 25.0f;

  requestMesh("frog");
  requestMesh("frog_defeat");
  meshPtr = getMeshByName("frog");

  walk.standHeight = 48.0f;
  yrad = walk.standHeight;
  drawOffy = -yrad;

}//ctor

 
void xFrog::onTouch(xActor * a) 
{
  if (walk.onGround) { return; } //already landed
  if (wallhit > 0) { return; }  //already hit something
  a->gotImp(vx, 0.0f, vz);
  a->advHit(dmg, id, -1);
  
}//ontouch

void 
xFrog::updateState(void)
{
 float ms; ms = 1.0f;

  ms = 0.99f;
  if (walk.onGround) { ms = 0.95f; }
  vx*=ms; vz*=ms; vy-=0.3f;


 if (state == STATE_ROAM)
 {
  // if (walk.onGround)
   { 
    wallhit = 0;
     checkCol();
     if (wallhit > 0)
     { ang = atan2f(vz,vx); ang += 0.5f; bumpTime = gt + 20; }

     walk.adot = 2.0f;
     if (walk.wallHit)
     { ang = atan2f(vz,vx); ang += 0.5f; bumpTime = gt + 20; }
    // if (walk.edgeTest(ang))
     //{ vx = 0; vz = 0;  ang += 1.57f + 0.5f; bumpTime = gt + 20; }

    // ms = 5.0f;
    // vx = cosf(ang) * ms;
     // vz = sinf(ang) * ms;

     drawAng = angLerp(drawAng, ang, 0.1f, 0.1f);

   }//endif3


   if (walk.onGround) 
   { 
     stateCount += 1; 
     if (targValid) { stateCount += mrand.getRand() * 5; }
    }
   if (stateCount >= 70)
   { state = STATE_LOOKTARGET; stateCount = 0; }
   return;
 }//endif
 

 if (state == STATE_LOOKTARGET)
 {
   //ms = 0.9f;
   //vx *= ms; vz *= ms;
   ang = atan2f(targPos.z-pos.z, targPos.x-pos.x);
   drawAng = angLerp(drawAng, ang, 0.1f, 0.1f);

   stateCount += 1;
  // if (targValid == false) { state = STATE_ROAM; return; }
   if (stateCount >= 150)
   { state = STATE_ROAM; stateCount = 0; }

     //jump
     if ( stateCount == 75)
     {
       stateCount = 0;
        state = STATE_ROAM;    
        if (walk.onGround ==false) { return; }  

        /*
        gamex::xVec3f v0,v1;
        v0 = pos; v1 = targPos; 
        v0.y = 0.0f; v1.y = 0.0f;

        vy = 9.0f;
        ms = ((v0-v1).getMag() / vy) * 0.35f;
        printf("%d ms %0.2f \n",gt, ms);
        */

        
        ms = 13.0f;
        vy = 8.0f;
        if (targPos.y > cy + yrad) { vy = 12.0f; }

        vx = cosf(ang) * ms;
        vz = sinf(ang) * ms;
    
        return;
     }//endif3

     /*
   if (stateCount == 50)
   {
     if (isFireBlocked())
     { state = STATE_ROAM; stateCount = 180; return; }

     handFire();
   }//endif
   */

   return;
 }//endif

 if (state == STATE_DEFEAT)
 {
    vx = 0.0f;    vz = 0.0f;
    vy = 5.0f;
    flags = FR_EXPLOABLE;
    state = STATE_STIFF;
    meshPtr = getMeshByName("frog_defeat");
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


