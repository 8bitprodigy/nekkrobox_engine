

#pragma once



class xDoorUse : public xPathDoor
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xDoorUse(void);
  void onKilled(void);

  void gotUsed(int uid);
  void onBumpAdv(int aid);
  
public:
  void updateFrame(void);

};//xDoorUse

REG_ACT_FOR_LOAD(xDoorUse)

xDoorUse::xDoorUse(void)
{
  
}//ctor

void 
xDoorUse::onKilled(void)
{

}//onkilled

void 
xDoorUse::setExtra(xSaveInfo * xs)
{
  xPathDoor::setExtra(xs);
  
}//setextra

void xDoorUse::gotUsed(int uid)
{ 

  open = (open == 1) ? 0 : 1;
  animDone = false; 


  if (open == 1) { sendTagMsg(wtag, id, "open"); }
  if (open == 0) { sendTagMsg(wtag, id, "close"); }

}//gotused

void 
xDoorUse::onBumpAdv(int aid)
{
  if (open == 1 && animDone == false) { return; }
 
  open = 1;
  animDone = false; 

  //printf("%d dooruse %d onbumpadv %d  --- %d %d \n",gt,id, aid, open, animDone?1:0);
 
  sendTagMsg(wtag, id, "open");
}//onbump

void
xDoorUse::updateFrame(void)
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


