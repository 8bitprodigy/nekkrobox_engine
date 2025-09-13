

#pragma once

#include <string>

extern int atlas_border;

//todo -- bleed image
//but 0 alpha pixels
//to have value of neighbour pixels..?
//(so load uchar after all?)
//or just | 0x00FFffFF on pixels?

//todo -- replace with xraw?
struct xRectImg
{
  std::string name;
  int cx,cy;
  int mw,mh;
  int sortCode;
  int * data;

  xRectImg(void);
  ~xRectImg(void);
  void init(void);
  void clear(void);
  void loadFile(std::string fname);
  void loadMem(int * mem, int size);
  void initEmpty(void);
  void drawImage(xRectImg * a, int ax, int ay);
};//xRectImg


 class xRectNode
 {
  public:
    int rx, ry, rw, rh;
    xRectImg * img;
    xRectNode * childa;
    xRectNode * childb;
  public:
    xRectNode(void);
    ~xRectNode(void);
    
    xRectNode * insertRect(xRectImg * b);

 };//classend 


