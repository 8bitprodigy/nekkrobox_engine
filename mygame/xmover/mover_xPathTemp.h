

#pragma once

// a path mover that self destructs at the end of move 
// created by xMakeVator actor 

class xPathTemp : public xPathMover
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathTemp(void);
  void init(void);

  void onMove(void);

  void updateColor(void);

};//xPathTemp

REG_ACT_FOR_LOAD(xPathTemp)

xPathTemp::xPathTemp(void)
{

}//ctor


void 
xPathTemp::setExtra(xSaveInfo * xs)
{
  xPathMover::setExtra(xs);

}//setextra


void
xPathTemp::init(void)
{
  xPathMover::init();

  updateColor();
  update();
}//init

void
xPathTemp::updateColor(void)
{
  //ignore for this mover
}//updatecolor


void 
xPathTemp::onMove(void)
{

  if (path.numNode<=0){ dead = true; return;}

  curFrame += speed;

  if (curFrame >= path.numNode)
  { 
    curFrame = path.numNode - 1; 
    asleep = true;
    dead = true;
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

