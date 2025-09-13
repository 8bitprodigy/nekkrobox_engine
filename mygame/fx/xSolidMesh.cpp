/*
#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch
*/
#include "xSolidMesh.h"
#include "../../gamex/oglExt.h"
#include "../../gamex/xSkin.h"


//todo - need a similar one but for additive meshes
//put vecsolid in a struct

#define MAXDRAWBATCH 2048


struct xSolidBatch
{
  xSolid vecSolid[MAXDRAWBATCH];
  xSolid * vecSolidPtr[MAXDRAWBATCH];
  int numBatch;

  xSolidBatch(void);
  void reset(void);
  xSolid * addMesh(xMdx4 * a);
};//xsolidbatch


xSolidBatch::xSolidBatch(void)
{
  numBatch = 0;
}//ctor

void 
xSolidBatch::reset(void)
{ numBatch = 0; }

xSolid * 
xSolidBatch::addMesh(xMdx4 * a)
{
  xSolid * ret;
    ret = &vecSolid[numBatch];
     ret->scale = 1.0f;
     ret->rgba[0] = 1.0f;
     ret->rgba[1] = 1.0f;
     ret->rgba[2] = 1.0f; 
     ret->rgba[3] = 1.0f; //alpha
    
     ret->mesh = a;

  vecSolidPtr[numBatch] = ret;
  
  numBatch += 1; 
  if (numBatch >= MAXDRAWBATCH) { numBatch = MAXDRAWBATCH - 1;}
  return ret;

}//addmesh






xSolidBatch solidMesh;
xSolidBatch solidAddMesh;


void resetSolidMesh(void)
{
  solidMesh.reset();
  solidAddMesh.reset();
}//resetsolidb



xSolid * addSolidMesh(xMdx4 * a)
{ return solidMesh.addMesh(a); }
 

xSolid * addSolidAdd(xMdx4 * a)
{ return solidAddMesh.addMesh(a); }



extern xMdx4 muzzMesh;

xSolid * batchMuzzle(gamex::xVec3f & p, gamex::xQuat & o)
{
 //todo -- fill me
  //printf("%d xSolidAdd.cpp batchMuzzle  no inside yet \n", gt);

  xSolid * a;
  a = addSolidAdd(&muzzMesh);
   a->skin = muzzMesh.skin;
   a->pos = p;
   a->ori = o;

  return a;
}//batchmuzzle




extern void enableLight(void);
extern void disableLight(void);
static void radixSort(xSolid ** vec, int num);


void renderSolidMesh(void)
{

  xSolid ** vec; int num;
  vec = solidMesh.vecSolidPtr;
  num = solidMesh.numBatch;

  radixSort(vec, num);

  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_NORMAL_ARRAY);
  
  enableLight();
    float m[16];
    int i; xSolid * a;
    for (i=0;i<num;i+=1)
    {
      
      a = vec[i];

      if (a->mesh == 0) { continue; }

      setSkin(a->skin);
      glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
      
      glPushMatrix();
        glTranslatef(a->pos.x, a->pos.y,a->pos.z);
        a->ori.setMatrix(m); glMultMatrixf(m);
        glScalef(a->scale.x, a->scale.y, a->scale.z);  

        glNormalPointer(GL_BYTE, 32, &(a->mesh->vecVert[0].rgba));
        glTexCoordPointer(2, GL_FLOAT, 32, &(a->mesh->vecVert[0].u));
        glVertexPointer(3, GL_FLOAT, 32, &(a->mesh->vecVert[0].pos.x));
         glDrawElements(GL_TRIANGLES, a->mesh->drawFace*3, GL_UNSIGNED_INT, a->mesh->vecIndex);
      glPopMatrix();

    }//nexti
  disableLight();
 
  glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);

}//rendersolidbatch






void renderSolidAdd(void)
{
  xSolid ** vec; int num;
 
  vec = solidAddMesh.vecSolidPtr;
  num = solidAddMesh.numBatch;

  radixSort(vec, num);

  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
 // glEnableClientState(GL_NORMAL_ARRAY);
  
  //enableLight();
  float m[16];
  int i; xSolid * a;
  for (i=0;i<num;i+=1)
  {

    a = vec[i];

    if (a->mesh == 0) { continue; }

    setSkin(a->skin);
    glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
    
    glPushMatrix();
      glTranslatef(a->pos.x, a->pos.y,a->pos.z);
      a->ori.setMatrix(m); glMultMatrixf(m);
      glScalef(a->scale.x, a->scale.y, a->scale.z);  

    //  glNormalPointer(GL_BYTE, 32, &(a->mesh->vecVert[0].rgba));
     glTexCoordPointer(2, GL_FLOAT, 32, &(a->mesh->vecVert[0].u));
     glVertexPointer(3, GL_FLOAT, 32, &(a->mesh->vecVert[0].pos.x));
       glDrawElements(GL_TRIANGLES, a->mesh->drawFace*3, GL_UNSIGNED_INT, a->mesh->vecIndex);
    glPopMatrix();

//    drawMesh(a->mesh, a->pos.x, a->pos.y, a->pos.z, &a->ori, 1.0f, 0, 0);
  
  }//nexti
 // disableLight();
 
 // glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);

}//rendersolidaddbatch


static xSolid * tempVec[MAXDRAWBATCH];

static int bucket[256];

//sort solid actors by skin
static void radixSort(xSolid ** vec, int num)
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