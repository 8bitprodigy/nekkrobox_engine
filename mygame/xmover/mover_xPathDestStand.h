

#pragma once


//mover that starts if player stands on it 
//use for traps (button on ground)


class xPathDestStand : public xPathMover
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathDestStand(void);
  void init(void);

  void updateColor(void);
  void onMove(void);
  void advHit(float d, int aid, int mid);
  void gotUsed(int uid);
  void gotCmd(std::string str);
  
  void onActNear(xActor * a);
  void onStandAdv(int uid);

};//xPathDestStand

REG_ACT_FOR_LOAD(xPathDestStand)

xPathDestStand::xPathDestStand(void)
{

  hp = 5;
  //drawPass = 3;
  nz = 1.0f;
  asleep = true;
 

}//ctor



void 
xPathDestStand::setExtra(xSaveInfo * xs)
{
  xPathMover::setExtra(xs);

}//setextra


void
xPathDestStand::init(void)
{
  xPathMover::init();

  updateColor();
  update();
}//init

void
xPathDestStand::updateColor(void)
{
  //ignore for this mover
}//updatecolor


void 
xPathDestStand::gotUsed(int uid)
{
  //asleep = false;
}//gotused

void 
xPathDestStand::gotCmd(std::string str)
{
 // if (str == "open") { asleep = false; }
}//gotcmd


void 
xPathDestStand::advHit(float d, int aid, int mid)
{
/*
  if (hp > 9000.0f) { return; } //only trig
  hp -= d;
  if (hp <= 0.0f)
  { 
    

    if (asleep)
    {

      sendTagMsg(wtag, id, "open");
    }//endif3
    
    asleep = false; 
  
  }//endif
  */
  
}//advhit

void 
xPathDestStand::onStandAdv(int uid)
{
  //printf("%d onstand %d \n",gt, id);
  xActor * a;
  a = getAct(playerId);
  if (a==0) {  return; }
  if (a->onMoverId != this->id) { return; }
  asleep = false;
}//onstand

 void 
xPathDestStand::onActNear(xActor * a)
{
  /*
  if (a == 0) { return; }

  printf("%d onactnear pathdeststand %d \n",a);

  if (a->id != playerId || a->onMoverId != this->id) { return; }
  
  asleep = false;
  */
}//onactnear

void 
xPathDestStand::onMove(void)
{

  if (reload > 0) { return; }
  if (path.numNode<=0){return;}
  if (asleep) { return; } //need to update on init


  //mz is used for speed 
  curFrame += speed;
  //printf("%d -- %0.2f %d -- pathstand\n",gt,curFrame, path.numNode);
  if (curFrame >= path.numNode)
  { 
   // printf("%d destpathstand  %d reach end \n",gt,id);
    curFrame = path.numNode - 1; 
    reload = 3; 
    sendTagMsg(wtag, id, "open_stay");  
      asleep = true;
    if (bExploFinish) { kill(); }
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

