

#pragma once


// no wonder how low you set the lava
// its still possible to crouch down
// and look under it 

class xLavaPlane : public xWaterPlane
{
 public:
  xLavaPlane(void);
  void render(void);

  void update(void);
 

};//xLavaPlane

REG_ACT_FOR_LOAD(xLavaPlane)

xLavaPlane::xLavaPlane(void)
{

  drawPass = DP_SOLID;

  rgba[0] = 0.99f;
  rgba[1] = 0.09f;
  rgba[2] = 0.09f;
  rgba[3] = 0.99f;

  //asleep = false;
  asleep = true;

   flags = FR_NOMOVE;


  specType = ST_LAVA;

}//ctor

void
xLavaPlane::update(void)
{
//  xWaterPlane::update();

  float h;
  h = getHeightAt(camPos.x, 0.0f, camPos.z);
 // printf("%d lavaplane brute force [%0.2f] [%0.2f] \n", gt, h, camPos.y);
  h+= 64.0f;
  if (camPos.y< h) { camPos.y = h; }

  //camPos.y=h+64;

}//update




static void updateWaveLava(xMdx4 * mesh, int mw, int mh)
{
  int i, k; int yt;
  mVertx * vec;
  mVertx * v;
  float h;
  float ta = float(gt)*0.015f * 0.5f;
  float tb = float(gt)*0.0125f * 0.5f;
  h = 9.0f; //height
  h = 32.0f;
 // h = 3.0f;

  vec = mesh->vecVert;
  for (i=0;i<mh;i+=1)
  {
    yt = i * mw;
    tb = float(i+gt)*0.018f;
    for (k=0;k<mw;k+=1)
    {
      v = &vec[yt+k];
     v->pos.y = (sinf(k*ta)*sinf(i*ta)) * h + h; //(sinf(i+ta)+sinf(ta*1.3f+0.93f) +
   //     cosf(k+tb)+ cosf((k+tb+ta)*2.3f+2.33f)  ) * h;
      ta+=0.017f;
      tb+=0.023f;

      v->u = sinf(v->u2*ta*0.38f)  * 0.055f + v->u2;
      v->v = sinf(v->v2*tb*0.28f+2.89f)  * 0.055f + v->v2;
 
    }//nextk
  }//nexti

}//updatewave

void xLavaPlane::render(void)
{

  if (inVisRad2(cx,cy,cz, xrad,yrad,zrad)==false){return;}


  skin = waveSkin;


  setSkin(skin); glColor4f(rgba[0],rgba[1],rgba[2], rgba[3]);
  updateWaveLava(&mesh, mw,mh);
  drawMesh(&mesh,cx-xrad,cy,cz-zrad, 0, 1.0f);
 // drawMeshColor(&mesh,cx-xrad,cy,cz-zrad, 0, 1.0f);

  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }



  setSkin(0); glColor4f(0,0,0,1);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    drawMeshFlat(&mesh,cx-xrad,cy,cz-zrad, 0, 1.0f);
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

}//render
