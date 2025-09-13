

#pragma once




//fireball
//enemy bullet used by roach


class xFireBull : public xBull
{
public:


public:
  xFireBull(void);
  void init(void);
  void update(void);
  void wallHitFx(void);
  void onKilled(void);
  void render(void);

  void onMaxDist(void);
};//xFireBull

REG_ACT_FOR_LOAD(xFireBull)

xFireBull::xFireBull(void)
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

  rgba[0] = 0.3f;
  rgba[1] = 0.99f;
  rgba[2] = 0.13f;
  rgbax[0] = 0.33f;
  rgbax[1] = 0.66f;
  rgbax[2] = 0.33f;

  flags |= FR_NODECAL; //couldnt find a decent decal texture for this

}//ctor

void 
xFireBull::init(void)
{
  xBull::init();

  ang = mrand.getRand()*6.28f;

}//init


//ran out of hp
void
xFireBull::onMaxDist(void)
{ kill(); return; }


void 
xFireBull::onKilled(void)
{

  //play small explode sound
  playSound3Name("fireball_wallhit",cx,cy,cz, 1.0f);

  int i;  
   
  xChunk * xc;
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

  for (i=0;i<16;i+=1)
  {
    xc = addGlobChunkSpark(cx,cy,cz);
    xc->vel.x = fxrand.getRand2()*6;
    xc->vel.y = fxrand.getRand()*3+1.0f;
    xc->vel.z = fxrand.getRand2()*6;
    xc->spec = 0;
    xc->size = 16.0f+fxrand.getRand()*16.0f;
    xc->gy = -0.1f;
    xc->rgba[0] = 0.5f + rgba[0]*0.5f;
    xc->rgba[1] = 0.5f + rgba[1]*0.5f;
    xc->rgba[2] = 0.5f + rgba[2]*0.5f;
    xc->grow = -0.5f + fxrand.getRand()*-0.5f;
  }//nexti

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



}//onkilled



void 
xFireBull::update(void)
{
  nx *= 0.8f;  ny *= 0.8f;  nz *= 0.8f;

  ang += 0.013f;

  xBull::update();

  putInGrid();


}//update


void
xFireBull::wallHitFx(void)
{ onKilled(); }

void 
xFireBull::render(void)
{
  if (isVisible(cx,cy,cz, yrad)==false) { return; }


float ta;

ta = float(gt+id)*0.045f;
  
  xSprite * spr;
  xSprBatch * xp;


  spr = getSpr(wstr);
  xp = addSprBatch(spr, cx+nx,cy+ny,cz+nz);
  xp->ang = ta;
  xp->cw = crad*2.0f*scale*1.25f;
  xp->ch = crad*2.0f*scale*1.25f;
  xp->rgba[0] = rgba[0];
  xp->rgba[1] = rgba[1];
  xp->rgba[2] = rgba[2];

ta = float(gt+id)*0.04f;

   xp = addSprBatch(spr, cx+nx,cy+ny,cz+nz);
   xp->ang = -ta;
   xp->cw = crad*scale*1.25f;
   xp->ch = crad*scale*1.25f;
   xp->rgba[3] = nz > 1.0f ? 0.5f : 1.0f;


}//render

