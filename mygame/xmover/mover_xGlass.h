

#pragma once


class xGlass : public xMover
{
public:
  int cubeMode;
public:
  void setExtra(xSaveInfo * xs);
public:
  xGlass(void);
  void init(void);
  void render(void);
  void advHit(float d, int aid, int mid);

  void updateColor(void);
  void onKilled(void);
};//xGlass

REG_ACT_FOR_LOAD(xGlass)

xGlass::xGlass(void)
{

  hp = 90.0f;

  rgba[3] = 0.25f; //take this from xzone

  drawPass = DP_BLEND;

  matter = MATTER_GLASS;
  
  //bDrawVertColor = true;

  cubeMode = 0;

}//ctor

void 
xGlass::updateColor(void) {}


void 
xGlass::setExtra(xSaveInfo * xs)
{ 
  xMover::setExtra(xs);


  xs->setInt("cubeMode", cubeMode);

  if (xs->isLoadMode() && meshPtr != 0)
  {  meshPtr->calcNormal(); }

}//setextra



void
xGlass::init(void)
{
  xMover::init();

  //no longer needed
//  this->colob.bTwoSided = true;

  //need to recalculate normals for cube mapping
  //glass is exported seperated by tris

  if (meshPtr != 0)
  { 
    meshPtr->calcNormal(); 
    meshPtr->getAvgRgba(rgba);
  }


  if (skin==0){ skin = getSurfSkin("glass0"); }

  std::string str;
  str = getSurfSkinName(skin);
  if (str.find("glass")!=-1)
  { 
    cubeMode = 1;
    printf("xglass cube mode on %d \n", id);
  }


}//init


void 
xGlass::onKilled(void)
{ 
  //xMover::onKilled();

  if (meshPtr == 0) { return; }

  playSound3Name("glassbreak", pos.x, pos.y, pos.z, 1.0f);  

  int i; xChunk * xc;
  gamex::xVec3f s, su;
 
  su = ori.getUp();

  float aw, ah;
  aw = meshPtr->max.x - meshPtr->min.x;
  ah = meshPtr->max.z - meshPtr->min.z;
  if (aw > ah)
  {   s = ori.getSide(); }
  else { s = ori.getFront(); aw = ah;  } 

  ah = meshPtr->max.y - meshPtr->min.y;

  for (i=0;i<64;i+=1)
  {
    //xc = addShard(pos.x,pos.y,pos.z);
    xc = addTriShard(pos.x,pos.y,pos.z);

   //  xc->pos += su * fxrand.getRand2()*yrad;
     xc->pos += s * fxrand.getRand2()*aw;
    xc->pos += su * fxrand.getRand2()*ah;

    xc->vel.x = fxrand.getRand2() * 6.0f;
    xc->vel.y = fxrand.getRand() * 16.0f;
    xc->vel.z = fxrand.getRand2() * 6.0f;

    xc->dec = 1.0f;

    xc->rgba[0] = rgba[0];
    xc->rgba[1] = rgba[1];
    xc->rgba[2] = rgba[2];
    

  }//nexti

  /*
  breakAlertXZ(pos.x, pos.y, pos.z, xrad);

 //skin = getSurfSkin("glass0");
  meshShatter(meshPtr, colob.transMat.m, skin, rgba[0], rgba[1], rgba[2]);
  if (matter == MATTER_GLASS)
  { 
    playSound3Name("glassbreak", pos.x, pos.y, pos.z, 1.0f);  
    noiseAlertXZ(pos.x, pos.y, pos.z, 1024, 5, 3); //alert monsters (on team 5)
    return;
  }//endif
*/

}//onkilled


void 
xGlass::advHit(float d, int aid, int mid)
{ 
  if (hp > 1000){ return; } 
  xActor::advHit(d,aid,mid); 
  if (d>0 && matter == MATTER_GLASS) {  playSound3Name("ceramic5", pos.x, pos.y, pos.z, 1.0f);   }
  printf("mover got hit [%d] hp [%d] \n",id, int(hp));

  //todo -- sound for MATTER_VENT  (ventillation grate)
  
  //original idea was to not have this at all
  //but just use glass crack decals -- which sounds better i suppose
 // if (hp < 70.0f) 
 // { if (hp<30.0f){skin=getSurfSkin("glass2");}else { skin = getSurfSkin("glass1"); }  printf("mover set skin %d \n", id); }

}//advhit




void 
xGlass::render(void)
{
  if (isVisible(cx, cy, cz, xrad)==false) { return; }
// glDisable(GL_CULL_FACE);
 // xMover::render();
 //glEnable(GL_CULL_FACE);

  if (meshPtr == 0) { return; }

   setSkin(skin); //glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);

    drawMeshGlass(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);  
    //drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);  

   //needs normals to be exported for proper glass!
   //(or at least recalculated)

  if (cubeMode == 0) { return;  }

   startChromeDrawExt(&glassCube);
     drawMeshGlass(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);  
      //drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);  

   endChromeDraw();


  /*
  if (hasFlag(FR_GLASS) && hp < 70.0f)
  {
    //for now draw cracked glass texture on top
    setSkin(hp<30.0f?52:51); glColor4f(1,1,1,0.5f);
       drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);
   //draw all glass decals here
  }//endif
*/
}//render

