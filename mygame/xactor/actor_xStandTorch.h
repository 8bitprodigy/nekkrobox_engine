

#pragma once




class xStandTorch : public xActor
{
public:
  xMdx4 * meshPtr;
public:
  void setExtra(xSaveInfo * xs);
public:
  xStandTorch(void);
  void init(void);
  void render(void);
  void update(void);

  xMdx4 * getMeshPtr(std::string & meshname);

};//xStandTorch

REG_ACT_FOR_LOAD(xStandTorch)




xStandTorch::xStandTorch(void)
{

  flags = FR_SHOOTABLE;
  flags |= FR_BLOCK;

 
  crad = 96.0f;
   yrad=zrad= xrad = crad+32.0f;

   dmg = 8;

   hp = 300.0f;

    onMoverId =-999;   
  
    matter = 1; //flesh
   // matter = 3;  //3 is special for lava
    matter  = 0;
  
    meshPtr = 0;    
 
}//ctor

xMdx4 * 
xStandTorch::getMeshPtr(std::string & meshname)
{ return vecMover.getMesh(meshname); }

void
xStandTorch::init(void)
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


   /*

   float fx, ux;
   fx = 32.0f;
   ux = 24.0f;

   gx = cx + ori.getFrontX() * fx;
   gy = cy + ori.getFrontY() * fx;
   gz = cz + ori.getFrontZ() * fx;

   gx += ori.getUpX()*ux;
   gy += ori.getUpY()*ux;
   gz += ori.getUpZ()*ux;
   
 // 
 */
   
   putInGrid();
 }//init

void 
xStandTorch::setExtra(xSaveInfo * xs)
{
 // xs->setMdxPtr("meshPtr", &meshPtr);
  
  if (xs->isLoadMode())
  { meshPtr = getMeshPtr(wname); }
}//setextra
  

void xStandTorch::update(void)
{
  //works surprisingly well
  if ((gt + id)%6 != 0){return; }
  
  if (isVisible(cx,cy,cz, yrad)==false) { return; }

  //printf("%d make fire %d \n",gt,id); //debug
  xChunk * xc;
  xc = addGlobChunkFire(cx,cy,cz);
  xc->vel.y = 1.5;
  xc->fade *= 2.0f;
  xc->grow = -0.5f;
  xc->pos += ori.getUp() * (yrad+8);

}//update

 void 
 xStandTorch::render(void)
 { 
  if (isVisible(cx,cy,cz, yrad)==false) { return; }

  if (meshPtr == 0) { return; }

  setSkin(skin);
   glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    drawMesh(meshPtr, cx,cy-yrad,cz, &ori, scale);

 }//render


