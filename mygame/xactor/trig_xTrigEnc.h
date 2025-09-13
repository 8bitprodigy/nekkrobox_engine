

#pragma once



class xTrigEnc : public xActor
{

public:
  xTrigEnc(void);
  void init(void);
  void update(void);
  void render(void);
  void gotUsed(int uid);
  
};//xTrigEnc

REG_ACT_FOR_LOAD(xTrigEnc)

xTrigEnc::xTrigEnc(void)
{
  skin = 0;
  flags = FR_NOMOVE;
  flags |= FR_TRIGABLE;

  specType = ST_TRIGOVER;

  asleep = true;
}//ctor


void 
xTrigEnc::init(void)
{
  //printf("trigenc init %d \n", gt);
  putInGrid();
}//init

void 
xTrigEnc::gotUsed(int uid)
{
  //printf("trigenc %d \n", gt);
 asleep = false;
flags = FR_NOMOVE;
 specType = 0;
}//gotused


void xTrigEnc::render(void)
{
  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }
   
  setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
  glColor4f(1,1, 0, 1);
  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  xDraw::drawCube3(cx+1,cy,cz+1, xrad,yrad,zrad);
  xDraw::drawCube3(cx-1,cy-1,cz, xrad,yrad,zrad);

}//render





//todo -- move to global funcs
static bool isFreeZone(gamex::xVec3f &v)
{
  //proto is  wdhc98_mapvoxhg
  
  //check if point is in the void of  world
  //isinside is only for colob
  //returns if point is solid (world space)
//  if (wob.isInside(v)) { return false; }
  if (wob.isFreeZoneWorld(v) == false) { return false; }

  //check if inside mover
  gatherColobExt(v.x,v.y,v.z, 256.0f, 0); 
  if (inVecTest(v)) { return false; }

  return true;
}//isfreezone


//todo check if enough space
//raycast down and raycast up
//if enough space also set v to bottom coord
static bool isEnoughSpace(gamex::xVec3f &v, float h)
{

  gamex::xVec3f v0, v1;
  float ms;
  ms = 4096.0f;
  v1 = quickTest(v.x,v.y,v.z,  v.x,v.y+ms, v.z);
  //test down second to
  //save the id of last mover hit
  v0 = quickTest(v.x,v.y,v.z,  v.x,v.y-ms, v.z);

  float d;
  d = (v1.y - v0.y);

  //printf("%d  space [%0.2f][%0.2f] --[%0.2f][%0.2f] [%0.2f] \n",gt,v.x,v.z, v0.y,v1.y, d);

  if (d < h)  { return false; }

  v = v0;

  return true;
}//isenough

static bool getFreeCoordGround(gamex::xVec3f &v, float h)
{
   if (isFreeZone(v) == false) { return false; } 
   if (isEnoughSpace(v, h)) { return true; }
   return false;
}//getfreecoord

extern int quickTest_hit_act_id;  

void 
xTrigEnc::update(void)
{
  gamex::xVec3f v;

  float h;
  int i; int nk;
  h = 180.0f;
  nk = 8;
  for (i=0;i<nk;i+=1)
  {
   v.x = cx + mrand.getRand2() * (xrad+xrad);
   v.y = cy + mrand.getRand2() * (yrad+yrad);
   v.z = cz + mrand.getRand2() * (zrad+zrad);

   if (isFreeZone(v) == false) { continue; } 

    //xChunk * xc;
   // xc = addGlobChunkFire(v.x,v.y,v.z);

     
    if (isEnoughSpace(v, h)) { break; }
   
   // xChunk * xc;
   // xc = addGlobChunkFire(v.x,v.y,v.z);
  }//nexti
  if (i>=nk){return;}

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
     a->wstr = "xmonster";
  addAct(a);

  dead = true;
  return;

}//update




  



