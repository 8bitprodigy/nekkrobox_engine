

#pragma once


struct xSkelTri
{
public:
  float x0, y0, z0;  
  float x1, y1, z1;  
  float x2, y2, z2;  
  float nx, ny, nz;
public:
  void calcNormal(void);

  //returns squared distance from point to triangle
  float getDist(float wx, float wy, float wz, gamex::xVec3f * ret=0);
};//skeltri


void 
xSkelTri::calcNormal(void)
    {
      float ax0, ay0, az0;      float bx0, by0, bz0;      float mag;

      ax0 = x1 - x0;      ay0 = y1 - y0;      az0 = z1 - z0;
      bx0 = x2 - x0;      by0 = y2 - y0;      bz0 = z2 - z0;

      nx = (ay0 * bz0) - (az0 * by0);
      ny = (az0 * bx0) - (ax0 * bz0);
      nz = (ax0 * by0) - (ay0 * bx0);

      mag = sqrtf(nx*nx + ny*ny +nz*nz);
      if (mag == 0.0f) {mag = 0.00001f;}
      mag = 1 / mag;
      nx *= mag;      ny *= mag;      nz *= mag;
    }//calcnormal

float 
xSkelTri::getDist(float wx, float wy, float wz, gamex::xVec3f * ret)
{

  float ax0, ay0, az0, bx0, by0, bz0;
  float ax1, ay1, az1, bx1, by1, bz1;
  float ax2, ay2, az2, bx2, by2, bz2;
  float dz0, dz1, dz2;
  float rx, ry, rz;
  float kx, ky, kz;
  float wd, d;


  ax0 = x1 - x0;      ay0 = y1 - y0;      az0 = z1 - z0;
  bx0 = wx - x0;      by0 = wy - y0;      bz0 = wz - z0;
  kx = (ay0 * bz0) - (az0 * by0);
  ky = (az0 * bx0) - (ax0 * bz0);
  kz = (ax0 * by0) - (ay0 * bx0);
  dz0 = nx*kx + ny*ky + nz*kz;


  ax1 = x2 - x1;      ay1 = y2 - y1;      az1 = z2 - z1;
  bx1 = wx - x1;      by1 = wy - y1;      bz1 = wz - z1;     
  kx = (ay1 * bz1) - (az1 * by1);
  ky = (az1 * bx1) - (ax1 * bz1);
  kz = (ax1 * by1) - (ay1 * bx1);
  dz1 = nx*kx + ny*ky + nz*kz;


  ax2 = x0 - x2;      ay2 = y0 - y2;      az2 = z0 - z2;
  bx2 = wx - x2;      by2 = wy - y2;      bz2 = wz - z2;
  kx = (ay2 * bz2) - (az2 * by2);
  ky = (az2 * bx2) - (ax2 * bz2);
  kz = (ax2 * by2) - (ay2 * bx2);
  dz2 = nx*kx + ny*ky + nz*kz;


  //+++ //inside -- closest to plane
  if (dz0 >= 0 && dz1 >= 0 && dz2 >=0) 
  {
    d = (wx-x0)*nx  + (wy-y0)*ny  + (wz-z0)*nz; 
    //printf("d %0.2f \n", d);
    if (ret) {
      //closest point is the tested point projected to the triangle's plane 
      ret->x = wx - ( d * nx);
      ret->y = wy - ( d * ny);
      ret->z = wz - ( d * nz);
    }//endif2
    
    d *= d; //we need to return the squared distance to keep things simple

  }
  else   //-+- //vertex
  if (dz0 < 0 && dz1 >= 0 && dz2 < 0) 
  { 
    d = bx0*bx0 + by0*by0 + bz0*bz0;
    if (ret) { ret->x = x0; ret->y = y0; ret->z = z0; }
  } 
  else   //--+ //vertex
  if (dz0 < 0 && dz1 < 0 && dz2 >= 0) 
  {
    d = bx1*bx1 + by1*by1 + bz1*bz1;
    if (ret) { ret->x = x1; ret->y = y1; ret->z = z1; }
  }
  else   //+-- //vertex
  if (dz0 >= 0 && dz1 < 0 && dz2 < 0)
  { 
    d = bx2*bx2 + by2*by2 + bz2*bz2;
    if (ret) { ret->x = x2; ret->y = y2; ret->z = z2; }
  }
  else //-++  //edge
  if (dz0 < 0 && dz1 >= 0 && dz2 >= 0) 
  {
   wd = ((ax0 * bx0) + (ay0 * by0) + (az0*bz0) ) / ((ax0 * ax0) + (ay0 * ay0) + (az0*az0));
   if (wd < 0) { wd = 0;} if (wd > 1) { wd = 1; }
   rx = x0 + (x1 - x0) * wd;
   ry = y0 + (y1 - y0) * wd;
   rz = z0 + (z1 - z0) * wd;
   if (ret) { ret->x = rx; ret->y = ry; ret->z = rz;}  
   rx = wx-rx;   ry = wy-ry;  rz = wz-rz;
   d = rx*rx + ry*ry + rz*rz;
  }
  else  //+-+ //edge
  if (dz0 >= 0 && dz1 < 0 && dz2 >= 0) 
  {
   wd = ((ax1 * bx1) + (ay1 * by1) + (az1*bz1) ) / ((ax1 * ax1) + (ay1 * ay1) + (az1*az1));
   if (wd < 0) { wd = 0;} if (wd > 1) { wd = 1; }
   rx = x1 + (x2 - x1) * wd;
   ry = y1 + (y2 - y1) * wd;
   rz = z1 + (z2 - z1) * wd;
   if (ret) { ret->x = rx; ret->y = ry; ret->z = rz;}  
   rx = wx-rx;   ry = wy-ry;  rz = wz-rz;
   d = rx*rx + ry*ry + rz*rz;
  }
  else   //++- //edge
  if (dz0 >= 0 && dz1 >= 0 && dz2 < 0) 
  {
   wd = ((ax2 * bx2) + (ay2 * by2) + (az2*bz2) ) / ((ax2 * ax2) + (ay2 * ay2) + (az2*az2));
   if (wd < 0) { wd = 0;} if (wd > 1) { wd = 1; }
   rx = x2 + (x0 - x2) * wd;
   ry = y2 + (y0 - y2) * wd;
   rz = z2 + (z0 - z2) * wd;
   if (ret) { ret->x = rx; ret->y = ry; ret->z = rz;}  
   rx = wx-rx;   ry = wy-ry;  rz = wz-rz;
   d = rx*rx + ry*ry + rz*rz;
  }//endif
  else { /*printf("ctri  %0.2f %0.2f %0.2f \n",dz0,dz1,dz2);*/ return -1; } //got nan

  return d;
}//getdist

#include "mdx/xDecMesh.h"





class xSkelDecal : public xActor
{
public:
  xDecMesh decMesh;
public:
  xMdx4 mesh; //not saved 
//  xDecVert vecVert[MAXDVERT];
  //int numVert;  
  
public:
  xSkelDecal(void);
  void init(void);
  void update(void);
  void render(void);
  void genDecal(void);
  void gotHit(float d);

  void setExtra(xSaveInfo * xs);
public:
  void makeMesh(void);

};//xdecal

REG_ACT_FOR_LOAD(xSkelDecal)

xSkelDecal::xSkelDecal(void) 
{ 
  drawPass = 1; 
  hp = 1.0f;
  skin = 24;
  na = 8.0f; //decal size;
  specType = ST_SKELDECAL;
}//ctor

void xSkelDecal::setExtra(xSaveInfo * xs)
{
  xs->setDecMesh("decMesh", &decMesh);
  xs->setBool("decMesh_rigid", decMesh.bRigid);
  if (xs->isLoadMode()) { makeMesh(); }
}//setextra

void 
xSkelDecal::makeMesh(void)
{
    mesh.initEmpty2(decMesh.numFace, decMesh.numVert);
    int i; int num; mVertx * a; xDecVert * b;
    num = decMesh.numFace * 3;
    for (i=0;i<num;i+=1)
    { mesh.vecIndex[i] = decMesh.vecIndex[i]; }
    for (i=0;i<decMesh.numVert;i+=1)
    {
      a = &mesh.vecVert[i];
      b = &decMesh.vecVert[i];
      a->u = b->u;
      a->v = b->v;
      a->pos = b->wpos;
    }//nexti
}//makemesh


void xSkelDecal::gotHit(float d)
{ 
  wallhit = 1;
}//gothit

void applyDecalSkinRigid(xSkel * skel, xDecVert * vec, int numv)
{
  int i; int num;  xDecVert * vp; xBone * b;
  float rx,ry,rz; float * mat; 
  num = numv;
  for (i = 0; i < num; i+=1)
  {
    vp = &(vec[i]);
//    b = &(skel->vecBone[vp->bone]);

    b = skel->getBone(vp->vbone[0]);

    rx = vp->pos.x;   ry = vp->pos.y;    rz = vp->pos.z;     
    mat = b->vertMat.m;

    vp->wpos.x = mat[0] * rx + mat[4] * ry + mat[8] * rz + mat[12];  
    vp->wpos.y = mat[1] * rx + mat[5] * ry + mat[9] * rz + mat[13];  
    vp->wpos.z = mat[2] * rx + mat[6] * ry + mat[10] * rz + mat[14];  
  }//nexti    
}///applydecskinrigid


void applyDecalSkin(xSkel * skel, xDecVert * vec, int numv)
{
  int i; int num;  xDecVert * vp; xBone * b;
  float rx,ry,rz; float * mat; int k;  float wt;
  num = numv;  
        
  for (i = 0; i < num; i+=1)
  {
    vp = &(vec[i]);
  
    //max 4 bone per vertex, weights add up to 1.0 (normalised)
         
    rx = vp->pos.x;   ry = vp->pos.y;    rz = vp->pos.z;     
    vp->wpos = 0.0f;
    //i guess this a lot of cache misses
    //or a lot of lookups because vertices are not reused.. ?
    for (k=0;k<vp->numbone;k+=1)
    {
      b = skel->getBone(vp->vbone[k]);
      wt = vp->weight[k];
      mat = b->vertMat.m;

      vp->wpos.x += (mat[0] * rx + mat[4] * ry + mat[8] * rz + mat[12] ) * wt;  
      vp->wpos.y += (mat[1] * rx + mat[5] * ry + mat[9] * rz + mat[13] ) * wt;  
      vp->wpos.z += (mat[2] * rx + mat[6] * ry + mat[10] * rz + mat[14]) * wt;  
    }//nextk
  }//nexti    

}///applydecskin 



void projectDecUv(float cx, float cy, float cz, 
   float ux, float uy, float uz,  float sx, float sy, float sz,  
   float urad, float srad, xDecVert * vec,  int maxv)
{

 float ax, ay, az; float u, v; int i;
 for (i = 0; i < maxv; i+=1)
 {
   ax = vec[i].pos.x;
   ay = vec[i].pos.y;
   az = vec[i].pos.z;
  
   v = ux *(cx-ax) +  uy *(cy-ay)  + uz*(cz-az);
   u = sx *(cx-ax) +  sy *(cy-ay)  + sz*(cz-az);
   v /= urad;   u /= srad;

     u *= 0.5f;   v *= 0.5f;
     u += 0.5f;   v += 0.5f;

   vec[i].u = u;
   vec[i].v = v;
 }//nexti
}//projectuv

int makeDecal(float ax, float ay, float az, float r, gamex::xQuat &xq, 
              xMdx4 * mesh, xSkVert * svec,  xDecVert * dvec, int maxVert)
{
  int i; int num; int f;  mVertx * v[3];
  float d;   xSkVert * xs;  xDecVert * xd;
  int ret;  xSkelTri tri;
  ret = 0;

  gamex::xVec3f avgNorm;
  float n; n = 0.0f;

  float nx,ny,nz;
   nx = xq.getFrontX();
   ny = xq.getFrontY();
   nz = xq.getFrontZ();
  
///float r; 
//  r = 8.0f;
  r *= r; //needs to be squared

  num =  mesh->numFace*3;
  for (i=0;i<num;i+=3)
  {
    f = mesh->vecIndex[i];    v[0] = &mesh->vecVert[f];
    f = mesh->vecIndex[i+1];  v[1] = &mesh->vecVert[f];
    f = mesh->vecIndex[i+2];  v[2] = &mesh->vecVert[f]; 
  
    tri.x0 = v[0]->pos.x;    tri.y0 = v[0]->pos.y;    tri.z0 = v[0]->pos.z;
    tri.x1 = v[1]->pos.x;    tri.y1 = v[1]->pos.y;    tri.z1 = v[1]->pos.z;
    tri.x2 = v[2]->pos.x;    tri.y2 = v[2]->pos.y;    tri.z2 = v[2]->pos.z;
    tri.calcNormal(); //oh noes
    d = tri.nx * nx + tri.ny*ny + tri.nz*nz;
    if (d > 0.0f){continue;}

    if (tri.getDist(ax,ay,az, 0) > r) { continue; }
/*
    //get distance to ax ay az
    d0 = getMag3(v[0]->pos.x-ax, v[0]->pos.y-ay, v[0]->pos.z-az);
    d1 = getMag3(v[1]->pos.x-ax, v[1]->pos.y-ay, v[1]->pos.z-az);
    d2 = getMag3(v[2]->pos.x-ax, v[2]->pos.y-ay, v[2]->pos.z-az);
    if (d0>r&&d1>r&&d2>r) {continue;}
  //  printf("tri %d \n", i); 
*/
    
     int k; int w;
     for (k=0;k<3;k+=1)
     {
       xd = &dvec[ret]; ret+=1;
       xs = &svec[mesh->vecIndex[i+k]];

       for (w=0;w<4;w+=1)
       {
         xd->vbone[w] = xs->bone[w];
         xd->weight[w] = xs->weight[w];
       }//nextw

         xd->numbone = xs->numbone;
         xd->pos = xs->pos;
         xd->wpos = xs->pos;
         xd->u = v[k]->u; 
         xd->v = v[k]->v;
         
         xd->id = mesh->vecIndex[i+k];

        // printf("%d/%d %d bone \n", (i+k),num, xd->bone);
     }//nextk

     
       n+=1.0f; 
       avgNorm.x+=tri.nx;
       avgNorm.y+=tri.ny;
       avgNorm.z+=tri.nz;
    
    if (ret>=maxVert) { break; }
  
  }//nexti


   if (n != 0.0f ) {  avgNorm /= n; } 
   xq.reset();
   xq.lookAtXYZ(0,0,0,avgNorm.x, avgNorm.y, avgNorm.z);

  return ret;
}//makedec

void 
xSkelDecal::init(void)
{ genDecal(); }

void 
xSkelDecal::genDecal(void)
{ 
 xActor * a; xSkel * xs; xBone * xb; float in;
 a = getAct(ownerid);  if (a==0){dead=true;return;} 
 xs = a->getSkel(); if (xs==0){dead=true; return;}
  xb = xs->getBone(mtag);

  xMdx4 *mesh;
  mesh = a->getMesh();
  if (mesh==0){dead=true; return;}

  
  //only need these steps if not doing meshcheck
  //(mesh hit is in mx,my,mz)
  //also using for invert scale
 gamex::xVec3f tmp;
 if (xb->wscale.x <= 0.0f || xb->wscale.y <= 0.0f || xb->wscale.z <= 0.0f) { dead =true; return;}
//  in = 1.0f / xb->wscale;
   in = 1.0f / xb->wscale.x;

//  tmp.setValue(gx,gy,gz);
  //tmp.setValue(gx*in,gy*in,gz*in);
 tmp.setValue(gx/xb->wscale.x,gy/xb->wscale.y,gz/xb->wscale.z);
  xb->skinOri.mulVec3(tmp);
    cx = xb->skinPos.x + tmp.x;
    cy = xb->skinPos.y + tmp.y;
    cz = xb->skinPos.z + tmp.z;

    gamex::xQuat tori;
    tori = xb->wori;
    tori.invert();
    tori.mul(ori);
    
  float r; r = 16.0f;
  r = 24.0f;
  r = 8.0f;
  r = na;
 // r = 2.0f;
//  r *= xb->wscale;
  r *= in;

  //why the pectoral muscles are missing from hits?
  // there is no support added for the max skvert
  // argh

  cx=nx; cy=ny; cz=nz; 
  //ok so -- still would need to have a linetest to get accurate results
  // also the bone scales out of the aabb of the monster
//  decMesh.maxVert = 32*3;
  //setting this to 256 crashes the game .. what .. ???
  //decMesh.maxVert = 32*6; //256; //32*6;
  decMesh.maxVert = 128*3;
  decMesh.init();
  decMesh.numVert = makeDecal(cx,cy,cz, r*1.15f, tori, mesh, xs->vecVert, decMesh.vecVert, decMesh.maxVert);
  decMesh.bRigid = xs->bRigid;
 
  //printf("skel decal %d \n", decMesh.numVert);


 //still same problem..
 //seems to be at start of bones
    //ok so the inverse scale was not applied
 //of course the ori needs to be changed to local to skin pose as  well
    //but its seems to do well without that so far
    //nah its only looked ok when it was standing still
     //also using the wrong ori screws up the normal test

 projectDecUv(cx, cy, cz,
        tori.getUpX(),   tori.getUpY(),   tori.getUpZ(),
        tori.getSideX(), tori.getSideY(), tori.getSideZ(),
        r*0.9f, r*0.9f, decMesh.vecVert,  decMesh.numVert);

 decMesh.optMesh();
 makeMesh();

}//gendecal


void xSkelDecal::update(void)
{
  if (wallhit>0){hp -= 0.01f; if(hp<=0.0f){dead=true;return;} }
     
  xActor * a; xSkel * xs; xBone * xb;
     
  a = getAct(ownerid);   if (a==0){dead=true;return;} 
    xs = a->getSkel();  if (xs==0){dead=true; return;}

    xb = xs->getBone(mtag);
    if (xb->wscale.x <=0.0f||xb->wscale.y <=0.0f||xb->wscale.z <=0.0f){dead=true;return;} //limb removed
    //gx,gy,gz used as local pos?


    //todo -- update scale

    gamex::xVec3f tmp;
    tmp.setValue(gx,gy,gz);
    xb->wori.mulVec3(tmp);
      cx = xb->wpos.x + tmp.x;
      cy = xb->wpos.y + tmp.y;
      cz = xb->wpos.z + tmp.z;
      
     //do this in render only 
     // applyDecalSkin(xs, vecVert, numVert);

   //need to transform by invert transmat of bone
   //to get position on skinpose
   //and thus only need to optimise pose for skinpose 
   //of course the scale on skin is 1
   //this can still lead to probs

  //problem is rendering affects the original model
  // update -- using temp vert now

/*
    float in;
      in = 1.0f / xb->wscale;
    tmp.setValue(gx,gy,gz);
//    tmp.setValue(gx*in,gy*in,gz*in);

    xb->skinOri.mulVec3(tmp);
      cx = xb->skinPos.x + tmp.x;
      cy = xb->skinPos.y + tmp.y;
      cz = xb->skinPos.z + tmp.z;
*/
      //how to add scale??
     // cx *= xb->wscale;
    //  cy *= xb->wscale;
   //   cz *= xb->wscale;

      /*
      cx /= xb->wscale;
      cy /= xb->wscale;
      cz /= xb->wscale;
     */
/*
      cx+=a->cx;
      cy+=a->cy;
      cz+=a->cz;
  */
}//think

/*
void drawDecal(float ax, float ay, float az, xMdx4 * mesh)
{
  int i; int num; int f;
  mVertx * v[3]; 
  float d0,d1,d2;
  float r;
  r = 12.0f;
  num =  mesh->numFace*3;
  for (i=0;i<num;i+=3)
  {
    f = mesh->vecIndex[i];    v[0] = &mesh->vecVert[f];
    f = mesh->vecIndex[i+1];  v[1] = &mesh->vecVert[f];
    f = mesh->vecIndex[i+2];  v[2] = &mesh->vecVert[f]; 

  
    //get distance to ax ay az
    d0 = getMag3(v[0]->pos.x-ax, v[0]->pos.y-ay, v[0]->pos.z-az);
    d1 = getMag3(v[1]->pos.x-ax, v[1]->pos.y-ay, v[1]->pos.z-az);
    d2 = getMag3(v[2]->pos.x-ax, v[2]->pos.y-ay, v[2]->pos.z-az);
    if (d0>r&&d1>r&&d2>r) {continue;}
  //  printf("tri %d \n", i); 
    
    glBegin(GL_TRIANGLES);
      glVertex3f(v[0]->pos.x, v[0]->pos.y, v[0]->pos.z);
      glVertex3f(v[1]->pos.x, v[1]->pos.y, v[1]->pos.z);
      glVertex3f(v[2]->pos.x, v[2]->pos.y, v[2]->pos.z);
    glEnd();

  }//nexti
}//drawdecal
*/




//xDynMesh skelDyn(512); //init this way to auto fill indices

void xSkelDecal::render(void)
{ 
  xActor * a; xSkel * xs;
  a = getAct(ownerid);   if (a==0){ return;} 
  if (a->visible == false) { return; }
  
  if (a->rendState == 0) { return; } //was out of frustum or sector

    xs = a->getSkel();  if (xs==0){ return;}

    //either need to rethink how skin is applied
    //or just use rigid always
    //expect for bosses

 //todo -- only do this  if absolutely sure 
//that teh body is finished
  if (a->rendState != 2 || a->rendState != rendState )
  {
    if (decMesh.bRigid)
    { applyDecalSkinRigid(xs, decMesh.vecVert, decMesh.numVert); }
    else {  applyDecalSkin(xs, decMesh.vecVert, decMesh.numVert); }

      int i;    mVertx * mv;      xDecVert * dv;
      mv = mesh.vecVert;
      dv = decMesh.vecVert;
      for (i=0;i<mesh.numVert;i+=1)
      {    mv[i].pos = dv[i].wpos; }
  }//endif

  rendState = a->rendState;

  
    //copy over lightmap info
  rgbax[0] = a->rgbax[0];
  rgbax[1] = a->rgbax[1];
  rgbax[2] = a->rgbax[2];
//   setSkin(0);

 //todo -- use dynamic mesh 
//   setSkin(skin);glColor4f(1,0,1, hp);


  setSkin(skin); glColor4f(rgba[0]*rgbax[0],rgba[1]*rgbax[1],rgba[2]*rgbax[2], hp);
 // setSkin(0); //debug
  drawMesh(&mesh,0,0,0,0,1.0f,0,0);


  /*
  int i; int num; int k;
  xDecVert * xd; mVertx mv[3];

  num = decMesh.numFace * 3;
  skelDyn.reset();
  
  //todo -- dont build a new mesh
  //just update positions
  for (i=0;i<num;i+=3)
  {
    for (k=0;k<3;k+=1)
    {
      xd = &decMesh.vecVert[ decMesh.vecIndex[i+k] ]; 
      mv[k].pos = xd->wpos;
      mv[k].u = xd->u;
      mv[k].v = xd->v;
    }//nextk
    skelDyn.addTri(mv[0],mv[1],mv[2]);
  }//nexti
  */

  /*
  setSkin(0); glColor4f(1,1,1,1);
  for (i=0;i<decMesh.numVert;i+=1)
  {
    xd = &decMesh.vecVert[i];
    xDraw::fillCube3(xd->wpos.x, xd->wpos.y, xd->wpos.z, 5,5,5);  
  }//nexti
  */

  /*
   int i; xDecVert * xd; int k;
   mVertx v0, v1,v2;
   skelDyn.reset();
  for (i=0;i<decMesh.numVert;i+=3)
  {
    //setSkin(8);
     xd = &decMesh.vecVert[i]; 
     v0.pos = xd->wpos;
     v0.u = xd->u;
     v0.v = xd->v;

     xd = &decMesh.vecVert[i+1]; 
     v1.pos = xd->wpos;
     v1.u = xd->u;
     v1.v = xd->v;

     xd = &decMesh.vecVert[i+2]; 
     v2.pos = xd->wpos;
     v2.u = xd->u;
     v2.v = xd->v;

    skelDyn.addTri(v0,v1,v2);
  }//nexti
  */
/*
  setSkin(skin); glColor4f(rgba[0]*rgbax[0],rgba[1]*rgbax[1],rgba[2]*rgbax[2], hp);
 // setSkin(0); //debug
  drawMesh(&skelDyn.mesh,0,0,0,0,1.0f,0,0);


  //dont seem to be accurate anymore??
  if (bDebug && isKeyDown(KEY_G))
  {
  setSkin(0); glColor3f(1,0,0);
     xDraw::drawCube3(cx,cy,cz,1,1,1);
  }//endif
  */
}//render



