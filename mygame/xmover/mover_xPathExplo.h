

#pragma once


//mover that makes explosions and quake fx 

class xPathExplo : public xPathMover
{
public:
  int kframe;
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathExplo(void);
  void init(void);
  void onKilled(void);
  void onMove(void);
  void gotUsed(int uid);
  void gotCmd(std::string str);

};//xPathExplo

REG_ACT_FOR_LOAD(xPathExplo)

xPathExplo::xPathExplo(void)
{

  hp = 5;
  //drawPass = 3;
  nz = 1.0f;
  asleep = true;
  
  flags = FR_TRIGABLE;
  
  visible = false;


  kframe = 0;

}//ctor


void 
xPathExplo::onKilled(void)
{

}//onkilled

void 
xPathExplo::setExtra(xSaveInfo * xs)
{
  xPathMover::setExtra(xs);

  xs->setInt("kframe", kframe);
}//setextra


void
xPathExplo::init(void)
{
  xPath * p;
  p = vecPath.getPath(wname);
  if (p == 0)
  { path.loadPath( mapDir+"/"+wname+".path"); }
  else { path.copyPath(p); } 
}//init

void 
xPathExplo::gotUsed(int uid)
{
  asleep = false;
}//gotused

void 
xPathExplo::gotCmd(std::string str)
{
  if (str == "open") { asleep = false; }
  if (str == "open_stay") { asleep = false; }
}//gotcmd


 
void 
xPathExplo::onMove(void)
{

  if (path.numNode<=0){return;}
  if (asleep) { return; } //need to update on init

  int f;
  f = int(curFrame);

  //this will need adjusting
  if (f != kframe)
  {
    kframe = f;
    
    xChunk * xc;
    xc = addGlobChunkExplo(cx,cy,cz);
     xc->pos =  pos;
     xc->pos.x += fxrand.getRand2()*128.0f;
     xc->pos.y += fxrand.getRand2()*128.0f;
     xc->pos.z += fxrand.getRand2()*128.0f;
     xc->vel.y = 1.0f;
     xc->spin = fxrand.getRand2()*0.01f;
     //xc->ang = fxrand.getRand()*6.28f;
     xc->size += fxrand.getRand2()*64.0f;
     //xc->size = 128.0f;
    if ((camPos-pos).getMag()<2048.0f)
    {   quakePow = 1.0f;  if (quakeTime < 100)    { quakeTime += 20; } }
  }//endif

  curFrame += speed;

  if (curFrame >= path.numNode)
  { curFrame = path.numNode - 1; dead = true; }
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




