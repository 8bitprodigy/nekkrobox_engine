

#pragma once


//actually a trigable
//removes a surface when triggered

class xTrigSurf : public xActor
{
public:
  void setExtra(xSaveInfo * xs);
public:
  xTrigSurf(void);

  void render(void);

  void update(void);

  void gotUsed(int uid);

  void gotCmd(std::string str);

  void removeSurf(void);

};//xTrigSurf

REG_ACT_FOR_LOAD(xTrigSurf)

xTrigSurf::xTrigSurf(void)
{
  skin = 0;
  flags = FR_NOMOVE;
  flags |= FR_TRIGABLE;


  asleep = true;
}//ctor


void xTrigSurf::render(void)
{
  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }
   
  setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
  glColor4f(1,1, 0, 1);
  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  xDraw::drawCube3(cx+1,cy,cz+1, xrad,yrad,zrad);
  xDraw::drawCube3(cx-1,cy-1,cz, xrad,yrad,zrad);

}//render
  

void 
xTrigSurf::setExtra(xSaveInfo * xs)
{
  if (xs->isLoadMode())
  {
    if (reload > 0) { removeSurf(); }
  }
}//setextra

  
void 
xTrigSurf::update(void)
{
  //printf("xTrigSurf update %d %d \n", gt,id);
  if (isKeyDown(KEY_B))
  {
    gotUsed(0);
  }
}//update


void xTrigSurf::gotUsed(int uid)
{
  //printf("xTrigSurf gotused %d %d \n", gt,id);
  if (reload > 0){ return; }
  reload = 1;

  removeSurf();
}//gotused   
  
void 
xTrigSurf::gotCmd(std::string str)
{
  if (str == "open") { gotUsed(0); }
}//gotcmd


void 
xTrigSurf::removeSurf(void)
{
 // printf("%d xtrigsurf removesurf call  ", gt);

  //i missed an opportunity
  //calling these smurfs instead.. hmm
  xSurf * xs;
  int i;

  for (i=0;i<numSurf;i+=1)
  {
     xs = &vecSurf[i];

     if( xs->surfSpec.find(wstr)!=-1)
     {
       xs->visible = false;

       float ax,ay,aw,ah;
       ax = xs->min.x-32;
       ay = xs->min.z-32;
       aw = (xs->max.x-xs->min.x) + 64;
       ah = (xs->max.z-xs->min.z) + 64;
       wob.colMesh->rect.setSpec(ax,ay, aw,ah, i, -1);
     }//endif

  }//nexti

}//removesurf

  



