

#pragma once



class xDoorTrig : public xPathDoor
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xDoorTrig(void);
  void onKilled(void);

  void gotUsed(int uid);
  void onBumpAdv(int aid);
   
  void advHit(float d, int aid, int mid);

public:
  void updateFrame(void);

};//xDoorTrig

REG_ACT_FOR_LOAD(xDoorTrig)

xDoorTrig::xDoorTrig(void)
{
  remFlag(FR_USEABLE);
  flags |= FR_TRIGABLE;
  flags |= FR_BLOCKVIEW;
  wait = 120;
}//ctor

void 
xDoorTrig::onKilled(void)
{

}//onkilled

void 
xDoorTrig::setExtra(xSaveInfo * xs)
{
  xPathDoor::setExtra(xs);
  
}//setextra

void xDoorTrig::gotUsed(int uid)
{ 
 // open = (open == 1) ? 0 : 1;
 // animDone = false; 

}//gotused
 
void 
xDoorTrig::advHit(float d, int aid, int mid)
{
 // open = 1;
  //animDone = false;
}//advhit

void 
xDoorTrig::onBumpAdv(int aid)
{
  if (open == 0 && animDone == false)
  { open = 1; }
  //if (animDone) { return; }
 // open = 1;
 // animDone = false; 
}//onbump

void
xDoorTrig::updateFrame(void)
{
  if (open == 1)
  {
    wait += 1; 
    if (wait>waitTime) 
    {wait = 0; open = 0; animDone = false; }
  }//endif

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


