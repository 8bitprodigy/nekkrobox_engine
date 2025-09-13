

#pragma once


class xWaterPlane : public xActor
{
public:
  xMdx4 mesh;
  int mw, mh;
  float cw, ch;
  float waterh;
  float desth;
  float maxwaterh;
  float waveh;
public:
  void setExtra(xSaveInfo * xs);
public:
  xWaterPlane(void);
  void init(void);
  void render(void);
  void update(void);

public:
  float getWaterh(void);
  void setWaterh(float h, float hy);

public:
  float getHeightAt(float ax, float ay, float az);

public:  
  void gotCmd(std::string str);

public:
  void initWaterMesh(void);
  

};//xWaterPlane

REG_ACT_FOR_LOAD(xWaterPlane)

xWaterPlane::xWaterPlane(void)
{
  skin = 0;
  //drawPass = 1;
  //visible = false;

//  drawPass = 2;
 // drawPass = 0;

  drawPass = DP_WATER;

  flags = FR_NOMOVE;

  asleep = true;


  rgba[0] = 0.2f;
  rgba[1] = 0.17f;
  rgba[2] = 0.81f;
  rgba[3] = 0.7f;

//  rgba[3] = 1.0f;
  rgba[3] = 0.7f;

  waveh = 16.0f;

  mw = 16; mh = 16;
  cw = 64.0f; ch = 64.0f;

  waterh = 0.0f;
  desth = 0.0f;
  maxwaterh = 1.0f;

}//ctor

void 
xWaterPlane::setExtra(xSaveInfo * xs)
{

  xs->setInt("mw", mw);
  xs->setInt("mh", mh);
  xs->setFloat("cw", cw);
  xs->setFloat("ch", ch);

  xs->setFloat("waterh", waterh);
  xs->setFloat("desth", desth);
  xs->setFloat("maxwaterh", maxwaterh);


  if(xs->isLoadMode())
  { 
    initWaterMesh(); 
    setWaterh(waterh, 0.0f);
  }//endif

}//setextra

float 
xWaterPlane::getWaterh(void)
{
   xBox * xb;
    xb = getWaterBoxAt(cx,cz);
    if (xb!=0) { return xb->ch; }
  return 0.0f;
}//getwaterh

void
xWaterPlane::setWaterh(float h, float hy)
{
   xBox * xb;
    xb = getWaterBoxAt(cx,cz);
    if (xb!=0)
    { 
      //xb->vy = h - xb->ch;
      xb->vy = hy;
   
      xb->ch = h; 
      cy = xb->cy + xb->ch;
    }//endif

}//getwaterh

void 
xWaterPlane::gotCmd(std::string str)
{
  if (str == "drain") { desth = 8.0f; asleep = false; return; }
  if (str == "fill") { desth = maxwaterh; asleep = false; return; }
  //instant
  if (str == "idrain") { desth = 8.0f; waterh = desth; setWaterh(waterh, 0.0f); return; }
  if (str == "ifill") { desth = maxwaterh; waterh = maxwaterh; setWaterh(waterh, 0.0f); return; }

 
}//gotcmd

void 
xWaterPlane::update(void)
{
  float ms;
  ms = 3.0f;
  if (desth < waterh)
  {
    waterh -= ms;
    ms = -ms;
    if (waterh <= desth ) { waterh = desth; asleep = true;}
  }
  else if (desth > waterh)
  {
    waterh += ms;
    if (waterh >= desth ) { waterh = desth; asleep = true;}
  }
  else  { waterh = desth; asleep = true;}

  setWaterh(waterh, ms);

  if (asleep) { setWaterh(waterh, 0.0f); }

}//drain


void 
xWaterPlane::init(void)
{
 
  crad = getMag3(xrad,yrad,zrad);
 
  mw = 16;
  mh = 16;

  float ms; int maxw; int minw;
  ms = 256.0f;
  ms = 128.0f;
  ms = 80.0f;
  maxw = 32;
  minw = 4;


  mw = (xrad/ms);
  if (mw >maxw) {mw=maxw;}
  if (mw<minw){mw=minw;}
  mh = (zrad/ms);
  if (mh>maxw) {mh =maxw; }
  if (mh<minw) {mh =minw; }

 // printf("waterplane %d %d \n", mw, mh);

  cw = (xrad*2.0f) / ((float)(mw-1));
  ch = (zrad*2.0f) / ((float)(mh-1));

   waterh = getWaterh();
   desth = waterh;
   maxwaterh = waterh;

  initWaterMesh();

  putInGrid();
}//init

  
float 
xWaterPlane::getHeightAt(float ax, float ay, float az)
{
  int tx, tz;
  //hold on cx cz is the middle
  ax -= cx - xrad;
  az -= cz - zrad;
  tx = (int) floorf(ax/cw);
  tz = (int) floorf(az/ch);
  //printf("tx %d tz %d \n", tx, tz);
  if (tx<0||tx>=mw-1||tz<0||tz>=mh-1){ return cy; }

  int yt;
  float h0,h1,h2,h3;
  float u, v;
  yt= tz * mw;

   h0 = mesh.vecVert[yt+tx].pos.y;   
   h1 = mesh.vecVert[yt+tx+1].pos.y;  
   h2 = mesh.vecVert[yt+tx+mh].pos.y;  
   h3 = mesh.vecVert[yt+tx+mh+1].pos.y;  

   u = (ax/cw) - float(tx); 
   v = (az/ch) - float(tz);

   //printf("u [%0.2f]  v [%0.2f] \n", u, v);

    h0 = h0 + (h1-h0) * u;
    h2 = h2 + (h3-h2) * u;
    h3 = h0 + (h2-h0) * v;
  return h3;
}//getheightat



void initWaveMesh(xMdx4 * mesh, int mw, int mh, float cw, float ch)
{
 int nf, nv;  
 int i, k, yt; int f;
// int mw, mh;
 int * vecFace;
 mVertx * vecVert;
 
 if (mw<4) { mw = 4; }
 if (mh<4) { mh = 4; }

 nv = mw*mh;
 nf = (mw-1)*(mh-1)*2;
 //nf = mw * mh * 2;
 
 mesh->initEmpty2(nf,nv );
 mesh->drawFace = 0;
 vecFace = mesh->vecIndex;
 vecVert = mesh->vecVert;
 
 mVertx * v;
float t, u;
t = 1.0f / float(mw-1); 
u = 1.0f / float(mh-1);

float aw,ah;
aw = mw * cw;
ah = mh * ch;
t *= (aw/512.0f);
u *= (aw/512.0f);
 
     for (i = 0; i < mh; i+=1)
     {
      yt = i*mw;            
      for (k = 0; k < mw; k+=1)
      {
 
        v = &vecVert[k+yt];
        v->u = float(k) * t;
        v->v = float(i) * u;
        v->u2 = v->u;
        v->v2 = v->v;
        v->pos.setValue(k*cw,0,i*ch);

       }//nextk
     }//nexti
    
     
    f = 0;
     for (i = 0; i < (mh-1); i+=1)
     {
      yt = i*mw;            
      for (k = 0; k < (mw-1); k+=1)
      {
        vecFace[f] =  0+k+yt;     f+=1;
        vecFace[f] = (0+k+mw+yt); f+=1;
        vecFace[f] = (1+k+yt);    f+=1;
        
        vecFace[f] = (1+k+yt);    f+=1;
        vecFace[f] = (0+k+mw+yt); f+=1;
        vecFace[f] = (1+k+mw+yt); f+=1;   
       }//nextk
     }//nexti

   mesh->drawFace = f / 3;
   
}//initwave

//vertex height can be a seperate vector
//also normals can only be added that way
void updateWaveMesh(xMdx4 * mesh, int mw, int mh, float h)
{
  int i, k; int yt;
  mVertx * vec;
  mVertx * v;
 // float h;
  float ta = float(gt)*0.015f*3.0f;
//  float tb = float(gt)*0.0125f*3.0f;
  float tb =  float(gt)*0.0257f *0.7f;
  float tu = float(gt)*0.039f  *0.7f + 1.57f;


 // h = 16.0f;


  vec = mesh->vecVert;
  for (i=0;i<mh;i+=1)
  {
    yt = i * mw;
    //tb = float(i+gt)*0.05f;
       tb+=0.023f;
    for (k=0;k<mw;k+=1)
    {
      v = &vec[yt+k];

      v->pos.y = (sinf(i+ta) * sin(k+ta)) * h;
      ta+=0.017f;
      tu+=0.033f;

      v->u = v->u2 + (sinf(v->u2+tu) * sinf(v->v2+tu))*0.15f;
      v->v = v->v2 + (sinf(v->u2+tb) * sinf(v->v2+tb))*0.13f;
  
    }//nextk
  }//nexti

}//updatewave

#define MAX(a,b) (((a)>(b))?(a):(b))

static inline float getMax3(float a, float b, float c)
{ a = a > b ? a : b;  return a > c ? a : c; } 

static inline float getMin3(float a, float b, float c)
{  a = a < b ? a : b;  return a < c ? a : c; } 

//https://axonflux.com/handy-rgb-to-hsl-and-rgb-to-hsv-color-model-c
static inline float getHue(float p, float q, float t)
{
  if (t < 0.0f) { t += 1.0f; }
  if (t > 1.0f) { t -= 1.0f; }
  if (t < 1.0f/6.0f) { return p + (q-p)*6.0f * t; }
  if (t < 0.5f) { return q; }
  if (t < 2.0f/3.0f) { return p + (q - p) * (2.0f/3.0f - t) * 6.0f; }
  return p;
}//gethue


static inline gamex::xVec3f hslToRgb(gamex::xVec3f hsl)
{
  float r, g, b;

  if (hsl.y == 0.0f)
  {
    r = g = b = hsl.z;
  }
  else
  {
    float q, p;
    if (hsl.z < 0.5f)
    { q = hsl.z * (1.0f + hsl.y); }
    else { q = hsl.z + hsl.y - (hsl.z * hsl.y); }
    p = (2.0f * hsl.z) - q;

    r = getHue(p, q, hsl.x + 1.0f/3.0f);
    g = getHue(p, q, hsl.x);
    b = getHue(p, q, hsl.x - 1.0f/3.0f);
  }//endif

  return gamex::xVec3f(r,g,b);
}//hsltorgb


//https://axonflux.com/handy-rgb-to-hsl-and-rgb-to-hsv-color-model-c

static inline gamex::xVec3f rgbToHsl(gamex::xVec3f rgb)
{
  float max, min; float d; float r;
  gamex::xVec3f ret;

  max = getMax3(rgb.x, rgb.y, rgb.z);
  min = getMin3(rgb.x, rgb.y, rgb.z);
  ret.z = (max + min) * 0.5f;
  

  if (max == min)
  { ret.x = 0.0f; ret.y = 0.0f; }
  else
  {
    d = max - min;

    if (ret.z > 0.5f)
    { ret.y = d / (2.0f - max - min); }
    else { ret.y = d / (max+min); } 

    if (max == rgb.x)
    {
      r = rgb.y < rgb. z ? 6.0f : 0.0f;
      ret.x = ((rgb.y-rgb.z) / d) + r;
    }
    else if (max == rgb.y)
    {
      ret.x = ((rgb.z-rgb.x) / d) + 2.0f;
    }
    else //if (max == rgb.z)
    {
      ret.x = ((rgb.x-rgb.y) / d) + 4.0f;
    }//endif3

    ret.x /= 6.0f;
    if (ret.x < 0.0f) { ret.x += 1.0f; }
  }//endif


  return ret;
}//rgbtohsl




//wdhc01
void 
xWaterPlane::initWaterMesh(void)
{
  initWaveMesh(&mesh, mw,mh,cw,ch);


  float ax, ay, az;
  unsigned int uc; 
  unsigned int wc; 
  float upy, dny, dt;
  int i; mVertx * v;
  float temp[4];
  float tempb[4];
  int rc,gc,bc;
  int ac;
  ac = int(rgba[3]*255.0f) & 0xFF; 

  ax = cx - xrad;
  az = cz - zrad;
  ay = cy;


  int * vecUc;
  gamex::xVec3f * tv;
  tv = new gamex::xVec3f[mw*mh];
  vecUc = new int[mw * mh];
  memset(vecUc, 0, mw*mh*4);

  for (i=0;i<mesh.numVert;i+=1)
  {
    //linetest
    //uc is down  wc is up
    v = &mesh.vecVert[i];
    uc = lineTestLmapRgb(v->pos.x+ax, v->pos.y+ay, v->pos.z+az,
                          v->pos.x+ax, v->pos.y+ay-4095, v->pos.z+az,  temp);

    if (uc < 3)  { temp[0] =  1.0f; temp[1] = 1.0f; temp[2] = 1.0f; }
    dny = lmapPos.y;

    wc = lineTestLmapRgb(v->pos.x+ax, v->pos.y+ay, v->pos.z+az,
                          v->pos.x+ax, v->pos.y+ay+4095, v->pos.z+az,  tempb);

    if (wc < 3)  { tempb[0] =  1.0f; tempb[1] = 1.0f; tempb[2] = 1.0f; }
    upy = lmapPos.y;

    //printf("%d uc %d wc %d \n ",i, uc,wc);

    dt = (upy - dny); if (dt==0.0f){dt=0.1f;}
    dt = ((v->pos.y+ay)-dny) / dt;
    if (uc < 3 || wc < 3) { dt = 0.5f; }


    temp[0] = (1.0f - dt) * temp[0] + (dt * tempb[0]);
    temp[1] = (1.0f - dt) * temp[1] + (dt * tempb[1]);
    temp[2] = (1.0f - dt) * temp[2] + (dt * tempb[2]);

 
 
//    printf(" [%0.2f][%0.2f][%0.2f]  [%0.2f][%0.2f] \n",temp[0],temp[1],temp[2], dt, (1.0f - dt));
 
    temp[0] = temp[0] < 0.01f ? 0.01f : temp[0];
    temp[1] = temp[1] < 0.01f ? 0.01f : temp[1];
    temp[2] = temp[2] < 0.01f ? 0.01f : temp[2];

   // printf(" [%0.2f][%0.2f][%0.2f]  [%0.2f][%0.2f] \n",temp[0],temp[1],temp[2], dt, (1.0f - dt));
    
    temp[0] *= rgba[0];
    temp[1] *= rgba[1];
    temp[2] *= rgba[2];
    

    //reset to black (for edges)
   //  v->rgba = (ac<<24);
    /*
    if (uc ==1 && wc == 1)
    { 
      tv[i].setValue(rgba[0], rgba[1], rgba[2]); 
      tv[i] *= 0.12f;
      continue;
    }//endif
    */

    tv[i].setValue(temp[0], temp[1], temp[2]);
    //edge should be black but that breaks open area pool
    //if (uc == 1 || wc == 1)  { tv[i] *= 0.01f; }

    tv[i] = rgbToHsl( tv[i] );

    vecUc[i] = (uc < 3 || wc < 3) ? 0 : 1;

    /*
    rc = int(temp[0]*255.0f) & 0xFF;
    gc = int(temp[1]*255.0f) & 0xFF;
    bc = int(temp[2]*255.0f) & 0xFF;
 //   v->rgba = (rc<<24)|(gc<<16)|(bc<<8)|0xFF;
    v->rgba = (ac<<24)|(bc<<16)|(gc<<8)|(rc);

    if (uc ==1 && wc == 1) { v->rgba = (ac<<24);  }
    */
  }//nexti



  int k; int yt; int num;
  gamex::xVec3f p;
 // num=mw*mh;
  //for (i=0;i<num;i+=1) { tv[1] = tv[0]; }


  //set not found rgb to nearby
  for (i=1;i<mh-1;i+=1)
  {
    yt = i*mw;
    for (k=1;k<mw-1;k+=1)
    {
      if (vecUc[ yt + k] > 0) { continue; }

        if ((vecUc[yt+k-1])>0)  {  vecUc[yt+k] = 1;  tv[yt+k] = tv[yt+k-1];  continue; }
        if ((vecUc[yt+k+1])>0)  {  vecUc[yt+k] = 1;  tv[yt+k] = tv[yt+k+1];  continue; }
        if ((vecUc[yt+k+mw])>0) {  vecUc[yt+k] = 1;  tv[yt+k] = tv[yt+k+mw]; continue; }
        if ((vecUc[yt+k-mw])>0) {  vecUc[yt+k] = 1;  tv[yt+k] = tv[yt+k-mw]; continue; }

    }//nextk
  }//nexi

  //smooth the lightmap values
  //so the vertex colors are not obvious

  for (i=1;i<mh-1;i+=1)
  {
    yt = i*mw;
    for (k=1;k<mw-1;k+=1)
    {
      //just averaging them gets you greyscale..
      //argh..
      //we only need to average the light part 

      //if (mesh.vecVert[yt+k].rgba 

      p += tv[yt+k];
      p += tv[yt+k+1];
      p += tv[yt+k-1];
      p += tv[yt+k+mw];
      p += tv[yt+k+mh];
      p *= 0.2f; // 1/5

 
      p = tv[yt+k];
     
  
      if (p.x < 0.0f) { p.x = 0.0f; }
      if (p.x > 1.0f) { p.x = 1.0f; }

      if (p.y < 0.0f) { p.y = 0.0f; }
      if (p.y > 1.0f) { p.y = 1.0f; }

      //light
      if (p.z < 0.01f) { p.z = 0.01f; }
      if (p.z > 1.0f)  { p.z = 1.0f; }
     

      //adjust sat
      p.y *= 0.5f;

     // p = rgbToHsl(p);
      p = hslToRgb(p);

       v = &mesh.vecVert[yt+k];

       rc = int(p.x*255.0f) & 0xFF;
       gc = int(p.y*255.0f) & 0xFF;
       bc = int(p.z*255.0f) & 0xFF;
       v->rgba = (ac<<24)|(bc<<16)|(gc<<8)|(rc);

    }//nextk
  }//nexti


  //copy edges

  
    for (i=0;i<mh;i+=1) 
    {    yt = i*mw;   
         mesh.vecVert[yt].rgba = mesh.vecVert[yt+1].rgba; 
         mesh.vecVert[yt+(mw-1)].rgba = mesh.vecVert[yt+(mw-2)].rgba;
    }//nexti

    yt = (mh-1) * mw;
    for (k=0;k<mw;k+=1)
    {
      mesh.vecVert[k].rgba = mesh.vecVert[k+mw].rgba;
      mesh.vecVert[yt+k].rgba = mesh.vecVert[yt+k-mw].rgba;
    }//nextk
    

  delete [] tv;
  delete [] vecUc;



}//initwatermesh



void xWaterPlane::render(void)
{

  if (inVisRad2(cx,cy,cz, xrad,yrad,zrad)==false){return;}
 // if (isVisible(cx, cy, cz, crad)==false) { return; }
 

  skin = waveSkin;
 // skin = 7000;

 //skin = 0;

  /*
      glMatrixMode(GL_TEXTURE);  
      glLoadIdentity();
      float ta; float tb;
       ta = sinf(float(gt)*0.013f)*0.05f;
       tb = cosf(float(gt)*0.019f)*0.03f;
       ta=0;tb=0;//debug
        glTranslatef(ta,tb,0);
      glMatrixMode(GL_MODELVIEW);  
      */

  setSkin(skin); glColor4f(rgba[0],rgba[1],rgba[2], rgba[3]);
  updateWaveMesh(&mesh, mw,mh, waveh);
//  drawMesh(&mesh,cx-xrad,cy,cz-zrad, 0, 1.0f);
  drawMeshColor(&mesh,cx-xrad,cy,cz-zrad, 0, 1.0f);

  /*
        glMatrixMode(GL_TEXTURE);  
      glLoadIdentity();
      glMatrixMode(GL_MODELVIEW);    
*/

  if ((bDebug && isKeyDown(KEY_G)) == false) { return; }

/*
      xBox * xb;
      xb = getWaterBoxAt(cx,cz);
      //printf("%d waterboxat %d \n",gt,xb);
      if (xb!=0)
      {
        if (isKeyDown(KEY_I)) { xb->ch += 3; cy=xb->cy+xb->ch; waterh=xb->ch; }
        if (isKeyDown(KEY_K)) { xb->ch -= 3; if(xb->ch<8.0f){xb->ch=8.0f;} cy=xb->cy+xb->ch; waterh=xb->ch;  }
        setSkin(0); glColor4f(1,1,1,0.1f);
        xDraw::fillCube(xb->cx,xb->cy,xb->cz, xb->cw,xb->ch, xb->cd);
        glDepthFunc(GL_ALWAYS);
        glColor4f(1,1,1,1);
        xDraw::drawCube(xb->cx,xb->cy,xb->cz, xb->cw,xb->ch, xb->cd);
        glDepthFunc(GL_LEQUAL);
      }//endif
*/

          setSkin(0); glColor4f(0,0,0,1);
          glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            drawMeshFlat(&mesh,cx-xrad,cy,cz-zrad, 0, 1.0f);
          glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);


/*
  setSkin(skin); glColor4f(rgba[0],rgba[1],rgba[2], rgba[3]);
  xDraw::drawPlaneXZ(cy,cx-xrad,cz-zrad,cx+xrad,cz+zrad);
 */

/*
  setSkin(skin); glColor3f(rgba[0],rgba[1],rgba[2]);
   xDraw::fillCube3(cx,cy,cz, xrad,yrad,zrad);
*/

}//render
