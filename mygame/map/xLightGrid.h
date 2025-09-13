

#pragma once 


//large grid of lights -- note: doesnt do wall or mover checks 


//this is per light tile 
#define MAXLIGHT 4

//for debug only
#define MAXDEBLIGHT 1024

struct xLightData
{
  gamex::xVec3f vrgb[MAXLIGHT];
  gamex::xVec3f vpos[MAXLIGHT];
  float vrad[MAXLIGHT];
  int numLight;
  xLightData(void);
  void addLight(gamex::xVec3f pos, gamex::xVec3f rgb, float rad);
};//xlightdata

xLightData::xLightData(void)
{ numLight = 0; }

void 
xLightData::addLight(gamex::xVec3f pos, gamex::xVec3f rgb, float rad)
{
  if (numLight>=MAXLIGHT){ return; }
   vrgb[numLight] = rgb;
   vpos[numLight] = pos;
   vrad[numLight] = rad;
   numLight += 1;
}//addlight





struct xLightGrid
{
public: 
 xLightData * vecGrid;
 int mw, mh; 
 float cw, ch;
 float cx, cz;
public:
  xLightGrid(void);
  ~xLightGrid(void);
  void clear(void);
  
  void init(void);
  void addLight(gamex::xVec3f pos, gamex::xVec3f rgb, float rad);

  xLightData * getLightAt(float ax, float az);
  
  
};//xlightgrid


xLightGrid::xLightGrid(void)
{
    vecGrid = 0;
    mw = 0; mh = 0;
    cx = 0.0f;
    cz = 0.0f;


}//ctor


xLightGrid::~xLightGrid(void)
{ clear(); }

void
xLightGrid::clear(void)
{
  if (vecGrid != 0){ delete [] vecGrid; vecGrid = 0; }
  

}//clear 

void
xLightGrid::init(void)
{
  clear();
  
  if (mw <4){mw=4;}
  if (mh<4){mh = 4;}
  
  vecGrid = new xLightData[mw*mh];
  
}//init 

void 
xLightGrid::addLight(gamex::xVec3f pos, gamex::xVec3f rgb, float rad)
{ 

  int sx, sy, ex, ey; int i, k; int yt;
  float ax, az; float bx, bz;
  xLightData * m;
  
  ax = pos.x - rad; 
  az = pos.z - rad;
  bx = pos.x + rad;
  bz = pos.z + rad;
  
  sx = (int) floorf((ax-cx)/cw);    sy = (int) floorf((az-cz)/ch);
  ex = (int) floorf((bx-cx)/cw)+1;  ey = (int) floorf((bz-cz)/ch)+1;
  

    if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}
    if (ex < 0) { return; } if (ey < 0) { return; }
    if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}
    if (sx > mw) { return; } if (sy > mh) { return; }

    for (i = sy; i < ey; i+=1)
    {
       yt = i * mw;
       for (k = sx; k < ex; k+=1)
       {
           m = &(vecGrid[yt+k]);
           m->addLight(pos, rgb, rad);
       }//nextk
    }//nexti


}//addtri

  
xLightData * 
xLightGrid::getLightAt(float ax, float az)
{
  xLightData * m;
  int k, i;  int nw, w;

   k = floorf((ax - cx) / cw);
   i = floorf((az - cz) / ch);

   //todo -- return empty data instead .. ?
   if (k<0||k>=mw ||i<0||i>=mh) { return 0; }
   m = &(vecGrid[(i*mw)+k]);
   return m;
}//getboxat5












