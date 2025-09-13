

#pragma once



//bounce back from walls?

class xBlaster : public xBull
{
public:
  float speed;
public:
  void setExtra(xSaveInfo * xs);
public:
 xBlaster(void);
 void init(void);
 void update(void);
 void move(void);
 void render(void);
 void onKilled(void);
 void wallHitFx(void);
};//xplasma

REG_ACT_FOR_LOAD(xBlaster)

void 
xBlaster::setExtra(xSaveInfo * xs)
{
  xBull::setExtra(xs);
  xs->setFloat("speed", speed);
}//setextra

xBlaster::xBlaster(void)
{
  rgba[1] = 0;

  flags |= FR_NODECAL;

  skin = 21;
  cmd = 2;
  na = 8.0f;
  na = 16.0f; //what is this used for .. ?
  

  //todo -- wrong order with water draw
  drawPass = 0;
 // drawPass = DP_ADD;

  wstr = "splatbomb";


  crad = 3.0f; 

  rgba[0] = 0.31f;
  rgba[1] = 0.5f;
  rgba[2] = 1.0f;

  rgba[3] = 1.0f;

  visible = true;


  crad = 16.0f;
   
  //drawPass = 3;
//  drawPass = 2;

  //scale = 1.0f;
 // ma *= scale;
}//xplasma

void
xBlaster::init(void)
{
  xBull::init();

  speed = getMag3(vx,vy,vz);

  //mori.reset();
  //mori.rotPitch(-1.57f);

}//init


void 
xBlaster::update(void)
{
  int i;
  //for (i=0;i<3;i+=1)
  {move();}

}//update

void 
xBlaster::move(void)
{

  nx *= 0.9f;
  ny *= 0.9f;
  nz *= 0.9f;

  //ori.rotYaw(mrand.getRand2() *0.03f );
  //ori.rotPitch(mrand.getRand2() *0.03f );

  //ori.nlerp(ori, mori, 0.05f);
  //ori.normalise();
  
/*
  float ms; float d;
  ms = speed;
  ms = 0.05f;
  vx += ori.getFrontX() * ms;
  vy += ori.getFrontY() * ms;
  vz += ori.getFrontZ() * ms;
  */

  //vy -= 0.15f;

 gamex::xVec3f pn;  gamex::xVec3f p0, p1; float dot;
  xColOb * worldOb; worldOb = &wob;
  xActor * b;  float r; float rt;

  float ms;
  ms = speed;
//  ms = getMag3(vx,vy,vz);

  r = 1.0f;
  //r = 16.0f;
  p0.setValue(cx,cy,cz);
  p1 = p0;
//  p1 += ori.getFront() * ms;

  ms = 2.0f;
  p1.x += vx * ms;
  p1.y += vy * ms;
  p1.z += vz * ms;

  wob.lineTest(&p0, &p1, r, true, -1, false);
  b = getActLineExt(&p0, &p1, r, -1, -1, FR_MOVER, -1,  &rt);
  if (b != 0) { if (b->hasFlag(FR_MOVER) && b->hasFlag(FR_SHOOTABLE)==false) { b = 0; } }
  if (b != 0) { worldOb = b->getColob();   if (worldOb == 0) { worldOb = &wob;  } }
  if (b != 0 && wob.t < rt) { if (wob.bHit) { worldOb = &wob; } }
    
  //sky hack
    if ( worldOb->bHit && (worldOb->lastSpec & SF_SKYBULL) > 0)
    { hp = 30; worldOb->bHit = false; }

  if (worldOb->bHit)
  {


    float dot; gamex::xVec3f nm;
    nm = worldOb->lastNorm;
    dot = vx * nm.x + vy*nm.y + vz*nm.z; 
    if (dot <= 0.0f)
    {
     dot *= 2.0f;
     vx -= nm.x * dot;
     vy -= nm.y * dot;
     vz -= nm.z * dot;
     ori.reset();
     ori.lookAtXYZ(0,0,0, vx,vy,vz);
     ori.normalise();
     nm *= 16.0f;
     cx += nm.x;
     cy += nm.y;
     cz += nm.z;


    }
    reload -=1;
    if (reload<=0){kill();return;}
    return;
  }//endif

  /*
  cx += vx;
  cy += vy;
  cz += vz;
*/

  //if (hp<1.0f) { kill(); return; }
  
  xBull::update();
  if(dead){return;}

 //moved by boxmover
  putInGrid();
}//update


void 
xBlaster::wallHitFx(void)
{ onKilled(); }

extern void basicExplo(float ax, float ay, float az);
extern void smallExplo(float ax, float ay, float az);

void 
xBlaster::onKilled(void)
{

 int i;  
   
  xChunk * xc;

  /*
  for (i=0;i<16;i+=1)
  {
    xc = addGlobChunkSpark(cx,cy,cz);
    xc->vel.x = fxrand.getRand2()*13;
    xc->vel.y = fxrand.getRand2()*13;
    xc->vel.z = fxrand.getRand2()*13;
    xc->rgba[0] = rgba[0];
    xc->rgba[1] = rgba[1];
    xc->rgba[2] = rgba[2];
    xc->fade = 0.05f;
  }//nexti
  */

  for (i=0;i<7;i+=1)
  {
    xc = addGlobChunkSpark(cx,cy,cz);
    xc->vel.x = fxrand.getRand2();
    xc->vel.y = fxrand.getRand2();
    xc->vel.z = fxrand.getRand2();
    xc->vel *= 5.0f;
    xc->spec = 0;

    xc->alpha = 0.5f;
    xc->size = 16.0f+fxrand.getRand()*16.0f;
    //xc->gy = -0.1f;
    xc->rgba[0] = 0.5f + rgba[0]*0.5f;
    xc->rgba[1] = 0.5f + rgba[1]*0.5f;
    xc->rgba[2] = 0.5f + rgba[2]*0.5f;
    xc->grow = -0.5f + fxrand.getRand()*-0.5f;
  }//nexti

  /*
  for (i=0;i<8;i+=1)
  {
    xc = addGlobChunkCustomSpark("flame11",cx,cy,cz);
    xc->vel.x = fxrand.getRand2()*1;
    xc->vel.y = fxrand.getRand2()*1;
    xc->vel.z = fxrand.getRand2()*1;
    xc->pos += xc->vel * 32.0f;
    xc->gy = 0.001f;
    xc->size = 32.0f + fxrand.getRand()*16.0f;
    xc->ang = fxrand.getRand()*6.28f;
    xc->spin = fxrand.getRand2()*0.13f;
    xc->rgba[0] = rgba[0];
    xc->rgba[1] = rgba[1];
    xc->rgba[2] = rgba[2];
    xc->fade = 0.03f;
    xc->grow = 0.3f;
  }//nexti
  */
}//onkilled


void 
xBlaster::render(void)
{

  if (isVisible(cx,cy,cz, yrad)==false) { return; }


  float ta;

  ta = float(gt+id)*0.045f;
    

    xSprite * spr;
    xSprBatch * xp;
    float r;
    r = 32.0f;

  spr = getSpr("nuspark");
    xp = addSprBatch(spr, cx+nx,cy+ny,cz+nz);
    xp->ang = ta;
    xp->cw = r*2.0f*scale;
    xp->ch = r*2.0f*scale;
    xp->rgba[0] = rgba[0];
    xp->rgba[1] = rgba[1];
    xp->rgba[2] = rgba[2];

  ta = float(gt+id)*0.04f;


   spr = getSpr("plasmball");  
     xp = addSprBatch(spr, cx+nx,cy+ny,cz+nz);
     xp->ang = -ta;
     xp->cw = r*scale;
     xp->ch = r*scale;
     xp->rgba[3] = nz > 1.0f ? 0.5f : 1.0f;



}//render
