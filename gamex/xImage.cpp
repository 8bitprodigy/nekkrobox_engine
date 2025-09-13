#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)

#pragma warning (disable : 4305)

#include "../gamex/stb/stb_image.h"

#include "xImage.h"


  xImage::xImage(void)
    { data = 0; mw = 0; mh = 0; }
  
xImage::~xImage(void) { clear(); }
 
 void 
 xImage::clear(void) { if (data!=0){delete [] data;}data=0; }
   
   unsigned int 
   xImage::getPixel32(int ax, int ay, unsigned int c)
    { if (data == 0) { return c; }
      if (ax < 0) { return c; } if (ay < 0) { return c; }
      if (ax>=mw) { return c; } if (ay >=mh){ return c; }
      return data[ax+(ay*mw)];
    }//getpixel32

   
  void
  xImage::initEmpty(int w, int h)
  {
    clear();
     mw = w; mh = h;
     data = new unsigned int[mw*mh];
     memset(data, 0xFF, mw*mh*4);
  }//initempty



/*
    unsigned int 
    xImage::getLmap32(float u, float v)
   {   return getPixel32((int)(u*mw),(int)(v*mh));  }

*/

    void 
    xImage::loadMem(int * mem, int size)
    {
     
      unsigned char * temp; 
      int width, height, bit;

      clear(); 
       width = 0;    height = 0;    bit = 0;

      temp = stbi_load_from_memory((stbi_uc*)mem, size, &width, &height, &bit, STBI_rgb_alpha); 

      if (width == 0 || height == 0)  { printf("error: couldn't load image from memory \n"); return; }

         mw = width; mh = height;
        data = new unsigned int[mw*mh];

        //new -- fix order of bytes to be in flash order
        int i; int num; num=mw*mh*4; unsigned char t, w;
        for (i=0;i<num;i+=4)
        {
          t = temp[i+0];
          w = temp[i+2];
           temp[i+0] = w;
           temp[i+2] = t;      
           temp[i+3] = 0; //also set alpha to 0
        }//nexti
        memcpy(data, temp, mw*mh*4);
      stbi_image_free(temp);
    }//loadmem



    
    void
    xImage::loadFile(std::string fname)
    {
 
      unsigned char * temp; 
      int width, height, bit;
      
      clear(); 
       width = 0;    height = 0;    bit = 0;

      temp = stbi_load(fname.c_str(), &width, &height, &bit, STBI_rgb_alpha); 

      if (width == 0 || height == 0)  { printf("error: couldn't load image [%s] \n", fname.c_str()); return; }
   
      mw = width; mh = height;
        data = new unsigned int[mw*mh];

        //new -- fix order of bytes to be in flash order
        int i; int num; num=mw*mh*4; unsigned char t, w;
        for (i=0;i<num;i+=4)
        {
          t = temp[i+0];
          w = temp[i+2];
           temp[i+0] = w;
           temp[i+2] = t;      
           temp[i+3] = 0; //also set alpha to 0
        }//nexti


        memcpy(data, temp, mw*mh*4);


   
      stbi_image_free(temp);
    }//loadfile