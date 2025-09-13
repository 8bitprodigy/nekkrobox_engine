

#pragma once



class xDoorUseStay : public xPathDoor
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xDoorUseStay(void);
  void onKilled(void);

  void gotUsed(int uid);
  void onBumpAdv(int aid);
  
public:
  void updateFrame(void);

};//xDoorUseStay

REG_ACT_FOR_LOAD(xDoorUseStay)

xDoorUseStay::xDoorUseStay(void)
{
  
}//ctor

void 
xDoorUseStay::onKilled(void)
{

}//onkilled

void 
xDoorUseStay::setExtra(xSaveInfo * xs)
{
  xPathDoor::setExtra(xs);
  
}//setextra

void xDoorUseStay::gotUsed(int uid)
{ 
  open = (open == 1) ? 0 : 1;
  animDone = false; 

}//gotused

void 
xDoorUseStay::onBumpAdv(int aid)
{
  if (animDone) { return; }
  open = 1;
  animDone = false; 
}//onbump

void
xDoorUseStay::updateFrame(void)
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


