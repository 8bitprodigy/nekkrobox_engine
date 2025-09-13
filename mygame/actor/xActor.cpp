
#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch

#include <typeinfo>

#include "xActor.h"
#include "xMultiGrid.h"

#include "../../gamex/oglExt.h"
#include "../../gamex/xDraw.h"
#include "../../gamex/xSegmentBox.h"
#include "../../gamex/xMath.h"
#include "../../gamex/xSkin.h"
#include "../spr/xSprite.h"
//#include "../tmap/xTileMap.h"

extern int gt;
void xActor::gotHit(float d) { hp -= d; dmgTime = gt+20; if (hp<=0.0f) { kill();} }
void xActor::kill(void) { if (dead) { return; } dead=true; onKilled(); }
  
  
void 
xActor::targHit(int aid, int agroup)
{
  if (agroup == group) { return; }
  targid = aid;
}//targhit

void xActor::advHit(float d, int aid, int mid)
{

  if (d < armor) { return; }
  gotHit(d);
}//advhit


//void xActor::gotImp(float ax, float ay, float az) { vx+=ax; vy+=ay; vz+=az; }
void xActor::gotImp(float ax, float ay, float az) 
{ 
  /*
  vx+=ax;   vy+=ay;  vz+=az;
  float ms; ms = 24;
  if (vx>ms) {vx=ms;} else if (vx<-ms){vx=-ms;}
  if (vy>ms) {vy=ms;} else if (vy<-ms){vy=-ms;}
  if (vz>ms) {vz=ms;} else if (vz<-ms){vz=-ms;}
*/
}//gotimp

//void xActor::gotPunch(float d, float ax)  { hp -= d; dmgTime = gt+20; if (hp<=0.0f) { kill();} }
//   {    hp -= d; dmgTime = gt+20;  if (hp <= 0) { kill(); }   vx+=ax; canJump=false; vy=-3;  }
 
 
std::string xActor::getType(void)  { return typeid(*this).name(); }


xActor::xActor(void)
{ 
  cell=0; cellid=-1;
  id = -1; cx=cy=cz=vx=vy=vz=0.0f; hp=10.0f; xrad= 4.0f; yrad=4.0f; zrad=4.0f;
  armor = 0.0f;
  //crad = 4.0f; hrad = 4.0f;
   team = 0; reload = 0; dmg =0.0f;
   group = 0;
  // spr = 0;  anim=0; 
   ang=0.0f;
   specType = 0; gx=gy=0.0f;
  dmgTime = 0; fireTime=0;
  dead=false; visible = true; asleep=false; canJump=false;
  //drawMir = 0;
  drawOffy=0.0f;
  nx=ny=nz=na=0.0f;
  flags=0;
  cmd=0;
  wait=0;
  state=0;
  drawPass = 0;
  skin = 0;
  wallhit=0;
  rgba[0]=rgba[1]=rgba[2]=rgba[3]=1.0f;
   rgbax[0] = rgbax[1] = rgbax[2] = rgbax[3] = 1.0f;
  targid=ownerid=-1;
  gx=gy=gz=0.0f;
  matter = 0;
  mtag = 0;
  overWarp = 0;

  onMoverId = -999;
  onActorId = -999;
  crad = 8.0f;
  //yheight = 16.0f;
    
  walkFrame = 0.0f;
  yaw = 0.0f;
  pitch = 0.0f;
  punchx=punchy=punchz=0.0f;
  curFrame=0.0f;
   startFrame = 0.0f;
   endFrame = 0.0f;
   animSpeed = 0.0f;
   animDone = true;
  defeat = false;
  gibbed = false;
  forceSamp = false;
//  puppetId = 0;
 // parentid = 0;
  onFireId = -1;
  scale = 1.0f;

  //boxid=0;

  wtag = 0;
  rendState = 0;

  lastTrig = 0;

  value = 0;
 }//ctor

 
 

 
 
void xActor::putInGridXZ(xMultiGrid * mgrid) {  mgrid->putInXZ(this);}
//void xActor::putInGridXY(xMultiGrid * mgrid) {  mgrid->putInXY(this);}
void xActor::takeOutOfGrid(void) { if (cell != 0) { cell->remObj(this); } }

 
 bool 
xActor::isOverXYZ(xActor * a)
{
  if (a->cx + a->xrad < cx - xrad) { return false; }  if (a->cx - a->xrad > cx + xrad) { return false; }
  if (a->cy + a->yrad < cy - yrad) { return false; }  if (a->cy - a->yrad > cy + yrad) { return false; }   
  if (a->cz + a->zrad < cz - zrad) { return false; }  if (a->cz - a->zrad > cz + zrad) { return false; }
  return true;
}//isoverxyz
 
 /*
 bool 
xActor::isColOver(xActor * a)
{
  if (a->cx + a->crad < cx - crad) { return false; }  if (a->cx - a->crad > cx + crad) { return false; }
  if (a->cz + a->crad < cz - crad) { return false; }  if (a->cz - a->crad > cz + crad) { return false; }
  if (a->cy + a->hrad < cy - hrad) { return false; }  if (a->cy - a->hrad > cy + hrad) { return false; }   
  return true;
}//isover
*/

void 
xActor::checkColXZ(xMultiGrid * m)
  {
 
  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1; 

  x0 = cx - xrad;  x1 = cx + xrad; z0 = cz - zrad;   z1 = cz + zrad;
  y0 = cy-yrad; y1 = cy+yrad;
  num = m->rectQuery(x0, z0, xrad+xrad, zrad+zrad);

  vcell = m->vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
      if (a == this) { continue; }    if (a->dead) { continue; }
        if (a->cx + a->xrad < x0) { continue; }         if (a->cx - a->xrad > x1) { continue; }           
        if (a->cz + a->zrad < z0) { continue; }        if (a->cz - a->zrad > z1) { continue; }
        if (a->cy + a->yrad < y0) { continue; }        if (a->cy - a->yrad > y1) { continue; } 
          if (!handCol(a)) { return; } //if it returns false then no more checks are needed
  }}//nextki
  
 }//checkcolxz

/*
 void 
xActor::checkColXY(xMultiGrid * m)
  {
 
  xActor * a;  
  xCell * c;  xCell ** vcell;
  int i; int k; int num;
  float x0, x1, z0, z1; float y0,y1; 

  x0 = cx - xrad;  x1 = cx + xrad; 
  y0 = cy - yrad;    y1 = cy + yrad;
  z0 = cz - zrad;  z1 = cz + zrad;

//  num = m->rectQuery(x0, z0, xrad+xrad, zrad+zrad);
  num = m->rectQuery(x0, y0, xrad+xrad, yrad+yrad);

  vcell = m->vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
      if (a == this) { continue; }    if (a->dead) { continue; }
        if (a->cx + a->xrad < x0) { continue; }         if (a->cx - a->xrad > x1) { continue; }           
        if (a->cy + a->yrad < y0) { continue; }        if (a->cy - a->yrad > y1) { continue; } 
        if (a->cz + a->zrad < z0) { continue; }        if (a->cz - a->zrad > z1) { continue; }

          if (!handCol(a)) { return; } //if it returns false then no more checks are needed
  }}//nextki
  
 }//checkcolxy
*/

extern xMultiGrid mgrid;
void xActor::putInGrid(void) { putInGridXZ(&(mgrid)); }
void xActor::checkCol(void) { checkColXZ(&(mgrid)); } 
void xActor::checkMover(void) { checkMoverXZ(&(mgrid)); } 



bool  xActor::hasFlag(int f) { return ((flags&f)>0); }
void  xActor::remFlag(int f) { flags &= ~f; }

void 
xActor::checkMoverXZ(xMultiGrid * m)
  {
    /*
  xCell * c;  xActor * a;  float x0, x1, z0, z1; float y0,y1; 
  x0 = cx - xrad;  x1 = cx + xrad; z0 = cz - zrad;   z1 = cz + zrad;
  y0 = cy-yrad; y1 = cy+yrad;
  c = m->doQuery(x0, z0, xrad+xrad, zrad+zrad);
      
  for (c; c != 0; c= c->next )
  {  for (a = c->first; a != 0; a = a->next)
    {
      if (a == this) { continue; }    if (a->dead) { continue; }
      //if ((a->flags & FR_MOVER)==0  && (a->flags&FR_SUBWAY)==0) { continue; }
      if ((a->flags & FR_MOVER)==0) { continue; }
        if (a->cx + a->xrad < x0) { continue; }        if (a->cx - a->xrad > x1) { continue; }           
        if (a->cz + a->zrad < z0) { continue; }        if (a->cz - a->zrad > z1) { continue; }
        if (a->cy + a->yrad < y0) { continue; }        if (a->cy - a->yrad > y1) { continue; } 
          if (!handMover(a)) { return; } //if it returns false then no more checks are needed
  }}//nextca*/
 }//checkmoverxz

/*
bool 
xActor::isWallx(float ax, float ay)
    {  if (ax < cx - xrad) { return false; } if (ax > cx + xrad) { return false; }
       if (ay < cy - yrad) { return false; } if (ay > cy + yrad) { return false; }
      return true; 
    }//iswall
    
bool 
xActor::isPlatformx(float ax, float ay)
    {  if (ax < cx - xrad) { return false; } if (ax > cx + xrad) { return false; }
       if (ay < cy - yrad) { return false; } if (ay > cy + yrad) { return false; }
      return true;
    }//isplatform
 
 */
//segmentbox.h
/*
 float testSegmentAABB(gamex::xVec3f *v0, gamex::xVec3f *v1,  
 gamex::xVec3f *bmin, gamex::xVec3f * bmax, float rad)
    {
      float t0, t1, ty0, ty1, dx;       
      //start inside?
       if ((v0->x < (bmin->x-rad) || v0->y < (bmin->y-rad) || v0->z < (bmin->z-rad) || 
        v0->x > (bmax->x+rad) || v0->y > (bmax->y+rad) || v0->z > (bmax->z+rad)) == false) { return 0.0f; }


      dx = v1->x - v0->x;    
      if (dx >= 0) { t0 = ((bmin->x-rad)- v0->x) / dx;      t1 = ((bmax->x+rad)-v0->x) / dx; }
      else         { t0 = ((bmax->x + rad) - v0->x) / dx;   t1 = ((bmin->x - rad) - v0->x) / dx;   }
      
      dx = v1->y - v0->y;
      if (dx >= 0) {  ty0 = ((bmin->y-rad) - v0->y) / dx;     ty1 = ((bmax->y+rad) - v0->y) / dx;   }
      else         {  ty0 = ((bmax->y+rad) - v0->y) / dx;     ty1 = ((bmin->y-rad) - v0->y)  / dx;   }
           
      if (t0 > ty1 || ty0 > t1) { return 999.0f; }
      if (ty0 > t0) { t0 = ty0; }    if (ty1 < t1) { t1 = ty1; }
      
      dx = v1->z - v0->z;
      if (dx >= 0) {  ty0 = ((bmin->z-rad)-v0->z) / dx;     ty1 = ((bmax->z+rad)-v0->z) / dx;   }
      else         {  ty0 = ((bmax->z+rad)-v0->z) / dx;  ty1 = ((bmin->z-rad)-v0->z)  / dx;   }
   
      if (t0 > ty1 || ty0 > t1) { return 999.0f; }
      if (ty0 > t0) { t0 = ty0; }    if (ty1 < t1) { t1 = ty1; }
    return t0;
  }//lineTest
*/

 void 
xActor::onPush(float ax, float ay, float az)
 {
   cx=ax; cy=ay; cz=az;
 }//onpush



bool 
xActor::lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, xHitInfo * xh)
{
 gamex::xVec3f v0, v1;   gamex::xVec3f bmin, bmax; 
 float t;

  v0.setValue(x0,y0,z0);
  v1.setValue(x1,y1,z1);

  bmin.x = cx - xrad;        bmin.y = cy - yrad;        bmin.z = cz - zrad;
  bmax.x = cx + xrad;        bmax.y = cy + yrad;        bmax.z = cz + zrad;
  t = testSegmentAABB(&v0, &v1, &bmin, &bmax, r);
  if (xh!= 0)  { xh->t = t; xh->mesh=-1; xh->tri=-1; xh->matter = matter; }
  if (t < 0.0f || t > 1.0f) { return false; } 

//  last_t = testSegmentAABB(&v0, &v1, &bmin, &bmax, r);
//  if (last_t < 0.0f || last_t > 1.0f) { false; } 

//  last_mesh = 0;
 /// last_tri = 0;
//  last_bu = 0.0f;
//  last_bv = 0.0f;

  return true;


}//linetest





 void xActor::render(void) 
{
/*
  if (spr != 0)
  {
    setSkin(spr->skin);
   // xDraw::drawSprite(ax,ay,spr->w,spr->h,0.0f, xs->u0, xs->v0, xs->u1,xs->v1); 

   // xDraw::drawSprite(cx-sx,cy-sy+drawOffy, spr->w, spr->h, 0.0f, spr->u0, spr->v0, spr->u1, spr->v1 );  

//    xDraw::drawSprite(cx-sx,cy-sy+drawOffy, spr->w, spr->h, 0.0f,
  //   ((drawMir&1)==1?spr->u1:spr->u0), spr->v0, ((drawMir&1)==1?spr->u0:spr->u1), spr->v1 );  


    xDraw::drawSprite(cx-sx,cy-sy+drawOffy, spr->w, spr->h, 0.0f,
     ((drawMir&1)==1?spr->u1:spr->u0),((drawMir&2)==2?spr->v1:spr->v0), ((drawMir&1)==1?spr->u0:spr->u1), ((drawMir&2)==2?spr->v0:spr->v1) );  
    
    if (dmgTime > gt)
    { glBlendFunc(GL_SRC_ALPHA, GL_ONE);
       xDraw::drawSprite(cx-sx,cy-sy+drawOffy, spr->w, spr->h, 0.0f,
       ((drawMir&1)==1?spr->u1:spr->u0),((drawMir&2)==2?spr->v1:spr->v0), ((drawMir&1)==1?spr->u0:spr->u1), ((drawMir&2)==2?spr->v0:spr->v1) );  
      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }


     // a->drawMir==1?xs->u1:xs->u0, xs->v0, a->drawMir==1?xs->u0:xs->u1, xs->v1); 
    return;
  }

  setSkin(0);
  xDraw::fillRect(cx-xrad-sx,cy-yrad-sy,xrad*2,yrad*2);
*/
//  setSkin(0);
 // xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  glColor3f(rgba[0],rgba[1],rgba[2]);
  setSkin(skin);
  xDraw::fillCube3(cx,cy,cz, xrad,yrad,zrad);


}//render
 
void xActor::focusRender(void) 
{
 // glColor4f(1,1,1,1); setSkin(0);
 // xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);

}//focusrender 
 
 
 

tdMapAct mapAct;

void clearAct(tdVecAct * vec)
{
  int i; xActor * a; 
  int num; num = vec->size();
  for (i=0;i<num;i+=1)
  {  a = (*vec)[i];    
     if (a==0) {continue;}  
      mapAct.erase(a->id);  
      //a->onRemove();
      a->takeOutOfGrid();  
     delete a;  
  }//nexti
  vec->clear();
}//clearact

void updateAct(tdVecAct * vec)
{
  int i; int k; xActor * a; 
  int num; 
  num = vec->size();
  
  for (i=0;i<num;i+=1)
  {
    a = (*vec)[i];
    if (a==0){continue;}
    if (a->dead) { continue; }
    if (a->asleep) {continue; }
    a->update();
  }//nexti


  num = vec->size();
  for (i=0;i<num;i+=1)
  {
    a = (*vec)[i];
    if (a!=0 && a->dead==false){continue;}

    a->onRemove();
    a->takeOutOfGrid();
    mapAct[a->id] = 0;
    mapAct.erase(a->id); //this was supposed crash before (done after delete)

      num-=1; 
    for (k=i;k<num;k+=1) { (*vec)[k]=(*vec)[k+1]; }
    vec->pop_back(); i -= 1;
    
    delete a;

  }//nexti


}//update


void renderAct(tdVecAct * vec, int pass)
{
  int i; xActor * a; 
  int num; num = vec->size();
  for (i=0;i<num;i+=1)
  {
    a = (*vec)[i];
    if (a==0) { continue; }
    if (a->dead) { continue; }
    if (a->visible==false) { continue; }
    if (a->drawPass != pass) { continue; }
    a->render();
  }//nexti
}//render


void debRenderAct(tdVecAct * vec)
{
  int i; xActor * a; 
  int num; num = vec->size();
  for (i=0;i<num;i+=1)
  {
    a = (*vec)[i];
    if (a==0) { continue; }
    if (a->dead) { continue; }
//      xDraw::fillCube(a->cx,a->cy,a->cz, a->xrad,a->yrad,a->zrad);

    glColor3f(1,1,1);
    if (a->cell == (&mgrid.topCell)) { glColor3f(1,0.1,0.5);  }  //worst case
      xDraw::drawCube3(a->cx,a->cy,a->cz, a->xrad,a->yrad,a->zrad);
    //xDraw::lineRect(a->cx-a->xrad-sx,a->cy-a->yrad-sy,a->xrad*2,a->yrad*2);
//      xDraw::drawCube3(a->cx,a->cy,a->cz, a->crad, a->hrad, a->crad);
  }//nexti
}//debrender

void debRenderActXY(tdVecAct * vec, float sx, float sy)
{
int i; xActor * a; 
  int num; num = vec->size();
  for (i=0;i<num;i+=1)
  {
    a = (*vec)[i];
    if (a==0) { continue; }
    if (a->dead) { continue; }
      xDraw::lineRect(a->cx-a->xrad-sx,a->cy-a->yrad-sy,a->xrad*2,a->yrad*2);
  }//nexti

}//debrenderactxy


void thinkAct(tdVecAct * vec, int t, int f)
{
  int i; int k; xActor * a; 
  int num; num = vec->size();
  k = t % f;
  for (i=0;i<num;i+=1)
  {
    a = (*vec)[i];
    if (a==0){continue;}
    if (a->dead) { continue; }
    if ((a->id % f) == k) { a->think(); }
  }//nexti
}//think

void frameStartAct(tdVecAct * vec)
{
  int i; xActor * a; 
  int num; num = vec->size();
  for (i=0;i<num;i+=1)
  { a = (*vec)[i];
    if (a==0){continue;}
    if (a->dead) { continue; }
    a->frameStart();
  }//nexti
}//framestart


void frameEndAct(tdVecAct * vec)
{
  int i; xActor * a; 
  int num; num = vec->size();
  for (i=0;i<num;i+=1)
  { a = (*vec)[i];
    if (a==0){continue;}
    if (a->dead) { continue; }
    a->frameEnd();
  }//nexti
}//framestart


void mapStartAct(tdVecAct * vec)
{
  int i; xActor * a; 
  int num; num = vec->size();
  for (i=0;i<num;i+=1)
  { a = (*vec)[i];
    if (a==0){continue;}
    if (a->dead) { continue; }
    a->onMapStart();
  }//nexti
}//framestart

//todo -- thinkact


void upAct(xActor * a, int n)
{ int i; for (i=0;i<n;i+=1) { if(a->dead){return;} a->update(); } }


/*

*/
/*
float xActor::last_t = 0.0f;
int xActor::last_mesh = 0;
int xActor::last_tri = 0;
float xActor::last_bu = 0.0f;
float xActor::last_bv = 0.0f;
*/


extern float testSegmentAABB(gamex::xVec3f *v0, gamex::xVec3f *v1,  
 gamex::xVec3f *bmin, gamex::xVec3f * bmax, float rad);

/*
float testSegmentAABB(gamex::xVec3f *v0, gamex::xVec3f *v1,  
 gamex::xVec3f *bmin, gamex::xVec3f * bmax, float rad)
    {
      float t0, t1, ty0, ty1, dx;       
      //start inside?
       if ((v0->x < (bmin->x-rad) || v0->y < (bmin->y-rad) || v0->z < (bmin->z-rad) || 
        v0->x > (bmax->x+rad) || v0->y > (bmax->y+rad) || v0->z > (bmax->z+rad)) == false) { return 0.0f; }


      dx = v1->x - v0->x;    
      if (dx >= 0) { t0 = ((bmin->x-rad)- v0->x) / dx;      t1 = ((bmax->x+rad)-v0->x) / dx; }
      else         { t0 = ((bmax->x + rad) - v0->x) / dx;   t1 = ((bmin->x - rad) - v0->x) / dx;   }
      
      dx = v1->y - v0->y;
      if (dx >= 0) {  ty0 = ((bmin->y-rad) - v0->y) / dx;     ty1 = ((bmax->y+rad) - v0->y) / dx;   }
      else         {  ty0 = ((bmax->y+rad) - v0->y) / dx;     ty1 = ((bmin->y-rad) - v0->y)  / dx;   }
           
      if (t0 > ty1 || ty0 > t1) { return 999.0f; }
      if (ty0 > t0) { t0 = ty0; }    if (ty1 < t1) { t1 = ty1; }
      
      dx = v1->z - v0->z;
      if (dx >= 0) {  ty0 = ((bmin->z-rad)-v0->z) / dx;     ty1 = ((bmax->z+rad)-v0->z) / dx;   }
      else         {  ty0 = ((bmax->z+rad)-v0->z) / dx;  ty1 = ((bmin->z-rad)-v0->z)  / dx;   }
   
      if (t0 > ty1 || ty0 > t1) { return 999.0f; }
      if (ty0 > t0) { t0 = ty0; }    if (ty1 < t1) { t1 = ty1; }
    return t0;
  }//lineTest
*/



bool 
xActor::isInside(float ax, float ay, float az)
{
  if (ax < (cx-xrad)) { return false; }
  if (ax > (cx+xrad)) { return false; }
  if (ay < (cy-yrad)) { return false; }
  if (ay > (cy+yrad)) { return false; }
  if (az < (cz-zrad)) { return false; }
  if (az > (cz+zrad)) { return false; }

  return true;
}//isinside


  void xActor::handBlock(xActor * a)
    {
     float ax, az; float mag, dot;

     if (isOverXYZ(a) == false) { return; }

       if (cy < a->cy - a->yrad) { if (vy > 0) { vy = 0;  wallhit |= 4;} }
        else if (cy > a->cy + a->yrad) { if (vy < 0) { vy = 0; canJump = true; wallhit |= 8; }} 
        else 
        { 


          ax= cx-a->cx; az= cz-a->cz;
          mag = sqrtf(ax*ax+az*az);
          if (mag > 0)
          {
            ax /= mag; az /= mag;
            dot = ax * vx + az * vz;
            if (dot <0){
            vx -= dot * ax;
            vz -= dot * az;
            }
          }//endif
          

          //if (cx < a->cx) { if (vx > 0) { vx = 0; wallhit |= 1;} }
        //  else if (cx>a->cx) { if (vx < 0) { vx = 0;  wallhit |= 2; } }
        }
    }//handblock


extern float getMag3(float ax, float ay, float az);

void
xActor::handBounce(xActor * a)
{
    float nx, nz, ny; float dot;
    gamex::xVec3f p;
    p = a->pos;
    nx = pos.x - p.x;
    ny = pos.y - p.y;
    nz = pos.z - p.z;
    float d;  d = getMag3(nx,ny,nz);
    if (d > (crad+a->crad)) { return; }
    if (d==0.0f) { return; }
    nx/=d; ny/=d; nz/=d;  
    dot = nx*vx + nz*vz + ny * vy;
    dot *= 2.0f;
    if (dot < 0.0f) 
    { 
      vx -= nx * dot;  vz -= nz * dot;  vy -= ny * dot; 
    }//endif

}//handbounce