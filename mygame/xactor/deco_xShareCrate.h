

#pragma once



class xShareCrate : public xShareDeco
{
public:
  xShareCrate(void);

  void onKilled(void);


};//xShareCrate

REG_ACT_FOR_LOAD(xShareCrate)

xShareCrate::xShareCrate(void)
{
  hp = 50.0f;

}//ctor



void 
xShareCrate::onKilled(void)
{

  meshShatter(meshPtr, colob.transMat.m, skin, 
    rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2]); 

}//onkilled






