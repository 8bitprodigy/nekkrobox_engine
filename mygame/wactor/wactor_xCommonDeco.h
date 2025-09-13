

#pragma once


//example deco 
//(make new one for moving deco and deco using meshes loaded)

// todo -- this one cannot be attached to movers 
//  also there is no mover push applied 

class xCommonDeco : public xActor
{
public:
  xColOb colob;
  xColOb walkColob;
  xMdx4 * meshPtr;
  
public:
  void setExtra(xSaveInfo * xs);

public:
  xCommonDeco(void);
  void init(void);
  void update(void);
  void render(void);
  
  xColOb * getColob(void);
  xColOb * getWalkColob(void);
  bool lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh);

  void genBox(void);
  void advHit(float d, int aid, int mid);

  void onKilled(void);

};//xCommonDeco

REG_ACT_FOR_LOAD(xCommonDeco)

xCommonDeco::xCommonDeco(void)
{
  asleep = true;
  skin = 0;
  flags |= FR_SHOOTABLE;
  flags |= FR_MOVER;
  wstr = "sphere64";
}//ctor

void 
 xCommonDeco::setExtra(xSaveInfo * xs) 
{
  xs->setMdxPtr("meshPtr", &meshPtr);
 
  xs->setVec3f("colob_pos", colob.pos);
  xs->setQuat("colob_ori", colob.ori);



  if (xs->isLoadMode())
  {
      
    colob.colMesh = meshPtr->cmesh;
       colob.ownerid = id;
       colob.min = meshPtr->min;
       colob.max = meshPtr->max;
       colob.updateMatrix(&colob.pos, &colob.ori);
      genBox(); 

      walkColob.pos = colob.pos;
      walkColob.ori = colob.ori;
    walkColob.colMesh = meshPtr->wcmesh;
       walkColob.min = meshPtr->min;
       walkColob.max = meshPtr->max;
       walkColob.updateMatrix(&walkColob.pos, &walkColob.ori);
  }//endif

}//setextra

void 
xCommonDeco::advHit(float d, int aid, int mid)
{ 
  if (hp > 1000){ return;}
  //either do this or the gibbing trick somehow else
//  if (d < 10.0f) { d *= 0.33f; } //bullets to be less effective 
   xActor::advHit(d,aid,mid);
}//advhit

void 
xCommonDeco::onKilled(void)
{ meshShatter(meshPtr, colob.transMat.m, skin, rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2]); }


xColOb * 
xCommonDeco::getColob(void) { return &colob; }
 
xColOb * 
xCommonDeco::getWalkColob(void) { return &walkColob; }

bool 
xCommonDeco::lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh)
{
  gamex::xVec3f v0, v1;   
  v0.setValue(x0,y0,z0);  v1.setValue(x1,y1,z1);
  colob.lineTest(&v0, &v1, r, true, -1, (xh!=0 && xh->normHack) );
  if(xh !=0) 
  { 
    xh->t = colob.t; 
    xh->lastNorm = colob.lastNorm;
  }
  return colob.bHit;
}//linetest




extern void clampAct(xActor * a);



extern unsigned int lineTestLmapRgb(float ax, float ay, float az,  float bx, float by, float bz,  float * rgba);

void 
xCommonDeco::init(void)
{
 // wstr = "lamp";
  pos.setValue(cx,cy,cz);
//  clampAct(this);

  meshPtr = requestMesh(wstr); //getMeshByName(wstr);
  genColMesh(wstr);
  if (skin==0){ skin = meshPtr->skin; }

  colob.colMesh = meshPtr->cmesh;

     xrad = (meshPtr->max.x - meshPtr->min.x)*0.5f;
     yrad = (meshPtr->max.y - meshPtr->min.y)*0.5f;
     zrad = (meshPtr->max.z - meshPtr->min.z)*0.5f;
     //rad = getMag3(xrad,yrad,zrad);
     xrad = yrad = zrad = getMag3(xrad,yrad,zrad); // + 128.0f;
     crad=xrad;
       
     colob.ownerid = id;

     colob.pos = pos;
//     colob.pos.setValue(cx,cy,cz);
     colob.ori = ori;

     colob.min = meshPtr->min;
     colob.max = meshPtr->max;

   //  colob.ori.rotYaw(mrand.getRand()*6.28f);
    // colob.ori.rotPitch(mrand.getRand()*6.28f);
   //  colob.ori.normalise();
     
     colob.updateMatrix(&colob.pos, &colob.ori);
     genBox();

 //todo -- these need to be in walkcolob size
  walkColob.colMesh = meshPtr->wcmesh;
    walkColob.ownerid = id;
     walkColob.min = meshPtr->min; walkColob.min -= 32;
     walkColob.max = meshPtr->max; walkColob.max += 32;
     walkColob.pos = colob.pos;
     walkColob.ori = colob.ori;
      walkColob.updateMatrix(&walkColob.pos, &walkColob.ori);
 
      
  lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-2048, pos.z, this->rgbax);

  putInGrid();
}//init

//recalculate position for bounding box 
void 
xCommonDeco::genBox(void)
{
   float * m; //m[16]
    gamex::xVec3f * bmin;
    gamex::xVec3f * bmax;
    float ax,ay,az;
    float bx,by,bz;


    m = colob.transMat.m;
    bmin = &meshPtr->min;
    bmax = &meshPtr->max;
    
       ax = bmin->x*m[0] + bmin->y*m[4] + bmin->z*m[8];
       ay = bmin->x*m[1] + bmin->y*m[5] + bmin->z*m[9];
       az = bmin->x*m[2] + bmin->y*m[6] + bmin->z*m[10];

       bx = bmax->x*m[0] + bmax->y*m[4] + bmax->z*m[8];
       by = bmax->x*m[1] + bmax->y*m[5] + bmax->z*m[9];
       bz = bmax->x*m[2] + bmax->y*m[6] + bmax->z*m[10];
   
       ax += ((bx-ax) * 0.5f) + colob.pos.x;
       ay += ((by-ay) * 0.5f) + colob.pos.y;
       az += ((bz-az) * 0.5f) + colob.pos.z;

       cx = ax; cy = ay; cz = az;
  
}//genbox

void 
xCommonDeco::update(void)
{
   //  colob.updateMatrix(&colob.pos, &colob.ori);
  putInGrid();
}//update

void 
xCommonDeco::render(void)
{
  if (isVisible(cx, cy, cz, xrad)==false) { return; }

  if (meshPtr != 0)
  {
    setSkin(skin);// glColor3f(0.5f, 0.5f, 0.5f);
    //glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], 1.0f);
      drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);
  }//endif

  /*
  //fire pole hack
  if (cmd == 1)
  {
    int n; xAnim *xa; xSprite * spr;
    xa = getAnim("fire");
    n = xa->vecFrame.size();
    spr = getSpr( xa->vecFrame[ ((gt+id)%n) ]  );
  //  addMuzzSpr(getSpr("fire0"), pos.x, pos.y+196+16, pos.z, 32);
   // addMuzzSpr(spr, pos.x, pos.y+196+16, pos.z, 32);
      batchSprite(spr, 1, pos.x, pos.y+196+16, pos.z, 32,0 );
  }//endif
*/

  if (bDebug && isKeyDown(KEY_G))
  {
   setSkin(0); glColor3f(0.5f, 0.5f, 0.5f);
   xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
   if (walkColob.colMesh != 0)
   {
    setSkin(0); glColor3f(1,1,1);
    glPushMatrix();
      glMultMatrixf(walkColob.transMat.m);
      walkColob.colMesh->render();
    glPopMatrix();
   }//endif
  }//endif


}//render

