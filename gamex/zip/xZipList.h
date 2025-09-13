#pragma once

#include "xZip.h"

#define MAXZIP 32

class xZipList
{
public:
  xZip vecZip[MAXZIP];
  int numZip;

public:  
  xZipList(void);

  void addZip(std::string fname);
  
  bool isExist(std::string fname);
  
  void * getData(std::string fname, int * size=0);
  
};//ziplist

xZipList::xZipList(void)
{
  numZip = 0;
  
}//ctor



void 
xZipList::addZip(std::string fname)
{
  //todo error
  if (numZip >= MAXZIP) { return; }

  xZip * a;
  a = &vecZip[numZip];
  a->setFile(fname);
  
  //todo error 
  if (a->bExist == false) { return; }
  
  numZip += 1;  
  
}//addzip



void * 
xZipList::getData(std::string fname, int * size)
{
  //go backwards (last added is highest prio)
  int i; void * data; 
  data = 0;
  for (i=numZip-1; i>=0; i-=1)
  {
    data = vecZip[i].getData(fname, size);
    if (data != 0) { return data; }
  }//nexti
  return 0;
}//getdata 




bool 
xZipList::isExist(std::string fname)
{
  int i;
  for (i=0;i<numZip;i+=1)
  { if (vecZip[i].isExist(fname)) { return true; } }
  return false;
}//isexist

  

 



