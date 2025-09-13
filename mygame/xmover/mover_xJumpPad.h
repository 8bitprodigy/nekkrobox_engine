

#pragma once


class xJumpPad : public xMover
{
public:
  xJumpPad(void);
  void pushAct(xActor * a);
};//xJumpPad

REG_ACT_FOR_LOAD(xJumpPad)

xJumpPad::xJumpPad(void)
{
  hp = 5000;
  flags |= FR_NODECAL;
   // printf("jumppad ctor \n");

}//ctor


void 
xJumpPad::pushAct(xActor * a)
{
  gamex::xVec3f spos;
  spos = a->pos;
   colob.getClosest(&spos, a->crad*2.0f);

   
   if (colob.bHit || a->onMoverId == id)
  {
    //printf("jumppad hit \n");
    float ms; 
    //ms = 16.0f;
    ms = 24.0f;
   // ms = 28.0f;
   // ms = 32.0f;

    ms *= speed;

   // a->gotImp(ori.getUpX()*ms,ori.getUpY()*ms,ori.getUpZ()*ms);
    //so far this makes the maximum velocity limited
    //by the radius of the actor hit
    /*
    a->vx = ori.getUpX()*ms;
    a->vy = ori.getUpY()*ms;
    a->vz = ori.getUpZ()*ms;
*/

    float ax,ay,az;
    ax = ori.getUpX()*ms;
    ay = ori.getUpY()*ms;
    az = ori.getUpZ()*ms;

    //need to use punch for xz
    //because deccelration and air control weirdness
    //but for gravity punch is buggy so use regular grav
      a->punchx += ax;
      a->punchz += az;
      a->vy = ay; 

    a->gotCmd("jumppad");
  
  }//endif

  xMover::pushAct(a); 
}//pushact

