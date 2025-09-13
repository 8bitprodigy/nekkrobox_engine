

#pragma once



class xMonster : public xActor 
{
public:
  xWalk5 walk; 
  float drawAng;
public:
  void setExtra(xSaveInfo * xs);
public:
  xMonster(void);
  void init(void);
  void update(void);
  void think(void);

  void handBlock(xActor * a);
  bool handCol(xActor * a);
  void advHit(float d, int aid, int mid);

public:
  void render(void);

};//xMonster

REG_ACT_FOR_LOAD(xMonster)


void 
xMonster::setExtra(xSaveInfo * xs)
{
 xs->setWalk5("walk", walk);

 xs->setFloat("drawAng", drawAng);

}//setextra

xMonster::xMonster(void)
{

  drawAng = 0.0f;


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
  flags |= FR_SHOOTABLE;
  flags |= FR_BLOCK;
  matter = MATTER_FLESH;


  requestMesh("monster");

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


 wallhit = 0;
 checkCol();
 if (wallhit > 0)
 { ang = atan2f(vz,vx); ang += 0.5f; }


 ms = 5.0f;
 walk.adot = 2.0f;
 if (walk.wallHit)
 { ang = atan2f(vz,vx); ang += 0.5f; }
 if (walk.edgeTest(ang))
 { vx = 0; vz = 0;  ang += 1.57f + 0.5f; }
 
 vx = cosf(ang) * ms;
 vz = sinf(ang) * ms;


 drawAng = angLerp(drawAng, ang, 0.1f, 0.1f);

 //printf("%d xmonster update %0.2f \n", gt, vy);

 ms = 0.99f;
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
  //if (walk.onGround) { vy = 6.0f; }

  //vy = 6.0f;

}//think



void 
xMonster::handBlock(xActor * a)
{

  float d; float dot;
  gamex::xVec3f norm;

  norm  = pos - a->pos;

  if (a->yrad > yrad){  d = getMag(norm.x, norm.z); }
  else {  d = norm.getMag(); }
    if (d > (crad+a->crad)) { return; }

    //bounce on head
    if (cy-yrad+16.0f > a->cy + a->yrad)
    { if (vy<0.0f) {vy=6.0f; } }

//    if (a->hasFlag(FR_WAKEABLE))
 //   { a->wakeUp(); }
   
    if (d==0.0f) { return; }
    norm.x /= d;
    norm.z /= d;
    dot = norm.x*vx + norm.z*vz; 

    if (dot < 0.0f) 
    { 
      wallhit = 1;
      vx -= norm.x * dot;  
      vz -= norm.z * dot;
    }
}//handblock

bool 
xMonster::handCol(xActor * a)
{

  if (a->hasFlag(FR_BLOCK)) { handBlock(a); }

  return true;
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
 

  enableLight();
     xMdx4 * mesh;
   mesh = getMeshByName("monster");
    setSkin(0); 
    glColor4f(0.5,0.5,0.5,1);
    gamex::xQuat q;
     q.rotYaw(-drawAng-1.57f);
      drawMesh(mesh, pos.x,pos.y, pos.z, &q, 1.0f,0,0);
  disableLight();

}//render
