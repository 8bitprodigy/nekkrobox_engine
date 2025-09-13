

#pragma once

//purple ball as fireball
//for testing 

class xPurpBall : public xBull
{
public:


public:
  xPurpBall(void);
  void init(void);
  void update(void);
  void wallHitFx(void);
  void onKilled(void);
  void render(void);

  void onMaxDist(void);
};//xPurpBall

REG_ACT_FOR_LOAD(xPurpBall)

xPurpBall::xPurpBall(void)
{
  //3 - additive
  //2 - transparent
  //1 - decal
  //0 - solid

  wstr = "splatbomb";

  drawPass = 0;
 // drawPass = 3;
 // drawPass = 2;

  na = 32.0f; //decal radius
  crad = 64.0f; //hit radius //too big
  crad = 32.0f; //toosmall
  //crad = 64.0f; //toobig
  //smaller hit radius but draw in 64
  crad = 55.0f; 
  scale = 64.0f / crad;
  //xrad=yrad=zrad=crad;

  rgba[0] = 0.98f;
  rgba[1] = 0.13f;
  rgba[2] = 0.98f;


  flags |= FR_NODECAL; //couldnt find a decent decal texture for this
  flags |= FR_NOMOVE;

  requestMesh("ball");
}//ctor

void 
xPurpBall::init(void)
{
  xBull::init();

  ang = mrand.getRand()*6.28f;

}//init


//ran out of hp
void
xPurpBall::onMaxDist(void)
{ kill(); return; }


void 
xPurpBall::onKilled(void)
{

  //play small explode sound
 // playSound3Name("fireball_wallhit",cx,cy,cz, 1.0f);

  int i;  
   
  xChunk * xc;
  xc = addGlobChunkCustomSpark("splat0",cx,cy,cz);
    xc->curAnim = ANM_SPLAT;
   xc->animSpeed = 0.250f;
   xc->size = 64.0f;
   xc->rgba[0] = rgba[0];
   xc->rgba[1] = rgba[1];
   xc->rgba[2] = rgba[2];
   //xc->grow = 3.0f;
   xc->grow = 2.0f;
  // xc->pos.x -= vx * 6;
  // xc->pos.y -= vy * 6;
  // xc->pos.z -= vz * 6;



  for (i=0;i<3;i+=1)
    {
      xc  = addGlobChunkSpark(cx+nx*3,cy+ny*3,cz+nz*3);
        xc->adot = -1.7f;
        xc->gy = -0.3f; 
        xc->spec = 0;
        xc->moveSpec = 1;
        xc->dec = 0.99f;
        xc->vel.x = fxrand.getRand2()*7;
        xc->vel.z = fxrand.getRand2()*7;
        xc->vel.y = fxrand.getRand()*8+1;
        xc->vel *= 3.0f;
        xc->rgba[0] = 0.5f + rgba[0]*0.5f;
        xc->rgba[1] = 0.5f + rgba[1]*0.5f;
        xc->rgba[2] = 0.5f + rgba[2]*0.5f;
        xc->boxId = partId;
        xc->hp = 500;
         xc->fade = 0.003f + fxrand.getRand()*0.009f; 
         //xc->fade = 0.01f;
     }//nexti
    

  for (i=0;i<16;i+=1)
  {
    xc = addGlobChunkSpark(cx,cy,cz);
    xc->vel.x = fxrand.getRand2()*7;
    xc->vel.y = fxrand.getRand2()* 7;// 3+1.0f;
    xc->vel.z = fxrand.getRand2()*7;
    xc->vel *= 3.0f;
    xc->spec = 0;
    xc->size = 16.0f+fxrand.getRand()*16.0f;
    //xc->gy = -0.1f;
    xc->rgba[0] = 0.5f + rgba[0]*0.5f;
    xc->rgba[1] = 0.5f + rgba[1]*0.5f;
    xc->rgba[2] = 0.5f + rgba[2]*0.5f;
    xc->grow = -0.5f + fxrand.getRand()*-0.5f;
  }//nexti

/*
  for (i=0;i<13;i+=1)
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

    xc->vel *= 3.5f;
    xc->grow = 3.0f;

  }//nexti
*/


}//onkilled



void 
xPurpBall::update(void)
{
  nx *= 0.8f;  ny *= 0.8f;  nz *= 0.8f;

  ang += 0.013f;

  xBull::update();

  //why was it put in the grid ?
//  putInGrid();


}//update


void
xPurpBall::wallHitFx(void)
{ onKilled(); }

void 
xPurpBall::render(void)
{
  if (isVisible(cx,cy,cz, yrad)==false) { return; }


  gamex::xVec3f scale(1,1,1);
  float ta;
  ta = float(gt+id)*0.3f;
  float t;
  scale.x = sinf(ta) * 0.25f + 0.85f;
  scale.z = scale.x;
  scale.y = sinf(ta+3.1415f) * 0.25f + 0.85f;


  xMdx4 * mesh;
  mesh = getMeshByName("ball");

  enableLight();
  setSkin(0);
  glColor4f(rgba[0], rgba[1], rgba[2], 1.0f);
  drawMesh(mesh, cx,cy,cz, 0, scale);

  disableLight();
  
  /*

float ta;

ta = float(gt+id)*0.045f;
  
  xSprite * spr;
  xSprBatch * xp;


  spr = getSpr(wstr);
  xp = addSprBatch(spr, cx+mx,cy+my,cz+mz);
  xp->ang = ta;
  xp->cw = crad*2.0f*scale*1.25f;
  xp->ch = crad*2.0f*scale*1.25f;
  xp->rgba[0] = rgba[0];
  xp->rgba[1] = rgba[1];
  xp->rgba[2] = rgba[2];

ta = float(gt+id)*0.04f;

   xp = addSprBatch(spr, cx+mx,cy+my,cz+mz);
   xp->ang = -ta;
   xp->cw = crad*scale*1.25f;
   xp->ch = crad*scale*1.25f;
   xp->rgba[3] = mz > 1.0f ? 0.5f : 1.0f;
   */


}//render

