

#pragma once


//needs xDepth.h to be included before to work

//some flares to use linetests instead?
// so you can place them INSIDE lamps?


struct xFlare
{
  float sx, sy;
  float cx,cy,cz;
  float alpha;
  int spec;
  float rad;
  float rgba[4];
  std::string sprName;
  float scalex, scaley;
  float mindist;
  float fadedist;
  bool * retPtr; //ptr to return if it was succesfully drawn (true visible)
};//xflare

#define MAXFLARE 64
static xFlare vecFlare[64];
static int numFlare = 0;

xFlare * addFlare(float ax, float ay, float az, float alpha, bool * ret)
{
  xFlare * a;
  a = &vecFlare[numFlare];
  numFlare += 1; if (numFlare >= MAXFLARE) { numFlare = MAXFLARE-1;}

  a->cx=ax; a->cy=ay; a->cz=az;
  a->alpha = alpha;
  a->retPtr = ret;
  a->spec = 0;
  a->rgba[0] = 1.0f;
  a->rgba[1] = 1.0f;
  a->rgba[2] = 1.0f;
  a->rgba[3] = 1.0f;
//  a->sprName = "nuspark";
  a->sprName = "zflare";
  a->scalex = 1.0f; 
  a->scaley = 1.0f;
  //all flares are 64x64 internally
  //but -- set radius instead
  a->rad = 96.0f; // 64.0f;

//  a->mindist = 256.0f;
//  a->fadedist = 512.0f;
  a->mindist = 256.0f; - 16.0f;
  a->fadedist = 256.0f;

  return a;
}//addflare




gamex::xMat flareProj;
gamex::xMat flareView;
float sleftFlare = 0.0f;
float srightFlare = 512.0f;

extern gamex::xVec3f camPos;
extern float getMag3(float ax, float ay, float az);



void projectFlare(float ax, float ay, float az, float & sx, float & sy, float & rd, float & dp)
{
  float rx, ry, rz;  //float rd; float dp;

  calcProj(ax,ay,az, flareProj.m, flareView.m, sleftFlare, srightFlare, rx, ry, rz, rd);
  dp = getDepth(rx,ry, sleftFlare, srightFlare);

 
  sx = rx;
  sy = ry;

}//projectflare

/*
bool drawFlare(float ax, float ay, float az, float alpha)
{

  float rx, ry, rz;  float rd; float dp;

  float t;
  t = getMag3(ax-camPos.x, ay-camPos.y, az-camPos.z);
  t -= 256.0f; if (t<0.0f){t=0.0f;}
  if (t < 512.0f)
  {
    if (t == 0.0f) { t = 1.0f; }
    t = t / 512.0f ;
    alpha *= t;
  }//endif




  calcProj(ax,ay,az, flareProj.m, flareView.m, sleftFlare, srightFlare, rx, ry, rz, rd);
  dp = getDepth(rx,ry, sleftFlare, srightFlare);

  //if (dp > 1.0f) { return false; }

//  if (dp > rd) 
   if (alpha > 0.0f)
   {

     glColor4f(1,1,1, alpha);
     drawSpr(getSpr("nuspark"), rx, ry);

 //    glColor4f(1,1,1,0.5f*alpha); xDraw::fillEllipse(rx,ry,32,32);
 //    glColor4f(1,1,1,0.95f*alpha); xDraw::fillEllipse(rx,ry,16,16);

  //   return true;
   }//endif

  return (dp>rd);

}//drawflare
*/

extern bool waterDraw;
extern xDynSkin waterSkin;

extern gamex::xVec3f camPos;
extern gamex::xQuat camOri;



void drawFlareSpark(gamex::xVec3f p0, gamex::xVec3f p1, float t, std::string spr, float scale)
{
  float rx,ry,rz; float rd;
  gamex::xVec3f pt;
  pt = p0 + (p1-p0)*t;
   calcProj(pt.x, pt.y, pt.z, flareProj.m, flareView.m, sleftFlare, srightFlare, rx, ry, rz, rd);
  drawSprAdv(getSpr(spr), rx,ry,0.0f, scale,scale); 

}//drawspark

void resetFlare(void)
{
  numFlare = 0;
}//resetflare

void drawAllFlare(void)
{
  xFlare * a;
  int i; int num;
  bool ret;
  num = numFlare; 
  numFlare = 0; //todo -- reset somewhere else

  sleftFlare = sleft;
  srightFlare = sright;
  //scrHeight = 480.0f;
  
  dpWinWidth = xwin::xwinGetCanvasWidth();
  dpWinHeight = xwin::xwinGetCanvasHeight();

  //todo -- need to experiment with reading out from fbo
  //if (waterDraw) { return; }

  //for waterdraw only need to make sure
  //that the canvas is set to dynamic texture size
  //also all flares are projected together
  //and only drawn at very end for waterdraw
  //so we dont try to draw onto the buffer
   if (waterDraw) 
   { 
     waterSkin.bindFbo();
       dpWinWidth = waterSkin.width;
       dpWinHeight = waterSkin.height;
   }//endif


  float sx,sy;
  float rd; //projected z
  float dp; //read z
//  float mindist;
//  float fadedist;
//  mindist = 256.0f;
//  fadedist = 512.0f;

  //todo -- set per flare
//  mindist = 512.0f;
//  fadedist = 1024.0f;

    for (i=0;i<num;i+=1)
    {
      a = &vecFlare[i];

      //fade if too close      
        float t;
        t = getMag3(a->cx-camPos.x, a->cy-camPos.y, a->cz-camPos.z);
        t -= a->mindist; if (t<0.0f){t=0.0f;}
        if (t < a->fadedist)
        {
          if (t == 0.0f) { t = 1.0f; }
          t = t / a->fadedist ;
          a->alpha *= t;
        }//endif

      //fades out too fast if turning too fast .. ?? (no fade at all)
        //update: it was because frustum test was too strict
      projectFlare(a->cx, a->cy, a->cz,  sx,sy, rd, dp);

      ret = (dp>rd);
      if (a->retPtr!=0){ *a->retPtr = ret; } //send back success
     
      a->sx = sx;
      a->sy = sy;


    }//nexti

  if (waterDraw) { waterSkin.unbindFbo(); }



    for (i=0;i<num;i+=1)
    {
      a = &vecFlare[i];


      //only testing if visible
      if (a->spec < 0) { continue; }
   

      //the sun needs to be very far
      //so this is not too accurate
      //sun need to be at least 8000 higher
      //but that means it also out of frustum
      //so .. how to fix that .. ?
      //maybe recalculate position to be always the same direction but far as possible?

       if (a->spec == 2) //sun
       {
         float ta;
         float ax,ay;
         float rx,ry,rz; float rd;
         gamex::xVec3f p;

         ta = atan2f(240-a->sy, 320-a->sx);
           ax = a->sx + cosf(ta)*1024;
           ay = a->sy + sinf(ta)*1024;
         p = camPos;
         p += camOri.getFront()*256;
          calcProj(p.x,p.y,p.z, flareProj.m, flareView.m, sleftFlare, srightFlare, rx, ry, rz, rd);

          gamex::xVec3f p1;
          gamex::xQuat q;
           q.lookAtXYZ(a->cx,a->cy,a->cz,  p.x,p.y,p.z);
           p1 = p;
          
           p1 += q.getFront()*128;
           gamex::xVec3f p0;
           p0.setValue(a->cx,a->cy,a->cz);
          
           float fa;
           fa = a->alpha * 0.5f;

           //maybe it should go with reverse line ?

           glColor4f(a->rgba[0],a->rgba[1],a->rgba[2], a->alpha);
            drawFlareSpark(p0, p1, 0.01f, "zflare", 10.0f); 

           glColor4f(a->rgba[0],a->rgba[1],a->rgba[2], fa);
          //   drawFlareSpark(p0, p1, 0.75f, "lensa", 1.3f); 
             drawFlareSpark(p0, p1, 0.82f, "lensa", 1.0f); 
           glColor4f(a->rgba[0]*0.83f,a->rgba[1]*0.92f,a->rgba[2], fa);
             drawFlareSpark(p0, p1, 0.87f, "nuspark", 0.3f); 
           glColor4f(a->rgba[0],a->rgba[1]*0.8f,a->rgba[2]*0.8f, fa);
             drawFlareSpark(p0, p1, 0.93f, "lensa", 0.9f); 
             drawFlareSpark(p0, p1, 0.96f, "nuspark", 0.5f); 
           glColor4f(a->rgba[0],a->rgba[1]*0.8f,a->rgba[2]*0.8f, fa);
             drawFlareSpark(p0, p1, 0.97f, "lensa", 0.6f); 
           glColor4f(a->rgba[0],a->rgba[1],a->rgba[2], fa*0.72f);
             drawFlareSpark(p0, p1, 0.991f, "lensa", 1.6f); 
             drawFlareSpark(p0, p1, 1.00f, "nuspark", 13.0f); 

           glColor4f(a->rgba[0],a->rgba[1],a->rgba[2], fa*0.85f);
             drawFlareSpark(p0, p1, 1.01f, "nuspark", 18.0f); 
       
         return;
       }//endif
      
       if (a->spec == 1)
       {
         //needs to be a 3d line.. ?
         float ta;
         float ax,ay;
         ta = atan2f(240-a->sy, 320-a->sx);
         ax = a->sx + cosf(ta)*1024;
         ay = a->sy + sinf(ta)*1024;
         //xDraw::drawLine(a->sx,a->sy, ax,ay, 2);


         float rx,ry,rz; float rd;
         gamex::xVec3f p;
         p = camPos;
         p += camOri.getFront()*256;
          calcProj(p.x,p.y,p.z, flareProj.m, flareView.m, sleftFlare, srightFlare, rx, ry, rz, rd);
          //setSkin(0);
          //xDraw::drawEllipse(rx,ry, 16,16, 3);


          gamex::xVec3f p1;
          gamex::xQuat q;
           q.lookAtXYZ(a->cx,a->cy,a->cz,  p.x,p.y,p.z);
           p1 = p;
           //p1 += q.getFront()*256;
            p1 += q.getFront()*128;



           gamex::xVec3f p0;
           p0.setValue(a->cx,a->cy,a->cz);
           
           //note part of the flare need to be drawn BEHIND
           // the solid objects
           // update just draw a sprite with batchsprite

           float fa;
           fa = a->alpha * 0.5f;

         //  glColor4f(a->rgba[0],a->rgba[1],a->rgba[2], fa*0.5f);
           glColor4f(a->rgba[0],a->rgba[1],a->rgba[2], 1.0f); //fa*0.95f);
           drawFlareSpark(p0, p1, 0.0f, "zflare", 1.0f); 

           glColor4f(a->rgba[0],a->rgba[1],a->rgba[2], fa*0.3f);
           //drawFlareSpark(p0, p1, 0.0f, "lenstart", 3.0f); 

           drawFlareSpark(p0, p1, 0.5f, "lensa", 1.3f); 
          // drawFlareSpark(p0, p1, 0.63f, "lensa", 1.0f); 


           drawFlareSpark(p0, p1, 0.77f, "nuspark", 0.3f); 
          // drawFlareSpark(p0, p1, 0.83f, "nuspark", 0.5f); 



           glColor4f(a->rgba[0],a->rgba[1]*0.8f,a->rgba[2]*0.48f, fa*0.3f);
           drawFlareSpark(p0, p1, 0.89f, "lensa", 0.9f); 

           //glColor4f(0.8,0.8,1, fa);
           glColor4f(a->rgba[0],a->rgba[1]*0.8f,a->rgba[2]*0.8f, fa*0.25f);
           drawFlareSpark(p0, p1, 0.95f, "lensa", 0.6f); 


           glColor4f(a->rgba[0],a->rgba[1],a->rgba[2], fa*0.2f);
           drawFlareSpark(p0, p1, 1.00f, "nuspark", 13.0f); 
           glColor4f(a->rgba[0],a->rgba[1],a->rgba[2], fa*0.3f);
           drawFlareSpark(p0, p1, 1.02f, "nuspark", 9.0f); 

          /*
        float kx,ky,kz;
        float t;
        for (t=0;t<1.1;t+=0.1f)
        {
         
          kx = a->cx + (p.x-a->cx)*t;
          ky = a->cy + (p.y-a->cy)*t;
          kz = a->cz + (p.z-a->cz)*t;
          calcProj(kx, ky, kz, flareProj.m, flareView.m, sleftFlare, srightFlare, rx, ry, rz, rd);
     
          //xDraw::fillRect(rx-4,ry-4,8,8);
            drawSpr(getSpr("nuspark"), rx, ry);

        }//nextt
        */

       
        continue;
       }//endif


       //glColor4f(1,1,1, a->alpha);
       glColor4f(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3] * a->alpha);
       //drawSpr(getSpr(a->sprName), a->sx, a->sy);
       //drawSprAdv(getSpr(a->sprName), a->sx, a->sy, 0.0f, a->scalex, a->scaley);
       drawSprRect(getSpr(a->sprName), a->sx-a->rad*0.5f, a->sy-a->rad*0.5f, a->rad, a->rad);

    }//nexti

}//drawallflare











