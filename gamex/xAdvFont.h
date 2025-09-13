#pragma once

#include <string>
#include <cstdlib>

extern std::string makeStr(const char * str, ...);

#define XADVFONT_H

#define MAX_XCHAR 256

class xChar
{
public:
    int valid;  //is actually a character or just empty def
    float u0, v0, u1, v1; //texcoord
    float width, height; //image size
    float addx; //add to position
    float ox, oy; //offset
    
public:
  xChar(void);

};//xchar

namespace pugi { class xml_document; }


class xAdvFont
{
public:
    std::string skinName; 
    xChar vecChar[MAX_XCHAR];    
    float chwidth;    float chheight;    float fontsize;
    float ascent;    float descent;    float linegap;
    //unsigned int handle; //gl texture handle
    int alignMode; //0 left   1 center
    float xaspect; 
    float spacew;
    float boxw;

    int skinid;

    bool skipDraw;
public:
    xAdvFont(void);
    ~xAdvFont(void);
    void clear(void);

public:
    //xfnt files
    void loadFile(std::string fname);
    void loadMem(pugi::xml_document * xm);

    void initAnsi(int imgw, int imgh, int cw, int ch, int ftsize = 8, int firstch = 0, bool mirv=true, int addsize=-1);

    void initAnsi2(int imgw, int imgh, int cw, int ch, int ftsize = 8, int firstch = 0, int addx=8);

    
    //use this to write text (works like printf)
    //e.g. printStr(16, 0,0, "Hello %s !", name.c_str() );
    //size: characters will be drawn in this size regardless of fontsize
   // void printStr(float size, float cx, float cy, const char* str, ...);

    void writeStr(float cx, float cy, std::string str, float size=8.0f, int maxchar=-1);

    void writeStr2(float cx, float cy, std::string str, float scale=1.0f, int maxchar=-1);

    //todo -- setmesh (set an xMdx3 model data to the string mesh)   
  
    void writeStrXZ(float cx, float cy, std::string str, float size=8.0f, int maxchar=-1);

    void writeStr2XZ(float cx, float cz, std::string str, float scale=1.0f, int maxchar=-1);
    
public:
   //used for align
   float getWidth(std::string &str, float scale=1.0f);

   //(prviously) used for textfield (prototypes)
 //  float getXcoordFromCharPos(std::string &str, int pos, float scale = 1.0f);
 //  int getCharPos(std::string &str, float xcoord, float scale=1.0f, unsigned char * ch = 0, float * endx = 0);
 

   void drawChar(char c, float cx, float cy, float cw, float ch);
   float getCharAddx(char c, float cw);

};//xAdvFont


