

#pragma once

#define XPATH_H

#include "../../gamex/pugixml/pugixml.hpp"


#include "../../gamex/xMath.h"

struct xPath
{
  gamex::xVec3f * vecPnt;
  gamex::xQuat * vecOri;
  int numNode;
  std::string name;
  
  xPath(void);
  ~xPath(void);
  void clear(void);
  void init(int num);
  
  void readPath(pugi::xml_node &rn);
  void loadPath(std::string fname);

  int readMem(void * mem, int i);
  
  void copyPath(xPath * a);

  
  void getFrame(int i, gamex::xVec3f & retv, gamex::xQuat & retq);

};//xpath 


struct xVecPath
{
public:
  int numPath;
  xPath * vecPath;
public:
  xVecPath(void);
  void clear(void);
  
  void loadXmFile(std::string fname);

  int readMem(void * mem, int i);
  void loadBinFile(std::string fname);

  
  xPath * getPath(std::string name);
};//xVecMdx4












