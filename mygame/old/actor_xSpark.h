

#pragma once


//doesnt see any sparks as unused (for now)
static void drawTrailSpark(xVecChunk & vec, float scale, bool noColor)
{
  gamex::xVec3f vecVert[4];  gamex::xVec3f p0, p1;
  gamex::xVec3f dir, wx, tang;
  float t;  
  int i; 
  int num;
  float u0, u1;
  mVertx v0,v1,v2,v3;
  int rgba;
 

  xChunk * xc;
  xChunk * xcb;
 
  
  trailMesh.reset();

  num = vec.maxChunk;
  num -= 1;
  for (i=0;i<(num);i+=1)
  {
    xc = &vec.vecChunk[i];
    xcb = &vec.vecChunk[i+1];

    p0 = xc->pos;
    p1 = xcb->pos;


    u0 = xc->uv[0];
    u1 = xcb->uv[0];

      tang = p0 - p1;
     
      if (i>0)
      { vecVert[0] = vecVert[1]; vecVert[2] = vecVert[3]; }
      else
      {
       dir = p0 - camPos;
       wx.setCross(tang, dir); wx.normalise(); wx *= scale*xc->size;
         vecVert[0] = p0 +wx;    vecVert[2] = p0 -wx;  
      }//endif

       dir = p1 - camPos;
       wx.setCross(tang, dir);   wx.normalise(); wx *=  scale*xcb->size;
         vecVert[1] = p1 + wx;   vecVert[3] = p1 - wx;  

         //todo -- replace vecvert
     v0.pos = vecVert[0];
     v1.pos = vecVert[1];
     v2.pos = vecVert[2];
     v3.pos = vecVert[3];

     rgba = trailMesh.getCol(xcb->rgba[0],xcb->rgba[1],xcb->rgba[2],xcb->rgba[3]);
      v1.rgba = rgba;     v3.rgba = rgba;
     rgba = trailMesh.getCol(xc->rgba[0],xc->rgba[1],xc->rgba[2],xc->rgba[3]);
      v0.rgba = rgba;    v2.rgba = rgba; 

     v0.u = u0;    v0.v = 1.0f;
     v1.u = u1;    v1.v = 1.0f;
     v2.u = u0;    v2.v = 0.0f;
     v3.u = u1;    v3.v = 0.0f;
 
     if (i==0)     { v2.v = 0.5f;     }
     if (i==num-1)     { v1.v = 0.5f;     }

    trailMesh.addQuad(v0,v1,v2,v3);
  }//nexti

  if (noColor)
  {  drawMesh(&trailMesh.mesh,0,0,0, 0, 1.0f); return; }

  drawMeshColor(&trailMesh.mesh,0,0,0, 0, 1.0f);

/*
  setSkin(0); glColor4f(1,1,1,1);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
   drawMesh(&trailMesh.mesh,0,0,0, 0, 1.0f);
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
*/
}//drawtrailspark






//todo -- save values 
class xSpark : public xActor
{
public:
   xVecChunk vecChunk;
public:
  void setExtra(xSaveInfo * xs);

public:
  xSpark(void);
  void init(void);
  void update(void);
  void render(void);
};//xSpark  

REG_ACT_FOR_LOAD(xSpark)


void 
xSpark::setExtra(xSaveInfo * xs)
{

   if (xs->isLoadMode()) {  vecChunk.init(cmd); }
  xs->setVecChunk("vecChunk", &vecChunk);
  
}//setextra

 xSpark::xSpark(void)
  {
   
    hp = 1.0f;

    skin = 83; //smoketrail.png
    skin = 0;
    skin = 84;

     //3 - additive
     //2 - transparent
     //1 - decal
     //0 - solid

    gy = 0.0f;

    //cmd = 128;
    cmd = 10; //approx max used

    drawPass = 3;
  }//ctor

void 
xSpark::init(void)
{
  if (cmd<4){cmd=4;}
  if (cmd>256){cmd=256;}
  vecChunk.init(cmd);

 gx = cx;
 gy= cy;
 gz= cz;

  int i;
  for (i=0;i<vecChunk.maxChunk;i+=1)
  {
    xChunk * xc;
      xc = vecChunk.addChunk();
      xc->pos.setValue(cx,cy,cz);
      xc->pos.x += mrand.getRand2()*32;
      xc->pos.y += mrand.getRand2()*32;
      xc->pos.z += mrand.getRand2()*32;
      xc->rgba[0] = 0.0f;
       xc->rgba[0] = mrand.getRand()*0.6f;
      xc->rgba[1] = 0.0f;
      xc->rgba[2] = 1.0f;
      xc->rgba[3] = 1.0f;
        xc->size = 12.0f + mrand.getRand()*32.0f;

      cx += 64;
  }//nexti

}//init

static float getBez(float x0, float x1, float x2, float t)
{
  float k0, k1;
    k0 = x0 + (x1 - x0) * t; k1 = x1 + (x2 - x1) * t; 
   return k0 + (k1 - k0) * t;     
}//getbez

static gamex::xVec3f pn;

void 
xSpark::update(void)
  {




    cx = gx; cy=gy; cz=gz;

    gamex::xVec3f p0,p1,p2;
    float t; float u;
    int i;

        p0.setValue(cx,cy,cz);
        p1.setValue(200,150,120);
        p2.setValue(0,0,0);

        u = 1.0f / float(vecChunk.maxChunk-1);
        t = 0.0f;

        xRand krand;
        krand.setSeed(gt+id);


     for (i=0;i<vecChunk.maxChunk;i+=1)
     {
        xChunk * xc;
        xc = &vecChunk.vecChunk[i];

        xc->pos.x = getBez(p0.x, p1.x, p2.x, t);
        xc->pos.y = getBez(p0.y, p1.y, p2.y, t);
        xc->pos.z = getBez(p0.z, p1.z, p2.z, t);

        xc->size = (sinf(t*-7.0f + ((gt+id)*0.15f) )+1.0f) * 4.0f + 16.0f;

        t+=u;

        /*
          xc->pos.setValue(cx,cy,cz);
        */

          xc->pos.x += krand.getRand2()*16;
          xc->pos.y += krand.getRand2()*16;
          xc->pos.z += krand.getRand2()*16;

        cx += 64;
     }//nexti


     xChunk * xc;
        xc = &vecChunk.vecChunk[0];
        xc->size = 0.0f;

        xc = &vecChunk.vecChunk[vecChunk.maxChunk-1];
        xc->size = 0.0f;


          //add them in update .. ?
   //debug
      xSparkBatch * xs;

      xs = addSparkBatch();
        xs->p0.setValue(0,64,0);
        xs->p1.setValue(0,256,512);
        xs->p2.setValue(0,512,0);
        xs->num = 16; //10;
        xs->rgba[0] = 0.0f;
        xs->rgba[1] = 1.0f;
        xs->rgba[2] = 0.0f;
        xs->rgba[3] = 1.0f;
        xs->seed = id + gt;
        xs->skin = 84;
//        xs->whiteStreak = false;

      xs = addSparkBatch();
        xs->p0.setValue(350,64,0);
        xs->p1.setValue(0,256,512);
        xs->p2.setValue(250,512,0);
        xs->num = 7; //10;
        xs->rgba[0] = 1.0f;
        xs->rgba[1] = 1.0f;
        xs->rgba[2] = 0.0f;
        xs->rgba[3] = 1.0f;
        xs->sine_size = 32.0f;
        xs->sine_phase = (gt+id)*0.15f;
        xs->size = 16.0f;
        xs->rand_pow = 0.0f;
        xs->seed = id + gt;
        xs->skin = 84;

//nah it still refuses to look good
    //test out electric weapon thing
     if (curGun != 19)  {return;}
     xs = addSparkBatch();
        xs->p0 = camPos;
        // xs->p0 += camOri.getFront() *64;
        xs->p0 += camOri.getUp() *-32;

        xs->p1 = xs->p0;
        xs->p1 += camOri.getFront() *512;


        xs->p2 = xs->p1;
        xs->p2 += camOri.getFront() *512;

        xs->p0 += camOri.getSide()*32;
  
        xs->p1 += camOri.getSide()*16;//64;

        pn += (xs->p1-pn)*0.5f;
        xs->p1=pn;

        xs->num = 64; //10;
        xs->rgba[0] = 0.3f;
        xs->rgba[1] = 1.0f;
        xs->rgba[2] = 0.6f;
        xs->rgba[3] = 0.5f;
        xs->seed = id + gt;
        xs->skin = 84; 
         xs->skin = 83;
  
        xs->sine_size = 3.0f;
        xs->sine_phase = (gt+id)*0.15f;
        xs->size = 8.0f;
        xs->rand_pow = 0.0f;
        xs->rand_pow = 32.0f;
        xs->rand_pow = 16.0f; xs->size=5;


  }//update



void
xSpark::render(void)
  {

    setSkin(84);
      drawTrailSpark(vecChunk, 1.0f, false);

    setSkin(84);
    glColor4f(1,1,1,1);
      drawTrailSpark(vecChunk, 0.225f, true);

 
  }//render
