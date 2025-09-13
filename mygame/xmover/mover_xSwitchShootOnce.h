

#pragma once



class xSwitchShootOnce : public xPathDoor
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xSwitchShootOnce(void);
  void onKilled(void);

  void gotUsed(int uid);
  void onBumpAdv(int aid);
  void gotCmd(std::string str);

  void advHit(float d, int aid, int mid);
public:
  void updateFrame(void);

};//xSwitchShootOnce

REG_ACT_FOR_LOAD(xSwitchShootOnce)

xSwitchShootOnce::xSwitchShootOnce(void)
{
  flags |= FR_NODECAL;
}//ctor

void 
xSwitchShootOnce::onKilled(void)
{

}//onkilled

void 
xSwitchShootOnce::setExtra(xSaveInfo * xs)
{
  xPathDoor::setExtra(xs);
  
}//setextra


void 
xSwitchShootOnce::advHit(float d, int aid, int mid)
{
  if (open == 1) { return; }

  printf("%d advhit switch once %d \n", gt, id);

  open = 1;
  animDone = false; 

  sendTagMsg(dtag, id, "open");
}//advhit

void xSwitchShootOnce::gotCmd(std::string str)
{

}//gotcmd


void xSwitchShootOnce::gotUsed(int uid)
{ 
  /*
  open = (open == 1) ? 0 : 1;
  animDone = false; 

  sendTagMsg(dtag, id, "open");
*/
}//gotused

void 
xSwitchShootOnce::onBumpAdv(int aid)
{
  //if (animDone) { return; }
  //open = 1;
  //animDone = false; 
}//onbump

void
xSwitchShootOnce::updateFrame(void)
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


