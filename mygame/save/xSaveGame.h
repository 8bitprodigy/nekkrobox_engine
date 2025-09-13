

#pragma once

#include <string>

#include "../../gamex/xMath.h"

#include "../xWalk5.h"

//#include "xPathFind.h"

//todo -- write selection too?
//need to write groups for sure..

struct xVecOpt;
struct xDecalList;

struct xDecMesh;

class xMdx4;
class xColMesh;
//class  xWalker; ?
class  xScreen;

struct xAnimObj;

struct xPath;

class xSkel;

struct xVecChunk;


struct xSaveInfo
{
  bool isSaveMode(void); 
  bool isLoadMode(void);



  void setBool(std::string name,  bool & v);
  void setInt(std::string name,   int & v);
  void setIntAdv(std::string name,   int & v, int def);
  void setFloat(std::string name, float & v);
  void setStr(std::string name, std::string & v);

  void setVecInt(std::string name, int * vec, int num);
  void setVecFloat(std::string name, float * vec, int num);


  void setMapInt(std::string name, std::map <std::string, int> * map);

  void setVec3f(std::string name, gamex::xVec3f & v);
  void setQuat(std::string name, gamex::xQuat & v);


  void setVecOpt(std::string name, xVecOpt * vopt);
  

  void setDecalList(std::string name, xDecalList * a);

//  void setPath(std::string name, tdVecPath & path);

   void setMdx(std::string name, xMdx4 * mdx);

   void setDecMesh(std::string name, xDecMesh * mesh);


  void setMdxPtr(std::string name, xMdx4 ** mdx);
//  void setColMeshPtr(std::string name, xColMesh ** cmesh);
  void setAnimObjPtr(std::string name, xAnimObj ** obj);

  void setWalk5(std::string name, xWalk5 & walk);
  void setScreen(std::string name , xScreen & screen);
  
  void setSkel(std::string name, xSkel * skel); //rem: not full skel 
  
  void setPath(std::string name, xPath * p);

  void setVecChunk(std::string name, xVecChunk * v);


};//xsaveinfo



extern void saveGame(std::string fname);
extern void loadGame(std::string fname);


