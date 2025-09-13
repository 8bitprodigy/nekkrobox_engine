/*
#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch
*/
#include "xActBatch.h"

#define MAXDRAWBATCH 2048

struct xActBatch
{
  xActor * vecPtr[MAXDRAWBATCH];
  int numBatch;
  xActBatch(void);
  void addAct(xActor * a);
  void render(void);
};//xactbatch

xActBatch::xActBatch(void) { numBatch = 0; }
 
void 
xActBatch::addAct(xActor * a)
{ 
  vecPtr[numBatch] = a;
  numBatch += 1;
  if (numBatch >= MAXDRAWBATCH)
  { numBatch = MAXDRAWBATCH - 1; }
}//addact

static void radixSort(xActor ** vec, int num);

void 
xActBatch::render(void)
{

  radixSort(vecPtr, numBatch);
  
  int i; 
  for (i=0;i<numBatch;i+=1)
  { vecPtr[i]->render(); }
  
}//render



xActBatch solidBatch;
xActBatch addBatch;
xActBatch blendBatch;

xActBatch decalBatch;
xActBatch lightBatch;

void resetActBatch(void)
{
 solidBatch.numBatch = 0;
 addBatch.numBatch = 0;
 blendBatch.numBatch = 0;
 
 decalBatch.numBatch = 0;
 lightBatch.numBatch = 0;
}//resetactbatch


static xActor * tempVec[MAXDRAWBATCH];
static int bucket[256];

//sort solid actors by skin
static void radixSort(xActor ** vec, int num)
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


void addSolidBatch(xActor * a) { solidBatch.addAct(a); }
void addAddBatch(xActor * a)   { addBatch.addAct(a);   }
void addBlendBatch(xActor * a) { blendBatch.addAct(a); }

void addDecalBatch(xActor * a) { decalBatch.addAct(a); }
void addLightDecalBatch(xActor * a) { lightBatch.addAct(a); }



void renderSolidBatch(void) { solidBatch.render(); }
void renderAddBatch(void)   { addBatch.render();   }
void renderBlendBatch(void) { blendBatch.render(); }

void renderDecalBatch(void) { decalBatch.render(); }
void renderLightDecalBatch(void) { lightBatch.render(); }







