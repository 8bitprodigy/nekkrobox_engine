

#pragma once


//mover that goes to open or closed 
//but in path 

//argh: these things would need to be parented to something
// but we cannot correctly epxort those yet 

class xPathUse : public xPathMover
{
public:
   int open;
public:
  void setExtra(xSaveInfo * xs);
public:
  xPathUse(void);
  void init(void);
  void onKilled(void);
  void updateColor(void);
  void onMove(void);

  void gotUsed(int uid);
  void trigTag(int tag, bool msg);
  void advHit(float d, int aid, int mid);

};//xPathUse

REG_ACT_FOR_LOAD(xPathUse)

xPathUse::xPathUse(void)
{
 // hp = 5000; //non destructable
 // flags |= FR_NODECAL;

  hp = 50000;
  //drawPass = 3;
  nz = 1.0f;
  asleep = true;
//  flags |= FR_TRIGABLE;
  flags |= FR_USEABLE;

  open = 1;

}//ctor


void 
xPathUse::onKilled(void)
{

}//onkilled

void 
xPathUse::setExtra(xSaveInfo * xs)
{
  xPathMover::setExtra(xs);
  xs->setInt("open", open);
}//setextra


void
xPathUse::init(void)
{
  xPathMover::init();

  cmd = 1;
  
  wallhit = -1;

  updateColor();
  update();
}//init

void
xPathUse::updateColor(void)
{
  //ignore for this mover
}//updatecolor




void 
xPathUse::trigTag(int tag, bool msg)
{
  sendTagMsg(tag, id, msg?"open":"close");
  /*
  int i; int num; xActor * a;
  num = vecAct.size();
  for(i=0;i<num;i+=1)
  {
    a = vecAct[i];
    if (a==this){continue;}
    if (a->hasFlag(FR_TRIGABLE) == false) { continue; }
    if (a->wtag != tag) { continue; }
   // a->gotUsed(id);
    if (msg) { a->gotCmd("open"); }
    else { a->gotCmd("close"); }
  }//nexti
  */
}//trigtag

void xPathUse::gotUsed(int uid)
{ 
  //todo -- bug -- collision with player sets wallhit
  //yea is the prevent door from closing hack in xWalk5
  /*
  if (wallhit >= 0 && wallhit < 2) 
  { 
    if (wallhit==1) { return; } 
    printf("%d used once %d -- no longer useable  (uid %d) (wh %d) \n",gt,id, uid, wallhit);
    wallhit=1; remFlag(FR_USEABLE);
  }//endif
  */
  if (canJump) { remFlag(FR_USEABLE); } //canjump for use once
  open = (open == 1) ? 0 : 1; asleep = false; cmd = 0;
}//gotused


void 
xPathUse::advHit(float d, int aid, int mid)
{
  return;
 // printf("%d advhit %d %d \n", gt, id, cmd);
  if (cmd == 0){return;}
 // printf("%d advhit %d \n", gt, id);
  if (aid==playerId){ gotUsed(aid); }
}//advhit

void 
xPathUse::onMove(void)
{

  if (path.numNode<=0){return;}
  if (asleep) { return; } //need to update on init

  if (cmd == 1)
  {
    if (ownerid > 0) { attachUpdate(ownerid);  }
    else { asleep = true;  }
    return;
  }//endif



  if (open == 1) 
  { curFrame -= speed;  
    if (curFrame <= 0.0f) { curFrame = 0.0f; trigTag(wtag, true); cmd = 1;}
  }
  else // if (open == 0)
  {
   curFrame += speed;
   if (curFrame >= path.numNode)
   { curFrame = path.numNode - 1; trigTag(wtag, false); cmd = 1; }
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



