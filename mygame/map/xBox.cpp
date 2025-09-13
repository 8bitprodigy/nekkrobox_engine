#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch


#include <math.h>

#include "../../gamex/xSegmentBox.h"

#include "xBox.h"


 
xBox::xBox(void)
{
  cx=cy=cz=0.0f; 
  cw=ch=cd=8.0f; 
  spec=0;
            
  rgba[0] = 0.725f;   
  rgba[1] = 0.725f;   
  rgba[2] = 1.0f;

  rgba[3] = 1.0f;
  dmg = 0.0f;

  vy = 0.0f;
  id = -1;

  extra = 0;

}//ctor


xBoxNode::xBoxNode(void)
{
  vecBox = 0;
  maxBox = 0;
  numBox = 0;
}//ctor

xBoxNode::~xBoxNode(void) { clear(); }

void
xBoxNode::clear(void)
{
  if (vecBox != 0) { delete [] vecBox; }
  vecBox = 0; maxBox = 0; numBox = 0;
}//clear 

void 
xBoxNode::extendVec(void)
{
  if (vecBox == 0)  { maxBox = 8; vecBox = new xBox * [maxBox]; return; }
  xBox ** temp; int i; int num;
  num = maxBox; temp = new xBox * [num];
  for (i=0;i<num;i+=1) { temp[i] = vecBox[i]; }
  maxBox += 16;
  delete [] vecBox;
  vecBox = new xBox * [maxBox];
  for (i=0;i<num;i+=1) { vecBox[i] = temp[i]; }
  delete [] temp;
}//extend

void 
xBoxNode::addBox(xBox * a)
{ 
  if (vecBox == 0) { maxBox = 8; vecBox = new xBox * [maxBox]; }
  if (numBox >= maxBox) { extendVec(); }
  vecBox[numBox] = a; numBox += 1;

  if (numBox < 2 ){ return; }
  //a->cy;
  //for now quickly bubblesort boxes
  int i; int k;
  for (i=0;i<numBox;i+=1)
  {
    for (k=0;k<numBox;k+=1)
    {
      if (i==k){ continue; }
      if (vecBox[i]->cy < vecBox[k]->cy) { continue; }
      xBox * temp;
      temp = vecBox[i];
      vecBox[i] = vecBox[k];
      vecBox[k] = temp;
    }//nextk
  }//nexti


}//addtri





xBoxGrid::xBoxGrid(void)
 {
  cx = 0; cz = 0;
  cw = 512.0f; cd = 512.0f;
  mw = 0; mh = 0;
  vecNode = 0;
  waterHeight = 0.0f;
 };//ctor
 
xBoxGrid::~xBoxGrid(void)
{ clear(); } 
 
void 
xBoxGrid::clear(void)
{
  if (vecNode != 0) { delete [] vecNode; } vecNode = 0;
  int i; int num;
 // num = vecBox.size();
  num = topNode.numBox;
  for (i=0;i<num;i+=1) { delete topNode.vecBox[i]; }
  topNode.clear();

}//clear 


void 
xBoxGrid::init(float ax, float az, float cellw, float celld, float maxw, float maxh)
{
  clear();

  cx = ax;    cz = az;
  cw = cellw; cd = celld;
  mw = floorf(maxw/cw) + 1;
  mh = floorf(maxh/cd) + 1;

  if (mw < 4) { mw = 4; }
  if (mh < 4) { mh = 4; }
  vecNode = new xBoxNode[mw*mh];
}//init

void 
xBoxGrid::insertBoxXZ(xBox * a)
{
  int sx, sy, ex, ey; int i, k; int yt;
  xBoxNode * m;
    
 // vecBox.push_back(a);
  topNode.addBox(a);

  float ax, az; float bx, bz;
  ax = a->cx; az = a->cz;
  bx = a->cx+a->cw;
  bz = a->cz+a->cd;
  
  sx = (int) floorf((ax-cx)/cw);    sy = (int) floorf((az-cz)/cd);
  ex = (int) floorf((bx-cx)/cw)+1;  ey = (int) floorf((bz-cz)/cd)+1;
  

    if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}
    if (ex < 0) { return; } if (ey < 0) { return; }
    if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}
    if (sx > mw) { return; } if (sy > mh) { return; }

    for (i = sy; i < ey; i+=1)
    {
       yt = i * mw;
       for (k = sx; k < ex; k+=1)
       {
           m = &(vecNode[yt+k]);
           m->addBox(a);
       }//nextk
    }//nexti
    
}//insertbox 



float 
xBoxGrid::getRayCast(float x0, float y0, float z0,  float x1, float y1, float z1)
{
   int sx, sy, ex, ey; int i, k; int yt;
   float ax, az; float bx, bz;
   xBoxNode * m;
   float t, ret;
   gamex::xVec3f v0, v1;
   gamex::xVec3f bmin, bmax;
   v0.setValue(x0,y0,z0);
   v1.setValue(x1,y1,z1);

   ret = 999.0f;
  

   ax = x0 < x1 ? x0 : x1;
   bx = x0 > x1 ? x0 : x1;
   az = z0 < z1 ? z0 : z1;
   bz = z0 > z1 ? z0 : z1;

   sx = (int) floorf((ax-cx)/cw);    sy = (int) floorf((az-cz)/cd);
   ex = (int) floorf((bx-cx)/cw)+1;  ey = (int) floorf((bz-cz)/cd)+1;
  

    if (sx < 0) {sx=0;}  if (sy < 0) { sy =0;}
    if (ex < 0) { return 999.0f; } if (ey < 0) { return 999.0f; }
    if (ex > mw) {ex=mw;} if(ey >mh) {ey=mh;}
    if (sx > mw) { return 999.0f; } if (sy > mh) { return 999.0f;}

    int nw, w;
    xBox * a;

    for (i = sy; i < ey; i+=1)
    {
       yt = i * mw;
       for (k = sx; k < ex; k+=1)
       {
           m = &(vecNode[yt+k]);
           //m->addBox(a);

           nw = m->numBox;
           for (w=0;w<nw;w+=1)
           {
            a  = m->vecBox[w];

            //only test top
            //only test for box top -- not full box
            if (a->spec != 1){ continue; }

             bmin.setValue(a->cx,a->cy+a->ch-1.0f,a->cz);
             bmax.setValue(a->cx+a->cw, a->cy+a->ch, a->cz+a->cd);
               t =  testSegmentAABB(&v0, &v1, &bmin , &bmax, 1.0f);

               if (t<0.0f || t>1.0f) { continue; }

             if (ret > t) {  ret = t;} 
           }//nextw
       }//nextk
    }//nexti

    return ret;

}//getraycast







xBox * 
xBoxGrid::addBox(float ax, float ay, float az,  float aw, float ah, float ad)
{
  xBox * a;
    a = new xBox();
     a->cx = ax;   a->cy = ay;   a->cz = az;
     a->cw = aw;   a->ch = ah;   a->cd = ad;
    insertBoxXZ(a);
  return a;
}//addbox


xBox * 
xBoxGrid::getBoxAt5(float ax, float az)
{
  xBoxNode * m; xBox * a;
  int k, i;  int nw, w;

   k = floorf((ax - cx) / cw);
   i = floorf((az - cz) / cd);

   if (k<0||k>=mw ||i<=0||i>=mh) { return 0; }
   m = &(vecNode[(i*mw)+k]);
   nw = m->numBox;
   for (w=0;w<nw;w+=1)
   {
    a  = m->vecBox[w];
      
      if (ax < a->cx ) { continue; }
      if (ax > a->cx+a->cw) { continue; }
      if (az < a->cz ) { continue; }
      if (az > a->cz+a->cd) { continue; }
 
      return a;
   }//nextw

  return 0;
}//getboxat5


xBox * 
xBoxGrid::getBoxAt(float ax, float ay, float az)
{ 
  xBoxNode * m; xBox * a;
  int k, i;  int nw, w;

   k = floorf((ax - cx) / cw);
   i = floorf((az - cz) / cd);

   if (k<0||k>=mw ||i<=0||i>=mh) { return 0; }

   m = &(vecNode[(i*mw)+k]);
   nw = m->numBox;
   for (w=0;w<nw;w+=1)
   {
    a  = m->vecBox[w];
      
      if (ax < a->cx ) { continue; }
      if (ax > a->cx+a->cw) { continue; }
      if (ay < a->cy ) { continue; }
      if (ay > a->cy+a->ch) { continue; }
      if (az < a->cz ) { continue; }
      if (az > a->cz+a->cd) { continue; }
 
      return a;
   }//nextw

  return 0;
}//isbox


xBox * 
xBoxGrid::getHighestBoxAt(float ax, float ay, float az)
{ 
  xBoxNode * m; xBox * a;
  int k, i;  int nw, w;
  xBox * ret;

   k = floorf((ax - cx) / cw);
   i = floorf((az - cz) / cd);

   if (k<0||k>=mw ||i<=0||i>=mh) { return 0; }

   //so need to go up
   //and find continous boxes 
   //until reached topmost
    // for this the boxes should be sorted
    //from bottom to top

   ret = 0;

   ret = getBoxAt(ax,ay,az);
   if (ret == 0){ return 0; }

   m = &(vecNode[(i*mw)+k]);
   nw = m->numBox;
   for (w=0;w<nw;w+=1)
   {
    a  = m->vecBox[w];

    if (a->spec != 1) { continue; }
  
    if (ax < a->cx ) { continue; }
    if (ax > a->cx+a->cw) { continue; }
    //if (ay < a->cy ) { continue; }
    //if (ay > a->cy+a->ch) { continue; }
    if (az < a->cz ) { continue; }
    if (az > a->cz+a->cd) { continue; }

    if (a->cy > ret->cy + ret->ch) { continue; } //above current one
//    if (a->cy > ay ) { continue; } //dont count ones above us .. ?
    if (a->cy+a->ch < ay)  { continue; }

    ay = a->cy + a->ch; 
    ret = a;
   }//nextw

  // if (ret->spec != 1) { return}

  return ret;
}//gethighboxat


/*
#include "../../gamex/xDraw.h"

void 
xBoxGrid::debRender(void)
{
  xBox * a; int i; int num;
  num = vecBox.size();
  for (i=0;i<num;i+=1) 
  {
    a =  vecBox[i]; 
    xDraw::fillCube(a->cx, a->cy, a->cz,  a->cw, a->ch, a->cd);    
  }//nexti

}//debrender
*/
