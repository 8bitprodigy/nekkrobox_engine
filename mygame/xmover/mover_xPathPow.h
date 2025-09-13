

#pragma once

//mover that goes forth when triggered

class xPathPow : public xPathMover
{
public:
   int open;
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathPow(void);
  void init(void);
  void onKilled(void);
  void updateColor(void);
  void onMove(void);

  void gotCmd(std::string str);

};//xPathPow

REG_ACT_FOR_LOAD(xPathPow)

xPathPow::xPathPow(void)
{
 // hp = 5000; //non destructable
 // flags |= FR_NODECAL;

  hp = 50000;
  //drawPass = 3;
  nz = 1.0f;
  asleep = true;
  flags |= FR_TRIGABLE;

  open = 1;
  


}//ctor


void 
xPathPow::onKilled(void)
{

}//onkilled

void 
xPathPow::setExtra(xSaveInfo * xs)
{
  xPathMover::setExtra(xs);
  xs->setInt("open", open);
}//setextra


void
xPathPow::init(void)
{
  xPathMover::init();

  updateColor();
  update();
}//init

void
xPathPow::updateColor(void)
{
  //ignore for this mover
}//updatecolor




void 
xPathPow::gotCmd(std::string str)
{
  //printf("%d pathpow cmd  %0.2f \n", gt, ang);
  ang += 0.3;
  if (ang > 3.0f) { ang = 3.0f; }
  asleep = false;
 // if (str == "open")  {   open = 0;   asleep = false;  return; }
 // if (str == "close")  {  open = 1;  asleep = false;  return; }
}//gtocmd


void 
xPathPow::onMove(void)
{

 // printf("%d onmove \n", gt);
  if (path.numNode<=0){return;}
  if (asleep) { return; } //need to update on init

 
  ang -= 0.01f;
  if (ang<-0.25f){ang=-0.25f;}
  float d;
  d = ang; 
  if (d > 0.25f){ d= 0.25f; }
  else if (d<-0.25f) { d =-0.25f; }

  if (d < 0) 
  { curFrame += d * speed;  
    if (curFrame <= 0.0f) { curFrame = 0.0f; asleep = true;}
  }
  else if (d > 0)
  {
   curFrame += d * speed;
   if (curFrame >= path.numNode)
   { curFrame = path.numNode - 1; /*asleep = true;*/ }
  }//endif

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

  colob.npos = p0 + (p1-p0) * u;
  colob.nori.nlerp(q0, q1, u); colob.nori.normalise();



}//onmove




