#pragma once


class xActor;


struct xCell
{
  xActor ** vecObj;
  int numObj;
  int maxObj;
  xCell(void);
  ~xCell(void);
  void clear(void);
  void incSize(int num);
  void addObj(xActor * a);
  void remObj(xActor * a);
};//xcell



struct xGrid
{
  float cx, cy;
  float cw, ch;
  int mw, mh;
  xCell * vecCell;
  xGrid(void);
  ~xGrid(void);
  void clear(void);
  void init(void);
  xCell * getCell(int ax, int ay);
  bool addObj(xActor * a, float ax, float ay, float aw, float ah);
  int rectQuery(float ax, float ay, float aw, float ah, xCell ** vret, int it, int maxit);
};//xgrid



#define MAXQUERY 512

struct xMultiGrid
{
  xCell topCell;
  xGrid vecGrid[3];
  xCell * vecCell[MAXQUERY]; //resultofquery

  void init(float posx, float posy, float gridw, float gridh, float mincellx, float mincelly);
  int rectQuery(float ax, float ay, float aw, float ah);

  void putInXY(xActor * a);
  void putInXZ(xActor * a);
  
};//xmultigrid







