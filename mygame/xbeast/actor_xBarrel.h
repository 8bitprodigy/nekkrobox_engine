

#pragma once


class xBarrel : public xActor 
{
public:
  xWalk5 walk; 
  xMdx4 * meshPtr;
  
public:
  void setExtra(xSaveInfo * xs);
public:
  xBarrel(void);
  void init(void);
  void update(void);
 
  void onYawPush(float yp);  //used by mover
  void onPush(float ax, float ay, float az);   //used by mover
  void setPos(float ax, float ay, float az);   //used for heldobject

  void handBlock(xActor * a);
  bool handCol(xActor * a);

  void gotImp(float ax, float ay, float az);

  void onKilled(void);

public:
  void render(void);


};//xBarrel

REG_ACT_FOR_LOAD(xBarrel)


void 
xBarrel::onYawPush(float yp)
{
 // printf("yawpush %0.5f \n", yp);
  ang += yp;

  //asleep = false; 
  //if(asleep) { wakeUp(); }
}//onyawpush

void 
xBarrel::setPos(float ax, float ay, float az)
{

  walk.pos.setValue(ax,ay,az);
}//setpos

void 
xBarrel::onPush(float ax, float ay, float az)
{
//  asleep = false; 

  float kx,ky,kz;
  kx=ax-pos.x; ky=ay-pos.y; kz=az-pos.z;

  pos.setValue(ax,ay,az);
  walk.pos = pos;

  
  //fix for getting defeated on elevator camera bug
  //if (defeat) { return; }
  
  walk.drawPos.x += kx;
  walk.drawPos.y += ky;
  walk.drawPos.z += kz;

  //if(asleep) { wakeUp(); }

}//onpush


void 
xBarrel::setExtra(xSaveInfo * xs)
{
 xs->setWalk5("walk", walk);

 xs->setMdxPtr("meshPtr", &meshPtr);

}//setextra

xBarrel::xBarrel(void)
{

  walk.feetRad = 24.0f; 
  walk.standHeight = 64.0f;
  walk.clampExtra = 128.0f - walk.standHeight;
  walk.ceilmode = 1; 
  walk.rad = 48.0f;
  walk.crouchHeight = 43.0f;
  walk.clampGround = false;
  walk.autoCrouch = false;
  walk.useVator = false;
  walk.useDoor = false;

  crad = walk.rad;

  xrad=yrad=zrad=crad;
  yrad = walk.standHeight; // 64.0f + walk.rad;
  drawOffy = -yrad;

  team = 0;
  flags |= FR_SHOOTABLE;
  flags |= FR_BLOCK;
  
  flags |= FR_USEABLE;
  flags |= FR_HELDABLE;

  flags |= FR_PUSHABLE;

  matter = MATTER_FLESH;
  matter = MATTER_BARREL;

  group = 0;

  requestMesh("barrel");
  meshPtr = getMeshByName("barrel");
//  hp = 100.0f;

  hp = 50.0f;


}//ctor

void 
xBarrel::init(void)
{
  cy += yrad+1;
  pos.setValue(cx,cy,cz);
  walk.pos = pos;

  ang = atan2f(ori.getFrontZ(), ori.getFrontX() );

  walk.ownerid = id;

  hp = 20.0f + mrand.getRand() * 60.0f;

  getLmapRgba(pos, rgbax);
}//init


void 
xBarrel::update(void)
{
 float ms;


 ms = 0.97f;
 vx*=ms; vz*=ms; vy-=0.3f;
 onMoverId = -1;

 checkCol();

 walk.vx = vx; walk.vy = vy; walk.vz = vz;
  walk.update();
  walk.updateDraw();
 vx = walk.vx; vy = walk.vy; vz = walk.vz;
 if (onMoverId < 0)
 { onMoverId = walk.onMoverId; }

 pos = walk.pos;
 cx = pos.x; cy = walk.drawPos.y; cz = pos.z;
 

 putInGrid();
}//update



void 
xBarrel::handBlock(xActor * a)
{

  float d; float dot;
  gamex::xVec3f norm;

  norm  = pos - a->pos;

    d = getMag(norm.x, norm.z); 
    if (d > (crad+a->crad)) { return; }

    //on top of blocker
    if (cy-yrad+16.0f > a->cy + a->yrad)
    { 
      vx *= 0.95f;
      vz *= 0.95f;
      if (vy<0.0f) {vy=0.0f;  } 
      onMoverId = a->onMoverId; 
     return; 
    }

    //below blocker
    if (a->cy - a->yrad >= cy + yrad ) { return; } 

    if (d==0.0f) { return; }
     norm.x /= d;
     norm.z /= d;
    dot = norm.x*vx + norm.z*vz; 

    if (dot < 0.0f) 
    { 
      wallhit = 1;
      vx -= norm.x * dot;  
      vz -= norm.z * dot;
    }//endif
}//handblock

bool 
xBarrel::handCol(xActor * a)
{

  if (a->hasFlag(FR_BLOCK)) { handBlock(a); }

  return true;
}//handcol



void 
xBarrel::gotImp(float ax, float ay, float az)
{
  if (ay < 0.0f ) { ay = 0.0f; }

  float ms;
  ms = 0.350f;

  vx += ax*ms;
  vy += ay*ms;
  vz += az*ms;

}//gotimp



void 
xBarrel::render(void)
{
  //xActor::render();

   if (isVisible(cx,cy,cz, yrad+yrad)==false) { return; }

  if (state >= 0) { addShadow(id, pos.x,pos.y,pos.z, 8.0f, 64.0f, 0, 1.0f);  }

  if (debugView)
  {
    setSkin(0); 
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
     xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
   
   glColor4f(1,0,0,1);
     xDraw::drawCube3(walk.pos.x,walk.pos.y,walk.pos.z, walk.rad,walk.rad,walk.rad);
  }//endif   

  if ((id+gt)%15==0) { getLmapRgba(pos, rgbax); }

  enableLight();
     xMdx4 * mesh;
//   mesh = getMeshByName("monster");
   mesh = meshPtr;
   setSkin(mesh->skin); 
    //glColor4f(0.5,0.5,0.5,1);
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f);
    gamex::xQuat q;
     if(mesh!=0)
     {drawMesh(mesh, pos.x, walk.drawPos.y+drawOffy, pos.z, &q, 1.0f,0,0); }
  disableLight();

}//render

void 
xBarrel::onKilled(void)
{
  gameSound3Name("barrel",cx, cy,cz, 0.5f);

  int i; xActor * a;
  for (i=0;i<8;i+=1)
  {

        a = new xRock();
        a->wstr ="plank";
         a->cx = cx;
         a->cy = cy;
         a->cz = cz;
         a->vx = mrand.getRand2()*5;
         a->vy = mrand.getRand()*5;
         a->vz = mrand.getRand2()*5;
         a->hp = 1.0f + mrand.getRand()*3.0f;
         a->scale = 0.3f + mrand.getRand()*1.1f;
         a->scale *= 0.5f;
         a->rgba[0] = rgba[0] * rgbax[0];
         a->rgba[1] = rgba[1] * rgbax[1];
         a->rgba[2] = rgba[2] * rgbax[2];
         a->ori.rotYaw(mrand.getRand()*6.28f);
         a->ori.rotPitch(mrand.getRand()*6.28f);
        
        addAct(a);
  }//nexti

  //addEnemy("slime", pos); return;

  if (mrand.getRand() < 0.5f)
  {
    addItem("bottle", pos);
  }
  else  if (mrand.getRand() < 0.5f)
  {
    addItem("bulletbox", pos);

  }
  else  if (mrand.getRand() < 0.25f)
  {
    addEnemy("slime", pos);

  }//endif

}//onkilled

