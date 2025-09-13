

#pragma once


//todo -- turn into  standard blocking actor

class xPot : public xActor
{
public:
  xMdx4 * meshPtr;
public:
  void setExtra(xSaveInfo * xs);
public:
  xPot(void);
  void init(void);
  void render(void);
  void update(void);
  void onKilled(void);

  //load mesh from mover mesh data
  xMdx4 * getMeshPtr(std::string & meshname);

  //return mesh for decals
  xMdx4 * getMesh(void);

};//xPot

REG_ACT_FOR_LOAD(xPot)




xPot::xPot(void)
{

  flags = FR_SHOOTABLE;
  flags |= FR_BLOCK;

  asleep = true;
 
  crad = 96.0f;
   yrad=zrad= xrad = crad+32.0f;

   dmg = 8;

   hp = 65.0f;

    onMoverId =-999;   
  
    matter = 1; //flesh
    matter = 3;
  
    meshPtr = 0;    
 
}//ctor

xMdx4 * 
xPot::getMeshPtr(std::string & meshname)
{ return vecMover.getMesh(meshname); }

void
xPot::init(void)
 {

   meshPtr = getMeshPtr(wname);
   skin = getSurfSkin(wname+"_skin");  
   if (meshPtr == 0) { dead = true; return; }

   crad = (meshPtr->max.x - meshPtr->min.x) * 0.5f;
   xrad = crad;
   zrad = crad;
   yrad = (meshPtr->max.y - meshPtr->min.y) * 0.5f;

   cy += yrad;
   pos.setValue(cx,cy,cz);


   
   putInGrid();
 }//init

xMdx4 * 
xPot::getMesh(void) { return meshPtr; }

void 
xPot::setExtra(xSaveInfo * xs)
{
 // xs->setMdxPtr("meshPtr", &meshPtr);
  
  if (xs->isLoadMode())
  { meshPtr = getMeshPtr(wname); }
}//setextra
  

void xPot::onKilled(void)
{
  xActor * a;

  //"scrap.mdx4" model size is is roughly 64.0f radius

  int i;
  for (i=0;i<8;i+=1)
  {
     a = new xRock();
       a->cx = cx;
       a->cy = cy;
       a->cz = cz;
       a->vx = mrand.getRand2()*8;
       a->vy = mrand.getRand()*11;
       a->vz = mrand.getRand2()*8;
       a->cx += a->vx * 5.0f;
       a->cy += a->vy * 5.0f;
       a->cz += a->vz * 5.0f;
       a->hp = 1.0f + mrand.getRand()*3.0f;

       a->scale = 0.50f;

       a->rgba[0] = rgba[0] * rgbax[0];
       a->rgba[1] = rgba[1] * rgbax[1];
       a->rgba[2] = rgba[2] * rgbax[2];
       a->hp = 1.0f + mrand.getRand()*3.0f;
        a->ori.rotYaw(mrand.getRand()*6.28f);
        a->ori.rotPitch(mrand.getRand()*6.28f);
      addAct(a);
  }//nexti

}//onkilled

void xPot::update(void)
{
 
}//update

 void 
 xPot::render(void)
 { 
  if (isVisible(cx,cy,cz, yrad)==false) { return; }

  if (meshPtr == 0) { return; }

  setSkin(skin);
   glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    drawMesh(meshPtr, cx,cy-yrad,cz, &ori, scale);

 }//render


