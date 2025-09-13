

#pragma once



class xDebris : public xCan
{
public:
  xDebris(void);

  void init(void);

  void onKilled(void);

  void onDecal(void);

  void update(void);

};//xDebris  

REG_ACT_FOR_LOAD(xDebris)

xDebris::xDebris(void)
{
  wstr = "gib";
  rgba[0] = 0.5f;
  rgba[1] = 0.5f;
  rgba[2] = 0.5f;
  
  matter = 0;
  
  flags = 0;
  //flags = FR_MINIBLOCK;
  //flags |= FR_SHOOTABLE;

  cmd = 0;
}//xDebris

  
void 
xDebris::init(void)
{
  xCan::init();
  rgba[3] = mrand.getRand() + 1.0f;
}//init



void 
xDebris::onDecal(void)
{

  if (matter == MATTER_WOOD)
  if (vy>1.0f || vy < -1.0f)
  {
   playSound3Name("plank",cx,cy,cz, 0.3f);
  }

  /*
  xActor * dc;
  dc = addDecal(cx,cy,cz, cx+vx,cy+vy, cz+vz, 32.0f, true);
  if (dc != 0) 
  { dc->skin = 20; 
    dc->rgba[0] = rgba[0]*0.5; 
    dc->rgba[1] = rgba[1]*0.5; 
    dc->rgba[2] = rgba[2]*0.5;
  } 
  */
}//ondecal


void 
xDebris::update(void)
{
  xCan::update();

  asleep = false;

  rgba[3] -= 0.01f;
  if (rgba[3] < 1.0f) { drawPass = 3; }
  if (rgba[3] <= 0.0f) { dead = true; }
}//update



void 
xDebris::onKilled(void)
{

}//onkilled
