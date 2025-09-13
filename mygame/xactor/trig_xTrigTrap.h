

#pragma once


//walk in a zone 
//and  it teleports a random enemy 
//somewhere around you 


class xTrigTrap : public xActor
{

public:
  xTrigTrap(void);
  void init(void);
  void update(void);
  void render(void);
  void gotUsed(int uid);
  
  bool makeRandEnc(void);
  
};//xTrigTrap

REG_ACT_FOR_LOAD(xTrigTrap)

xTrigTrap::xTrigTrap(void)
{
  skin = 0;
  flags = FR_NOMOVE;
  flags |= FR_TRIGABLE;

  specType = ST_TRIGOVER;

  asleep = true;
  
  hp = 3.0f;
  wstr = "chair";
}//ctor


void 
xTrigTrap::init(void)
{
  //printf("trigenc init %d \n", gt);
  putInGrid();
}//init

void 
xTrigTrap::gotUsed(int uid)
{
  //printf("trigenc %d \n", gt);
 asleep = false;
flags = FR_NOMOVE;
 specType = 0;
}//gotused


void xTrigTrap::render(void)
{
  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }
   
  setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
  glColor4f(1,1, 0, 1);
  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  xDraw::drawCube3(cx+1,cy,cz+1, xrad,yrad,zrad);
  xDraw::drawCube3(cx-1,cy-1,cz, xrad,yrad,zrad);

}//render


bool 
xTrigTrap::makeRandEnc(void)
{

  gamex::xVec3f v;
  gamex::xVec3f p;
  
  xActor * m; 
  m = getAct(playerId);
  if (m == 0) { dead = true; return false; }
  
  p = m->pos;

  float h; float ms;
  int i; int nk;
  h = 180.0f;
  nk = 8;
  ms = 2048.0f;
  for (i=0;i<nk;i+=1)
  {
   v.x = p.x + mrand.getRand2() * ms;
   v.y = p.y + mrand.getRand2() * ms;
   v.z = p.z + mrand.getRand2() * ms;
   
   if (getMag(v.x-p.x, v.z-p.z)<512.0f)
   { continue; }

    if (isFreeZone(v) == false) { continue; } 
    if (isEnoughSpace(v, h)) { break; }
  }//nexti
  if (i>=nk){return false;}

  //return; //debug

  //todo -- raycast down (unless flying?)
    
  xActor * a;
  
  a = new xEncounter();
     a->cx = v.x; 
     a->cy = v.y + 128.0f;  
     a->cz = v.z;
     a->onMoverId = quickTest_hit_act_id;
     //direction is already set 
     //in beastfight_h wakeup
     a->ori.rotYaw(mrand.getRand()*6.28f);
     a->wstr = wstr;
  addAct(a);

  return true;
  
}//makerandenc


void 
xTrigTrap::update(void)
{
  
  if (makeRandEnc() == false) {  return; }
  
  hp -= 1;
  if (hp <= 0){ dead = true; return; }
 

}//update




  



