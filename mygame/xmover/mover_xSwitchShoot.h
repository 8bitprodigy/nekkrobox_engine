

#pragma once



class xSwitchShoot : public xPathDoor
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xSwitchShoot(void);
  void onKilled(void);

  void gotUsed(int uid);
  void onBumpAdv(int aid);
     
  void advHit(float d, int aid, int mid);
public:
  void updateFrame(void);

};//xSwitchShoot

REG_ACT_FOR_LOAD(xSwitchShoot)

xSwitchShoot::xSwitchShoot(void)
{
  flags |= FR_NODECAL;
}//ctor

void 
xSwitchShoot::onKilled(void)
{

}//onkilled

void 
xSwitchShoot::setExtra(xSaveInfo * xs)
{
  xPathDoor::setExtra(xs);
  
}//setextra


void 
xSwitchShoot::advHit(float d, int aid, int mid)
{
  if (dmgTime > gt) { return; }
  dmgTime = gt + 15;

  open = (open == 1) ? 0 : 1;
  animDone = false; 

  sendTagMsg(dtag, id, "open");
}//advhit

void xSwitchShoot::gotUsed(int uid)
{ 
  /*
  open = (open == 1) ? 0 : 1;
  animDone = false; 

  sendTagMsg(dtag, id, "open");
*/
}//gotused

void 
xSwitchShoot::onBumpAdv(int aid)
{
  //if (animDone) { return; }
  //open = 1;
  //animDone = false; 
}//onbump

void
xSwitchShoot::updateFrame(void)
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


