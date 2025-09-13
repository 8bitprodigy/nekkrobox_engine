

#pragma once

extern int playerId;



//todo -- why i got two ??
//other one in actor/actlib

xActor * getActLine(gamex::xVec3f * v0, gamex::xVec3f * v1,
 float rad,  int notId, int alsoNotId, int hasFlag, int noTeam, xHitInfo * rh)
 {
   int i; int k; int num; xActor * a;  xColOb * ob;
   xMultiGrid * m;  xCell * c;  xCell ** vcell;
   float x0, x1; float z0, z1; xActor * ret;
   xHitInfo xh; float t;
   
  x0 = v0->x < v1->x ? v0->x : v1->x;     x1 = v0->x > v1->x ? v0->x : v1->x;     
  z0 = v0->z < v1->z ? v0->z : v1->z;     z1 = v0->z > v1->z ? v0->z : v1->z;   
  x0 -= rad; x1 += rad;  z0 -= rad; z1 += rad;
  
   m = &mgrid;
   num = m->rectQuery(x0, z0, x1-x0, z1-z0);
   
   ret = 0; t = 999;
   
   vcell = m->vecCell;
    for (i=0;i<num;i+=1)
    {
      c = vcell[i];
      for (k=0;k<c->numObj;k+=1)
      {
        a = c->vecObj[k];

        if (a->dead) { continue; }
        if (a->id == notId) { continue; }
        if (a->id == alsoNotId) { continue; }
        if ((a->flags & hasFlag) == 0) { continue; }
        if (a->team == noTeam) { continue; }
         
         //check if rectangle of line overlaps AABB
        if (a->cx + a->xrad < x0) { continue; }      if (a->cx - a->xrad > x1) { continue; }
        if (a->cz + a->zrad < z0) { continue; }      if (a->cz - a->zrad > z1) { continue; }
  
        if (a->lineTest(v0->x, v0->y, v0->z,  v1->x, v1->y, v1->z, rad, &xh) == false) { continue; }
    
        if (t < xh.t) { continue; }

          t = xh.t;    ret = a;
          if (rh!=0){ *rh = xh; }
      }//nextk 
    }//nexti
    
    return ret;
 }//getactline 



xActor * getActLineExt(gamex::xVec3f * v0, gamex::xVec3f * v1,
 float rad,  int notId, int alsoNotId , int hasFlag, int noTeam,  float * rt)
{
 xHitInfo xh; float t; xActor * a; xColOb * worldOb;
 //turned off for now (bug with shadows)
 xh.normHack = false; // (hasFlag & FR_MOVER) > 0; 
 worldOb = &wob; t = 999.0f; xh.t = 999.0f;
// worldOb->lineTest(v0, v1, rad, true, 16, xh.normHack ); 
 worldOb->lineTest(v0, v1, rad, true, -1, xh.normHack ); 
 if (worldOb->bHit) { t = worldOb->t;    }
 a = getActLine(v0, v1, rad, notId, alsoNotId, hasFlag, noTeam, &xh);
 if (rt != 0) { *rt = (t>xh.t) ? xh.t : t; }
 if (a!=0 && (t>xh.t)) {  return a; } 
 return 0;
}//getactext




//return true if can see each other
bool rayCast(float ax, float ay, float az, float bx, float by, float bz)
{
  gamex::xVec3f v0, v1;float u;
  v0.setValue(ax,ay,az); v1.setValue(bx,by,bz);
  u = wcol.lineTest(&v0, &v1, 1.0f, true, -1, false);
  return ((u>=0.0f && u <= 1.0f) == false);
}//raycast


//return true if can see each other
//todo -- include movers(?)
bool seeCast(float ax, float ay, float az, float bx, float by, float bz)
{
  gamex::xVec3f v0, v1;float u;
  v0.setValue(ax,ay,az); v1.setValue(bx,by,bz);
//  u = wcol.lineTest(&v0, &v1, 1.0f, true, -1, false);
  u = wcol.lineTest(&v0, &v1, 1.0f, true, SF_NOBUL, false);
  
  if ((u>=0.0f && u <= 1.0f) == false)
  {
    xActor * b;
     b = getActLine(ax,ay,az, bx,by,bz, 2.0f, -1, -1, -1, FR_BLOCKVIEW, 0);
//     if (b!=0) {  printf("%d seecast -- %d  ",gt ,b->id); return false;}
     if (b!=0) {  return false;}

    return true;
  }//endif
  return false;
}//seecast

bool seeCast3(gamex::xVec3f &v0, gamex::xVec3f &v1)
{
  return seeCast(v0.x,v0.y,v0.z,  v1.x,v1.y,v1.z);
}//seecast3

/*
bool hearCast(float ax, float ay, float az, float bx, float by, float bz)
{
  gamex::xVec3f v0, v1;float u;
  v0.setValue(ax,ay,az); v1.setValue(bx,by,bz);
  u = wcol.lineTest(&v0, &v1, 1.0f, true, -1, false);
  if ((u>=0.0f && u <= 1.0f) == false)
  {
    xActor * b;
     b = getActLine(ax,ay,az, bx,by,bz, 2.0f, -1, -1, -1, FR_BLOCKSOUND, 0);
//     if (b!=0) {  printf("%d seecast -- %d  ",gt ,b->id); return false;}
     if (b!=0) {  return false;}

    return true;
  }//endif
  return false;
}//hearcast
*/

gamex::xVec3f mapTest(float ax, float ay, float az, float bx, float by, float bz)
{
   gamex::xVec3f v0, v1;
   v0.setValue(ax,ay,az); v1.setValue(bx,by,bz);
   wob.lineTest(&v0, &v1, 1.0f, true, -1, false);
  if (wob.bHit) { return wob.colPos; }
  return v1;
}//maptest

//hack
static int quickTest_hit_act_id = -1;
gamex::xVec3f quickTest(float ax, float ay, float az, float bx, float by, float bz)
{
  gamex::xVec3f v0, v1;float u;
  v0.setValue(ax,ay,az); v1.setValue(bx,by,bz);
  u = wcol.lineTest(&v0, &v1, 1.0f, true, -1, false);

    xActor * b;
    xHitInfo xh;

     b = getActLine(ax,ay,az, bx,by,bz, 2.0f, playerId, playerId, -1, FR_MOVER, &xh);
     if (b!=0) 
     {  
       if (xh.t < u)
       {
         quickTest_hit_act_id = b->id;
        return xh.hitPos;
       }

     }//endif

  quickTest_hit_act_id = -1;
  if (u>1.0f) { u = 1.0f; }
  if (u<0.0f) { u = 0.0f; }
  v0 = v0 + (v1-v0)*u;
  return v0;
}//quicktest

gamex::xVec3f quickTest3(gamex::xVec3f v0, gamex::xVec3f v1)
{ return quickTest(v0.x,v0.y,v0.z, v1.x,v1.y,v1.z); }




bool wallTest(float ax, float ay, float az, float bx, float by, float bz, float r)
{
  gamex::xVec3f v0, v1;float u;
  v0.setValue(ax,ay,az); v1.setValue(bx,by,bz);
  u = wcol.lineTest(&v0, &v1, r, true, -1, false);
  
  if (u>=0.0f && u <= 1.0f) { return true;}

  xActor * b;
   xHitInfo xh;

     b = getActLine(ax,ay,az, bx,by,bz, r, playerId, playerId, -1, FR_MOVER, &xh);
     if (b!=0) 
     {  
       return true;
      // if (xh.t < u) { return xh.hitPos; }
     }//endif

  return false;
}//wallTest


/*
bool seeCastOld(float ax, float ay, float az, float bx, float by, float bz)
{
  gamex::xVec3f v0, v1;float u;
  v0.setValue(ax,ay,az); v1.setValue(bx,by,bz);
  u = wcol.lineTest(&v0, &v1, 1.0f, true, -1, false);
  return ((u>=0.0f && u <= 1.0f) == false);
}//seecast
*/

static float getMag(float ax, float ay)
{ return sqrtf(ax*ax+ay*ay); }


static gamex::xQuat quatToVec(gamex::xVec3f v1, gamex::xVec3f v2)
{
  float m;  gamex::xQuat q;  gamex::xVec3f w; 
  m = 2.0f + 2.0f * gamex::xVec3f::dot(&v1, &v2);
  m = sqrtf(m<0.0f?-m:m);
  if (m == 0.0f) { return q; }
  w.setCross(v1, v2);
 // printf("m %0.2f qtv %0.2f %0.2f %0.2f  \n", m, w.x, w.y, w.z);
  if (m <= 0.01f)
  { 
    if (  (v1.x < 0.0f ? -v1.x:v1.x) > (v1.z < 0.0f ? -v1.z:v1.z) )
    { w.setValue(-v1.y, v1.x, 0.0f); }  else { w.setValue(0.0f, -v1.z, v1.y); }
    q.w = 0.0f;  q.x = w.x;  q.y = w.y;  q.z = w.z;  
    q.normalise();
    return q;
  }//endif

  w *=  1.0f / m ;
  q.w = 0.5f * m;  q.x = w.x;  q.y = w.y;  q.z = w.z;
  //rem  rq->premul(q);
  return q;
}//quattovec





//replaced bouncemove.h with this 


//todo -- move to some generic lib header (like here)
extern void  getLocalPos(gamex::xVec3f * pos, gamex::xQuat * ori, float scale,
                    float ax, float ay, float az, 
                    float * retx, float *rety, float *retz);
 
//todo -- roll
xActor * addDecal(float ax, float ay, float az,  float bx, float by, float bz, float r, bool perm) 
{
  xActor * a; float t;  xHitInfo xh;
  xColOb * xc; xColOb * worldOb; 
  gamex::xVec3f v0,v1;

    v0.setValue(ax, ay, az);
    v1.setValue(bx, by, bz);
    worldOb = &wob; xc = 0;
    t = 999.0f;

    a = getActLineExt(&v0, &v1, 2.0f, -1,-1, FR_MOVER,-1, 0);

    xActor * b;
    if (a != 0)
    { 
      if (a->hasFlag(FR_NODECAL)){ return 0; }

      xc = a->getColob(); if (xc == 0) { return 0; }
     
      //hack for animdoor
      if (a->getMesh() != 0) 
      { 
       b = new xSticky();
         b->ownerid = a->id;
         b->scale = a->scale;
         b->xrad = r;
         b->na = r;
         if (a->hasFlag(FR_VERTANIM))  { b->flags |= FR_VERTANIM; }
         b->ang = mrand.getRand() * 6.28f;
         b->ori.lookAtXYZ(ax,ay,az,bx,by,bz);
         b->cx = xc->colPos.x;   b->cy = xc->colPos.y;     b->cz = xc->colPos.z;
         b->vx = xc->lastNorm.x; b->vy = xc->lastNorm.y;   b->vz = xc->lastNorm.z;
         b->gx = b->cx - a->cx;
         b->gy = b->cy - a->cy;
         b->gz = b->cz - a->cz;
          getLocalPos(&a->pos, &a->ori, 1.0f, b->cx,b->cy,b->cz, &b->gx, &b->gy, &b->gz);

        addAct(b);
        stickyList.addId(b->id);
       return b;
      }//endif3

      b = new xDecalMover();
        b->cx = xc->colPos.x;   b->cy = xc->colPos.y;     b->cz = xc->colPos.z;
        b->vx = xc->lastNorm.x; b->vy = xc->lastNorm.y;   b->vz = xc->lastNorm.z;
        b->ownerid = a->id;
        b->xrad = r;
        b->ang = mrand.getRand()*6.28f;
       addAct(b);
       if (perm) {  decalList.addId(b->id);}
       else { b->gotHit(0);  }
      return b;    
    }//endif 

    xc = worldOb; 
    if (xc->bHit == false) { return 0; }
    //if (xc->colMesh->lastTri == 0) { return 0; }

    a = new xDecal();
     a->cx = xc->colPos.x;     a->cy = xc->colPos.y;     a->cz = xc->colPos.z;
     a->vx = xc->lastNorm.x;   a->vy = xc->lastNorm.y;   a->vz = xc->lastNorm.z;
     a->ang = mrand.getRand()*6.28f;
     /*
     if (xc->colMesh->lastTri != 0)    
     { 
       xSurf * xs;
       a->wallhit = xc->colMesh->lastTri->grpid; 
       xs = getSurf(a->wallhit);
       if (xs->alpha < 1.0f) { //a->skin = 33;
         a->fireTime = a->wallhit; //limit decal to surface
         if (xc->colMesh->lastTri->spec != 8) { a->asleep=false;  } //non destructable glass
       }//endif2
     }//endif   
     */

     a->xrad = r;
    addAct(a);
     if (perm) {  decalList.addId(a->id); }
     else { a->gotHit(0); }
   return a;
}//adddecal






//todo -- to be part of engine.cpp
bool bounceMove(xActor * a, float rad, int decal=-1)
{
  gamex::xVec3f pn;  gamex::xVec3f p0, p1;
  float dot;
  xColOb * worldOb; worldOb = &wob;

//  p0.setValue(a->cx,a->cy,a->cz);
  p0.setValue(a->cx-a->vx,a->cy-a->vy,a->cz-a->vz);
  //p1.setValue(a->cx+a->vx,a->cy+a->vy,a->cz+a->vz);
  //need to test a longer line than the velocity
  p1.setValue(a->cx+a->vx*3,a->cy+a->vy*3,a->cz+a->vz*3);

  xActor * b; xActor * dc;
  b = getActLineExt(&p0, &p1, rad, a->id, -1, FR_MOVER, -1, 0);
  if (b != 0) { worldOb = b->getColob(); if (worldOb == 0) { worldOb = &wob; } }
 
  a->onMoverId = -1;
  if (b != 0) { a->onMoverId = b->id; }

//  worldOb->lineTest(&p0, &p1, rad, true);
  if (worldOb->bHit)
  {
    /*
    //rem -- only gibs make decals so far.. might as well
    if (decal > 0 && (getMag3(a->vx,a->vy,a->vz) >3.0f) )
    { 
      dc = addDecal(p0.x,p0.y,p0.z, p1.x,p1.y,p1.z, 64.0f, true);
      if (dc != 0) { dc->skin = decal; }
    }//endif2
*/

    dot = a->vx * worldOb->lastNorm.x+  
          a->vy * worldOb->lastNorm.y + 
          a->vz * worldOb->lastNorm.z;
    dot *= -2.0f;
    a->vx += (worldOb->lastNorm.x * dot);
    a->vy += (worldOb->lastNorm.y * dot);
    a->vz += (worldOb->lastNorm.z * dot);        
      //also helps falling through prevention
       a->vx += (worldOb->lastNorm.x *0.1f);
       a->vy += (worldOb->lastNorm.y *0.1f);
       a->vz += (worldOb->lastNorm.z *0.1f);        
    a->wallhit=1;
    a->wallhit |= 128;
    return true;
  }//endif

  a->cx += a->vx;
  a->cy += a->vy;
  a->cz += a->vz;

  return false;
}//bouncemove



//bouncemove with decal
static xActor * gibMove(xActor * a, float rad, int decal=-1)
{
  gamex::xVec3f pn;  gamex::xVec3f p0, p1;
  float dot;
  xColOb * worldOb; worldOb = &wob;

  p0.setValue(a->cx,a->cy,a->cz);
  p1.setValue(a->cx+a->vx,a->cy+a->vy,a->cz+a->vz);

  xActor * b; xActor * dc; dc = 0;
  b = getActLineExt(&p0, &p1, rad, a->id, -1, FR_MOVER, -1,  0);
  if (b != 0) { if (b->hasFlag(FR_MOVER) && b->hasFlag(FR_SHOOTABLE)==false) { b = 0; } }
  if (b != 0) { worldOb = b->getColob();   if (worldOb == 0) { worldOb = &wob;  } }
 
//  worldOb->lineTest(&p0, &p1, rad, true);
  if (worldOb->bHit)
  {
    //rem -- only gibs make decals so far.. might as well
    if (decal > 0 && (getMag3(a->vx,a->vy,a->vz) >3.0f) )
    { 
      dc = addDecal(p0.x,p0.y,p0.z, p1.x+a->vx*8.0f,p1.y+a->vy*8.0f,p1.z+a->vz*8.0f, 32.0f+mrand.getRand()*64.0f, true);
      if (dc != 0) { dc->skin = decal; }
    }//endif2

    dot = a->vx * worldOb->lastNorm.x+  
          a->vy * worldOb->lastNorm.y + 
          a->vz * worldOb->lastNorm.z;
    dot *= -2.0f;
    a->vx += (worldOb->lastNorm.x * dot);
    a->vy += (worldOb->lastNorm.y * dot);
    a->vz += (worldOb->lastNorm.z * dot);        
    a->wallhit=1;
    a->wallhit |= 128;

    return dc;
  }//endif

  //printf("%d %0.2f \n", a->id, a->vy);

 // a->cx += a->vx;  a->cy += a->vy;  a->cz += a->vz;

  return 0;
}//gibmove


