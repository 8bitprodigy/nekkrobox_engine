

#pragma once


//call it pyramid instead?

class xSpikeBull : public xBull
{
public:
  xSpikeBull(void);
  void init(void);
  void update(void);
  void render(void);
  void onKilled(void);
  void wallHitFx(void);

};//xSpikeBull

REG_ACT_FOR_LOAD(xSpikeBull)



xSpikeBull::xSpikeBull(void)
{

  rgba[0] = 0.0f;
  rgba[1] = 1.0f;
  rgba[2] = 0.0f;


   crad = 16.0f;
   yrad=zrad= xrad = 16.0f;

   hp = 1500.0f;

   dmg = 30.0f;

 //  skin = 21;
 //  decSkin = 21;
   na = 64.0f;
   drawPass = 0;

   crad = 32;
   crad = 64;
    yrad=zrad= xrad = crad;

}//ctor
  
void
xSpikeBull::init(void)
 {
   mesh = requestMesh("spikebull");
   skin = mesh->skin;

 }//init

void 
xSpikeBull::wallHitFx(void)
{ onKilled(); }//walhitfx


void xSpikeBull::update(void)
{
  xBull::update();


}//update
  
void 
xSpikeBull::onKilled(void)
{


 xPart * p; int i;


  float ms; 

  ms =8;
/*
  xActor * a;
   a = new xBlastChunk();
     a->cmd = 8; //number of sparks
     a->cx = cx;   a->cy = cy;   a->cz = cz;
     a->mx = ms;   a->my = ms;   a->mz = ms;
     a->gz = 0.03f; //extra fade
   addAct(a);
*/
/*
   for (i=0;i<7;i+=1)
  {
    p = wpart.addPartSpr(getSpr("exspark"),cx,cy,cz,0,1,0);
    p->vx = fxrand.getRand2()*ms;
    p->vy = fxrand.getRand2()*ms;
    p->vz = fxrand.getRand2()*ms;
    p->scale=0.85f+fxrand.getRand2()*0.2f;
    p->grow = -0.02f + fxrand.getRand2()*0.01f;
    p->rgba[3]=0.85f;
    p->fade=0.01f+ fxrand.getRand2()*0.0035f;
    p->blend = 1;

    p->hp = 300;//+fxrand.getRand()*150;
  }//nexti
*/



}//onkilled


  

extern unsigned int lineTestLmapRgb(float ax, float ay, float az,  float bx, float by, float bz,  float * rgba);


void 
 xSpikeBull::render(void)
 { 
  if (isVisible(cx,cy,cz, yrad)==false) { return; }

  addShadow(id, cx,cy,cz, 8.0f, 32.0f, 0, rgba[3]); 

  setSkin(skin);
   glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    drawMesh(mesh, cx+nx,cy+ny,cz+nz, &ori, scale);

 }//render

