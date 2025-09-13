

#pragma once


class xExploBarrel : public xActor 
{
public:
  xWalk5 walk; 
  xMdx4 * meshPtr;
  
public:
  void setExtra(xSaveInfo * xs);
public:
  xExploBarrel(void);
  void init(void);
  void update(void);

  
  void onKilled(void);
  void advHit(float d, int aid, int mid);
 
 
  void onYawPush(float yp);  //used by mover
  void onPush(float ax, float ay, float az);   //used by mover
  void setPos(float ax, float ay, float az);   //used for heldobject

  void handBlock(xActor * a);
  bool handCol(xActor * a);

  void gotImp(float ax, float ay, float az);

public:
  void render(void);


};//xExploBarrel

REG_ACT_FOR_LOAD(xExploBarrel)


void 
xExploBarrel::onYawPush(float yp)
{
 // printf("yawpush %0.5f \n", yp);
  ang += yp;

  asleep = false; 

  //if(asleep) { wakeUp(); }
}//onyawpush

void 
xExploBarrel::setPos(float ax, float ay, float az)
{

  walk.pos.setValue(ax,ay,az);
}//setpos

void 
xExploBarrel::onPush(float ax, float ay, float az)
{

  asleep = false; 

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
xExploBarrel::onKilled(void)
{

}//onkilled

void 
xExploBarrel::advHit(float d, int aid, int mid)
{
 
  asleep = false;
  hp -= d;
  if (hp < 0.5f) { hp = 0.5f; }
//  xActor::advHit(d,aid,mid);
}//advhit

void 
xExploBarrel::setExtra(xSaveInfo * xs)
{
 xs->setWalk5("walk", walk);

 xs->setMdxPtr("meshPtr", &meshPtr);

}//setextra

xExploBarrel::xExploBarrel(void)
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

//  team = 0;
  team = 13;
  flags |= FR_SHOOTABLE;
  flags |= FR_BLOCK;
  
  //flags |= FR_USEABLE;
  //flags |= FR_HELDABLE;

  matter = MATTER_FLESH;
  matter = MATTER_BARREL;

  group = 0;

  requestMesh("explobarrel");
  requestMesh("explobarrel1");
  requestMesh("explobarrel2");
  meshPtr = getMeshByName("explobarrel");
  hp = 50.0f;


}//ctor

void 
xExploBarrel::init(void)
{
  cy += yrad+1;
  pos.setValue(cx,cy,cz);
  walk.pos = pos;

  ang = atan2f(ori.getFrontZ(), ori.getFrontX() );

  walk.ownerid = id;

  getLmapRgba(pos, rgbax);
}//init


void 
xExploBarrel::update(void)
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
 
 if (getMagx3(vx,vy,vz) < 0.25f)
 {
    reload += 1;
    if (reload >= 25) { reload = 0; asleep = true; }
 } else { reload = 0; }


 if (hp <= 1.0f)
 {
    wait += 1;

    asleep = false;

    reload = 0;
  
    pos.x += mrand.getRand2()*6;
   // pos.y += mrand.getRand2()*6;
    pos.z += mrand.getRand2()*6;

   // if (wait == 10)
  //  {   meshPtr = getMeshByName("explobarrel1");  }
    if (wait == 40)
    {   meshPtr = getMeshByName("explobarrel1");  }

    if (wait == 45)
    {
      explodeCheck(cx,cy,cz, 300, 7, 128+32, ownerid, team);
      explodeCheck(cx,cy,cz, 600, 0, 16, ownerid, team);
      rocketExploFx(gamex::xVec3f(cx,cy,cz), 0.0f);

        xActor * b; 
          b = new xLight();
              b->ownerid = id;
              b->rgba[0] = 0.9f; 
              b->rgba[1] = 0.7f;
              b->rgba[2] = 0.3f;
              b->xrad=600;
            addAct(b);

      dead = true;

      return;
    }//endif3


  }//endif



 putInGrid();
}//update



void 
xExploBarrel::handBlock(xActor * a)
{

  float d; float dot;
  gamex::xVec3f norm;

  norm  = pos - a->pos;

    d = getMag(norm.x, norm.z); 
    if (d > (crad+a->crad)) { return; }

    //on top of blocker
    if (cy-yrad+16.0f > a->cy + a->yrad)
    { if (vy<0.0f) {vy=0.0f;  } onMoverId = a->onMoverId; return; }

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
xExploBarrel::handCol(xActor * a)
{

  if (a->hasFlag(FR_BLOCK)) { handBlock(a); }

  return true;
}//handcol



void 
xExploBarrel::gotImp(float ax, float ay, float az)
{
  if (ay < 0.0f ) { ay = 0.0f; }

  float ms;
  ms = 0.200f;

  vx += ax*ms;
  vy += ay*ms;
  vz += az*ms;

}//gotimp



void 
xExploBarrel::render(void)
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

  if (asleep == false)
  {
   if ((id+gt)%15==0) { getLmapRgba(pos, rgbax); }
  }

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
