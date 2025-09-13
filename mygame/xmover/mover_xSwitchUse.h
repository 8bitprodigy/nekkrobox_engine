

#pragma once



class xSwitchUse : public xPathDoor
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xSwitchUse(void);
  void onKilled(void);

  void gotUsed(int uid);
  void onBumpAdv(int aid);
  
public:
  void updateFrame(void);

};//xSwitchUse

REG_ACT_FOR_LOAD(xSwitchUse)

xSwitchUse::xSwitchUse(void)
{
  
}//ctor

void 
xSwitchUse::onKilled(void)
{

}//onkilled

void 
xSwitchUse::setExtra(xSaveInfo * xs)
{
  xPathDoor::setExtra(xs);
  
}//setextra

void xSwitchUse::gotUsed(int uid)
{ 
  open = (open == 1) ? 0 : 1;
  animDone = false; 

  sendTagMsg(dtag, id, "open");

}//gotused

void 
xSwitchUse::onBumpAdv(int aid)
{
  //if (animDone) { return; }
  //open = 1;
  //animDone = false; 
}//onbump

void
xSwitchUse::updateFrame(void)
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


