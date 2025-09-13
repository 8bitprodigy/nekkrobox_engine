

#pragma once



class xAmbient : public xActor
{
public:

public:
  xAmbient(void);
  void update(void);
  void render(void);
};//xAmbient

REG_ACT_FOR_LOAD(xAmbient)

xAmbient::xAmbient(void)
{
  rgba[0] = 0.0f;
  rgba[1] = 1.0f;
  rgba[2] = 0.0f;
  
}//ctor

void 
xAmbient::update(void)
{

  if (getMag3(cx-camPos.x, cy-camPos.y, cz-camPos.z)< crad )
  { feedAmbName(wstr, id, cx,cy,cz, armor, crad, 3);  }

}//update

void 
xAmbient::render(void)
{
  glColor4f(rgba[0],rgba[1],rgba[2], 1.0f);
  setSkin(skin);
  xDraw::fillCube3(cx,cy,cz, crad,crad,crad);
  xDraw::fillCube3(cx,cy,cz, 16,16,16);

}//render

