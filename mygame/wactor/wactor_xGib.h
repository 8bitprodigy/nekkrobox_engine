

#pragma once


//todo -- remove 

class xOldGib : public xCan
{
public:
  xOldGib(void);

  void update(void);
  void onKilled(void);

  void onDecal(void);

};//xOldGib  

REG_ACT_FOR_LOAD(xOldGib)


xOldGib::xOldGib(void)
{
  wstr = "gib";
  rgba[0] = 0.3f;
  rgba[1] = 1.0f;
  rgba[2] = 0.3f;
  
  matter = 1;

  flags = FR_MINIBLOCK;
  flags |= FR_SHOOTABLE;


  cmd = 0;
}//xOldGib

void 
xOldGib::onDecal(void)
{
  xActor * dc;
  dc = addDecal(cx,cy,cz, cx+vx,cy+vy, cz+vz, 32.0f, true);
  if (dc != 0) 
  { dc->skin = 20; 
    dc->rgba[0] = rgba[0]*0.5; 
    dc->rgba[1] = rgba[1]*0.5; 
    dc->rgba[2] = rgba[2]*0.5;
    playSound3Name("splat1",cx,cy,cz, 0.3f);
     //also spawn some particle drops
  }//endif 
}//ondecal

void
xOldGib::update(void)
{
  xCan::update();

  float d; 
  d = getMagx3(vx,vy,vz);


}//update

void 
xOldGib::onKilled(void)
{

   playSound3Name("splat2",cx,cy,cz, 0.6f);

}//onkilled
