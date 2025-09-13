

#pragma once


class xCrumble : public xDeco
{
public:
  xCrumble(void);
  void onActNear(xActor * a);
  void advHit(float d, int aid, int mid);
};//xcrumble

xCrumble::xCrumble(void)
{ asleep = false; matter = MATTER_ROCK; } 

void 
xCrumble::advHit(float d, int aid, int mid) {}

void 
xCrumble::onActNear(xActor * a)
{
  if (a->onMoverId == id)
  { 
    if ((a->specType == ST_BEAST || a->id == playerId)==false){ return; }
    printf("crum onactnear %d %d %0.2f \n",gt,id,hp);
    hp -= 3.0f; if (hp<=0){kill();return;}
  }//endif
}//onactnear





class xTrigSpin : public xMover
{
public:
  void init(void);
  
  void onMove(void);

  void advHit(float d, int aid, int mid);

};//xTrigSpin

REG_ACT_FOR_LOAD(xTrigSpin)


void
xTrigSpin::init(void)
{
  xMover::init();
  update();
}//init


void 
xTrigSpin::onMove(void)
{
 
  ang *= 0.99f;
  //printf("onmove %0.2f %0.2f \n", ang, ma);
  if (ownerid > 0)
  {   
    mori.rotYaw(ang);
    attachUpdate(ownerid);
  }//endif
  else
  {
   colob.nori.rotYaw(ang);
  }
}//onMove

void 
xTrigSpin::advHit(float d, int aid, int mid)
{  
  ang += 0.07f;
  sendTagMsg(wtag, id, "open");
}//advhit








class xScreenDeco : public xMover
{
public:
  xScreenDeco(void);
  void init(void);
  void advHit(float d, int aid, int mid);
  void render(void);
};//xDeco

REG_ACT_FOR_LOAD(xScreenDeco)

xScreenDeco::xScreenDeco(void)
{
  flags |= FR_NODECAL;
  flags |= FR_TRIGABLE;
  flags |= FR_NOLIGHT;
    asleep = true;
}//ctor

void 
xScreenDeco::init(void)
{
  xMover::init();
  updateColor();
  update();
  //skin = waveSkin;
 
}//init

void 
xScreenDeco::advHit(float d, int aid, int mid)
{
  if (wallhit > 0) { return; }
  wallhit = 1;
  onKilled();
 skin = 0; 
 rgba[0]=0;
 rgba[1]=0;
 rgba[2]=0;

}//advhit



void 
xScreenDeco::render(void)
{
  if (isVisible(cx, cy, cz, xrad)==false) { return; }

  if (meshPtr != 0)
  {
    if (wallhit > 0) { setSkin(skin); }
    else { setSkin(waveSkin); }
    glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);
  }//endif

}//render




class xPathMonst : public xPathMover
{
public:
  xPathMonst(void);
  void init(void);
  void onMove(void);
  bool handCol(xActor * a);
};//xpathmonst

xPathMonst::xPathMonst(void)
{}//ctor

void
xPathMonst::init(void)
{
  xPathMover::init();
  flags = 0;
}//init

bool 
xPathMonst::handCol(xActor * a)
{
  if (a->id == playerId) { wait = gt+ 80; }
 return false;
}//handcol


void 
xPathMonst::onMove(void)
{


  xPathMover::onMove();
}//onmove







class xBoulder : public xPathDest
{
public:
  xBoulder(void);

  void pushAct(xActor * a);

};//xboulder

xBoulder::xBoulder(void)
{
  //flags = FR_TRIGABLE;
  flags |= FR_CRUSHER;

}//ctor


 void 
xBoulder::pushAct(xActor * a)
{

  //tests for box -- not good
  //  a->gotHit(999);

  if (a->hp <= 0.0f) { return; }

  gamex::xVec3f spos;
  spos = a->pos;

  //so now you can run after it and dont get damaged
  spos.x -= a->vx;  spos.y -= a->vy;  spos.z -= a->vz;

  //do it twice and we are in business
  //you can travel on top of the boulder even
  spos.x -= a->vx;  spos.y -= a->vy;  spos.z -= a->vz;


    colob.getClosest(&spos, a->crad);
 
  if (colob.bHit)
  { 
   float d;
   d = (colob.colPos - a->pos).getMag();
   //printf("%d d %0.2f  \n",gt, d);

   //of course this crushes you if you are not in the way as well
   if (d < a->crad+8.0f) { a->gotHit(50); }
   //a->gotImp(


  }//endif


  //it seems the pushing out already works
  //and not hurting when not moving also works
  //puts itself to sleep at end of path

  xMover::pushAct(a);

}//pushact

