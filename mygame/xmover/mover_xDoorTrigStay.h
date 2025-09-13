

#pragma once



class xDoorTrigStay : public xPathDoor
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xDoorTrigStay(void);
  void onKilled(void);

  void gotUsed(int uid);
  void onBumpAdv(int aid);
   
  void advHit(float d, int aid, int mid);

public:
  void updateFrame(void);

};//xDoorTrigStay

REG_ACT_FOR_LOAD(xDoorTrigStay)

xDoorTrigStay::xDoorTrigStay(void)
{
  remFlag(FR_USEABLE);
  flags |= FR_TRIGABLE;
  flags |= FR_BLOCKVIEW;
  wait = 120;
}//ctor

void 
xDoorTrigStay::onKilled(void)
{

}//onkilled

void 
xDoorTrigStay::setExtra(xSaveInfo * xs)
{
  xPathDoor::setExtra(xs);
  
}//setextra

void xDoorTrigStay::gotUsed(int uid)
{ 
 // open = (open == 1) ? 0 : 1;
 // animDone = false; 

}//gotused
 
void 
xDoorTrigStay::advHit(float d, int aid, int mid)
{
   if (aid == playerId) { printf("mover tag %d  dt %d \n", wtag, dtag); }
 // open = 1;
 // animDone = false;
}//advhit

//bug -- opens on bump regardless

void 
xDoorTrigStay::onBumpAdv(int aid)
{
  if (open == 0 && animDone == false)
  { open = 1; }
  //if (animDone) { return; }
 // open = 1;
 // animDone = false; 
}//onbump

void
xDoorTrigStay::updateFrame(void)
{
  /*
  if (open == 1)
  {
    wait += 1; 
    if (wait>waitTime) 
    {wait = 0; open = 0; animDone = false; }
  }//endif
  */

  if (path.numNode<=0){return;}
  if (animDone) { return; } 
  if (wait > gt) { return; }

  if (open == 0) 
  { curFrame -= speed;  
    if (curFrame <= 0.0f) { curFrame = 0.0f; animDone = true;}
  }
  else if (open == 1)
  {
   curFrame += speed;
   if (curFrame >= path.numNode)
   { curFrame = path.numNode - 1; animDone = true; }
  }//endif

}//updateframe


