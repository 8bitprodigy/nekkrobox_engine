

#include "xSkin.h"

#include "oglExt.h"
#include "stb/stb_image.h"





#define MAXSKIN 16384

static unsigned int vecSkin[MAXSKIN] = {0}; //skin id stored (internal ogl handle)
static unsigned int altSkin[MAXSKIN] = {0}; //real skin id (id is from vecskin)
static int lastSkin = -1;

extern int gt;
extern int menuMode;

void setSkin(int id)
{ if (id < 0 || id >= MAXSKIN) { id = 0; lastSkin = -1; }
//  id = vecSkin[id];
//  id = altSkin[id];
  id = vecSkin[ altSkin[id] ];

  if (lastSkin == id) {return; }  
  lastSkin = id;
  glBindTexture(GL_TEXTURE_2D, id);
}//setcurskin

void swapAltSkin(int id, int altid)
{
 if (id < 0 || id >= MAXSKIN)  { return; } 
 altSkin[id] = altid;
}//swapaltskin

void resetAltSkin(void)
{
  int i;
  for (i=0;i<MAXSKIN;i+=1)
  { altSkin[i] = i; }
}//resetalt

/*
void setSkin(int id)
{ if (id < 0 || id >= MAXSKIN) { id = 0; lastSkin = -1; }
  id = vecSkin[id];
  if (lastSkin == id) {return; }  
  lastSkin = id;
  glBindTexture(GL_TEXTURE_2D, id);
}//setcurskin
*/


int getSkinId(int id)
{ if (id < 0 || id >= MAXSKIN) { id = 0; }
  return vecSkin[id];
}//getskin

//rename to replaceskin?
void setVecSkin(int id, int handle)
{  if (id < 0 || id >= MAXSKIN)  { return; } 
   if (vecSkin[id]!=0) { glDeleteTextures(1, &(vecSkin[id]) ); }
   vecSkin[id] = handle;
   altSkin[id] = id;
}//setvecskin

void clearSkin(int id)
{
  if (id < 0 || id >= MAXSKIN)  { return; } 
  if (vecSkin[id]!=0) { glDeleteTextures(1, &(vecSkin[id]) ); }
  vecSkin[id] = 0;
  altSkin[id] = 0;
}//clearskin

//old method of swapping skin (todo -- remove use and delete)
void swapSkin(int id, int handle)
{
 if (id < 0 || id >= MAXSKIN)  { return; } 
 vecSkin[id] = handle;
}//swapskin





unsigned int makeEmptySkin(int width, int height)
{
  unsigned int handle; bool clamp;
  char * temp; 

  clamp = true;

  temp = new char[width*height*4];

  glGenTextures(1, &handle);
    glBindTexture(GL_TEXTURE_2D, handle);
    glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST );
    glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST );
    glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT );
    glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT );
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, temp);    
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);

  delete [] temp;

return handle;
}//makeskin


static void buildMipMap(int w, int h, unsigned char * skindata);


unsigned int makeSkin(unsigned char * data, int width, int height, bool clamp, int mip)
{
   unsigned int handle;
  
   glGenTextures(1, &handle);     
    glBindTexture(GL_TEXTURE_2D, handle);

       glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
       glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
       
      glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT );
      glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT );
            
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);    
      glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);


      if (mip > 0)
      { 
       buildMipMap(width, height, data);
    
       if (mip == 1) { glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR ); }  //trilinear      
       else if (mip == 2) { glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST ); } //bilinear
       else 
       {
         //nearest
          glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST );
          glTexParameterf( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST ); 
       } 
      } 
      else if (mip < 0)
      {
       glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST );
       glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST );
      }//endif

  return handle;
}//makeskin

//loads a file into an opengl texture
//only 32bit png supported, no mipmap generation
//returns opengl texture handle
// mip  0 -- none  1 trilinear  2 bilinear  other:nearest
unsigned int loadSkinFile(std::string fname, bool clamp, int mip)
{
    unsigned int handle;
    unsigned char * temp; 
    int width, height, bit;
    
    handle = 0; width = 0;    height = 0;    bit = 0;

    temp = stbi_load(fname.c_str(), &width, &height, &bit, STBI_rgb_alpha); 

    if (width == 0 || height == 0)  { printf("error: couldn't load image [%s] \n", fname.c_str()); return 0; }
    //if (bit == 3) { printf("error: only 32bit png supported [%s] \n", fname.c_str());  stbi_image_free(temp); return 0; }

      handle = makeSkin(temp, width,height, clamp,mip);

    stbi_image_free(temp);
    return handle;
}//loadskin
    

unsigned int loadSkinMem(unsigned char * data, int size, bool clamp, int mip)
{
    unsigned int handle;
    unsigned char * temp; 
    int width, height, bit;
    
    handle = 0; width = 0;    height = 0;    bit = 0;
    temp = stbi_load_from_memory((stbi_uc*)data, size, &width, &height, &bit, STBI_rgb_alpha); 

    if (width == 0 || height == 0)  { printf("error: couldn't load skin from memory \n"); return 0; }

      handle = makeSkin(temp, width,height, clamp,mip);

    stbi_image_free(temp);
    return handle;
}//loadskin


//wdg01
//new mipmap building -- smooth out lower mips
void buildMipMap(int origw, int origh, unsigned char * skindata)
{
  unsigned char * temp;
  unsigned char * data;
  unsigned char * out;
  int i, k, g;
  int yt, w;
  int rw, rh;
  int nc, rc, gc, bc, ac;
  int ys;  

  //ignore non power of 2 (or 1x1)
  if (origw % 2 == 1 || origh % 2 == 1) { return; }

  temp = (unsigned char * ) malloc(origw*origh*4);
  rh = origh;
  rw = origw*4;
  ys = 2;

  out = temp;

  //using a single buffer to generate all mipmaps
  //not destroying the original buffer

  for (g=0;g<32;g+=1)
  {
    
    int d;
    d = origw / ys;
    ys*= 2;
    //printf("d %d ys %d  iw %d  ih %d \n", d, ys, (rw/4), rh);
    if (d == 1) { break; } //2x2

    if (g == 0) { data = skindata; } //start with original data
    w = 0;
    for (i=0;i<rh;i+=2)
    {
      yt = i * (rw);

      for (k=0;k<rw;k+=8)    
      {
        rc = 0; gc = 0; bc = 0; ac = 0;
        nc = 0;

        if (data[yt+k+3] > 0)
        {
          rc += data[yt+k];
          gc += data[yt+k+1];
          bc += data[yt+k+2];
          ac += data[yt+k+3];
          nc += 1;
        }//endif
       
        if (data[yt+k+7] > 0)
        {
          rc += data[yt+k+4];
          gc += data[yt+k+5];
          bc += data[yt+k+6];
          ac += data[yt+k+7];
          nc += 1;
        }//endif

        if (data[yt+k+3+rw] > 0)
        {
          rc += data[yt+k+0+rw];
          gc += data[yt+k+1+rw];
          bc += data[yt+k+2+rw];
          ac += data[yt+k+3+rw];
          nc += 1;
        }//endif

        if (data[yt+k+7+rw] > 0)
        {
          rc += data[yt+k+4+rw];
          gc += data[yt+k+5+rw];
          bc += data[yt+k+6+rw];
          ac += data[yt+k+7+rw];
          nc += 1;
        }//endif

        if (nc == 0) { nc = 1; }
 
          out[w]   = rc / nc;
          out[w+1] = gc / nc;
          out[w+2] = bc / nc;
          out[w+3] = ac / nc;

        w+=4;      
      }//nextk
    }//nexti

    rw /= 2;
    rh /= 2;
    
   // saveImage(makeStr("xxx%d.png",g), rw/4, rh, out);
    glTexImage2D(GL_TEXTURE_2D, g+1, GL_RGBA, rw/4, rh, 0, GL_RGBA, GL_UNSIGNED_BYTE, out);

    //todo -- just swap pointers
    if (g==0) {  data = &temp[origw*origh*2]; } 
    unsigned char * ts; //tempswap
    ts = data; data = out; out = ts;

 }//nextg

 //and finally 1x1
 // saveImage(makeStr("xxx%d.png",g), 1, 1, out);
  glTexImage2D(GL_TEXTURE_2D, g+1, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, out);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, g+1);

 //need to free at start of original
  free(temp);

}//buildmipmap



/*
void buildMipMap(int w, int h, unsigned char * skindata)
{
  unsigned int * buff;      
  unsigned int * dat;  
  int wk, hk; int x, y, yt, kt;
  int m; int s; 
  dat = (unsigned int *) skindata; 

  m = 0;       s = 0;
  wk = w;      hk = h;
  buff = new unsigned int[ w * h ];

  while (wk != 1)
  {
    m += 1;        wk /= 2;        hk /= 2;
    if (wk <= 1) { wk = 1; hk = 1; }
    s = w / wk;
    for (y = 0; y < hk; y++)
    {
      yt = y * wk;  kt = y * s * w;
      for (x = 0; x < wk; x++)
      {
        buff[yt+x] = dat[(kt)+(x*s)];
      }//nextx
    }//nexty

    
    glTexImage2D(GL_TEXTURE_2D, m, GL_RGBA, wk, hk, 0, GL_RGBA, GL_UNSIGNED_BYTE, buff);

  }//wend

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, m);
  
  
  delete [] buff;
}//buildmipmap
*/





    