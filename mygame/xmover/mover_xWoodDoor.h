

#pragma once



class xWoodDoor : public xMover
{
public:
  gamex::xQuat startOri;
public:
  void setExtra(xSaveInfo * xs);
public:
  xWoodDoor(void);

  void init(void);
  
  void onMove(void);
    
  void gotHit(float d);
  void advHit(float d, int aid, int mid);

  void gotUsed(int uid);

  void onBumpAdv(int aid);
  bool handCol(xActor * a);

  void rotDoor(float pow);

};//xWoodDoor

REG_ACT_FOR_LOAD(xWoodDoor)

xWoodDoor::xWoodDoor(void)
{
//  matter = MATTER_ROTDOOR;
  flags |= FR_USEABLE;
  flags |= FR_DOOR;
  flags |= FR_BLOCKAIM;
}//ctor

//block view but dont block sound?

void 
xWoodDoor::setExtra(xSaveInfo * xs)
{
  xMover::setExtra(xs);
  xs->setQuat("startOri", startOri);
}//setextra

void
xWoodDoor::init(void)
{
  xMover::init();
  startOri = ori;
}//init



void 
xWoodDoor::onMove(void)
{

  //door to be faster in the old way
  int i;
  for (i=0;i<3;i+=1)
  {
    //todo -- reverse (?)
    na *= 0.98f;
    yaw+=na;
    if (yaw+na > 1.57) { yaw=1.57; na *=-0.05f;}
    else if (yaw+na < -1.57){ yaw=-1.57; na *=-0.05f;}
  }//nexti

  colob.nori = startOri;
  colob.nori.rotYaw(yaw);

}//onMove

  
void 
xWoodDoor::gotUsed(int uid)
{
  //cheat and make an invisible
  //kick from the player
  
  //of course this brings the problem
  //that you cannot close the door yet


 // if (uid == playerId)
  {
    xActor * m;
    //m = getAct(playerId);
    m = getAct(uid);
    if (m==0){ return; }

   // if (yaw > 0.5f ) { yaw =0.0f; return; }
   // if (yaw < -0.5f ) { yaw =0.0f; return;}

    //ok .. so how to calculate exact ma
    //to close door?
    //ma *0.98f;
    //brough to you by trial and error
    //didnt expect it to be this simple
    if (yaw > 0.5f || yaw < -0.5f)
    { na = -yaw * 0.02f; return; }

    gamex::xVec3f apos;
    gamex::xQuat kori;
    xActor * a;
    float ms;
    ms = 64;

    apos = m->pos;
    kori = m->ori;
    
     a = new xPipeBull();
      a->dmg = 0;
      a->cx = apos.x;  a->cy = apos.y;  a->cz = apos.z;
       a->vx = kori.getFrontX()*ms;
       a->vy = kori.getFrontY()*ms;
       a->vz = kori.getFrontZ()*ms;
       a->team = m->team;
       a->ownerid = m->id;
        a->hp = 3;
      addAct(a);

  }//endif
}//gotused


void 
xWoodDoor::advHit(float d, int aid, int mid)
{ 
//  onBump();
  float pow;
  pow = 1.0f;
  if (d < 30.0f) { pow = 0.1f; }
  //#define DMG_MELEE        15.0f
  if (d < 6.0f) { pow = 1.3f; }
 
  rotDoor(pow);
}//advhit

bool 
xWoodDoor::handCol(xActor * a) 
{

  return false;
}//handcol

void
xWoodDoor::rotDoor(float pow)
{

  //todo -- still dependent on colpos
    float dot;
   dot = (colob.colPos.x-colob.pos.x) * ori.getFrontX()
        + (colob.colPos.y-colob.pos.y) * ori.getFrontY()
        + (colob.colPos.z-colob.pos.z) * ori.getFrontZ();

  //printf("onbump %d %d  dot %0.2f \n",gt,id, dot);

  float ms; ms = 0.03f*pow;
  if (dot < 0) { na+=ms;}
  else { na-=ms;}
}//rotdoor

void 
xWoodDoor::onBumpAdv(int aid)
{
  //sometimes bump doesnt register?
  //pushact seems to cancel out movement
  //before actor can reach the mover

//  rotDoor(1.0f);
  rotDoor(0.2f);


}//onbump




void 
xWoodDoor::gotHit(float d)
{

}//gothit



