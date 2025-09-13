

#pragma once


//important 
//for movers to be correct 
//they need to be updated BEFORE
// the non-mover actors
// (note: movers are exported in order by hiearchy
//   and before the non-movers by default)


extern std::string mapDir;

#include "colobcheck.h"


class xMover : public xActor
{
public:
  xColOb colob;
  //xColMesh cmesh;
 // xMdx4 mesh;
  
  //tricky -- dont save yet
  xColMesh * cmeshPtr;
  xMdx4 * meshPtr;

  xMdx4 * blendPtr;

//  xMoverSkin vecSkin[MAXMOVSKIN];
//  int numSkin;

public:
  gamex::xQuat prevOri; //used for correcting yaw rotation
  
  gamex::xVec3f convSpeed; //base speed for conveyor belts

  float speed;
public:
  bool bDrawLight; //use ogl light
  bool bDrawVertColor; //use vertex color 
  bool bExploFinish; //for dest pathvator -- onkill on finish
  

  std::string skinName; 

public:
  void setExtra(xSaveInfo * xs);

  virtual xMdx4 * getMeshPtr(std::string & meshname);
  
public:
  xMover(void);
  void init(void);
  //void onMapStart(void);
  void update(void);
  void render(void);
  void focusRender(void);
  

  xColOb * getColob(void);
  bool lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh);

  void genBox(void);
  void advHit(float d, int aid, int mid);

  bool handCol(xActor * a);

public:
  bool isInside(float ax, float ay, float az);
  virtual void pushAct(xActor * a);
public:
  void pushHarder(xActor * a);
  
  void onKilled(void);

public:
  void onSmash(void);
  void onBumpAdv(int aid);
public:


public:
  virtual void glassExplo(void);
  virtual void rockExplo(void);
  virtual void woodExplo(void);

public:
  virtual void onMove(void);
  virtual void onActNear(xActor * a) {}



public:
  virtual void updateColor(void);

public:
  void setSkinExt(int skinid, int mid, int start, int num);
 

public:
  void linkToActor(xActor * a) ; //establish link

  void attachUpdate(int aid); //update to attached pos aid
public:
  void  pushChunk(gamex::xVec3f & p);

};//xMover

REG_ACT_FOR_LOAD(xMover)

xMover::xMover(void)
{
  skin = 8;
  flags |= FR_SHOOTABLE;
  flags |= FR_MOVER;  
  flags |= FR_NOMOVE;

//  numSkin = 0;
//  numFrame = 0;

  hp = 900000.0f;

  cmeshPtr = 0;
  meshPtr = 0;
  blendPtr = 0;

  speed = 1.0f;

  bDrawLight = false;
  //bDrawVertColor = false;
  bExploFinish = false;

   //new editor exports all movers with vertcolor
  bDrawVertColor = true;


}//ctor

/*

void
xMover::setSkinExt(int skinid, int mid, int start, int num) 
{
  if (numSkin >= MAXMOVSKIN) { return;}
  int i; i = numSkin; numSkin += 1; 
  vecSkin[i].skin = skinid;
  vecSkin[i].start = start;
  vecSkin[i].num = num;
}//setskinext  
*/

/*
void 
xMover::setFrameExt(int frame, float ax, float ay, float az, float qx, float qy, float qz, float qw)
{
  //printf("setframeext %d %0.2f %0.2f %0.2f  %0.2f %0.2f %0.2f %0.2f \n",frame,ax,ay,az,qx,qy,qz,qw);
  int i; xMoverFrame * a;
  a = getFrame(frame);
  if (a == 0) { a = &vecFrame[numFrame]; numFrame+=1; if (numFrame>=MAXMOVFRAME){numFrame=MAXMOVFRAME-1; } }
   a->frame = frame;
   a->pos.setValue(ax,ay,az);
   a->ori.x = qx;  a->ori.y = qy;  a->ori.z = qz;  a->ori.w = qw;
}//setframeext

xMoverFrame * 
xMover::getFrame(int f)
{
  if (numFrame <= 0) { return 0; }
  int i;
  for (i=0;i<numFrame;i+=1)
  { if (vecFrame[i].frame == f){return &vecFrame[i]; } }
  return 0;
}//getframe
*/

xMdx4 * 
xMover::getMeshPtr(std::string & meshname)
{ return vecMover.getMesh(meshname); }

void 
xMover::setExtra(xSaveInfo * xs) 
{
  //xs->setMdx("mesh", &mesh);
   


  //need to save colob pos etc
    xs->setFloat("colob_yaw", colob.yaw);
    xs->setFloat("colob_nyaw", colob.nyaw);
    xs->setVec3f("colob_pos", colob.pos);
    xs->setVec3f("colob_npos", colob.npos);
    xs->setQuat("colob_ori", colob.ori);
    xs->setQuat("colob_nori", colob.nori);
    xs->setBool("colob_bTwoSided",colob.bTwoSided);
    xs->setBool("colob_bDeskHack",colob.bDeskHack);

    xs->setQuat("prevOri", prevOri);

    xs->setBool("bDrawLight", bDrawLight);
    xs->setBool("bDrawVertColor", bDrawVertColor);

    xs->setVec3f("convSpeed", convSpeed);
    xs->setFloat("speed", speed);

  xs->setStr("skinName", skinName);



  if (xs->isLoadMode())
  {
    meshPtr = 0;
    cmeshPtr = 0;
    
       meshPtr = getMeshPtr(wname);
       skin = getSurfSkin(skinName);    

       blendPtr =  getMeshPtr(wname+"_blend");

    if (meshPtr!=0)
    { cmeshPtr = meshPtr->cmesh; }

     colob.colMesh = cmeshPtr;

    colob.ownerid = id;

       colob.min = meshPtr->min;
       colob.max = meshPtr->max;
       
       colob.updateMatrix(&colob.pos, &colob.ori);
      genBox(); 
  }//endif

  //hack for light fixes
  if (xs->isLoadMode())
  {
    updateColor();
  }//endif

}//setextra


extern void noiseAlertXZ(float ax, float ay, float az, float r, int team, int maxAlert);


void 
xMover::advHit(float d, int aid, int mid)
{ 
  if (aid == playerId) { printf("mover tag %d  dt %d \n", wtag, dtag); }

  if (hp > 1000){ return; } 
  if (hasFlag(FR_NOPDMG) && aid == playerId) { return; } 
  xActor::advHit(d,aid,mid); 
  if (d>0 && matter == MATTER_GLASS ) {  playSound3Name("ceramic5", pos.x, pos.y, pos.z, 1.0f);   }
  printf("mover got hit [%d] hp [%d]  dmg[%d] \n",id, int(hp), int(d));
}//advhit



void breakAlertXZ(float ax, float ay, float az, float r)
{
  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1;
  float ta; float d; xActor * ret; float dist;

  x0 = ax-r; z0 = az-r; y0 = ay-r;
  x1 = ax+r; z1 = az+r; y1 = ay+r;
    
  num = mgrid.rectQuery(x0, z0, x1-x0, z1-z0); 
  
  ret = 0; dist = 999999.0f;

  vcell = mgrid.vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
      if (a->dead) { continue; }
      if (a->asleep==false){ continue; }//already alerted
      if (a->visible==false){continue;}
      if (a->hp <= 0.0f ) {continue; } //defeated
      if (a->team > 0) { continue; } //not decoration

       if (a->cx + a->xrad < x0) { continue; }      if (a->cx - a->xrad > x1) { continue; }
       if (a->cz + a->zrad < z0) { continue; }      if (a->cz - a->zrad > z1) { continue; }
       if (a->cy + a->yrad < y0) { continue; }      if (a->cy - a->yrad > y1) { continue; }

      a->asleep = false; 

    }//nextk
  }//nexti
}//breakalert

 
void 
xMover::onSmash(void)
{
  //todo -- save in a global that these happen .. ?
  //hack -- only smash named movers are destroyable
  if (wname.find("smash")==-1){return;}
  if (matter == 0) { matter = MATTER_ROCK; }
  kill();
}//onsmash

void 
xMover::onKilled(void)
{ 

//  runScriptFile( mapDir+"/"+wname+".skin");

  runSub(wname+"_destro");
 
  if (matter == MATTER_GLASS)  {  glassExplo(); return; }
  if (matter == MATTER_ROCK)  {   rockExplo(); return; }
  if (matter == MATTER_WOOD)  {   woodExplo(); return; }

  //todo -- flesh explo

  //todo -- matter -- grating 

    glassExplo(); return; 

    playSound3Name("crate", pos.x, pos.y, pos.z, 1.0f);  

}//onkilled


void 
xMover::woodExplo(void)
{
  xActor * a;
  int i; int num; float size;
  gamex::xVec3f p;
  num = getColobVox(1.0f, &colob, &size);
  //try again with more density
  if (num <= 5) {  num = getColobVox(0.5f, &colob, &size); }

  gameSound3Name("debris",cx, cy,cz, 0.5f);

  //just make up some random parts
  if (num <= 5)
  {

    num = 8;
    for(i=0;i<num;i+=1)
    {
      vecRock[i].x = mrand.getRand2() * xrad * 0.5f + cx;
      vecRock[i].y = mrand.getRand2() * yrad * 0.5f + cy;
      vecRock[i].z = mrand.getRand2() * zrad * 0.5f + cz;
    }//nexti
  }//endif

  //"break.mdx4" model size is is roughly 64.0f
  
  size = size / 64.0f;

  printf("numrock %d \n", num);

  for (i=0;i<num;i+=1)
  {
    p = vecRock[i];

    if (num>30 && mrand.getRand()<0.5f) { continue; }

        a = new xRock();
        a->wstr ="plank";
         a->cx = p.x;
         a->cy = p.y;
         a->cz = p.z;
         a->vx = mrand.getRand2()*5;
         a->vy = mrand.getRand()*5;
         a->vz = mrand.getRand2()*5;
         a->hp = 1.0f + mrand.getRand()*3.0f;
         a->scale = 0.3f + mrand.getRand()*1.1f;
         a->scale *= 0.5f;
         a->rgba[0] = rgba[0] * rgbax[0];
         a->rgba[1] = rgba[1] * rgbax[1];
         a->rgba[2] = rgba[2] * rgbax[2];
         a->ori.rotYaw(mrand.getRand()*6.28f);
         a->ori.rotPitch(mrand.getRand()*6.28f);
        
        addAct(a);
  }//nexti

}//woodexplo


extern void triShatter(xMdx4 * mesh, float * m, int skin, float rc, float gc, float bc);
extern void triShatterGlass(xMdx4 * mesh, float * m, int skin, float rc, float gc, float bc);

void
xMover::glassExplo(void)
{
 //    meshShatter(meshPtr, colob.transMat.m, skin, rgba[0], rgba[1], rgba[2]);
 //  triShatter(meshPtr, colob.transMat.m, skin, rgba[0], rgba[1], rgba[2]);
  if (meshPtr == 0) { return; }

  if (meshPtr->numFace < 64)
  { meshShatter(meshPtr, colob.transMat.m, skin, rgba[0], rgba[1], rgba[2]); }
  else { triShatterGlass(meshPtr, colob.transMat.m, skin, rgba[0], rgba[1], rgba[2]); }

    playSound3Name("glassbreak", pos.x, pos.y, pos.z, 1.0f);  
    noiseAlertXZ(pos.x, pos.y, pos.z, 1024, 5, 3); //alert monsters (on team 5)
}//glassexplo




void 
xMover::rockExplo(void)
{
  xActor * a;
  int i; int num; float size;
  gamex::xVec3f p;
  num = getColobVox(1.0f, &colob, &size);
  //try again with more density
  if (num <= 5) {  num = getColobVox(0.5f, &colob, &size); }

  gameSound3Name("debris",cx, cy,cz, 0.5f);

  //"break.mdx4" model size is is roughly 64.0f
  
  size = size / 64.0f;

  printf("numrock %d \n", num);

  for (i=0;i<num;i+=1)
  {
    p = vecRock[i];

    if (num>30 && mrand.getRand()<0.5f) { continue; }

     a = new xRock();
        a->wstr = "scrap";
         a->cx = p.x;
         a->cy = p.y;
         a->cz = p.z;
         a->vx = mrand.getRand2()*8;
         a->vy = mrand.getRand()*11;
         a->vz = mrand.getRand2()*8;
         a->hp = 1.0f + mrand.getRand()*3.0f;

         a->scale = size;
         a->scale *=  (mrand.getRand2()*0.25f + 1.0f);
         a->scale *= 0.5f;
      

         a->rgba[0] = rgba[0] * rgbax[0];
         a->rgba[1] = rgba[1] * rgbax[1];
         a->rgba[2] = rgba[2] * rgbax[2];
         a->hp = 1.0f + mrand.getRand()*3.0f;
          a->ori.rotYaw(mrand.getRand()*6.28f);
          a->ori.rotPitch(mrand.getRand()*6.28f);
        addAct(a);
  }//nexti

  //old method 
  //went through all triangles 
  //and used tri center
  /*
  int i; int num;
  xTri * xt;
  float * raw; float rx,ry,rz;
  gamex::xVec3f p;
  xActor * a;

  num =  cmesh.vecTri.size();
  colob.updateMatrix(&colob.pos, &colob.ori);
  raw = colob.transMat.m;

  for (i=0;i<num;i+=1)
  {
    xt = cmesh.vecTri[i];
    p.x = (xt->x0 + xt->x1 + xt->x2) *0.333f;
    p.y = (xt->y0 + xt->y1 + xt->y2) *0.333f;
    p.z = (xt->z0 + xt->z1 + xt->z2) *0.333f;

    p.x += xt->nx * -16.0f;
    p.y += xt->ny * -16.0f;
    p.z += xt->nz * -16.0f;

    //get maximum size with the inside test.. ?

    //need to transform by tri matrix
    rx=p.x; ry=p.y; rz= p.z;
    p.x = raw[0] * rx + raw[1] * ry + raw[2] * rz + raw[12];
    p.y = raw[4] * rx + raw[5] * ry + raw[6] * rz + raw[13];
    p.z = raw[8] * rx + raw[9] * ry + raw[10] * rz + raw[14];

    if (num > 64)
    {
     i += mrand.getRand() * 8;
    }

    //xDraw::fillCube3(p.x,p.y,p.z, 16,16,16);

        a = new xRock();
        a->wstr = "break";
         a->cx = p.x;
         a->cy = p.y;
         a->cz = p.z;
         a->vx = xt->nx * 5 + mrand.getRand2()*5;
         a->vy = xt->ny * 5 + mrand.getRand2()*5;
         a->vz = xt->nz * 5 + mrand.getRand2()*5;
         a->hp = 1.0f + mrand.getRand()*3.0f;
        // a->ori.rotYaw(mrand.getRand()*6.28f);
         a->scale = 0.3f + mrand.getRand()*1.1f;
         a->rgba[0] = rgba[0] * rgbax[0];
         a->rgba[1] = rgba[1] * rgbax[1];
         a->rgba[2] = rgba[2] * rgbax[2];
         a->hp = 1.0f + mrand.getRand()*3.0f;
         a->scale = 1.0f + mrand.getRand()*1.1f;
          a->ori.rotYaw(mrand.getRand()*6.28f);
          a->ori.rotPitch(mrand.getRand()*6.28f);

         //a->wstr = makeStr("gib%d", int(mrand.getRand()*4));
        addAct(a);



  }//nexti
  */

}//rockexplo






xColOb * 
xMover::getColob(void) { return &colob; }
 
bool 
xMover::lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh)
{
  gamex::xVec3f v0, v1;   
  v0.setValue(x0,y0,z0);  v1.setValue(x1,y1,z1);
  colob.lineTest(&v0, &v1, r, true, -1, (xh!=0 && xh->normHack) );
  if(xh !=0) 
  { 
    xh->t = colob.t; 
    xh->lastNorm = colob.lastNorm;
    xh->hitPos = colob.colPos;
  }
  return colob.bHit;
}//linetest

/*
void 
xMover::onMapStart(void)
{
 //replaced with mover.skin for all movers
//  runScriptFile( mapDir+"/"+wname+".skin");

}//mapstart
*/

void 
xMover::init(void)
{
    // cmesh.initMesh(&mesh);
    // colob.colMesh = &cmesh;

  pos.setValue(cx,cy,cz);

  skinName = getSurfSkinName(skin);
   
   meshPtr = getMeshPtr(wname);
   blendPtr =  getMeshPtr(wname+"_blend");


  if (meshPtr != 0) { cmeshPtr = meshPtr->cmesh; }

  colob.colMesh = cmeshPtr;

     xrad = (meshPtr->max.x - meshPtr->min.x)*0.5f;
     yrad = (meshPtr->max.y - meshPtr->min.y)*0.5f;
     zrad = (meshPtr->max.z - meshPtr->min.z)*0.5f;
     //rad = getMag3(xrad,yrad,zrad);
     //need a bigger aabb to correctly move characters
     float d; d = getMag3(xrad,yrad,zrad) + 256.0f; 
     xrad = yrad = zrad = d; // + 128.0f;
     //need the extra 128 to smooth out vators pushing from below
     //xrad = yrad = zrad = getMag3(xrad,yrad,zrad) + 128.0f;
       
     colob.ownerid = id;

     colob.pos.setValue(cx,cy,cz);
     colob.ori = ori;

     colob.npos = colob.pos;
     colob.nori = colob.ori;

     colob.min = meshPtr->min;
     colob.max = meshPtr->max;

   //  colob.ori.rotYaw(mrand.getRand()*6.28f);
    // colob.ori.rotPitch(mrand.getRand()*6.28f);
   //  colob.ori.normalise();
     
     colob.updateMatrix(&colob.pos, &colob.ori);
     genBox();
  
 //  updateColor();

}//init

//recalculate position for bounding box 
void 
xMover::genBox(void)
{
   float * m; //m[16]
    gamex::xVec3f * bmin;
    gamex::xVec3f * bmax;
    float ax,ay,az;
    float bx,by,bz;

    if (meshPtr == 0) { return; }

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
xMover::linkToActor(xActor * a) 
{
  asleep = false;

  //return; 
  xColOb * ob;
  ob = a->getColob();
  if (ob==0){return;}

   //linking doesnt seem to work anymore -- once again
  //update -- needs to be set up in the map.script
  //with setlink
  //(thet are supposed to be in order by linking already on import)
  //only tricky part is adding links afterwards
  //for now check exporter output
//   printf("linking %d to %d \n", id, a->id);

   ownerid = a->id;

   //use pos (cx cy cz is already used for aabbox at this point)
    ob->getLocalPos(pos.x,pos.y,pos.z, &mpos);

    gamex::xQuat tmp;
    tmp = ob->ori;
    tmp.invert();
     mori = ori;
     mori.mul(tmp);
     mori.normalise();

     if (hasFlag(FR_NOROTINHERIT))
     { mori = ori; }

     rgba[0] = a->rgba[0];
     rgba[1] = a->rgba[1];
     rgba[2] = a->rgba[2];

   //convert all frame data
   //nah its better to assume all frame data was exported locally
     /*
   int i;
   for(i=0;i<numFrame;i+=1)
   {
    ob->getLocalPos(vecFrame[i].pos.x,vecFrame[i].pos.y,vecFrame[i].pos.z, &vecFrame[i].pos); 
    ob->ori.mul(tmp);
    ob->ori.normalise();
   }//nexti
   */

}//linkto 

void 
xMover::onMove(void)
{
    //colob.nori.rotYaw(0.01f); colob.nori.normalise();
    //colob.npos.y = pos.y + sinf(float(gt)*0.04f)*64 - 128.0f;

  //by default attach to parent
  if (ownerid > 0)
  {   
    attachUpdate(ownerid);
  }//endif

}//onmove


void 
xMover::attachUpdate(int aid)
{

  xActor * a; xColOb * ob;
     a = getAct(aid); if (a==0){return;}
     ob = a->getColob();  if (ob == 0) { return; }   

    // printf("%d linkmove %d \n",gt,id);

      gamex::xVec3f tmp;   
      gamex::xQuat wori;
      tmp = mpos;

      //update
      //because of the bizarre nature of movers
      //parent to the future position of the mover
      //update -- remember   nori   and   npos   as well
      
        ob->nori.mulVec3(tmp);
        tmp.x = ob->npos.x + tmp.x;
        tmp.y = ob->npos.y + tmp.y;
        tmp.z = ob->npos.z + tmp.z;

        wori = ob->nori;
        wori.mul(mori);
        wori.normalise();

        colob.npos = tmp;
        colob.nori = wori;
        
        if (hasFlag(FR_NOROTINHERIT)){ colob.nori = mori; }

        /*
        printf("%d %d colob.nori %0.3f %0.3f %0.3f %0.3f \n", 
         gt, id, colob.nori.x, colob.nori.y, colob.nori.z, colob.nori.w);
        printf("%d ob.nori %0.3f %0.3f %0.3f %0.3f \n", 
         gt, ob->nori.x, ob->nori.y, ob->nori.z, ob->nori.w);
        printf("%d %d ob.ori %0.3f %0.3f %0.3f %0.3f \n", 
         gt, id, ob->ori.x, ob->ori.y, ob->ori.z, ob->ori.w);
*/
}//attachupdate

void 
xMover::update(void)
{
  
    prevOri = colob.ori;

    colob.pos = colob.npos;    colob.ori = colob.nori;   colob.yaw = colob.nyaw;

    onMove();

    checkCol();

    // if (wait <= gt) { checkCol(); }


    colob.updateMatrix(&colob.pos, &colob.ori);
    genBox();

    pos = colob.pos;
    ori = colob.ori;
    
  putInGrid();



}//update



//AABB then OBB test
   bool xMover::isInside(float ax, float ay, float az)
   {
     if (xActor::isInside(ax,ay,az)==false) { return false; }
     return colob.isInBox(ax,ay,az); 
   }//isinside

  static inline void pushOut(gamex::xVec3f &cp, gamex::xVec3f &pos, float r)
  {
      float mag;
      float diff;
      float dx, dy, dz;
       dx = pos.x - cp.x;
       dy = pos.y - cp.y;
       dz = pos.z - cp.z;
       mag = sqrtf(dx*dx + dy*dy + dz*dz);
       if(mag==0.0f) { mag=0.000001f; }
       if (mag < r)
       {
         diff = r - mag;
         mag = 1.0f/mag;
         dx *= mag;
         dy *= mag;
         dz *= mag;
         pos.x += dx * diff;
         pos.y += dy * diff; //todo -- dont push out on y for rails
         pos.z += dz * diff;
       }//endif
  }//pushout

 //transform v by q
  static inline void transVec(gamex::xVec3f * v, gamex::xQuat * q)
  {
    float xx, yy, zz;  float xy, yz, xz;  float wx, wy, wz;  float tx, ty, tz;

    xx = q->x * q->x;  yy = q->y * q->y;  zz = q->z * q->z;
    xy = q->x * q->y;  xz = q->x * q->z;
    yz = q->y * q->z;
    wx = q->w * q->x;  wy = q->w * q->y;  wz = q->w * q->z;

    tx = v->x * (0.5f - yy - zz) + v->y * (xy - wz) + v->z * (xz + wy);
    ty = v->x * (xy + wz) + v->y * (0.5f - xx - zz) + v->z * (yz - wx);  
    tz = v->x * (xz - wy) + v->y * (yz + wx) + v->z * (0.5f - xx - yy);

	  v->x = tx * 2.0f;			v->y = ty * 2.0f;			v->z = tz * 2.0f; 
  }//transvec

/*
  void 
  xMover::pushHarder(xActor * a)
  {
    //works (but doesnt test proximity)
    //treat the object as child object
    //similar to xScreenAct.h
    gamex::xVec3f v;
    colob.getLocalPos(a->pos.x, a->pos.y, a->pos.z, &v);
    colob.ori.mulVec3(v);
    v.x = colob.pos.x + v.x;
    v.y = colob.pos.y + v.y;
    v.z = colob.pos.z + v.z;
    a->onPush(v.x,v.y,v.z);
  }//pushharder
  */


  //debug for testing push vector
void 
  xMover::pushHarder(xActor * a)
  {
    //if (a->onMoverId == id) { }
    //else {return;}
   // else if 

    //works (but doesnt test proximity)
    //treat the object as child object
    //similar to xScreenAct.h
    gamex::xVec3f v;
    colob.getLocalPos(a->pos.x, a->pos.y, a->pos.z, &v);
    colob.ori.mulVec3(v);
    v.x = colob.pos.x + v.x;
    v.y = colob.pos.y + v.y;
    v.z = colob.pos.z + v.z;
    a->onPush(v.x,v.y,v.z);
  }//pushharder


//also things got stuck now that player was loaded before movers
//.. so maybe just sort movers to be updated before non mover actors?

   void 
   xMover::pushAct(xActor * a)
   { 
     gamex::xVec3f spos, p;
     
     //special
     //mover or actor is pushed by movers
     //but not travels on the top of them
     //e.g. a trap door that opens below you
     if (a->onMoverId == id && 
       hasFlag(FR_NOTRAVEL) || a->hasFlag(FR_NOTRAVEL))
     {  a->onMoverId = -1; }

      //printf("push out %d %d %d \n", gt, id, a->id);

  //   if (((a->flags & FR_ONLYBOXPUSH) > 0) == false)
     {
       //push out actor
       //todo -- use something other than xrad (have simple rad?)
       //spos.setValue(a->cx, a->cy, a->cz);
       spos = a->pos;
       colob.getClosest(&spos, a->crad);
       //  printf("pushact %d %d \n", id, a->id);
       if (colob.bHit)
       {    
         
         //tell the mover someone touched it
            onBumpAdv(a->id);


        // printf("pushact %d - %d -- hit \n", id, a->id);
         p = spos;
         //pushOut(colob.colPos, p, a->crad);
         pushOut(colob.colPos, p, a->crad+0.5f); //stuckfix -- use larger radius
         //if ((specFlag&SF_RAIL)>0 && p.y > spos.y) { p.y = spos.y; } //railhack
        
         //if (getMag3(a->pos.x-p.x, a->pos.y-p.y, a->pos.z-p.z)<1.0f) {return; }

         //prob .. this is a point test
         //its only a problem for the camera though
         /*
          //still goes into wall
          gamex::xVec3f dir;        
          dir = spos - p;         dir.normalise();
          p += dir * 16;
         */

         wob.lineTest(&spos, &p, 4.0f, true); //check if pushed into world
         //wob.getClosest(&p, 8.0f);
         if (wob.bHit == false)  
         { 
          // a->flags |= FR_ONMPUSH;
           //a->onPush(a->cx, a->cy, a->cz);
           //a->cx = p.x; a->cy=p.y; a->cz=p.z; 

           //this is why actors get stuck
           //for some reason it fires when nothing to push
            a->onPush(p.x, p.y, p.z);



            //wallhit = gt+15; //info for doors -- we hit something 

         }//endif2
         //rarely works
         //if (wob.bHit && hasFlag(FR_CRUSHER)) { if (a->id!=playerId) { a->gotHit(1); printf("crusher hit"); } }
       }//endif
     }//endif0

     gamex::xVec3f end;  gamex::xQuat rot;

     if (a->onMoverId <= 0)
     {
       p = a->pos;
       end = p; end.y -= (a->crad + 16); //test by move speed?
       //p.y+=8;
       //colob.lineTest(&p, &end, 4, true, -1, false);
       colob.lineTest(&p, &end, a->crad, true, -1, false);
       if (colob.bHit)
       {  //if (a->vy<0){a->vy=0;} //hack i no longer remember
         a->onMoverId=id; 
       }//endif
     }//endif

     //todo -- if onMoverId == -999 then the actor doesnt use that value
     //so use the old method
     if (a->onMoverId != -999)
     {
      colob.bHit=false;
      if (a->onMoverId == id ) { colob.bHit = true;}
     }//endif

      //update boxmover moved to its on special movertype
      /*
     //boxmover test for player only for now
     //and only if player is not sitting on something
     if (a->id == playerId && a->onMoverId <= 0)
     {
       if (this->hasFlag(FR_BOXMOVER) && pointObbTest(&a->pos,a->crad, 1.0f, 
         &colob.pos, &colob.ori, &colob.min, &colob.max))
       { colob.bHit = true; }
     }//endif
     */

      //if (colob.bHit || a->ownerid==id)
      if (colob.bHit || a->onMoverId == id)
      {
         
    
/*
         spos = a->pos;
         end = spos - colob.pos;
         rot = colob.ori;    rot.invert();  
           transVec(&end, &rot);
           transVec(&end, &colob.nori);  
         end += colob.npos;
         rot.mul(colob.nori);
         if(a->onMoverId!=id) { a->ori.premul(rot); a->ori.normalise(); }
*/
        //works much better
        //(some features might have gotten cut out during this update)
            gamex::xVec3f v;
            colob.getLocalPos(a->pos.x, a->pos.y, a->pos.z, &v);
            colob.ori.mulVec3(v);
            end.x = colob.pos.x + v.x;
            end.y = colob.pos.y + v.y;
            end.z = colob.pos.z + v.z;
           
            //conveyor belt hack
            end += convSpeed;

            //pushOut(colob.colPos, end, a->crad+0.5f);
         
         wob.lineTest(&spos, &end, a->crad, true);
         if (wob.bHit == false)  
         {
           //causes player to get stuck
           //only seem to happen on movers translating (so far)
             a->onPush(end.x, end.y, end.z);

           //wallhit = gt+15; //info for doors -- we hit something 

//           a->cx = end.x; a->cy=end.y; a->cz=end.z;
 //          a->onPush(a->cx, a->cy, a->cz);
          // a->setPos(end.x, end.y, end.z);

          // gamex::xQuat rot;
            //  rot = colob.ori;    rot.invert();  
             // rot.mul(colob.nori);
              //a->ori.premul(rot); a->ori.normalise();

           //turn only player by mover
            // if (a->id == playerId)
             if (a->onMoverId == id)
             {
              //old method with not exact yaw spin
              //exact is -- tricky
              //screens use the originals orientations inverse

               //prevori solves this problem
               //but now we know that movers dont rotate exactly
               //but screens do..
        
              float ax,ay;  float bx,by;  float ta, ta2;
              ax = prevOri.getFrontX();
              ay = prevOri.getFrontZ();
              bx = colob.ori.getFrontX();
              by = colob.ori.getFrontZ();
              //not good -- distance can be quite small 
              //if (getMagx(ax-bx,ay-by)<1.0f) { return; }
              //there might be errors on very low numbers -- we need this check
              if (getMagx(ax-bx,ay-by)<0.0001f) { return; }
              
              ta = atan2f(ay, ax);
              ta2 = atan2f(by, bx);
              //printf("%d axay %0.4f %0.4f bxby %0.4f %0.4f   ta %0.4f ta2 %0.4f \n",gt,ax,ay,bx,by, ta,ta2);
              ta = angDiff(ta,ta2);
              ta = -ta;
              //{ printf("%d ta %0.4f  %0.4f \n",gt, ta, ta2);   }
             // if (ta < -1.0f) { printf("%d  dist %0.2f   ta %0.4f  %0.4f \n",gt, getMagx(ax-bx,ay-by), ta, ta2);  }
             // printf("ta %0.2f \n", ta);
              //assume invalid (just in case -- a better check but limits rotation possible)             
              if (ta<-0.3f || ta>0.3f) { ta=0.0f; }
            
               a->onYawPush(ta);
             }//endif


         }
         //else if (a->id == playerId)  { printf("%d nopush \n", gt); }
      }//endif

   }//pushact


bool 
xMover::handCol(xActor * a) 
   {

     //if (a->hasFlag(FR_MOVER)) { return true;  }
      if (a->hasFlag(FR_NOMOVE)) { return true;  }

      //desk door hack //wait x frames before affecting player
      if (wait>gt && a->id == playerId) { return true; }  
      //hold on desk door is set to gt

      if (a->ownerid == id) { pushHarder(a); return true;}

      //printf("handcol %d %d \n ", gt, a->id);

      onActNear(a);

     //push special actors (that dont have walkers)
     //out of the mover    
     // e.g. grenades
   // if ((a->flags & FR_CANMPUSH) != 0) 
     // pushHarder(a); return true; //still fall down.. ??
      { pushAct(a); return true; }

    return true;
   }//handcol


extern unsigned int lineTestLmapRgb(float ax, float ay, float az,  float bx, float by, float bz,  float * rgba);

void 
xMover::updateColor(void)
{

  //get color from lightmap (raycast straight down)
  //   lineTestLmapRgb(cx+vx*8, cy+vy*8, cz+vz*8, cx+vx*ms,cy+vy*ms,cz+vz*ms, this->rgbax);
//  lineTestLmapRgb(cx,cy,cz, cx,cy-2048, cz, this->rgbax);
  lineTestLmapRgb(cx,cy,cz, cx,cy-2048, cz, this->rgba);
  printf(" mover color %d  %d  %0.2f %0.2f %0.2f \n ", gt, id, rgba[0], rgba[1], rgba[2]);

}//upcolor


void 
xMover::focusRender(void)
{
  return;
  if (meshPtr == 0) { return; } 

    drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);
  //setSkin(0); glColor4f(0,0,0,1);
   // drawMesh(meshPtr, colob.pos.x, colob.pos.y+1, colob.pos.z, &colob.ori, colob.scale-0.02f);

  //nah its the worst outline algorithm ever
  /*
  setSkin(0); glColor4f(0,0,0,1);
  gamex::xVec3f p;
  p = colob.pos;
  p += camOri.getUp()*1;
  p += camOri.getSide() * 1;
  p += camOri.getFront() * 2;
    drawMesh(meshPtr, p.x,p.y,p.z, &colob.ori, colob.scale);
  p = colob.pos;
  p += camOri.getUp()*-1;
  p += camOri.getSide() * -1;
  p += camOri.getFront() * 2;
    drawMesh(meshPtr, p.x,p.y,p.z, &colob.ori, colob.scale);
*/

  /*
  int i;
  mVertx * v0;
  mVertx * v1;
  mVertx * v2;
  gamex::xVec3f p0,p1,p2;
  gamex::xVec3f d0;
  d0 = camOri.getUp();
  for (i=0;i<meshPtr->numFace;i+=3)
  {
    v0 = &meshPtr->vecVert[meshPtr->vecIndex[i]];
    v1 = &meshPtr->vecVert[meshPtr->vecIndex[i+1]];
    v2 = &meshPtr->vecVert[meshPtr->vecIndex[i+2]];
    p0 = meshPtr->vecVert[meshPtr->vecIndex[i]].pos;
    p1 = meshPtr->vecVert[meshPtr->vecIndex[i+1]].pos;
    p2 = meshPtr->vecVert[meshPtr->vecIndex[i+2]].pos;

    p0+=d0;
    p1+=d0;
    p2+=d0;

    glBegin(GL_TRIANGLES);
      glVertex3f(p0.x, p0.y, p0.z);
      glVertex3f(p1.x, p1.y, p1.z);
      glVertex3f(p2.x, p2.y, p2.z);
 
    glEnd();
  }//nexti

  */
}//focusrender



void 
xMover::onBumpAdv(int aid)
{
  if (ownerid <= 0) { return; }
  xActor * a;
  a = getAct(ownerid);
  if (a == 0) { return; }

  a->onImpAdv(aid, &colob);
   
}//onbumpadv



extern void drawLine5(float ax, float ay, float az, 
               float bx, float by, float bz,
               float r, 
               float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);



//draw mesh flipped and extruded at vertex normal
void drawMeshOut(xMdx4 * m, float ax, float ay, float az,
              gamex::xQuat * ori, float sf, float ow)
{

  float mat[16];
  glPushMatrix();
    glTranslatef(ax,ay,az);
    if (ori != 0) {  ori->setMatrix(mat); glMultMatrixf(mat); }
      glScalef(sf, sf, sf);  

  int i; int num;
  mVertx * v0;  mVertx * v1;  mVertx * v2;
  gamex::xVec3f n0, n1, n2;
  char nx,ny,nz; float op;
  op = 1.0f / 127.0f;

  num = m->numFace * 3;
  for (i=0;i<num;i+=3)
  {
    v0 = &m->vecVert[m->vecIndex[i]];
    v1 = &m->vecVert[m->vecIndex[i+1]];
    v2 = &m->vecVert[m->vecIndex[i+2]];

    //are these uncompressed correctly?
    //seems correct 
    nx = v0->rgba & 0xFF;
    ny = (v0->rgba>>8) & 0xFF;
    nz = (v0->rgba>>16) & 0xFF;  
      n0.x = float(nx) * op;
      n0.y = float(ny) * op;
      n0.z = float(nz) * op;

    nx = v1->rgba & 0xFF;
    ny = (v1->rgba>>8) & 0xFF;
    nz = (v1->rgba>>16) & 0xFF;  
      n1.x = float(nx) * op;
      n1.y = float(ny) * op;
      n1.z = float(nz) * op;

    nx = v2->rgba & 0xFF;
    ny = (v2->rgba>>8) & 0xFF;
    nz = (v2->rgba>>16) & 0xFF;  
      n2.x = float(nx)  * op;
      n2.y = float(ny)  * op;
      n2.z = float(nz)  * op;




/*
    ow = 16;
    n0 *= ow;    n1 *= ow;    n2 *= ow;
    drawLine5(v0->pos.x, v0->pos.y, v0->pos.z, 
      v0->pos.x + n0.x, v0->pos.y + n0.y, v0->pos.z + n0.z, 1);
    drawLine5(v1->pos.x, v1->pos.y, v1->pos.z, 
      v1->pos.x + n1.x, v1->pos.y + n1.y, v1->pos.z + n1.z, 1);
    drawLine5(v2->pos.x, v2->pos.y, v2->pos.z, 
      v2->pos.x + n2.x, v2->pos.y + n2.y, v2->pos.z + n2.z, 1);
  */
    
    n0 *= ow;    n1 *= ow;    n2 *= ow;
    //todo -- use dynmesh
    glBegin(GL_TRIANGLES);
      glVertex3f(v0->pos.x + n0.x, v0->pos.y + n0.y, v0->pos.z + n0.z);
      glVertex3f(v2->pos.x + n2.x, v2->pos.y + n2.y, v2->pos.z + n2.z);
      glVertex3f(v1->pos.x + n1.x, v1->pos.y + n1.y, v1->pos.z + n1.z);
    glEnd();
    
    glBegin(GL_TRIANGLES);
      glVertex3f(v0->pos.x + n0.x, v0->pos.y + n0.y, v0->pos.z + n0.z);
      glVertex3f(v1->pos.x + n1.x, v1->pos.y + n1.y, v1->pos.z + n1.z);
      glVertex3f(v2->pos.x + n2.x, v2->pos.y + n2.y, v2->pos.z + n2.z);
    glEnd();

  }//nexti

  glPopMatrix();

}//drawoutline


void 
xMover::pushChunk(gamex::xVec3f & p)
{
  if (asleep) { return; }

  gamex::xVec3f v;
  colob.getLocalPos(p.x,p.y,p.z, &v);
  colob.nori.mulVec3(v);
  p.x = colob.npos.x + v.x;
  p.y = colob.npos.y + v.y;
  p.z = colob.npos.z + v.z;
 
}//pushchunk

void 
xMover::render(void)
{
  if (isVisible(cx, cy, cz, xrad)==false) { return; }

  /*
  if (matter == MATTER_GLASS)
  {
    printf("glass %d \n", id);
  }
*/

/*
    setSkin(0); glColor4f(0,0,0,1);
      drawMeshOut(getMeshByName("sphere"), 128,128,0, 0, 1.0f, 8.0f);
      glColor4f(1,0,0,1);
      drawMesh(getMeshByName("sphere"), 0,128,0, 0, 1.0f);
*/
    
   // setSkin(0); glColor4f(0,0,0,1);
   // drawMeshOut(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale, 3.0f);
 


  //todo -- see through
  if (bDebug && isKeyDown(KEY_G)) 
  { 
    if (meshPtr != 0)
    {
     glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
      setSkin(0); glColor4f(0.3,0.3,1,1);
       drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);
     glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    }//endif2

    return; 
  }//endif

 // if (bDrawLight)  { enableLight(); }
  if (bDrawLight)
  {

    xLightData * xd;
      xd = 0;
      xd = wlight.getLightAt(pos.x, pos.z);
    if (xd != 0)
    { enableAdvLight3(pos, xd); }
  }//endif

  if (meshPtr != 0)
  {
    if (meshPtr->numSkin > 1)
    {
      
      if (bDrawVertColor)
      {

         float m[16];
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);
        
        glPushMatrix();

          glTranslatef(colob.pos.x, colob.pos.y, colob.pos.z);
          colob.ori.setMatrix(m); glMultMatrixf(m); 
          glScalef(colob.scale, colob.scale, colob.scale);  
 
           glColorPointer(4, GL_UNSIGNED_BYTE, 32, &(meshPtr->vecVert[0].rgba) ); 
           //glNormalPointer(GL_BYTE, 32, &(meshPtr->vecVert[0].rgba));  
           glTexCoordPointer(2, GL_FLOAT, 32, &(meshPtr->vecVert[0].u));
           glVertexPointer(3, GL_FLOAT, 32, &(meshPtr->vecVert[0].pos.x));

          int i;
          for (i=0;i<meshPtr->numSkin;i+=1)
          {
            setSkin(meshPtr->vecSkin[i].skin);
             glDrawElements(GL_TRIANGLES, (meshPtr->vecSkin[i].num * 3), GL_UNSIGNED_INT, meshPtr->vecIndex+(meshPtr->vecSkin[i].start*3) );
          }//nexti

        glPopMatrix();

        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDisableClientState(GL_VERTEX_ARRAY);

        
      }
      else 
      {
        glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);

         float m[16];
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glEnableClientState(GL_NORMAL_ARRAY);
        
        glPushMatrix();

          glTranslatef(colob.pos.x, colob.pos.y, colob.pos.z);
          colob.ori.setMatrix(m); glMultMatrixf(m); 
          glScalef(colob.scale, colob.scale, colob.scale);  

           glNormalPointer(GL_BYTE, 32, &(meshPtr->vecVert[0].rgba));  
           glTexCoordPointer(2, GL_FLOAT, 32, &(meshPtr->vecVert[0].u));
           glVertexPointer(3, GL_FLOAT, 32, &(meshPtr->vecVert[0].pos.x));

          int i;
          for (i=0;i<meshPtr->numSkin;i+=1)
          {
            setSkin(meshPtr->vecSkin[i].skin);
             glDrawElements(GL_TRIANGLES, (meshPtr->vecSkin[i].num * 3), 
               GL_UNSIGNED_INT, meshPtr->vecIndex+(meshPtr->vecSkin[i].start*3));
          }//nexti

        glPopMatrix();

        glDisableClientState(GL_NORMAL_ARRAY);
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDisableClientState(GL_VERTEX_ARRAY);
      }//endif3
         
    }
    else
    {
        // disableLight();
     setSkin(skin); 
     glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
     if (bDrawVertColor)
     {  
      //of course this ignores the lightmap color..
       drawMeshColor(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);        
     }
     else 
     {
       //printf("draw color %d %d -- [%0.2f][%0.2f][%0.2f]\n",id,gt, rgba[0], rgba[1], rgba[2]);
       drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);  
     }

       //drawMesh(meshPtr, colob.npos.x, colob.npos.y, colob.npos.z, &colob.nori, colob.scale);

       /*
         startChromeDraw();
           glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]); 
            drawMesh(meshPtr, colob.pos.x, colob.pos.y, colob.pos.z, &colob.ori, colob.scale);
         endChromeDraw();
      */
    }
  }//endif

//  if (bDrawLight)  { disableLight(); }
  if (bDrawLight) {    disableAdvLight(); }


  //draw blended vertex texture on top of mover 
  //cant be bothered to use multitexture for this 
  if  (blendPtr != 0)
  {
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_BLEND);
      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


      float m[16];
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);
        
          glPushMatrix();

            glTranslatef(colob.pos.x, colob.pos.y, colob.pos.z);
            colob.ori.setMatrix(m); glMultMatrixf(m); 
            glScalef(colob.scale, colob.scale, colob.scale);  

             glColorPointer(4, GL_UNSIGNED_BYTE, 32, &(blendPtr->vecVert[0].rgba) );  
             glTexCoordPointer(2, GL_FLOAT, 32, &(blendPtr->vecVert[0].u));
             glVertexPointer(3, GL_FLOAT, 32, &(blendPtr->vecVert[0].pos.x));

            int i;
            for (i=0;i<blendPtr->numSkin;i+=1)
            {
              setSkin(blendPtr->vecSkin[i].skin);
               glDrawElements(GL_TRIANGLES, (blendPtr->vecSkin[i].num * 3), 
                 GL_UNSIGNED_INT, blendPtr->vecIndex+(blendPtr->vecSkin[i].start*3));
            }//nexti

          glPopMatrix();

        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDisableClientState(GL_VERTEX_ARRAY);

    glDisable(GL_BLEND);
    glDepthFunc(GL_LESS);
  }//endif


}//render
