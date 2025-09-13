

#pragma once



class xPathDoor : public xPathMover
{
public:
   int open;
   int waitTime;
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathDoor(void);
  void init(void);
  void onKilled(void);
  void updateColor(void);
  void onMove(void);

  void gotUsed(int uid); 
  void gotCmd(std::string str);

  void render(void);

  void onBumpAdv(int aid);
public:
  virtual void updateFrame(void);

};//xPathDoor

REG_ACT_FOR_LOAD(xPathDoor)

xPathDoor::xPathDoor(void)
{

  hp = 50000;
  //drawPass = 3;
  nz = 1.0f;
  animDone = true;
  flags |= FR_TRIGABLE;
  flags |= FR_USEABLE;
  flags |= FR_BLOCKAIM;
 // flags |= FR_BLOCKVIEW;
 // flags |= FR_DOOR; //dont stop enemy
           
  open = 0;
  waitTime = 120;
  wait = 120;

}//ctor


void 
xPathDoor::onKilled(void)
{

}//onkilled

void 
xPathDoor::setExtra(xSaveInfo * xs)
{
  xPathMover::setExtra(xs);
  xs->setInt("open", open);
  xs->setInt("waitTime", waitTime);

  colob.ownerid = id;
}//setextra


void
xPathDoor::init(void)
{
  xPathMover::init();

  colob.ownerid = id;

  waitTime = wait;
  wait = 0;

  updateColor();
  update();
}//init

void
xPathDoor::updateColor(void)
{
  //ignore for this mover
}//updatecolor


void 
xPathDoor::gotCmd(std::string str)
{
  if (str == "togg") { open = (open == 1) ? 0 : 1; animDone = false; }
  if (str == "open") { open = 1; animDone = false; }
  if (str == "close") { open = 0; animDone = false; }
}//gotcmd

void xPathDoor::gotUsed(int uid)
{ 
  //open = (open == 1) ? 0 : 1;
  //animDone = false; 

}//gotused

void 
xPathDoor::onBumpAdv(int aid)
{
  //tricky 
  //for now assume its only the closing state
  //that can you get stuck
  if (animDone) { return; }
  open = 1;
  animDone = false; 
}//onbump

void
xPathDoor::updateFrame(void)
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


void 
xPathDoor::onMove(void)
{

  updateFrame();

  int f0, f1;
  f0 = floorf(curFrame);
  f1 = (f0 + 1) ;
  if (f1 >= path.numNode){f1 = path.numNode - 1;}
  float u;
  u = curFrame - float(f0);

  gamex::xVec3f p0,p1;
  gamex::xQuat q0,q1;

  path.getFrame(f0, p0, q0);
  path.getFrame(f1, p1, q1);


  if (ownerid > 0)
  {
    
     mpos = (p0 + (p1-p0) * u);
     mori.nlerp(q0, q1, u); mori.normalise();
     attachUpdate(ownerid);
     return;
  
  }//enndif

  colob.npos = p0 + (p1-p0) * u;
  colob.nori.nlerp(q0, q1, u); colob.nori.normalise();



}//onmove


void 
xPathDoor::render(void)
{
  if (ownerid <= 0)
  {
    xPathMover::render();
    return;
  }

  xMover::render();

}//render