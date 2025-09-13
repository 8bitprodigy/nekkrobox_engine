

#pragma once



class xMonster : public xActor 
{
public:
  xWalk5 walk; 
public:
  void setExtra(xSaveInfo * xs);
public:
  xMonster(void);
  void init(void);
  void update(void);
  void think(void);

  bool handCol(xActor * a);
  void advHit(float d, int aid, int mid);

public:
  void render(void);

};//xFish

REG_ACT_FOR_LOAD(xMonster)


void 
xMonster::setExtra(xSaveInfo * xs)
{
 xs->setWalk5("walk", walk);

}//setextra

xMonster::xMonster(void)
{

  walk.feetRad = 24.0f; 
  walk.standHeight = 128.0f;
  walk.ceilmode = 1; 
  walk.rad = 32.0f;
  walk.crouchHeight = 43.0f;
  walk.clampGround = true;
  walk.autoCrouch = false;
  walk.useVator = false;
  walk.useDoor = true;

  crad = walk.rad;

  xrad=yrad=zrad=crad;
  yrad = 64.0f + walk.rad;


  team = 3;
  flags = FR_SHOOTABLE;
  matter = MATTER_FLESH;


}//ctor

void 
xMonster::init(void)
{
  pos.setValue(cx,cy,cz);
  walk.pos = pos;

}//init

void 
xMonster::update(void)
{
 float ms;
 ms = 0.99f;

 //printf("%d xmonster update %0.2f \n", gt, vy);

 vx*=ms; vz*=ms; vy-=0.3f;
 walk.vx = vx; walk.vy = vy; walk.vz = vz;
  walk.update();
 vx = walk.vx; vy = walk.vy; vz = walk.vz;

 pos = walk.pos;
 pos.y -= walk.rad;
 cx = pos.x; cy = pos.y; cz = pos.z;
 



 putInGrid();
}//update

void 
xMonster::think(void)
{
  if (walk.onGround) { vy = 6.0f; }

  //vy = 6.0f;

}//think

bool 
xMonster::handCol(xActor * a)
{

  return false;
}//handcol

void 
xMonster::advHit(float d, int aid, int mid)
{

}//advhit

void 
xMonster::render(void)
{
  //xActor::render();

  addShadow(id, pos.x,pos.y,pos.z, 8.0f, 64.0f, 0, 1.0f); 

  setSkin(0); 
  glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
   xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
 
 glColor4f(1,0,0,1);
   xDraw::drawCube3(walk.pos.x,walk.pos.y,walk.pos.z, walk.rad,walk.rad,walk.rad);
 

}//render
