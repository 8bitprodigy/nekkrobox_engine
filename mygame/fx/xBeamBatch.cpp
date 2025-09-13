/*
#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch
*/
#include "xBeamBatch.h"
#include "../../gamex/oglExt.h"
#include "../../gamex/xSkin.h"
#include "../../gamex/xRand.h"
#include "../mdx/xDynMesh.h"

#include "../../gamex/xKey.h"
#include "../../gamex/xGLCommon.h"
#include "../../gamex/oglExt.h"


#define MAXBEAMBATCH 512

static xBeamBatch vecBeamBatch[MAXBEAMBATCH];
static xBeamBatch * vecBeamPtr[MAXBEAMBATCH];
static int numBatch = 0;

static xBeamBatch * tempVec[MAXBEAMBATCH];

static int bucket[256];


//todo -- now its strip based
//change trailmesh
#define MAXTRAIL 1024
static xDynMesh trailMesh(MAXTRAIL*6, MAXTRAIL*4);

extern gamex::xVec3f camPos;
extern gamex::xQuat camOri;

extern bool isKeyDown(int k);
extern int gt;
extern bool bDebug;

//sort solid actors by skin
static void radixSort(xBeamBatch ** vec, int num)
  {
    int i;    int shift;    shift = 0;
    while (shift < 32)
    {      
      memset(bucket, 0, 1024);
      for (i = 0; i < num; i++) { bucket[(vec[i]->skin >> shift) & 0xFF]++; }
      for (i = 1; i < 256; i++) {  bucket[i] += bucket[i - 1];  }     
      for (i = num - 1; i >= 0; i--)   { tempVec[--bucket[(vec[i]->skin >> shift) & 0xFF]] = vec[i];   }
      for (i = 0; i < num; i++) {  vec[i] = tempVec[i]; }
      shift +=  8;     
    }//wend
  }//radixsort 

void resetBeamBatch(void)
{
  numBatch = 0;
}//resetsolidb

xBeamBatch * addBeamBatch(void)
{
  //return 0;
  //vecBeamPtr[numBatch] = a;
  xBeamBatch * ret;
  ret = &vecBeamBatch[numBatch];
    ret->vec = 0;
    ret->vec_t = 0.0f;
    ret->num = 8; //3 min
    ret->skin = 84;
    ret->sine_ratio = -7.0f;
    ret->size = 16.0f;
    ret->sine_size = 0.0f; //4.0f;
    ret->sine_phase = 0.0f;
    ret->rand_pow = 0.0f; // 16.0f;
    ret->uv_ratio = 1.0f;
    ret->base_u = 0.0f;

    ret->rgba[0] = 1.0f;
    ret->rgba[1] = 1.0f;
    ret->rgba[2] = 1.0f;
    ret->rgba[3] = 1.0f;

    //ret->fadeStart = true;
    //ret->fadeEnd = true;
     
    ret->fadeEnd = false;
    ret->fadeStart = false;

    ret->autoNoise = false;

//    ret->whiteStreak = true;
  vecBeamPtr[numBatch] = ret;
//  printf("ret %d \n",ret);
   
  numBatch += 1; 
  if (numBatch >= MAXBEAMBATCH) { numBatch = MAXBEAMBATCH - 1;}
 
  return ret;
}//addsolidb




struct xBeam
{
  gamex::xVec3f pos;
//  float uv[8];
  float u;
  float rgba[4];
  float size;
};//xspark


struct xVecBeam
{
public:
  xBeam * vecBeam;
  int maxBeam;
  int numBeam;
  int it;
public:
  xVecBeam(void);
  xVecBeam(int num);
  ~xVecBeam(void);
  void clear(void);
  void init(int num);

  xBeam * addBeam(void);

};//xvecspark


xVecBeam::xVecBeam(void)
{ vecBeam = 0; maxBeam = 0; it = 0; numBeam = 0;    }
xVecBeam::xVecBeam(int num)
{
 vecBeam = 0; maxBeam = 0; it = 0; numBeam = 0; 
 init(num);
}//ctor2

xVecBeam::~xVecBeam(void) { clear(); }
void xVecBeam::clear(void) 
{ if (vecBeam!=0) {delete [] vecBeam; vecBeam = 0;} }
void xVecBeam::init(int num)
{
  clear();  
  if(num<16){num=16;} 
//  if (num> MAXSPARK) { num = MAXSPARK; }
  vecBeam = new xBeam[num]; maxBeam=num; it = 0; 
  memset(vecBeam, 0, sizeof(xBeam)*num);
  //printf("vecBeam init %d \n", sizeof(vecBeam)); //tricky -- only get ptr size
}//init



xBeam * 
xVecBeam::addBeam(void)
{ 
   xBeam * a;
   a = &vecBeam[it];  
   a->size = 16.0f;
   a->rgba[0] = 1.0f;    a->rgba[1] = 1.0f;
    a->rgba[2] = 1.0f;    a->rgba[3] = 1.0f;
    /*
     a->uv[0] = 0.0f;    a->uv[1] = 0.0f;
     a->uv[2] = 1.0f;    a->uv[3] = 0.0f;
     a->uv[4] = 0.0f;    a->uv[5] = 1.0f;
     a->uv[6] = 1.0f;    a->uv[7] = 1.0f;

*/
   it +=1; if (it>=maxBeam){it = 0; }
   return a;
}//addBeam












static void drawTrailStrip(xVecBeam & vec, int num, float scale, float * rgba, bool fadeStart, bool fadeEnd)
{
  gamex::xVec3f vecVert[4];  gamex::xVec3f p0, p1;
  gamex::xVec3f dir, wx, tang;
  int i; 
  float u0, u1;
  mVertx v0,v1,v2,v3;
  int irgba;
  int irgba_se;
  gamex::xVec3f pnorm;
 
  xBeam * xc;
  xBeam * xcb;

  trailMesh.reset();

 // gamex::xQuat q;
  //q.rotRoll(float(gt)*0.1f);
  //q.rotPitch(float(gt)*0.1f);


  irgba = trailMesh.getCol(rgba[0],rgba[1],rgba[2],rgba[3]);
  irgba_se = trailMesh.getCol(rgba[0],rgba[1],rgba[2],0.0f);

  v0.rgba = irgba;    v2.rgba = irgba; 
  v1.rgba = irgba;    v3.rgba = irgba;

  v0.v = 1.0f;
  v1.v = 1.0f;
  v2.v = 0.0f;
  v3.v = 0.0f;

  num -= 1;
  for (i=0;i<(num);i+=1)
  {
      xc = &vec.vecBeam[i];
    xcb = &vec.vecBeam[i+1];

    p0 = xc->pos;
    p1 = xcb->pos;


    u0 = xc->u; //uv[0];
    u1 = xcb->u; //uv[0];

      tang = p0 - p1;

 
     
              if (i>0)
              { vecVert[0] = vecVert[1]; vecVert[2] = vecVert[3]; }
              else
              {
               dir = p0 - camPos;
               wx.setCross(tang, dir);  
               wx.normalise();  
               pnorm = wx;
               
               wx *= scale*xc->size;
                 vecVert[0] = p0 +wx;    vecVert[2] = p0 -wx;  
              
              }//endif

               dir = p1 - camPos;
               wx.setCross(tang, dir);   
               wx.normalise();   
               //smooth out beam with prev normal
                 wx.x = (wx.x + pnorm.x)*0.5f;
                 wx.y = (wx.y + pnorm.y)*0.5f;
                 wx.z = (wx.z + pnorm.z)*0.5f;
               pnorm = wx;
               
               wx *= scale*xcb->size;
              // q.mulVec3(wx);
                 vecVert[1] = p1 + wx;   vecVert[3] = p1 - wx;  


             
 
                 //todo -- replace vecvert
             v0.pos = vecVert[0];
             v1.pos = vecVert[1];
             v2.pos = vecVert[2];
             v3.pos = vecVert[3];

             //only set v once
             v0.u = u0;    
             v1.u = u1;    
             v2.u = u0;    
             v3.u = u1;    

     //todo -- set instead after adding all the verts (itVert)

    //trailMesh.addQuad(v0,v1,v2,v3);
    trailMesh.addVert(v0);
    trailMesh.addVert(v1);
    trailMesh.addVert(v2);
    trailMesh.addVert(v3);
    //trailMesh.addVert(v2);
    
  }//nexti
     
  //if (i==0) 
  //   { v0.rgba = irgba_se; v2.rgba = irgba_se; }
  //   else if (i==num-1){ v1.rgba=irgba_se; v3.rgba=irgba_se;}
  if (fadeStart)
  {
    trailMesh.mesh.vecVert[0].rgba = irgba_se; 
    trailMesh.mesh.vecVert[2].rgba = irgba_se; 
  
  }
  if (fadeEnd && trailMesh.itVert > 3)
  {  
    trailMesh.mesh.vecVert[trailMesh.itVert-1].rgba = irgba_se;
    trailMesh.mesh.vecVert[trailMesh.itVert-3].rgba = irgba_se;
  }


  xMdx4 * mesh;
  mesh = &trailMesh.mesh;

  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_COLOR_ARRAY);

     glColorPointer(4, GL_UNSIGNED_BYTE, 32, &(mesh->vecVert[0].rgba) );  
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x));

     //why it draws a fan instead of strip .. ??
     //glDrawElements(GL_TRIANGLE_STRIP, trailMesh.itVert, GL_UNSIGNED_INT, mesh->vecIndex);
     
     glDrawArrays(GL_TRIANGLE_STRIP, 0, trailMesh.itVert);

     if (bDebug && isKeyDown(KEY_G))
     { 
       glDisableClientState(GL_COLOR_ARRAY);
       glDisable(GL_BLEND);
     setSkin(0); glColor4f(0,0,0,1);
       glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
         glDrawArrays(GL_TRIANGLE_STRIP, 0, trailMesh.itVert);
      glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
       glEnable(GL_BLEND);
     }//endif

  glDisableClientState(GL_COLOR_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
  

}//strip


/*
static void drawTrailBeam(xVecBeam & vec, int num, float scale, bool noColor)
{
  gamex::xVec3f vecVert[4];  gamex::xVec3f p0, p1;
  gamex::xVec3f dir, wx, tang;
  int i; 
  float u0, u1;
  mVertx v0,v1,v2,v3;
  int rgba;
 
  xBeam * xc;
  xBeam * xcb;
 
  
 trailMesh.reset();

  float size;
  size = 16;

//  num = vec.maxChunk;
  num -= 1;
  for (i=0;i<(num);i+=1)
  {
    xc = &vec.vecBeam[i];
    xcb = &vec.vecBeam[i+1];

    p0 = xc->pos;
    p1 = xcb->pos;


    u0 = xc->u; //uv[0];
    u1 = xcb->u; //uv[0];

      tang = p0 - p1;

 
     
              if (i>0)
              { vecVert[0] = vecVert[1]; vecVert[2] = vecVert[3]; }
              else
              {
               dir = p0 - camPos;
               wx.setCross(tang, dir);   wx.normalise(); wx *= scale*xc->size;
                 vecVert[0] = p0 +wx;    vecVert[2] = p0 -wx;  
              }//endif

               dir = p1 - camPos;
               wx.setCross(tang, dir);   wx.normalise();  wx *= scale*xcb->size;
                 vecVert[1] = p1 + wx;   vecVert[3] = p1 - wx;  


    
                 //todo -- replace vecvert
             v0.pos = vecVert[0];
             v1.pos = vecVert[1];
             v2.pos = vecVert[2];
             v3.pos = vecVert[3];

             rgba = trailMesh.getCol(xcb->rgba[0],xcb->rgba[1],xcb->rgba[2],xcb->rgba[3]);
              v1.rgba = rgba;     v3.rgba = rgba;
             rgba = trailMesh.getCol(xc->rgba[0],xc->rgba[1],xc->rgba[2],xc->rgba[3]);
              v0.rgba = rgba;    v2.rgba = rgba; 

             v0.u = u0;    v0.v = 1.0f;
             v1.u = u1;    v1.v = 1.0f;
             v2.u = u0;    v2.v = 0.0f;
             v3.u = u1;    v3.v = 0.0f;

    trailMesh.addQuad(v0,v1,v2,v3);
    
  }//nexti



  //todo -- build triangle strips instead of quads


  if (noColor)
  {  drawMesh(&trailMesh.mesh,0,0,0, 0, 1.0f); return; }
 
  drawMeshColor(&trailMesh.mesh,0,0,0, 0, 1.0f);




}//drawtrailspark
*/

static void drawLine5(float ax, float ay, float az, 
               float bx, float by, float bz,
               float r, 
               float u0, float v0, float u1, float v1)
{
  gamex::xVec3f dir, wx, tang; gamex::xVec3f vecVert[4];
  gamex::xVec3f p0, p1;

  p0.setValue(ax,ay,az);
  p1.setValue(bx,by,bz);
  tang = p0 - p1;

   dir = p0 - camPos;
   wx.setCross(tang, dir); wx.normalise(); wx *= r;
    vecVert[0] = p0 + wx;  vecVert[2] = p0 - wx;  
      
   dir = p1 - camPos;
   wx.setCross(tang, dir); wx.normalise(); wx *= r;
    vecVert[1] = p1 + wx;   vecVert[3] = p1 - wx;  

 glBegin(GL_TRIANGLE_STRIP);
     glTexCoord2f(u0, v1); glVertex3fv(&vecVert[0].x);
     glTexCoord2f(u1, v1); glVertex3fv(&vecVert[1].x);
     glTexCoord2f(u0, v0); glVertex3fv(&vecVert[2].x);
     glTexCoord2f(u1, v0); glVertex3fv(&vecVert[3].x);
  glEnd();  

   

}//drawline5

static float getBez(float x0, float x1, float x2, float t)
{
  float k0, k1;
    k0 = x0 + (x1 - x0) * t; k1 = x1 + (x2 - x1) * t; 
   return k0 + (k1 - k0) * t;     
}//getbez


extern int gt;

static xVecBeam vecBeam;
static xVecBeam tempBeam;

#define MAXVERT 64
static gamex::xVec3f tempVert[MAXVERT+1];


//wdhc08b
//num needs to be power of 2 +1 e.g. 64+1
static void setNoise(gamex::xVec3f * vec, int num, int seed, gamex::xVec3f pow)
{
 int k; int w;
 int h; int i; xRand krand;
 krand.setSeed(seed);
 h = num - 1;
 for (k=0;k<256;k+=1) //inf loop protect
 {
   for (i=0;(i+h)<num;i+=h)
   {
    // printf("[%d][%d]:[%d][%d] [%d]\n",k,h, i,i+(h), i+(h/2));
     w = i+(h/2);
    vec[w] = vec[i] + (vec[i+h] - vec[i])*0.5f;
   
    vec[w].x += krand.getRand2() * pow.x;
    vec[w].y += krand.getRand2() * pow.y;
    vec[w].z += krand.getRand2() * pow.z;
   }//nexti
   h /= 2;
   if (h == 1){break;}
 }//nextk

}//setnoise



void renderBeamBatch(void)
{
  gamex::xVec3f p0,p1,p2;
  float t; float u;
  int k;
  xRand krand;
  xBeam * xc;

 // printf("%d renderBeamBatch %d \n",gt,numBatch);

  radixSort(vecBeamPtr, numBatch);

  if (vecBeam.vecBeam == 0)
  { vecBeam.init(MAXTRAIL); }

  if (tempBeam.vecBeam == 0)
  { tempBeam.init(MAXTRAIL); }


  trailMesh.reset();

  int prevSkin;
  int i; xBeamBatch * a;
  prevSkin = -1;

  for (i=0;i<numBatch;i+=1)
  {
    //vecBeamPtr[i]->render();
  
    a = vecBeamPtr[i];
    if (a->num<=1){continue;}

    if (a->autoNoise)
    {

      if (a->num > 64) { a->num = 64; }
      else if (a->num < 32 && a->num > 16){ a->num = 32; }
      else { a->num = 16; }

      tempVert[0] = a->p0;
      tempVert[a->num] = a->p2;
      
      setNoise(tempVert, a->num+1, a->seed, a->rand_pow);

      //todo -- setnoise to work on vecspark .. ?
      //still need to set other values though

       u = 1.0f / float(a->num);
       t = 0.0f;

       for (k=0;k<a->num+1;k+=1)
       {
          xc = &vecBeam.vecBeam[k];

          xc->pos = tempVert[k];

          xc->size =  abs((sinf(t*-7.0f + a->sine_phase)+1.0f) * a->sine_size) + a->size;

          xc->u = t * a->uv_ratio + a->base_u;
          t+=u;
       }//nextk

      setSkin(a->skin);
      //  glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
        drawTrailStrip(vecBeam, a->num+1, 1.0f, a->rgba, a->fadeStart, a->fadeEnd);


       continue;
    }//endifautonoise



   
   /*
    setSkin(0);
    glColor4f(1,1,1,1);

    drawLine5(a->p0.x, a->p0.y, a->p0.z, 
              a->p1.x, a->p1.y, a->p1.z,
              1.0f, 0.0f,0.0f, 1.0f,1.0f);

    drawLine5(a->p1.x, a->p1.y, a->p1.z, 
              a->p2.x, a->p2.y, a->p2.z,
              1.0f, 0.0f,0.0f, 1.0f,1.0f);
    */


    p0 = a->p0;
    p1 = a->p1;
    p2 = a->p2;

     u = 1.0f / float(a->num-1);
     t = 0.0f;

     krand.setSeed(a->seed);

     //player electric thing: fade out after max dist?
     //and max dist to be where the wall was hit?

     if (a->vec != 0)
     {
       if (a->num > vecBeam.maxBeam)
       { a->num = vecBeam.maxBeam; }
       
       a->num -= 1;
       for (k=0;k<a->num;k+=1)
       {
        xc = &vecBeam.vecBeam[k];

          xc->pos = a->vec[k] + (a->vec[k+1] - a->vec[k]) * a->vec_t;
          xc->size = ((sinf(t*a->sine_ratio + a->sine_phase)+1.0f) * a->sine_size * 0.5f) + a->size;
          xc->u = t * a->uv_ratio + a->base_u;
          t+=u;

          if (k>0)
          {
            //q.rotRoll(krand.getRand2()*0.3f);
            //xc->pos += q.getUp() * (krand.getRand2() * a->rand_pow);

            xc->pos.x += krand.getRand2() * a->rand_pow;
            xc->pos.y += krand.getRand2() * a->rand_pow;
            xc->pos.z += krand.getRand2() * a->rand_pow;
          }//endif
       }//nextk

       //attempt to smooth out the line a bit with adding extra lines
       
       if (false)
       {
             xBeam * xb;
             xBeam * xm; int ntemp;
             xBeam xq;
             ntemp = 0;
             tempBeam.vecBeam[ntemp] = vecBeam.vecBeam[0]; ntemp +=1;
             for (k=0;k<a->num-1;k+=1)
             {
               xc = &vecBeam.vecBeam[k];
               xb = &vecBeam.vecBeam[k+1];
               
               
               xm = &tempBeam.vecBeam[ntemp]; ntemp +=1;
               xm->pos = xc->pos + (xb->pos-xc->pos)*0.5f;
               xm->size = xc->size + (xb->size - xc->size)*0.5f;
               xm->u = xc->u + (xb->u - xc->u) *0.5f;

            
              /*
               xm = &tempBeam.vecBeam[ntemp]; ntemp +=1;
               xm->pos = xc->pos + (xb->pos-xc->pos)*0.75f;
               xm->size = xc->size + (xb->size - xc->size)*0.75f;
               xm->u = xc->u + (xb->u - xc->u) *0.75f;

               xm = &tempBeam.vecBeam[ntemp]; ntemp +=1;
               xm->pos = xc->pos + (xb->pos-xc->pos)*0.95f;
               xm->size = xc->size + (xb->size - xc->size)*0.95f;
               xm->u = xc->u + (xb->u - xc->u) *0.95f;
              */

               /*
               //nah this would need to only be done at corners
               //so we need to sample 3 at once
               xq.pos = xc->pos + (xb->pos-xc->pos)*0.5f;
               xq.size = xc->size + (xb->size - xc->size)*0.5f;
               xq.u = xc->u + (xb->u - xc->u) *0.5f;

               for (t=0;t<1.0f;t+=0.5f)
               {
                  xm = &tempBeam.vecBeam[ntemp]; ntemp +=1;
                  xm->pos.x = getBez(xc->pos.x, xq.pos.x, xb->pos.x, t);
                  xm->pos.y = getBez(xc->pos.y, xq.pos.y, xb->pos.y, t);
                  xm->pos.z = getBez(xc->pos.z, xq.pos.z, xb->pos.z, t);
                  xm->size = getBez(xc->size, xq.size, xb->size, t);
                  xm->u = getBez(xc->u, xq.u, xb->u, t);
               }//nextt
                */
             }//nextk

             setSkin(a->skin);
             glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
             drawTrailStrip(tempBeam,ntemp, 1.0f, a->rgba, a->fadeStart, a->fadeEnd);
                continue;
       }//endif
          

     }
     else
     {
       if (a->num > vecBeam.maxBeam)
       { a->num = vecBeam.maxBeam; }
       float ta;
       ta = krand.getRand()*6.28f;
       gamex::xQuat q;
       q.lookAtXYZ(a->p0.x,a->p0.y,a->p0.z, a->p2.x, a->p2.y,a->p2.z);
       q.rotRoll(ta);


       for (k=0;k<a->num;k+=1)
       {
          xc = &vecBeam.vecBeam[k];

          xc->pos.x = getBez(p0.x, p1.x, p2.x, t);
          xc->pos.y = getBez(p0.y, p1.y, p2.y, t);
          xc->pos.z = getBez(p0.z, p1.z, p2.z, t);

          xc->size = abs((sinf(t*-7.0f + a->sine_phase)+1.0f) * a->sine_size) + a->size;

          xc->u = t * a->uv_ratio + a->base_u;

          t+=u;

          if (k>0)
          {  
           // q.rotRoll(krand.getRand2()*0.3f);
            //q.rotRoll(0.3f);
          //  xc->pos += q.getUp() * (a->rand_pow*0.5f+(krand.getRand() * a->rand_pow*0.5f));

            xc->pos.x += krand.getRand2() * a->rand_pow;
            xc->pos.y += krand.getRand2() * a->rand_pow;
            xc->pos.z += krand.getRand2() * a->rand_pow;
          }//endif
       }//nextk
     }//endif

 setSkin(a->skin);
 //  glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
   drawTrailStrip(vecBeam,a->num, 1.0f, a->rgba, a->fadeStart, a->fadeEnd);

   /*
     setSkin(a->skin);
     glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
        drawTrailBeam(vecBeam,a->num, 1.0f, true);

     if (a->whiteStreak)
     {
      glColor4f(1,1,1,1);
         drawTrailBeam(vecBeam,a->num, 0.225f, true);
     }//endif
   */


  }//nexti 
  
 
}//rendersolidbatch

