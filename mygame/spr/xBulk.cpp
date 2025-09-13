#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch

#pragma once 


#include "../../gamex/oglExt.h"
#include "../../gamex/xDraw.h"
#include "../../gamex/xSkin.h"

#include "../mdx/xRenderFrame.h"

#include "../actor/xActor.h"

#include "xBulk.h"


#define MAXBULK 4096

//todo -- bulkptr for sorting
static xBulk vecBulk[MAXBULK];
static int itBulk = 0;

static xBulk * ptrBulk[MAXBULK];
static xBulk * tempVec[MAXBULK];


void resetBulk(void)
{
 // printf("resetbulk %d \n", itBulk);
  itBulk = 0;
}//resetbulk

xBulk * addBulk(void)
{
  xBulk * ret;
  ret = &vecBulk[itBulk];
  ptrBulk[itBulk] = ret;
  
    ret->mesh = 0;
    ret->skin = 0;
    ret->rgba[0] = 1.0f;
    ret->rgba[1] = 1.0f;
    ret->rgba[2] = 1.0f;
    ret->rgba[3] = 1.0f;
    ret->scale = 1.0f;
  
    ret->altFace = 0;
    ret->altVert = 0;

    ret->part = 0;

  itBulk += 1; if (itBulk >= MAXBULK) { itBulk = MAXBULK - 1; }
  return ret;
}//addbulk

xBulk * addBulkLine(float ax, float ay, float az,    float bx, float by, float bz,  float r)
{
  xBulk * ret;
  ret = addBulk();
  ret->bulkType = BULK_LINE;
   ret->wpos.setValue(ax,ay,az);
   ret->wori.setValue(bx,by,bz, r);
   ret->blendType = B_BLEND_ADD;

   return ret;
}//addline


xBulk * addBulkMesh(xMdx4 * mesh, float ax, float ay, float az, 
                    gamex::xQuat * ori, float scale)
{
  xBulk * ret;
    ret = addBulk();
    ret->bulkType = BULK_MESH;
    ret->wpos.setValue(ax,ay,az);
    ret->wori = *ori;
//    if (ori != 0) { ret->ori = *ori; }
    ret->scale = scale;

    ret->altFace = 0;
    ret->altVert = 0;

    ret->mesh = mesh;
    ret->startIndex = 0;
    ret->numIndex = mesh->numFace * 3;

  return ret;
}//addmesh


xBulk * addBulkSprite(float ax, float ay, float az, float r, float ang)
{
  xBulk * ret;
     ret = addBulk();
     ret->bulkType = BULK_SPRITE;
     ret->wpos.setValue(ax,ay,az);
     ret->rad = r;
     ret->ang = ang;
     ret->blendType = B_BLEND_TRANSP;

  return ret;
}//addbulkspr



extern xActor * getAct(int id);

xBulk * addBulkPart(xPart * p)
{
  xBulk * ret;
    ret = addBulk();
    ret->bulkType = BULK_PART;
    ret->wpos.setValue(p->cx, p->cy, p->cz);
    ret->rgba[0] = p->rgba[0];
    ret->rgba[1] = p->rgba[1];
    ret->rgba[2] = p->rgba[2];
    ret->rgba[3] = p->rgba[3];
    ret->part = p;

    if (p->blend == 0) { ret->blendType = B_BLEND_ADD; }
    else if (p->blend == 1) { ret->blendType = B_BLEND_TRANSP;  }
    else { ret->blendType = B_BLEND_NONE; } //useful for testing

    xSprite * spr; 
    if (p->spr != 0) { ret->skin = p->spr->skin; }
    else if (p->anim != 0) { 
      spr = getAnimSpr(p->anim, p->frame); 
      if (spr != 0) { ret->skin = spr->skin;  }
      else { ret->skin = 0; }
    }
    else { ret->skin = 0;  }

   //relative to actor hack
   xActor * xa;
      xa = getAct(p->parentAct);
      if (xa != 0)  { ret->wpos += xa->wpos; }

  return ret;
}//addbulkpart

void addBulkVecPart(xPart * vec, int num)
{
  int i; xPart * p;
  for (i=0;i<num;i+=1)
  {
    p = &vec[i];
    if (p->hp <= 0.0f) { continue; }
    addBulkPart(p);
  }
}//addbulkvec


extern xRenderFrame wrend;

static void bulkLine3(float ax, float ay, float az,  float bx, float by, float bz,  float size)
{
  gamex::xVec3f vecVert[4];
  gamex::xVec3f p0, p1;
  gamex::xVec3f dir, wx, tang;

    p0.setValue(ax,ay,az);
    p1.setValue(bx,by,bz);
   
   tang = p0 - p1;
     
   dir = p0 - wrend.camPos;
    wx.setCross(tang, dir); wx.normalise(); wx *= size;
     vecVert[0] = p0 +wx;    vecVert[2] = p0 -wx;  
   
   dir = p1 - wrend.camPos;
   wx.setCross(tang, dir);   wx.normalise(); wx *= size;
     vecVert[1] = p1 + wx;   vecVert[3] = p1 - wx;  
     
  glBegin(GL_TRIANGLE_STRIP);
     glTexCoord2f(0.0f, 1.0f); glVertex3fv(&vecVert[0].x);
     glTexCoord2f(1.0f, 1.0f); glVertex3fv(&vecVert[1].x);
     glTexCoord2f(0.0f, 0.0f); glVertex3fv(&vecVert[2].x);
     glTexCoord2f(1.0f, 0.0f); glVertex3fv(&vecVert[3].x);
   glEnd();   

}//drawline3

extern void drawMesh2(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori, float scalef,  gamex::xVec3f * altVert,
              int * altFace, int startIndex, int numIndex );


void drawBulkSprite(float ax, float ay, float az, float rad, float ang)
{

  float u0,v0,u1,v1;
  float aw, ah;
  aw = rad;
  ah = rad;

  u0=0.0f; v0=0.0f;
  u1=1.0f; v1=1.0f;

  glPushMatrix();
      glTranslatef(ax,ay,az);  
       glMultMatrixf(wrend.partMat); 
        glRotatef((ang*57.29f), 0, 0, 1.0f);
           glBegin(GL_TRIANGLE_STRIP); 
             glTexCoord2f(u1, v1);    glVertex3f(aw, -ah, 0);   //0
             glTexCoord2f(u1, v0);    glVertex3f(aw, ah, 0);   //2
             glTexCoord2f(u0, v1);    glVertex3f(-aw, -ah, 0); //1
             glTexCoord2f(u0, v0);    glVertex3f(-aw, ah, 0); //3
           glEnd();
   glPopMatrix();
}//drawbulksprite


//todo -- lot of room for optimisation on this one
void drawBulkPart(xPart * a)
{
  int i;  xSprite * spr;   float aw, ah;
  gamex::xVec3f w, wx;    gamex::xVec3f front;
  float * mat;

  mat = wrend.partMat;
   front.setValue(mat[2], mat[6], mat[10]);     

    if (a->hp < 0.0f) { return; }
    if (a->anim == 0) { spr = a->spr; }
    else { spr = getAnimSpr(a->anim, a->frame); }

    float ax,ay,az;
    ax = a->cx; ay = a->cy; az= a->cz;

    /*
    //relative to actor (hack)
    if (a->parentAct >0)
    {
      xActor * xa;
      xa = getAct(a->parentAct);
      if (xa != 0) 
      { 
        ax += xa->wpos.x;
        ay += xa->wpos.y; 
        az += xa->wpos.z; 
      // printf("parentact %d : %d --  %0.2f %0.2f %0.2f \n",i,a->parentAct ,ax,ay,az);
      }
    }//endif
*/

    //todo 
    //skip render if too big and  close to camera
    
    if (spr==0) 
    { 
     // setSkin(0);
      aw = 8.0f * a->scale; ah = 8.0f *a->scale;
        // glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
      glPushMatrix();
           glTranslatef(ax,ay,az);  
           if (a->spec == 1) { glRotatef(90, 1.0f, 0.0f, 0.0f); }
           else              { glMultMatrixf(mat); }
            glRotatef((a->ang*57.29f), 0, 0, 1.0f);
               glBegin(GL_TRIANGLE_STRIP); 
                 glVertex3f(aw, -ah, 0);   //0
                 glVertex3f(aw, ah, 0);   //2
                 glVertex3f(-aw, -ah, 0); //1
                 glVertex3f(-aw, ah, 0); //3
               glEnd();
         glPopMatrix();
    }
    else
    {

      //todo -- is the uv coords right?
      //or it should be u0 u1 u0 u1? (like in xscreen)
      // test it sometime with some sprite
    
     bool mirh, mirv;
     mirh = (a->drawMir & 1) > 0;
     mirv = (a->drawMir & 2) > 0;

     aw = spr->w * 0.5f*a->scale;
     ah = spr->h * 0.5f*a->scale;
    // setSkin(spr->skin);
    // glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);

      if (a->spec == 2)
      {  
         w.setValue(a->vx, a->vy, a->vz);
         w.normalise();
            wx.setCross(w, front);
            wx.normalise();
            wx *= a->sp2_size * a->scale;

            glBegin(GL_TRIANGLE_STRIP); 
               glTexCoord2f(spr->u1, spr->v1);    glVertex3f(ax-wx.x, ay-wx.y, az-wx.z);   //0
               glTexCoord2f(spr->u1, spr->v0);    glVertex3f(ax+wx.x, ay+wx.y, az+wx.z);   //2
  
               w *= a->sp2_length * a->scale; 
               w.x += ax; w.y += ay; w.z += az;

               glTexCoord2f(spr->u0, spr->v1);    glVertex3f(w.x-wx.x, w.y-wx.y,  w.z-wx.z); //1
               glTexCoord2f(spr->u0, spr->v0);    glVertex3f(w.x+wx.x, w.y+wx.y,  w.z+wx.z); //3
            glEnd();
            return;
        /*
           
     //  w = *p1 - *p0;
      w.normalise();
    
      wx.setCross(w, front);
      wx.normalise();
      wx *= a->size;

      vecVert[n].pos = a->pos - wx;  
      vecVert[n+1].pos = a->pos + wx;  
      
       w *= a->length; //not based on velocity      
        w += a->pos;

      vecVert[n+2].pos = w - wx;  
      vecVert[n+3].pos = w + wx;  
      */

      
      }//endif


      glPushMatrix();
           glTranslatef(ax,ay,az);  
           if (a->spec != 1) { glMultMatrixf(mat); }
           if (a->spec == 1) { glRotatef(90, 1.0f, 0.0f, 0.0f);  }
            glRotatef((a->ang*57.29f), 0, 0, 1.0f);
               glBegin(GL_TRIANGLE_STRIP); 

               //todo -- convoluted mirv mirh
               //mirv?spr->v0:spr->v1 etc
               if (mirv)
               {
                 glTexCoord2f(spr->u1, spr->v0);    glVertex3f(aw, -ah, 0);   //0
                 glTexCoord2f(spr->u1, spr->v1);    glVertex3f(aw, ah, 0);   //2
                 glTexCoord2f(spr->u0, spr->v0);    glVertex3f(-aw, -ah, 0); //1
                 glTexCoord2f(spr->u0, spr->v1);    glVertex3f(-aw, ah, 0); //3
               }
               else
               {
                 glTexCoord2f(spr->u1, spr->v1);    glVertex3f(aw, -ah, 0);   //0
                 glTexCoord2f(spr->u1, spr->v0);    glVertex3f(aw, ah, 0);   //2
                 glTexCoord2f(spr->u0, spr->v1);    glVertex3f(-aw, -ah, 0); //1
                 glTexCoord2f(spr->u0, spr->v0);    glVertex3f(-aw, ah, 0); //3
               }//endif

               glEnd();
         glPopMatrix();
    }//endif
}//drawpart
              

//for now use this on all of them ..
//todo -- could use squared one shifted or something (?)              
static float getMag(float ax, float ay, float az)
{ return sqrtf(ax*ax+ay*ay+az*az); }

static void radixSort(xBulk ** vec, int num);

void sortBulk(void)
{
  int i; int num; xBulk * a;
  float d;
  gamex::xVec3f cpos;
    
  num = itBulk;
  cpos = wrend.camPos;
  
  for (i=0;i<num;i+=1)
  {
    a = &vecBulk[i];
    d = getMag(cpos.x - a->wpos.x,  cpos.y - a->wpos.y,   cpos.z - a->wpos.z);
//     a->sortCode =  0x0FFffFF - (int) (d.getMagSqr() * 0.1f);   
    a->sortCode =  0x00FFffFF -  (int(d) & 0x00FFffFF);
  //0x00FFffFF == 16777215  max   --   4095  squared 
  
    //use different sorting for planes? (get closest point to plane.. something?)
  
  }//nexti 
  
  //http://www.binaryhexconverter.com/hex-to-decimal-converter
  
  //ptrbulk is built on addbulk 
  radixSort(ptrBulk, num);
  
  
}//sortbulk

static int bucket[256];

static void radixSort(xBulk ** vec, int num)
  {
    int i;    int shift;    shift = 0;
    while (shift < 32)
    {      
      memset(bucket, 0, 1024);
      for (i = 0; i < num; i++) { bucket[(vec[i]->sortCode >> shift) & 0xFF]++; }
      for (i = 1; i < 256; i++) {  bucket[i] += bucket[i - 1];  }     
      for (i = num - 1; i >= 0; i--)   { tempVec[--bucket[(vec[i]->sortCode >> shift) & 0xFF]] = vec[i];   }
      for (i = 0; i < num; i++) {  vec[i] = tempVec[i]; }
      shift +=  8;     
    }//wend
  }//radixsort 
              

void renderBulk(void)
{
  int i;
  int num;
  xBulk * a;
  xMdx4 * mesh;
  int blend;
  
  //todo -- bulk renders need some optimisation after all
  //at least blending seems to make it haywire
  //(will it be considerably slower in release?)
  //return;
  
  num = itBulk;
  
  for (i=0;i<num;i+=1)
  {
  
    //a = &vecBulk[i];
    a = ptrBulk[i];

    //mesh = a->mesh;
  
    glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
  
  //todo -- different skin for different channel
    setSkin(a->skin);
    
    blend = a->blendType;
    if (blend == B_BLEND_NONE)       { glDisable(GL_BLEND); }
    else if (blend == B_BLEND_ADD)   { glEnable(GL_BLEND);   glBlendFunc(GL_SRC_ALPHA, GL_ONE); }
    else if (blend == B_BLEND_TRANSP){ glEnable(GL_BLEND);  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); }
  
    if (a->bulkType == BULK_PART)
    {
      drawBulkPart(a->part);
      continue;
    }//bulkpart

    if (a->bulkType == BULK_LINE)
    {
        bulkLine3(a->wpos.x, a->wpos.y, a->wpos.z,  
          a->wori.x, a->wori.y, a->wori.z,  a->wori.w);    
        continue;
    }//bulkline

    if (a->bulkType == BULK_MESH)
    {
      drawMesh2(a->mesh, a->wpos.x, a->wpos.y, a->wpos.z, &a->wori, a->scale,
        a->altVert, a->altFace, a->startIndex, a->numIndex);
       continue;
    }//bulkmesh

    if (a->bulkType == BULK_SPRITE)
    {
      drawBulkSprite(a->wpos.x, a->wpos.y, a->wpos.z, a->rad, a->ang);
      continue;
    }
  
  }//nexti
  
  //reset rendering state
  setSkin(0);
  glDisable(GL_BLEND);

}//renderbulk
