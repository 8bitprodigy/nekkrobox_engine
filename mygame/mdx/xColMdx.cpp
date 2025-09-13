#pragma warning (disable : 4786)

#include "xColMdx.h"

#include "xColMesh.h"

//#include "xTri.h"


// source: Christer Ericson (2005) 'Real-Time Collision Detection' p183-184
// bmin should be smaller value than bmax
// p0 and p1 is the segment
inline static bool testSegmentAABB(gamex::xVec3f &p0, gamex::xVec3f &p1, gamex::xVec3f &bmin, gamex::xVec3f &bmax)
{
  gamex::xVec3f e = bmax - bmin;
  gamex::xVec3f d = p1 - p0;
  gamex::xVec3f m = p0 + p1 - bmin - bmax;
  float adx = abs(d.x);  if (abs(m.x) > e.x + adx) return false; 
  float ady = abs(d.y);  if (abs(m.y) > e.y + ady) return false; 
  float adz = abs(d.z);  if (abs(m.z) > e.z + adz) return false; 
  adx += 0.000001f;   ady += 0.000001f;   adz += 0.000001f; //EPSILON;
  if (abs(m.y * d.z - m.z * d.y) > e.y * adz + e.z * ady) return false;
  if (abs(m.z * d.x - m.x * d.z) > e.x * adz + e.z * adx) return false;
  if (abs(m.x * d.y - m.y * d.x) > e.x * ady + e.y * adx) return false;
  return true;
}//testsegaab

//todo: i dont remember where i got this from 
inline static float segmentBox(gamex::xVec3f *v0, gamex::xVec3f *v1,  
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


 //reusing the same triangle
 //so in theory its much faster as its on the stack
 //also i can reuse the collision check in it
  
static xTri lastTri; 
static int lastId;

inline static float mathMin3(float ax, float ay, float az) {  ax = (ax < ay) ? ax : ay;  return (ax < az) ? ax : az;  }
inline static float mathMax3(float ax, float ay, float az) {  ax = (ax > ay) ? ax : ay;  return (ax > az) ? ax : az;  }


static float mdxLineTest(xMdx4 * pmesh, gamex::xVec3f start, gamex::xVec3f end, float r)
{
  int i, num;  
  gamex::xVec3f *va,*vb,*vc;
  gamex::xVec3f bmin, bmax;
  xTri tri;
  float t;  float ct;  int ret;

  num = pmesh->numFace * 3;

  lastId = -1;
  ret = -1;  ct = 1.0f;
  t = 1.0f;


  for (i = 0; i < num; i+= 3)
  { 
    va = &(pmesh->vecVert[ pmesh->vecIndex[i] ].pos);
    vb = &(pmesh->vecVert[ pmesh->vecIndex[i+1] ].pos);
    vc = &(pmesh->vecVert[ pmesh->vecIndex[i+2] ].pos);
 
    //because of the sheer number this also uses up a lot of resources
    bmin.x = mathMin3(va->x, vb->x, vc->x);    bmin.y = mathMin3(va->y, vb->y, vc->y);    bmin.z = mathMin3(va->z, vb->z, vc->z);
    bmax.x = mathMax3(va->x, vb->x, vc->x);    bmax.y = mathMax3(va->y, vb->y, vc->y);    bmax.z = mathMax3(va->z, vb->z, vc->z);

    //add radius of ray (just in case)
    bmin -= r; bmax += r;

    t =  segmentBox(&start, &end, &bmin, &bmax, 1);
    if (t < 0.0f || t >= ct) { continue; }

   // if (testSegmentAABB(start, end, bmin, bmax))
    {
      //drawCube(bmin.x,bmin.y,bmin.z,  bmax.x-bmin.x, bmax.y-bmin.y, bmax.z-bmin.z);
     //printf("testseg %d \n", i);

      tri.setValue(va, vb, vc);    tri.calcNormal();
      
     //to fix the plane hit problem --
     //cheat and push the triangle along its normal closer
        tri.x0 = tri.x0 + tri.nx*r;
        tri.y0 = tri.y0 + tri.ny*r;
        tri.z0 = tri.z0 + tri.nz*r;
        tri.x1 = tri.x1 + tri.nx*r;
        tri.y1 = tri.y1 + tri.ny*r;
        tri.z1 = tri.z1 + tri.nz*r;
        tri.x2 = tri.x2 + tri.nx*r;
        tri.y2 = tri.y2 + tri.ny*r;
        tri.z2 = tri.z2 + tri.nz*r;

      //note -- plane test is in the triangle check
      t = tri.lineTest(start.x, start.y, start.z, end.x, end.y, end.z,  r, true);
      if (t == 999.0f) { continue; }  //tri not hit   
      //if (lastTriBackHit) { continue; }
     // if (tri.bBackHit) { continue; } //facing away -- we dont care for this one

      if (t < ct) { ct = t; ret = i;}      
      
    }//endif    

  }//nexti

  if (ret < 0) { return 999.0f; }
  i = ret;
  lastId = ret / 3;

    lastTri.setValue2( &(pmesh->vecVert[ pmesh->vecIndex[i] ]),  &(pmesh->vecVert[ pmesh->vecIndex[i+1] ]), &(pmesh->vecVert[ pmesh->vecIndex[i+2] ]) ); 
//  gamex::xVec3f p;  float u, v;
//  p = start + (end-start) * ct;
    // lastTri.getUv(p, &u, &v);

//todo -- what if the collison pos not good?
 //printf("t [%0.2f]  [%0.2f][%0.2f][%0.2f] \n", ct, p.x, p.y, p.z);
 //printf("uv [%0.2f] [%0.2f] \n", u, v);
 
  return ct;
}//mdxlinetest





//triangle indices are from the mdx mesh
//but the vertices are from an array
static float mdxVertLineTest(xMdx4 * pmesh, gamex::xVec3f * vert, gamex::xVec3f start, gamex::xVec3f end, float r)
{
  int i, num;  
  gamex::xVec3f *va,*vb,*vc;
  gamex::xVec3f bmin, bmax;
  xTri tri;
  float t;  float ct;  int ret;

  num = pmesh->numFace * 3;

  lastId = -1;
  ret = -1;  ct = 1.0f;
  t = 1.0f;


  for (i = 0; i < num; i+= 3)
  { 
    va = &(vert[ pmesh->vecIndex[i] ]);
    vb = &(vert[ pmesh->vecIndex[i+1] ]);
    vc = &(vert[ pmesh->vecIndex[i+2] ]);
 
    bmin.x = mathMin3(va->x, vb->x, vc->x);    bmin.y = mathMin3(va->y, vb->y, vc->y);    bmin.z = mathMin3(va->z, vb->z, vc->z);
    bmax.x = mathMax3(va->x, vb->x, vc->x);    bmax.y = mathMax3(va->y, vb->y, vc->y);    bmax.z = mathMax3(va->z, vb->z, vc->z);

    //add radius of ray (just in case)
    bmin -= r; bmax += r;
   
    t =  segmentBox(&start, &end, &bmin, &bmax, 1);
    if (t < 0.0f || t >= ct) { continue; }

    //if (testSegmentAABB(start, end, bmin, bmax))
    {

      tri.setValue(va, vb, vc);    tri.calcNormal();
 
      //to fix the plane hit problem --
     //cheat and push the triangle along its normal closer
        tri.x0 = tri.x0 + tri.nx*r;
        tri.y0 = tri.y0 + tri.ny*r;
        tri.z0 = tri.z0 + tri.nz*r;
        tri.x1 = tri.x1 + tri.nx*r;
        tri.y1 = tri.y1 + tri.ny*r;
        tri.z1 = tri.z1 + tri.nz*r;
        tri.x2 = tri.x2 + tri.nx*r;
        tri.y2 = tri.y2 + tri.ny*r;
        tri.z2 = tri.z2 + tri.nz*r;

      //note -- plane test is in the triangle check
      t = tri.lineTest(start.x, start.y, start.z, end.x, end.y, end.z,  r, true);
      if (t == 999.0f) { continue; }  //tri not hit   
      //if (tri.bBackHit) { continue; } //facing away -- we dont care for this one

      if (t < ct) { ct = t; ret = i;}      
      
    }//endif    

  }//nexti

  if (ret < 0) { return 999.0f; }
  i = ret;
   lastId = ret / 3;


  lastTri.setValue(&(vert[ pmesh->vecIndex[i] ]),  &(vert[ pmesh->vecIndex[i+1] ]), &(vert[ pmesh->vecIndex[i+2] ]) );
 
  return ct;
}//mdxvertlinetest






static float mdxLumpBoxLineTest(xMdx4 * pmesh, xLumpMesh * lump, gamex::xVec3f start, gamex::xVec3f end, float r)
{
  int i, num;  
  gamex::xVec3f *va,*vb,*vc;
  gamex::xVec3f bmin, bmax;
  float t;  float ct;  int ret;
  xTri tri; 
  xLumpBox * xb; int w;       int k;

//  int debTest; debTest = 0;

  num = pmesh->numFace * 3;

  lastId = -1;
  ret = -1;  ct = 1.0f;
  t = 1.0f;

  for (w=0; w < lump->numBox; w+=1)
  {

    xb = &lump->vecBox[w];
    t =  segmentBox(&start, &end, &xb->min, &xb->max, r);
    if (t < 0.0f || t >= ct) { continue; }
  
  //  debTest += xb->numTri;
   
      for (k = 0; k < xb->numTri; k += 1)
      { 
        i = xb->vecTri[k] * 3;
        va = &(pmesh->vecVert[ pmesh->vecIndex[i] ].pos);
        vb = &(pmesh->vecVert[ pmesh->vecIndex[i+1] ].pos);
        vc = &(pmesh->vecVert[ pmesh->vecIndex[i+2] ].pos);
     
        //because of the sheer number this also uses up a lot of resources
        bmin.x = mathMin3(va->x, vb->x, vc->x);    bmin.y = mathMin3(va->y, vb->y, vc->y);    bmin.z = mathMin3(va->z, vb->z, vc->z);
        bmax.x = mathMax3(va->x, vb->x, vc->x);    bmax.y = mathMax3(va->y, vb->y, vc->y);    bmax.z = mathMax3(va->z, vb->z, vc->z);

        //add radius of ray (just in case)
        bmin -= r; bmax += r;

        t =  segmentBox(&start, &end, &bmin, &bmax, 1);
        if (t < 0.0f || t >= ct) { continue; }

       // if (testSegmentAABB(start, end, bmin, bmax))
        {
          //drawCube(bmin.x,bmin.y,bmin.z,  bmax.x-bmin.x, bmax.y-bmin.y, bmax.z-bmin.z);
         //printf("testseg %d \n", i);

          tri.setValue(va, vb, vc);    tri.calcNormal();
          
         //to fix the plane hit problem --
         //cheat and push the triangle along its normal closer
            tri.x0 = tri.x0 + tri.nx*r;
            tri.y0 = tri.y0 + tri.ny*r;
            tri.z0 = tri.z0 + tri.nz*r;
            tri.x1 = tri.x1 + tri.nx*r;
            tri.y1 = tri.y1 + tri.ny*r;
            tri.z1 = tri.z1 + tri.nz*r;
            tri.x2 = tri.x2 + tri.nx*r;
            tri.y2 = tri.y2 + tri.ny*r;
            tri.z2 = tri.z2 + tri.nz*r;

          //note -- plane test is in the triangle check
          t = tri.lineTest(start.x, start.y, start.z, end.x, end.y, end.z,  r, true);
          if (t == 999.0f) { continue; }  //tri not hit   
          //if (lastTriBackHit) { continue; }
         // if (tri.bBackHit) { continue; } //facing away -- we dont care for this one

          if (t < ct) { ct = t; ret = i;}      
          
        }//endif    

      }//nexti
  }//nextw

  //200 vs 1200 .. music to my ears
 // printf("lumptest %d/%d \n", debTest, pmesh->numFace);

  if (ret < 0) { return 999.0f; }
  i = ret;
    lastId = ret / 3;


    lastTri.setValue2( &(pmesh->vecVert[ pmesh->vecIndex[i] ]),  &(pmesh->vecVert[ pmesh->vecIndex[i+1] ]), &(pmesh->vecVert[ pmesh->vecIndex[i+2] ]) ); 
//  gamex::xVec3f p;  float u, v;
//  p = start + (end-start) * ct;
    // lastTri.getUv(p, &u, &v);

//todo -- what if the collison pos not good?
 //printf("t [%0.2f]  [%0.2f][%0.2f][%0.2f] \n", ct, p.x, p.y, p.z);
 //printf("uv [%0.2f] [%0.2f] \n", u, v);
 
  return ct;
}//mdxLumpBoxLineTest




static float mdxLumpBoxVertLineTest(xMdx4 * pmesh, xLumpMesh * lump,  gamex::xVec3f * vert, gamex::xVec3f start, gamex::xVec3f end, float r)
{
  int i, num;  
  gamex::xVec3f *va,*vb,*vc;
  gamex::xVec3f bmin, bmax;
  xTri tri;
  float t;  float ct;  int ret;
  xLumpBox * xb; int w; int k;

  num = pmesh->numFace * 3;

  lastId = -1;
  ret = -1;  ct = 1.0f;
  t = 1.0f;

  r =0.5f;

  for (w=0; w < lump->numBox; w+=1)
  {

    xb = &lump->vecBox[w];
    t =  segmentBox(&start, &end, &xb->min, &xb->max, r);
    if (t < 0.0f || t >= ct) { continue; }
      
      for (k = 0; k < xb->numTri; k += 1)
      { 
        i = xb->vecTri[k] * 3;

        va = &(vert[ pmesh->vecIndex[i] ]);
        vb = &(vert[ pmesh->vecIndex[i+1] ]);
        vc = &(vert[ pmesh->vecIndex[i+2] ]);
     
        bmin.x = mathMin3(va->x, vb->x, vc->x);    bmin.y = mathMin3(va->y, vb->y, vc->y);    bmin.z = mathMin3(va->z, vb->z, vc->z);
        bmax.x = mathMax3(va->x, vb->x, vc->x);    bmax.y = mathMax3(va->y, vb->y, vc->y);    bmax.z = mathMax3(va->z, vb->z, vc->z);

        //add radius of ray (just in case)
        bmin -= r; bmax += r;
       
        t =  segmentBox(&start, &end, &bmin, &bmax, 1);
        if (t < 0.0f || t >= ct) { continue; }

      

          tri.setValue(va, vb, vc);    tri.calcNormal();
     
          //to fix the plane hit problem --
         //cheat and push the triangle along its normal closer
            tri.x0 = tri.x0 + tri.nx*r;
            tri.y0 = tri.y0 + tri.ny*r;
            tri.z0 = tri.z0 + tri.nz*r;
            tri.x1 = tri.x1 + tri.nx*r;
            tri.y1 = tri.y1 + tri.ny*r;
            tri.z1 = tri.z1 + tri.nz*r;
            tri.x2 = tri.x2 + tri.nx*r;
            tri.y2 = tri.y2 + tri.ny*r;
            tri.z2 = tri.z2 + tri.nz*r;

          //note -- plane test is in the triangle check
          t = tri.lineTest(start.x, start.y, start.z, end.x, end.y, end.z,  r, true);
          if (t == 999.0f) { continue; }  //tri not hit   
          //if (tri.bBackHit) { continue; } //facing away -- we dont care for this one

          if (t < ct) { ct = t; ret = i;}      
        
      }//nextk
  }//nextw
  

  if (ret < 0) { return 999.0f; }
  i = ret;
    lastId = ret / 3;


  lastTri.setValue(&(vert[ pmesh->vecIndex[i] ]),  &(vert[ pmesh->vecIndex[i+1] ]), &(vert[ pmesh->vecIndex[i+2] ]) );
 
  return ct;
}//mdxlumpboxvertlinetest












xColMdx::xColMdx(void) 
{ 
  t = 0.0f;  scale = 1.0f; 
  bHit = false;  bBack = false;
  yaw = 0.0f;  nyaw = 0.0f;
  //lastu = lastv = 0.0f;
  lastbu = lastbv = 0.0f;
  lastTriId = -1;   

  mdx = 0;
  altVert = 0;
  mbox = 0;
}//ctor



//set pos, ori manually
void 
xColMdx::updateMatrix(void) 
{
  ori.setMatrix(transMat.m);
  transMat.m[12] = pos.x;  transMat.m[13] = pos.y;  transMat.m[14] = pos.z;  
  float * m; m = transMat.m;
   m[0] *= scale;    m[1] *= scale;     m[2] *=  scale;        
   m[4] *= scale;    m[5] *= scale;     m[6] *=  scale;
   m[8] *= scale;    m[9] *= scale;     m[10] *= scale;
}//updatemtx
  
  
float 
xColMdx::lineTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad, bool bIgnoreBack, float sret)
{
  float * raw;  float rx, ry, rz;
  static gamex::xVec3f va, vb, vc;
  va = *start;  vb = *end;

  if (mdx == 0) { return 999.0f; }

  //transform line to object coordinates
    raw = transMat.m;
    rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

      va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
      va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
      va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
          
    rx = vb.x - raw[12];  ry = vb.y - raw[13];  rz = vb.z - raw[14];

      vb.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
      vb.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
      vb.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

 //naive (only works with uniform)
    float invscale;
    //invscale = 1.0f / scale;
    //transmat is scaled so need to backscale 2x
    invscale = 1.0f / (scale*scale);  
    va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
    vb.x *= invscale;    vb.y *= invscale;    vb.z *= invscale;
    rad/=scale; //rad *= invscale;
   
    bHit = false;

    //missed aabb?
    //todo -- this one doesnt work with scaled (va,vb, rad is scaled so min max left alone is ok.. )
    //.. no i mean doesnt work.. rotated?
    //only seems to fail on pitch rotation.. 
    //update: unrelated to this part, the min max box is not exported properly for the leg animation


    t =  segmentBox(&va, &vb, &min, &max, rad);
    //if (rad==2.0f) { printf("aabbox %0.2f \n", t); }
    if (t <0.0f || t> 1.0f || t >= sret) { return 999.0f; }

  //  if (testSegmentAABB(va, vb,  min, max)==false)
//    { return 999.0f; }

    if (mbox != 0)
    {
     if (altVert != 0)
     { t = mdxLumpBoxVertLineTest(mdx, mbox, altVert, va, vb, rad); }
     else{ t = mdxLumpBoxLineTest(mdx, mbox, va, vb, rad);  }
    // printf("lumpboxtest %0.2f \n", t);
    }
    else
    {
     if (altVert != 0)
     { t = mdxVertLineTest(mdx, altVert,va, vb, rad);  }
     else {  t = mdxLineTest(mdx, va, vb, rad); }
    }//endif

  //hit triangle (hit point is on line)
  if (t >= 0.0f && t <= 1.0f )
  {
    //transform triangle normal by colob normal
    lastTri.calcNormal();
    rx = lastTri.nx;    ry = lastTri.ny;    rz = lastTri.nz;    

    lastNorm.x = raw[0] * rx + raw[4] * ry + raw[8] * rz;
    lastNorm.y = raw[1] * rx + raw[5] * ry + raw[9] * rz;
    lastNorm.z = raw[2] * rx + raw[6] * ry + raw[10] * rz;

    bHit = true;
  //  bBack = colMesh->lastTri->bBackHit;

    lastTriId = lastId;

    colPos = *start +(*end - *start) * t;

    //not enough.. colpos is in the world coordinates
    //we need a colpos in model coordinates 
    //update: now its vc
    vc = va + (vb - va) *t;

    //lastTri.getUv(vc, &lastu, &lastv);
    lastTri.getBary(vc, &lastbu, &lastbv); 
  }//endif 

  return t;
}//linetest





/*
void bulletTest(gamex::xVec3f * v0, gamex::xVec3f * v1, float r,
 gamex::xVec3f * pos, gamex::xQuat * ori, xMdx4 * mesh)
 {
  static xColMdx  cm;
  static gamex::xVec3f tri[3];
  float bu, bv;
  gamex::xVec3f p;
 
   cm.mdx = mesh;
   cm.ori = *ori;
   cm.pos = *pos;
   cm.updateMatrix();
 
   cm.lineTest(v0, v1, r, true);
   
   if (cm.bHit == false) { return; }
  
//todo -- disable depth test  
    getTri(cm.lastTriId, mesh, cm.transMat.m, tri);
     glBegin(GL_TRIANGLES);
       glVertex3fv(&tri[0].x);
       glVertex3fv(&tri[1].x);
       glVertex3fv(&tri[2].x);
     glEnd();
  
     bu = cm.lastbu;  bv = cm.lastbv;
     fromBary(tri, bu, bv, &p);
     glColor3f(0,0,0);
     glBegin(GL_POINTS); glVertex3fv(&p.x); glEnd();
  
 }//bullettest
*/
 
 


void fromBary(gamex::xVec3f * tri, float u, float  v, gamex::xVec3f * ret)
{
  float w;
  w = 1 - (u+v); 
//  ret->x = (u*tri[0].x + v*tri[1].x + w*tri[2].x); 
//  ret->y = (u*tri[0].y + v*tri[1].y + w*tri[2].y); 
//  ret->z = (u*tri[0].z + v*tri[1].z + w*tri[2].z); 
  ret->x = (u*tri[2].x + v*tri[1].x + w*tri[0].x); 
  ret->y = (u*tri[2].y + v*tri[1].y + w*tri[0].y); 
  ret->z = (u*tri[2].z + v*tri[1].z + w*tri[0].z); 

//u v w  is distance to edge..
//  *ret_u = u0 + (u2-u0)*bu + (u1-u0) * bv;
//  *ret_v = v0 + (v2-v0)*bu + (v1-v0) * bv;
}//frombary


//todo -- 4? and store normal as well?
//.. i guess it will be needed all the time(?)
//gamex::xVec3f myTri[3];

 //xColMdx returns lastid as index

 
//tri is a gamex::xVec3f[3] at least
void getTri(int i, xMdx4 * a, float m[16], gamex::xVec3f * tri)
{
 int w; int k; gamex::xVec3f r;
 for (w=0;w<3;w+=1)
 {
   k = a->vecIndex[i+w];
   r = a->vecVert[k].pos;
    tri[w].x = m[0] * r.x + m[4] * r.y + m[8] * r.z + m[12];
    tri[w].y = m[1] * r.x + m[5] * r.y + m[9] * r.z  + m[13];
    tri[w].z = m[2] * r.x + m[6] * r.y + m[10] * r.z + m[14];
 }//nextw
}//gettri



static int mdxGetTriDist(xMdx4 * pmesh, gamex::xVec3f * vert, gamex::xVec3f p, float r, mVertx * vec, int vmax)
{
  int i, num;    xTri tri;
  float t;   int ret;
  gamex::xVec3f *va,*vb,*vc;
  gamex::xVec3f bmin, bmax;
  
  num = pmesh->numFace * 3;
  ret = 0;
  
  //todo -- this can use some serious optimisation


  for (i = 0; i < num; i+= 3)
  { 
    if (vert == 0)
    {
     va = &(pmesh->vecVert[ pmesh->vecIndex[i] ].pos);
     vb = &(pmesh->vecVert[ pmesh->vecIndex[i+1] ].pos);
     vc = &(pmesh->vecVert[ pmesh->vecIndex[i+2] ].pos);
    } 
    else 
    {
     va = &(vert[ pmesh->vecIndex[i] ]);
     vb = &(vert[ pmesh->vecIndex[i+1] ]);
     vc = &(vert[ pmesh->vecIndex[i+2] ]);
    }

    bmin.x = mathMin3(va->x, vb->x, vc->x);    bmin.y = mathMin3(va->y, vb->y, vc->y);    bmin.z = mathMin3(va->z, vb->z, vc->z);
    bmax.x = mathMax3(va->x, vb->x, vc->x);    bmax.y = mathMax3(va->y, vb->y, vc->y);    bmax.z = mathMax3(va->z, vb->z, vc->z);
    
    //aabb check
     if (p.x + r < bmin.x) { continue; }
     if (p.y + r < bmin.y) { continue; }
     if (p.z + r < bmin.z) { continue; }
     if (p.x - r > bmax.x) { continue; }
     if (p.y - r > bmax.y) { continue; }
     if (p.z - r > bmax.z) { continue; }
    
    tri.setValue(va, vb, vc);    tri.calcNormal();
    t = tri.getDist(p.x, p.y, p.z, 0);
   // printf("tri dist %0.2f \n", t);
      if ( t < r)
      {
       // vec[ret] = i;
         vec[ret].rgba = i;
         vec[ret].pos = *va;
         vec[ret].u = (pmesh->vecVert[ pmesh->vecIndex[i] ]).u;
         vec[ret].v = (pmesh->vecVert[ pmesh->vecIndex[i] ]).v;
         vec[ret+1].rgba = i+1;
         vec[ret+1].pos = *vb;
         vec[ret+1].u = (pmesh->vecVert[ pmesh->vecIndex[i+1] ]).u;
         vec[ret+1].v = (pmesh->vecVert[ pmesh->vecIndex[i+1] ]).v;
         vec[ret+2].rgba = i+2;
         vec[ret+2].pos = *vc;
         vec[ret+2].u = (pmesh->vecVert[ pmesh->vecIndex[i+2] ]).u;
         vec[ret+2].v = (pmesh->vecVert[ pmesh->vecIndex[i+2] ]).v;

        ret +=3; if (ret>= vmax) { return ret; }
      }//endif
  }//nexti     
  return ret;
}//gettridist






static int mdxBoxGetTriDist(xMdx4 * pmesh, xLumpMesh * lump, gamex::xVec3f * vert, gamex::xVec3f p, float r, mVertx * vec, int vmax)
{
  int i, num;    xTri tri;
  float t;   int ret;
  gamex::xVec3f *va,*vb,*vc;
  gamex::xVec3f bmin, bmax;
  xLumpBox * xb; int w; int k;
   
  num = pmesh->numFace * 3;
  ret = 0;
  
  //todo -- this can use some serious optimisation
    //update-- optimised by lumpbox

  for (w=0; w < lump->numBox; w+=1)
  {

    xb = &lump->vecBox[w];
    
       //aabb check
         if (p.x + r < xb->min.x) { continue; }
         if (p.y + r < xb->min.y) { continue; }
         if (p.z + r < xb->min.z) { continue; }
         if (p.x - r > xb->max.x) { continue; }
         if (p.y - r > xb->max.y) { continue; }
         if (p.z - r > xb->max.z) { continue; }
       
      for (k = 0; k < xb->numTri; k += 1)
      { 
        i = xb->vecTri[k] * 3; 
  
        if (vert == 0)
        {
         va = &(pmesh->vecVert[ pmesh->vecIndex[i] ].pos);
         vb = &(pmesh->vecVert[ pmesh->vecIndex[i+1] ].pos);
         vc = &(pmesh->vecVert[ pmesh->vecIndex[i+2] ].pos);
        } 
        else 
        {
         va = &(vert[ pmesh->vecIndex[i] ]);
         vb = &(vert[ pmesh->vecIndex[i+1] ]);
         vc = &(vert[ pmesh->vecIndex[i+2] ]);
        }

        bmin.x = mathMin3(va->x, vb->x, vc->x);    bmin.y = mathMin3(va->y, vb->y, vc->y);    bmin.z = mathMin3(va->z, vb->z, vc->z);
        bmax.x = mathMax3(va->x, vb->x, vc->x);    bmax.y = mathMax3(va->y, vb->y, vc->y);    bmax.z = mathMax3(va->z, vb->z, vc->z);
        
        //aabb check
         if (p.x + r < bmin.x) { continue; }
         if (p.y + r < bmin.y) { continue; }
         if (p.z + r < bmin.z) { continue; }
         if (p.x - r > bmax.x) { continue; }
         if (p.y - r > bmax.y) { continue; }
         if (p.z - r > bmax.z) { continue; }
        
        tri.setValue(va, vb, vc);    tri.calcNormal();
        t = tri.getDist(p.x, p.y, p.z, 0);
       // printf("tri dist %0.2f \n", t);
          if ( t < r)
          {
           // vec[ret] = i;
             vec[ret].rgba = i;
             vec[ret].pos = *va;
             vec[ret].u = (pmesh->vecVert[ pmesh->vecIndex[i] ]).u;
             vec[ret].v = (pmesh->vecVert[ pmesh->vecIndex[i] ]).v;

             vec[ret+1].rgba = i+1;
             vec[ret+1].pos = *vb;
             vec[ret+1].u = (pmesh->vecVert[ pmesh->vecIndex[i+1] ]).u;
             vec[ret+1].v = (pmesh->vecVert[ pmesh->vecIndex[i+1] ]).v;

             vec[ret+2].rgba = i+2;
             vec[ret+2].pos = *vc;
             vec[ret+2].u = (pmesh->vecVert[ pmesh->vecIndex[i+2] ]).u;
             vec[ret+2].v = (pmesh->vecVert[ pmesh->vecIndex[i+2] ]).v;

            ret +=3; if (ret>= vmax) { return ret; }
          }//endif
      }//nextk
  }//nextw      
  return ret;
}//gettridistbox


int 
xColMdx::findTriCube(gamex::xVec3f * p, float rad, mVertx * vec, int vmax)
{
 float * raw;  float rx, ry, rz;
 static gamex::xVec3f va, vb, vc;
  va = *p;  

  if (mdx == 0) { return 0; }

  //transform point to object coordinates
    raw = transMat.m;
    rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

      va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
      va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
      va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
          

 //naive (only works with uniform)
    float invscale;
    //invscale = 1.0f / scale;
    //transmat is scaled so need to backscale 2x
    invscale = 1.0f / (scale*scale);  
    va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
    rad/=scale; 
   
   //todo -- check if p is inside 
   //warning -- we need to project the uvs too.. 
   //maybe return list mvertx where rgba is actually the index of the tri?
   //  if (altVert != 0)
    //{ t = mdxVertLineTest(mdx, altVert,va, vb, rad);  }
    //else {  t = mdxLineTest(mdx, va, vb, rad); }
 
    int ret;
    if (mbox != 0)
    { 
      //return mdxBoxGetTriDist(mdx, mbox, altVert, va, rad,  vec, vmax);
      ret = mdxBoxGetTriDist(mdx, mbox, altVert, va, rad,  vec, vmax);
    }
    else 
    { ret = mdxGetTriDist(mdx, altVert, va, rad,  vec, vmax); }
    
   //return in world coordinates
   //(function is only used by actholes its ok)
      int i; mVertx * v;
      for (i=0;i<ret;i+=1)
      {
        v = &vec[i];
        rx = v->pos.x ;        ry = v->pos.y ;        rz = v->pos.z ;
          v->pos.x = raw[0] * rx + raw[4] * ry + raw[8]  * rz + raw[12];
          v->pos.y = raw[1] * rx + raw[5] * ry + raw[9]  * rz + raw[13];
          v->pos.z = raw[2] * rx + raw[6] * ry + raw[10] * rz + raw[14];
         // printf("raw [%0.2f][%0.2f][%0.2f] \n", raw[12], raw[13], raw[14] );
      }//nexti 
      
    return ret;
}//findtri





static float mdxLineTestCustomRange(xMdx4 * pmesh, int startTri, int numTri, gamex::xVec3f start, gamex::xVec3f end, float r)
{
  int i, num;  
  int k;
  gamex::xVec3f *va,*vb,*vc;
  gamex::xVec3f bmin, bmax;
  xTri tri;
  float t;  float ct;  int ret;

  num = pmesh->numFace * 3;

  lastId = -1;
  ret = -1;  ct = 1.0f;
  t = 1.0f;

  int sk, nk;
  sk = startTri * 3;
  nk = numTri * 3;

//  for (i = 0; i < num; i+= 3)
  for (k = 0; k < nk; k+= 3)
  { 
    i = sk + k;
    va = &(pmesh->vecVert[ pmesh->vecIndex[i] ].pos);
    vb = &(pmesh->vecVert[ pmesh->vecIndex[i+1] ].pos);
    vc = &(pmesh->vecVert[ pmesh->vecIndex[i+2] ].pos);
 
    //because of the sheer number this also uses up a lot of resources
    bmin.x = mathMin3(va->x, vb->x, vc->x);    bmin.y = mathMin3(va->y, vb->y, vc->y);    bmin.z = mathMin3(va->z, vb->z, vc->z);
    bmax.x = mathMax3(va->x, vb->x, vc->x);    bmax.y = mathMax3(va->y, vb->y, vc->y);    bmax.z = mathMax3(va->z, vb->z, vc->z);

    //add radius of ray (just in case)
    bmin -= r; bmax += r;

    t =  segmentBox(&start, &end, &bmin, &bmax, 1);
    if (t < 0.0f || t >= ct) { continue; }

   // if (testSegmentAABB(start, end, bmin, bmax))
    {
      //drawCube(bmin.x,bmin.y,bmin.z,  bmax.x-bmin.x, bmax.y-bmin.y, bmax.z-bmin.z);
     //printf("testseg %d \n", i);

      tri.setValue(va, vb, vc);    tri.calcNormal();
      
     //to fix the plane hit problem --
     //cheat and push the triangle along its normal closer
        tri.x0 = tri.x0 + tri.nx*r;
        tri.y0 = tri.y0 + tri.ny*r;
        tri.z0 = tri.z0 + tri.nz*r;
        tri.x1 = tri.x1 + tri.nx*r;
        tri.y1 = tri.y1 + tri.ny*r;
        tri.z1 = tri.z1 + tri.nz*r;
        tri.x2 = tri.x2 + tri.nx*r;
        tri.y2 = tri.y2 + tri.ny*r;
        tri.z2 = tri.z2 + tri.nz*r;

      //note -- plane test is in the triangle check
      t = tri.lineTest(start.x, start.y, start.z, end.x, end.y, end.z,  r, true);
      if (t == 999.0f) { continue; }  //tri not hit   
      //if (lastTriBackHit) { continue; }
     // if (tri.bBackHit) { continue; } //facing away -- we dont care for this one

      if (t < ct) { ct = t; ret = i;}      
      
    }//endif    

  }//nexti

  if (ret < 0) { return 999.0f; }
  i = ret;
  lastId = ret / 3;

    lastTri.setValue2( &(pmesh->vecVert[ pmesh->vecIndex[i] ]),  &(pmesh->vecVert[ pmesh->vecIndex[i+1] ]), &(pmesh->vecVert[ pmesh->vecIndex[i+2] ]) ); 
//  gamex::xVec3f p;  float u, v;
//  p = start + (end-start) * ct;
    // lastTri.getUv(p, &u, &v);

//todo -- what if the collison pos not good?
 //printf("t [%0.2f]  [%0.2f][%0.2f][%0.2f] \n", ct, p.x, p.y, p.z);
 //printf("uv [%0.2f] [%0.2f] \n", u, v);
 
  return ct;
}//mdxlinetestcustomrange



float 
xColMdx::lineTestRange(gamex::xVec3f * start, gamex::xVec3f * end, float rad, int startTri, int numTri, bool bIgnoreBack, float sret)
{
  float * raw;  float rx, ry, rz;
  static gamex::xVec3f va, vb, vc;
  va = *start;  vb = *end;

  if (mdx == 0) { return 999.0f; }

  //transform line to object coordinates
    raw = transMat.m;
    rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

      va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
      va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
      va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
          
    rx = vb.x - raw[12];  ry = vb.y - raw[13];  rz = vb.z - raw[14];

      vb.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
      vb.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
      vb.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

 //naive (only works with uniform)
    float invscale;
    //invscale = 1.0f / scale;
    //transmat is scaled so need to backscale 2x
    invscale = 1.0f / (scale*scale);  
    va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
    vb.x *= invscale;    vb.y *= invscale;    vb.z *= invscale;
    rad/=scale; //rad *= invscale;
   
    bHit = false;

    t =  segmentBox(&va, &vb, &min, &max, rad);
    //if (rad==2.0f) { printf("aabbox %0.2f \n", t); }
    if (t <0.0f || t> 1.0f || t >= sret) { return 999.0f; }

   //t = mdxLineTest(mdx, va, vb, rad); 
   t = mdxLineTestCustomRange(mdx, startTri, numTri, va, vb, rad); 

  //hit triangle (hit point is on line)
  if (t >= 0.0f && t <= 1.0f )
  {
    //transform triangle normal by colob normal
    rx = lastTri.nx;    ry = lastTri.ny;    rz = lastTri.nz;    

    lastNorm.x = raw[0] * rx + raw[4] * ry + raw[8] * rz;
    lastNorm.y = raw[1] * rx + raw[5] * ry + raw[9] * rz;
    lastNorm.z = raw[2] * rx + raw[6] * ry + raw[10] * rz;

    bHit = true;
  //  bBack = colMesh->lastTri->bBackHit;

    lastTriId = lastId;

    colPos = *start +(*end - *start) * t;

    //not enough.. colpos is in the world coordinates
    //we need a colpos in model coordinates 
    //update: now its vc
    vc = va + (vb - va) *t;

    //lastTri.getUv(vc, &lastu, &lastv);
    lastTri.getBary(vc, &lastbu, &lastbv); 
  }//endif 

  return t;
}//linetest
























