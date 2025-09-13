#pragma warning (disable : 4786)
#pragma warning (disable : 4244)

#define MINIZ_NO_TIME
#define MINIZ_HEADER_FILE_ONLY
#include "miniz.h"

#include "xCompData.h"


xCompData::xCompData(void)  { compBuff = 0; uncBuff = 0; compSize = 0; uncSize = 0; }
 
 xCompData::~xCompData(void) { clear(); }
 
 void 
 xCompData::clear(void) 
 { 
  if (compBuff != 0) { delete [] compBuff; } compBuff = 0;
  if (uncBuff != 0) { delete [] uncBuff; } uncBuff = 0; 
  compSize = 0; uncSize = 0;  
 }//clear; 
 
 void 
 xCompData::loadRawFile(std::string fname)
 {
  clear();
  FILE * f;
    f = fopen(fname.c_str(), "rb");
    if (f == 0) { return; }
        fseek(f, 0,  SEEK_END);
         uncSize = ftell(f);
         rewind(f);
         uncBuff = new unsigned char[uncSize];
         fread(uncBuff, uncSize, 1, f);
    fclose(f);
    printf("loadrawfile [%s] [%d] \n", fname.c_str(), uncSize );
 }//loadfile

 void 
 xCompData::saveRawFile(std::string fname)
 {
  if (uncSize == 0 || uncBuff == 0) { return; }
   FILE * f;
    f = fopen(fname.c_str(), "wb");
      if (f == 0) { return; }
      fwrite(uncBuff, uncSize, 1, f);
   fclose(f);
 }//saveraw

 
 //compress loaded file 
 void 
 xCompData::compData(void)
 {
  if (uncSize == 0 || uncBuff == 0) { return; }
  if (compSize != 0 || compBuff != 0 ) { return; }
  int err;
   mz_ulong s;
   s = uncSize * 2; //need more size to compress
   compBuff = new unsigned char[s];
   err = mz_compress2(compBuff, &s, uncBuff,  uncSize, 1); 
   compSize = s;
     if (err != MZ_OK) { printf("compress error %d \n", err); } 
 }//compfile

 void 
 xCompData::saveCompFile(std::string fname, std::string info)
 {
  if (compSize == 0 || compBuff == 0) { return; }
  if (uncSize == 0 || uncBuff == 0) { return; }
  FILE * f;
  char buffInfo[256];
  sprintf_s(buffInfo, 256, "%s", info.c_str() );
    f = fopen(fname.c_str(), "wb");
    if (f == 0) { printf("error -- cannot write [%s] \n", fname.c_str() ); return; }
       fwrite(buffInfo, 256, 1, f);
       fwrite(&uncSize, 4, 1, f); 
       fwrite(&compSize, 4, 1, f);
         fwrite(compBuff, compSize, 1, f);
    fclose(f);
 }//savecomp
 
 void 
 xCompData::loadCompFile(std::string fname)
 {
  clear();
  FILE * f; int err;
  char buffInfo[256];
   f = fopen(fname.c_str(), "rb");
   if (f == 0) { return; }
     fread(buffInfo, 256, 1, f);
     fread(&uncSize, 4, 1, f); 
     fread(&compSize, 4, 1, f);
     compBuff = new unsigned char [compSize];
      fread(compBuff, compSize, 1, f);
   fclose(f);   
   uncBuff = new unsigned char [uncSize];
    err = mz_uncompress(uncBuff, &uncSize, compBuff, compSize);
   if (err != MZ_OK) { clear(); }
 }//loadcompfile

 
 void 
 xCompData::loadCompMem(void * mem, int i)
 {
  clear();
  int err;
  char * ptr;
  ptr = (char *) mem;

  char buffInfo[256];
    memcpy(buffInfo, ptr+i, 256); i += 256;
    memcpy(&uncSize, ptr+i, 4); i += 4;
    memcpy(&compSize, ptr+i, 4); i += 4;
     compBuff = new unsigned char [compSize];
    memcpy(compBuff,  ptr+i, compSize);
    
    uncBuff = new unsigned char [uncSize];
    err = mz_uncompress(uncBuff, &uncSize, compBuff, compSize);
   if (err != MZ_OK) { clear(); }
 
 }//loadcompmem
   
   
   
 