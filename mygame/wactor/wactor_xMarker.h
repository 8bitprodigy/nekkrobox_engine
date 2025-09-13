

#pragma once



class xMarker : public xActor
{
public:

public:
  xMarker(void);
  void init(void);
  void render(void);

};//xMarker

REG_ACT_FOR_LOAD(xMarker)

xMarker::xMarker(void)
{
  skin = 0;
  asleep = true;
}//ctor

void 
xMarker::init(void)
{
  

  if (bDebug == false) { visible = false; }

 // putInGrid();
    
}//init


void xMarker::render(void)
{
  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }
   
  setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
  glColor4f(1,1, 0, 1);
  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);

}//render
  

