#pragma once

#include <string>

//a mini version of the ximage class 
//only used to get color from the lightmap image

#define XIMAGE_H


class xImage 
{
public:
  unsigned int * data;
  int mw, mh;
public:
    xImage(void);
    ~xImage(void);
    
   void clear(void);
  
   void initEmpty(int w, int h);

   //c -- color to return if ax ay  is outside
   unsigned int getPixel32(int ax, int ay , unsigned int c = 0);
 
   //  unsigned int getLmap32(float u, float v);


   void loadFile(std::string fname);
   void loadMem(int * mem, int size);
};//classend


/*
int 
xImage::loadImage(std::string fname, void * mem, int memsize)
  {
    unsigned char * temp;
    int width, height, bit;

    width = 0;
    height = 0;
    bit = 0;

    clear();

    if (memsize > 0)
    {  temp = stbi_load_from_memory((stbi_uc*)mem, memsize,&width, &height, &bit, 0); }
    else 
    {  temp = stbi_load(fname.c_str(), &width, &height, &bit, 0); }

   
    if (width == 0 || height == 0)
    { 
      printf("xImage: cannot load image [%s]  \n",fname.c_str());
      return -1;
    }
  
    printf("xImage [%s] w:%d h:%d bpp:%d \n", fname.c_str(), width, height, bit );


    //ok, this one is for RGB png
    int k, i, yt;
    int n, k3;
    mw = width;
    mh = height;
    dat = new unsigned int[mw*mh];

    if (bit == 3)
    {
      for (i = 0; i < mh; i++)
      {
        yt = i * mw;
        n = yt*3;
        for (k = 0; k < mw; k++)
        {    
          k3 = k*3;
          dat[yt+k] = (temp[n+k3]<<24) + (temp[n+k3+1]<<16) + (temp[n+k3+2]<<8) + 0x000000FF; 
        }//nextk
      }//nexti
    }
    else if (bit == 4)
    {
      memcpy(dat, temp, mw*mh*4);
      endianSwap();
    }//endif
    
 
    stbi_image_free(temp);
    return 0;
  }//loadimage
  */
/*
unsigned int 
xImage::getPixel32(int x, int y)
  {
    if (dat == 0) { return 0; }
    if (x < 0) { return 0; } if (y < 0) { return 0; }
    if (x>=mw) { return 0; } if (y >=mh){ return 0; }
    return dat[x+(y*mw)];
  }//setpixel
  */
/*
   v = 1.0f - v;
      c = lightImage.getPixel32((int)(u*lightImage.mw), (int)(v*lightImage.mh));
     // printf("lmap color %0.2f %0.2f 0x%08x \n",u,v, c);
        vc->x = (float)((c >> 24) & 0xFF) / 255.0f;
        vc->y = (float)((c >> 16) & 0xFF) / 255.0f;
        vc->z = (float)((c >> 8) & 0xFF) / 255.0f;
*/



