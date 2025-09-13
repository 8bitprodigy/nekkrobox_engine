#pragma warning (disable : 4996) //vc2010 no longer likes fopen
#pragma warning (disable : 4786)

#include "xVecMdx4.h"


xVecMdx4::xVecMdx4(void)
{
  vecMesh = 0; numMesh = 0;
}//ctor


xMdx4 * 
xVecMdx4::getMesh(std::string name)
{
//todo -- add std map 
  int i;
  for(i=0;i<numMesh;i+=1)
  {
    if (vecMesh[i].name == name)
    { return &vecMesh[i];}
  }//nexti 
 return 0;
}//getmesh 


void
xVecMdx4::clear(void)
{ if (vecMesh!=0){delete [] vecMesh; vecMesh = 0; } numMesh = 0; }

int 
xVecMdx4::readMem(void * mem, int i)
{

  clear();

  char * ptr;
  ptr = (char *) mem;

  i+= 32; //skip header mdx4vec000.. 

  memcpy(&numMesh, ptr+i, 4); i += 4;
  vecMesh = new xMdx4[numMesh];
  int k; char temp[32];
  for (k=0;k<numMesh;k+=1)
  { 
    memcpy(temp, ptr+i, 32); i+=32;
    vecMesh[k].name = temp;
  }//nextk
  for (k=0;k<numMesh;k+=1)
  {
   i = vecMesh[k].readMem(mem, i);
  }//nextk 

  return i;
}//readmem
 
 
void 
xVecMdx4::loadFile(std::string fname)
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

        readMem(data, 0);
         
    free(data);
  }//loadfile 
