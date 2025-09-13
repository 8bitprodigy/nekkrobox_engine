

#pragma once


//pickup that normally stays in air 
//shoot it to make it fall down 



class xFruit : public xTrash
{
public:
  xFruit(void);
  void init(void);
  void update(void);
  void render(void);

  void advHit(float d, int aid, int mid);
  void gotImp(float ax, float ay, float az);
  void updateLmapColor(void);

};//xFruit

REG_ACT_FOR_LOAD(xFruit)

xFruit::xFruit(void)
{
  flags |= FR_PICKUP;
  specType = ST_ITEM;

  flags |= FR_SHOOTABLE;
  flags |= FR_NODECAL;
  flags |= FR_USEABLE;

  xrad=yrad=zrad=64.0f;
  walk.standHeight = 64.0f;
  walk.clampGround = false;
  walk.adot = 2.0f;
  rgba[3] = 0.5f; //for shadow
  drawOffy = -20.0f;

}//ctor
  
void
xFruit::advHit(float d, int aid, int mid) { if(reload==0){reload = 1; vy = 5;} asleep = false; }

void 
xFruit::gotImp(float ax, float ay, float az)
{
  asleep = false;
 vx+=ax;vy+=ay; vz+=az;
  
}//gotimp


void
xFruit::updateLmapColor(void)
{
  return; 
  
  if (walk.onMoverId > 0)
  {
    xActor * a;
    a = getAct(walk.onMoverId);
    if (a!=0)
    {
        rgbax[0] = a->rgba[0];
        rgbax[1] = a->rgba[1];
        rgbax[2] = a->rgba[2];
        rgbax[3] = a->rgba[3];  
      return;
    }//endif3
  }//endif

  lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-256, pos.z, this->rgbax);
  
}//updatelmapcolor

void 
xFruit::init(void)
{
  cy+=20.0f;
  xTrash::init();
  update();
  if (walk.onGround==false){ asleep=false;}


  pos = walk.pos;

  updateLmapColor();
  rgba[0] *= rgbax[0];
  rgba[1] *= rgbax[1];
  rgba[2] *= rgbax[2];

}//init


void 
xFruit::update(void)
{
 
 
 //todo -- only if in frustum
  if (walk.onGround==false) //reload == 0)
 { 
    ori.rotYaw(0.1f);
    ori.normalise();
 }//endif

  if (reload == 0) { return; }

  vx *= 0.999f;  vy *= 0.999f;  vz *= 0.999f;

  if (walk.onGround){ vx*=0.9f; vz*=0.9f; if (reload<2&&vy<=0.0f){vy=5.0f;reload+=1;} }


  walk.vx= vx; walk.vy= vy; walk.vz=vz;
    walk.fall(0.25f);
     walk.limitSpeed();
     walk.update();
   onMoverId = walk.onMoverId;
 
  vx=walk.vx; vy=walk.vy; vz=walk.vz;

  pos = walk.pos;
  pos.y += drawOffy;

  cx = pos.x;  cy = pos.y;  cz = pos.z;

  putInGrid();

  if (cy < wmap.min.y - 128.0f) { dead = true; return; } //fallen off map 

 float d;
  d = getMagx3(vx,vy,vz);
  if (walk.onGround && d <0.36f)  
  { wait += 1; if (wait > 30){wait=0;asleep=true; }  }

}//update


void 
xFruit::render(void)
{
if (isVisible(cx,cy,cz, yrad)==false) { return; }

  if (bDebug && isKeyDown(KEY_G))
  {
    setSkin(0); glColor4f(1,0,0,1);
      xDraw::drawCube3(walk.pos.x,walk.pos.y,walk.pos.z, walk.rad,walk.rad,walk.rad);
      xDraw::drawCube(walk.pos.x-4,walk.pos.y,walk.pos.z-4,8,-walk.standHeight,8);
  }//endif


    setSkin(skin);
    glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    enableLight();
     drawMesh(mesh, cx,cy,cz, &ori, scale);
    disableLight();



}//render


