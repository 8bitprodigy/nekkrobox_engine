

#pragma once



//class with  walk and mesh 
//for generic falling objects

class xBlob : public xActor
{
public:
  xWalk5 walk;
  xMdx4 * mesh;
  int inWater;
public:
  void setExtra(xSaveInfo * xs);
public:
  xBlob(void);
  void init(void);
  void update(void);
  void render(void);
  bool handCol(xActor * a);

  void onPush(float ax, float ay, float az);
  void onYawPush(float yp);
  void setPos(float ax, float ay, float az);

  void gotImp(float ax, float ay, float az);

  void advHit(float d, int aid, int mid);
  void onKilled(void);

  void handBlock(xActor * a);

public:
   void setScale(float s);
public:
  xMdx4 * getMesh(void);
  bool lineTest(float x0, float y0, float z0,  
                float x1, float y1, float z1, 
                float r, xHitInfo * xh);
};//xBlob

REG_ACT_FOR_LOAD(xBlob)

void xBlob::onPush(float ax, float ay, float az)
{
  cx = ax; cy = ay; cz = az;
  
  float kx,ky,kz;
  kx=ax-pos.x; ky=ay-pos.y; kz=az-pos.z;

  pos.setValue(ax,ay,az);
  walk.pos = pos;

  walk.drawPos.x += kx;
  walk.drawPos.y += ky;
  walk.drawPos.z += kz;

  if (getMagx3(kx,ky,kz)>0.1f)
  { asleep = false; }

}//onpush

void 
xBlob::setPos(float ax, float ay, float az)
{
  walk.pos.setValue(ax,ay,az);  
  
  pos = walk.pos;
  cx = pos.x; 
  cy = pos.y;
  cz = pos.z;

}//setpos

void 
xBlob::onYawPush(float yp) 
{
//  ori.rotYaw(-yp);
  
//turns out this is the correct way
  gamex::xQuat q;
  q.rotYaw(-yp);
  ori.premul(q);
  ori.normalise();

  /*
  //also push speed
  //(todo -- there should be a faster way)
  //(it only needs to be rotated in yaw)
  q.reset();
  q.lookAtXYZ(0,0,0, vx,vy,vz);
  float d;
  d = getMag3(vx,vy,vz);
  q.rotYaw(-yp);
  vx = q.getFrontX() * d; 
  vy = q.getFrontY() * d; 
  vz = q.getFrontZ() * d; 
  */

  float nx, nz; float rx, rz;
  nx = cosf(yp); nz = sinf(yp);
  rx = vx * nx + vz * -nz;
  rz = vx * nz + vz * nx;
  vx = rx;
  vz = rz;

}//onyawpush


void
xBlob::advHit(float d, int aid, int mid)
{ asleep = false; if (vy<=0) { vy=3; } hp -= d; dmgTime = gt+60; if (hp<=0.0f) { kill();}  }


xBlob::xBlob(void)
{
  mesh = 0;
  wstr ="sphere"; 

  flags |= FR_MINIBLOCK;
  flags |= FR_SHOOTABLE;
  flags |= FR_PUSHABLE;


  rgba[3] = 2.0f;

   crad = 16.0f;

   yrad=zrad= xrad = 64.0f;

   hp = 30.0f;

    onMoverId =-999;   
  
    matter = 3;
    matter = 1; //flesh
    
    crad = 24;
    crad = 16;
    walk.rad = crad;
    walk.standHeight = crad;
    walk.crouchHeight = crad;
    walk.feetRad = crad;
    walk.clampGround = false;
    crad-=1.0f;

}//ctor

void 
xBlob::setScale(float s)
{
  scale = s;
  walk.setScale(s);
}//setscale


  
void
xBlob::init(void)
 {
   pos.setValue(cx,cy,cz);
   walk.pos = pos;

   walk.ownerid = id;

   mesh = requestMesh(wstr);
   if (mesh!=0) { skin = mesh->skin;  }
  
   requestLump(wstr); 

     xrad = (mesh->max.x - mesh->min.x)*0.5f;
     yrad = (mesh->max.y - mesh->min.y)*0.5f;
     zrad = (mesh->max.z - mesh->min.z)*0.5f;
     xrad = yrad = zrad = getMag3(xrad,yrad,zrad) * scale;
     crad = xrad * 0.5f;

     crad *= scale;

     //walk.standHeight = crad ;
     //walk.rad = crad;
     crad -= 1.0f;

     walk.setSize(crad, crad, crad, crad);

  if (isWaterAt(cx,cy,cz)){ inWater = 1; }
 }//init

void 
xBlob::setExtra(xSaveInfo * xs)
{
  xs->setMdxPtr("mesh", &mesh);
  xs->setInt("inWater", inWater);
  xs->setWalk5("walk", walk);
 
  // skin = mesh->skin;  
  if (mesh != 0) { skin = mesh->skin;  }

  requestLump(wstr); 

}//setextra


void 
xBlob::gotImp(float ax, float ay, float az)
{ vx+=ax;vy+=ay;vz+=az; asleep = false; }


void 
xBlob::onKilled(void)
{



}//onkilled




void 
xBlob::update(void)
{
  //just go to sleep if havent moved in a while
  
//todo -- inwater hack is not added/tested yet

  vx *= 0.99f;  vy *= 0.99f;  vz *= 0.99f;

  checkCol();

  //we are good for about 900 cans
  walk.clampGround = false;
  walk.vx= vx; walk.vy= vy; walk.vz=vz;
//    walk.fallNorm.setValue(0,-1,0);
    walk.fall(0.3f);
   // walk.decel(0.1f);
      //walk.update();
    walk.adot = 1.5f;
     walk.ballUpdate();
      walk.updateDraw();
   onMoverId = walk.onMoverId;
//  printf("%d %d %0.2f %0.2f \n", gt,id,walk.maxy, walk.miny);
 // if (walk.maxy < 4.0f && walk.miny<4.0f) 
 // { kill(); if (bDebug){printf("%d squish! xBlob %d %s \n",gt,id, wstr.c_str());}   return; }

  vx=walk.vx; vy=walk.vy; vz=walk.vz;

  //ori.ballRot(vx, vz, crad * 2.0f);
  //ori.normalise();



  pos = walk.pos;
//  pos = walk.drawPos; //still not good with elevators

  cx = pos.x;  cy = pos.y;  cz = pos.z;

  putInGrid();


float d;
  d = getMagx3(vx,vy,vz);
  if (walk.onGround && d <0.36f)  
  { wait += 1; if (wait > 30){wait=0;asleep=true; /*rgba[1]=0.5f;*/} }

    if (cy < wmap.min.y) { dead = true; return; } //fallen off map 

    //splash is tricky
/*
  if ((gt+id)%3 == 0)
  {
    float ry;
    ry = pos.y - (yrad * 0.5f);

    if ( isWaterAt(pos.x,ry,pos.z)  )
    { 
      if (inWater != 1)
      {
        float ay;
        ay = getWaterHeightAt(pos.x,ry,pos.z); 
        bigSplashFx(pos.x, ay, pos.z); 
      }
      inWater = 1;     
    } 
    else 
    { 
      if (false)
      if (inWater != 0)
      {
        float ay;
        ay = getWaterHeightAt(pos.x,ry,pos.z); 
        bigSplashFx(pos.x,ay, pos.z); 
      }

      inWater = 0;
    }//endif
  }//endifx
  */


}//update



void 
xBlob::handBlock(xActor * a)
{

  float d; float dot;
  gamex::xVec3f norm;

  norm  = pos - a->pos;

    d = getMag(norm.x, norm.z); 
    if (d > (crad+a->crad)) { return; }

    //on top of blocker
    if (cy-yrad+16.0f > a->cy + a->yrad)
    { 
      if (vy<0.0f) {vy*=-1.0f;  }
      if (vy < 0.3f) { 
        vy = 0.0f;
        onMoverId = a->onMoverId;
      }//endif3
      return;
    }//endif

    //below blocker
    if (a->cy - a->yrad >= cy + yrad ) { return; } 

    if (d==0.0f) { return; }
     norm.x /= d;
     norm.z /= d;
    dot = norm.x*vx + norm.z*vz; 
    dot *= walk.adot;

    if (dot < 0.0f) 
    { 
      wallhit = 1;
     
      vx -= norm.x * dot;  
      vz -= norm.z * dot;

      vx *= 0.5f;
      vz *= 0.5f;
    }//endif
}//handblock

 bool 
 xBlob::handCol(xActor * a) 
 {
   if (a->hasFlag(FR_BLOCK|FR_MINIBLOCK)==false) { return true; }
   if (a->id == ownerid) { return true; }


   if (a->hasFlag(FR_BLOCK))
   {
     handBlock(a);   
     return true;
   }//endif


    if (a->hp<=0.0f){return true;}
    float nx, nz, ny; float dot;
    gamex::xVec3f p;
    p = a->pos;
    nx = pos.x - p.x;
    ny = pos.y - p.y;
    nz = pos.z - p.z;
    float d;  d = getMag3(nx,ny,nz);
    if (d > (crad+a->crad)) { return true; }
    if (d==0.0f) { return true; }
    nx/=d; ny/=d; nz/=d;  
    dot = nx*vx + nz*vz + ny * vy;
//    dot *= 2.0f;
    dot *= walk.adot;
    if (dot < 0.0f) 
    { 
      //only push other cans
      if (a->hasFlag(FR_MINIBLOCK))
      { a->vx += vx*0.5f;      a->vy += vy*0.5f;      a->vz += vz*0.5f;
        a->asleep = false;  
      }//endif2

      vx -= nx * dot;  vz -= nz * dot;  vy -= ny * dot; 
    }//endif
    

   return true;
 }//handcol

  


extern unsigned int lineTestLmapRgb(float ax, float ay, float az,  float bx, float by, float bz,  float * rgba);


 void 
  xBlob::render(void)
 { 
   if (isVisible(cx,cy,cz, xrad)==false) { return; }

//   updateColor();
  lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-2048, pos.z, this->rgbax);

//   if (drawPass == 0) { addShadow(id, cx,cy,cz, 8.0f, xrad, asleep ? 0 : 1, 1.0f);  }
//   if (drawPass == 0) { addShadow(id, cx,cy,cz, 8.0f, xrad, 0, 1.0f);  }
   if (drawPass == 0) { addShadow(id, cx,cy,cz, 8.0f, xrad, 0, 0.5f);  }

   if (mesh == 0) { xActor::render(); return; }
   setSkin(skin);
    //glColor4f(rgba[0], rgba[1], rgba[2], hp);
//    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], hp);
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], rgba[3]);
    if (nightView == 1) { glColor4f(0,0,0,1); }

  //if (focusId == id)  { glColor4f(0, 0, 1, 1);  }

 //   if (walk.onGround) { glColor4f(1,0,0,1); }
 
  enableLight();
//    drawMesh(mesh, cx,cy,cz, &ori, 1.0f);
    drawMesh(mesh, cx,cy,cz, &ori, scale);
  disableLight();

  if (bDebug && isKeyDown(KEY_G)) 
  {
    glColor3f(1,1,1);  setSkin(0);
    xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  }//endif

 }//render


 
xMdx4 * 
xBlob::getMesh(void) { return mesh; }

bool 
xBlob::lineTest(float x0, float y0, float z0,  
                float x1, float y1, float z1, 
                float r, xHitInfo * xh)
{


 if (xh==0){ return false;}
 if (mesh == 0)
 { return false; }

 /*
  xActor::lineTest(x0,y0,z0,x1,y1,z1,r, xh);
 if (xh->t < 0.0f || xh->t > 1.0f){return false;}
*/

 gamex::xVec3f v0, v1;
  v0.setValue(x0,y0,z0);  v1.setValue(x1,y1,z1);

   xColMdx cm; 
       cm.mdx = mesh;
       cm.pos = pos;
       cm.ori = ori;
       cm.scale = scale;
       cm.altVert = 0; //getAltVert(a);
       cm.mbox = mesh->mbox;
       cm.min = mesh->min;
       cm.max = mesh->max;
        cm.updateMatrix();

     float t;
       t = cm.lineTest(&v0, &v1, r, true, 999); 
       if (cm.bHit==false) { return false; }

  if (xh!=0)
  {
    xh->t = t;
    xh->mesh = 0; 
    xh->hitPos = cm.colPos;
  }//endif

  return true;
}//linetest
