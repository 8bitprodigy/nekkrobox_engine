#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch

#include "oglExt.h"
#include "xDraw.h"

#include "xSegmentBox.h"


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



bool pointObbTest(gamex::xVec3f * p, float rad,
 float scale, gamex::xVec3f * bpos, gamex::xQuat * bori, gamex::xVec3f  * bmin, gamex::xVec3f * bmax)
{
  static gamex::xVec3f va;   
  float rx, ry, rz;    float raw[16];
    va = *p;   
    bori->setMatrix(raw);
    raw[12] = bpos->x;    raw[13] = bpos->y;    raw[14] = bpos->z;
     
    //transform point to object coordinates

      rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

        va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
            
     //naive
      float invscale;
        invscale = 1.0f / (scale);  
        va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
        rad /= scale;
 
   if (va.x < bmin->x) { return false; }
   if (va.y < bmin->y) { return false; }
   if (va.z < bmin->z) { return false; }

   if (va.x > bmax->x) { return false; }
   if (va.y > bmax->y) { return false; }
   if (va.z > bmax->z) { return false; }

 return true;
}//pointobb



gamex::xVec3f pointObbDist(gamex::xVec3f * p,  float scale, gamex::xVec3f * bpos, gamex::xQuat * bori)
{
  static gamex::xVec3f va;   
  float rx, ry, rz;    float raw[16];
    va = *p;   
    bori->setMatrix(raw);
    raw[12] = bpos->x;    raw[13] = bpos->y;    raw[14] = bpos->z;
     
    //transform point to object coordinates

      rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

        va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
            
     //naive
      float invscale;
        invscale = 1.0f / (scale);  
        va.x *= invscale;    va.y *= invscale;    va.z *= invscale;

 return va;
}//pointobb


float lineObbTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad,
   float scale, gamex::xVec3f * bpos, gamex::xQuat * bori, gamex::xVec3f  * bmin, gamex::xVec3f * bmax)
  {
    static gamex::xVec3f va;    static gamex::xVec3f vb;
    float rx, ry, rz;    float raw[16];
 
    va = *start;    vb = *end;
    bori->setMatrix(raw);
    raw[12] = bpos->x;    raw[13] = bpos->y;    raw[14] = bpos->z;
     //transform line to object coordinates

     // raw = transMat.m;
      rx = va.x - raw[12];  ry = va.y - raw[13];  rz = va.z - raw[14];

        va.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        va.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        va.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;
            
      rx = vb.x - raw[12];  ry = vb.y - raw[13];  rz = vb.z - raw[14];

        vb.x = raw[0] * rx + raw[1] * ry + raw[2] * rz;
        vb.y = raw[4] * rx + raw[5] * ry + raw[6] * rz;
        vb.z = raw[8] * rx + raw[9] * ry + raw[10] * rz;

     //naive
      float invscale;
        invscale = 1.0f / (scale);  
        va.x *= invscale;    va.y *= invscale;    va.z *= invscale;
        vb.x *= invscale;    vb.y *= invscale;    vb.z *= invscale;
        rad /= scale;
 
    return testSegmentAABB(&va, &vb, bmin, bmax, rad);
  }//lineobb



  void drawObb(float scale, gamex::xVec3f  bpos, gamex::xQuat bori, 
               gamex::xVec3f bmin, gamex::xVec3f  bmax)
  {
    float m[16];    bori.setMatrix(m); 
    glPushMatrix();
      glTranslatef(bpos.x, bpos.y, bpos.z);
      glMultMatrixf(m);
      glScalef(scale, scale, scale);
        xDraw::drawCube2(bmin.x, bmin.y, bmin.z, bmax.x, bmax.y, bmax.z);
    glPopMatrix();
  }//drawobb




