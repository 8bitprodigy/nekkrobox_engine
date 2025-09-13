

#pragma once




class xActDeco : public xActor
{
public:
  xMdx4 * meshPtr;
public:
  void setExtra(xSaveInfo * xs);
public:
  xActDeco(void);
  void init(void);
  void render(void);
  void update(void);

  xMdx4 * getMeshPtr(std::string & meshname);

};//xActDeco

REG_ACT_FOR_LOAD(xActDeco)




xActDeco::xActDeco(void)
{

  flags = FR_SHOOTABLE;

  matter = MATTER_NONE;
 
  crad = 16.0f;
  yrad=zrad= xrad = crad;

  hp = 50.0f;

  onMoverId =-999;   
  meshPtr = 0;    
 
}//ctor

xMdx4 * 
xActDeco::getMeshPtr(std::string & meshname)
{ return vecMover.getMesh(meshname); }


void 
xActDeco::setExtra(xSaveInfo * xs)
{
 // xs->setMdxPtr("meshPtr", &meshPtr);
  
  if (xs->isLoadMode())
  { meshPtr = getMeshPtr(wname); }
}//setextra
  

void
xActDeco::init(void)
 {

   meshPtr = getMeshPtr(wname);
   skin = getSurfSkin(wname+"_skin");  
   if (meshPtr == 0) { dead = true; return; }

   crad = (meshPtr->max.x - meshPtr->min.x) * 0.5f;
   xrad = crad;
   zrad = crad;
   yrad = (meshPtr->max.y - meshPtr->min.y) * 0.5f;

   pos.setValue(cx,cy,cz);

  
   putInGrid();
 }//init
 
 
void xActDeco::update(void)
{

}//update




 void 
 xActDeco::render(void)
 { 
  if (isVisible(cx,cy,cz, yrad)==false) { return; }

  if (meshPtr == 0) { return; }

  setSkin(skin);
   glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    drawMesh(meshPtr, cx,cy,cz, &ori, scale);

 }//render


