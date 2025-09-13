

#pragma once


//todo -- a variation
//where it explodes when finished
//(and trigger things?)

//mover that only starts moving after got hit
//or got a significant hp lost 
//also start all other movers with same wtag 

class xPathDest : public xPathMover
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathDest(void);
  void init(void);

  void updateColor(void);
  void onMove(void);

  void advHit(float d, int aid, int mid);
  void gotUsed(int uid);
  void gotCmd(std::string str);


   void pushAct(xActor * a);

};//xPathDest

REG_ACT_FOR_LOAD(xPathDest)

xPathDest::xPathDest(void)
{
 // hp = 5000; //non destructable
 // flags |= FR_NODECAL;

  hp = 5;
  //drawPass = 3;
  nz = 1.0f;
  asleep = true;
  flags |= FR_TRIGABLE;

}//ctor


void 
xPathDest::setExtra(xSaveInfo * xs)
{
  xPathMover::setExtra(xs);

}//setextra


void
xPathDest::init(void)
{
  xPathMover::init();

  updateColor();
  update();
}//init

void
xPathDest::updateColor(void)
{
  //ignore for this mover
}//updatecolor


void 
xPathDest::gotUsed(int uid)
{
  asleep = false;
}//gotused

void 
xPathDest::gotCmd(std::string str)
{
  if (str == "togg") { asleep = false; }
  if (str == "open") { asleep = false; }
  if (str == "open_stay") { asleep = false; }
}//gotcmd


void 
xPathDest::advHit(float d, int aid, int mid)
{
  if (hp > 9000.0f) { return; } //only trig
  hp -= d;
  if (hp <= 0.0f)
  { 
    hp = 10000.0f;

    if (asleep)
    {

      sendTagMsg(wtag, id, "open");
    /*
      int i; int num; xActor * a;
      num = vecAct.size();
      for(i=0;i<num;i+=1)
      {
        a = vecAct[i];
        if (a==this){continue;}
        if (a->hasFlag(FR_TRIGABLE) == false) { continue; }
        if (a->wtag != wtag) { continue; }
        a->gotUsed(id);
      }//nexti
      */
    }//endif3
    
    
    asleep = false; 
  
  }//endif
  
}//advhit

   void 
   xPathDest::pushAct(xActor * a)
   { 
     xMover::pushAct(a);
   }

void 
xPathDest::onMove(void)
{

  if (path.numNode<=0){return;}
  if (asleep) { return; } //need to update on init


  curFrame += speed;

//  curFrame += 1000;//debug
  //curFrame = 15; //debug

  if (curFrame >= path.numNode)
  { 
    curFrame = path.numNode - 1; 
    //asleep somehow disables collision
    // update because it only pushact
    // that pushes the player out
   // reload += 1;
   // if (reload >= 3) { asleep = true; }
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

