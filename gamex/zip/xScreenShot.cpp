#pragma warning (disable : 4786)
#pragma warning (disable : 4244) //int64 to uint
#pragma warning (disable : 4761) //integral size whatever



#define MINIZ_NO_TIME
#define MINIZ_HEADER_FILE_ONLY
#include "miniz.h"

#include <stdio.h>
#include <string>

#include "../xWin.h"



/*
static void writePng(std::string fname, char * dat, int w, int h )
{
  if (img->dat == 0) { return; }
  size_t size;
  void * buf;
  FILE * file;

 // img->endianSwap();
  buf = tdefl_write_image_to_png_file_in_memory(dat, w, h, 4, &size);
  //img->endianSwap();

    file = fopen(fname.c_str(), "wb");
    fwrite(buf, 1, size, file);
    fclose(file);
 
  mz_free(buf);
}//writepng
*/

std::string getNextScreenName(std::string fname)
{
  static std::string lastFname;
  static int lastCount = 0;
  int i;
  FILE * f;
  std::string ret;
  char buf[32];

  if (lastFname != fname)
  { lastFname = fname; lastCount = 0; }
  else { lastCount += 1; }

  //this seems excessive but fopen is actually fast
  for (i=lastCount;i<8096;i+=1)
  {
    sprintf(buf, "%04d", i);
    ret = fname + buf + ".png";
    f = fopen(ret.c_str(), "rb");
   // printf("fopen %s %d \n", ret.c_str(), f);
    if (f == 0) { return ret; }
    fclose(f);   
    lastCount = i;
  }//nexti

  return fname;
}//getnextfile

//todo -- make sure they are the same (power of 2 etc)
//#define SCR_MINIW 128
//#define SCR_MINIH 128
#define SCR_MINIW 256
#define SCR_MINIH 256
//change size and suddenly doesnt work.. argh

void quickResize(int w, int h, char * screenBuff, char * ret)
{
  //just copy over pixels without resize first?

  int i, k; int yt;
  int m; int s;
  int wt;
   
  float scx, scy;
   scx = float(w) / float(SCR_MINIW);
   scy = float(h) / float(SCR_MINIH);

   // printf("%0.2f %0.2f \n", scx, scy);
  for (i=0;i<SCR_MINIH;i+=1)
  {
    yt = i * (SCR_MINIW * 4);
    
    wt = i * (w * 4);
    wt = int(float(i)*scy) * (w*4);

    for (k=0;k<SCR_MINIW;k+=1)
    {
      m = k * 4;
      //s = (k*scx) * 4;
      s = int(float(k)*scx) * 4;
      ret[m+yt]   =  screenBuff[s+wt];
      ret[m+yt+1] =  screenBuff[s+wt+1];
      ret[m+yt+2] =  screenBuff[s+wt+2];
      ret[m+yt+3] = -1; 
    }//nextk
  }//nexti

}//screenbuff

//todo -- launch thread for saving after readpixels is done .. ?
void saveScreenShot(std::string fname, bool mini)
{
  int w, h;  size_t size;
  char * screenBuff;
  char * miniBuff;
  void * pngBuff;
  FILE * file;
  //std::string fname;

  //fname = "screen.png";

  w =  xwin::xwinGetCanvasWidth();
  h =  xwin::xwinGetCanvasHeight();
  screenBuff =  (char*) malloc(w*(h+2)*4);
    if (screenBuff == 0) { printf("Error: not enough memory to save screen \n"); return;  } 

      glReadPixels(0,0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, screenBuff);

     

       //flip vertically
       //last line is used as buffer for flipping on v
            int xw; xw = w * 4;
            int hw; hw = xw * (h+1);
            int ei; 
            int i;
            ei = h / 2;
            for (i=0;i<ei;i+=1)
            {
              memcpy(screenBuff+hw,         screenBuff+(i*xw),     xw);
              memcpy(screenBuff+(i*xw),     screenBuff+((h-i)*xw), xw);
              memcpy(screenBuff+((h-i)*xw), screenBuff+hw,         xw);
            }//nexti

      //fix invisible pixels
       ei = w *(h+2) * 4;
       for (i=0;i<ei;i+=4)
       { screenBuff[i+3] = -1;  }

      if (mini)
      {
        miniBuff = (char*) malloc(SCR_MINIW*SCR_MINIH*4);      
        quickResize(w,h, screenBuff+xw, miniBuff);
        pngBuff =  tdefl_write_image_to_png_file_in_memory(miniBuff, SCR_MINIW, SCR_MINIH, 4, &size);
        free(miniBuff); 
      }
      else 
      {
        pngBuff =  tdefl_write_image_to_png_file_in_memory(screenBuff+xw, w, h, 4, &size);
      }
  free(screenBuff);

    file = fopen(fname.c_str(), "wb");
      fwrite(pngBuff, 1, size, file);
    fclose(file);

  mz_free(pngBuff);

}//savescreen
