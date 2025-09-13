

#pragma once

//temp tri used without colmesh

struct xTri
{
public:
  float x0, y0, z0;  
  float x1, y1, z1;  
  float x2, y2, z2;  
  float nx, ny, nz;

public:
  void calcNormal(void);

  void setValue(gamex::xVec3f * a, gamex::xVec3f * b, gamex::xVec3f * c);
  void setValue2(mVertx * a, mVertx * b, mVertx * c);
  float lineTest(float ax, float ay, float az,  
                 float bx, float by, float bz, float rad, bool bIgnoreBack);
                 
  void getBary(gamex::xVec3f p, float * ret_u, float * ret_v);
                 
  //returns squared distance from point to triangle
  float getDist(float wx, float wy, float wz, gamex::xVec3f * ret=0);
};//xtri


void 
xTri::setValue(gamex::xVec3f * a, gamex::xVec3f * b, gamex::xVec3f * c)
  {
    x0 = a->x;       y0 = a->y;      z0 = a->z;
    x1 = b->x;       y1 = b->y;      z1 = b->z;
    x2 = c->x;       y2 = c->y;      z2 = c->z;
  }//setvalue

  
void 
xTri::setValue2(mVertx * a, mVertx * b, mVertx * c)
  {
    x0 = a->pos.x;       y0 = a->pos.y;      z0 = a->pos.z;
    //u0 = a->u; v0 = a->v;

    x1 = b->pos.x;       y1 = b->pos.y;      z1 = b->pos.z;
   // u1 = b->u; v1 = b->v;

    x2 = c->pos.x;       y2 = c->pos.y;      z2 = c->pos.z;
   // u2 = c->u; v2 = c->v;
  }//setvalue2
  
  
void 
xTri::getBary(gamex::xVec3f p, float * ret_u, float * ret_v)
{
  gamex::xVec3f e0, e1, e2;
  float dot00, dot01, dot02, dot11, dot12;
  float invDenom;

  e0.setValue(x2-x0, y2-y0, z2-z0);
  e1.setValue(x1-x0, y1-y0, z1-z0);
  e2.setValue(p.x-x0, p.y-y0, p.z-z0);

  dot00 = gamex::xVec3f::dot(&e0, &e0);
  dot01 = gamex::xVec3f::dot(&e0, &e1);
  dot02 = gamex::xVec3f::dot(&e0, &e2);
  dot11 = gamex::xVec3f::dot(&e1, &e1);
  dot12 = gamex::xVec3f::dot(&e1, &e2);
 
  invDenom = 1.0f / (dot00 * dot11 - dot01 * dot01);
  *ret_u = (dot11 * dot02 - dot01 * dot12) * invDenom;
  *ret_v = (dot00 * dot12 - dot01 * dot02) * invDenom;
  //bw = 1.0f - (bu + bv);   

}//getbary
  
float 
xTri::lineTest(float ax, float ay, float az,  
               float bx, float by, float bz, float rad, bool bIgnoreBack)
      {
        float vx, vy, vz; float rx, ry, rz;
        float u;  float kx, ky, kz;  float dist;

        vx = bx - ax;         vy = by - ay;         vz = bz - az;
        rx = x0 - ax;         ry = y0 - ay;         rz = z0 - az;

        //todo -- is there a normal test?
        //aka ignore triangle that is backfacing

        //i guess this is the normal test but only seem to test if line is parralel
        u = (nx*rx + ny*ry +nz*rz);
        if (u == 0.0f) { return 999.0f; } //also check collision with backface
        //if (u > 0.0f) { return 999.0f; } 
        if (bIgnoreBack && (u>0.0f)) { return 999.0f; }
      //  lastTriBackHit = (u > 0.0f);  

        u /= (nx*vx+ny*vy+nz*vz);
        if (u < 0.0f || u > 1.0f) { return 999.0f; }

        kx = ax + (bx-ax) * u;
        ky = ay + (by-ay) * u;
        kz = az + (bz-az) * u;
   
        dist = getDist(kx, ky, kz, 0);

        if(dist <= 1.0f) { return u; }
        
        if (dist > (rad * rad)) { return 999.0f; }
 
        return u;
      }//linetest
      
      
void 
xTri::calcNormal(void)
    {
      float ax0, ay0, az0;      float bx0, by0, bz0;      float mag;

      ax0 = x1 - x0;      ay0 = y1 - y0;      az0 = z1 - z0;
      bx0 = x2 - x0;      by0 = y2 - y0;      bz0 = z2 - z0;

      nx = (ay0 * bz0) - (az0 * by0);
      ny = (az0 * bx0) - (ax0 * bz0);
      nz = (ax0 * by0) - (ay0 * bx0);

      mag = sqrtf(nx*nx + ny*ny +nz*nz);
      if (mag == 0.0f) {mag = 0.00001f;}
      mag = 1 / mag;
      nx *= mag;      ny *= mag;      nz *= mag;
    }//calcnormal

float 
xTri::getDist(float wx, float wy, float wz, gamex::xVec3f * ret)
{

  float ax0, ay0, az0, bx0, by0, bz0;
  float ax1, ay1, az1, bx1, by1, bz1;
  float ax2, ay2, az2, bx2, by2, bz2;
  float dz0, dz1, dz2;
  float rx, ry, rz;
  float kx, ky, kz;
  float wd, d;


  ax0 = x1 - x0;      ay0 = y1 - y0;      az0 = z1 - z0;
  bx0 = wx - x0;      by0 = wy - y0;      bz0 = wz - z0;
  kx = (ay0 * bz0) - (az0 * by0);
  ky = (az0 * bx0) - (ax0 * bz0);
  kz = (ax0 * by0) - (ay0 * bx0);
  dz0 = nx*kx + ny*ky + nz*kz;


  ax1 = x2 - x1;      ay1 = y2 - y1;      az1 = z2 - z1;
  bx1 = wx - x1;      by1 = wy - y1;      bz1 = wz - z1;     
  kx = (ay1 * bz1) - (az1 * by1);
  ky = (az1 * bx1) - (ax1 * bz1);
  kz = (ax1 * by1) - (ay1 * bx1);
  dz1 = nx*kx + ny*ky + nz*kz;


  ax2 = x0 - x2;      ay2 = y0 - y2;      az2 = z0 - z2;
  bx2 = wx - x2;      by2 = wy - y2;      bz2 = wz - z2;
  kx = (ay2 * bz2) - (az2 * by2);
  ky = (az2 * bx2) - (ax2 * bz2);
  kz = (ax2 * by2) - (ay2 * bx2);
  dz2 = nx*kx + ny*ky + nz*kz;


  //+++ //inside -- closest to plane
  if (dz0 >= 0 && dz1 >= 0 && dz2 >=0) 
  {
    d = (wx-x0)*nx  + (wy-y0)*ny  + (wz-z0)*nz; 
    //printf("d %0.2f \n", d);
    if (ret) {
      //closest point is the tested point projected to the triangle's plane 
      ret->x = wx - ( d * nx);
      ret->y = wy - ( d * ny);
      ret->z = wz - ( d * nz);
    }//endif2
    
    d *= d; //we need to return the squared distance to keep things simple

  }
  else   //-+- //vertex
  if (dz0 < 0 && dz1 >= 0 && dz2 < 0) 
  { 
    d = bx0*bx0 + by0*by0 + bz0*bz0;
    if (ret) { ret->x = x0; ret->y = y0; ret->z = z0; }
  } 
  else   //--+ //vertex
  if (dz0 < 0 && dz1 < 0 && dz2 >= 0) 
  {
    d = bx1*bx1 + by1*by1 + bz1*bz1;
    if (ret) { ret->x = x1; ret->y = y1; ret->z = z1; }
  }
  else   //+-- //vertex
  if (dz0 >= 0 && dz1 < 0 && dz2 < 0)
  { 
    d = bx2*bx2 + by2*by2 + bz2*bz2;
    if (ret) { ret->x = x2; ret->y = y2; ret->z = z2; }
  }
  else //-++  //edge
  if (dz0 < 0 && dz1 >= 0 && dz2 >= 0) 
  {
   wd = ((ax0 * bx0) + (ay0 * by0) + (az0*bz0) ) / ((ax0 * ax0) + (ay0 * ay0) + (az0*az0));
   if (wd < 0) { wd = 0;} if (wd > 1) { wd = 1; }
   rx = x0 + (x1 - x0) * wd;
   ry = y0 + (y1 - y0) * wd;
   rz = z0 + (z1 - z0) * wd;
   if (ret) { ret->x = rx; ret->y = ry; ret->z = rz;}  
   rx = wx-rx;   ry = wy-ry;  rz = wz-rz;
   d = rx*rx + ry*ry + rz*rz;
  }
  else  //+-+ //edge
  if (dz0 >= 0 && dz1 < 0 && dz2 >= 0) 
  {
   wd = ((ax1 * bx1) + (ay1 * by1) + (az1*bz1) ) / ((ax1 * ax1) + (ay1 * ay1) + (az1*az1));
   if (wd < 0) { wd = 0;} if (wd > 1) { wd = 1; }
   rx = x1 + (x2 - x1) * wd;
   ry = y1 + (y2 - y1) * wd;
   rz = z1 + (z2 - z1) * wd;
   if (ret) { ret->x = rx; ret->y = ry; ret->z = rz;}  
   rx = wx-rx;   ry = wy-ry;  rz = wz-rz;
   d = rx*rx + ry*ry + rz*rz;
  }
  else   //++- //edge
  if (dz0 >= 0 && dz1 >= 0 && dz2 < 0) 
  {
   wd = ((ax2 * bx2) + (ay2 * by2) + (az2*bz2) ) / ((ax2 * ax2) + (ay2 * ay2) + (az2*az2));
   if (wd < 0) { wd = 0;} if (wd > 1) { wd = 1; }
   rx = x2 + (x0 - x2) * wd;
   ry = y2 + (y0 - y2) * wd;
   rz = z2 + (z0 - z2) * wd;
   if (ret) { ret->x = rx; ret->y = ry; ret->z = rz;}  
   rx = wx-rx;   ry = wy-ry;  rz = wz-rz;
   d = rx*rx + ry*ry + rz*rz;
  }//endif
  else { /*printf("ctri  %0.2f %0.2f %0.2f \n",dz0,dz1,dz2);*/ return -1; } //got nan

  return d;
}//getdist


