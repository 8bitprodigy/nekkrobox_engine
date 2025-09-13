

#pragma once

#include "xAtlas.h"

#define MAXATLASIMG 2048
xRectImg * vecAtlasImg[MAXATLASIMG];

static xRectImg * tempVec[MAXATLASIMG];

static int bucket[256];

static void radixSortAtlas(xRectImg ** vec, int num)
  {
    int i;    int shift;    shift = 0;
    while (shift < 32)
    {      
      memset(bucket, 0, 1024);
      for (i = 0; i < num; i++) { bucket[(vec[i]->sortCode >> shift) & 0xFF]++; }
      for (i = 1; i < 256; i++) {  bucket[i] += bucket[i - 1];  }     
      for (i = num - 1; i >= 0; i--)   { tempVec[--bucket[(vec[i]->sortCode >> shift) & 0xFF]] = vec[i];   }
      for (i = 0; i < num; i++) {  vec[i] = tempVec[i]; }
      shift +=  8;     
    }//wend
  }//radixsort 
  

void sortAtlasImage(int num)
{
  int i;
  for (i=0;i<num;i+=1)
  {
    vecAtlasImg[i]->sortCode = 
      0x00FFffFF - ( vecAtlasImg[i]->mw + vecAtlasImg[i]->mh );
  }//nexti

  radixSortAtlas(vecAtlasImg, num);

}//sortimage
//todo -- this seems fast enough
//maybe just hack the xrectimg 
//to be loaded from zip ..?

//todo -- warning if the atlas is beyond 1024x1024 size

void loadAtlas(std::string dirName, int mip, int maxsize)
{
  xRectImg * a; xRectImg * bigImg;
  xRectNode * root;
  DIR * dir; struct dirent *ent;
  std::string fname; int i; int num;
  std::string str;

 //load all images in dir
  dir = opendir (dirName.c_str());
  if (dir == 0) {	printf("Couldn't open directory [%s] \n)", dirName.c_str()); }
  if (dir != 0)
  {
    i = 0;
    while ((ent = readdir(dir)) != NULL)
    {
      fname = ent->d_name;
      if (fname.find(".png") == std::string::npos ) { continue; }
      fname = dirName;		  fname.append("/");		  fname.append( ent->d_name );

//      setVecSkin(2048+i, loadSkin(fname,true, -1));
      str = ent->d_name;
      str = str.substr(0,str.size()-4); //remove png

      a = new xRectImg();
      a->loadFile(fname);
      a->name = str;
      vecAtlasImg[i] = a; 

      i+=1;
      if (i>=MAXATLASIMG) { break; }
    }//wend
  }//endif

  int mw, mh;
  mw = 1024;
  mh = 1024;

  mw=mh=maxsize;

//put them in the tree
  root = new xRectNode();
  root->rw = mw;
  root->rh = mh;


  num = i;
  sortAtlasImage(num);
  for (i=0;i<num;i+=1)
  {
    a = vecAtlasImg[i];
    //printf("[%s] [%d][%d] [%d][%d] \n",a->name.c_str(), a->cx,a->cy,a->mw,a->mh);
    root->insertRect(a);
  }//nexti

//copy images into atlas image
  bigImg = new xRectImg();
  bigImg->mw = mw;
  bigImg->mh = mh;
  bigImg->initEmpty();

  for (i=0;i<num;i+=1)
  {
    a = vecAtlasImg[i];
    bigImg->drawImage(a, a->cx, a->cy);
    if (a->cx+a->mw > maxsize || a->cy+a->mh>maxsize)
    { printf("warning: atlas out of space %d i\n",i); }
  }//nexto


  xSprite * xs;
  float iw; float ih;
  iw = 1.0f / float(mw);
  ih = 1.0f / float(mh);

  setVecSkin(sprit, makeSkin((unsigned char *)bigImg->data, bigImg->mw, bigImg->mh,true, mip)  ); 
  for (i=0;i<num;i+=1)
  {
    a = vecAtlasImg[i];
    xs = makeSpr(a->name);
     xs->name = a->name;
     xs->skin = sprit;
     xs->offx = 0.0f;
     xs->offy = 0.0f;
     xs->w = a->mw;
     xs->h = a->mh;
     xs->ow = a->mw;
     xs->oh = a->mh;
     xs->u0 = float(a->cx) * iw;
     xs->v0 = float(a->cy) * ih;
     xs->u1 = float(a->cx + a->mw) * iw;
     xs->v1 = float(a->cy + a->mh) * ih; 
  }//nexti


  sprit += 1;

  //debug
  //savePng((unsigned char *) bigImg->data, bigImg->mw, bigImg->mh, "test.png");

  //free up mem
  for (i=0;i<num;i+=1)
  {
    a = vecAtlasImg[i];
    delete a;
  }//nexti

  delete root;
  delete bigImg;


  printf("loaded sprites [%s] [%d] \n", dirName.c_str(), i);
}//loadatlas
