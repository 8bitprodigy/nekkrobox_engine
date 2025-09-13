#pragma warning (disable : 4786)

#include <math.h>

#include "xMultiGrid.h"
#include "xActor.h"


xCell::xCell(void)
{ vecObj=0; numObj=0; maxObj =0; }

xCell::~xCell(void) { clear(); }


void
xCell::clear(void)
{ if (vecObj!=0) { delete [] vecObj; } vecObj = 0; maxObj=0; }

void
xCell::incSize(int num)
{
  if (maxObj >= num){ return; }
  int i;
  xActor ** temp;
  maxObj += 16; if (maxObj<num){maxObj=num;}
  temp = new xActor*[maxObj];
  for (i=0;i<numObj;i+=1)
  { temp[i] = vecObj[i]; }
  if (vecObj!=0) { delete [] vecObj; }
  vecObj = temp;
  //printf("incsize %d \n", maxObj);
}//checksize

void
xCell::addObj(xActor * a)
{ 
  if (a->cell == this) { return; }
  if (a->cell != 0) { a->cell->remObj(a); }
  a->cell = this;
  a->cellid = numObj;
  incSize(numObj+1); vecObj[numObj] = a; numObj += 1;  
}//addobj

void
xCell::remObj(xActor * a)
{ 
  /*
  //store position in cell(?)
  int i;
  for (i=0;i<numObj;i+=1)
  { if (vecObj[i] == a)
    { vecObj[i] = vecObj[numObj-1]; numObj-=1;  }
  }//nexti
  */

  //for the trick to delete also need to update the last element with new cellid

  if (a->cell != this) { return; }
  xActor * b;
  //if (a->cellid > numObj) { printf("ERROR %d %d \n", a->cellid, numObj); return; }
  b = vecObj[numObj-1]; if (b!=0){b->cellid=a->cellid; }
  vecObj[a->cellid] = vecObj[numObj-1]; numObj-=1;  
  a->cell = 0; a->cellid = -1;
}//remobj







xGrid::xGrid(void) 
{ cx=0;cy=0; cw=64;ch=64;mw=0;mh=0; vecCell=0; }

xGrid::~xGrid(void) { clear(); }


void
xGrid::clear(void)
{
  if (vecCell!=0){delete[] vecCell;}
  vecCell=0;
}//clear

void
xGrid::init(void)
{
  clear();
  if (mw<1) {mw=1;}
  if (mh<1) {mh=1;}
  int num; num=mw*mh;
  vecCell = new xCell[num];
}//init

xCell *
xGrid::getCell(int ax, int ay)
{
  if (ax<0||ax>=mw||ay<0||ay>=mh) { return 0; }
  return &vecCell[ax+(ay*mw)];
}//getcell

bool 
xGrid::addObj(xActor * a, float ax, float ay, float aw, float ah)
{
  int tx, ty; xCell * c;
  ax-=cx; ay-=cy;
  tx = (int) floorf(ax/cw); if (tx != (int)floorf((ax+aw)/cw) ) { return false; }
  ty = (int) floorf(ay/ch); if (ty != (int)floorf((ay+ah)/ch) ) { return false; }
  if (tx<0||tx>=mw){return false;}
  if (ty<0||ty>=mh){return false; }
  c = &vecCell[tx+(ty*mw)];
  c->addObj(a);
  return true;
}//addobj

int 
xGrid::rectQuery(float ax, float ay, float aw, float ah, xCell ** vret, int it, int maxit)
{
//  xCell * a;
  int sx, sy, ex, ey;
  int yt, i, k;

  if (it >= maxit) { return it; }

  sx = (int) floorf((ax-cx)/cw);
  sy = (int) floorf((ay-cy)/ch);
  ex = (int) floorf(((ax+aw)-cx)/cw)+1;
  ey = (int) floorf(((ay+ah)-cy)/ch)+1;
  if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}
  if (ex < 0) { return it; } if (ey < 0) { return it; }
  if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}
  if (sx > mw) { return it; } if (sy > mh) { return it; }

  for (i=sy;i<ey;i+=1)
  {
    yt = i * mw;
    for (k=sx;k<ex;k+=1)
    {
      if (vecCell[k+yt].numObj<=0) { continue; }
      vret[it] = &vecCell[k+yt];
      it += 1; if (it >= maxit) { return it; }
    }//nextk
  }//nexti
  return it;
}//rectquery





void 
xMultiGrid::init(float posx, float posy, float gridw, float gridh, float mincellx, float mincelly)
{
  int i; xGrid * xg;
  float cw, ch;
  cw = mincellx; ch = mincelly;

  for (i=0;i<3;i+=1)
  {
    xg = &vecGrid[i];
    xg->clear();
   xg->mw = (int) floorf(gridw/cw)+1;
    xg->mh = (int) floorf(gridh/ch)+1;
    xg->cx = posx; xg->cy = posy;
    xg->cw = cw; xg->ch = ch;

    //make top grid offset a bit different (so less actor ends up in topcell)
    if (i == 1) { xg->cx -= cw*0.25f; xg->cy -= ch*0.25f; xg->mw+=1; xg->mh+=1; }
    if (i == 2) { xg->cx -= cw*0.25f; xg->cy -= ch*0.25f; xg->mw+=1; xg->mh+=1; }

    xg->init();
  
    cw *= 2.0f;
    ch *= 2.0f;

  }//nexti
}//init


int 
xMultiGrid::rectQuery(float ax, float ay, float aw, float ah)
{
 int ret;
 ret = 1;
 vecCell[0] = &topCell;
 ret = vecGrid[0].rectQuery(ax, ay, aw, ah, vecCell, ret, MAXQUERY); 
 ret = vecGrid[1].rectQuery(ax, ay, aw, ah, vecCell, ret, MAXQUERY); 
 ret = vecGrid[2].rectQuery(ax, ay, aw, ah, vecCell, ret, MAXQUERY); 
 return ret;
}//rectquery


void 
xMultiGrid::putInXY(xActor * a)
{
  if (vecGrid[0].addObj(a, a->cx-a->xrad, a->cy-a->yrad, a->xrad+a->xrad, a->yrad+a->yrad)) { return; }
  if (vecGrid[1].addObj(a, a->cx-a->xrad, a->cy-a->yrad, a->xrad+a->xrad, a->yrad+a->yrad)) { return; }
  if (vecGrid[2].addObj(a, a->cx-a->xrad, a->cy-a->yrad, a->xrad+a->xrad, a->yrad+a->yrad)) { return; }
  topCell.addObj(a);
}//putinxy

void 
xMultiGrid::putInXZ(xActor * a)
{
  if (vecGrid[0].addObj(a, a->cx-a->xrad, a->cz-a->zrad, a->xrad+a->xrad, a->zrad+a->zrad)) { return; }
  if (vecGrid[1].addObj(a, a->cx-a->xrad, a->cz-a->zrad, a->xrad+a->xrad, a->zrad+a->zrad)) { return; }
  if (vecGrid[2].addObj(a, a->cx-a->xrad, a->cz-a->zrad, a->xrad+a->xrad, a->zrad+a->zrad)) { return; }
  topCell.addObj(a);
}//putinxy




/*

void putInGrid(xObj * a)
{
  mgrid.putInXY(a);
}



void checkNear(float ax, float ay, float aw, float ah)
{
  xObj * a; xCell * c;
  xCell ** vcell;
  int i; int k; int num;
  num = mgrid.rectQuery(ax,ay, aw, ah);
  //printf("num %d \n", num);

  setSkin(0);
  glColor3f(0,1,0);
  xDraw::lineRect2(ax,ay,aw,ah);

  vcell = mgrid.vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
     // printf("k %d  %d \n", k, a->cellid);
      
      if (a->cx+a->xrad < ax )    { continue; }
      if (a->cx-a->xrad > ax+aw ) { continue; }
      if (a->cy+a->yrad < ay )    { continue; }
      if (a->cy-a->yrad > ay+ah ) { continue; }

      xDraw::lineRect2(a->cx-8,a->cy-8,16,16);
    }//nextk
  }//nexti
}//checknear

*/


















