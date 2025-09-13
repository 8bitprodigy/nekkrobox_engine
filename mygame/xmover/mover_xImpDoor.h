

#pragma once

//impulse based door 


class xImpDoor : public xMover
{
public:
  float yawVel;
public:
  void setExtra(xSaveInfo * xs);
public:
  xImpDoor(void);

  void init(void);
  
  void onMove(void);
    
  void gotHit(float d);

  void onImpAdv(int aid, xColOb * ob);
  void onBumpAdv(int aid);


};//xImpDoor

REG_ACT_FOR_LOAD(xImpDoor)

xImpDoor::xImpDoor(void)
{
  yawVel = 0.0f;
//  matter = MATTER_ROTDOOR;
  flags |= FR_DOOR;
  flags |= FR_BLOCKAIM;
 // flags |= FR_PUSHABLE;
}//ctor

//block view but dont block sound?

void 
xImpDoor::setExtra(xSaveInfo * xs)
{
  xMover::setExtra(xs);

  xs->setFloat("yawVel", yawVel);
}//setextra

void
xImpDoor::init(void)
{
  xMover::init();

}//init



void 
xImpDoor::onMove(void)
{

  yawVel *= 0.91f;

  //for some reason it goes thru player??
  //update handcol was disabled

  colob.nori.rotYaw(yawVel);

//  colob.nori.rotYaw(0.03f);
  //colob.nori.rotYaw(0.005f);



}//onMove




void 
xImpDoor::gotHit(float d)
{

}//gothit


//prototype
// v07_fps_64_rotatingmoverpush.zip
  
static gamex::xQuat quatGrate(gamex::xQuat q, gamex::xVec3f v, float d);


void 
xImpDoor::onBumpAdv(int aid)
{
  onImpAdv(aid, &colob);
}//onbumpadv

void 
xImpDoor::onImpAdv(int aid, xColOb * ob)
{
  
  xActor * a;
 float ax, az;
 gamex::xVec3f v;
  gamex::xQuat q;

  a = getAct(aid);
  if (a==0){return; }


  gamex::xVec3f ka, kb;
  gamex::xVec3f spos;
   spos = a->pos;

   //ob also could be the submover (parented to this mover)
    ob->getClosest(&spos, a->crad+16.0f);
    if (ob->bHit==false)
    { kb.setValue(a->vx, a->vy, a->vz); return; }
    else
    { kb = ob->colPos - a->pos;  }
    if (kb.getMag() < 0.1f) { return; }

  ka = a->pos - colob.pos; //this should stay colob
  if (ka.getMag() < 0.1f) { return; }
  
  v.setCross(ka, kb);
  v.normalise();

  v.x = 0.0f;
  v.z = 0.0f;

//  yawVel += v.y * 0.00001f;
  //variable brought to you by trial and error
  // adjusted until felt right
  yawVel += v.y * 0.0025f;

  //quatgrate   x y z   is pitch yaw roll

/*
//   q = quatGrate(colob.nori, v, 0.01f);
   q = quatGrate(colob.nori, v, 0.0001f);
   q.normalise();
   colob.nori = q;
*/
  // printf("%d bumpadv  [%0.2f][%0.2f][%0.2f] \n",gt, v.x, v.y, v.z);

}//onbumpadv



//http://physicsforgames.blogspot.ch/2010/02/quaternions.html
static gamex::xQuat quatGrate(gamex::xQuat q, gamex::xVec3f v, float d)
{
  gamex::xQuat delta;
  gamex::xVec3f theta;
  float magsq;
  float s;

  theta = v * (d*0.5f);
  magsq = theta.getMagSqr();

   if(magsq * magsq / 24.0f < 0.0000001f)
     {
          delta.w = 1.0f - magsq / 2.0f;
          s = 1.0f - magsq / 6.0f;
     }
     else
     {
          float thetaMag = sqrt(magsq);
          delta.w = cos(thetaMag);
          s = sin(thetaMag) / thetaMag;
     }
     
     delta.x = theta.x * s;
     delta.y = theta.y * s;
     delta.z = theta.z * s;
     delta.mul(q);

     return delta;
}//grate
