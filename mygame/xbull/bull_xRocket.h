

#pragma once







class xRocket : public xBull
{
public:
//already part of xbull
 // xMdx4 * mesh;
  float alpha;
  bool result; //temp -- no need to save
public:
  void setExtra(xSaveInfo * xs);
public:
  xRocket(void);
  void init(void);
  void update(void);
  void render(void);
  void onKilled(void);
  void onWallHit(void);
  void wallHitFx(void);
  void advHit(float d, int aid, int mid);
  void setDecalVal(xActor * a);
};//xRocket

REG_ACT_FOR_LOAD(xRocket)


void 
xRocket::setExtra(xSaveInfo * xs)
{
  xBull::setExtra(xs);
  xs->setFloat("alpha", alpha);
}//setextra

xRocket::xRocket(void)
{

  rgba[3] = 2.0f;

  alpha = 0.0f;

   crad = 16.0f;
   yrad=zrad= xrad = 32.0f;

   hp = 1500.0f;

   dmg = 0.0f;

   dmg = 80.0f;

   skin = 21;
   decSkin = 21;
   na = 64.0f;

   drawPass = 0;

   flags = FR_SHOOTABLE;

   rgba[3] = 0.85f; //trail alpha

}//ctor
    
void 
xRocket::advHit(float d, int aid, int mid)
{ kill(); }

void
xRocket::init(void)
 {
   mesh = requestMesh("rocket");
   skin = mesh->skin;
/*
   xActor * a;
   a = new xFlareTest();
    a->ownerid = id;
   addAct(a);
   */
 }//init

 
 /*
void 
xRocket::setExtra(xSaveInfo * xs)
{
  xs->setMdxPtr("mesh", &mesh);
}//setextra
*/
   
void
xRocket::setDecalVal(xActor * a)
{
  if (matter == MATTER_FLESH) { return; }

      a->skin = decSkin;
      a->xrad = 128.0f+mrand.getRand()*32.0f;;
      a->rgba[3] = 0.5f+mrand.getRand()*0.1f;
      a->ang = mrand.getRand()*6.28f;
}//setdecalval

void
xRocket::onWallHit(void)
{
  xBull::onWallHit();

  /*
  wallHitFx(); sndHit(0);
 
// return; 
 
  if (this->hasFlag(FR_NODECAL)){ return; }
  
  if (decSkin >= 0)
  {
    xActor * a;
    a = new xDecal();
      a->cx = cx; a->cy = cy; a->cz = cz;
    //  a->vx = -vx; a->vy = -vy; a->vz = -vz; // i prefer this one actually
      a->vx = mx; a->vy = my; a->vz= mz;
      a->skin = decSkin;
      a->xrad = 128.0f+mrand.getRand()*32.0f;;
      a->rgba[3] = 0.5f+mrand.getRand()*0.1f;
      a->ang = mrand.getRand()*6.28f;
    addAct(a);
    decalList.addId(a->id);
  }//endif


  //if (cmd == 1) { kill(); return; } //rocket -- explode
 */

}//onwallhit

void 
xRocket::wallHitFx(void)
{ onKilled(); }//walhitfx


void xRocket::update(void)
{
  xBull::update();

  //inWater = isWaterAt(cx+vx,cy+vy+32,cz+vz);
   //mx my mz is used for virtual offset for drawing
    nx *= 0.9f;  ny *= 0.9f;  nz *= 0.9f;

    putInGrid();


  rocketTrailFx(gamex::xVec3f(cx+nx,cy+ny,cz+nz));


 
}//update
  
void 
xRocket::onKilled(void)
{


    playSound3Name("explo",cx,cy,cz, 0.95f);
   explodeCheck(cx-vx*3,cy-vy*3,cz-vz*3, 256, 5, 128+64, ownerid, team);

   rocketExploFx(gamex::xVec3f(cx,cy,cz), gamex::xVec3f(nx,ny,nz) );

}//onkilled


  

extern unsigned int lineTestLmapRgb(float ax, float ay, float az,  float bx, float by, float bz,  float * rgba);
/*
 void 
 xRocket::render(void)
 { 
  if (isVisible(cx,cy,cz, yrad)==false) { return; }

//  addShadow(id, cx,cy,cz, 8.0f, 32.0f, 0, 1.0f); 

  lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-2048, pos.z, this->rgbax);
  glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f);
  xSprite * xs; 
  xs = getSpr(wstr);  if (xs==0){return;}
  drawCamSprRect(sprMat,  xs, cx,cy,cz,64,64, 0.0f);

 }//render
*/

void 
 xRocket::render(void)
 { 
  if (isVisible(cx,cy,cz, yrad)==false) { return; }

 // addShadow(id, cx,cy,cz, 8.0f, 32.0f, 0, rgba[3]); 



  float ax,ay,az;
  ax = ori.getFrontX()*-32;
  ay = ori.getFrontY()*-32;
  az = ori.getFrontZ()*-32;

  setSkin(skin);
  glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
  drawMesh(mesh, cx+nx,cy+ny,cz+nz, &ori, scale);


  
  //result needed to not draw behind walls
  xFlare * a; 
  //bool result; //nah the result needs to be part of the object
  //if its local it will just point to random mem
  //making things interesting i guess
    a = addFlare(cx+nx+ax,cy+ny+ay,cz+nz+az,  alpha, &result);
    a->spec = 0;
    a->rgba[0] = 0.96f;
    a->rgba[1] = 0.78f;
    a->rgba[2] = 0.38f;
    a->scaley = 0.5f * alpha;
    a->scalex = 1.0f * alpha;
    a->mindist = 1024.0f;
    //a->sprName = "mlens";
    a->sprName = "widelens";

    if (getMagx3(cx-camPos.x,cy-camPos.y, cz-camPos.z)<=1024)
    {result = false; }
  
    if (result) { alpha += 0.015f; if (alpha>0.5f){alpha=0.5f; } } 
    else { alpha -= 0.1f; if (alpha<0.0f){alpha=0.0f;} }
  

    //todo -- this thing is calculated twice..
//  xBatch * xb;

  /*
   xb = batchSprite(getSpr("lensx"),1,cx+mx+ax,cy+my+ay,cz+mz+az,32.0f, 0.0f); 
   xb->alpha = 1.0f;
   xb->rgb.setValue(0.98f, 0.87f, 0.78f);
  */

  xSprBatch * xb;
  xb = addSprBatch(getSpr("lensx"),cx+nx+ax,cy+ny+ay,cz+nz+az);
   xb->rgba[0] = 0.98f;
   xb->rgba[1] = 0.87f;
   xb->rgba[2] = 0.78f;
   xb->rgba[3] = 1.0f;
   xb->cw = 64.0f;
   xb->ch = 64.0f;
  


 }//render

