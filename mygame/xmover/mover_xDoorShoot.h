

#pragma once



class xDoorShoot : public xPathDoor
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xDoorShoot(void);
  void onKilled(void);

  void gotUsed(int uid);
  void onBumpAdv(int aid);
   
  void advHit(float d, int aid, int mid);

public:
  void updateFrame(void);

};//xDoorShoot

REG_ACT_FOR_LOAD(xDoorShoot)

xDoorShoot::xDoorShoot(void)
{
  
}//ctor

void 
xDoorShoot::onKilled(void)
{

}//onkilled

void 
xDoorShoot::setExtra(xSaveInfo * xs)
{
  xPathDoor::setExtra(xs);
  
}//setextra

void xDoorShoot::gotUsed(int uid)
{ 
 // open = (open == 1) ? 0 : 1;
 // animDone = false; 

}//gotused
 
void 
xDoorShoot::advHit(float d, int aid, int mid)
{
  open = 1;
  animDone = false;
}//advhit

void 
xDoorShoot::onBumpAdv(int aid)
{
  //if (animDone) { return; }
 // open = 1;
 // animDone = false; 
}//onbump

void
xDoorShoot::updateFrame(void)
{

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


