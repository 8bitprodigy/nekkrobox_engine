#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch

#include "../../gamex/stb/stb_image.h"

#include "xRaw.h"



xRaw::xRaw(void)
{ data = 0; mw = 0; mh = 0; skin =0 ; }


void 
xRaw::clear(void)
{ if (data != 0) { delete [] data;  data =0;} }

void 
xRaw::init(void)
{ 
  clear();
  if (mw<1){mw=1;} if (mh<1){mh=1;}
  data = new unsigned char[mw*mh*4];
}//init

void 
xRaw::fillColor(int t)
{
 int i; int nw;
 char rgba[4];
 nw = mw*mh*4;
 rgba[0] = (t>>24)&0xff;
 rgba[1] = (t>>16)&0xff;
 rgba[2] = (t>>8)&0xff;
 rgba[3] = (t>>0)&0xff;
 for (i=0;i<nw;i+=4)
 { data[i] = rgba[0]; data[i+1] = rgba[1]; data[i+2] = rgba[2]; data[i+3] = rgba[3]; }
}//fillcolor

int
xRaw::getPixel(int ax, int ay)
{ if (ax<0||ax>=mw||ay<0||ay>=mh){return 0;} 
  int t;
  t = (ax<<2)+(ay*mw<<2);
  return (data[t] << 24)|(data[t+1]<<16)|(data[t+2]<<8)|(data[t+3]);
    //return *((int*) ( data[(ax<<2)+(ay*mw<<2)])); 
}//getpixel


int
xRaw::getPixel32(int ax, int ay, int out)
{ if (ax<0||ax>=mw||ay<0||ay>=mh) {return out;} 
  int t;
  t = (ax<<2)+(ay*mw<<2);
  return (data[t] << 24)|(data[t+1]<<16)|(data[t+2]<<8)|(data[t+3]);
}//getpixel

int
xRaw::getPixelRgb(int ax, int ay)
{ if (ax<0||ax>=mw||ay<0||ay>=mh){return 0;} 
  int t;
  t = (ax<<2)+(ay*mw<<2);
  return (data[t] << 16)|(data[t+1]<<8)|(data[t+2]);
}//getpixel



void 
xRaw::setOpaque(void)
{
  int i; int num;
  num=mw*mh*4;
  for (i=0;i<num;i+=4)
  {
    //data[i+0] = 0xff;
    //data[i+1] = 0xff;
    //data[i+2] = 0xff;
    data[i+3] = 0xff; //alpha
  }//nexti
}//setopaque


void 
xRaw::setPixel(int ax, int ay, int t)
{
  if (ax<0||ax>=mw||ay<0||ay>=mh){return;}
  int p; 
  p = (ax<<2)+(ay*mw<<2);
  data[p+0] = (t>>24)&0xff;
  data[p+1] = (t>>16)&0xff;
  data[p+2] = (t>>8)&0xff;
  data[p+3] = (t)&0xff;
}//setpixel


void
xRaw::loadFile(std::string fname)
{
  unsigned char * temp;   int width, height, bit;
  width = 0;    height = 0;    bit = 0;
 temp = stbi_load(fname.c_str(), &width, &height, &bit, STBI_rgb_alpha); 
  if (width == 0 || height == 0)  { printf("error: couldn't load image [%s] \n", fname.c_str()); return; }
  mw = width; mh = height;  init();
 memcpy(data, temp, mw*mh*4);
 stbi_image_free(temp);
}//loadfile

void 
xRaw::loadMem(int * mem, int size)
{
  unsigned char * temp;   int width, height, bit;
  width = 0;    height = 0;    bit = 0;
  temp = stbi_load_from_memory((stbi_uc*)mem, size, &width, &height, &bit, STBI_rgb_alpha); 
  if (width == 0 || height == 0)  { printf("error: couldn't load image  \n"); return; }
  mw = width; mh = height;  init();
  memcpy(data, temp, mw*mh*4);
  stbi_image_free(temp);
}//loadmem
