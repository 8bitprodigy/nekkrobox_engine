/*
#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch
*/
#include "xWaterBatch.h"

#define MAXWATERBATCH 64

static xActor * vecWatPtr[MAXWATERBATCH];
static int numBatch = 0;

static xActor * tempVec[MAXWATERBATCH];

static int bucket[256];

//sort  actors by skin (height?)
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

void resetWaterBatch(void)
{
  numBatch = 0;
}//resetWaterb

void addWaterBatch(xActor * a)
{
  vecWatPtr[numBatch] = a;
  numBatch += 1; 
  if (numBatch >= MAXWATERBATCH) { numBatch = MAXWATERBATCH - 1;}
}//addWaterb

void renderWaterBatch(void)
{

  radixSort(vecWatPtr, numBatch);
  
  int i; 
  for (i=0;i<numBatch;i+=1)
  { vecWatPtr[i]->render(); }
  
}//renderWaterbatch


