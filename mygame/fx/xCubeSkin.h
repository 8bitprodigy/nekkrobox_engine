#pragma once

#include <string>
#include "../../gamex/oglExt.h"
#include "../../gamex/stb/stb_image.h"

//extern xZip wzip;
extern bool isDataExist(std::string fname);
extern std::string mapName;
extern std::string dataDir;

//todo -- clear on exit

struct xCubeSkin
{
 public:
  unsigned int handle;

public: 
  xCubeSkin(void);
  void clear(void); 
  
  void loadCubeSkin(std::string baseName);
  
};//xcubeskin

xCubeSkin::xCubeSkin(void)
{ handle = 0; }

void 
xCubeSkin::clear(void)
{
 if (handle != 0) { glDeleteTextures(1, &handle); handle = 0;  }
}//clear

extern void buildCubeMipMap(int target, int w, int h, unsigned char * skindata);

void 
xCubeSkin::loadCubeSkin(std::string baseName)
{
  clear();
 
 //todo -- parameter
  bool clamp; 
  clamp = false;
  
  //todo -- mipmap?

  glGenTextures(1, &handle);
  glBindTexture(GL_TEXTURE_CUBE_MAP, handle);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    //glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR );
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, clamp ? GL_CLAMP_TO_EDGE : GL_REPEAT); 
  
    /*
      GL_TEXTURE_CUBE_MAP_POSITIVE_X	Right
      GL_TEXTURE_CUBE_MAP_NEGATIVE_X	Left
      GL_TEXTURE_CUBE_MAP_POSITIVE_Y	Top
      GL_TEXTURE_CUBE_MAP_NEGATIVE_Y	Bottom
      GL_TEXTURE_CUBE_MAP_POSITIVE_Z	Back
      GL_TEXTURE_CUBE_MAP_NEGATIVE_Z	Front
    */

  int i; 
  void * data; int size;
  std::string fname;
  unsigned char * temp; 
  int width, height, bit;


  //todo more dirs
    fname = dataDir+"cube/"+baseName+"_rt.png";
    if (isDataExist(fname) == false) { printf("cannot load cube skin %s \n", baseName.c_str()); return; }   

   baseName = dataDir+"cube/"+baseName;
  
  std::string vecName[6];
    /*
    vecName[0] = baseName + "_rt";
    vecName[1] = baseName + "_lt";
    vecName[2] = baseName + "_up";
    vecName[3] = baseName + "_dn";
    vecName[4] = baseName + "_bk";
    vecName[5] = baseName + "_ft";
    */

    vecName[1] = baseName + "_rt";
    vecName[0] = baseName + "_lt";
    vecName[2] = baseName + "_up";
    vecName[3] = baseName + "_dn";
    vecName[4] = baseName + "_bk";
    vecName[5] = baseName + "_ft";


  for (i=0;i<6;i+=1)
  { vecName[i] += ".png"; }
  
  for (i=0;i<6;i+=1)
  {
    width = 0;  height = 0;  bit = 0;

     fname = vecName[i];
     data = wzip.getData(fname, &size);
       if (data == 0)  { temp = stbi_load(fname.c_str(), &width, &height, &bit, STBI_rgb_alpha); 
         if (width == 0 || height == 0)  { printf("error: couldn't load image [%s] \n", fname.c_str()); return; }
       }
       else { temp = stbi_load_from_memory((stbi_uc*)data, size, &width, &height, &bit, STBI_rgb_alpha);  }

          glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X+i, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, temp);   

          buildCubeMipMap(GL_TEXTURE_CUBE_MAP_POSITIVE_X+i,width,height, temp);



      if (data != 0) { free(data);  }
      stbi_image_free(temp);
  }//nexti
  
  
}//loadcube

///using the old method for cubemaps (no smoothing) -- but its ok
void buildCubeMipMap(int target, int w, int h, unsigned char * skindata)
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

    
    glTexImage2D(target, m, GL_RGBA, wk, hk, 0, GL_RGBA, GL_UNSIGNED_BYTE, buff);

  }//wend

  glTexParameteri(target, GL_TEXTURE_MAX_LEVEL, m);
  
  delete [] buff;
}//buildmipmap