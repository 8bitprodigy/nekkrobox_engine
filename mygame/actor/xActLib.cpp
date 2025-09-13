
#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch

#include "../../gamex/oglExt.h"
#include "../../gamex/xDraw.h"

#include "xActLib.h"

#include <string>
#include <map>


xMultiGrid mgrid;
tdVecAct vecAct;
int curId = 1;

void addAct(xActor * a)
{ 
  if (a->id != -1) { printf("addAct: warning trying to add actor twice %d [%s] \n", a->id, a->getType().c_str()); return; }
  vecAct.push_back(a);  a->id=curId; curId+=1; mapAct[a->id] = a;  a->init();
}

//void addAct(xActor * a)
//{  vecAct.push_back(a);  a->id=curId; curId+=1; mapAct[a->id] = a;  a->init();}


xActor * getAct(int id)  
{  
  if (id<=0) {return 0; } 
   xActor * a;
   a = mapAct[id]; 
   if (a==0||a->dead){return 0;}  
   return a; 
}//getact

//never return null
//but can lead to fucked up stuff
static xActor tempAct;
xActor * getActSafe(int id)  
{  
  if (id<=0) {return &tempAct; } 
   xActor * a;
   a = mapAct[id]; 
   if (a==0||a->dead) {return &tempAct;}  
   return a; 
}//getact

float getAbs(float ax)
{ return ax<0?-ax:ax; }


float getMag(float ax, float ay)
{ return sqrtf(ax*ax+ay*ay); }

float getMag3(float ax, float ay, float az)
{ return sqrtf(ax*ax+ay*ay+az*az); }

float getMagx(float ax, float ay)
{ if(ax<0){ax=-ax;} if (ay<0){ay=-ay;}  return ax > ay ? ax:ay; }

float getMagx3(float ax, float ay, float az)
{ 
  if(ax<0){ax=-ax;} if (ay<0){ay=-ay;} if (az<0){az=-az;} 
  return (ax > ay ? (ax>az?ax:az) : (ay>az?ay:az));
}//getmagx3

float angLerp(float a, float b, float d, float max)
		{ float c, k;
			if ( (a - b) > 3.1415f )
				{	c = b + 6.28f;       k = (c - a) * d;
          if (k > max) { k= max;} else { if (k <-max) {k = -max;}}
					a += k;		if (a > 6.28f) a -= 6.28f;		}
				else
				{	if ( (a - b) < -3.1415f )
					{	c = b - 6.28f;  k = (c - a) * d;
            if (k > max) { k= max;} else { if (k <-max) {k = -max;}}
						a += k; 	if (a < 0) a += 6.28f;		}
					else
					{  k = (b - a) * d;  if (k > max) { k= max;} else { if (k <-max) {k = -max;}}	a += k;	}
				}//endif
			return a;
		}//anglerprad

/*
float getAng(float ay, float ax)
{ return atan2f(ay, ax); }
*/

 float angDiff(float a, float b)
{
  a -= b;
  if (a > 3.1415f) { a -= 6.28f; }
  if (a < -3.1415f) { a += 6.28f;}
  return a;
}//angdiff


 float getAng(float dy, float dx)
{
  float a;
  if (dx == 0 && dy == 0) { return 0.0f; }
  a = dx / ((dy < 0.0f ? -dy:dy)+(dx < 0.0f ? -dx:dx));
  if (dy < 0.0f) { return (a - 1.0f) * 1.57075f; }
  return (1.0f - a) * 1.57075f;
}//getang





float getRectDist(xActor * a, xActor * b)
{
  float ix, iy;
  if (a->cx < b->cx-b->xrad) { ix = b->cx-b->xrad; }
  else if (a->cx > b->cx+b->xrad) { ix = b->cx+b->xrad; }
  else { ix = a->cx; }
  if (a->cy < b->cy-b->yrad) { iy = b->cy-b->yrad; }
  else if (a->cy > b->cy+b->yrad) { iy = b->cy+b->yrad; }
  else { iy = a->cy; }
  return getMag(ix-a->cx, iy-a->cy);
}//getrect


float getRectDist2(float ax, float ay, xActor * b)
{
  float ix, iy;
  if (ax < b->cx-b->xrad) { ix = b->cx-b->xrad; }
  else if (ax > b->cx+b->xrad) { ix = b->cx+b->xrad; }
  else { ix = ax; }
  if (ay < b->cy-b->yrad) { iy = b->cy-b->yrad; }
  else if (ay > b->cy+b->yrad) { iy = b->cy+b->yrad; }
  else { iy = ay; }
  return getMag(ix-ax, iy-ay);
}//getrect





float getPitch(float yaw, float ax, float ay, float az,
 float bx, float by, float bz)
{
 float am; float pitch;
  am = cosf(yaw) * (bx - ax) + sinf(yaw) * (bz - az);
  pitch = atan2f(by-ay, am);
 return pitch;
}//getpitch




int getTargXZ(float ax, float ay, float az, float rad, int notId, int notTeam)
{
  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1;
  float ta; float d; xActor * ret; float dist;
  //xColOb * worldOb; worldOb = &wcolob;
 // gamex::xVec3f  v0, v1;

  x0 = ax-rad; z0 = az-rad; y0 = ay-rad;
  x1 = ax+rad; z1 = az+rad; y1 = ay+rad;
    
  num = mgrid.rectQuery(x0, z0, x1-x0, z1-z0); 
  

  ret = 0; dist = 999999.0f;

 // v0.setValue(ax,ay,az);

  vcell = mgrid.vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
			if (a->dead) { continue; }
      if (a->visible==false){continue;}
      if ((a->flags & FR_TARGET) == 0) { continue; } //non targetable
      if (a->hp <=0.0f ){continue; } //defeated
      if (a->id == notId) { continue; }
      if (a->team == notTeam) { continue; }

       if (a->cx + a->xrad < x0) { continue; }      if (a->cx - a->xrad > x1) { continue; }
       if (a->cz + a->zrad < z0) { continue; }      if (a->cz - a->zrad > z1) { continue; }
       if (a->cy + a->yrad < y0) { continue; }      if (a->cy - a->yrad > y1) { continue; }

      d = getMag3(a->cx-ax, a->cy-ay, a->cz-az);
      if (d > dist) { continue; }

      dist = d;
      ret = a; 
    }//nextk
  }//nexti
  if (ret == 0) { return 0; }
  return ret->id;
};//gettargxz









int getTargXY(float ax, float ay,  float rad, int notId, int notTeam, int noFlag)
{
  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1; float y0,y1;
  float ta; float d; xActor * ret; float dist;
  //xColOb * worldOb; worldOb = &wcolob;
 // gamex::xVec3f  v0, v1;

  x0 = ax-rad;  y0 = ay-rad;
  x1 = ax+rad;  y1 = ay+rad;
    
  num = mgrid.rectQuery(x0, y0, x1-x0, y1-y0); 
  

  ret = 0; dist = 999999.0f;

  //v0.setValue(ax,ay,0);

  vcell = mgrid.vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
			if (a->dead) { continue; }
      if (a->visible==false){continue;}
      if ((a->flags & FR_TARGET) == 0) { continue; } //non targetable
      if ((a->flags & noFlag) != 0) { continue; } //has flag
      if (a->hp <=0.0f ){continue; } //defeated
      if (a->id == notId) { continue; }
      if (a->team == notTeam) { continue; }

       if (a->cx + a->xrad < x0) { continue; }      if (a->cx - a->xrad > x1) { continue; }
       if (a->cy + a->yrad < y0) { continue; }      if (a->cy - a->yrad > y1) { continue; }

      d = getMag(a->cx-ax, a->cy-ay);
      if (d > dist) { continue; }

      dist = d;
      ret = a; 
    }//nextk
  }//nexti
  if (ret == 0) { return 0; }
  return ret->id;
};//gettargxy




xVecOpt::xVecOpt(void)  { vecOpt=0;numOpt=0;maxOpt=0;}

xVecOpt::~xVecOpt(void) { clear();  }

void 
xVecOpt::clear(void) 
{ if (vecOpt !=0){delete[] vecOpt;} vecOpt =0; numOpt=0;maxOpt=0; }

void
xVecOpt::incSize(int num)
{
  if (maxOpt >= num){ return; }
  int i; int * temp;
  maxOpt += 8; if (maxOpt<num){maxOpt=num;}
  temp = new int[maxOpt];
  for (i=0;i<numOpt;i+=1)
  { temp[i] = vecOpt[i]; }
  if (vecOpt!=0) { delete [] vecOpt; }
  vecOpt = temp;
  //printf("incsize %d \n", maxOpt);
}//checksize

void 
xVecOpt::setSize(int num)
{
  int i; int * temp;
  temp = new int[num];
  if (numOpt > num){numOpt=num;}
  maxOpt = num;
  for (i=0;i<numOpt;i+=1)
  { temp[i] = vecOpt[i]; }
  if (vecOpt!=0) { delete [] vecOpt; }
  vecOpt = temp;
}//setsize


void 
xVecOpt::addOpt(int id)
{
 incSize(numOpt+1); vecOpt[numOpt] = id; numOpt += 1;  
}//addopt

void 
xVecOpt::remOpt(int id)
{
  int i; int k; xActor * a;
  for (i=0;i<numOpt;i+=1)
  {
    if (vecOpt[i]!=id){continue;}
    for(k=i;k<numOpt-1;k+=1){ vecOpt[k]=vecOpt[k+1]; }
    numOpt -= 1; i -=1; 
    return;
  }//nexti
}//remopt
  
void 
xVecOpt::copyOpt(xVecOpt * a)
{
  numOpt = 0;
  incSize(a->numOpt);
  int i;
  numOpt =a->numOpt;
  for(i=0;i<numOpt;i+=1)
  {  vecOpt[i] = a->vecOpt[i]; }
}//copyopt

void 
xVecOpt::remAt(int i)
{
  int k;
 if (i<0){return;}
  if (i>=numOpt) { return; }
  for(k=i;k<numOpt-1;k+=1){ vecOpt[k]=vecOpt[k+1]; }
  numOpt -= 1; 
}//remat

void 
xVecOpt::remFirst(void)
{
  int k;
  if (numOpt <= 0) { return; }
  for(k=0;k<numOpt-1;k+=1){ vecOpt[k]=vecOpt[k+1]; }
  numOpt -= 1; 
}//remfirst

void 
xVecOpt::update(void)
{
  int i; int k; xActor * a;
  for (i=0;i<numOpt;i+=1)
  {
    a = getAct(vecOpt[i]);
    if (a==0||a->dead) 
    {
      for(k=i;k<numOpt-1;k+=1){ vecOpt[k]=vecOpt[k+1]; }
      numOpt -= 1; i -=1; continue;
    }//endif
  }//nexti
}//update

//typedef  std::vector <int> tdVecOpt;
/*
void updateOpt(xGame * game, tdVecOpt * vec)
{ int i, k, num; xActor *a; num = vec->size();
  for (i = 0; i < num; i+=1)
    { a = game->getActor((*vec)[i]); 
     if (a==0 || a->dead) { 
     for (k = i; k < num-1; k+=1) { (*vec)[k] = (*vec)[k+1];  }
      num -= 1; i -= 1; vec->pop_back(); continue; }
    }//nexti
}//updateopt
*/


//extern bool isWall(float ax,  float az);
extern  bool rayCast(float ax, float ay, float az, float bx, float by, float bz);
/*
bool rayCast(float ax, float ay, float az, float bx, float by, float bz)
{

  float ta; float wx, wz;  int i;
  ta = getAng(bz-az, bx-ax);
  wx = cosf(ta)*8.0f;
  wz = sinf(ta)*8.0f;
  for (i=0;i<16;i+=1)
  {
    if (isWall(ax,az)) { return false; }
    ax += wx;    az += wz;
    if (getMagx(ax-bx,az-bz)<12) {return true;}
  }//nexti

  return true;
}//linecast
*/





xActor * getActLine(float ax, float ay, float az, 
      float bx, float by, float bz, float r, 
      int notId, int notOwner, int notTeam, int gotFlag, 
      xHitInfo * xh)
  {
 
  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1; 
  xHitInfo temph;
  xActor * ret;
  float u;
  xMultiGrid * m; m = &mgrid;
  
 // if (xh == 0) { return 0; } //todo warning

  x0 = ax < bx ? ax : bx;
  x1 = ax > bx ? ax : bx;
  z0 = az < bz ? az : bz;
  z1 = az > bz ? az : bz;
  y0 = ay < by ? ay : by;
  y1 = ay > by ? ay : by;
  
  x0 -= r; z0 -= r; y0 -= r;
  x1 += r; z1 += r; y1 += r;
  
  num = m->rectQuery(x0, z0, x1-x0, z1-z0);


  ret = 0; u = 999.0f;

  vcell = m->vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
      if (a->dead) { continue; }
      if (notId>0&&a->id == notId) { continue; }   
//      if (notOwner>0 && a->puppetId == notOwner) { continue; }
      if (notOwner>0 && a->ownerid == notOwner) { continue; }   
      if (notTeam>0 && a->team == notTeam) { continue; }
      if (gotFlag !=0 && (a->flags & gotFlag)==0){continue;} //FR_SHOOTABLE
        if (a->cx + a->xrad < x0) { continue; }        if (a->cx - a->xrad > x1) { continue; }           
        if (a->cz + a->zrad < z0) { continue; }        if (a->cz - a->zrad > z1) { continue; }
        if (a->cy + a->yrad < y0) { continue; }        if (a->cy - a->yrad > y1) { continue; } 
        temph.t = 999.0f;
 
        if (a->lineTest(ax,ay,az, bx,by,bz, r, &temph) == false) {continue;}

        if (temph.t > u) { continue; }
         u = temph.t;
         ret = a;
        if (xh!=0)
        {
         xh->t = temph.t;
         xh->mesh = temph.mesh;
         xh->hitPos = temph.hitPos;
         xh->lastNorm = temph.lastNorm;
        }//endif       
  }}//nextki

  /*
  //note -- hitpos is not colpos
  if (ret != 0)
  {
    xh->hitPos.x = ax + (bx-ax) * xh->t;
    xh->hitPos.y = ay + (by-ay) * xh->t;
    xh->hitPos.z = az + (bz-az) * xh->t;
  }//endif
  */
  return ret;
 }//actlinetestxz



  extern int playerId;

int getTargXZCast(float ax, float ay, float az, float rad, int notId, int notTeam, gamex::xQuat * ori)
{
  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1;
  float ta; float d; xActor * ret; float dist;
  //xColOb * worldOb; worldOb = &wcolob;
 // gamex::xVec3f  v0, v1;

  static xActor * tempRet[512];
  int numRet; numRet = 0;

  float dot;
  float nx,ny,nz;
  float ox,oy,oz;

  x0 = ax-rad; z0 = az-rad; y0 = ay-rad;
  x1 = ax+rad; z1 = az+rad; y1 = ay+rad;
    
  num = mgrid.rectQuery(x0, z0, x1-x0, z1-z0); 
  

  ret = 0; //dist = 999999.0f;
  dist = rad;

 // v0.setValue(ax,ay,az);

  if (ori!=0)
  { ox = ori->getFrontX(); oy = ori->getFrontY(); oz = ori->getFrontZ(); }

  vcell = mgrid.vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
  //     if (a->id == playerId) { printf("break here \n");  }
			if (a->dead) { continue; }
      if (a->visible==false){continue;}
      if ((a->flags & FR_TARGET) == 0) { continue; } //non targetable
      if (a->defeat) { continue; } //defeated
      if (a->hp <= 0.0f ) {continue; } //defeated x2
      if (a->id == notId) { continue; }
      if (a->team == notTeam) { continue; }

       if (a->cx + a->xrad < x0) { continue; }      if (a->cx - a->xrad > x1) { continue; }
       if (a->cz + a->zrad < z0) { continue; }      if (a->cz - a->zrad > z1) { continue; }
       if (a->cy + a->yrad < y0) { continue; }      if (a->cy - a->yrad > y1) { continue; }

     // printf("before distance check %d %d \n", notId, a->id);

      d = getMag3(a->cx-ax, a->cy-ay, a->cz-az);
      if (d > dist) { continue; }

      /*
      //check if in front of
      if (ori != 0)
      {
        nx = ax - a->pos.x;
        ny = ay - a->pos.y;
        nz = az - a->pos.z;
        dot = nx*ox + ny*oy + nz*oz;
        if (dot > 0.0f) { continue; } 
      }//endif
      */

     // printf("before raycast check %d %d \n", notId, a->id);

      if (rayCast(ax,ay,az, a->cx, a->cy,a->cz)==false) {continue;}

      tempRet[numRet] = a;
      numRet += 1;
      if (numRet >= 512) { i = num+1; break; }

    }//nextk
  }//nexti

  xActor * b;
  for (i=0;i<numRet;i+=1)
  {
    a = tempRet[i];
    
    b = getActLine(a->pos.x,a->pos.y,a->pos.z, ax,ay,az, 2.0f, -1, -1, -1, FR_BLOCKVIEW, 0);
    if (b!=0 ) { continue; }

    d = getMag3(a->cx-ax, a->cy-ay, a->cz-az);
    if (d > dist) { continue; }
    dist = d;
    ret = a; 
  }//nexti

  if (ret == 0) { return 0; }
  return ret->id;
};//gettargxzcast









int getCloseXZCast(float ax, float ay, float az, float rad, int notId, int notTeam, gamex::xQuat * ori)
{
  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1;
  float ta; float d; xActor * ret; float dist;
  //xColOb * worldOb; worldOb = &wcolob;
 // gamex::xVec3f  v0, v1;

  static xActor * tempRet[512];
  int numRet; numRet = 0;

  float dot;
  float nx,ny,nz;
  float ox,oy,oz;

  x0 = ax-rad; z0 = az-rad; y0 = ay-rad;
  x1 = ax+rad; z1 = az+rad; y1 = ay+rad;
    
  num = mgrid.rectQuery(x0, z0, x1-x0, z1-z0); 
  

  ret = 0; //dist = 999999.0f;
  dist = rad;

 // v0.setValue(ax,ay,az);

  if (ori!=0)
  { ox = ori->getFrontX(); oy = ori->getFrontY(); oz = ori->getFrontZ(); }

  vcell = mgrid.vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
  //     if (a->id == playerId) { printf("break here \n");  }
			if (a->dead) { continue; }
      if (a->visible==false){continue;}
    //  if ((a->flags & FR_TARGET) == 0) { continue; } //non targetable
      if (a->defeat) { continue; } //defeated
      if (a->hp <= 0.0f ) {continue; } //defeated x2
      if (a->id == notId) { continue; }
      if (a->team == notTeam) { continue; }

       if (a->cx + a->xrad < x0) { continue; }      if (a->cx - a->xrad > x1) { continue; }
       if (a->cz + a->zrad < z0) { continue; }      if (a->cz - a->zrad > z1) { continue; }
       if (a->cy + a->yrad < y0) { continue; }      if (a->cy - a->yrad > y1) { continue; }

 
      d = getMag3(a->cx-ax, a->cy-ay, a->cz-az);
      if (d > dist) { continue; }


      if (rayCast(ax,ay,az, a->cx, a->cy,a->cz)==false) {continue;}

      tempRet[numRet] = a;
      numRet += 1;
      if (numRet >= 512) { i = num+1; break; }

    }//nextk
  }//nexti

  xActor * b;
  for (i=0;i<numRet;i+=1)
  {
    a = tempRet[i];
    
    b = getActLine(a->pos.x,a->pos.y,a->pos.z, ax,ay,az, 2.0f, -1, -1, -1, FR_BLOCKVIEW, 0);
    if (b!=0 ) { continue; }

    d = getMag3(a->cx-ax, a->cy-ay, a->cz-az);
    if (d > dist) { continue; }
    dist = d;
    ret = a; 
  }//nexti

  if (ret == 0) { return 0; }
  return ret->id;
};//getclosexz






std::map <std::string, int> mapActName; 

//todo -- saveactname 

void resetActName(void)
{
  mapActName.clear();
}//resetactname



static inline std::string getLower(std::string str)
{
   int i; int num; num = (int) str.size();
   for (i=0;i<num;i+=1)
   { str[i] = tolower(str[i]); } 
   return str;
}//getupper

xActor * getActByName(std::string name)
{
  int i;
  name = getLower(name);
  i = mapActName[name];
  return getAct(i);
}//getactbyname

void setActName(std::string name, int id)
{
  name = getLower(name);
  mapActName[name] = id;
}//setactname



xActor * getActByTag(int tag, int flags, int notId)
{
  xActor * a;
  int i; int num;
  num = vecAct.size();
  for (i=0;i<num;i+=1)
  {
    a = vecAct[i];
    if (a->wtag == tag)
    { printf("getactbytag: right tag: %d  [%s] \n", a->id, a->wname.c_str());}
    if (a->dead) { continue; }
    if (a->id == notId){continue;}
    if ((a->flags & flags)==0){continue;}
    if (a->wtag == tag) { return a;}  
  }//nexti
  return 0;
}//getactbytag

//used for finding random warp markers
xActor * getActByRandTag(int tag, int notId, int rnum)
{
  //printf("getbyrandtag %d \n", rnum);

  xActor * a;
  int i; int num;
  static xActor * randAct[64];
  int it; it = 0;
  num = vecAct.size();
  for (i=0;i<num;i+=1)
  {
    a = vecAct[i];
    if (a->dead) { continue; }
    if (a->id == notId){continue;}
    if (a->wtag == tag) 
    {
      randAct[it] = a;
      it+=1; 
      if (it>=64){break;}
    }  
  }//nexti

  if (it > 0)
  {
   if (rnum<0){rnum=0;}
   rnum = rnum % it;
   if (rnum>it){rnum=0;}
   return randAct[rnum];
  }//endif

  return 0;

}//getactrand




extern int gt;


//remove spaces from a command
//e.g.   cmd    do     something 
//  ->  vec=[cmd][do][something].. returns 3
int getCmdLine(std::string str, std::string * vec, int max)
  {
   int numArg;   int i; int num;  int m; int fch;
   std::string cur;   int w; char c;   int k, kw;

   numArg = 0;
   m = 0; w =0;
   str += " ";
   num = (int) str.size();
   for(i=0;i<num;i+=1)
   {
     c = str[i];
    
     if (c == '"') { w = w == 1? 2 : 1;  }

     if (c == ' ' || c < 32) 
     { 
       if (m == 0) { continue; }
       if (w==1) { continue;}
       if (m == 1)
       {
         m = 0; 
         if (w == 2) { w = 0; cur = str.substr(fch+1, i-fch-2); }
         else {  cur = str.substr(fch, i-fch); }
         kw = cur.size();
         for (k=0;k<kw;k+=1)
         {
           if (cur[k]=='`'){cur[k]='"'; }
         }//nextk
         vec[numArg] = cur;
         numArg += 1; if (max >= 16) { break; }
       }
     }
     else if (m == 0) { m = 1; fch = i;  }     
   }//nexti
   return numArg;
  }//getCmdLine


extern void sendTagMsg(int tag, int notId, std::string msg);

/*
//what was this used for again?
void sendTagCmd(std::string cmd, int notId)
{
  std::string vec[8];
  int num; int i; xActor * a; 
  num = getCmdLine(cmd, vec, 8);
  if (num < 3) { return;}

  printf("sendtagcmd %d [%s][%s][%s] \n", num, 
    vec[0].c_str(), vec[1].c_str(), vec[2].c_str() );
  
  sendTagMsg(atoi(vec[1].c_str()), notId, vec[2]);

}//sendtagcmd
*/


void sendTagMsg(int tag, int notId, std::string msg)
{
  if (tag == 0) { return; } //dont trig empty tags
 // if ( tag.substr(0, 3) == "cmd" ) { sendTagCmd(tag, notId); return;  }

  printf("%d actLib::sendTagMsg [%d][%s] \n",gt, tag, msg.c_str() );

  xActor * a;
  int i; int num;
  num = vecAct.size();
  for (i=0;i<num;i+=1)
  {
    a = vecAct[i];
    if (a->dead) { continue; }
    if (a->id == notId){continue;}
    if (a->hasFlag(FR_TRIGABLE)==false){continue; }
    if (a->lastTrig >= gt) { continue; }
   // printf("%d tag [%s] atag[%s] %d -- %d %d \n",gt, tag.c_str(), a->wtag.c_str(), (tag==a->wtag?1:0) ,notId, a->id);
    if (a->wtag == tag)
    {
      //printf("%d ahm a send your fucking message: [%s] \n",gt, msg.c_str() );
      a->lastTrig = gt + 1;
      a->gotCmd(msg);
    }  
  }//nexti
}//getactbytag











xVecVert::xVecVert(void)  { vecVert=0;numVert=0;maxVert=0;}

xVecVert::~xVecVert(void) { clear();  }

void 
xVecVert::clear(void) 
{ if (vecVert !=0){delete[] vecVert;} vecVert =0; numVert=0;maxVert=0; }

void
xVecVert::incSize(int num)
{
  if (maxVert >= num){ return; }
  int i; gamex::xVec3f * temp;
  maxVert += 8; if (maxVert<num){maxVert=num;}
  temp = new gamex::xVec3f[maxVert];
  for (i=0;i<numVert;i+=1)
  { temp[i] = vecVert[i]; }
  if (vecVert!=0) { delete [] vecVert; }
  vecVert = temp;
  //printf("incsize %d \n", maxVert);
}//checksize

void 
xVecVert::setSize(int num)
{
  int i; gamex::xVec3f * temp;
  temp = new gamex::xVec3f[num];
  if (numVert > num){numVert=num;}
  maxVert = num;
  for (i=0;i<numVert;i+=1)
  { temp[i] = vecVert[i]; }
  if (vecVert!=0) { delete [] vecVert; }
  vecVert = temp;
}//setsize

  
void 
xVecVert::copyVert(xVecVert * a)
{
  numVert = 0;
  incSize(a->numVert);
  int i;
  numVert =a->numVert;
  for(i=0;i<numVert;i+=1)
  {  vecVert[i] = a->vecVert[i]; }
}//copyopt













