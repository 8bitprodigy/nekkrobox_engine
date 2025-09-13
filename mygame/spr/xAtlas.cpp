

#pragma once

#include "../../gamex/stb/stb_image.h"

#include "xAtlas.h"

int atlas_border = 1;

//based on 
//http://www.blackpawn.com/texts/lightmaps/

xRectNode::xRectNode(void) 
  {  rx = 0;      ry = 0;      rw = 0;      rh = 0;
    img = 0;     childa = 0;      childb = 0;
  } //ctor

xRectNode::~xRectNode(void) 
{
  if (childa != 0) { delete childa; childa = 0; }
  if (childb != 0) { delete childb; childb = 0; }
}//dtor
  
xRectNode * 
xRectNode::insertRect(xRectImg * b)
{ 
  xRectNode * n; int dw, dh; int bw, bh; 
    //use bigger size than actual size of the image
    // so we got an 1 pixel border, needed for opengl (bilinear filter)
    bw = b->mw + (atlas_border*2);
    bh = b->mh + (atlas_border*2); 
    if (childa != 0)
    {  n = childa->insertRect(b);
        if (n == 0)
        {  n = childb->insertRect(b); }
        return n;    
    }
    else  {
        if (img != 0) { return 0; }        //already has image
        if (bw > rw || bh > rh)  { return 0; }    //doesn't fit
      
         if (bw == rw && bh == rh) //just right
         {
           img = b; 
           b->cx = rx + atlas_border;  
           b->cy = ry + atlas_border; 
           return this; 
         }//endif
         
      
         //split
         childa = new xRectNode();           
         childb = new xRectNode();
         
         dw = rw - bw;         
         dh = rh - bh;
         
         if (dw > dh)
         {   childa->rx = rx;  childa->ry = ry;  
             childa->rw = bw;  childa->rh = rh;
             childb->rx = rx + bw;  childb->ry = ry;
             childb->rw = rw-bw;    childb->rh = rh;
         }  else  {
             childa->rx = rx;   childa->ry = ry;
             childa->rw = rw;   childa->rh = bh;
             childb->rx = rx;   childb->ry = ry+bh;
             childb->rw = rw;   childb->rh = rh-bh;
         }//endif2
        return childa->insertRect(b);
    }//endif
}//insrect 
  
  




xRectImg::xRectImg(void)
{
 cx = 0; cy = 0;
 mw = 0; mh = 0;
 data = 0;
 sortCode = 0;
}//ctor

xRectImg::~xRectImg(void)
{
  clear();
}//dtor

void 
xRectImg::clear(void)
{
  if (data != 0) { delete data; }
}//clear

void 
xRectImg::init(void)
{ 
  clear();
  if (mw<1){mw=1;} if (mh<1){mh=1;}
  data = new int[mw*mh];
}//init

void 
xRectImg::initEmpty(void)
{
  init();
  memset(data, 0, mw*mh*4);
}//initempty


void 
xRectImg::drawImage(xRectImg * a, int ax, int ay)
{
  //skip if doesnt fit altogether
  if (ax<0||ay<0) { return; }
  if (ax+a->mw >= mw) { return; }
  if (ay+a->mh >= mh) { return; }

  int i; int yt; int at;
  for (i=0;i<a->mh;i+=1)
  {
    yt = (i+ay) * mw;
    at = i * a->mw;

    //only need to mul by 4 if we
    // are copying 4 chars
    memcpy(data+(yt)+ax, a->data+(at), a->mw*4);

  }//nexti

}//drawimage



void 
xRectImg::loadFile(std::string fname)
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
xRectImg::loadMem(int * mem, int size)
{
    unsigned char * temp;   int width, height, bit;
  width = 0;    height = 0;    bit = 0;
  temp = stbi_load_from_memory((stbi_uc*)mem, size, &width, &height, &bit, STBI_rgb_alpha); 
  if (width == 0 || height == 0)  { printf("error: couldn't load image  \n"); return; }
  mw = width; mh = height;  init();
  memcpy(data, temp, mw*mh*4);
  stbi_image_free(temp);
}//loadmem


