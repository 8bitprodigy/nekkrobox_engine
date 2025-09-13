

#pragma once


//mover that goes to open or closed 
//but in path 

//use waitTime (or "wt" in editor)
//to set frames to sleep before moving
//used to wait for doors to open or close
//   for doors use pathonsleep


class xPathTogg : public xPathMover
{
public:
   int open;
   int waitTime;
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathTogg(void);
  void init(void);
  void onKilled(void);
  void updateColor(void);
  void onMove(void);

  void gotUsed(int uid);
  void gotCmd(std::string str);

  void render(void);
  
public:
  virtual void updateFrame(void);

};//xPathTogg

REG_ACT_FOR_LOAD(xPathTogg)

xPathTogg::xPathTogg(void)
{
 // hp = 5000; //non destructable
 // flags |= FR_NODECAL;

  hp = 50000;
  //drawPass = 3;
  nz = 1.0f;
  animDone = true;
  flags |= FR_TRIGABLE;

  open = 0;
  waitTime = 120;

}//ctor


void 
xPathTogg::onKilled(void)
{

}//onkilled

void 
xPathTogg::setExtra(xSaveInfo * xs)
{
  xPathMover::setExtra(xs);
  xs->setInt("open", open);
  xs->setInt("waitTime", waitTime);

  
}//setextra


void
xPathTogg::init(void)
{
  xPathMover::init();

  //waitTime = atoi(wstr.c_str() );
  waitTime = wait;

  updateColor();
  update();
}//init

void
xPathTogg::updateColor(void)
{
  //ignore for this mover
}//updatecolor




void 
xPathTogg::gotCmd(std::string str)
{
  printf("%d %d got yer message: %s \n",gt,id, str.c_str() );
//    wait = gt + 120; //hack  
    wait = gt + waitTime;

  if (str == "togg") { str = open == 1 ? "close" : "open"; }

  if (str == "open")  {   open = 1;   animDone = false;  return; }
  if (str == "open_stay")  {   open = 1;   animDone = false;  return; }
  if (str == "close")  {  open = 0;  animDone = false;  return; }
  if (str == "close_stay")  {  open = 0;  animDone = false;  return; }
}//gtocmd

void xPathTogg::gotUsed(int uid)
{ 
  open = (open == 1) ? 0 : 1;
  animDone = false; 

}//gotused


void
xPathTogg::updateFrame(void)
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


void 
xPathTogg::onMove(void)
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
xPathTogg::render(void)
{
  if (ownerid <= 0)
  {
    xPathMover::render();
    return;
  }

  xMover::render();

}//render