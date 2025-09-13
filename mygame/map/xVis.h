

#pragma once


#define MAXVISNEXT 8
#define MAXVIS 128
#define MAXOVER 8

//MAXVISNEXT needs to be smaller than  MAXOVER - 1

struct xVis
{
  float cx,cy,cz;
  float cw,ch,cd;
  bool enabled;

  //todo -- store a list of surfaces 
  //for now check at runtime

  //these are overlap this vis, also set these when overlapping
  xVis * vecNext[MAXVISNEXT];
  int numNext;
};//xvis



static int numVis = 0;
static int numOver = 0;

static xVis vecVis[MAXVIS];
static xVis * vecOver[MAXOVER];


int getNumVis(void)
{ return numVis; }


void resetVis(void)
{
  numVis = 0;
  numOver = 0;

  int i;
  for (i=0;i<MAXVIS;i+=1)
  { vecVis[i].numNext = 0;  }
}//reset 

void buildNextVisTable(void)
{
  //this is O(n*n)
  //so try to not increase limit
  int i; int k;
  xVis * a; xVis * b;
  for (i=0;i<numVis;i+=1)
  {
    a = &vecVis[i];
    for (k=0;k<numVis;k+=1)
    {
      if (i==k){continue;}
       b = &vecVis[k];

       if (a->cx + a->cw < b->cx) { continue; }
       if (b->cx + b->cw < a->cx) { continue; }  
       if (a->cy + a->ch < b->cy) { continue; }
       if (b->cy + b->ch < a->cy) { continue; }  
       if (a->cz + a->cd < b->cz) { continue; }
       if (b->cz + b->cd < a->cz) { continue; }  
 
       if (a->numNext >= MAXVISNEXT) { break; } //error?

       a->vecNext[a->numNext] = b;
       a->numNext+=1;

    }//nextk
  }//nexti
}//buildover


void addVis(float ax, float ay, float az, float aw, float ah, float ad)
{
  xVis * a;
  a = &vecVis[numVis];
    a->cx=ax;    a->cy=ay;    a->cz=az;
    a->cw=aw;    a->ch=ah;    a->cd=ad;
    a->enabled = true;
   
  numVis +=1; if (numVis>=MAXVIS) { numVis = MAXVIS-1;}
}//addzone

void addVis2(float ax, float ay, float az, float bx, float by, float bz)
{
  addVis(ax,ay,az, bx-ax, by-ay,bz-az);
}//addzone2

//collect all zones camera is over 
//during rendering only check things against zones in over 
//  in zone -> in frustum -> render 
// tricky part is where two zones meet..

//only tested against camera
//todo -- use radius for this one?

static xVis noVis;

void buildVisOver(float ax, float ay, float az)
{
  numOver = 0;
  int i; int num; xVis * a;
  num = numVis;
  for (i=0;i<num;i+=1)
  {
    a = &vecVis[i];
    if (a->enabled == false) { continue; } //might as well return
    if (ax < a->cx || ax > a->cx+a->cw) { continue; }
    if (ay < a->cy || ay > a->cy+a->ch) { continue; }
    if (az < a->cz || az > a->cz+a->cd) { continue; }

    /*
     vecOver[numOver] = a;
     numOver += 1;
    if (numOver >= MAXOVER) { return; }
    */

    //new -- only overlap one
      vecOver[0] = a;
      int k;
      for (k=0;k<a->numNext;k+=1)
      { vecOver[1+k] = a->vecNext[k]; }
      numOver = 1 + a->numNext;
    return;
  }//nexti

  noVis.cx = -999999999.0f;
  noVis.cy = -999999999.0f;
  noVis.cz = -999999999.0f;
  noVis.cw = noVis.cx * -2.0f;
  noVis.ch = noVis.cy * -2.0f;
  noVis.cd = noVis.cz * -2.0f;

  vecOver[0] = &noVis;
  numOver = 1;

}//buildVisOver

//todo -- also a rectangle test? or radius based?

bool inVis(float ax, float ay, float az)
{
  int i; xVis * a;
  for (i=0;i<numOver;i+=1)
  {
    a = vecOver[i];
     if (ax < a->cx || ax > a->cx+a->cw) { continue; }
     if (ay < a->cy || ay > a->cy+a->ch) { continue; }
     if (az < a->cz || az > a->cz+a->cd) { continue; }
     return true;
  }//nexti 
  return false;
}//inzone 

bool inVisRad(float ax, float ay, float az, float r)
{
  int i; xVis * a;
  for (i=0;i<numOver;i+=1)
  {
    a = vecOver[i];
     if (ax+r < a->cx || ax-r > a->cx+a->cw) { continue; }
     if (ay+r < a->cy || ay-r > a->cy+a->ch) { continue; }
     if (az+r < a->cz || az-r > a->cz+a->cd) { continue; }
     return true;
  }//nexti 
  return false;
}//inzone 


bool inVisRad2(float ax, float ay, float az, float xr, float yr, float zr)
{
  int i; xVis * a;
  for (i=0;i<numOver;i+=1)
  {
    a = vecOver[i];
     if (ax+xr < a->cx || ax-xr > a->cx+a->cw) { continue; }
     if (ay+yr < a->cy || ay-yr > a->cy+a->ch) { continue; }
     if (az+zr < a->cz || az-zr > a->cz+a->cd) { continue; }
     return true;
  }//nexti 
  return false;
}//inzone 

bool inVisRad3(gamex::xVec3f * bmin, gamex::xVec3f * bmax)
{
  int i; xVis * a;
  for (i=0;i<numOver;i+=1)
  {
    a = vecOver[i];
     if (bmax->x < a->cx || bmin->x > a->cx+a->cw) { continue; }
     if (bmax->y < a->cy || bmin->y > a->cy+a->ch) { continue; }
     if (bmax->z < a->cz || bmin->z > a->cz+a->cd) { continue; }
     return true;
  }//nexti 
  return false;
}//inzone 


bool isOverVis(float ax, float ay, float az, float aw, float ah, float ad)
{
  int i; xVis * a;
  for (i=0;i<numOver;i+=1)
  {
    a = vecOver[i];
     if (ax+aw < a->cx || ax > a->cx+a->cw) { continue; }
     if (ay+ah < a->cy || ay > a->cy+a->ch) { continue; }
     if (az+ad < a->cz || az > a->cz+a->cd) { continue; }
     return true;
  }//nexti 
  return false;
}//inzone 
