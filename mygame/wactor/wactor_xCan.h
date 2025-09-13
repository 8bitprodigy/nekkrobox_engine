

#pragma once




class xCan : public xActor
{
public:
  xWalk5 walk;
  xMdx4 * mesh;
  int inWater;
public:
  void setExtra(xSaveInfo * xs);
public:
  xCan(void);
  void init(void);
  void update(void);
  void render(void);
  void shadRender(void);
  bool handCol(xActor * a);
  
  void onPush(float ax, float ay, float az);
  void onYawPush(float yp);

  void gotUsed(int uid);
  void gotImp(float ax, float ay, float az);
  void updateColor(void);
  void advHit(float d, int aid, int mid);
  void onKilled(void);

  void setPos(float ax, float ay, float az);

public:
  void onDecal(void);

public:
  xMdx4 * getMesh(void);
  bool lineTest(float x0, float y0, float z0,  
                float x1, float y1, float z1, 
                float r, xHitInfo * xh);

};//xCan

REG_ACT_FOR_LOAD(xCan)

void xCan::onPush(float ax, float ay, float az)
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
xCan::advHit(float d, int aid, int mid)
{ if (vy<=0) { vy=3; } xActor::advHit(d,aid, mid); }


xCan::xCan(void)
{
  mesh = 0;
  wstr ="soda"; 
//    flags |= FR_SHOOTABLE;
  flags |= FR_MINIBLOCK;
  flags |= FR_SHOOTABLE;
  flags |= FR_USEABLE;

  specType = ST_ITEM;

  rgba[3] = 2.0f;

  cmd = -19; //hack -- rest on side

   crad = 16.0f;
   //yrad=zrad= xrad = crad * 2;
   
   yrad=zrad= xrad = 64.0f;


    //make cans indestructible for now
   //they are too much fun to play with
       flags |= FR_NODECAL; //dunno about this one
       hp = 1500.0f;
       armor = 1500.0f;

    onMoverId =-999;   
  
    matter = 1; //flesh
    matter = 3;
    
    crad = 24;
    crad = 16;
    walk.rad = crad;
    walk.standHeight = crad;
    walk.crouchHeight = crad;
    walk.feetRad = crad;

}//ctor


void 
xCan::setPos(float ax, float ay, float az)
{
  walk.pos.setValue(ax,ay,az);
}//setpos

void 
xCan::onYawPush(float yp) 
{
//use xIceCube for reference
  gamex::xQuat q;
   q.rotYaw(-yp);
   ori.premul(q);
   ori.normalise();
}//onyawpush


void 
xCan::setExtra(xSaveInfo * xs)
{
  xs->setMdxPtr("mesh", &mesh);
  xs->setInt("inWater", inWater);
  xs->setWalk5("walk", walk);
}//setextra

static xMdx4 fakeMesh;
void
xCan::init(void)
 {
   pos.setValue(cx,cy,cz);
   walk.pos = pos;

   walk.ownerid = id;

   //mesh = getMeshByName(wstr);
   mesh = requestMesh(wstr);
   if (mesh == 0) 
   {  mesh = &fakeMesh; }
  // if (mesh == 0) { dead= true; return; } 
   if (skin<=0){ skin = mesh->skin; }

     xrad = (mesh->max.x - mesh->min.x)*0.5f;
     yrad = (mesh->max.y - mesh->min.y)*0.5f;
     zrad = (mesh->max.z - mesh->min.z)*0.5f;
     xrad = yrad = zrad = getMag3(xrad,yrad,zrad);
     crad = xrad * 0.5f;

  if (isWaterAt(cx,cy,cz)){ inWater = 1; }
 }//init




void 
xCan::gotImp(float ax, float ay, float az)
{ vx+=ax;vy+=ay;vz+=az; asleep = false; }

  
void 
xCan::onKilled(void)
{

}//onkilled



void 
xCan::gotUsed(int uid)
{
  if (hp > 1.0f) { hp = 1.0f; }
  flags = 0;
  drawPass = 2;
  asleep = false;


}//gotused

extern gamex::xQuat quatToVec(gamex::xVec3f v1, gamex::xVec3f v2);


void 
xCan::onDecal(void)
{
  xActor * dc;
  dc = addDecal(cx,cy,cz, cx+vx,cy+vy, cz+vz, 32.0f, true);
  if (dc != 0) 
  { dc->skin = 20; 
    dc->rgba[0] = rgba[0]*0.5; 
    dc->rgba[1] = rgba[1]*0.5; 
    dc->rgba[2] = rgba[2]*0.5;
  }  
}//ondecal



void 
xCan::update(void)
{
  //just go to sleep if havent moved in a while
  
//todo -- inwater hack is not added/tested yet

  vx *= 0.98f;  vy *= 0.98f;  vz *= 0.98f;

  checkCol();

  //we are good for about 900 cans
  walk.clampGround = false;
  walk.vx= vx; walk.vy= vy; walk.vz=vz;
//    walk.fallNorm.setValue(0,-1,0);
    walk.fall(0.3f);
    //walk.decel(0.03f);
      //walk.update();
    walk.adot = 1.5f;
     walk.ballUpdate();
      walk.updateDraw();
   onMoverId = walk.onMoverId;
//  printf("%d %d %0.2f %0.2f \n", gt,id,walk.maxy, walk.miny);
 // if (walk.maxy < 4.0f && walk.miny<4.0f) 
 // { kill(); if (bDebug){printf("%d squish! xCan %d %s \n",gt,id, wstr.c_str());}   return; }

  //for gibs -- add decal on walls
  if (walk.wallHit && (getMagx3(vx,vy,vz) > 3.0f) )  {  onDecal();  }
  vx=walk.vx; vy=walk.vy; vz=walk.vz;

  ori.ballRot(vx, vz, crad * 2.0f);
  ori.normalise();

  pos = walk.pos;
//  pos = walk.drawPos; //still not good with elevators

  cx = pos.x;  cy = pos.y;  cz = pos.z;

  putInGrid();

  float d;
  d = getMagx3(vx,vy,vz);
  //printf("ball speed %0.2f  %d  %d \n", getMagx3(vx,vy,vz), wait, walk.onGround);
  if (walk.onGround && d <0.36f)  
  { wait += 1; if (wait > 30){wait=0;asleep=true; /*rgba[1]=0.5f;*/} }
  //else { rgba[1] = 1.0f; }


  
      if ( (inWater == 0 && isWaterAt(cx+vx,cy+vy,cz+vz))
        || (inWater == 1 && isWaterAt(cx+vx,cy+vy,cz+vz)==false) )
    {
       float t;
       if (inWater == 1)
       {t = getWaterHeightAt(cx, cy, cz);}
       else { t = getWaterHeightAt(cx+vx,cy+vy, cz+vz); }

       t = (t - cy) / ((cy+vy) - cy);
       waterFx(cx+vx*t, cy+vy*t, cz+vz*t);
       inWater = inWater == 1 ? 0 : 1;
    }//endif

    if (inWater == 1)
    { vy+=0.21f;  vy *=0.98f; vx*=0.91f; vz*=0.91f; }

  
  //rest on side
  if (cmd ==-19 && walk.onGround && d < 5.0f)
  {
   gamex::xQuat tq;
   gamex::xQuat q;
//    q.rotPitch(1.57f);
//    tq = quatToVec(ori.getUp(), gamex::xVec3f(0,0,1));
//    tq = quatToVec(ori.getUp(), gamex::xVec3f(1,0,0));
    tq = quatToVec(ori.getSide(), gamex::xVec3f(0,1,0));
    q = ori; q.premul(tq); q.normalise();    
    ori.nlerp(ori, q, 0.1f);
    ori.normalise();
  }//endif

}//update

 bool 
 xCan::handCol(xActor * a) 
 {
   if (a->hasFlag(FR_BLOCK|FR_MINIBLOCK)==false) { return true; }
   if (a->id == ownerid) { return true; }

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
    dot *= 2.0f;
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

  
 void 
 xCan::shadRender(void)
 {
 
  drawMeshFlat(mesh, 0,0,0, &ori, 1.0f, 0);
 }//shadrender

extern unsigned int lineTestLmapRgb(float ax, float ay, float az,  float bx, float by, float bz,  float * rgba);

void 
xCan::updateColor(void)
{
  lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-2048, pos.z, this->rgbax);
}//updatecolor

 void 
  xCan::render(void)
 { 
   if (isVisible(cx,cy,cz, xrad)==false) { return; }

   updateColor();

//   if (drawPass == 0) { addShadow(id, cx,cy,cz, 8.0f, xrad, asleep ? 0 : 1, 1.0f);  }
   if (drawPass == 0) { addShadow(id, cx,cy,cz, 8.0f, xrad, 0, 1.0f);  }

   if (mesh == 0) { xActor::render(); return; }
   setSkin(skin);
    //glColor4f(rgba[0], rgba[1], rgba[2], hp);
//    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], hp);
    glColor4f(rgba[0]*rgbax[0], rgba[1]*rgbax[1], rgba[2]*rgbax[2], rgba[3]);
 // if (focusId == id){ glColor4f(0, 0, 1, 1);  }

    if (asleep) {glColor4f(0.25f,0.25f,0.25f,1.0f); }
  enableBeastLight();
    drawMesh(mesh, cx,cy,cz, &ori, 1.0f);
  disableLight();


  if (bDebug && isKeyDown(KEY_G)) 
  {
    glColor3f(1,1,1);  setSkin(0);
    xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  }//endif

 }//render


xMdx4 * 
xCan::getMesh(void) { return mesh; }

bool 
xCan::lineTest(float x0, float y0, float z0,  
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
       cm.altVert = 0; //getAltVert(a);
       cm.mbox = mesh->mbox;
       cm.scale = 1.0f;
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