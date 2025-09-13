

#pragma once


//in loadactorh



//todo -- use a dynamic mesh to draw this thing 
static void drawTrailChunk(xVecChunk & vec)
{
  gamex::xVec3f vecVert[4];  gamex::xVec3f p0, p1;
  gamex::xVec3f dir, wx, tang;
  float t;  
  int i; 
  int num;
  float u0, u1;
  mVertx v0,v1,v2,v3;
  int rgba;
  gamex::xVec3f pnorm;

  

  xChunk * xc;
  xChunk * xcb;
  int it; int kt;
  it = vec.it; //last free place 

  //the last added 
  //is the first in the trail

 // printf("start pos %d  -- end %d \n", it, vec.it);

  
  trailMesh.reset();


  num = vec.numChunk;
  num -= 1;
  for (i=0;i<(num);i+=1)
  {
    it -=1; if (it< 0){it = vec.maxChunk-1;}
    xc = &vec.vecChunk[it];

    kt = it;
    kt -=1; if (kt< 0){kt = vec.maxChunk-1;}
    xcb = &vec.vecChunk[kt];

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
        wx.setCross(tang, dir); wx.normalise(); 
        pnorm = wx;
        wx *= xc->size;
         vecVert[0] = p0 +wx;    vecVert[2] = p0 -wx;  
      }//endif

       dir = p1 - camPos;
       wx.setCross(tang, dir);   wx.normalise(); 
        wx.x = (wx.x + pnorm.x)*0.5f;
        wx.y = (wx.y + pnorm.y)*0.5f;
        wx.z = (wx.z + pnorm.z)*0.5f;
       pnorm = wx;
       wx *= xcb->size;
         vecVert[1] = p1 + wx;   vecVert[3] = p1 - wx;  

         //todo -- replace vecvert
     v0.pos = vecVert[0];
     v1.pos = vecVert[1];
     v2.pos = vecVert[2];
     v3.pos = vecVert[3];

     //why is the last one blinking .. ?? 
     rgba = trailMesh.getCol(xcb->rgba[0],xcb->rgba[1],xcb->rgba[2],xcb->rgba[3]);
     //if (i==num-1){rgba=trailMesh.getCol(1,1,1,0); }
     //if (i==0){rgba=trailMesh.getCol(0,0,1,1); }
      v1.rgba = rgba;     v3.rgba = rgba;
     rgba = trailMesh.getCol(xc->rgba[0],xc->rgba[1],xc->rgba[2],xc->rgba[3]);
      v0.rgba = rgba;    v2.rgba = rgba; 

     v0.u = u0;    v0.v = 1.0f;
     v1.u = u1;    v1.v = 1.0f;
     v2.u = u0;    v2.v = 0.0f;
     v3.u = u1;    v3.v = 0.0f;

    trailMesh.addQuad(v0,v1,v2,v3);

    //how to make a quick perpendicular one?

  }//nexti

  drawMeshColor(&trailMesh.mesh,0,0,0, 0, 1.0f);

/*
  setSkin(0); glColor4f(1,1,1,1);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
   drawMesh(&trailMesh.mesh,0,0,0, 0, 1.0f);
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
*/
}//drawtrail


/*
//todo -- use a dynamic mesh to draw this thing 
static void drawTrail_old(gamex::xVec3f * vec, int num, float size=16.0f, float basea=1.0f, int seed=1, float jitter=0.0f)
{
  gamex::xVec3f vecVert[4];  gamex::xVec3f p0, p1;
  gamex::xVec3f dir, wx, tang;
  float t;  //float kx,ky,kz;  float px,py,pz;
  int i; //int k; int k2;
 // gamex::xVec3f v0, v1;
  float op; float ou;
  xRand krand;
  krand.setSeed(seed);
  float u0, u1;

  u0 = 0.0f; u1 = 1.0f;

  op = 1.0f;  ou = 1.0f / float(num);

  u0 = 0.0f; u1 = ou;
  u0 += gt *0.01f;
  u1 = u0 + ou;

  for (i=0;i<(num-1);i+=1)
  {
    op -= ou;
    size += 0.5f;

    u0 += ou; u1 += ou;
    
    p0 = vec[i];
    p1 = vec[i+1];

      tang = p0 - p1;
     
      if (i>0)
      { vecVert[0] = vecVert[1]; vecVert[2] = vecVert[3]; }
      else
      {
       dir = p0 - camPos;
        wx.setCross(tang, dir); wx.normalise(); wx *= size;
         vecVert[0] = p0 +wx;    vecVert[2] = p0 -wx;  
      }//endif

       dir = p1 - camPos;
//       wx.setCross(tang, dir);   wx.normalise(); wx *= (size+krand.getRand()*jitter);
       wx.setCross(tang, dir);   wx.normalise(); wx *= (size+krand.getRand());
         vecVert[1] = p1 + wx;   vecVert[3] = p1 - wx;  

      glBegin(GL_TRIANGLE_STRIP);
        glColor4f(1, 1, 1, (op+ou)*basea);
          glTexCoord2f(u0, 1.0f); glVertex3fv(&vecVert[0].x);
        glColor4f(1, 1, 1, op*basea);
          glTexCoord2f(u1, 1.0f); glVertex3fv(&vecVert[1].x);
        glColor4f(1, 1, 1, (op+ou)*basea);
          glTexCoord2f(u0, 0.0f); glVertex3fv(&vecVert[2].x);
        glColor4f(1, 1, 1, op*basea);
         glTexCoord2f(u1, 0.0f); glVertex3fv(&vecVert[3].x);
      glEnd();   

  }//nexti

}//drawtrailold
*/


//todo -- save values 
class xTrail : public xActor
{
public:
   xVecChunk vecChunk;
public:
  void setExtra(xSaveInfo * xs);

public:
  xTrail(void);
  void init(void);
  void update(void);
  void render(void);
};//xtrail  

REG_ACT_FOR_LOAD(xTrail)


void 
xTrail::setExtra(xSaveInfo * xs)
{

   if (xs->isLoadMode()) {  vecChunk.init(cmd); }
  xs->setVecChunk("vecChunk", &vecChunk);
  
}//setextra

 xTrail::xTrail(void)
  {
   
    hp = 1.0f;

    skin = 83; //smoketrail.png

     //3 - additive
     //2 - transparent
     //1 - decal
     //0 - solid

    gy = 0.0f;
    gy = 0.01f;

    //cmd = 128;
   // cmd = 80; //approx max used
    cmd = 128;

    crad = 20.0f; //random size 

    drawPass = 2;
  }//ctor

void 
xTrail::init(void)
{
  if (cmd<4){cmd=4;}
  if (cmd>256){cmd=256;}
  vecChunk.init(cmd);

   xActor * a;
    a = getAct(ownerid);
  if (a!=0)
  {  cx = a->cx; cy = a->cy; cz = a->cz; }
}//init
 

void 
xTrail::update(void)
  {
    xActor * a;
    a = getAct(ownerid);
  //  if (a == 0) { hp-=0.03f; if (hp<=0) { dead = true; return; }  }

     vecChunk.updatePart(gy); 

     //printf("%d %d numchunk %d \n",gt,id,vecChunk.numChunk);

     if (a==0 && vecChunk.numChunk <= 0) { dead = true;  return; }

     if (a==0){return;}

    if ( getMagx3(cx-a->cx, cy-a->cy, cz-a->cz) > 16.0f)
    {
      cx = a->cx; cy = a->cy; cz = a->cz;
      cx += a->nx; cy += a->ny; cz += a->nz;
     // printf("%d addchunk %d \n",gt, vecChunk.numChunk);
      xChunk * xc;
       xc = vecChunk.addChunk();
       //xc->rgba[3] = 0.6f+mrand.getRand()*0.25f;
       xc->pos.setValue(cx,cy,cz);
      //  xc->pos.x += mrand.getRand2()*3;
      //  xc->pos.y += mrand.getRand2()*3;
      //  xc->pos.z += mrand.getRand2()*3;
       xc->fade = 1.0f/127.0f; //0.003f;
       xc->hp = 300.0f;
     //  xc->size=3.0f;
       //xc->size = 6.0f + mrand.getRand()*12.0f;
//       xc->size = 7.0f + mrand.getRand()*20.0f;
       xc->size = 7.0f + mrand.getRand()*crad;
       //xc->grow = 0.1f+mrand.getRand()*0.1f;
       xc->grow = -0.01f;
       xc->vel.setValue(a->vx*0.1f, a->vy*0.1f, a->vz*0.1f);
       //xc->vel.y+=0.3f;
       xc->vel.y -= 0.03f;
       //xc->vel.x = 0.05f; //looks better on rockets
       xc->vel.x = ori.getSideX()*0.17f;
       xc->vel.z = ori.getSideZ()*0.17f;

       // xc->vel.x += mrand.getRand2()*0.3f;
       // xc->vel.y += mrand.getRand2()*0.3f;
       // xc->vel.z += mrand.getRand2()*0.3f;
       xc->uv[0] = nx; nx += 0.13f;

       xc->rgba[0] = rgba[0];
       xc->rgba[1] = rgba[1];
       xc->rgba[2] = rgba[2];
     
       //dont use lightmap for additive trails
       if (drawPass != DP_ADD)
       {
         float d; 
         d = 0.3f + mrand.getRand()*0.25f;
          getLmapRgba(xc->pos, xc->rgba);
       
          //change color under water
          if (isWaterAt(xc->pos.x,xc->pos.y,xc->pos.z)) 
          {
            xc->rgba[0] *= 0.80f;
            xc->rgba[1] *= 0.70f;
            xc->rgba[2] *= 1.0f;       
            xc->rgba[3]*=0.5f; 
          }
          else
          {
           xc->rgba[0] *= d;
           xc->rgba[1] *= d;
           xc->rgba[2] *= d;

          }
       }//endif


       //alpha fade for homing
       //xc->alpha = a->rgba[3]; 
       xc->rgba[3] = a->rgba[3];
       //xc->fade = 0.05f;
      xc->fade = 0.015f;

      // xc->rgba[0] = mrand.getRand();
     //  xc->rgba[1] = mrand.getRand();
     //  xc->rgba[2] = mrand.getRand();
       if (reload<3)
       {
         xc->hp = 127.0f;
          xc->fade = 0.000f;
         xc->rgba[3] = 0.001f;
         //xc->size=1.0f;
         xc->grow=0.0f; 
         reload+=1;
       }
    }//endif


  }//update

void
xTrail::render(void)
  {

    setSkin(skin);
      drawTrailChunk(vecChunk);

  }//render

