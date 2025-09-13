#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch


#include "xCubeMap.h"
#include "mdx/xColMdx.h"
#include "../gamex/xDraw.h"

static inline unsigned int getCol(float rc, float gc, float bc, float ac)
{
  //correct alpha or invisible for too big
  if (ac > 1.0f) { ac = 1.0f; }  if (ac < 0.0f) { ac = 0.0f; }

  //ABGR
  unsigned int ret;
  ret = 0;
  ret |= (int(rc*255)&0xFF); // << 16;
  ret |= (int(gc*255)&0xFF) << 8;
  ret |= (int(bc*255)&0xFF) << 16; 
  ret |= (int(ac*255)&0xFF) << 24; 
  return ret;
}//getcol


xCubeSpec::xCubeSpec(void)
{
  numTri = 0;
  spec = 0;
  u0=0.0f; v0=0.0f;
  uw=1.0f; vw=1.0f;
  ut = 2;

  fu0=0.0f; fv0=0.0f;
  fuw=1.0f; fvw=1.0f;
  ft = 2;

  cu0=0.0f; cv0=0.0f;
  cuw=1.0f; cvw=1.0f;
  ct = 2;

}//xcubespec

extern void loadMesh(xMdx4 * mdx, std::string fname);

void 
xCubeSpec::fromFile(std::string fname)
{
  loadMesh(&mesh, fname);

  int i; int num; 
  mVertx * va;  mVertx * vb;  mVertx * vc;
  num = mesh.numFace * 3;
  for (i=0;i<num;i+=3)
  {
    va = &mesh.vecVert[mesh.vecIndex[i+0]];
    vb = &mesh.vecVert[mesh.vecIndex[i+1]];
    vc = &mesh.vecVert[mesh.vecIndex[i+2]];
    vecTri[numTri].setValue2(va,vb,vc);
    vecTri[numTri].calcNormal();
  
    numTri += 1;
    if (numTri >= MAXSPECTRI) { return;}
  }//nexti

}//fname


void 
xCubeMap::setSpecSpecial(int i, int sp)
{
  if (i<0||i>=256){ return; }
  xCubeSpec * xs;
  xs = &vecSpec[i];
  xs->spec = sp;
}//setspecspec

void 
xCubeMap::setSpecSkin(int i, float u0, float v0, float uw, float vw, int ut)
{
  if (i<0||i>=256){ return; }
  xCubeSpec * xs;
  xs = &vecSpec[i];
  xs->u0 = u0;
  xs->v0 = v0;
  xs->uw = uw;
  xs->vw = vw;
  xs->ut  = ut;
}//setspecskin

void 
xCubeMap::setSpecFloor(int i, float u0, float v0, float uw, float vw, int ft)
{
  if (i<0||i>=256){ return; }
  xCubeSpec * xs;
  xs = &vecSpec[i];
  xs->fu0 = u0;
  xs->fv0 = v0;
  xs->fuw = uw;
  xs->fvw = vw;
  xs->ft = ft;
}//setspecfloorskin


void 
xCubeMap::setSpecCeil(int i, float u0, float v0, float uw, float vw, int ct)
{
  if (i<0||i>=256){ return; }
  xCubeSpec * xs;
  xs = &vecSpec[i];
  xs->cu0 = u0;
  xs->cv0 = v0;
  xs->cuw = uw;
  xs->cvw = vw;
  xs->ct = ct;
}//setspecceilingskin



/*
if (isWall(ax,ay,ad-1)){f|=1;}
if (isWall(ax,ay,ad+1)){f|=2;}
if (isWall(ax+1,ay,ad)){f|=4;}
if (isWall(ax-1,ay,ad)){f|=8;}
if (isWall(ax,ay+1,ad)){f|=16;}
if (isWall(ax,ay-1,ad)){f|=32;}
*/

//hack
static xCubeMap * curMap = 0;

/*
static inline void getBoxUv(int ax, int ay, int az, float &s0, float &s1, float &t0, float &t1)
{
 xCube * xc;
 xCubeSpec * xu;
   xc = curMap->getCube(ax,ay,az);
   xu =  &curMap->vecSpec[xc == 0 ? 0 : xc->wall];
     s0 = xu->u0;     s1 = xu->u0 + xu->uw;
     t0 = xu->v0;     t1 = xu->v0 + xu->vw;

     //have a different factor for each skin ?
     //and store it in the spec?
     //(also top and bottom might use another sprite)

     s0 = float(ax%2) * 0.5f;
     s0 = xu->u0 + s0 * xu->uw;
     s1 = s0 + xu->uw * 0.5f;

     t0 = float(az%2) * 0.5f;
     t0 = xu->v0 + t0 * xu->vw;
     t1 = t0 + xu->vw *0.5f;

}//getboxuv
*/
/*
//return a third uv for up down
static inline void getBoxUvAdv(int ax, int ay, int az, float &s0, float &s1, float &t0, float &t1, float &q0, float &q1, float &r0, float &r1)
{
 xCube * xc;
 xCubeSpec * xu;
   xc = curMap->getCube(ax,ay,az);
   xu =  &curMap->vecSpec[xc == 0 ? 0 : xc->wall];
     s0 = xu->u0;     s1 = xu->u0 + xu->uw;
     t0 = xu->v0;     t1 = xu->v0 + xu->vw;

     s0 = float(ax%2) * 0.5f;
     s0 = xu->u0 + s0 * xu->uw;
     s1 = s0 + xu->uw * 0.5f;

     t0 = float(az%2) * 0.5f;
     t0 = xu->v0 + t0 * xu->vw;
     t1 = t0 + xu->vw *0.5f;

     r0 = float(az%2) * 0.5f;
     r0 = xu->u0 + r0 * xu->uw;
     r1 = r0 + xu->uw *0.5f;

     q0 = float(ay%2) * 0.5f;
     q0 = xu->v0 + q0 * xu->vw;
     q1 = q0 + xu->vw *0.5f;


}//getboxuv

*/
#include "xCubeMap_addBox.h"




///XCUBE

xCube::xCube(void)
{
  wall = 1;
 // flag_removed = 0;
 // water = 0;
  spec = 0;
}//ctor



////XCUBEMAP


xCubeMap::xCubeMap(void)
{
  vecCube = 0;
  mw = 0; mh = 0;  md = 0;
  cw = 64; ch = 64; cd = 64;
  dirty = true;

  vecSpec[0].fromFile("box.mdx4");
  vecSpec[1].fromFile("corner1.mdx4");
  vecSpec[2].fromFile("corner2.mdx4");
  vecSpec[3].fromFile("corner3.mdx4");
  vecSpec[4].fromFile("corner4.mdx4");

  vecSpec[5].fromFile("slope5.mdx4");
  vecSpec[6].fromFile("slope6.mdx4");
  vecSpec[7].fromFile("slope7.mdx4");
  vecSpec[8].fromFile("slope8.mdx4");

  vecSpec[9].fromFile("xorner1.mdx4");
  vecSpec[10].fromFile("xorner10.mdx4");
  vecSpec[11].fromFile("xorner3.mdx4");
  vecSpec[12].fromFile("xorner4.mdx4");

  /*
  vecSpec[1].mesh.loadFile("corner1.mdx4");
  vecSpec[2].mesh.loadFile("corner2.mdx4");
  vecSpec[3].mesh.loadFile("corner3.mdx4");
  vecSpec[4].mesh.loadFile("corner4.mdx4");
*/

}//ctor

xCubeMap::~xCubeMap(void)
{ clear(); }

void
xCubeMap::clear(void)
{ if (vecCube != 0) { delete [] vecCube; vecCube = 0; }  }

void 
xCubeMap::init(void)
{
  clear();
  if(mw<4){mw=4;}  if(mh<4){mh=4;} if (md<4){md=4;}
  vecCube = new xCube[mw*mh*md];
}//init


//nah returning 0 is better
//static xCube emptyCube(64); //init empty with non writeable flag

xCube * 
xCubeMap::getCube(int ax, int ay, int az)
{ 
//  if (ax<0||ax>=mw||ay<0||ay>=mh||az<0||az>=md){return &emptyCube;} 
  if (ax<0||ax>=mw||ay<0||ay>=mh||az<0||az>=md) {return 0;} 
  return &vecCube[ax+(ay*mw)+(az*(mw*mh))];
}//getcube




bool
xCubeMap::isWall(int ax, int ay, int az)
{
  xCube * a;
  if (ay>=mh){ return false; }
  a = getCube(ax,ay,az);
  if (a==0){return true;}
  return (a->wall > 0);
}//iswall





/*
void 
xCubeBox::flagWorld(float ax, float ay, float az)
{
  int tx,ty,tz;
  int i,k,w;
  tx=floorf(ax/cw);
  ty=floorf(ay/cd);
  tz=floorf(az/ch);
  for(w=-1;w<2;w+=1)
  for(i=-1;i<2;i+=1)
  for(k=-1;k<2;k+=1)
  { updateFlag(tx+k,tz+i,ty+w); }
}//flagworld
*/

void 
xCubeMap::setWall(int t, int ax, int ay, int az, int aw, int ah, int ad)
{
  xCube * a;  int i,k,w; 
  for(w=0;w<ad;w+=1){ 
  for(i=0;i<ah;i+=1){     
  for(k=0;k<aw;k+=1){       
    a = getCube(ax+k,ay+i,az+w);
    if (a==0){continue;}
   // if ( (a->flag & 64) > 0) { printf("prot %d %d %d \n",ax+k,ay+i,az+w); continue; } //write protected
    a->wall = t;
  }}}//nextkiw
}//setwall


void 
xCubeMap::addMesh(xDynMesh * dyn)
{
  //use addmeshpart for this too
  //if really needed still
  /*
   xCube * a;  int i,k,w; 
   int f;
  for(w=0;w<md;w+=1){ 
  for(i=0;i<mh;i+=1){     
  for(k=0;k<mw;k+=1){       
    a = getCube(k,i,w);
   
      addBox(dyn, f, k*cw,i*ch,w*cd, cw,ch,cd);
    
  //  addBox(dyn, a->flag, k*cw,i*ch,w*cd, cw,ch,cd);

  }}}//nextkiw
  */
}//addmesh


void 
xCubeMap::setSpec(int ax, int ay, int az, unsigned char spec)
{  
  if (ax<0||ax>=mw||ay<0||ay>=mh||az<0||az>=md) { return; } 
  vecCube[ax+(ay*mw)+(az*(mw*mh))].spec = spec;
}//setspec


int 
xCubeMap::getCubeSpec(int ax, int ay, int az)
{
  if (ax<0||ax>=mw||ay<0||ay>=mh||az<0||az>=md) { return 0; } 
  return vecSpec[vecCube[ax+(ay*mw)+(az*(mw*mh))].wall].spec;
}//getcubespec

int
xCubeMap::getFlag(int ax, int ay, int az)
{
  if (isWall(ax,ay,az)==false){ return 0xFF; }

  int f; f = 0;  

  if (isWall(ax,   ay-1, az))   {f|=1;}
  if (isWall(ax,   ay+1, az))   {f|=2;}
  if (isWall(ax+1, ay,   az))   {f|=4;}
  if (isWall(ax-1, ay,   az))   {f|=8;}
  if (isWall(ax,   ay,   az+1)) {f|=16;}
  if (isWall(ax,   ay,   az-1)) {f|=32;}

  return f;

/*
  xCube * a;
  a = getCube(ax,ay,az);
  if (a==0){return true;}
  return (a->wall > 0);
  */
}//getflag


void 
xCubeMap::addMeshPart(xDynMesh * dyn, int ax, int ay, int az, int aw, int ah, int ad)
{
  curMap = this; //hack

  xCube * a;  int i,k,w;  int f;
  int xf;
  xf = 1|2|4|8|16|32;
  int n;
  n = 0;
  for(w=0;w<ad;w+=1){ 
  for(i=0;i<ah;i+=1){     
  for(k=0;k<aw;k+=1){       
    a = getCube(k+ax,i+ay,w+az);
    if(a==0){break;}
    if (a->wall <= 0) { continue; }

      f = 0;  
      if (isWall(k+ax,   i+ay-1, w+az))  {f|=1;}
      if (isWall(k+ax,   i+ay+1, w+az))  {f|=2;}
      if (isWall(k+ax+1, i+ay,   w+az))  {f|=4;}
      if (isWall(k+ax-1, i+ay,   w+az))  {f|=8;}
      if (isWall(k+ax,   i+ay,   w+az+1)){f|=16;}
      if (isWall(k+ax,   i+ay,   w+az-1)){f|=32;}

      //if (f==xf){ printf("skip %d %d %d \n",ax,ay,az);continue;}

      n += 1;

      addBox(dyn, f, (k+ax),(i+ay), (w+az), cw,ch,cd);
  }}}//nextkiw

  printf("[%d][%d][%d] addmeshpart %d/%d \n",ax,ay,az, n, (aw*ah*ad));

}//addmeshpart

//static xDynMesh tempMesh(2048*6, 2048*4);
static xDynMesh tempMesh(4096*6, 4096*4);

void 
xCubeMap::genGrid(xMeshGrid * grid)
{
   int w, k;
  xMeshColumn * mc;
 // xDynMesh tempMesh;
 // tempMesh.init(2048*6, 2048*4);


  //todo -- replace 16 with variable
  
  grid->mw = mw / 16;
  grid->mh = md / 16;
  grid->cw = cw * 16;
  grid->ch = cd * 16;
  grid->init();

 for (k=0;k<mw;k+=16)
 {
    for (w=0;w<md;w+=16)
    {
      //m = grid->getMesh(k/16,w/16);
      mc = grid->getMC(k/16, w/16);
      if (mc == 0) { return; } //oh the humanity

      mc->cx = k;
      mc->cy = w;
      mc->cw = 16;
      mc->ch = 16;
      
      updateDirty(mc);
    

    }//nextk
   
  }//nexti

}//gengrid

void 
xCubeMap::updateDirty(xMeshColumn * mc)
{
  xMdx4 * m;
  int nf, nv;

  m = &mc->mesh;

    tempMesh.reset();
    addMeshPart(&tempMesh,   mc->cx, 0, mc->cy,   mc->cw, mh, mc->ch);
    mc->mesh.min.setValue(mc->cx*cw, 0*ch,mc->cy*cd);
    mc->mesh.max = mc->mesh.min;
    mc->mesh.max.x += mc->cw * cw;
    mc->mesh.max.y += mh * ch;
    mc->mesh.max.z += mc->ch * cd;

    
      nf = tempMesh.itFace / 3;
      nv = tempMesh.itVert;  

      if (m->numFace < nf || m->numVert < nv)
      { m->initEmpty2(nf, nv); }
    
      m->drawFace = tempMesh.mesh.drawFace;
    

       memcpy(m->vecIndex, tempMesh.mesh.vecIndex, tempMesh.itFace*sizeof(int)); //4
       memcpy(m->vecVert,  tempMesh.mesh.vecVert,  tempMesh.itVert*sizeof(mVertx)); //32

       m->makeVbo();


}//updatedirty


inline static float testSegmentBox(gamex::xVec3f *v0, gamex::xVec3f *v1,  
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


float 
xCubeMap::lineTest3(float ax, float ay, float az,    float bx, float by, float bz, float rad)
{
  gamex::xVec3f v0, v1;
  float dx,dy,dz; float d;
  v0.setValue(ax,ay,az);
  v1.setValue(bx,by,bz);

  dx = bx-ax;  dy = by-ay;  dz = bz-az;
  d = sqrtf(dx*dx+dy*dy+dz*dz);
  if (d==0.0f){return 999.0f; }
  float sp;
  int n; float u; int i;
  sp = 16.0f;
  n = d / sp;
  u = sp / d;
  //printf("%d %0.2f \n", n, t);

  d = 1.0f / d;
  d *= sp;
  dx *= d;  dy *= d;  dz *= d;

  //for now ignore radius as its tricky
  rad = 1.0f;

  for (i=0;i<n;i+=1)
  {
   // if (isWall(floorf(ax/cw),floorf(ay/ch),floorf(az/cd)))  
    xCube * xc;
    xc = getCube(floorf(ax/cw), floorf(ay/ch), floorf(az/cd));
   
    if (xc != 0 && xc->wall > 0)
    {

        //if (xc == 0) { continue; } //printf("how did this happen \n"); return 999.0f; }
      
        if (xc->spec == 0)//hit regular cube
        {
            gamex::xVec3f bmin, bmax;
              bmin.x = floorf(ax/cw) * cw; 
              bmin.y = floorf(ay/ch) * ch; 
              bmin.z = floorf(az/cd) * cd; 
              bmax.x = bmin.x + cw;
              bmax.y = bmin.y + ch;
              bmax.z = bmin.z + cd;
              
           //not correct but whatever
            //lastNorm.setValue(-dx/sp, -dy/sp, -dz/sp);
            lastNorm.setValue(0,dy < 0 ? 1.0f : -1.0f, 0);

         return testSegmentBox(&v0, &v1, &bmin, &bmax, rad);
         //return testSegmentBox(&v0, &v1, &bmin, &bmax, 1.0f);
        }//endif3

        if (xc->spec >= 0) 
        {
          //todo -- this check can be optimised further
          //by only having a list of xTri to go through
          //and using only pos instead of matrices
          //(also by removing walls that are always excluded from check)
         //check if the line goes through the box or hits the box
          xColMdx cm;
           cm.pos.setValue(floorf(ax/cw)*cw, floorf(ay/ch)*ch, floorf(az/cd)*cd);
           cm.updateMatrix();
           cm.mdx = &vecSpec[xc->spec].mesh;
           cm.min = -128.0f;
           cm.max = 256.0f;
           //cm.max.setValue(cw,ch,cd);
           //cm.lineTest(&v0, &v1, rad, true, 999.0f);
           //what have we dont that made the linetest work correctly with rad in this case??
           cm.lineTest(&v0, &v1, rad, true, 999.0f);
           lastNorm = cm.lastNorm;
          if (cm.bHit) { return cm.t;} 
        }//endif3
    }//endif

    ax += dx;    ay += dy;    az += dz;
  }//nexti

  //todo -- seperate function that returns this t
  //return float(i) * u; //debug

   return 999.0f;  //no hit

  

  //todo -- pregenerate mdx for sides
  //use it for side collision test

   //which side was hit .. ?
   //(need to return normal)

  //return float(i) * t;

}//linetest



float 
xCubeMap::lineTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad,
                 bool bIgnoreBack, int specIgnore, bool normHack)
{
  float u;
  u = lineTest3(start->x,start->y, start->z,    end->x, end->y, end->z, rad);

  bHit = (u>=0.0f && u<=1.0f);
  lastSpec = 0;
  bBack = false;
  colPos = *start +(*end - *start) * u;

 // xDraw::fill
  //how come this is different when the walk5 asks for it .. ???
 // if (bHit) { xDraw::fillCube3(colPos.x,colPos.y,colPos.z, 8,8,8); }

  return t;
}//linetest


/*
inline static float getMag(float ax, float ay, float az)
{ return sqrtf(ax*ax+ay*ay+az*az); }
*/

bool 
xCubeMap::closeMove(gamex::xVec3f * pp, float rad, float adot, float *vx, float * vy, float * vz )
{

  gamex::xVec3f p;
  bool ret;
  int ax,ay,az;
  int aw,ah,ad;

  p = *pp;
  ax = (int) floorf((p.x-rad)/cw);
  ay = (int) floorf((p.y-rad)/ch);
  az = (int) floorf((p.z-rad)/cd);
  aw = (int) floorf((rad+rad)/cw)+1;
  ah = (int) floorf((rad+rad)/ch)+1;
  ad = (int) floorf((rad+rad)/cd)+1;

  ret = false;

  //printf("cubemap closemove %d %d %d  %d %d %d \n",ax,ay,az,  aw,ah,ad);

 xCube * a;  int i,k,w;  int f;
  for(w=0;w<ad;w+=1){ 
  for(i=0;i<ah;i+=1){     
  for(k=0;k<aw;k+=1){       
    a = getCube(k+ax,i+ay,w+az);
    if(a==0){continue;}
    if (a->wall <= 0) { continue; }
 
    float kx,ky,kz;
      kx = (k+ax)*cw;
      ky = (i+ay)*ch;
      kz = (w+az)*cd;

    if (a->spec > 0)
    { 
      float dot;
      gamex::xVec3f nrm;
      gamex::xVec3f cp;
      xCubeSpec * xs;   
      int v; float u;
      xTri * xt;

      xs = &vecSpec[a->spec];
      for (v=0;v<xs->numTri;v+=1)
      {
        xt = &xs->vecTri[v];
        
         dot = xt->nx * (*vx) + xt->ny * (*vy) + xt->nz * (*vz);
         if (dot > 0.0f) { continue; }
         u = xt->getDist(p.x-kx, p.y-ky, p.z-kz, &cp);
         if (u > (rad*rad)) { continue; }

         cp.x += kx;         cp.y += ky;         cp.z += kz;

         nrm = p; nrm -= cp;
         nrm.normalise(); 

          dot = nrm.x * (*vx) + nrm.y* (*vy) + nrm.z * (*vz);
          if (dot < -0.0f)
          {
            dot *= adot;
            *vx -= nrm.x * dot;
            *vy -= nrm.y * dot; 
            *vz -= nrm.z * dot;
            ret = true;
          }//endif

      }//nextv
      continue;
    }//endif

    
      float ix,iy,iz;
      if (p.x < kx) { ix = kx; }
      else if (p.x > kx+cw){ ix = kx+cw;}
      else { ix = p.x; }

      if (p.y < ky) { iy = ky; }
      else if (p.y > ky+ch){ iy = ky+ch;}
      else { iy = p.y; }

      if (p.z < kz) { iz = kz; }
      else if (p.z > kz+cd){ iz = kz+cd;}
      else { iz = p.z; }

      float dx,dy,dz; float d;
      dx = p.x - ix;
      dy = p.y - iy;
      dz = p.z - iz;
      d = sqrtf(dx*dx+dy*dy+dz*dz);
      if (d>rad) {continue; }
      if (d==0.0f){ continue;}

     // printf("closemove dist %0.2f \n", d);

      d = 1.0f / d;
      dx *= d;
      dy *= d;
      dz *= d;
            
      d = dx * (*vx) + dy * (*vy) + dz * (*vz);
 
      if (d < -0.0f)
      {
        d *= adot;

        *vx -= dx * d;
        *vy -= dy * d;
        *vz -= dz * d;
        ret = true;
      }//endif


  }}}//nextwik

  return ret;

}//closemove




float 
xCubeMap::debLineTest(float ax, float ay, float az,    float bx, float by, float bz, float rad)
{
  gamex::xVec3f v0, v1;
  float dx,dy,dz; float d;
  v0.setValue(ax,ay,az);
  v1.setValue(bx,by,bz);

  dx = bx-ax;  dy = by-ay;  dz = bz-az;
  d = sqrtf(dx*dx+dy*dy+dz*dz);
  if (d==0.0f){return 999.0f; }
  float sp;
  int n; float u; int i;
  sp = 16.0f;
  n = d / sp;
  u = sp / d;
  //printf("%d %0.2f \n", n, t);

  d = 1.0f / d;
  d *= sp;
  dx *= d;  dy *= d;  dz *= d;

  //for now ignore radius as its tricky
  rad = 1.0f;

  for (i=0;i<n;i+=1)
  {
    if (isWall(floorf(ax/cw),floorf(ay/ch),floorf(az/cd)))  { break; }
    ax += dx;    ay += dy;    az += dz;
  }//nexti

  return float(i) * u; //debug

}//deblinetest
