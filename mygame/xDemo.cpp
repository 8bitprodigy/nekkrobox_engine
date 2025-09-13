#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch


#pragma once


#include "xDemo.h"

#include "../gamex/stb/dirent.h"


std::string demoMapName = "none"; 
int demoFrame = 0;
int numDemoFrame = 0;
xDemoFrame vecDemo[MAXDEMOFRAME] = {0};

void resetDemo(void)
{
  demoMapName="demo";
  demoFrame = 0;
  numDemoFrame = 0;
  
}//resetdemo



void saveDemoFrame(int i, int kf, int sg, float ax, float ay, float az, float pa, float ya)
{
  if (i < 0) { return; }
  if (i >= MAXDEMOFRAME) { return; }
  xDemoFrame * xd;
  xd = &vecDemo[i];
  xd->keyFlag = kf;
  xd->selGun = sg;
  xd->cx = ax; 
  xd->cy = ay; 
  xd->cz = az;
  xd->pitch = pa;
  xd->yaw = ya;
  
  if (numDemoFrame < i) { numDemoFrame = i; }
}//savedemoframe

xDemoFrame * getDemoFrame(int i)
{
  if (i < 0) { return &vecDemo[0]; }
  if (i >= MAXDEMOFRAME) { return &vecDemo[0]; }
  
  return &vecDemo[i];
}//readframe

void saveDemoFile(std::string fname)
{
  //if demomapname is longer than 256 then wtf we are doing
  //(its even more chars what the filesystem allows still)
  FILE * f;
  char dname[256] = "none";
  sprintf(dname,"%s",demoMapName.c_str());
  f = fopen(fname.c_str(), "wb");
  fwrite(dname, 256,1,f);
  fwrite(&numDemoFrame, 4, 1,f);
  fwrite(vecDemo, numDemoFrame, sizeof(xDemoFrame),f);
  fclose(f);
 
}//savedemofile

void loadDemoMem(void * mem, int i)
{
  char * ptr;
  ptr = (char *) mem;

  char dname[256];

  //HEADER
    memcpy(dname, ptr+i, 256); i += 256;
    memcpy(&numDemoFrame, ptr+i, 4); i += 4;
    memcpy(vecDemo, ptr+i, sizeof(xDemoFrame)*numDemoFrame); i += sizeof(xDemoFrame)*numDemoFrame;

}//loaddemomem

void loadDemoFile(std::string fname)
{
  char * data;  FILE * f; int size;

  f = fopen(fname.c_str(), "rb");
  if (f == 0) { return; }
  fseek(f, 0, SEEK_END);
  size = ftell(f);
  fseek(f, 0, SEEK_SET);
  data = (char*) malloc(size);
  fread(data, size, 1, f);
  fclose(f);

    loadDemoMem(data, 0);
     
  free(data);
}//loaddemofile


