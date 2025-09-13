#pragma warning (disable : 4786)

#include "xGLCommon.h"
#include "xDraw.h"
#include <math.h>

namespace xDraw
{



void lineRect(float cx, float cy, float cw, float ch)
{
  cx = floorf(cx); cy= floorf(cy);
  glBegin(GL_LINES);
    glVertex2f(cx,cy);       glVertex2f(cx+cw,cy);
    glVertex2f(cx,cy+ch);    glVertex2f(cx+cw,cy+ch);
    glVertex2f(cx,cy);       glVertex2f(cx,cy+ch);
    glVertex2f(cx+cw,cy);    glVertex2f(cx+cw,cy+ch);
  glEnd();
}//drawline

void drawOutRect(float ax, float ay, float aw, float ah, float ms)
{
  ax = floorf(ax); ay = floorf(ay);
  glBegin(GL_TRIANGLE_STRIP);
    glVertex2f(ax-ms,ay-ms);    
    glVertex2f(ax,ay);   
    glVertex2f(ax+aw+ms,ay-ms);
    glVertex2f(ax+aw,ay);    
  glEnd();
  glBegin(GL_TRIANGLE_STRIP);
    glVertex2f(ax,ay+ah);    
    glVertex2f(ax-ms,ay+ah+ms);   
    glVertex2f(ax+aw,ay+ah);
    glVertex2f(ax+aw+ms,ay+ah+ms);    
  glEnd();
  glBegin(GL_TRIANGLE_STRIP);
    glVertex2f(ax-ms,ay-ms);  
    glVertex2f(ax-ms,ay+ah+ms);    
    glVertex2f(ax,ay);
    glVertex2f(ax,ay+ah);      
  glEnd();
  glBegin(GL_TRIANGLE_STRIP);
    glVertex2f(ax+aw+ms,ay-ms);    
    glVertex2f(ax+aw,ay);
    glVertex2f(ax+aw+ms,ay+ah+ms);   
    glVertex2f(ax+aw,ay+ah);      
  glEnd();
}//drawoutrect


void fillRect3(float ax, float ay, float xr, float yr, float u0, float v0, float u1, float v1)
{
  fillRect(ax-xr,ay-yr,xr+xr,yr+yr,u0,v0,u1,v1);
}//fillrect3


void fillRect(float ax, float ay, float aw, float ah, float u0, float v0, float u1, float v1)
  { 
    ax = floorf(ax); ay= floorf(ay);
     glBegin(GL_TRIANGLE_STRIP);
      glTexCoord2f(u0, v0);    glVertex2f(ax,    ay   ); //0
      glTexCoord2f(u0, v1);    glVertex2f(ax,    ay+ah); //1
      glTexCoord2f(u1, v0);    glVertex2f(ax+aw, ay   ); //2
      glTexCoord2f(u1, v1);    glVertex2f(ax+aw, ay+ah); //3
     glEnd();    
  }//drawrect

void fillRectx(float ax, float ay, float aw, float ah,  float az)
  { 
    ax = floorf(ax); ay= floorf(ay);
     glBegin(GL_TRIANGLE_STRIP);
       glVertex3f(ax, ay,       az); //0
       glVertex3f(ax, ay+ah,    az); //1
       glVertex3f(ax+aw, ay,    az); //2
       glVertex3f(ax+aw, ay+ah, az);//3
     glEnd();    
  }//drawrect

void roundRectFillx(float ax, float ay, float aw, float ah, float r, float az)
{
 glBegin(GL_TRIANGLE_STRIP);
         glVertex3f(ax+r,    ay, az); 
         glVertex3f(ax,    ay+r, az);
         glVertex3f(ax+aw-r, ay, az); 
         glVertex3f(ax+aw, ay+r, az); 
 glEnd();    
 glBegin(GL_TRIANGLE_STRIP);
         glVertex3f(ax,    ay+ah-r, az); 
         glVertex3f(ax+r,    ay+ah, az);
         glVertex3f(ax+aw, ay+ah-r, az); 
         glVertex3f(ax+aw-r, ay+ah, az); 
 glEnd(); 
     xDraw::fillRectx(ax,ay+r,aw,ah-r-r,az);
}//roundrectfillx

void drawSprite(float cx, float cy, float cw, float ch, float roll,
                float u0, float v0, float u1, float v1)
{

 cx = floorf(cx); cy = floorf(cy);

 float ca, sa;  float xw, yw;   float caxw, sayw, saxw, cayw;
 ca = cosf(roll);  sa = sinf(roll);  xw = cw*0.5f;  yw=ch*0.5f;
 caxw = ca*xw; sayw=sa*yw;
 saxw = sa*xw; cayw=ca*yw;

  glBegin(GL_TRIANGLE_STRIP); 
     glTexCoord2f(u0, v0);    glVertex2f(cx+(-caxw+sayw), cy+(-saxw-cayw)); //0
     glTexCoord2f(u1, v0);    glVertex2f(cx+(caxw +sayw), cy+(saxw-cayw)); //1
     glTexCoord2f(u0, v1);    glVertex2f(cx+(-caxw-sayw), cy+(-saxw+cayw));//2
     glTexCoord2f(u1, v1);    glVertex2f(cx+(caxw-sayw), cy+(saxw+cayw)); //3
   glEnd();

}//drawsprite

void camSprite(float * mat, float cx, float cy, float cz, float cw, float ch, float roll,
                float u0, float v0, float u1, float v1)
{

  float raw0, raw1, raw4, raw5, raw8, raw9;
  float caxw, sayw, saxw, cayw;
  float rx,ry;
  float ca, sa;
    ca = cosf(roll);      sa = sinf(roll);  
    caxw = ca*cw;        sayw = sa*ch;
    saxw = sa*cw;        cayw = ca*ch;
     raw0=mat[0];    raw1=mat[4];
     raw4=mat[1];    raw5=mat[5];
     raw8=mat[2];    raw9=mat[6];
     
    cw*=0.5f; ch*=0.5f;

    //so.. does eliminating pushmatrix makes this faster.. ?
    
    glBegin(GL_TRIANGLE_STRIP); 
        glTexCoord2f(u1, v1); 
       rx = -caxw+sayw;ry = -saxw-cayw;
       glVertex3f(
      raw0*rx + raw1*ry + cx,
      raw4*rx + raw5*ry + cy,
      raw8*rx + raw9*ry + cz);
       



        glTexCoord2f(u0, v1);
        rx = caxw +sayw; ry = saxw-cayw;
       glVertex3f(
      raw0*rx + raw1*ry + cx,
      raw4*rx + raw5*ry + cy,
      raw8*rx + raw9*ry + cz);
       
       glTexCoord2f(u1, v0);
        rx = -caxw-sayw; ry = -saxw+cayw;
      glVertex3f(
      raw0*rx + raw1*ry + cx,
      raw4*rx + raw5*ry + cy,
      raw8*rx + raw9*ry + cz);
       
       glTexCoord2f(u0, v0);
      rx = caxw-sayw; ry = saxw+cayw;
      glVertex3f(
      raw0*rx + raw1*ry + cx,
      raw4*rx + raw5*ry + cy,
      raw8*rx + raw9*ry + cz);
    glEnd();

   /*   
 glPushMatrix();
   glTranslatef(cx, cy, cz);  
   glMultMatrixf(mat);
    glRotatef((roll*57.29f), 0, 0, 1.0f);
       glBegin(GL_TRIANGLE_STRIP); 
          glTexCoord2f(u1, v1);  glVertex3f(cw, -ch, 0);   //0
          glTexCoord2f(u1, v0);  glVertex3f(cw, ch, 0);   //2
          glTexCoord2f(u0, v1);  glVertex3f(-cw, -ch, 0); //1
          glTexCoord2f(u0, v0);  glVertex3f(-cw, ch, 0); //3
       glEnd();
 glPopMatrix();
 */
}//matsprite


void drawLine(float ax, float ay, float bx, float by, float r, float u0, float v0, float u1, float v1)
{

  float ang;
  float sa, ca;
  ang = atan2f(by-ay, bx-ax);
  ca = cosf(ang)*r;
  sa = sinf(ang)*r;

  glBegin(GL_TRIANGLE_STRIP);
    glTexCoord2f(u0, v0);    glVertex2f(ax+sa, ay-ca); //0
    glTexCoord2f(u0, v1);    glVertex2f(ax-sa, ay+ca); //1
    glTexCoord2f(u1, v0);    glVertex2f(bx+sa, by-ca); //2
    glTexCoord2f(u1, v1);    glVertex2f(bx-sa, by+ca);//3
   glEnd();   

}//drawline


void drawLine3(float ax, float ay, float az, float bx, float by, float bz, float r, float u0, float v0, float u1, float v1)
{
  float ang;  float sa, ca;
  ang = atan2f(bz-az, bx-ax);
  //ang = -ang - 1.57f;
  ca = cosf(ang)*r;  sa = sinf(ang)*r;

  glBegin(GL_TRIANGLE_STRIP);
    glTexCoord2f(u0, v0);    glVertex3f(ax+sa,ay, az-ca); //0
    glTexCoord2f(u0, v1);    glVertex3f(ax-sa,ay, az+ca); //1
    glTexCoord2f(u1, v0);    glVertex3f(bx+sa,by, bz-ca); //2
    glTexCoord2f(u1, v1);    glVertex3f(bx-sa,by, bz+ca);//3
   glEnd();   
}//drawline3

void drawCube(float cx, float cy, float cz, float cw, float ch, float cd)
{
  glBegin(GL_LINES);
    glVertex3f(cx,cy,cz);       glVertex3f(cx+cw,cy,cz);
    glVertex3f(cx,cy+ch,cz);    glVertex3f(cx+cw,cy+ch,cz);
    glVertex3f(cx,cy,cz+cd);    glVertex3f(cx+cw,cy,cz+cd);
    glVertex3f(cx,cy+ch,cz+cd); glVertex3f(cx+cw,cy+ch,cz+cd);

    glVertex3f(cx,cy,cz);       glVertex3f(cx,cy+ch,cz);
    glVertex3f(cx+cw,cy,cz);    glVertex3f(cx+cw,cy+ch,cz);
    glVertex3f(cx,cy,cz+cd);    glVertex3f(cx,cy+ch,cz+cd);
    glVertex3f(cx+cw,cy,cz+cd); glVertex3f(cx+cw,cy+ch,cz+cd);

    glVertex3f(cx,cy,cz);       glVertex3f(cx,cy,cz+cd);
    glVertex3f(cx+cw,cy,cz);    glVertex3f(cx+cw,cy,cz+cd);
    glVertex3f(cx,cy+ch,cz);    glVertex3f(cx,cy+ch,cz+cd);
    glVertex3f(cx+cw,cy+ch,cz); glVertex3f(cx+cw,cy+ch,cz+cd);
  glEnd();
}//drawcube


void drawCube2(float x0, float y0, float z0, float x1, float y1, float z1)
{
  drawCube(x0,y0,z0,  x1-x0, y1-y0, z1-z0);

}//drawcube2

void fillCube2(float x0, float y0, float z0, float x1, float y1, float z1)
{
  fillCube(x0,y0,z0,  x1-x0, y1-y0, z1-z0);
}//fillcube2

void drawCube3(float cx, float cy, float cz, float xr, float yr, float zr)
{
  drawCube(cx-xr,cy-yr,cz-zr, xr*2,yr*2, zr*2);
}//drawcube3

void fillCube3(float cx, float cy, float cz, float xr, float yr, float zr)
{
  fillCube(cx-xr,cy-yr,cz-zr, xr*2,yr*2, zr*2);
}//fillcube3

void drawPlaneXZ(float yh,  float x0, float z0, float x1, float z1,
                 float u0, float v0, float u1, float v1) 
{

  glBegin(GL_TRIANGLE_STRIP);
    glTexCoord2f(u1, v0);    glVertex3f(x0, yh, z0);   
    glTexCoord2f(u1, v1);    glVertex3f(x0, yh, z1);   
    glTexCoord2f(u0, v0);    glVertex3f(x1, yh, z0);     
    glTexCoord2f(u0, v1);    glVertex3f(x1, yh, z1);    
  glEnd();
}//planexz

void drawPlaneXZSky(float yh,  float x0, float z0, float x1, float z1,
                 float u0, float v0, float u1, float v1) 
{

  glBegin(GL_TRIANGLE_STRIP);
    glTexCoord2f(u1, v0);    glVertex3f(x0, yh, z0);   
    glTexCoord2f(u0, v0);    glVertex3f(x1, yh, z0);   
    glTexCoord2f(u1, v1);    glVertex3f(x0, yh, z1);   
    glTexCoord2f(u0, v1);    glVertex3f(x1, yh, z1);    
  glEnd();
}//planexz



//tri flip: swap last 2
//quad flip: swap middle 2
//(in a way the same thing)
//0213

void fillCube(float x0, float  y0, float z0, float w, float h, float d )
{
  float  x1, y1, z1;  x1 = x0+w; y1=y0+h; z1=z0+d;
  
// glColor3f(1,1,1);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(1.0f, 1.0f);    glVertex3f(x0, y0, z0);    
    glTexCoord2f(1.0f, 0.0f);    glVertex3f(x0, y1, z0);   
    glTexCoord2f(0.0f, 1.0f);    glVertex3f(x1, y0, z0);   
    glTexCoord2f(0.0f, 0.0f);    glVertex3f(x1, y1, z0);    
  glEnd();

// glColor3f(1,1,0);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 1.0f);    glVertex3f(x0, y0, z1);    
    glTexCoord2f(1.0f, 1.0f);    glVertex3f(x1, y0, z1);    
    glTexCoord2f(0.0f, 0.0f);    glVertex3f(x0, y1, z1);    
    glTexCoord2f(1.0f, 0.0f);    glVertex3f(x1, y1, z1);    
  glEnd();

 //glColor3f(1,0,1);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f);    glVertex3f(x1, y0, z0);    
    glTexCoord2f(1.0f, 0.0f);    glVertex3f(x1, y1, z0);   
    glTexCoord2f(0.0f, 1.0f);    glVertex3f(x1, y0, z1);    
    glTexCoord2f(0.0f, 0.0f);    glVertex3f(x1, y1, z1);    
  glEnd(); 

 //glColor3f(0,1,1);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 1.0f);    glVertex3f(x0, y0, z0);    
    glTexCoord2f(1.0f, 1.0f);    glVertex3f(x0, y0, z1);  
    glTexCoord2f(0.0f, 0.0f);    glVertex3f(x0, y1, z0);  
    glTexCoord2f(1.0f, 0.0f);    glVertex3f(x0, y1, z1);   
  glEnd(); 

 //glColor3f(1,0,0);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f);    glVertex3f(x0, y0, z0);   
    glTexCoord2f(0.0f, 0.0f);    glVertex3f(x1, y0, z0);   
    glTexCoord2f(1.0f, 1.0f);    glVertex3f(x0, y0, z1);   
    glTexCoord2f(0.0f, 1.0f);    glVertex3f(x1, y0, z1);    
  glEnd();

 //glColor3f(0,0,1);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f);   glVertex3f(x0, y1, z0);  //0  
    glTexCoord2f(1.0f, 0.0f);   glVertex3f(x0, y1, z1);  //2     
    glTexCoord2f(0.0f, 1.0f);   glVertex3f(x1, y1, z0);  //1  
     glTexCoord2f(0.0f, 0.0f);   glVertex3f(x1, y1, z1);  //3  
  glEnd();
 
}//fillcube




//opengl lines are pixel width -- so this one uses 4 fillrect instead
void lineRect2(float cx, float cy, float cw, float ch)
{
  cx = floorf(cx); cy= floorf(cy);
  fillRect(cx,cy, cw,1);
  fillRect(cx,cy+ch-1, cw,1);
  fillRect(cx,cy, 1,ch);
  fillRect(cx+cw-1,cy, 1,ch);

}//linerect2



extern void drawEllipse(float ax, float ay, float rx, float ry, float w)
{
 float x0, y0, x1, y1;
  float x2, y2, x3, y3;
  int i; int num;  
  float ta;  float u;
  float rx2;
  float ry2;
   rx2 = rx + w;
   ry2 = ry + w;

  num = 16;

  u = 6.28f / float(num);
  ta = u;

  x2 = cosf(ta) * rx + ax;
  y2 = sinf(ta) * ry + ay;
  x3 = cosf(ta) * rx2 + ax;
  y3 = sinf(ta) * ry2 + ay;
  for (i=0;i<num;i+=1)
  {
    x0=x2; y0 = y2;
    x1=x3; y1 = y3;  
    ta+=u;
    x2 = cosf(ta) * rx + ax;
    y2 = sinf(ta) * ry + ay;              
    x3 = cosf(ta) * rx2 + ax;
    y3 = sinf(ta) * ry2 + ay;             

    glBegin(GL_TRIANGLES);
     glTexCoord2f(0.0f, 0.0f); glVertex2f(x0, y0);
     glTexCoord2f(1.0f, 0.0f); glVertex2f(x1, y1);
     glTexCoord2f(0.0f, 1.0f); glVertex2f(x2, y2);
 
     glTexCoord2f(0.0f, 1.0f); glVertex2f(x2, y2);
     glTexCoord2f(1.0f, 0.0f); glVertex2f(x1, y1);
     glTexCoord2f(1.0f, 1.0f); glVertex2f(x3, y3);
    glEnd();

  }//nexti
}//drawellipse


void fillEllipse(float ax, float ay, float rx, float ry)
{
  float ta; float u = 0.31415f;
  glBegin(GL_POLYGON);
    for (ta=0;ta<6.28f;ta+=u)
    { glVertex2f(ax+cosf(ta)*rx, ay+sinf(ta)*ry); }
  glEnd();
}//fillelipse



void roundRectFill(float ax, float ay, float aw, float ah, float r)
{
 glBegin(GL_TRIANGLE_STRIP);
 glTexCoord2f(0,0);
         glVertex2f(ax+r,    ay   ); 
 glTexCoord2f(0,0);
         glVertex2f(ax,    ay+r);
 glTexCoord2f(0,0);
         glVertex2f(ax+aw-r, ay   ); 
 glTexCoord2f(0,0);
         glVertex2f(ax+aw, ay+r); 
 glEnd();    
 glBegin(GL_TRIANGLE_STRIP);
 glTexCoord2f(0,0);
         glVertex2f(ax,    ay+ah-r   ); 
 glTexCoord2f(0,0);
         glVertex2f(ax+r,    ay+ah);
 glTexCoord2f(0,0);
         glVertex2f(ax+aw, ay+ah-r   ); 
 glTexCoord2f(0,0);
         glVertex2f(ax+aw-r, ay+ah); 
 glEnd(); 
     xDraw::fillRect(ax,ay+r,aw,ah-r-r);
}//roundrectfill

//need to add adjustable line width
void roundRectLine(float ax, float ay, float aw, float ah, float r, float out)
{
  float r2;
  r2 = r*2;

  xDraw::fillRect(ax+r,    ay-out,  aw-r2, out);
  xDraw::fillRect(ax-out,  ay+r,    out,   ah-r2);
  xDraw::fillRect(ax+r,    ay+ah,   aw-r2, out);
  xDraw::fillRect(ax+aw,   ay+r,    out,   ah-r2);

  
  glBegin(GL_TRIANGLE_STRIP);
       glVertex2f(ax+r, ay-out); 
       glVertex2f(ax+r, ay  );
       glVertex2f(ax-out, ay+r); 
       glVertex2f(ax,   ay+r); 
   glEnd(); 

  glBegin(GL_TRIANGLE_STRIP);
       glVertex2f(ax+aw-r, ay-out); 
       glVertex2f(ax+aw-r, ay  );
       glVertex2f(ax+aw+out, ay+r); 
       glVertex2f(ax+aw,   ay+r); 
   glEnd();  

  glBegin(GL_TRIANGLE_STRIP);
       glVertex2f(ax-out, ay+ah-r); 
       glVertex2f(ax,   ay+ah-r);
       glVertex2f(ax+r,   ay+ah+out); 
       glVertex2f(ax+r, ay+ah); 
   glEnd();
  
  glBegin(GL_TRIANGLE_STRIP);
       glVertex2f(ax+aw-r, ay+ah+out); 
       glVertex2f(ax+aw-r,   ay+ah);
       glVertex2f(ax+aw+out, ay+ah-r); 
       glVertex2f(ax+aw,   ay+ah-r); 
   glEnd();  
   
}//roundrectline


};//namespace xdraw
















