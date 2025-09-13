#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)


#include "../../gamex/oglExt.h"
#include "../../gamex/xDraw.h"

#include "../../gamex/xAdvFont.h"
#include "../mdx/xColMesh.h"

#include "xSprite.h"

#include "xScreen.h"


xScreen::xScreen(void)
{
  screenw = 640.0f;
  screenh = 480.0f;
  ratx = 0.0f;
  raty = 0.0f;


  scalex = 1.0f;
  scaley = 1.0f;



  bHit = false;

}//ctor 
  
xScreen::~xScreen(void)
{}//dtor

void 
xScreen::drawRect(float ax, float ay, float aw, float ah,
                  float ut0, float vt0, float ut1, float vt1)
{
    float rx, ry;    float rw, rh;
    float x0, y0, x1,y1;
    float u0, v0, u1, v1;

    rx = 0.0f; ry = 0.0f;
    rw = screenw; rh = screenh;

    x0 = ax; y0 =ay;
    x1 = ax+aw; y1 = ay+ah;


    if (x0>rx+rw ||y0>ry+rh||x1<rx||y1<ry) {return;}


    u0 = 0.0f; v0 = 0.0f;
    u1 = 1.0f; v1 = 1.0f;

    if (x0<rx)    { x0=rx;    u0 = (1.0f - ( (x1-rx)/aw)); }
    if (y0<ry)    { y0=ry;    v0 = (1.0f - ( (y1-ry)/ah)); }
    if (x1>rx+rw) { x1=rx+rw; u1 = ((x1-x0)/aw); }
    if (y1>ry+rh) { y1=ry+rh; v1 = ((y1-y0)/ah); }


    u0 = ut0 + (ut1-ut0) * u0;
    u1 = ut0 + (ut1-ut0) * u1;
    v0 = vt0 + (vt1-vt0) * v0;
    v1 = vt0 + (vt1-vt0) * v1;


    float m[16];

     glPushMatrix();
           glTranslatef(pos.x, pos.y, pos.z);
            ori.setMatrix(m); glMultMatrixf(m);
            glScalef(scalex, -scaley, 1.0f);
            glTranslatef(rw*-0.5f, rh*-0.5f, 0.0f);
               glBegin(GL_TRIANGLE_STRIP);   
               
                  glTexCoord2f(u0, v1);  glVertex3f(x0, y1, 0);   //0
                  glTexCoord2f(u1, v1);  glVertex3f(x1, y1, 0); //1
                  glTexCoord2f(u0, v0);  glVertex3f(x0, y0, 0);   //2
                  glTexCoord2f(u1, v0);  glVertex3f(x1, y0, 0); //3
               glEnd();
         glPopMatrix();
 
}//drawrect
  

 extern  void drawMesh(xMdx4 * a,   float ax, float ay, float az,
     gamex::xQuat * ori=0, gamex::xVec3f sf=1.0f,  gamex::xVec3f * altVert=0, gamex::xVec3f * altNorm=0);
 
 extern void setSkin(int id);

 
 void 
 xScreen::drawSpr(xSprite * xs, float ax, float ay, float scale)
 {
    setSkin(xs->skin);
    drawRect(ax-(xs->w*0.5f*scale), ay-(xs->h*0.5f*scale), xs->w*scale, xs->h*scale,
             xs->u0, xs->v0, xs->u1, xs->v1); 
 }//drawspr

   

 void 
 xScreen::drawSprRot(xSprite * xs, float ax, float ay, float ang, float scale)
 {
  static xTri xta, xtb;
  static xMdx4 tempMesh;
  static xCutMan cut;

  if (xs == 0) { return; }
  
  float ca, sa;  float xw, yw;   float caxw, sayw, saxw, cayw;
   ca = cosf(ang);  sa = sinf(ang);  
   xw = xs->w*0.5f; 
   yw = xs->h*0.5f;
   xw *= scale;
   yw *= scale;
   caxw = ca*xw; sayw=sa*yw; saxw = sa*xw; cayw=ca*yw;

 //todo -- these need to be in 3D.. 
  //so just cut the tris in 2D and transform?
  //.. keep the planes in 2D and draw the xmdx4 transformed 
  // (vertex arrays are preferred anyway)
  
  //0 1 2 -- 2 1 3
   /*
  xta.x0 = ax+(-caxw+sayw); xta.y0 = ay+(-saxw-cayw);  xta.u0 = xs->u0; xta.v0 = xs->v0;
  xta.x1 = ax+(caxw +sayw); xta.y1 = ay+(saxw-cayw);   xta.u1 = xs->u1; xta.v1 = xs->v0;
  xta.x2 = ax+(-caxw-sayw); xta.y2 = ay+(-saxw+cayw);  xta.u2 = xs->u0; xta.v2 = xs->v1;
  
  xtb.x0 = xta.x2;          xtb.y0 = xta.y2;           xtb.u0 = xta.u2; xtb.v0 = xta.v2;
  xtb.x1 = xta.x1;          xtb.y1 = xta.y1;           xtb.u1 = xta.u1; xtb.v1 = xta.v1;
  xtb.x2 = ax+(caxw-sayw);  xtb.y2 = ay+(saxw+cayw);   xtb.u2 = xs->u1; xtb.v2 = xs->v1;
  */

  xta.x0 = ax+(-caxw+sayw); xta.y0 = ay+(-saxw-cayw);  xta.u0 = xs->u0; xta.v0 = xs->v0;
  xta.x1 = ax+(-caxw-sayw); xta.y1 = ay+(-saxw+cayw);  xta.u1 = xs->u0; xta.v1 = xs->v1;
  xta.x2 = ax+(caxw +sayw); xta.y2 = ay+(saxw-cayw);   xta.u2 = xs->u1; xta.v2 = xs->v0;
  
  xtb.x0 = xta.x2;          xtb.y0 = xta.y2;           xtb.u0 = xta.u2; xtb.v0 = xta.v2;
  xtb.x1 = xta.x1;          xtb.y1 = xta.y1;           xtb.u1 = xta.u1; xtb.v1 = xta.v1;
  xtb.x2 = ax+(caxw-sayw);  xtb.y2 = ay+(saxw+cayw);   xtb.u2 = xs->u1; xtb.v2 = xs->v1;

  if (tempMesh.numFace == 0) { tempMesh.initEmpty(64); }
    tempMesh.drawFace = 0;
    cut.setBox(gamex::xVec3f(0,0,0), gamex::xVec3f(screenw, screenh, 0) );
      cut.getCut(&xta,0,&tempMesh);
      cut.getCut(&xtb,0,&tempMesh);
    
//  ori of screen and pos of screen still needed
//  etc.. setSkin(spr->skin)  drawMesh(mesh 
    
    setSkin(xs->skin);

     float m[16];
     glPushMatrix();
          glTranslatef(pos.x, pos.y, pos.z);
            ori.setMatrix(m); glMultMatrixf(m);
            glScalef(scalex, -scaley, 1.0f);
            glTranslatef(screenw*-0.5f, screenh*-0.5f, 0.0f);

              drawMesh(&tempMesh, 0,0,0);

         glPopMatrix();

 
 }//drawspr

  
   void
   xScreen::writeStr(xAdvFont * font, float cx, float cy,
                std::string str, float size, int maxchar)
    {
        float dx;       float dy;
        float ax;       float ay;        float aw;        float ah;
        unsigned char c;        int i;    int num;
        float addy;        xChar * a;
        float xscale, yscale;
        float scale;

        scale = size / font->fontsize;

        xscale = scale; yscale = scale;
        //xscale = scale/1.78;
   
        //xscale = scale*xaspect;

        if (font->alignMode == 1) { cx -= font->getWidth(str, xscale) * 0.5f;}
        else if (font->alignMode == 2) { cx -= font->getWidth(str, xscale); }

        addy = (font->ascent - font->descent + font->linegap) * yscale;
        dx = cx;      dy = cy + addy;
        num = (int) str.size();
        if (maxchar >= 0 && num > maxchar) { num = maxchar; }
  
        for (i = 0; i < num; i++)
        {
           c = str[i];
           if (c == '\n') { dx = cx; dy += addy; continue;}   //end of line
           if (c == 32) { dx += (font->chwidth)*xscale; continue; } //space
         
           a = &(font->vecChar)[c];
           if (a->valid <= 0) { dx += font->chwidth*xscale;  continue; }  //invalid character is replaced with space


           ax = dx + (a->ox*xscale);           ay = dy + (a->oy*yscale); 
           aw = a->width*xscale;           ah = a->height*yscale;
             
           this->drawRect(ax,ay,aw,ah,  a->u0, a->v0,  a->u1, a->v1);
         
           dx += a->addx *xscale;
           
        }//nexti

   

    }//writestr

//extern int gt;
   bool xScreen::lineTest(float x0, float y0, float z0,  float x1, float y1, float z1, float r, float * t)
   {
     float vx, vy, vz; float kx, ky, kz;    float nx,ny,nz;
     float u; float v;

     bHit = false;
        
     vx = x1 - x0;    vy = y1 - y0;   vz = z1 - z0;
     nx = -ori.getFrontX();     ny = -ori.getFrontY();     nz = -ori.getFrontZ(); 
     u = (nx * (pos.x - x0))  +   (ny * (pos.y - y0))   +  (nz * (pos.z - z0));
     //printf("%d u %0.4f \n",gt,u);
     //u is distance to screen but screen faces away towards the wall
     //so its negative
     if (u > 0.0f) { return false; } //behind screen
     if (u == 0.0f) { return false; } 
     u /= (nx*vx + ny*vy + nz*vz);
       if (t!=0) { *t=u;  }
      
      if (u < 0.0f || u > 1.0f) { return false; }
      kx = x0 + vx * u;      ky = y0 + vy * u;      kz = z0 + vz * u;

   
      kx -= pos.x;      ky -= pos.y;      kz -= pos.z;
      u = (ori.getSideX() * kx) + (ori.getSideY() * ky) + (ori.getSideZ() * kz);
      v = (ori.getUpX()   * kx) + (ori.getUpY()   * ky) + (ori.getUpZ()   * kz);  

      /*
      float ax,ay;
      ax = screenw * scrscale;
      ay = screenh * scrscale;
      v = ay - (v+(ay*0.5f));      u = (u+(ax*0.5f));   
      if (scrscale==0.0f){return false;}
      u /= scrscale;       v /= scrscale;
      */


       float aw, ah;
          aw = screenw * 0.5f * scalex;
          ah = screenh * 0.5f * scaley;

          u = float(u+aw) / float(aw*2.0f) ;
          v = float(v+ah) / float(ah*2.0f) ;

          v = 1.0f - v;

          bool over = (u<0.0f||u>1.0f||v<0.0f||v>1.0f) == false;

          if (over == false) {  return false; }

        ratx = u * screenw;      
        raty = v * screenh;

        hitPos.setValue(kx,ky,kz);
        hitPos += pos;

        bHit = true;


      return true;
  
   }//linetest

