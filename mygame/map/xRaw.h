


#pragma once

#include <string>

#define XRAW_H


struct xRaw 
{
  unsigned char * data;
  int mw;
  int mh;
  int skin;

  xRaw(void);
  void clear(void);
  void init(void);
  void loadFile(std::string fname);
  void loadMem(int * mem, int size);

  int getPixel(int ax, int ay); //rgba
  int getPixelRgb(int ax, int ay); //rgb

  int getPixel32(int ax, int ay, int out); //rgba


  void setPixel(int ax, int ay, int t);
  void fillColor(int t);

   //fill all alpha value
  void setOpaque(void);

};//xraw



