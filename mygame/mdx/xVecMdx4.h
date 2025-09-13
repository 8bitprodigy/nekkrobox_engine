

#pragma once

#define XVECMDX4_H

#include "xMdx4.h"

struct xVecMdx4
{
public:
  int numMesh;
  xMdx4 * vecMesh;
public:
  xVecMdx4(void);
  void clear(void);
  
  int readMem(void * mem, int i);
  void loadFile(std::string fname);
  
  xMdx4 * getMesh(std::string name);
};//xVecMdx4
