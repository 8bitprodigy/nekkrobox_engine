/*
#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
*/
#pragma once


#include "../../gamex/oglExt.h"
#include "../../gamex/xDraw.h"

#include "../../gamex/xMath.h"

#include "xSprite.h"

#include "xPart.h"

#include "../actor/xActor.h"
extern xActor * getAct(int id);

//extern void setPartParent(xPart * p);



xPartMan wpart;


 xPartMan::xPartMan(void)
    { it = 0; reset(); numPart = 0; }
    
 void 
 xPartMan::reset(void)
  { int i; for (i=0;i<MAXPART;i+=1) { vecPart[i].hp = -1; } it=0; }
  

 

 xPart * 
 xPartMan::addPartx(xAnim * anim,  float ax, float ay, float az, 
 float vx, float vy, float vz, float hp)
  {
    xPart * a;
    a = &(vecPart[it]); it+=1; if (it>=MAXPART){it=0;}
    a->cx=ax;a->cy=ay; a->cz=az;
    a->vx=vx;a->vy=vy; a->vz=vz;
    a->dx=0;a->dy=0;a->dz=0;
    //a->spr = spr; //warning if 0
    a->anim = anim;
    a->spr = 0;

    //reset
      a->ang =0.0f;
      a->drawMir = 0;
      a->hp = hp;
      a->rgba[0] =1.0f;    a->rgba[1] =1.0f;  
      a->rgba[2] =1.0f;    a->rgba[3] =1.0f;
       a->animSpeed = anim->speed;
       a->maxFrame = (float) anim->vecFrame.size();
      a->frame = 0.0f;
      a->gy = 0.0f;
      a->scale = 1.0f;
        a->spec = 0;
        a->blend = 0;
        a->fade =0.0f;
        a->grow = 0.0f;
        a->spin = 0.0f;
          a->sp2_size =  8.0f;
          a->sp2_length =  a->sp2_size * 2.0f;

          a->parentAct =-1;

        //hack -- find if in subway
       //   setPartParent(a); 

    return a;
  }//addpart


 xPart * 
 xPartMan::addPartSprx(xSprite * spr,  float ax, float ay, float az, 
 float vx, float vy, float vz, float hp)
 {
   xPart * a;
    a = &(vecPart[it]); it+=1; if (it>=MAXPART){it=0;}
    a->cx=ax;a->cy=ay; a->cz=az;
    a->vx=vx;a->vy=vy; a->vz=vz;
    a->dx=0;a->dy=0;a->dz=0;

    a->spr = spr; //warning if 0
    a->anim = 0;
    //a->anim = anim;

    //reset
      a->ang =0.0f;
      a->drawMir = 0;
      a->hp = hp;
      a->rgba[0] =1.0f;    a->rgba[1] =1.0f;  
      a->rgba[2] =1.0f;    a->rgba[3] =1.0f;
       a->animSpeed = 0.0f; //anim->speed;
       a->maxFrame = 1.0f; //anim->vecFrame.size();
      a->frame = 0.0f;
      a->gy = 0.0f;
      a->scale = 1.0f;
        a->spec = 0;
        a->blend = 0;
        a->fade =0.0f;
        a->grow = 0.0f;
        a->spin = 0.0f;

      
        a->sp2_size =  (spr == 0) ? 8.0f : (spr->w > spr->h ? spr->w : spr->h);
        a->sp2_length =  a->sp2_size * 2.0f;
    
          a->parentAct =-1;
    
        //hack -- find if in subway
         // setPartParent(a); 

    return a;
 
 }//addpartspr



  
 void 
 xPartMan::update(void)
  {
   int i;  xPart * a;
   numPart = 0; 
   for (i=0;i<MAXPART;i+=1) 
   { 
     a = &(vecPart[i]);
   
      if (a->hp < 0.0f) { continue; }
   //   if (a->spr == 0) { a->hp=-1; continue; }

    //bubbles and one frame stuff: just set animspeed to 0
      a->frame += a->animSpeed;
      if (a->spec == 15 && a->frame >= a->maxFrame) { a->frame = 0.0f; }
      else if (a->frame >= a->maxFrame) { a->frame=a->maxFrame; a->hp = -1.0f; continue; }
     // if (a->frame > 1.0f) 
    //  { a->frame -= 1.0f; a->spr = a->spr->next;
    //  if (a->spr==0){a->hp=-1; continue; } }

      a->rgba[3] -= a->fade; 
      if (a->rgba[3] <= 0.0f) { a->hp = -1.0f; continue; }
      
      // if (a->spec==2)
      // { a->vx*=0.99f; a->vy*=0.99f;  a->vz*=0.99f;   }

      if (a->spec == 13) { a->grow -= 0.003f; }
      //fall into water at fally
      if (a->spec == 4 || a->spec == 5)
      { if (a->cy < a->fally && a->vy<0)
        { a->scale*=2.5f; a->cy= a->fally;  a->vx=0.0f; a->vz=0.0f; a->vy=0.0f; a->gy=0.0f; a->spec = 1; } 
      }

      a->scale += a->grow;
      if (a->scale <= 0.0f) { a->hp = -1.0f; continue; }

      a->ang += a->spin;
      
      a->hp -= 1.0f;
      
      //a->vy+=a->gy;
      a->vy += a->gy;

      a->cx += a->vx;  a->cy += a->vy;      a->cz += a->vz;
      a->dx += a->vx;  a->dy += a->vy;      a->dz += a->vz;
      numPart += 1;
   
   }//nexti
  
  }//update
  

extern void setSkin(int id);


inline static float getAng(float dy, float dx)
{
  float a;
  if (dx == 0 && dy == 0) { return 0.0f; }
  a = dx / ((dy < 0.0f ? -dy:dy)+(dx < 0.0f ? -dx:dx));
  if (dy < 0.0f) { return (a - 1.0f) * 1.57075f; }
  return (1.0f - a) * 1.57075f;
}//getang

 //float sprMat[16] = {0}; //camOri.setMatrix(sprMat);
void xPartMan::render(float * mat, gamex::xVec3f cpos, int blend)
{

 int i;  xPart * a;  xSprite * spr;   float aw, ah;
 float ta;

  gamex::xVec3f w, wx;    gamex::xVec3f front;

     front.setValue(mat[2], mat[6], mat[10]);     

   for (i=0;i<MAXPART;i+=1) 
   { 
      a = &(vecPart[i]);
      if (a->hp < 0.0f) { continue; }
      if (a->blend != blend) { continue; }
      if (a->anim == 0) { spr = a->spr; }
      else { spr = getAnimSpr(a->anim, a->frame); }

      //relative to actor (hack)
      //todo -- rotation?
      if (a->parentAct >0)
      {
        xActor * xa;
        xa = getAct(a->parentAct);
        if (xa != 0) 
        {  a->cx=a->dx+xa->pos.x;    a->cy= a->dy+xa->pos.y;  a->cz= a->dz+xa->pos.z; 
        // printf("parentact %d : %d --  %0.2f %0.2f %0.2f \n",i,a->parentAct ,ax,ay,az);
        } else { a->parentAct = -1; }
      }//endif

      float ax,ay,az;
      ax = a->cx; ay = a->cy; az= a->cz;

      

  

      //todo 
      //skip render if too big and  close to camera
      
      if (spr==0) 
      { 
        setSkin(0); aw = 8.0f * a->scale; ah = 8.0f *a->scale;
           glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
        glPushMatrix();
             glTranslatef(ax,ay,az);  
             if (a->spec == 1) { glRotatef(90, 1.0f, 0.0f, 0.0f); }
             else              { glMultMatrixf(mat); }
              glRotatef((a->ang*57.29f), 0, 0, 1.0f);
              if (a->spec == 5)
              {
                aw = a->sp2_size;
                ah = a->sp2_length;
                 glBegin(GL_TRIANGLE_STRIP); 
                   glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);            
                   glVertex3f(aw, -ah, 0);   //0
                   glColor4f(0.0f, 0.0f, 0.0f, 0.0f);           
                   glVertex3f(aw, ah, 0);   //2
                   glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);               
                   glVertex3f(-aw, -ah, 0); //1
                   glColor4f(0.0f, 0.0f, 0.0f, 0.0f);           
                   glVertex3f(-aw, ah, 0); //3
                 glEnd();
              }
              else
              {
                 glBegin(GL_TRIANGLE_STRIP); 
                   glVertex3f(aw, -ah, 0);   //0
                   glVertex3f(aw, ah, 0);   //2
                   glVertex3f(-aw, -ah, 0); //1
                   glVertex3f(-aw, ah, 0); //3
                 glEnd();
              }
           glPopMatrix();
      }
      else
      {

        //todo -- is the uv coords right?
        //or it should be u0 u1 u0 u1? (like in xscreen)
        // test it sometime with some sprite
      
       bool mirh, mirv;
       mirh = (a->drawMir & 1) > 0;
       mirv = (a->drawMir & 2) > 0;

       aw = spr->w * 0.5f*a->scale;
       ah = spr->h * 0.5f*a->scale;
       setSkin(spr->skin);
       glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);

        if (a->spec == 2)
        {  
           w.setValue(a->vx, a->vy, a->vz);
           w.normalise();
              wx.setCross(w, front);
              wx.normalise();
              wx *= a->sp2_size * a->scale;

              glBegin(GL_TRIANGLE_STRIP); 
                 glTexCoord2f(spr->u1, spr->v1);    glVertex3f(ax-wx.x, ay-wx.y, az-wx.z);   //0
                 glTexCoord2f(spr->u1, spr->v0);    glVertex3f(ax+wx.x, ay+wx.y, az+wx.z);   //2
    
                 w *= a->sp2_length * a->scale; 
                 w.x += ax; w.y += ay; w.z += az;

                 glTexCoord2f(spr->u0, spr->v1);    glVertex3f(w.x-wx.x, w.y-wx.y,  w.z-wx.z); //1
                 glTexCoord2f(spr->u0, spr->v0);    glVertex3f(w.x+wx.x, w.y+wx.y,  w.z+wx.z); //3
              glEnd();
              continue;
          /*
             
       //  w = *p1 - *p0;
        w.normalise();
      
        wx.setCross(w, front);
        wx.normalise();
        wx *= a->size;

        vecVert[n].pos = a->pos - wx;  
        vecVert[n+1].pos = a->pos + wx;  
        
         w *= a->length; //not based on velocity      
          w += a->pos;

        vecVert[n+2].pos = w - wx;  
        vecVert[n+3].pos = w + wx;  
        */

        
        }//endif

        //todo -- use fixed size instead of sprite size?

        if (a->spec == 8)
        {      
          ta = getAng(cpos.z-a->cz, cpos.x-a->cx);
          ta = -ta - 1.57f;
          glPushMatrix();
             glTranslatef(ax,ay,az);
             glRotatef(ta*57.29f, 0, 1, 0);  
              glBegin(GL_TRIANGLE_STRIP); 
                   glTexCoord2f(spr->u1, spr->v1);    glVertex3f(aw, -ah, 0);   //0
                   glTexCoord2f(spr->u1, spr->v0);    glVertex3f(aw, ah, 0);   //2
                   glTexCoord2f(spr->u0, spr->v1);    glVertex3f(-aw, -ah, 0); //1
                   glTexCoord2f(spr->u0, spr->v0);    glVertex3f(-aw, ah, 0); //3
              glEnd();
          glPopMatrix();
          continue;
        }//endif


        glPushMatrix();
             glTranslatef(ax,ay,az);  
             if (a->spec != 1) { glMultMatrixf(mat); }
             if (a->spec == 1) { glRotatef(-90, 1.0f, 0.0f, 0.0f);  }
              glRotatef((a->ang*57.29f), 0, 0, 1.0f);
                 glBegin(GL_TRIANGLE_STRIP); 

                 //todo -- convoluted mirv mirh
                 //mirv?spr->v0:spr->v1 etc
                 if (mirv)
                 {
                   glTexCoord2f(spr->u1, spr->v0);    glVertex3f(aw, -ah, 0);   //0
                   glTexCoord2f(spr->u1, spr->v1);    glVertex3f(aw, ah, 0);   //2
                   glTexCoord2f(spr->u0, spr->v0);    glVertex3f(-aw, -ah, 0); //1
                   glTexCoord2f(spr->u0, spr->v1);    glVertex3f(-aw, ah, 0); //3
                 }
                 else
                 {
                   glTexCoord2f(spr->u1, spr->v1);    glVertex3f(aw, -ah, 0);   //0
                   glTexCoord2f(spr->u1, spr->v0);    glVertex3f(aw, ah, 0);   //2
                   glTexCoord2f(spr->u0, spr->v1);    glVertex3f(-aw, -ah, 0); //1
                   glTexCoord2f(spr->u0, spr->v0);    glVertex3f(-aw, ah, 0); //3
                 }//endif

                 glEnd();
           glPopMatrix();
      }//endif


 }//nexti

}//render

/*
void 
xPartMan::render(float sx, float sy)
  {
   int i;  xPart * a;
   xSprite * xs;

   for (i=0;i<MAXPART;i+=1) 
   { 
     a = &(vecPart[i]);
   
      if (a->hp < 0.0f) { continue; }

      //todo -- onscreen check
   
   
//      xs = a->spr;
      xs = getAnimSpr(a->anim, a->frame);

      if (xs != 0)
      {  
        glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);

        setSkin(xs->skin);
        //todo -- scale
        //todo -- blend
        xDraw::drawSprite(a->cx-sx, a->cy-sy, xs->w*a->scale, xs->h*a->scale, a->ang,  
          a->drawMir==1?xs->u1:xs->u0,  xs->v0, a->drawMir==1?xs->u0:xs->u1,xs->v1); 
        continue;
      }//endif
   
      glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);

      setSkin(0);
   // glColor4fv(a->rgba);
      xDraw::drawSprite(a->cx-sx,a->cy-sy,8,8, a->ang,
        a->drawMir==1?1.0f:0.0f, 0.0f, a->drawMir==1?0.0f:1.0f,  1.0f); 
    

   }//nexti
  }//render

*/

extern gamex::xVec3f camPos;

//copy pasted from part render
//todo -- costs a lot to draw them like this 

void drawPart(xPart * a, float * mat)
{
  
  xSprite * spr;   float aw, ah; float ta;
  gamex::xVec3f w, wx;    gamex::xVec3f front;
  float ax,ay,az;
    
   front.setValue(mat[2], mat[6], mat[10]);     

    //a = &(vecPart[i]);
    if (a->anim == 0) { spr = a->spr; }
    else { spr = getAnimSpr(a->anim, a->frame); }

   //relative to actor (hack)
    //todo -- rotation?
    if (a->parentAct >0)
    {
      xActor * xa;
      xa = getAct(a->parentAct);
      if (xa != 0) 
      {  a->cx=a->dx+xa->pos.x;    a->cy= a->dy+xa->pos.y;  a->cz= a->dz+xa->pos.z; 
      // printf("parentact %d : %d --  %0.2f %0.2f %0.2f \n",i,a->parentAct ,ax,ay,az);
      } else { a->parentAct = -1; }
    }//endif

    ax = a->cx; ay = a->cy; az= a->cz;


    //todo -- 
    //skip render if too big and  close to camera
    
    if (spr==0) 
    { 
      setSkin(0); aw = 8.0f * a->scale; ah = 8.0f *a->scale;
         glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
      glPushMatrix();
           glTranslatef(ax,ay,az);  
           if (a->spec == 1) { glRotatef(90, 1.0f, 0.0f, 0.0f); }
           else              { glMultMatrixf(mat); }
            glRotatef((a->ang*57.29f), 0, 0, 1.0f);
            if (a->spec == 5)
            {
              aw = a->sp2_size;
              ah = a->sp2_length;
               glBegin(GL_TRIANGLE_STRIP); 
                 glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);            
                 glVertex3f(aw, -ah, 0);   //0
                 glColor4f(0.0f, 0.0f, 0.0f, 0.0f);           
                 glVertex3f(aw, ah, 0);   //2
                 glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);               
                 glVertex3f(-aw, -ah, 0); //1
                 glColor4f(0.0f, 0.0f, 0.0f, 0.0f);           
                 glVertex3f(-aw, ah, 0); //3
               glEnd();
            }
            else
            {
               glBegin(GL_TRIANGLE_STRIP); 
                 glVertex3f(aw, -ah, 0);   //0
                 glVertex3f(aw, ah, 0);   //2
                 glVertex3f(-aw, -ah, 0); //1
                 glVertex3f(-aw, ah, 0); //3
               glEnd();
            }
         glPopMatrix();
    }
    else
    {

     bool mirh, mirv;
     mirh = (a->drawMir & 1) > 0;
     mirv = (a->drawMir & 2) > 0;

     aw = spr->w * 0.5f*a->scale;
     ah = spr->h * 0.5f*a->scale;
     setSkin(spr->skin);
     glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);

      if (a->spec == 2)
      {  
         w.setValue(a->vx, a->vy, a->vz);
         w.normalise();
            wx.setCross(w, front);
            wx.normalise();
            wx *= a->sp2_size * a->scale;

            glBegin(GL_TRIANGLE_STRIP); 
               glTexCoord2f(spr->u1, spr->v1);    glVertex3f(ax-wx.x, ay-wx.y, az-wx.z);   //0
               glTexCoord2f(spr->u1, spr->v0);    glVertex3f(ax+wx.x, ay+wx.y, az+wx.z);   //2
  
               w *= a->sp2_length * a->scale; 
               w.x += ax; w.y += ay; w.z += az;

               glTexCoord2f(spr->u0, spr->v1);    glVertex3f(w.x-wx.x, w.y-wx.y,  w.z-wx.z); //1
               glTexCoord2f(spr->u0, spr->v0);    glVertex3f(w.x+wx.x, w.y+wx.y,  w.z+wx.z); //3
            glEnd();
            return;

      
      }//endif
      
        if (a->spec == 8)
        {      
          ta = getAng(camPos.z-a->cz, camPos.x-a->cx);
          ta = -ta - 1.57f;
          glPushMatrix();
             glTranslatef(ax,ay,az);
             glRotatef(ta*57.29f, 0, 1, 0);  
              glBegin(GL_TRIANGLE_STRIP); 
                   glTexCoord2f(spr->u1, spr->v1);    glVertex3f(aw, -ah, 0);   //0
                   glTexCoord2f(spr->u1, spr->v0);    glVertex3f(aw, ah, 0);   //2
                   glTexCoord2f(spr->u0, spr->v1);    glVertex3f(-aw, -ah, 0); //1
                   glTexCoord2f(spr->u0, spr->v0);    glVertex3f(-aw, ah, 0); //3
              glEnd();
          glPopMatrix();
          return;
        }//endif


      glPushMatrix();
           glTranslatef(ax,ay,az);  
           if (a->spec != 1) { glMultMatrixf(mat); }
           if (a->spec == 1) { glRotatef(-90, 1.0f, 0.0f, 0.0f);  }
            glRotatef((a->ang*57.29f), 0, 0, 1.0f);
               glBegin(GL_TRIANGLE_STRIP); 

               //todo -- convoluted mirv mirh
               //mirv?spr->v0:spr->v1 etc
               if (mirv)
               {
                 glTexCoord2f(spr->u1, spr->v0);    glVertex3f(aw, -ah, 0);   //0
                 glTexCoord2f(spr->u1, spr->v1);    glVertex3f(aw, ah, 0);   //2
                 glTexCoord2f(spr->u0, spr->v0);    glVertex3f(-aw, -ah, 0); //1
                 glTexCoord2f(spr->u0, spr->v1);    glVertex3f(-aw, ah, 0); //3
               }
               else
               {
                 glTexCoord2f(spr->u1, spr->v1);    glVertex3f(aw, -ah, 0);   //0
                 glTexCoord2f(spr->u1, spr->v0);    glVertex3f(aw, ah, 0);   //2
                 glTexCoord2f(spr->u0, spr->v1);    glVertex3f(-aw, -ah, 0); //1
                 glTexCoord2f(spr->u0, spr->v0);    glVertex3f(-aw, ah, 0); //3
               }//endif

               glEnd();
         glPopMatrix();
    }//endif


  
}//drawpart







