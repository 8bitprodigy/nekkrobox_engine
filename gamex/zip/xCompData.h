
#pragma once 

#include <string>

#define XCOMPDATA_H

struct xCompData
{
public:
 unsigned long compSize;
 unsigned long uncSize;
 unsigned char * compBuff;
 unsigned char * uncBuff;
 
public:
 xCompData(void);
 ~xCompData(void);
 
  void clear(void); 
  
  void loadRawFile(std::string fname);
  void saveRawFile(std::string fname);
  
  void compData(void);
  
  void saveCompFile(std::string fname, std::string info);
  void loadCompFile(std::string fname);
  
  void loadCompMem(void * mem, int i);

  
  
};//xcompdata

