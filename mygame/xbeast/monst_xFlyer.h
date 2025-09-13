

#pragma once

//flying enemy

class xFlyer : public xMonster 
{
public:
public:
  void setExtra(xSaveInfo * xs);
public:
  xFlyer(void);

public:
  virtual void updateState(void);


};//xFlyer

REG_ACT_FOR_LOAD(xFlyer)





void 
xFlyer::setExtra(xSaveInfo * xs)
{
  xMonster::setExtra(xs);

}//setextra

xFlyer::xFlyer(void)
{

  matter = MATTER_FLESH;

  group = 3;

  hp = 100.0f;
  hp = 50.0f;

  state = STATE_DORMANT;


  requestMesh("flyer");
  requestMesh("flyer_defeat");
  meshPtr = getMeshByName("flyer");

}//ctor




void 
xFlyer::updateState(void)
{


  float ms; ms = 1.0f;

  ms = 0.99f;
  vx*=ms; vz*=ms; vy*=ms;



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
    meshPtr = getMeshByName("flyer_defeat");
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

   //todo -- check if in water?
   vy -= 0.3f;

   return;
 }//endif

}//updatestate


