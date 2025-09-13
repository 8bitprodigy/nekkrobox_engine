

#pragma once


//mover that goes to selected frame //startframe

class xPathFrame : public xPathMover
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathFrame(void);
  void init(void);
  void onKilled(void);
  void updateColor(void);
  void onMove(void);
  
  void gotUsed(int uid);
  void gotCmd(std::string str);

};//xPathFrame

REG_ACT_FOR_LOAD(xPathFrame)

xPathFrame::xPathFrame(void)
{
 // hp = 5000; //non destructable
 // flags |= FR_NODECAL;

  hp = 50000;
  //drawPass = 3;
  nz = 1.0f;
  asleep = true;
  flags |= FR_TRIGABLE;

  startFrame = 0.0f;

}//ctor


void 
xPathFrame::onKilled(void)
{

}//onkilled

void 
xPathFrame::setExtra(xSaveInfo * xs)
{
  xPathMover::setExtra(xs);

}//setextra


void
xPathFrame::init(void)
{
  xPathMover::init();

  updateColor();
  update();
}//init

void
xPathFrame::updateColor(void)
{
  //ignore for this mover
}//updatecolor




void 
xPathFrame::gotCmd(std::string str)
{
  printf("%d %d got yer message: %s \n",gt,id, str.c_str() );

  //e.g.  frame50  makes it go to frame50 
  
  int k;
  k = str.find("frame");
  if (k == -1) { return; }
  k = atoi( str.substr(5).c_str() );  
  if (int(startFrame) == k) { return; }

    if (k < 0) { return; }
    if (k > path.numNode) { return; }
  
  startFrame = float(k);
  asleep = false;
  
}//gtocmd

void xPathFrame::gotUsed(int uid)
{ asleep = false; }

void 
xPathFrame::onMove(void)
{

  if (path.numNode<=0){return;}
  if (asleep) { return; } //need to update on init


  //mz is used for speed 
 
  if (curFrame < startFrame)
  {
    curFrame += speed;
    if (curFrame >= startFrame)
    { curFrame = startFrame; asleep = true;}
  }
  else if (curFrame > startFrame)
  {
    curFrame -= speed;
    if (curFrame <= startFrame)
    { curFrame = startFrame; asleep = true;}
  }//endif


/*
  if (open == 1) 
  { curFrame -= 0.25f * mz;  
    if (curFrame <= 0.0f) { curFrame = 0.0f; asleep = true;}
  }
  else // if (open == 0)
  {
   curFrame += 0.25f * mz;
   if (curFrame >= path.numNode)
   { curFrame = path.numNode - 1; asleep = true; }
  }//endif
  */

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

