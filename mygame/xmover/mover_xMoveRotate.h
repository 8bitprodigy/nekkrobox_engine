

#pragma once



class xMoveRotate : public xMover
{
public:
public:
  void setExtra(xSaveInfo * xs);
public:
  xMoveRotate(void);

  void init(void);
  
  void onMove(void);
    
  void gotHit(float d);
  void advHit(float d, int aid, int mid);

};//xMoveRotate

REG_ACT_FOR_LOAD(xMoveRotate)


xMoveRotate::xMoveRotate(void)
{

}//ctor


void 
xMoveRotate::setExtra(xSaveInfo * xs)
{
  xMover::setExtra(xs);

}//setextra

void
xMoveRotate::init(void)
{
 // ori.rotPitch(1.57f); //debug
 // ori.rotRoll(1.57f); //debug
  xMover::init();
  update();
}//init



void 
xMoveRotate::onMove(void)
{
  if (ownerid > 0)
  {   
    mori.rotYaw(0.005f*speed);
    attachUpdate(ownerid);
  }//endif
  else
  {
   colob.nori.rotYaw(0.005f*speed);
  }

  //base speed
  //0.005
  //1256
  //0.28 deg
  //18deg per sec


}//onMove


void 
xMoveRotate::advHit(float d, int aid, int mid)
{  

}//advhit

void 
xMoveRotate::gotHit(float d)
{

}//gothit



