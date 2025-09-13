

#pragma once



class xThing : public xActor
{
public:

public:
  xThing(void);
  void update(void);
  void render(void);
};//xthing

xThing::xThing(void)
{
  skin = 0;
}//ctor

void 
xThing::update(void)
{

  putInGrid();
}//update

void 
xThing::render(void)
{
  glColor3f(rgba[0],rgba[1],rgba[2]);
  setSkin(skin);
  xDraw::fillCube3(cx,cy,cz, xrad,yrad,zrad);
}//render

