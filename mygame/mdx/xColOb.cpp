#pragma warning (disable : 4786)


#include "xColOb.h"




//todo: i dont remember where i got this from 
inline static float segmentBox(gamex::xVec3f *v0, gamex::xVec3f *v1,  
 gamex::xVec3f *bmin, gamex::xVec3f * bmax, float rad)
    {
      float t0, t1, ty0, ty1, dx;
         
      //start inside?
      if ((v0->x < (bmin->x-rad) || v0->y < (bmin->y-rad) || v0->z < (bmin->z-rad) || 
        v0->x > (bmax->x+rad) || v0->y > (bmax->y+rad) || v0->z > (bmax->z+rad)) == false) { return 0.0f; }


      dx = v1->x - v0->x;    
      if (dx >= 0) { t0 = ((bmin->x-rad)- v0->x) / dx;      t1 = ((bmax->x+rad)-v0->x) / dx; }
      else         { t0 = ((bmax->x + rad) - v0->x) / dx;   t1 = ((bmin->x - rad) - v0->x) / dx;   }
      
      dx = v1->y - v0->y;
      if (dx >= 0) {  ty0 = ((bmin->y-rad) - v0->y) / dx;     ty1 = ((bmax->y+rad) - v0->y) / dx;   }
      else         {  ty0 = ((bmax->y+rad) - v0->y) / dx;     ty1 = ((bmin->y-rad) - v0->y)  / dx;   }
           
      if (t0 > ty1 || ty0 > t1) { return 999.0f; }
      if (ty0 > t0) { t0 = ty0; }    if (ty1 < t1) { t1 = ty1; }
      
      dx = v1->z - v0->z;
      if (dx >= 0) {  ty0 = ((bmin->z-rad)-v0->z) / dx;     ty1 = ((bmax->z+rad)-v0->z) / dx;   }
      else         {  ty0 = ((bmax->z+rad)-v0->z) / dx;  ty1 = ((bmin->z-rad)-v0->z)  / dx;   }
   
      if (t0 > ty1 || ty0 > t1) { return 999.0f; }
      if (ty0 > t0) { t0 = ty0; }    if (ty1 < t1) { t1 = ty1; }

    return t0;
  }//lineTest




//COLOB//
// (collision object)

xColOb::xColOb(void) 
{ 
  colMesh = 0;
  t = 0.0f;
  scale = 1.0f; 
  bHit = false;
  bBack = false;
//  id = -1;
  bTwoSided = false;

  bDeskHack = false;
   
  yaw = 0.0f;
  nyaw = 0.0f;

  ownerid = -13;

  lastSpec = 0;

}//ctor


void 
xColOb::updateMatrix(gamex::xVec3f * pos, gamex::xQuat * ori)
{
  ori->setMatrix(transMat.m);
  transMat.m[12] = pos->x;
  transMat.m[13] = pos->y;
  transMat.m[14] = pos->z;  

  //note -- added for easier drawing
  //but it makes the scale check different than in colmdx
  //update: now useing same in colmdx

  float * m; m = transMat.m;
   m[0] *= scale;    m[1] *= scale;     m[2] *=  scale;        
   m[4] *= scale;    m[5] *= scale;     m[6] *=  scale;
   m[8] *= scale;    m[9] *= scale;     m[10] *= scale;
}//updatemtx

void 
xColOb::getLocalPos(float ax, float ay, float az, gamex::xVec3f * ret)
{
  if (ret == 0){ return;}

  float * raw;   float rx, ry, rz;
  float invscale;

  raw = transMat.m;
  rx = ax - raw[12];  ry = ay - raw[13];  rz = az - raw[14];

  ax = raw[0] * rx + raw[1] * ry + raw[2] * rz;
  ay = raw[4] * rx + raw[5] * ry + raw[6] * rz;
  az = raw[8] * rx + raw[9] * ry + raw[10] * rz;

   invscale = 1.0f / (scale*scale);  
    ax *= invscale;    ay *= invscale;    az *= invscale;

    ret->x = ax;
    ret->y = ay;
    ret->z = az;

}//getlocal


bool 
xColOb::isInBox(float ax, float ay, float az)
{
 float * raw;   float rx, ry, rz;
  float invscale;

  raw = transMat.m;
  rx = ax - raw[12];  ry = ay - raw[13];  rz = az - raw[14];

  ax = raw[0] * rx + raw[1] * ry + raw[2] * rz;
  ay = raw[4] * rx + raw[5] * ry + raw[6] * rz;
  az = raw[8] * rx + raw[9] * ry + raw[10] * rz;

   invscale = 1.0f / (scale*scale);  
    ax *= invscale;    ay *= invscale;    az *= invscale;

    if (ax < min.x) { return false;}
    if (ay < min.y) { return false;}
    if (az < min.z) { return false;}

    if (ax > max.x) { return false;}
    if (ay > max.y) { return false;}
    if (az > max.z) { return false;}


    return true;
}//isinbox


  
float 
xColOb::lineTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad,
                 bool bIgnoreBack, int specIgnore, bool normHack)
{
  static gamex::xVec3f va;
  static gamex::xVec3f vb;
  va = *start;
  vb = *end;

  float * raw;
  float rx, ry, rz;

  //transform line to object coordinates

  raw = transMat.m;
  rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

    va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
        
  rx = vb.x - raw[12];  ry = vb.y - raw[13];  rz = vb.z - raw[14];

    vb.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    vb.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    vb.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

 //naive
  float invscale;
  //  invscale = 1.0f / scale;
  //im not sure why this is the correct one
  //todo -- in colmdx the correct is the previous
  //is something wrong on the colmesh linetest?
  //.. or the xmover fucks up somewhere?
   //.. nah its because its part of the transmat
   //.. and in colmdx its not used for drawing.. 

    invscale = 1.0f / (scale*scale);  
    va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
    vb.x *= invscale;    vb.y *= invscale;    vb.z *= invscale;
     rad/=scale; //rad *= invscale;
   
  bHit = false;

  if (colMesh == 0) { return 999.0f; }
  
  if (bTwoSided) { bIgnoreBack = false; }
  t = colMesh->lineTest(&va, &vb, rad, bIgnoreBack, specIgnore, normHack);


  //hit triangle (hit point is on line)
  if (t >= 0.0f && t <= 1.0f )
  {

    lastSpec = colMesh->lastTri->spec;

    //transform triangle normal by colob normal
    rx = colMesh->lastTri->nx;    ry = colMesh->lastTri->ny;    rz = colMesh->lastTri->nz;  

    //todo -- is this correct?
    //update -- i guess so..
    lastNorm.x = raw[0] * rx + raw[4] * ry + raw[8] * rz;
    lastNorm.y = raw[1] * rx + raw[5] * ry + raw[9] * rz;
    lastNorm.z = raw[2] * rx + raw[6] * ry + raw[10] * rz;

/*
    lastNorm.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    lastNorm.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    lastNorm.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
*/
    //need to renormalise normal
    invscale = 1.0f / scale;
    lastNorm.x *= invscale;
    lastNorm.y *= invscale;
    lastNorm.z *= invscale;


    bHit = true;
    bBack = colMesh->bBackHit;
    //bBack = colMesh->lastTri->bBackHit;
    //if (bBack)    { lastNorm *= -1.0f; printf("lastnorm negged %0.2f %0.2f %0.2f \n", lastNorm.x, lastNorm.y, lastNorm.z);  }

  // if (bIgnoreBack && bBack)
    //  { lastNorm.x *= -1.0f; lastNorm.y *= -1.0f; lastNorm.z *= -1.0f; }

   // if (bBack) { lastNorm.x *= -1.0f; lastNorm.y *= -1.0f; lastNorm.z *= -1.0f; }

    colPos = *start +(*end - *start) * t;
  }//endif 

  return t;
}//linetest

void 
xColOb::getLastTri(xTri * out)
{
  xTri * a; float * raw;  float rx, ry, rz;

  a = colMesh->lastTri;
  if (a==0){return;}

  raw = transMat.m;
  rx = a->x0; ry= a->y0; rz=a->z0;
    out->x0 = raw[0] * rx + raw[4] * ry + raw[8] *  rz + raw[12];
    out->y0 = raw[1] * rx + raw[5] * ry + raw[9] *  rz + raw[13];
    out->z0 = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];

  rx = a->x1; ry= a->y1; rz=a->z1;
    out->x1 = raw[0] * rx + raw[4] * ry + raw[8] *  rz + raw[12];
    out->y1 = raw[1] * rx + raw[5] * ry + raw[9] *  rz + raw[13];
    out->z1 = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];

  rx = a->x2; ry= a->y2; rz=a->z2;
    out->x2 = raw[0] * rx + raw[4] * ry + raw[8] *  rz + raw[12]; 
    out->y2 = raw[1] * rx + raw[5] * ry + raw[9] *  rz + raw[13];
    out->z2 = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];

  //already transformed
  out->nx = lastNorm.x;
  out->ny = lastNorm.y;
  out->nz = lastNorm.z;

}//getlasttri


bool 
xColOb::isInside(gamex::xVec3f & pos)
{
  /*
  //do 2 linetests, if they are both backface then we are inside
  gamex::xVec3f v1;
  v1 = *pos;  v1.z += 9999.0f; //any wacky direction should be ok
  lineTest(pos, &v1, 1, false);
  if (bHit && bBack) 
  { v1 = *pos;  v1.z -= 9999.0f;    lineTest(pos, &v1, 1, false);
    if (bHit && bBack)     {      return true;    }
  }//endif
  */

  //wdhc98_mapvoxhg

  bool hit;
  float ms; 
  gamex::xVec3f v0, v1;
  gamex::xVec3f vt[6];
  int v; int nv;
  ms = 4096.0f;

  vt[0].x = ms;
  vt[1].y = ms;
  vt[2].z = ms;
  vt[3].x = -ms;
  vt[4].y = -ms;
  vt[5].z = -ms;
 
  hit = true;
  nv = 0;

  v0 = pos;

    for (v=0;v<6;v+=1)
    {
     v1 = v0;
     v1 += vt[v];

      t = lineTest(&v0, &v1, 1.0f, false, -1, false);
      if (t < 0.0f || t > 1.0f) { continue; }
      nv += 1;
      if (bBack) { hit = false; break; }
    }//nextv

  //this is only guaranteed in world test
  //if (nv<=0){ hit=false;}

  return (!hit);
}//isinside


//hack
//return true if space is free
//retrun false if its in void (solid materia)
bool 
xColOb::isFreeZoneWorld(gamex::xVec3f & pos)
{

  //wdhc98_mapvoxhg

  bool hit;
  float ms; 
  gamex::xVec3f v0, v1;
  gamex::xVec3f vt[6];
  int v; int nv;
  ms = 4096.0f;

  vt[0].x = ms;
  vt[1].y = ms;
  vt[2].z = ms;
  vt[3].x = -ms;
  vt[4].y = -ms;
  vt[5].z = -ms;
 
  hit = true;
  nv = 0;

  v0 = pos;

    for (v=0;v<6;v+=1)
    {
     v1 = v0;
     v1 += vt[v];

      t = lineTest(&v0, &v1, 1.0f, false, -1, false);
      if (t < 0.0f || t > 1.0f) { continue; }
      nv += 1;
      if (bBack) { hit = false; break; }
    }//nextv

  //this is only guaranteed in world test
  if (nv<=0){ hit=false;}

  return hit;
}//isinside


int 
xColOb::getGroupInDist(gamex::xVec3f * p, float rad, int maxret, int * ret)
{
 static gamex::xVec3f va;
 float * raw; float rx, ry, rz; 
 float invscale;

 va = *p;
  

  //transform point to object coordinates
  raw = transMat.m;
  rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

    va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

    invscale = 1.0f / (scale*scale);
    va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
    rad/=scale; //rad *= invscale;

  if (colMesh == 0) { return false; }

  return colMesh->getGroupInDist(va, rad, maxret, ret);
}//getGroupInDist

bool
xColOb::isClose(float ax, float ay, float az, float r)
{ 
  gamex::xVec3f p;
  p.setValue(ax,ay,az);
  return getClosest(&p, r);

}//getdist


bool 
xColOb::getClosest(gamex::xVec3f * p, float rad)
{
 static gamex::xVec3f va;
 float * raw; float rx, ry, rz; xTri * a;
 float invscale;

 va = *p;

 bHit = false;
  

  //transform point to object coordinates
  raw = transMat.m;
  rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

    va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

  //once again it doesnt work..
  //seems to be the scale again
  //(just scale up meshes on loading instead?)
//seems usual transmat bullshit
//as its part of transmat we need to backscale twice
    invscale = 1.0f / (scale*scale);
    va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
    rad/=scale; //rad *= invscale;


  if (colMesh == 0) { return false; }

     a = colMesh->getClosest(va, rad, &colPos);
     if (a == 0) { return false; }
     //printf(" getclose tri %p \n", a);

   //update: actually, this part works
     rx = colPos.x; ry = colPos.y; rz = colPos.z;
      colPos.x = raw[0] * rx + raw[4] * ry + raw[8] * rz + raw[12];
      colPos.y = raw[1] * rx + raw[5] * ry + raw[9] * rz + raw[13];
      colPos.z = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];

      bHit = true;

  return true;
}//getclose


/*
bool 
xColOb::getClosestXZ(gamex::xVec3f * p, float rad, float dy)
{
 static gamex::xVec3f va;
 float * raw; float rx, ry, rz; xTri * a;
 float invscale;

 va = *p;
  

  //transform point to object coordinates
  raw = transMat.m;
  rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

    va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

  //once again it doesnt work..
  //seems to be the scale again
  //(just scale up meshes on loading instead?)
//seems usual transmat bullshit
//as its part of transmat we need to backscale twice
    invscale = 1.0f / (scale*scale);
    va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
    rad/=scale; //rad *= invscale;


  if (colMesh == 0) { return false; }

     a = colMesh->getClosestXZ(va, rad, &colPos, dy);
     if (a == 0) { return false; }
     //printf(" getclose tri %p \n", a);

   //update: actually, this part works
     rx = colPos.x; ry = colPos.y; rz = colPos.z;
      colPos.x = raw[0] * rx + raw[4] * ry + raw[8] * rz + raw[12];
      colPos.y = raw[1] * rx + raw[5] * ry + raw[9] * rz + raw[13];
      colPos.z = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];

  return true;
}//getclose
*/

void 
xColOb::getDecal(xMdx4 * out, gamex::xVec3f * p, float rad,
                 float yrad, gamex::xVec3f * nrm, int onlyGrp, int noSpecFlag)
{
 static gamex::xVec3f va;
 static xCutMan cman;
 float * raw; float rx, ry, rz; 
 float invscale;

 if (yrad<=0) { yrad=rad; }

 va = *p;
 
  //transform point to object coordinates
    raw = transMat.m;
    rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];
      va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
      va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
      va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

  //todo -- does it need scale transform? 
  invscale = 1.0f / (scale*scale);
  va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
  rad /= scale; //rad *= invscale;
  yrad/=scale;

  //todo -- set y correction from parameter?
  gamex::xVec3f m0,m1; 
  m0 = va; m0 -= rad; m0.y = va.y-yrad;
  m1 = va; m1 += rad; m1.y = va.y+yrad;
  cman.setBox(m0, m1);

//  shadWalk.hit_colob->colMesh->rect.getDecalMesh(&cman, m0,m1, &shadMesh, 0);
 
  int i; int num;
  i = out->drawFace*3;
  colMesh->rect.getDecalMesh(&cman,m0,m1, out, nrm, -1, noSpecFlag);
  num = out->drawFace*3;

  //transform collected tris to world coord
  for (i;i<num;i+=1)
  {
    gamex::xVec3f * vv;
    vv = &(out->vecVert[i].pos);

    rx = vv->x; ry = vv->y; rz = vv->z;
    vv->x = raw[0] * rx + raw[4] * ry + raw[8] * rz + raw[12];
    vv->y = raw[1] * rx + raw[5] * ry + raw[9] * rz + raw[13];
    vv->z = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];

  }//nexti

}//getdecal




//    ob->colMesh->rect.getDecalMesh(&xcut, smin, smax, &shadMesh, &nrm, -1, 0); 
//rem onlygrp not used yet
void 
xColOb::getDecalAdv(xCutMan * xc, xMdx4 * out, 
                    gamex::xVec3f nrm, int onlyGrp, int noSpecFlag)
{
 static gamex::xVec3f va;
 float * raw; float rx, ry, rz; 
 float invscale;

 raw = transMat.m;

 va = nrm;
 rx = va.x;  ry = va.y;  rz = va.z;
    va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
  nrm = va;

 //attempt to transform frustum to object coords
 //note -- cutman planes cannot be used again
 int i;
 for (i=0;i<6;i+=1)
 {
   va =  xc->vecCut[i].pos;

  //transform point to object coordinates
    rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];
      va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
      va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
      va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

  //todo -- does it need scale transform? 
   invscale = 1.0f / (scale*scale);
   va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
   xc->vecCut[i].pos = va;

   va = xc->vecCut[i].norm;
   rx = va.x;  ry = va.y;  rz = va.z;
    va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
    xc->vecCut[i].norm = va;
  
 }//nexti
                
 //recalc aabb of transformed frustum
 gamex::xVec3f smin; gamex::xVec3f smax;
 //f.getMinMax(&smin, &smax);
  smax = -999999.0f;
  smin =  999999.0f;
 for (i=0;i<6;i+=1)
 {
   if (xc->vecCut[i].pos.x < smin.x) { smin.x = xc->vecCut[i].pos.x; }
   if (xc->vecCut[i].pos.y < smin.y) { smin.y = xc->vecCut[i].pos.y; }
   if (xc->vecCut[i].pos.z < smin.z) { smin.z = xc->vecCut[i].pos.z; }
   if (xc->vecCut[i].pos.x > smax.x) { smax.x = xc->vecCut[i].pos.x; }
   if (xc->vecCut[i].pos.y > smax.y) { smax.y = xc->vecCut[i].pos.y; }
   if (xc->vecCut[i].pos.z > smax.z) { smax.z = xc->vecCut[i].pos.z; }  
 }//nexti


 // rad /= scale; //rad *= invscale;
//  yrad/=scale;

  //todo -- set y correction from parameter?
  /*
  gamex::xVec3f m0,m1; 
  m0 = va; m0 -= rad; m0.y = va.y-yrad;
  m1 = va; m1 += rad; m1.y = va.y+yrad;
  cman.setBox(m0, m1);
*/

//  shadWalk.hit_colob->colMesh->rect.getDecalMesh(&cman, m0,m1, &shadMesh, 0);
 
  int num;
  i = out->drawFace*3;
  colMesh->rect.getDecalMesh(xc,smin,smax, out, &nrm, -1, noSpecFlag);
  num = out->drawFace*3;

  //transform collected tris to world coord
  for (i;i<num;i+=1)
  {
    gamex::xVec3f * vv;
    vv = &(out->vecVert[i].pos);

    rx = vv->x; ry = vv->y; rz = vv->z;
    vv->x = raw[0] * rx + raw[4] * ry + raw[8] * rz + raw[12];
    vv->y = raw[1] * rx + raw[5] * ry + raw[9] * rz + raw[13];
    vv->z = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];

  }//nexti

}//decaladv



//ymode 0  -- only ignore push on rails
//ymode 1  -- dont autocrouch (y- ignored)
//ymode 2  -- cylinder (xz only)
//ymode 3  -- dont push on rails either 

//ceilmode 0  -- ceiling is a slope  (sphere move)
//ceilmode 1  -- hit head on ceiling and fall (fps move)

bool 
xColOb::closeMoveAdv(gamex::xVec3f*p, float rad, float adot, int ymode, int ceilmode, float *vx, float * vy, float * vz)
{
 static gamex::xVec3f va;
 float * raw; float rx, ry, rz;// xTri * a;
 float invscale;
 float tx, ty, tz;
 gamex::xVec3f vel; //untransformed velocity

 if (colMesh == 0) { return false; }

 va = *p;
 tx = *vx; ty = *vy; tz = *vz;

 vel.setValue(tx,ty,tz);
  

  //transform point to object coordinates
  raw = transMat.m;
  rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

    va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

  //transform velocity by rotation only 
    rx=tx; ry=ty; rz=tz;
    tx = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    ty = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    tz = raw[8] * rx + raw[9] * ry + raw[10] * rz;
    
    invscale = 1.0f / (scale*scale);
    va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
    rad/=scale; //rad *= invscale;

   
   bool ret; 
   ret = colMesh->rect.closeMoveAdv(va, transMat.m, vel, rad, adot,
     bTwoSided==false, ymode, ceilmode, &tx, &ty, &tz);
  
    if (ret)
    {
      *vx = raw[0] * tx + raw[4] * ty + raw[8] * tz;
      *vy = raw[1] * tx + raw[5] * ty + raw[9] * tz;
      *vz = raw[2] * tx + raw[6] * ty + raw[10] * tz;

      if ( colMesh->rect.lastTri != 0)
      { 
        
        lastSpec = colMesh->rect.lastTri->spec;
            
        rx = colMesh->rect.lastTri->nx;  
        ry = colMesh->rect.lastTri->ny; 
        rz = colMesh->rect.lastTri->nz;  

          lastNorm.x = raw[0] * rx + raw[4] * ry + raw[8] * rz;
          lastNorm.y = raw[1] * rx + raw[5] * ry + raw[9] * rz;
          lastNorm.z = raw[2] * rx + raw[6] * ry + raw[10] * rz;
      }//endif3

       //seems to fix some errors
      //but also adds some extra boost
      //i guess it doesnt agree with negative values due to floor?
      //int seem to fixed that but only fix with 10 0.1
      //use a min max approach?
      //push back but dont let go out of min max?
      //but need to take direction into account for that..

      /*
      tx = *vx; ty = *vy; tz = *vz;
      printf("bf [%0.4f][%0.4f][%0.4f] \n",tx,ty,tz);
      tx = float(int(tx*10.0f))*0.1f;
      ty = float(int(ty*10.0f))*0.1f;
      tz = float(int(tz*10.0f))*0.1f;
      printf("af [%0.4f][%0.4f][%0.4f] \n",tx,ty,tz);
      *vx=tx;      *vy=ty;      *vz=tz;
     */
    }//endif 

  return ret;
}//closemove



bool 
xColOb::closeMove(gamex::xVec3f*p, float rad, float adot, float * vx, float * vy, float * vz)
{
 static gamex::xVec3f va;
 float * raw; float rx, ry, rz;// xTri * a;
 float invscale;
 float tx, ty, tz;
 
 if (colMesh == 0) { return false; }

 va = *p;
 tx = *vx; ty = *vy; tz = *vz;
  

  //transform point to object coordinates
  raw = transMat.m;
  rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

    va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

  //transform velocity by rotation only 
    rx=tx; ry=ty; rz=tz;
    tx = raw[0] * rx + raw[1] * ry + raw[2] * rz;
    ty = raw[4] * rx + raw[5] * ry + raw[6] * rz;
    tz = raw[8] * rx + raw[9] * ry + raw[10] * rz;
    
    invscale = 1.0f / (scale*scale);
    va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
    rad/=scale; //rad *= invscale;

   
   bool ret; 
   ret = colMesh->rect.closeMove(va, rad, adot, bTwoSided==false, &tx, &ty, &tz);
  
    if (ret)
    {
      *vx = raw[0] * tx + raw[4] * ty + raw[8] * tz;
      *vy = raw[1] * tx + raw[5] * ty + raw[9] * tz;
      *vz = raw[2] * tx + raw[6] * ty + raw[10] * tz;

      if ( colMesh->rect.lastTri != 0)
      { lastSpec = colMesh->rect.lastTri->spec; }
    }//endif 

  return ret;
}//closemove



  float 
  xColOb::lineBoxTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad)
  {
    static gamex::xVec3f va;
    static gamex::xVec3f vb;
      va = *start;
      vb = *end;

      float * raw;
      float rx, ry, rz;

      //transform line to object coordinates

      raw = transMat.m;
      rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

        va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
            
      rx = vb.x - raw[12];  ry = vb.y - raw[13];  rz = vb.z - raw[14];

        vb.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        vb.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        vb.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

     //naive
      float invscale;
        invscale = 1.0f / (scale*scale);  
        va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
        vb.x *= invscale;    vb.y *= invscale;    vb.z *= invscale;
         rad/=scale; //rad *= invscale;
       
      bHit = false;
   
      t =  segmentBox(&va, &vb, &min, &max, rad);
   
      //hit box (hit point is on line)
      if (t >= 0.0f && t <= 1.0f )
      {

        //todo -- in this case lastnorm is end-start normalised
        lastNorm.x = 0.0f;      lastNorm.y = 0.0f;      lastNorm.z = 0.0f;
     
        bHit = true;
        bBack = false;

        colPos = *start +(*end - *start) * t;
      }//endif 

    return t;
  }//linebox 
