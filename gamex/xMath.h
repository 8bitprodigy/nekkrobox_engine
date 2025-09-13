#pragma once

#include <math.h>
#include <cstring>


//todo -- cleanup

namespace gamex
{

  //3d vector  
  class xVec3f
  {
  public:
   float x, y, z;

  public:
    xVec3f(void):x(0.0f),y(0.0f),z(0.0f) {} 
    xVec3f(float ax, float ay, float az):x(ax),y(ay),z(az) {} 
    xVec3f(float v):x(v), y(v), z(v) {}
    xVec3f(const xVec3f &v):x(v.x),y(v.y),z(v.z) {}

   inline float getMagSqr(void)  {  return ((x*x) + (y*y) + (z*z)); }
   inline float getMag(void) { return sqrtf((x*x) + (y*y) + (z*z)); }

   inline float getDist(const gamex::xVec3f &v)
   { 
     float ax,ay,az; ax=v.x-x, ay=v.y-y; az=v.z-z;
     return sqrtf(ax*ax + ay*ay + az*az);
   }//getdist



   inline void normalise(void)
   {
    float a =  (x*x) + (y*y) + (z*z);
    if (a == 1.0f) return;
    a = 1.0f / sqrtf(a);
    x *= a; y *= a; z *= a;
   }//normalise

   inline void setValue(float ax, float ay, float az) { x = ax; y = ay; z = az; }

   inline float getDot(xVec3f * v)   { return ( (x * v->x) + (y * v->y) + (z * v->z) ); }
   inline float getDot(float ax, float ay, float az)   { return ( (x * ax) + (y * ay) + (z * az) ); }
   
   inline static float dot(xVec3f * a, xVec3f * b) { return ((a->x*b->x)+(a->y*b->y)+(a->z*b->z)); }


   inline xVec3f getCross(xVec3f &v)
   { return xVec3f((y * v.z) - (z * v.y), (z * v.x) - (x * v.z),  (x * v.y) - (y * v.x)); }

   inline void setCross(xVec3f &va, xVec3f &vb)
    {
      float ax, ay, az;
      ax = (va.y * vb.z) - (va.z * vb.y);
      ay = (va.z * vb.x) - (va.x * vb.z);
      az = (va.x * vb.y) - (va.y * vb.x);
      x = ax; y = ay; z = az;
    }//setcross


   inline xVec3f operator -(void) { return xVec3f(-x,-y,-z);  }

   inline void operator =(xVec3f &v) {      x = v.x;  y = v.y;    z = v.z;   }
   inline void operator =(float f) {      x = y = z = f;    }


   inline void operator +=(xVec3f &v){     x += v.x;   y += v.y;    z += v.z;   }
   inline void operator +=(float f) {      x += f;    y += f;      z += f;    }

   inline void operator -=(xVec3f&v) {     x -= v.x;   y -= v.y;    z -= v.z;   }
   inline void operator -=(float f) {      x -= f;    y -= f;      z -= f;    }

   inline void operator *=(xVec3f &v) {     x *= v.x;   y *= v.y;    z *= v.z;   }
   inline void operator *=(float f) {      x *= f;    y *= f;      z *= f;    }

   inline void operator /=(xVec3f &v)
    {  if (v.x == 0.0f || v.y == 0.0f || v.z == 0.0f) return; //protect from div by zero
      x /= v.x;   y /= v.y;    z /= v.z;   }

   inline void operator /=(float f)
    { if (f == 0.0f) return; //protect from div by zero
     f = 1.0f / f; //optimisation -- multiply by inverse rather than dividing 3 times
     x *= f;    y *= f;      z *= f;  }

   inline xVec3f operator +(xVec3f v){ return xVec3f(x + v.x,   y + v.y,   z + v.z);  }
   inline xVec3f operator +(float f){ return xVec3f(x + f,   y + f,   z + f);  }

   inline xVec3f operator -(const xVec3f &v) {return xVec3f(x - v.x,   y - v.y,   z - v.z);  }
   inline xVec3f operator -(float f) {return xVec3f(x - f,   y - f,   z - f);  }

   inline xVec3f operator *(xVec3f &v){ return xVec3f(x * v.x,   y * v.y,   z * v.z);  }
   inline xVec3f operator *(float f) { return xVec3f(x * f,   y * f,   z * f);  }

   inline xVec3f operator /(xVec3f &v)
   { if (v.x == 0.0f || v.y == 0.0f || v.z == 0.0f) return xVec3f(); //div by zero
    return xVec3f(x / v.x,   y / v.y,   z / v.z); }

   inline xVec3f operator /(float f)
   { if (f == 0.0f) return xVec3f(); //div by zero
    return xVec3f(x / f,   y / f,   z / f); }


  };//xvec3f



  //quaternion
  class xQuat
  {
  public:
   float x, y, z, w;

  public:
   xQuat(void):x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
   xQuat(float x_, float y_, float z_, float w_):
   x(x_), y(y_), z(z_), w(w_) {}

   inline xQuat operator - (void) { return xQuat(-x,-y,-z, w); }
   inline xQuat getConj(void) { return xQuat(-x,-y,-z, w); } //conjugate
   inline void invert(void) { x = -x; y = -y; z = -z; }
   inline void reset(void) { x=0.0f; y=0.0f; z=0.0f; w = 1.0f; }

   inline void mul(xQuat &b) //could be the same as operator *= with other quaternion
   {
    float tx, ty, tz, tw;
      tx = (w*b.x + x*b.w + y*b.z - z*b.y),
      ty = (w*b.y + y*b.w + z*b.x - x*b.z),
      tz = (w*b.z + z*b.w + x*b.y - y*b.x),
      tw = (w*b.w - x*b.x - y*b.y - z*b.z);
    x = tx; y = ty; z = tz; w = tw;
   }//multiply
/*
   inline void premul(xQuat &b) 
   {
    float tx, ty, tz, tw;
      tx = (b.x*w + b.w*x + b.z*y - b.y*z),
      ty = (b.y*w + b.w*y + b.x*z - b.z*x),
      tz = (b.z*w + b.w*z + b.y*x - b.x*y),
      tw = (b.w*w - b.x*x - b.y*y - b.z*z);
    x = tx; y = ty; z = tz; w = tw;
   }//multiply
*/

   inline void premul(xQuat &b) 
   {
    float tx, ty, tz, tw;
      tx = (b.w*x + b.x*w + b.y*z - b.z*y),
      ty = (b.w*y + b.y*w + b.z*x - b.x*z),
      tz = (b.w*z + b.z*w + b.x*y - b.y*x),
      tw = (b.w*w - b.x*x - b.y*y - b.z*z);
    x = tx; y = ty; z = tz; w = tw;
   }//multiply


   //assume b is inverted
   inline void invmul(xQuat &b) 
   {
    float tx, ty, tz, tw;
      tx = (w*b.x + x*-b.w + y*b.z - z*b.y),
      ty = (w*b.y + y*-b.w + z*b.x - x*b.z),
      tz = (w*b.z + z*-b.w + x*b.y - y*b.x),
      tw = (w*-b.w - x*b.x - y*b.y - z*b.z);
    x = tx; y = ty; z = tz; w = tw;
   }//multiply


   inline void mul2(float qx, float qy, float qz, float qw)
   {
     float tx, ty, tz, tw;
      tx = (w*qx + x*qw + y*qz - z*qy);
      ty = (w*qy + y*qw + z*qx - x*qz);
      tz = (w*qz + z*qw + x*qy - y*qx);
      tw = (w*qw - x*qx - y*qy - z*qz);
     x = tx; y = ty; z = tz; w = tw;
   }//mul2
   
   inline void normalise(void)
   {
    float mag = x*x+y*y+z*z+w*w;
    if (mag == 1.0f) return;
    mag = 1.0f / sqrtf(mag);
    x *= mag; y *= mag; z *= mag; w *= mag;  
   }//normalise

   float getMag(void)
   {
    return sqrtf(x*x+y*y+z*z+w*w);
   }//normalise

   inline void setVecSide(xVec3f &v)
   {
    v.x = 1.0f - 2.0f * ( y*y + z*z );
    v.y = 2.0f * ( x*y + z*w );
    v.z = 2.0f * ( x*z - y*w );
   }//vecside


   inline void setVecUp(xVec3f &v)
   {
    v.x = 2.0f * ( x*y - z*w );
    v.y = 1.0f - 2.0f * ( x*x + z*z );
    v.z = 2.0f * ( y*z + x*w );
   }//vecside


   //get front vector (based on converting to matrix)
   inline void setVecFront(xVec3f &v)
   {
      // * -1   because this is the front in opengl coordinate system
    v.x = -(2.0f * ( x*z + y*w ));
    v.y = -(2.0f * ( y*z - x*w ));
    v.z = -(1.0f - 2.0f * ( x*x + y*y ));
   }//vecfront


    inline xVec3f getFront(void)
    { return xVec3f( -(2.0f * ( x*z + y*w )), -(2.0f * ( y*z - x*w )),  -(1.0f - 2.0f * ( x*x + y*y )) ); }

    inline xVec3f getSide(void)
    { return xVec3f( 1.0f - 2.0f * ( y*y + z*z ), 2.0f * ( x*y + z*w ), 2.0f * ( x*z - y*w ) ); }
  
    inline xVec3f getUp(void)
    { return xVec3f(2.0f * ( x*y - z*w ), 1.0f - 2.0f * ( x*x + z*z ), 2.0f * ( y*z + x*w ) ); }


    inline float getFrontX(void)  { return  -(2.0f * ( x*z + y*w )); }
    inline float getFrontY(void)  { return  -(2.0f * ( y*z - x*w )); }
    inline float getFrontZ(void)  { return  -(1.0f - 2.0f * ( x*x + y*y )); }

    inline float getSideX(void) { return  1.0f - 2.0f * ( y*y + z*z ); }
    inline float getSideY(void) { return  2.0f * ( x*y + z*w ); }
    inline float getSideZ(void) { return  2.0f * ( x*z - y*w ); }

    inline float getUpX(void) { return 2.0f * ( x*y - z*w ); }
    inline float getUpY(void) { return 1.0f - 2.0f * ( x*x + z*z ); }
    inline float getUpZ(void) { return 2.0f * ( y*z + x*w ); }



/*
   //source
   //http://www.flipcode.com/documents/matrfaq.html#Q56
   //angle in radians
   inline void fromAxisAngle(float angle, float x_, float y_, float z_)
   {
    float sina;    angle *= 0.5f;    sina = sinf(angle);
    x = x_ * sina;    y = y_ * sina;    z = z_ * sina;    w = cosf(angle);
    normalise();
   }//fromaxangle
*/

   //idea from
   //http://www.flipcode.com/documents/matrfaq.html
   //using the axis angle conversion
   //to turn degrees into quaternion
   //and use that to turn the quat

   inline void rotPitch(float ang) 
   { ang *= 0.5f;    mul2(sinf(ang), 0.0f, 0.0f, cosf(ang) );    normalise(); }

   inline void rotYaw(float ang)
   { ang *= 0.5f;    mul2(0.0f, sinf(ang), 0.0f, cosf(ang) );    normalise(); }

   inline void rotRoll(float ang)
   { ang *= 0.5f;    mul2(0.0f,0.0f,  sinf(ang), cosf(ang) );    normalise(); }



    //source:
    // http://www.flipcode.com/documents/matrfaq.html#Q54
  
   //m should be the array in xMat (aka a float m[16])
   //note -- this only sets a rotation matrix -- no translate or scale
   inline void setMatrix(float * m)
   {
    
    float xx      = x * x;    float xy      = x * y;
    float xz      = x * z;    float xw      = x * w;
    float yy      = y * y;    float yz      = y * z;
    float yw      = y * w;
    float zz      = z * z;    float zw      = z * w;

    m[0]  = 1.0f - 2.0f * ( yy + zz );    m[4]  =     2.0f * ( xy - zw );    m[8]  =     2.0f * ( xz + yw );
    m[1]  =     2.0f * ( xy + zw );    m[5]  = 1.0f - 2.0f * ( xx + zz );    m[9]  =     2.0f * ( yz - xw );
    m[2]  =     2.0f * ( xz - yw );    m[6]  =     2.0f * ( yz + xw );    m[10] = 1.0f - 2.0f * ( xx + yy );
    m[3]  = m[7] = m[11] = m[12] = m[13] = m[14] = 0.0f;
    m[15] = 1.0f;
   
   }//setmatrix


    
    inline void mulVec3(gamex::xVec3f &v)
    {
      //based on:
      //  http://wonderfl.net/c/6w8P
    
          float xx = x * x;          float yy = y * y;          float zz = z * z;       
          float xy = x * y;          float yz = y * z;          float xz = x * z;
          float wx = w * x;          float wy = w * y;          float wz = w * z;
          float tx = v.x * (0.5f - yy - zz) + v.y * (xy - wz) + v.z * (xz + wy);
          float ty = v.x * (xy + wz) + v.y * (0.5f - xx - zz) + v.z * (yz - wx);
          float tz = v.x * (xz - wy) + v.y * (yz + wx) + v.z * (0.5f - xx - yy);
        
          v.x = tx * 2;          v.y = ty * 2;          v.z = tz * 2;   
    }//mulvec
    


  //based on
  //http://physicsforgames.blogspot.hu/2010/02/quaternions.html

   
  //lerps this quat to be beteen q1 and q2  at t time
   inline void nlerp(xQuat &q1, xQuat &q2, float t)
   {
    float dot, blend;
    
      dot = q1.w*q2.w + q1.x*q2.x + q1.y*q2.y + q1.z * q2.z;
      blend = 1.0f - t;

      if (dot < 0) { t = -t;}
      
        w = blend * q1.w + t * q2.w;
        x = blend * q1.x + t * q2.x;
        y = blend * q1.y + t * q2.y;
        z = blend * q1.z + t * q2.z;
       // not normalising by default 
   }//nlerp

  //todo -- lookat
  //todo -- sphererot

   float lookAtXYZ(float ax, float ay, float az,
     float bx, float by, float bz)
   {
     float yaw, pitch; float dx, dz; float am;
     x = 0.0f;  y = 0.0f;  z = 0.0f;  w = 1.0f;
     dx = bx - ax;      dz = bz - az;
     yaw = atan2f(dz, dx);
     am = cosf(yaw) * dx + sinf(yaw) * dz;
     pitch = atan2f(by-ay, am);
     rotYaw(-yaw-1.57f); rotPitch(pitch);
     return pitch;
   }//lookatxyz



   /*
    public function lookAtXYZ(ax:Number, ay:Number, az:Number,  bx:Number, by:Number, bz:Number):void  
    { var yaw:Number, pitch:Number;     var dx:Number, dz:Number;
      var am:Number;
      x = 0;  y = 0;  z = 0;  w = 1;
      dx = bx - ax;      dz = bz - az;
      yaw = Math.atan2(dz, dx);
      am = Math.cos(yaw) * dx + Math.sin(yaw) * dz;
      pitch = Math.atan2(by - ay, am);
      rotAxisY( -yaw - 1.57);      rotAxisX(pitch);     
    }//lookat 
*/

  void fromAxisAngle(float ang, float ax, float ay, float az)
  {
    float sina;
    ang *= 0.5f; sina = sinf(ang);
    x = ax * sina; y = ay * sina; z = az * sina; w = cosf(ang);
    normalise();
  }//fromaxis

  void ballRot(float vx, float vz, float rad)
  {
     float rot; float mag;
     xQuat tempq;
      mag = sqrt(vx * vx + vz * vz);
      if (mag <= 0.0f) { return; }
      rot = mag / rad; //rad*deltatime
      vx /= mag; vz /= mag;  //also cross vel with up (0,1,0)          
      tempq.fromAxisAngle(rot, vz, 0, -vx);
      premul(tempq);
     // tempq.mul(this); 
     // this.copyQuat(tempq);
  }//ballrot

  
  //ang * 0.5 .. that explains some scale problems with radius
/*
    public function fromAxisAngle(ang:Number, ax:Number, ay:Number, az:Number):void
    {   var sina:Number; ang * 0.5; sina = Math.sin(ang);
        x = ax * sina; y = ay * sina; z = az * sina; w = Math.cos(ang);
        normalise();
    }//fromaxis
*/
   /*
    public function ballRot(vx:Number, vz:Number, rad:Number):void
    {
      var rot:Number;  var mag:Number;
      mag = Math.sqrt(vx * vx + vz * vz); if (mag <= 0) { return; }
      rot = mag / rad; //rad*deltatime
      vx /= mag; vz /= mag;  //also cross vel with up (0,1,0)          
      tempq.fromAxisAngle(rot, -vz, 0, vx);
      tempq.mul(this);  this.copyQuat(tempq);
    }//ballrot
    */

  //probably wont be needed ever with nlerp around
/*
   inline void slerp(xQuat q1, xQuat q2, float t)
   {
    float scale;    float invscale;  float theta;
    float invsintheta;    float ang;

      ang = (q1.x*q2.x)+(q1.y*q2.y)+(q1.z*q2.z)+(q1.w*q2.w);
      
      if (ang < 0.0f)
    {     
          q1.x = -q1.x;     q1.y = -q1.y;  
         q1.z = -q1.z;     q1.w = -q1.w;
          ang = -ang;
      }//endif

      if ((ang + 1.0f) > 0.05f)
      {
       if ((1.0f - ang) >= 0.05f) // spherical interpolation
       {
         theta = acosf(ang);
         invsintheta = 1.0f / sinf(theta);
         scale = sinf(theta * (1.0f-t)) * invsintheta;
         invscale = sinf(theta * t) * invsintheta;
       }
       else // linear interploation
       {
         scale = 1.0f - t;
         invscale = t;
       }//endif
       }
       else
       {
             
     q2.x = -q1.y;  q2.y = q1.x;  q2.z = -q1.w;   q2.w = q1.z;

         scale = sinf(3.1415f * (0.5f - t));
         invscale = sinf(3.1415f * t);
       }//endif


     x = q1.x * scale + q2.x * invscale;
     y = q1.y * scale + q2.y * invscale;
     z = q1.z * scale + q2.z * invscale;
     w = q1.w * scale + q2.w * invscale;

   }//slerp
*/

  }; //classend





  //4x4Matrix
  class xMat
  {
  public:
   float m[16];

  public:

   xMat(void) 
    {
     memset(m, 0, 64); //16*4 -- 16 * 4byte
     m[0] = m[5] = m[10] = m[15] = 1.0f; 
    }//ctor

   inline void reset(void)
   {
    //reset to identity matrix

    memset(m, 0, 64); //16*4 -- 16 * 4byte
    m[0] = m[5] = m[10] = m[15] = 1.0f; 
   }//ident

    
    inline void copyMat(xMat * o) {  memcpy(m, o->m, 64);   }


   inline void quickInvert(void)
   {
    //note -- only correct if there is no scaling
    //transpose rotation part
     float t; //temp
     t = m[1]; m[1] = m[4]; m[4] = t;
     t = m[2]; m[2] = m[8]; m[8] = t;
     t = m[6]; m[6] = m[9]; m[9] = t;

    //negate translation part
     m[12] = -m[12];   m[13] = -m[13];   m[14] = -m[14];
   
   }//quickinvert

  //note -- not correct if result is a or b
   inline static void multMatrix(xMat * ma, xMat * mb, xMat * result )
   { multMatrix(ma->m, mb->m, result->m); }
  
    //note -- not correct if result is a or b
    //needs 3  float[16]     r is result
    inline static void multMatrix(float * a, float * b, float * r )
    {

    //int i;
    // for (i = 0; i < 16; i +=4)
    // {
     // r.m[i] = a.m[0]*b.m[i]  +  a.m[4]* b.m[i+1]+a.m[8]*b.m[i+2] +  a.m[12]*b.m[i+3];
     // r.m[i+1] = a.m[1]*b.m[i] + a.m[5]*b.m[i+1] + a.m[9]*b.m[i+2] + a.m[13]*b.m[i+3];
     // r.m[i+2] = a.m[2]*b.m[i] + a.m[6]*b.m[i+1] + a.m[10]*b.m[i+2] + a.m[14]*b.m[i+3];
     // r.m[i+3] = a.m[3]*b.m[i] + a.m[7]*b.m[i+1] + a.m[11]*b.m[i+2] + a.m[15]*b.m[i+3];
    // }//nexti
    
      r[0] = a[0] * b[0] + a[4] * b[1] + a[8] * b[2] + a[12] * b[3];
      r[1] = a[1] * b[0] + a[5] * b[1] + a[9] * b[2] + a[13] * b[3];
      r[2] = a[2] * b[0] + a[6] * b[1] + a[10] * b[2] + a[14] * b[3];
      r[3] = a[3] * b[0] + a[7] * b[1] + a[11] * b[2] + a[15] * b[3];
          
      r[4] = a[0] * b[4] + a[4] * b[5] + a[8] * b[6] + a[12] * b[7];
      r[5] = a[1] * b[4] + a[5] * b[5] + a[9] * b[6] + a[13] * b[7];
      r[6] = a[2] * b[4] + a[6] * b[5] + a[10] * b[6] + a[14] * b[7];
      r[7] = a[3] * b[4] + a[7] * b[5] + a[11] * b[6] + a[15] * b[7];
          
      r[8] = a[0] * b[8] + a[4] * b[9] + a[8] * b[10] + a[12] * b[11];
      r[9] = a[1] * b[8] + a[5] * b[9] + a[9] * b[10] + a[13] * b[11];
      r[10] = a[2] * b[8] + a[6] * b[9] + a[10] * b[10] + a[14] * b[11];
      r[11] = a[3] * b[8] + a[7] * b[9] + a[11] * b[10] + a[15] * b[11];
          
      r[12] = a[0] * b[12] + a[4] * b[13] + a[8] * b[14] + a[12] * b[15];
      r[13] = a[1] * b[12] + a[5] * b[13] + a[9] * b[14] + a[13] * b[15];
      r[14] = a[2] * b[12] + a[6] * b[13] + a[10] * b[14] + a[14] * b[15];
      r[15] = a[3] * b[12] + a[7] * b[13] + a[11] * b[14] + a[15] * b[15];
    
   }//multmat



   //methods from Lighthouse3D's VSML
   //matrix functions that do the same as the opengl ones
   //namely gluPerspective
   //http://www.opengl.org/sdk/docs/man/xhtml/gluPerspective.xml
   //http://www.lighthouse3d.com/very-simple-libs/vsl-downloads/

   inline void setPerspective(float fov, float aspect, float nearp, float farp)
   {
   
    reset();

    float f = 1.0f / tanf( (fov*(3.1415f/180.f))*0.5f );

     m[0] = f / aspect;
     m[5] = f;
     m[10] = (farp + nearp) / (nearp - farp);
     m[14] = (2.0f * farp * nearp) / (nearp - farp);
     m[11] = -1.0f;
     m[15] = 0.0f;
   
   }//setperspective

   //https://www.khronos.org/registry/OpenGL-Refpages/gl2.1/xhtml/glOrtho.xml
    void setOrtho(float left, float right, float top, float bottom, float nearval, float farval)
    {
      reset();
      //todo -- test for div by 0 
      m[0] = 2.0f / (right-left);
      m[5] = 2.0f / (top-bottom);
      m[10] = 2.0f / (farval-nearval);
      m[12] = (right+left) / (right-left);
      m[13] = (top+bottom) / (top-bottom);
      m[14] = (farval+nearval) / (farval-nearval);
      m[15] = 1.0f;
    }//setortho


   inline void setView(xVec3f *pos, xQuat *ori)
   {
     gamex::xVec3f up;  gamex::xVec3f forw;   gamex::xVec3f side;
   
     ori->setVecFront(forw);    ori->setVecSide(side);    ori->setVecUp(up);
      //fix (using opengl front)
      forw.x = -forw.x;    forw.y = -forw.y;    forw.z = -forw.z;

      //identity matrix
     memset(m, 0, 64); //16*4 -- 16 * 4byte
     m[0] = m[5] = m[10] = m[15] = 1.0f; 
     m[0] = side.x;     m[4] = side.y;     m[8] = side.z;
     m[1] = up.x;     m[5] = up.y;     m[9] = up.z;
     m[2] = forw.x;     m[6] = forw.y;     m[10] = forw.z;

    //do the work of  glTranslatef(-posx, -posy, -posz);
     m[12] = (side.x *-pos->x) + (side.y * -pos->y) + (side.z * -pos->z);
     m[13] = (up.x *-pos->x) + (up.y * -pos->y) + (up.z * -pos->z);
     m[14] = (forw.x *-pos->x) + (forw.y * -pos->y) + (forw.z * -pos->z);

   }//setmodelview2

          

  //negative side for mirror
   inline void setViewDeb(xVec3f *pos, xQuat *ori)
   {
     gamex::xVec3f up;  gamex::xVec3f forw;   gamex::xVec3f side;
   
     ori->setVecFront(forw);    ori->setVecSide(side);    ori->setVecUp(up);
      //fix (using opengl front)
      forw.x = -forw.x;    forw.y = -forw.y;    forw.z = -forw.z;

      side *= -1;

      //identity matrix
     memset(m, 0, 64); //16*4 -- 16 * 4byte
     m[0] = m[5] = m[10] = m[15] = 1.0f; 
     m[0] = side.x;     m[4] = side.y;     m[8] = side.z;
     m[1] = up.x;     m[5] = up.y;     m[9] = up.z;
     m[2] = forw.x;     m[6] = forw.y;     m[10] = forw.z;

    //do the work of  glTranslatef(-posx, -posy, -posz);
     m[12] = (side.x *-pos->x) + (side.y * -pos->y) + (side.z * -pos->z);
     m[13] = (up.x *-pos->x) + (up.y * -pos->y) + (up.z * -pos->z);
     m[14] = (forw.x *-pos->x) + (forw.y * -pos->y) + (forw.z * -pos->z);

   }//setmodelview3

         
   //safe to use on self i guess //todo: test

   //returns 0 if unsuccesful
   int invert(void)
   {

   //source
   //http://www.codng.com/2011/02/gluunproject-for-iphoneios.html

    float temp[16];
    float det;
    int i;

    temp[0] =   m[5]*m[10]*m[15] - m[5]*m[11]*m[14] - m[9]*m[6]*m[15]
       + m[9]*m[7]*m[14] + m[13]*m[6]*m[11] - m[13]*m[7]*m[10];
    temp[4] =  -m[4]*m[10]*m[15] + m[4]*m[11]*m[14] + m[8]*m[6]*m[15]
       - m[8]*m[7]*m[14] - m[12]*m[6]*m[11] + m[12]*m[7]*m[10];
    temp[8] =   m[4]*m[9]*m[15] - m[4]*m[11]*m[13] - m[8]*m[5]*m[15]
       + m[8]*m[7]*m[13] + m[12]*m[5]*m[11] - m[12]*m[7]*m[9];
    temp[12] = -m[4]*m[9]*m[14] + m[4]*m[10]*m[13] + m[8]*m[5]*m[14]
       - m[8]*m[6]*m[13] - m[12]*m[5]*m[10] + m[12]*m[6]*m[9];
    temp[1] =  -m[1]*m[10]*m[15] + m[1]*m[11]*m[14] + m[9]*m[2]*m[15]
       - m[9]*m[3]*m[14] - m[13]*m[2]*m[11] + m[13]*m[3]*m[10];
    temp[5] =   m[0]*m[10]*m[15] - m[0]*m[11]*m[14] - m[8]*m[2]*m[15]
       + m[8]*m[3]*m[14] + m[12]*m[2]*m[11] - m[12]*m[3]*m[10];
    temp[9] =  -m[0]*m[9]*m[15] + m[0]*m[11]*m[13] + m[8]*m[1]*m[15]
       - m[8]*m[3]*m[13] - m[12]*m[1]*m[11] + m[12]*m[3]*m[9];
    temp[13] =  m[0]*m[9]*m[14] - m[0]*m[10]*m[13] - m[8]*m[1]*m[14]
       + m[8]*m[2]*m[13] + m[12]*m[1]*m[10] - m[12]*m[2]*m[9];
    temp[2] =   m[1]*m[6]*m[15] - m[1]*m[7]*m[14] - m[5]*m[2]*m[15]
       + m[5]*m[3]*m[14] + m[13]*m[2]*m[7] - m[13]*m[3]*m[6];
    temp[6] =  -m[0]*m[6]*m[15] + m[0]*m[7]*m[14] + m[4]*m[2]*m[15]
       - m[4]*m[3]*m[14] - m[12]*m[2]*m[7] + m[12]*m[3]*m[6];
    temp[10] =  m[0]*m[5]*m[15] - m[0]*m[7]*m[13] - m[4]*m[1]*m[15]
       + m[4]*m[3]*m[13] + m[12]*m[1]*m[7] - m[12]*m[3]*m[5];
    temp[14] = -m[0]*m[5]*m[14] + m[0]*m[6]*m[13] + m[4]*m[1]*m[14]
       - m[4]*m[2]*m[13] - m[12]*m[1]*m[6] + m[12]*m[2]*m[5];
    temp[3] =  -m[1]*m[6]*m[11] + m[1]*m[7]*m[10] + m[5]*m[2]*m[11]
       - m[5]*m[3]*m[10] - m[9]*m[2]*m[7] + m[9]*m[3]*m[6];
    temp[7] =   m[0]*m[6]*m[11] - m[0]*m[7]*m[10] - m[4]*m[2]*m[11]
       + m[4]*m[3]*m[10] + m[8]*m[2]*m[7] - m[8]*m[3]*m[6];
    temp[11] = -m[0]*m[5]*m[11] + m[0]*m[7]*m[9] + m[4]*m[1]*m[11]
       - m[4]*m[3]*m[9] - m[8]*m[1]*m[7] + m[8]*m[3]*m[5];
    temp[15] =  m[0]*m[5]*m[10] - m[0]*m[6]*m[9] - m[4]*m[1]*m[10]
       + m[4]*m[2]*m[9] + m[8]*m[1]*m[6] - m[8]*m[2]*m[5];

    det = m[0]*temp[0] + m[1]*temp[4] + m[2]*temp[8] + m[3]*temp[12];
    
    if (det == 0)   return 0;

    det = 1.0f / det;
   
    for (i = 0; i < 16; i++)  {    m[i] = temp[i] * det;   }

    return 1;
   }//invert

  }; //xMat




};//gamex




/*    
//matrix row order reminder


        Directx:                   Opengl:

        | 0  1  2  3  |            | 0  4  8  12 |
        |             |            |             |
        | 4  5  6  7  |            | 1  5  9  13 |
    M = |             |        M = |             |
        | 8  9  10 11 |            | 2  6  10 14 |
        |             |            |             |
        | 12 13 14 15 |            | 3  7  11 15 |

*/
