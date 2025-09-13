/*
#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch
*/
#include "xSprBatch.h"

#include "../../gamex/oglExt.h"
#include "../../gamex/xSkin.h"

#include "../mdx/xMeshLib.h"
#include "../mdx/xDynMesh.h"

/*
struct xSprBatch
{
  float cx,cy,cz;
  float ang;
  float scale;
  xSprite * xs;
  float rgba[4];
  int skin; //sorting
};//xsbatch
*/

#define MAXDRAWBATCH 8192

static xDynMesh dynSprMesh(MAXDRAWBATCH*6, MAXDRAWBATCH*4);
  
static xSprBatch vecSolid[MAXDRAWBATCH];
static xSprBatch * vecSolidPtr[MAXDRAWBATCH];
static int numBatch = 0;

static xSprBatch * tempVec[MAXDRAWBATCH];

static int bucket[256];

//sort batched sprite by skin
static void radixSort(xSprBatch ** vec, int num)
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

void resetSprBatch(void)
{
  numBatch = 0;
}//resetsolidb

static xSprBatch notFound;

xSprBatch * addSprBatch(xSprite * xs, float ax, float ay, float az)
{
  if (xs == 0) { return &notFound; } //not possibly the best way to deal with errors

  //return 0;
  //vecSolidPtr[numBatch] = a;
  xSprBatch * ret;
  ret = &vecSolid[numBatch];
  ret->scale = 1.0f;
  ret->rgba[0] = 1.0f;
  ret->rgba[1] = 1.0f;
  ret->rgba[2] = 1.0f;
  vecSolidPtr[numBatch] = ret;
//  printf("ret %d \n",ret);

  ret->xs = xs;
  ret->skin = xs->skin;
  ret->cx = ax;
  ret->cy = ay;
  ret->cz = az;
  ret->ang = 0.0f;

  ret->cw = xs->ow;
  ret->ch = xs->oh;
  
  numBatch += 1; 
  if (numBatch >= MAXDRAWBATCH) { numBatch = MAXDRAWBATCH - 1;}
  return ret;
}//addsolidb

extern xSprite * getAnimSpr(xAnim * a, float curFrame);
extern xSprite * getSpr(std::string wname);

void addPartBatch(xPartMan * pman)
{
 int i;
 xSprBatch * batch; 
 xPart * p;
 xPart * vec;



 vec = pman->vecPart;
 for (i=0;i<MAXPART;i+=1) 
 {
   p = &vec[i];

   if (p->hp <= 0.0f) { continue; }
 
    batch = &vecSolid[numBatch];
  
    batch->xs = 0;
    //batch->xs = getSpr("shard");
      if (p->anim == 0) { batch->xs = p->spr; }
      else { batch->xs = getAnimSpr(p->anim, p->frame); }

    if (batch->xs == 0) { continue; }

      batch->cw = batch->xs->ow;
      batch->ch = batch->xs->oh;
      batch->cx = p->cx;
      batch->cy = p->cy;
      batch->cz = p->cz;
      batch->rgba[0] = p->rgba[0];
      batch->rgba[1] = p->rgba[1];
      batch->rgba[2] = p->rgba[2];
      batch->scale = p->scale;
      batch->ang = p->ang;


    vecSolidPtr[numBatch] = batch;
    numBatch += 1; 
    if (numBatch >= MAXDRAWBATCH) { return;}
 }//nexti

}//addpartbatch



//extern float sprMat[16];

extern int gt;

void renderSprBatch(float * mat)
{
 

  radixSort(vecSolidPtr, numBatch);


  int prevSkin;
  int i; xSprBatch * a;
  xSprite * xs;
  mVertx m0, m1, m2, m3;
  float ca, sa;
  float rx,ry;
  float raw0, raw1, raw4, raw5, raw8, raw9;
  float caxw, sayw, saxw, cayw;
  float cw,ch;  

    raw0=mat[0];    raw1=mat[4];
    raw4=mat[1];    raw5=mat[5];
    raw8=mat[2];    raw9=mat[6];

    m0.rgba = 0xFFffFFff;
    m1.rgba = 0xFFffFFff;
    m2.rgba = 0xFFffFFff;
    m3.rgba = 0xFFffFFff;

    //debug -- until most things use this
   // m1.rgba = m2.rgba = m3.rgba = m0.rgba = dynSprMesh.getCol(0.85f,0.15f,0.15f,1.0f);


  prevSkin = -1;

  dynSprMesh.reset();

  int numDraw = 0;

  for (i=0;i<numBatch;i+=1)
  {
    a = vecSolidPtr[i];
    xs = a->xs;
    if (xs==0){continue;}

    if (xs->skin != prevSkin)
    {
      if (i>0) 
      {
       setSkin(prevSkin);
        drawMeshColor(&dynSprMesh.mesh, 0,0,0, 0, 1.0f);
        dynSprMesh.reset();

        numDraw += 1;
      }//endif3
      prevSkin = xs->skin;
    }//endif
  
    
     //cw = xs->w * a->scale * 0.5f;
     //ch = xs->h * a->scale * 0.5f;
    cw = a->cw * a->scale * 0.5f;
    ch = a->ch * a->scale * 0.5f;

     ca = cosf(a->ang);      sa = sinf(a->ang);  
     caxw = ca*cw;        sayw = sa*ch;
     saxw = sa*cw;        cayw = ca*ch;



    rx = -caxw+sayw;  ry = -saxw-cayw;
      m0.pos.x = raw0*rx + raw1*ry + a->cx;
      m0.pos.y = raw4*rx + raw5*ry + a->cy;
      m0.pos.z = raw8*rx + raw9*ry + a->cz;
    
    rx = caxw +sayw;  ry = saxw-cayw;
      m1.pos.x = raw0*rx + raw1*ry + a->cx;
      m1.pos.y = raw4*rx + raw5*ry + a->cy;
      m1.pos.z = raw8*rx + raw9*ry + a->cz;
    
    rx = -caxw-sayw;  ry = -saxw+cayw;
      m2.pos.x = raw0*rx + raw1*ry + a->cx;
      m2.pos.y = raw4*rx + raw5*ry + a->cy;
      m2.pos.z = raw8*rx + raw9*ry + a->cz;
                
    rx = caxw-sayw;    ry = saxw+cayw;
      m3.pos.x = raw0*rx + raw1*ry + a->cx;
      m3.pos.y = raw4*rx + raw5*ry + a->cy;
      m3.pos.z = raw8*rx + raw9*ry + a->cz; 

      m0.u = xs->u0; m0.v = xs->v1;
      m1.u = xs->u1; m1.v = xs->v1;
      m2.u = xs->u0; m2.v = xs->v0;
      m3.u = xs->u1; m3.v = xs->v0;

      m1.rgba = m2.rgba = m3.rgba = m0.rgba = dynSprMesh.getCol(a->rgba[0], a->rgba[1], a->rgba[2], 1.0f);
      
    dynSprMesh.addQuad(m0,m1,m2,m3);


/*
    setSkin(xs->skin);
    glColor4f(1,1,1,1);
    glColor4f(1,0,0,1);

    //todo -- actually add the batching 

    float cw, ch;
    float u0,v0,u1,v1;
     u0 = xs->u0; 
     v0 = xs->v0;
     u1 = xs->u1;
     v1 = xs->v1;
     cw = xs->w * a->scale;
     ch = xs->h * a->scale;

      cw*=0.5f; ch*=0.5f;
       glPushMatrix();
         glTranslatef(a->cx, a->cy, a->cz);  
         glMultMatrixf(mat);
          glRotatef((a->ang*57.29f), 0, 0, 1.0f);
             glBegin(GL_TRIANGLE_STRIP); 
                glTexCoord2f(u1, v1);  glVertex3f(cw, -ch, 0);   //0
                glTexCoord2f(u1, v0);  glVertex3f(cw, ch, 0);   //2
                glTexCoord2f(u0, v1);  glVertex3f(-cw, -ch, 0); //1
                glTexCoord2f(u0, v0);  glVertex3f(-cw, ch, 0); //3
             glEnd();
       glPopMatrix();
       */

  }//nexti

  if (dynSprMesh.itFace > 0)
  {
    setSkin(prevSkin);
        drawMeshColor(&dynSprMesh.mesh, 0,0,0, 0, 1.0f);
    numDraw += 1;
  }//endif

  //todo -- so far because of the atlas we only got a single draw
  //printf("%d numDraw %d \n", gt, numDraw);

  
}//rendersolidbatch

