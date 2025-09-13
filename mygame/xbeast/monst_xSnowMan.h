

#pragma once


//stationary monster
//used to test damage

class xSnowMan : public xMonster 
{
public:
public:
  void setExtra(xSaveInfo * xs);
public:
  xSnowMan(void);

public:
  virtual void updateState(void);


};//xSnowMan

REG_ACT_FOR_LOAD(xSnowMan)





void 
xSnowMan::setExtra(xSaveInfo * xs)
{
  xMonster::setExtra(xs);

}//setextra

xSnowMan::xSnowMan(void)
{

  matter = MATTER_FLESH;

  group = 3;

  hp = 100.0f;
  hp = 50.0f;

  state = STATE_DORMANT;


  requestMesh("snowman");
  meshPtr = getMeshByName("snowman");

}//ctor




void 
xSnowMan::updateState(void)
{
 float ms;

  ms = 0.99f;
  vx*=ms; vz*=ms; vy-=0.3f;

  if (state == STATE_DEFEAT)
  { kill(); }

}//updatestate



