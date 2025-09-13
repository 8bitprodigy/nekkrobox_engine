

#pragma once

//large monster 

class xHugeMonst : public xMonster 
{
public:
public:
  void setExtra(xSaveInfo * xs);
public:
  xHugeMonst(void);

public:
  void gotImp(float ax, float ay, float az);

};//xHugeMonst

REG_ACT_FOR_LOAD(xHugeMonst)



void 
xHugeMonst::gotImp(float ax, float ay, float az)
{
 
}//gotimp


void 
xHugeMonst::setExtra(xSaveInfo * xs)
{
  xMonster::setExtra(xs);

}//setextra

xHugeMonst::xHugeMonst(void)
{

  matter = MATTER_FLESH;

  group = 3;

  hp = 100.0f;
  hp = 3000.0f;

  state = STATE_DORMANT;
  
  
  
  float ws;
  ws = 2.0f;
  
  walk.feetRad = 24.0f * ws; 
  walk.standHeight = 96.0f * ws; 
  walk.clampExtra = 128.0f - walk.standHeight;
  walk.ceilmode = 1; 
  walk.rad = 32.0f * ws; 
  walk.crouchHeight = 43.0f * ws; 
  walk.clampGround = true;
  walk.autoCrouch = false;
  walk.useVator = false;
  walk.useDoor = true;

  crad = walk.rad;

  xrad=yrad=zrad=crad;
  yrad = walk.standHeight; 
  drawOffy = -yrad;

  walk.rad = 128.0f;


  requestMesh("hugemonster");
  meshPtr = getMeshByName("hugemonster");

}//ctor




