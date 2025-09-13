#pragma warning (disable : 4786)


#include "xColMesh.h"
#include "../../gamex/xGLCommon.h"

#include <math.h>

#include <set>




static bool lastTriBackHit = false;

xColMesh::xColMesh(void)
  {
    lastTri = 0;
    bBackHit = false;
  }//ctor

xColMesh::~xColMesh(void)
  { clear(); }

void 
xColMesh::clear(void)
  {
    int i; int num; xTri * a; num =vecTri.size();
    for(i=0;i<num;i+=1)  { a = vecTri[i]; delete a;}
    vecTri.clear();
    rect.clear();
  }//clear




float 
xColMesh::lineTest(gamex::xVec3f * start, gamex::xVec3f  * end, 
                   float rad, bool bIgnoreBack, int specIgnore,
                   bool normHack)
  {
    float ret;
      ret = rect.lineTestXZ(start, end, rad, bIgnoreBack, specIgnore, normHack);
      lastTri = rect.lastTri;
      bBackHit = rect.bBackHit;
    return ret;
  }//linetest
  


void 
xColMesh::uvRender(void)
{
  xTri * a;    
  tdVecTri ::iterator it;
  for (it = vecTri.begin(); it != vecTri.end(); it++)
  {
    glBegin(GL_TRIANGLES);
      a = (*it);
      glVertex2f(a->u0, a->v0);
      glVertex2f(a->u1, a->v1);
      glVertex2f(a->u2, a->v2);
    glEnd();
  }//nextit
}//uvrender


//note: only meant for debugging
void 
xColMesh::render(void)
  {
    xTri * a;
    tdVecTri ::iterator it;
    for (it = vecTri.begin(); it != vecTri.end(); it++)
    {
      glBegin(GL_TRIANGLES);
        a = (*it);
        glTexCoord2f(a->u0, a->v0);  glVertex3f(a->x0, a->y0, a->z0);
        glTexCoord2f(a->u1, a->v1);  glVertex3f(a->x1, a->y1, a->z1);
        glTexCoord2f(a->u2, a->v2);  glVertex3f(a->x2, a->y2, a->z2);
      glEnd();
    }//nextit
  }//render

void 
xColMesh::renderNormCol(void)
  {
    xTri * a;
    tdVecTri ::iterator it;
    for (it = vecTri.begin(); it != vecTri.end(); it++)
    {
      glBegin(GL_TRIANGLES);
        a = (*it);
        //glColor3f((a->nx*0.25f+0.15f), (a->ny*0.25f+0.15f), (a->nz*0.5f+0.25f));
        glColor3f(0.1f+(a->nx*0.25f+(a->nx != 0.0f ? 0.25f : 0.0f))+0.1f, (a->ny*0.25f+(a->ny != 0.0f ? 0.25f : 0.0f)), 0.1f+0.1f+a->ny*0.1f+(a->nz*0.25f+(a->nz != 0.0f ? 0.25f : 0.0f)));

        
//glColor3f(a->nx, a->ny, a->nz);
        glVertex3f(a->x0, a->y0, a->z0);
//glColor3f(a->ny, a->nz, a->nx);
        glVertex3f(a->x1, a->y1, a->z1);
//glColor3f(a->nz, a->nx, a->ny);
        glVertex3f(a->x2, a->y2, a->z2);

      glEnd();
    }//nextit
  }//rendernorm



//todo -- paremeter -- which uv use?
// special id to use?
void 
xColMesh::addMesh(xMdx4 * mdx, int spec, int grpId, int start, int end)
  {
    int * vecIndex;    mVertx * vecVert;    int num, i, t;    xTri * a;
    bool b;    int numLeft;

    vecTri.reserve(mdx->drawFace);
    
    num = mdx->drawFace * 3;

    start *= 3;
    if (end > 0) { end*=3; if (end>num){end=num; } num=end; }

    vecIndex = mdx->vecIndex;    vecVert = mdx->vecVert;
    numLeft = 0;    

    t = 0;
    for (i = start; i < num; i+= 3)
    {
      //if (i >= 130050*3){  printf("adding tri %d \n", i/3);  }
  
      a = new xTri();
      vecTri.push_back(a);
        a->setValue(&(vecVert[vecIndex[i]].pos),&(vecVert[vecIndex[i+1]].pos),&(vecVert[vecIndex[i+2]].pos));
        a->calcNormal();

        //new -- uv coordinates
          a->u0 = vecVert[vecIndex[i]].u2;
          a->v0 = vecVert[vecIndex[i]].v2;
          a->u1 = vecVert[vecIndex[i+1]].u2;
          a->v1 = vecVert[vecIndex[i+1]].v2;
          a->u2 = vecVert[vecIndex[i+2]].u2;
          a->v2 = vecVert[vecIndex[i+2]].v2;

        //new2 -- material id and special tag
          a->grpid = grpId;
          a->spec = spec;

        b = rect.addTriXZ(a);

        if (b == false) { numLeft += 1; }
    }//nexti

    if (numLeft > 0) { printf("xColMesh:: warning  triangles were left out  %d  \n", numLeft); }
  }//initmesh



void 
xColMesh::setGrp(int start, int num, int grp)
{
  int i;
  for (i=0; i < num; i+=1)
  {    vecTri[start+i]->grpid = grp;  }
}//setgrp


void 
xColMesh::setSpec(int start, int num, int spec)
{
  int i;
  for (i=0; i < num; i+=1)
  {    vecTri[start+i]->spec = spec;  }
}//setgrp


static void swapNum(float &ax, float &bx)
{ float tx; tx = ax; ax=bx; bx=tx; }

void
xColMesh::makeTwoSided(int start, int num)
{

  int i; xTri * a; xTri * b;
  for (i=0; i < num; i+=1)
  { 
     a = vecTri[start+i];
     b = new xTri();
     *b = *a;
      b->nx *= -1.0f;
      b->ny *= -1.0f;
      b->nz *= -1.0f;
      //switch vertices too?

      swapNum(b->x1, b->x2);
      swapNum(b->y1, b->y2);
      swapNum(b->z1, b->z2);
      swapNum(b->u1, b->u2);
      swapNum(b->v1, b->v2);

     vecTri.push_back(b);  
     rect.addTriXZ(b);
  }//endif

}//maketwo


void
xColMesh::initRect(float ax, float ay, float aw, float ah, float cw, float ch)
  {
    clear();

   // rect.cw=128.0f; rect.ch=128.0f;
    rect.cw = cw; rect.ch = ch;
    rect.initQuad(ax,ay,aw,ah);
    
  }//initrect



//todo -- replace innards with an initrect-addmesh combo 
void 
xColMesh::initMesh(xMdx4 * mdx, int spec, int grpId)
  {
    //make grid bigger
    float w; w = 8.0f; 
    w = 32.0f;

    clear();
    initRect(mdx->min.x-w, mdx->min.z-w, 
      (mdx->max.x - mdx->min.x) + w*2.0f, (mdx->max.z - mdx->min.z) + w*2.0f,
      128.0f, 128.0f);

    addMesh(mdx, spec, grpId);
  }//initmesh





xColRect::xColRect(void)
  {
    lastTri = 0;
    bBackHit = false;
    curTest=  1;
    cx = 0.0f; cy = 0.0f;   
    cw = 256.0f; ch = 256.0f;
    mw = 0; mh = 0;
    vecNode = 0;
  topNode = 0;
  }//ctor

xColRect::~xColRect(void)
  {
    clear();
  }//dtor


void 
xColRect::clear(void)
  {
    if (vecNode != 0) { delete [] vecNode; } vecNode = 0;
  if (topNode != 0) { delete [] topNode; } topNode = 0;
    mw = 0; mh = 0;    curTest = 1;    lastTri = 0;
  }//clear


void 
xColRect::initQuad(float ax, float ay, float aw, float ah)
{
  clear();

  mw = (int) floorf(aw/cw) + 1;
  mh = (int) floorf(ah/ch) + 1;
  cx = ax; cy = ay;
  
  int num; 
  num = mw * mh;  if (num < 1) { num = 1; }
  vecNode = new xQuadNode[num];  
  topNode = new xQuadNode[num];  
}//initquad

/*
void 
xColRect::bakeQuad(void)
{
  int i; int num;
  xQuadNode * xq;
  num = mw * mh;
  for (i=0;i<num;i+=1)
  {
    xq = &vecNode[i];
    xq->numTri = xq->vecTri.size();

    if (xq->numTri > 0)
    {
      xq->vtri = new xTri * [xq->numTri];
      int k;
      for (k=0;k<xq->numTri;k+=1)
      {
        xq->vtri[k] = xq->vecTri[k];
      }//nextk
    }//endif

  }//nexti
}//bakequad
*/

inline static float mathMin3(float ax, float ay, float az)
{  ax = (ax < ay) ? ax : ay;  return (ax < az) ? ax : az;  }

inline static float mathMax3(float ax, float ay, float az)
{  ax = (ax > ay) ? ax : ay;  return (ax > az) ? ax : az;  }

bool 
xColRect::addTriXZ(xTri * a)
{
  int sx, sy, ex, ey;  int i, k, yt;
  float ax, az, bx, bz; float ay, by;
  xQuadNode * m; xQuadNode * top;
  
    ax = mathMin3(a->x0, a->x1, a->x2);
    az = mathMin3(a->z0, a->z1, a->z2);
    bx = mathMax3(a->x0, a->x1, a->x2);
    bz = mathMax3(a->z0, a->z1, a->z2);
       
    sx = (int) floorf((ax-cx)/cw);         sy = (int) floorf((az-cy)/ch);
    ex = (int) floorf((bx-cx)/cw)+1;       ey = (int) floorf((bz-cy)/ch)+1;
    if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}
    if (ex < 0) { return false; } if (ey < 0) { return false; }
    if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}
    if (sx > mw) { return false; } if (sy > mh) { return false; }
      
    ay = mathMin3(a->y0, a->y1, a->y2);
    by = mathMax3(a->y0, a->y1, a->y2);


    for (i = sy; i < ey; i+=1)
    { yt = i*mw;
       for (k = sx; k < ex; k+=1)
       {
         /*
           m = &(vecNode[yt+k]);
           m->addTri(a);

           if (m->miny > ay) { m->miny = ay; }
           if (m->maxy < by) { m->maxy = by; }
           //m->vecTri.push_back(a);
        */

         //see   pwzz15_rectheight

           m = &(vecNode[yt+k]);
           top = &(topNode[yt+k]);

           //bottom empty
           //if (m->maxy < m->miny)
           if (m->numTri <= 0)
           { 
             m->addTri(a);
              if (m->miny > ay) { m->miny = ay; }
              if (m->maxy < by) { m->maxy = by; }
             continue;
           }//endif

           //overlap bottom
            if ((ay> m->maxy || by < m->miny) == false)
            {
              m->addTri(a);
               if (m->miny > ay) { m->miny = ay; }
               if (m->maxy < by) { m->maxy = by; }
              continue;        
            }//endif

            //close to bottom
             if (abs(by - m->miny) < 128.0f)
             {
                m->addTri(a);
               if (m->miny > ay) { m->miny = ay; }
               if (m->maxy < by) { m->maxy = by; }
              continue;        
            }//endif

             //top empty
            //if (top->maxy < top->miny)
            if (top->numTri <= 0)
            {
               top->addTri(a);
               if (top->miny > ay) { top->miny = ay; }
               if (top->maxy < by) { top->maxy = by; }
              continue;
            }//endif

            //overlap top
              if ((ay > top->maxy || by < top->miny) == false)
              {
                 top->addTri(a);
                 if (top->miny > ay) { top->miny = ay; }
                 if (top->maxy < by) { top->maxy = by; }
                continue;        
              }//endif

        
            //closer to bottom or top?
              if (abs(by - m->miny) < abs(ay - top->maxy))
              {
               m->addTri(a);
               if (m->miny > ay) { m->miny = ay; }
               if (m->maxy < by) { m->maxy = by; }
                continue;
              }
            //  else

            
           top->addTri(a);
             if (top->miny > ay) { top->miny = ay; }
             if (top->maxy < by) { top->maxy = by; }



       }//nextk
    }//nexti
    
  return true;
}//addtrixz




float 
xColRect::lineTestXZ(gamex::xVec3f * start, gamex::xVec3f * end,
                     float rad, bool bIgnoreBack, int specIgnore, bool normHack)
{

  int sx, sy, ex, ey;  int i, k, yt;
  int w; int nw;  xQuadNode * m; 
  float ax, az, bx, bz; int vox;
  xTri * a; float t;  float u;
  xTri temp;
  
  ax = start->x < end->x ? start->x : end->x;      az = start->z < end->z ? start->z : end->z;
  bx = start->x > end->x ? start->x : end->x;      bz = start->z > end->z ? start->z : end->z;

//hold on.. shouldnt this use rad as well? (yup and it fixes the bugs)
  ax -= rad; az -= rad;  bx += rad; bz += rad;

  curTest += 1;
  u = 999.0f;   
  lastTri = 0;

   
  //todo -- short rays should stay in single cell
  //(how to eliminate the +1 part)
  // some guidelines 
    // http://www.cbloom.com/3d/techdocs/grid_sort_raycasts.txt

  //todo -- see   pwzz18  on changes

  sx = (int) floorf((ax-cx)/cw);      sy = (int) floorf((az-cy)/ch);
  ex = (int) floorf((bx-cx)/cw)+1;    ey = (int) floorf((bz-cy)/ch)+1;
      
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}
  if (ex < 0) {return 999.0f;} if (ey < 0) {return 999.0f;}
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}
  if (sx > mw) {return 999.0f;} if (sy > mh) { return 999.0f;}

 // printf("linetestxz reach %d %d  %d %d   %d %d \n",sx,sy,ex,ey, ex-sx,ey-sy); 

  float dx, dz, adx, adz; float x0x1, z0z1;
  float wx, wz;  float mx, mz;
  float dy, ady, y0y1, my;
  dx = end->x - start->x; dz = end->z - start->z;
  adx = (dx < 0 ? -dx:dx);  adz = (dz < 0 ? -dz : dz);
  wx = cw + rad + rad;   wz = ch + rad + rad;
  x0x1 = start->x+end->x; z0z1 = start->z+end->z;  

  dy = end->y - start->y;
  ady = (dy < 0 ? -dy : dy);
  y0y1 = start->y + end->y;  


  for (i = sy; i < ey; i+=1)
  { yt = i*mw;
     for (k = sx; k < ex; k+=1)
     {
       //rectangle test with line (instead of dda)
        mx = cx + (k * cw);  mx = x0x1 - (mx-rad) - (mx + cw+rad);  if ((mx<0?-mx:mx) > wx + adx) {  continue; }
        mz = cy + (i * ch);  mz = z0z1 - (mz-rad) - (mz + ch+rad);  if ((mz<0?-mz:mz) > wz + adz) {  continue; }  
        t = mx*dz-mz*dx; if (t < 0) { t = -t; } //t is reused to get abs value
        if (t > (wx * (adx+0.00001f)+wz*(adz+0.00001f)) ) {  continue; }  


      for (vox=0;vox<2;vox+=1)
      {
        if (vox == 0) { m = &(vecNode[yt+k]); }
        else { m = &(topNode[yt+k]);  }

         nw = m->numTri;
        if (nw<=0) { continue; }

       //seems to work.. but im not sure

       //test with the new y axis of the grid
         my = m->miny;
         my = y0y1 - (my-rad) - (my + (m->maxy-m->miny)+rad);
         if ((my<0?-my:my) > ((m->maxy-m->miny)+rad+rad) + ady) {  continue; }  

       for (w=0;w<nw;w+=1)
       {

        a = m->vecTri[w];

        if (a->test == curTest) { continue; } //dont test tri twice
            a->test = curTest;

        if (a->spec == -1) { continue; } //ignore this tri
        if (specIgnore >0 && ((a->spec & specIgnore)>0)) { continue; } //hack -- ignore this spec

           
        
      // t = a->lineTest(start->x, start->y, start->z, end->x, end->y, end->z, rad);

        //update: this doesnt go well with 2 sided meshes..

            //to fix the plane hit problem --
            //cheat and push the triangle along its normal closer
            //rad = 1.0f; //debug 
            //causes bug for bullets to push the tri forward
            //as it pushes the plane distance as well

            lastTriBackHit = false;

           if (normHack)
           {
              temp.nx = a->nx;
              temp.ny = a->ny;
              temp.nz = a->nz;
              temp.x0 = a->x0 + a->nx*rad;
              temp.y0 = a->y0 + a->ny*rad;
              temp.z0 = a->z0 + a->nz*rad;
              temp.x1 = a->x1 + a->nx*rad;
              temp.y1 = a->y1 + a->ny*rad;
              temp.z1 = a->z1 + a->nz*rad;
              temp.x2 = a->x2 + a->nx*rad;
              temp.y2 = a->y2 + a->ny*rad;
              temp.z2 = a->z2 + a->nz*rad;
            t = temp.lineTest(start->x, start->y, start->z, end->x, end->y, end->z, rad, bIgnoreBack);

            if (t<0.0f || t >= 1.0f)
            {  t = a->lineTest(start->x, start->y, start->z, end->x, end->y, end->z, rad, bIgnoreBack);  }

           }
           else 
           {
             t = a->lineTest(start->x, start->y, start->z, end->x, end->y, end->z, rad, bIgnoreBack);           
           }//endif
            //  t = temp.lineTest(start->x, start->y, start->z, end->x, end->y, end->z, rad, ((a->spec&1)>0)? false: bIgnoreBack);
            //a->bBackHit = lastTriBackHit; //temp.bBackHit;

          //for large radius test 2x (extending the normals causes bugs)
         // if ((t<0.0f || t >= 1.0f) && rad >= 4.0f)
          //  { t = a->lineTest(start->x, start->y, start->z, end->x, end->y, end->z, 1.0f, bIgnoreBack); }
           // { t = a->lineTest(start->x, start->y, start->z, end->x, end->y, end->z, rad, ((a->spec&1)>0)? false: bIgnoreBack); }
        

        if (t == 999.0f) { continue; } //didnt hit
       // if (a->bBackHit && bIgnoreBack) { continue; } 
        if (t < u) { u = t; lastTri = a; bBackHit = lastTriBackHit; } //check if closest
       }//nextw
  }//nextvox
     }//nextk
  }//nexti
      
  return u;
}//linetest




xTri::xTri(void)
  {
    test = 1;
    spec = 0; grpid = 0;
    //bBackHit = false;

  }//ctor


void 
xTri::setValue(gamex::xVec3f * a, gamex::xVec3f * b, gamex::xVec3f * c)
  {
    x0 = a->x;       y0 = a->y;      z0 = a->z;
    x1 = b->x;       y1 = b->y;      z1 = b->z;
    x2 = c->x;       y2 = c->y;      z2 = c->z;
  }//setvalue

  
void 
xTri::setValue2(mVertx * a, mVertx * b, mVertx * c)
  {
    x0 = a->pos.x;       y0 = a->pos.y;      z0 = a->pos.z;
    u0 = a->u; v0 = a->v;

    x1 = b->pos.x;       y1 = b->pos.y;      z1 = b->pos.z;
    u1 = b->u; v1 = b->v;

    x2 = c->pos.x;       y2 = c->pos.y;      z2 = c->pos.z;
    u2 = c->u; v2 = c->v;
  }//setvalue2


void 
xTri::calcNormal(void)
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
xTri::lineTest(float ax, float ay, float az,  
               float bx, float by, float bz, float rad, bool bIgnoreBack)
      {
        float vx, vy, vz; float rx, ry, rz;
        float u;  float kx, ky, kz;  float dist;

        vx = bx - ax;         vy = by - ay;         vz = bz - az;
        rx = x0 - ax;         ry = y0 - ay;         rz = z0 - az;

        //todo -- is there a normal test?
        //aka ignore triangle that is backfacing


        //i guess this is the normal test but only seem to test if line is parralel
        u = (nx*rx + ny*ry +nz*rz);
    
        if (u == 0.0f) { return 999.0f; } //also check collision with backface
        //if (u > 0.0f) { return 999.0f; } 
        if (bIgnoreBack && (u>0.0f)) { return 999.0f; }
        lastTriBackHit = (u > 0.0f);  //hit backface

        u /= (nx*vx+ny*vy+nz*vz);

        if (u < 0.0f || u > 1.0f) { return 999.0f; }
       

        kx = ax + (bx-ax) * u;
        ky = ay + (by-ay) * u;
        kz = az + (bz-az) * u;
   
        dist = getDist(kx, ky, kz, 0);

        if(dist <= 1.0f) { return u; }
       // if (dist > 3) {return 999.0f;}
        //return u;

        if (dist > (rad * rad)) { return 999.0f; }
 
        return u;
      }//linetest




float 
xTri::getDist(float wx, float wy, float wz, gamex::xVec3f * ret)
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
}//isinside


void 
xTri::getBary(gamex::xVec3f p, float * ret_u, float * ret_v)
{
  gamex::xVec3f e0, e1, e2;
  float dot00, dot01, dot02, dot11, dot12;
  float invDenom;

  e0.setValue(x2-x0, y2-y0, z2-z0);
  e1.setValue(x1-x0, y1-y0, z1-z0);
  e2.setValue(p.x-x0, p.y-y0, p.z-z0);

  dot00 = gamex::xVec3f::dot(&e0, &e0);
  dot01 = gamex::xVec3f::dot(&e0, &e1);
  dot02 = gamex::xVec3f::dot(&e0, &e2);
  dot11 = gamex::xVec3f::dot(&e1, &e1);
  dot12 = gamex::xVec3f::dot(&e1, &e2);
 
  invDenom = 1.0f / (dot00 * dot11 - dot01 * dot01);
  *ret_u = (dot11 * dot02 - dot01 * dot12) * invDenom;
  *ret_v = (dot00 * dot12 - dot01 * dot02) * invDenom;
  //bw = 1.0f - (bu + bv);   

}//getbary



void
xTri::getUv(gamex::xVec3f p, float * ret_u, float * ret_v)
{

 // http://web.archive.org/web/20090609111431/http://www.crackthecode.us/barycentric/barycentric_coordinates.htm
 // http://www.blackpawn.com/texts/pointinpoly/default.html

  gamex::xVec3f e0, e1, e2;
  float dot00, dot01, dot02, dot11, dot12;
  float bu, bv, bw;
  float invDenom;

  e0.setValue(x2-x0, y2-y0, z2-z0);
  e1.setValue(x1-x0, y1-y0, z1-z0);
  e2.setValue(p.x-x0, p.y-y0, p.z-z0);

  dot00 = gamex::xVec3f::dot(&e0, &e0);
  dot01 = gamex::xVec3f::dot(&e0, &e1);
  dot02 = gamex::xVec3f::dot(&e0, &e2);
  dot11 = gamex::xVec3f::dot(&e1, &e1);
  dot12 = gamex::xVec3f::dot(&e1, &e2);
 
  invDenom = 1.0f / (dot00 * dot11 - dot01 * dot01);
  bu = (dot11 * dot02 - dot01 * dot12) * invDenom;
  bv = (dot00 * dot12 - dot01 * dot02) * invDenom;
  bw = 1.0f - (bu + bv);   


  //make sure the edge operation matches 
  // e0.setValue(x2-x0, y2-y0, z2-z0);
  // e1.setValue(x1-x0, y1-y0, z1-z0);
  //and thats it

  *ret_u = u0 + (u2-u0)*bu + (u1-u0) * bv;
  *ret_v = v0 + (v2-v0)*bu + (v1-v0) * bv;


}//getuv






/////////////////////
//DECALS
/////////////////////

int
xCutter::cutTri(xTri * tri)
{
  static gamex::xVec3f vecOut[4];
  static gamex::xVec3f vecUv[4];
  static gamex::xVec3f vert[3];
  static gamex::xVec3f uv[3];

  int it, i;
  float ad, bd, cd;
  float t;
  float da, ds;
  gamex::xVec3f * va;
  gamex::xVec3f * vs;
  gamex::xVec3f * ua;
  gamex::xVec3f * ub;
     
      //test all 3 points against plane
        ad = (tri->x0 - pos.x) * norm.x +  (tri->y0 - pos.y) * norm.y +(tri->z0 - pos.z) * norm.z;
        bd = (tri->x1 - pos.x) * norm.x +  (tri->y1 - pos.y) * norm.y +(tri->z1 - pos.z) * norm.z;
        cd = (tri->x2 - pos.x) * norm.x +  (tri->y2 - pos.y) * norm.y +(tri->z2 - pos.z) * norm.z;
      
        if (ad >= 0 && bd >= 0 && cd >= 0) { return 0; } //front of plane
        if (ad < 0 && bd < 0 && cd < 0) { return -1; } //behind plane
      
    
      it = 0;	 


      
    //based on somewhat
	  //http://code.google.com/p/papervision3d/source/browse/trunk/as3/trunk/src/org/papervision3d/core/math/util/TriangleUtil.as
	  
	  //problem is that for multiple cuts there seems to be an uv error (?)


    vert[0].setValue(tri->x0, tri->y0, tri->z0);
    vert[1].setValue(tri->x1, tri->y1, tri->z1);
    vert[2].setValue(tri->x2, tri->y2, tri->z2);

    uv[0].setValue(tri->u0, tri->v0, 0);
    uv[1].setValue(tri->u1, tri->v1, 0);
    uv[2].setValue(tri->u2, tri->v2, 0);


    
    for (i = 0; i < 3; i++)
    {
        if (i == 0) 
        { va = &vert[0]; vs = &vert[2]; da = ad; ds = cd; ua = &uv[0]; ub = &uv[2]; }
        else if (i == 1)
        { va = &vert[1]; vs = &vert[0]; da = bd; ds = ad; ua = &uv[1]; ub = &uv[0]; }
        else
        { va = &vert[2]; vs = &vert[1]; da = cd; ds = bd; ua = &uv[2]; ub = &uv[1]; }
  
        if (da > 0.0f && ds > 0.0f)
            {  vecOut[it] = *va;  vecUv[it] = *ua; it += 1;   }
            else if (da > 0.0f || ds > 0.0f)
            {
              
              t = da / (norm.x * (va->x - vs->x) + norm.y * (va->y - vs->y) +  norm.z * (va->z - vs->z) );

              vecOut[it].x = va->x + (vs->x - va->x) * t;
              vecOut[it].y = va->y + (vs->y - va->y) * t;
              vecOut[it].z = va->z + (vs->z - va->z) * t;
				
              vecUv[it].x = ua->x + (ub->x - ua->x) * t;
              vecUv[it].y = ua->y + (ub->y - ua->y) * t;

              it += 1; 
                       
              //if (ds < 0)
              if (ds <= 0.0f)
              {              
                vecOut[it] = *va; vecUv[it] = *ua; it += 1;
              }
            }//endif

    }//nexti

      if (it < 3) { return -1;}
      
        ret1.x0 = vecOut[0].x;      ret1.y0 = vecOut[0].y;      ret1.z0 = vecOut[0].z;
        ret1.u0 = vecUv[0].x;       ret1.v0 = vecUv[0].y;

        ret1.x1 = vecOut[1].x;      ret1.y1 = vecOut[1].y;      ret1.z1 = vecOut[1].z;
        ret1.u1 = vecUv[1].x;       ret1.v1 = vecUv[1].y;

        ret1.x2 = vecOut[2].x;      ret1.y2 = vecOut[2].y;      ret1.z2 = vecOut[2].z;
        ret1.u2 = vecUv[2].x;       ret1.v2 = vecUv[2].y;

      if (it == 3) { return 1; }
      
        ret2.x0 = vecOut[0].x;      ret2.y0 = vecOut[0].y;      ret2.z0 = vecOut[0].z;
        ret2.u0 = vecUv[0].x;       ret2.v0 = vecUv[0].y;

        ret2.x1 = vecOut[2].x;      ret2.y1 = vecOut[2].y;      ret2.z1 = vecOut[2].z;
        ret2.u1 = vecUv[2].x;       ret2.v1 = vecUv[2].y;

        ret2.x2 = vecOut[3].x;      ret2.y2 = vecOut[3].y;      ret2.z2 = vecOut[3].z;
        ret2.u2 = vecUv[3].x;       ret2.v2 = vecUv[3].y;
    
      return 2;
}//cuttri



void 
xCutMan::setFrust(xFrust * frust)
{
  //the cutting tool is esentially the same as frustum
  //in the way it stores 6 planes
  int i;
  for (i = 0; i < 6; i++)
  {
    vecCut[i].pos = frust->vecPoint[i];
    vecCut[i].norm = frust->vecNorm[i];
  }//nexti
 
}//setfrust


void
xCutMan::setBox(gamex::xVec3f smin, gamex::xVec3f smax)
{
    vecCut[0].pos = smin;    vecCut[0].norm.setValue(1,0,0);
    vecCut[1].pos = smax;    vecCut[1].norm.setValue(-1,0,0);
    vecCut[2].pos = smin;    vecCut[2].norm.setValue(0,1,0);
    vecCut[3].pos = smax;    vecCut[3].norm.setValue(0,-1,0);
    vecCut[4].pos = smin;    vecCut[4].norm.setValue(0,0,1);
    vecCut[5].pos = smax;    vecCut[5].norm.setValue(0,0,-1);
}//setbox

/*
void 
xCutMan::setBox2(float ax, float ay, float az, float size)
{
  gamex::xVec3f smin, smax;
  smin.setValue(ax-size,ay-size,az-size);
  smax.setValue(ax+size,ay+size,az+size);
  setBox(smin,smax);
}//setbox2
*/


void 
xCutMan::putTri(xTri * tri, xMdx4 * mesh)
{
  if (mesh->drawFace >= mesh->numFace) { return; }
  
  int i;
  i = mesh->drawFace * 3;
  mesh->vecVert[i].pos.setValue(tri->x0, tri->y0, tri->z0);
  mesh->vecVert[i].u = tri->u0;
  mesh->vecVert[i].v = tri->v0;

  mesh->vecVert[i+1].pos.setValue(tri->x1, tri->y1, tri->z1);
  mesh->vecVert[i+1].u = tri->u1;
  mesh->vecVert[i+1].v = tri->v1;
  
  mesh->vecVert[i+2].pos.setValue(tri->x2, tri->y2, tri->z2);
  mesh->vecVert[i+2].u = tri->u2;
  mesh->vecVert[i+2].v = tri->v2;

  mesh->drawFace += 1;
}//puttri

void 
xCutMan::getCut(xTri * tri, int d, xMdx4 * mesh)
{
  if (d >= 6)
  { putTri(tri, mesh); return; }

  int num;
  xCutter * cut;
  cut = &(vecCut[d]);

  num = cut->cutTri(tri);
  if (num < 0) { return; }
  if (num == 0) { getCut(tri, d+1, mesh); return; } 
  
  getCut(&(cut->ret1), d+1, mesh);

  if (num > 1) { getCut(&(cut->ret2), d+1,mesh); }

}//getcut



  
void 
xColRect::setSpec(float ax, float ay,  float aw, float ah, int grp, int spec)
{
 int sx, sy, ex, ey;  int i, k, yt; 
 int w, nw; xQuadNode * m;  xTri * a;  
 float bx, by; int vox;

  bx = ax+aw;  by = ay+ah;

  sx = (int) floorf((ax-cx)/cw);      sy = (int) floorf((ay-cy)/ch);
  ex = (int) floorf((bx-cx)/cw)+1;     ey = (int) floorf((by-cy)/ch)+1;
      
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}  if (ex < 0) {return;} if (ey < 0) {return;}
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}  if (sx > mw) {return;} if (sy > mh) { return;}
 
  
  for (i = sy; i < ey; i+=1)
  { yt = i*mw;
     for (k = sx; k < ex; k+=1)
     {
  for (vox=0;vox<2;vox+=1)
      {
        if (vox == 0) { m = &(vecNode[yt+k]); }
        else { m = &(topNode[yt+k]);  }

         nw = m->numTri;
         for (w =0; w<nw; w+=1)
         {
           a = m->vecTri[w];
          //if (a->spec == -1) { continue; } //in this one spec -1 is not ignored
            if (a->grpid != grp) { continue; }
            a->spec = spec;
         }//nextw
       }//nextvox
     }//nextk
  }//nexti
 

}//setspec



int 
xColRect::getGroupInDist(gamex::xVec3f p, float rad, int maxret, int * ret)
{
 int sx, sy, ex, ey;  int i, k, yt; 
 int w, nw;  xQuadNode * m; xTri * a; 
float ax, ay, bx, by; int vox;
 gamex::xVec3f cp;  float t, d;  
 gamex::xVec3f retp;
 static std::set<int> retSet;
 std::set<int> ::iterator st;

 retSet.clear();

 d = rad*rad;
  
  ax = p.x - rad; ay = p.z - rad;
  bx = p.x + rad; by = p.z + rad;
  curTest += 1;

  sx = (int) floorf((ax-cx)/cw);         sy = (int) floorf((ay-cy)/ch);
  ex = (int) floorf((bx-cx)/cw)+1;       ey = (int) floorf((by-cy)/ch)+1;
      
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}  if (ex < 0) {return 0;} if (ey < 0) {return 0;}
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}  if (sx > mw) {return 0;} if (sy > mh) { return 0;}
 

  for (i = sy; i < ey; i+=1)
  { yt = i*mw;
     for (k = sx; k < ex; k+=1)
     {


      for (vox=0;vox<2;vox+=1)
      {
        if (vox == 0) { m = &(vecNode[yt+k]); }
        else { m = &(topNode[yt+k]);  }

        nw = m->numTri;
  

           for (w=0;w<nw;w+=1)
           {
            //a = (*it);
             a = m->vecTri[w];
            if (a->spec == -1){ continue; }
             t = a->getDist(p.x, p.y, p.z, &cp);
             if (t <= 0.0f) { continue; }
             if (t > d) { continue; }
             retSet.insert(a->grpid);
           }//nextw
      }//nextvox
     }//nextk
  }//nexti

  i = 0;
  for (st=retSet.begin(); st!= retSet.end(); st++)
  {
    ret[i] = (*st);
    i+=1; if (i>= maxret) { return maxret; }
  }//nexti
  
  return i;
}//getgroupindist


//todo --closemoveadv  needs  some cleanup

//todo -- doesnt work with moving movers.. why???
//.. even when the moving one is stopped.. 

//ymode 0  -- only ignore push on rails
//ymode 1  -- dont autocrouch (y- ignored)
//ymode 2  -- cylinder (xz only)
//ymode 3  -- dont push on rails either 

extern int gt;

bool xColRect::closeMoveAdv(gamex::xVec3f p, float * obRot, gamex::xVec3f worldVel, float rad, float adot,
                         bool bIgnoreBack, int ymode, int ceilmode,
                         float * vx, float * vy, float * vz)
{
 int sx, sy, ex, ey;  int i, k, yt; 
 int w, nw; xQuadNode * m;  xTri * a;  
 float ax, ay, bx, by; int vox;
 gamex::xVec3f cp;  float t, d;  //xTri * closeTri;
 gamex::xVec3f nrm;
 float dot; bool ret;
 float * raw;
 float anx,any,anz;
 ret = false;

 raw = obRot;

// closeTri = 0;
 lastTri = 0;

/// d = 99999999.0f;
// rad += 32;
 d = rad*rad;
  
  ax = p.x - rad; ay = p.z - rad;
  bx = p.x + rad; by = p.z + rad;
  curTest += 1;

  sx = (int) floorf((ax-cx)/cw);         sy = (int) floorf((ay-cy)/ch);
  ex = (int) floorf((bx-cx)/cw)+1;       ey = (int) floorf((by-cy)/ch)+1;
      
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}  if (ex < 0) {return false;} if (ey < 0) {return false;}
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}  if (sx > mw) {return false;} if (sy > mh) { return false;}
 

  for (i = sy; i < ey; i+=1)
  { yt = i*mw;
     for (k = sx; k < ex; k+=1)
     {
      for (vox=0;vox<2;vox+=1)
      {
        if (vox == 0) { m = &(vecNode[yt+k]); }
        else { m = &(topNode[yt+k]);  }

        nw = m->numTri;

        if ((p.y+rad) < m->miny) { continue; }
        if ((p.y-rad) > m->maxy) { continue; }

         for (w=0;w<nw;w+=1)      
         {

           a = m->vecTri[w];
          if (a->spec == -1) {continue;}
          if (a->test == curTest) { continue; } //dont test tri twice
              a->test = curTest;

           t = a->getDist(p.x, p.y, p.z, &cp);
           if (t > d) { continue; }
           //doesnt work that good 
           //.. so ignore earlyreject
           //.. but for rails for now 

           //todo -- need to convert
           //triangle normal
           //to world space.. argh
           // update -- nah this is worse
           // .. but how.. ??
           // .. velocity is already transformed
           //  and gets transformed back after done
           // so when used with velocity use local tri normal
          // anx = a->nx;
         //  any = a->ny;
          // anz = a->nz;

                anx = raw[0] * a->nx + raw[4] * a->ny + raw[8]  * a->nz;
                any = raw[1] * a->nx + raw[5] * a->ny + raw[9]  * a->nz;
                anz = raw[2] * a->nx + raw[6] * a->ny + raw[10] * a->nz;

             //   anx = raw[0] * a->nx + raw[1] * a->ny + raw[2]  * a->nz;
             //   any = raw[4] * a->nx + raw[5] * a->ny + raw[6]  * a->nz;
             //   anz = raw[8] * a->nx + raw[9] * a->ny + raw[10] * a->nz;

           dot = a->nx * (*vx) + a->ny * (*vy) + a->nz * (*vz);
           if ((a->spec & SF_RAIL)==0 && bIgnoreBack && dot > 0.0f) { continue; }
          // printf("dot %0.2f  \n", dot);
          
           nrm = p; nrm -= cp;

           if ((a->spec & SF_RAIL)!=0) { nrm.y = 0.0f; }
           //printf("nrmy [%0.2f] [%0.2f] \n", nrm.y, a->ny);

           //hack
           //fix for going under slopes
           //todo -- check if it breaks flying
           //update: yep .. check for vy?
           //nah its 0.0f for flying as well due to new check
           //update: if normal is flat ignore
            // warning -- vy is the transformed vy here 
           if (any < -0.5f && any >-0.90f && worldVel.y<=0.0f) 
           { 
             nrm.y = 0.0f;
           // printf("%d %0.2f %0.2f \n",gt, a->ny, *vy);
           }

           if (ymode == 2) { nrm.y = 0.0f; }

             
           //prevent climbing up too tall tris
           //seems to stop most climbing though
           //nah it breaks crouch -- crouch uses ymode 3 
           //update: it breaks sticky ball bounce
           //printf("%d %0.2f %0.2f %0.2f \n",gt, cp.y, p.y, rad);
             if (ceilmode == 1 && ymode != 3 && any > 0.5f  && cp.y > (p.y - rad) )
             { nrm.y = 0.0f; }

           //this seems the only thing that stops slopes
           //nrm.y = 0.0f; 
         //  printf("%d %d ny [%0.2f] nrm.y [%0.2f]  vy [%0.6f] \n",gt,w,a->ny, nrm.y, vy);

           nrm.normalise(); //todo -- we already got the dist
           //prob -- normal here is to closest point on tri 
           //doesnt seem a good idea to do early rejection
          
            dot = nrm.x * (*vx) + nrm.y* (*vy) + nrm.z * (*vz);
            if (dot < -0.0f)
            {
              dot *= adot;
  

             
              float ty = 0.0f;
              if (any < 0.5f) {}  else //fix for  slopes
                if (ymode == 1)
                { if ((a->spec & SF_RAIL)==0)  { if ((nrm.y*dot)<0.0f) { ty -= nrm.y * dot; } } }
                else if (ymode == 0) 
                { if ((a->spec & SF_RAIL)==0) { ty -= nrm.y * dot; } }
                else if (ymode == 3) { ty -= nrm.y * dot; }

      
              //if (nrm.y < 0.0f) {  nrm.y = 0.0f; }
          
              //update -- it was actually the fall cam 
              //that made this weird
                //if (ty > 1.0f) { *vy += ty; }

              //update -- turns out i never added a ceiling check to walk
              //so this is supposed to do that 
              //(but might broke some movements .. ?)
              
              //need to be 0.0f or it breaks slopes
                if (any < -0.25f && ceilmode == 1)
                { 
                  if (ty > 0.0f) { ty= 0.0f;}
                  if (*vy>0.0f){*vy=0.0f;}
                }//endif5

                *vy += ty; 
  
         // printf("%d %d vy %0.6f \n",gt,w, *vy);
          
              //hack -- dont get affected by slopes
              //on the ceiling .. that much
               //this fix breaks the crouch slopes though
                //so dont use it
            //   if (a->ny < -0.25f && ceilmode == 1)
            //   {   dot *= 0.1f;     }

            //not needed but also a well working hack
            //for crouch slope
            //     *vx += nrm.x;
            //     *vz += nrm.z;


        
               *vx -= nrm.x * dot;
              //*vy -= nrm.y * dot;
               *vz -= nrm.z * dot;
          
         
              lastTri = a;
              ret = true;
            }//endif

         }//nextw
       }//nextvox
     }//nextk
  }//nexti



 return ret;
}//closemoveadv






bool xColRect::closeMove(gamex::xVec3f p, float rad, float adot,
                         bool bIgnoreBack, float * vx, float * vy, float * vz)
{
 int sx, sy, ex, ey;  int i, k, yt; 
 int w, nw; xQuadNode * m;  xTri * a;  
 float ax, ay, bx, by; int vox;
 gamex::xVec3f cp;  float t, d;  //xTri * closeTri;
 gamex::xVec3f nrm;
 float dot; bool ret;
 ret = false;

 lastTri = 0;

/// d = 99999999.0f;
 d = rad*rad;
  
  ax = p.x - rad; ay = p.z - rad;
  bx = p.x + rad; by = p.z + rad;
  curTest += 1;

  sx = (int) floorf((ax-cx)/cw);         sy = (int) floorf((ay-cy)/ch);
  ex = (int) floorf((bx-cx)/cw)+1;       ey = (int) floorf((by-cy)/ch)+1;
      
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}  if (ex < 0) {return false;} if (ey < 0) {return false;}
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}  if (sx > mw) {return false;} if (sy > mh) { return false;}
 

  for (i = sy; i < ey; i+=1)
  { yt = i*mw;
     for (k = sx; k < ex; k+=1)
     {
      for (vox=0;vox<2;vox+=1)
      {
        if (vox == 0) { m = &(vecNode[yt+k]); }
        else { m = &(topNode[yt+k]);  }

        nw = m->numTri;

        if ((p.y+rad) < m->miny) { continue; }
        if ((p.y-rad) > m->maxy) { continue; }

         for (w=0;w<nw;w+=1)      
         {
           a = m->vecTri[w];
          if (a->spec == -1) {continue;}
          if (a->test == curTest) { continue; } //dont test tri twice
              a->test = curTest;

          if ((a->spec & SF_NOBUL) > 0) { continue; }

           t = a->getDist(p.x, p.y, p.z, &cp);
           if (t > d) { continue; }

           nrm = p; nrm -= cp;
           nrm.normalise(); 

            dot = nrm.x * (*vx) + nrm.y* (*vy) + nrm.z * (*vz);
            if (dot < -0.0f)
            {
              dot *= adot;
  
               *vx -= nrm.x * dot;
               *vy -= nrm.y * dot;
               *vz -= nrm.z * dot;
          
         
              lastTri = a;
              ret = true;
            }//endif

         }//nextw
       }//nextvox
     }//nextk
  }//nexti
 return ret;
}//closemove



xTri * xColRect::getClosest(gamex::xVec3f p, float rad, gamex::xVec3f * ret)
{
 int sx, sy, ex, ey;  int i, k, yt; 
 int w, nw; xQuadNode * m; xTri * a;  
 float ax,ay, bx, by; int vox;
 gamex::xVec3f cp;  float t, d;  xTri * closeTri;
 gamex::xVec3f retp;

 closeTri = 0;

/// d = 99999999.0f;
 d = rad*rad;
  
  ax = p.x - rad; ay = p.z - rad;
  bx = p.x + rad; by = p.z + rad;
  curTest += 1;

  sx = (int) floorf((ax-cx)/cw);         sy = (int) floorf((ay-cy)/ch);
  ex = (int) floorf((bx-cx)/cw)+1;       ey = (int) floorf((by-cy)/ch)+1;
      
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}  if (ex < 0) {return 0;} if (ey < 0) {return 0;}
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}  if (sx > mw) {return 0;} if (sy > mh) { return 0;}
 
  
  for (i = sy; i < ey; i+=1)
  { yt = i*mw;
     for (k = sx; k < ex; k+=1)
     {
        
      for (vox=0;vox<2;vox+=1)
      {
        if (vox == 0) { m = &(vecNode[yt+k]); }
        else { m = &(topNode[yt+k]);  }

          nw = m->numTri;
          if (nw<=0) { continue; }
          //todo -- test against vox point

         for (w=0; w<nw; w+=1)
         {
          a = m->vecTri[w];

          if (a->spec == -1) {continue;}
          if (a->test == curTest) { continue; } //dont test tri twice
              a->test = curTest;

          float dp;
          //behind tri? (distance to plane)
          dp = a->nx * (p.x - a->x0) 
            +  a->ny * (p.y - a->y0) 
            +  a->nz * (p.z - a->z0); 
          if (dp < 0.0f) { continue; } 

           t = a->getDist(p.x, p.y, p.z, &cp);
           //printf("closedist %0.2f \n", t);
           if (t <= 0.0f) { continue; }
           if (t > d) { continue; }
            d = t;
            closeTri = a;   
            retp = cp;
         }//nextw
      }//nextvox
     }//nextk
  }//nexti
 
  //printf("getclose d %0.2f \n", d);

  *ret = retp;

  return closeTri;
}//getclose






gamex::xVec3f 
xColRect::closePushXZ(gamex::xVec3f p, float rad)
{
int sx, sy, ex, ey;  int i, k, yt; 
int w, nw; xQuadNode * m;  xTri * a;  
float ax, ay, bx, by; int vox;
 gamex::xVec3f cp;  float t, d;
 float nx,ny,nz;

 d = rad*rad;
  
  ax = p.x - rad; ay = p.z - rad;
  bx = p.x + rad; by = p.z + rad;
  curTest += 1;

  sx = (int) floorf((ax-cx)/cw);         sy = (int) floorf((ay-cy)/ch);
  ex = (int) floorf((bx-cx)/cw)+1;       ey = (int) floorf((by-cy)/ch)+1;
      
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}  if (ex < 0) {return p;} if (ey < 0) {return p;}
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}  if (sx > mw) {return p;} if (sy > mh) { return p;}
 
  
  for (i = sy; i < ey; i+=1)
  { yt = i*mw;
     for (k = sx; k < ex; k+=1)
     {
      for (vox=0;vox<2;vox+=1)
      {
        if (vox == 0) { m = &(vecNode[yt+k]); }
        else { m = &(topNode[yt+k]);  }

        nw = m->numTri;


         for (w=0;w<nw;w+=1)      
         {

           a = m->vecTri[w];
          if (a->spec == -1) {continue;}
          if (a->test == curTest) { continue; } //dont test tri twice
              a->test = curTest;

           t = a->getDist(p.x, p.y, p.z, &cp);
           if (t > d) { continue; }
           if (t==0) { continue;}
            t = sqrtf(t);           
             nx = p.x - cp.x;
             ny = p.y - cp.y;
             nz = p.z - cp.z;
              nx/=t; ny/=t;  nz/=t;
             p.x += nx * rad;
             p.y += ny * rad;
             p.z += nz * rad;
             //printf("closep [%0.2f][%0.2f][%0.2f]\n",p.x,p.y,p.z);

         }//nextw
       }//nextvox
     }//nextk
  }//nexti
 return p;
}//closePushXZ




/*
xTri * xColRect::getClosestXZ(gamex::xVec3f p, float rad, gamex::xVec3f * ret, float dy)
{
 int sx, sy, ex, ey;  int i, k, yt; 
 int w, nw; xQuadNode * m; xTri * a; 
 float ax, ay, bx, by;
 gamex::xVec3f cp;  float t, d;  xTri * closeTri;
 gamex::xVec3f retp;

 closeTri = 0;

/// d = 99999999.0f;
 d = rad*rad;
  
  ax = p.x - rad; ay = p.z - rad;
  bx = p.x + rad; by = p.z + rad;
  curTest += 1;

  sx = (int) floorf((ax-cx)/cw);      sy = (int) floorf((ay-cy)/ch);
  ex = (int) ceilf((bx-cx)/cw)+1;       ey = (int) ceilf((by-cy)/ch)+1;
      
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}  if (ex < 0) {return 0;} if (ey < 0) {return 0;}
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}  if (sx > mw) {return 0;} if (sy > mh) { return 0;}
 
  
  for (i = sy; i < ey; i++)
  { yt = i*mw;
     for (k = sx; k < ex; k++)
     {
       m = &(vecNode[yt+k]);
       nw = m->numTri;
       for (w=0;w<nw;w+=1)
       {
         a = m->vecTri[w];
          if (a->spec == -1) {continue;}
          if (a->test == curTest) { continue; } //dont test tri twice
            a->test = curTest;
         t = a->getDist(p.x, p.y, p.z, &cp);
         //printf("closedist %0.2f \n", t);
         if (t <= 0.0f) { continue; }
         if (t > d) { continue; }
         float ty;
         ty = (cp.y-p.y); if (ty<0){ty=0;} if(ty>dy){continue; }
         
          d = t;
          closeTri = a;   
          retp = cp;
       }//nextit
     }//nextk
  }//nexti
 
  //printf("getclose d %0.2f \n", d);

  *ret = retp;

  return closeTri;
}//getclose
*/
  
int xColMesh::getGroupInDist(gamex::xVec3f p, float rad, int maxret, int * ret)
{
  return rect.getGroupInDist(p, rad, maxret, ret);
}//getgroup

xTri * xColMesh::getClosest(gamex::xVec3f p, float rad, gamex::xVec3f * ret)
{
  return rect.getClosest(p, rad, ret);
}//getclosest

/*
xTri * xColMesh::getClosestXZ(gamex::xVec3f p, float rad, gamex::xVec3f * ret, float dy)
{
  return rect.getClosestXZ(p, rad, ret, dy);
}//getclosestxz
*/

extern int gt;

//todo -- replace iterator
void 
xColRect::getDecalMesh(xCutMan * cman, gamex::xVec3f smin, gamex::xVec3f smax,  xMdx4 * mesh, gamex::xVec3f * norm,
                       int onlyGrp, int noSpecFlag)
{
  int sx, sy, ex, ey;  int i, k, yt;  int w, nw; xQuadNode * m;
  float ax, az, bx, bz;  xTri * a;  
  float dot; int vox;
  int prev;
  prev=0;

  gamex::xVec3f avgNorm; 
  float na; na = 0.0f;
      
  ax = smin.x < smax.x ? smin.x : smax.x;      az = smin.z < smax.z ? smin.z : smax.z;
  bx = smin.x > smax.x ? smin.x : smax.x;      bz = smin.z > smax.z ? smin.z : smax.z;
       
  curTest += 1;

  //mesh->drawFace = 0; //todo -- change this to be set manually for multiple cuts?
   
  sx = (int) floorf((ax-cx)/cw);         sy = (int) floorf((az-cy)/ch);
  ex = (int) floorf((bx-cx)/cw)+1;       ey = (int) floorf((bz-cy)/ch)+1;
      
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}  if (ex < 0) {return;} if (ey < 0) {return;}
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}  if (sx > mw) {return;} if (sy > mh) { return;}
 
  if (norm != 0) { avgNorm = *norm; na = 1.0f; }

  for (i = sy; i < ey; i+=1)
  { yt = i*mw;
     for (k = sx; k < ex; k+=1)
     {
      for (vox=0;vox<2;vox+=1)
      {
        if (vox == 0) { m = &(vecNode[yt+k]); }
        else { m = &(topNode[yt+k]);  }

         nw = m->numTri;
         if (nw<=0) {continue;}

         //check if overlaps voxel
         if (smax.y < m->miny) { continue; }
         if (smin.y > m->maxy) { continue; }

       for (w=0;w<nw;w+=1)
       {
         a = m->vecTri[w];
        if (a->spec == -1) { continue; } //ignore tri
        //if (a->spec == 16) { continue; } //ignored by bullets (and shadows) 
        if ((a->spec & noSpecFlag) > 0 ){ continue; }
        if (a->test == curTest) { continue; } //dont test tri twice
            a->test = curTest;

        if (onlyGrp > 0 && a->grpid != onlyGrp) { continue; } //only add for surface

          //todo -- only when norm is set
         //make sure the triangle is facing us
          //(dot product triangle normal with cut normal)
        if (norm != 0)
        {
           dot = (a->nx * norm->x) + (a->ny * norm->y) + (a->nz * norm->z);
           //if (dot < -0.5f ) { continue; }
           //if (dot < 0.2f) { continue; } //used for wall decals
           if (dot < -0.2f) { continue; } 
           //if (dot < 0.0f) { continue; }
        }//endif


       // continue;  //debug
        //todo --
        //check if triangle is inside box
        //no need -- doesnt seem to be the culprit
        /*
          t = a->getDist(p.x, p.y, p.z, &cp);
           if (t > d) { continue; }
   */
        //update -- averaged normal was returning wrong value
        //as ceiling was also part of the cell
        //todo -- which is faster 
        //cutting or checking distance before cutting?

           prev = mesh->drawFace;

              cman->getCut(a, 0, mesh);

           if (prev < mesh->drawFace)
           {
             if (norm != 0)
             {
              dot = (a->nx * norm->x) + (a->ny * norm->y) + (a->nz * norm->z);
              if (dot < 0.0f ) { continue; }
             }//endif3

             na += 1.0f;
             avgNorm.x += a->nx;
             avgNorm.y += a->ny;
             avgNorm.z += a->nz;
            // printf("%d a->ny %0.2f [%0.2f][%0.2f][%0.2f] \n",gt,a->ny,  a->nx,a->ny,a->nz );
           }//endif

         }//nextw
       }//nextvox       
     }//nextk
  }//nexti

  if (na!=0.0f){ avgNorm /= na; }
  if (norm != 0) { *norm = avgNorm; }

}//getdecalmesh













/*
//only collect backside and flip it 
void 
xColRect::getDecalMeshBack(xCutMan * cman, gamex::xVec3f smin, gamex::xVec3f smax,  xMdx4 * mesh, gamex::xVec3f * norm,
                       int onlyGrp, int noSpecFlag)
{
  int sx, sy, ex, ey;  int i, k, yt;  int w, nw; xQuadNode * m;
  float ax, az, bx, bz;  xTri * a;  
  float dot; int vox;
  xTri temp;
      
  ax = smin.x < smax.x ? smin.x : smax.x;      az = smin.z < smax.z ? smin.z : smax.z;
  bx = smin.x > smax.x ? smin.x : smax.x;      bz = smin.z > smax.z ? smin.z : smax.z;
       
  curTest += 1;

  //mesh->drawFace = 0; //todo -- change this to be set manually for multiple cuts?
   
  sx = (int) floorf((ax-cx)/cw);         sy = (int) floorf((az-cy)/ch);
  ex = (int) floorf((bx-cx)/cw)+1;       ey = (int) floorf((bz-cy)/ch)+1;
      
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}  if (ex < 0) {return;} if (ey < 0) {return;}
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}  if (sx > mw) {return;} if (sy > mh) { return;}
 

  for (i = sy; i < ey; i+=1)
  { yt = i*mw;
     for (k = sx; k < ex; k+=1)
     {
       for (vox=0;vox<2;vox+=1)
      {
        if (vox == 0) { m = &(vecNode[yt+k]); }
        else { m = &(topNode[yt+k]);  }

         nw = m->numTri;
         if (nw<=0) {continue;}

       for (w=0;w<nw;w+=1)
       {
         a = m->vecTri[w];
        if (a->spec == -1) { continue; } //ignore tri
        //if (a->spec == 16) { continue; } //ignored by bullets (and shadows) 
        if ((a->spec & noSpecFlag) > 0 ){ continue; }
        if (a->test == curTest) { continue; } //dont test tri twice
            a->test = curTest;

        if (onlyGrp > 0 && a->grpid != onlyGrp) { continue; } //only add for surface

          //todo -- only when norm is set
         //make sure the triangle is facing us
          //(dot product triangle normal with cut normal)
        if (norm != 0)
        {
           dot = (a->nx * norm->x) + (a->ny * norm->y) + (a->nz * norm->z);
           //if (dot < -0.5f ) { continue; }
           //if (dot < 0.2f) { continue; } //used for wall decals
           if (dot > 0.2f) { continue; } 
           //if (dot < 0.0f) { continue; }
        }//endif
          temp.nx = -a->nx;          temp.ny = -a->ny;          temp.nz = -a->nz;
          temp.x0 = a->x1;          temp.y0 = a->y1;          temp.z0 = a->z1;
          temp.x1 = a->x0;          temp.y1 = a->y0;          temp.z1 = a->z0;
          temp.x2 = a->x2;          temp.y2 = a->y2;          temp.z2 = a->z2;
           cman->getCut(&temp, 0, mesh);
         }//nextw
       }//nextvox       
     }//nextk
  }//nexti

}//getdecalmeshback
*/


//new quadnode
//after std::vec was discovered to be a bottleneck


xQuadNode::xQuadNode(void)
{
  vecTri = 0;
  maxTri = 0;
  numTri = 0;
 miny = 99999.0f;
  maxy = -99999.0f;
}//ctor

xQuadNode::~xQuadNode(void) { clear(); }

void
xQuadNode::clear(void)
{
  if (vecTri != 0) { delete [] vecTri; }
  vecTri = 0; maxTri = 0; numTri = 0;
}//clear 

void 
xQuadNode::extendVec(void)
{
  if (vecTri == 0)  { maxTri = 8; vecTri = new xTri * [maxTri]; return; }
  xTri ** temp; int i; int num;
  num = maxTri; temp = new xTri * [num];
  for (i=0;i<num;i+=1) { temp[i] = vecTri[i]; }
  maxTri += 16;
  delete [] vecTri;
  vecTri = new xTri * [maxTri];
  for (i=0;i<num;i+=1) { vecTri[i] = temp[i]; }
  delete [] temp;
  //printf("extendvec %d -> %d \n", num, maxTri);
}//extend

void 
xQuadNode::addTri(xTri * a)
{ 
 if (vecTri == 0) { maxTri = 8; vecTri = new xTri * [maxTri]; }
 if (numTri >= maxTri) { extendVec(); }
 vecTri[numTri] = a; numTri += 1;
}//addtri




