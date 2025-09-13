
#pragma warning (disable : 4786) //std map vc6
#pragma warning (disable : 4996) //_vsnsprintf is unsafe or deprecated or something

#include "xAdvFont.h"
#include "xGLCommon.h"

#include "pugixml/pugixml.hpp"



std::string makeStr(const char * str, ...)
{
  static char buffer[1024];
  va_list params;
  va_start(params, str);
    _vsnprintf(buffer, sizeof(buffer), str, params);
  va_end(params);

  return buffer;
}//makestr



xChar::xChar(void) 
  {
        valid = 0;     addx = 0.0f;
        u0 = 0.0f;        v0 = 0.0f;
        u1 = 0.0f;        v1 = 0.0f;
        width = 0.0f;     height = 0.0f;
        ox = 0.0f; oy = 0.0f;
        
      
  }//ctor 


xAdvFont::xAdvFont(void)
 { 
   chwidth = 16.0f;
   chheight = 16.0f; 
   fontsize = 1.0f;

   ascent = 0.0f;
   descent = 0.0f;
   linegap = 0.0f;    
   
     alignMode = 0;
     xaspect = 1.0f;
     boxw = 640.0f;

     skinid = 0;

     skipDraw = false;
 }//ctor


xAdvFont::~xAdvFont(void) { clear(); }


void 
xAdvFont::clear(void)
    {
        int i;
        for (i = 0; i < MAX_XCHAR; i+=1)
        {  vecChar[i].valid = 0;     }
    }//clear


void 
xAdvFont::initAnsi(int imgw, int imgh, int cw, int ch, int ftsize, int firstch, bool mirv, int addsize)
{ 
  clear();
  
  chwidth = (float) cw;  chheight = (float) ch;
  fontsize = (float) ftsize;
  ascent = (float) ch;  descent = 0;  linegap = 0.0f;
  if (addsize <=0){addsize = cw;}

  xChar * a;
  float imgWidth;  float imgHeight;   float x, y;
  int i, k, yt;  int c;  int nw;  int nh;

  imgWidth = (float) imgw;  imgHeight = (float) imgh;
  nw = imgw / cw;  nh = imgh / ch;

  spacew = (float) addsize;

  for (i = 0; i < nh; i+=1) 
  { yt = i * nw;
    for (k  = 0; k < nw; k+=1)
    {
      c = yt + k + firstch;
      if (c <= 0 || c>= MAX_XCHAR) { break; }

       a = &vecChar[c];
       
       a->valid = 1;
       a->width = (float) cw;       a->height = (float) ch;
       
       a->addx = (float) addsize;
       a->ox = 0.0f;    a->oy = (float) (0 - ch);

       x = (float) (k * cw);       y = (float) (i * ch);

       a->u0 = x / imgWidth;       a->v0 = y / imgHeight;
       a->u1 = (x+(float)cw) / imgWidth;       a->v1 = (y+(float)ch) / imgHeight;
      
       if (mirv) {a->v0 = 1 - a->v0;       a->v1 = 1 - a->v1; }

    }//nextk
  }//nexti

}//initansi



void 
xAdvFont::initAnsi2(int imgw, int imgh, int cw, int ch, int ftsize, int firstch, int addx)
{ 
  clear();
  
  chwidth = (float) cw;  chheight = (float) ch;
  fontsize = (float) ftsize;
  ascent = (float) ch;  descent = 0;  linegap = 0.0f;

  xChar * a;
  float imgWidth;  float imgHeight;   float x, y;
  int i, k, yt;  int c;  int nw;  int nh;

  float skinSize; skinSize=256.0f;

  imgWidth = (float) imgw;  imgHeight = (float) imgh;
  nw = imgw / cw;  nh = imgh / ch;

  spacew = (float) addx;

  for (i = 0; i < nh; i+=1) 
  { yt = i * nw;
    for (k  = 0; k < nw; k+=1)
    {
      c = yt + k + firstch;
      if (c <= 0 || c>= MAX_XCHAR) { break; }

       a = &vecChar[c];
       
       a->valid = 1;
       a->width = (float) cw;       a->height = (float) ch;
       
       a->addx = (float) addx;
       //a->height=addx;

       a->ox = 0.0f;    a->oy = (float) (0 - ch);

       x = (float) (k * cw);       y = (float) (i * ch);

       //todo skinwidht skinheight?
       a->u0 = x / skinSize;     a->v0 = y / skinSize;
       a->u1 = (x+(float)cw) / skinSize;      a->v1 = (y+(float)ch) / skinSize;
       a->v0 = 1 - a->v0;       a->v1 = 1 - a->v1;

    }//nextk
  }//nexti

}//initansi2

void 
xAdvFont::loadFile(std::string fname)
{
 pugi::xml_document xm;
 if  (!(xm.load_file(fname.c_str(), 0) ))  { printf("xAdvFont:Error -- couldn't find chardef file %s \n", fname.c_str());  return; } //exit? quit? throw?
 
 loadMem(&xm);
 
}//loadfile

void 
xAdvFont::loadMem(pugi::xml_document * xm)
{
        float imgWidth;        float imgHeight;   
        float x;        float y;        float w;        float h;
        float ox;       float oy;
        int c;        xChar * a;        float addx;  
        pugi::xml_node root;
        pugi::xml_node k;

         clear();

         root = xm->child("xfont");

         skinName = root.attribute("image").value(); 
         imgWidth =  root.attribute("w").as_float();
         imgHeight = root.attribute("h").as_float();
      
         ascent = root.attribute("ascent").as_float();
         descent = root.attribute("descent").as_float();
         linegap = root.attribute("linegap").as_float();

         fontsize = root.attribute("size").as_float();
      
         chwidth = fontsize  /2;
         chheight =  fontsize  /2;
 
           for (k = root.child("char"); k; k = k.next_sibling("char"))
           {
               c = k.attribute("c").as_int(); //image name is used as number in this case
               x = k.attribute("x").as_float();     y = k.attribute("y").as_float();
               w = k.attribute("w").as_float();      h = k.attribute("h").as_float();
               ox =  k.attribute("ox").as_float();    oy =  k.attribute("oy").as_float();

               addx = k.attribute("addx").as_float();

               if (c <= 0 || c>= MAX_XCHAR) {continue;}

               a = &vecChar[c];
               
               a->valid = 1;
               a->width = w;
               a->height = h;
               a->u0 = (x) / imgWidth;    a->v0 = (y) / imgHeight;
               a->u1 = (x+w) / imgWidth;     a->v1 = (y+h) / imgHeight;

              // a->v0 = (1.0f - a->v0) - (1.0f/imgHeight)*0.5f;   a->v1 = (1.0f - a->v1) - (1.0f/imgHeight)*0.5f;
               //a->v0 = (1.0f - a->v0);   a->v1 = (1.0f - a->v1);

               a->addx = addx;    a->ox = ox;      a->oy = oy;

               if (c == 32) { spacew = addx; }
               // a->addy = addy;
           }//nextk

    }//loadmem







//todo -- option to  align to middle
/*
//todo -- just std::string and let other part handle the multiparam
void
xAdvFont::printStr(float size, float cx, float cy, const char* str, ...)
{
  if (size == 0.0f) { return; }
  static char buffer[1024];

  va_list params;
  va_start(params, str);
    _vsnprintf(buffer, sizeof(buffer), str, params);
  va_end(params);

   size = size / fontsize;

   writeStr(cx, cy, buffer, size);
  



 // glRasterPos2f(x, y);  char* c = buffer;
 // while(*c)  {    glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);    c++; }

}//print
*/

 void 
 xAdvFont::writeStr(float cx, float cy, std::string str, float size, int maxchar)
 {
    writeStr2(cx, cy, str, size/fontsize, maxchar);
 }//writestr

//todo -- this is the unoptimised debug version -- 
//the real one should just dump the contents in an array
//and thats it
  void
  xAdvFont::writeStr2(float cx, float cy, std::string str, float scale, int maxchar)
    {
        float dx;       float dy;
        float ax;       float ay;        float aw;        float ah;
        unsigned char c;        int i;    int num;
        float addy;        xChar * a;
        float xscale, yscale;
        float x2;

        if (skipDraw) { return; }

        x2 = cx + boxw;

        xscale = scale; yscale = scale;
        //xscale = scale/1.78;
        xscale = scale*xaspect;

        if (alignMode == 1) { cx -= getWidth(str, xscale) * 0.5f;}
        else if (alignMode == 2) { cx -= getWidth(str, xscale); }

        addy = (ascent - descent + linegap) * yscale;
        dx = cx;      dy = cy + addy;
        num = (int) str.size();
        if (maxchar >= 0 && num > maxchar) { num = maxchar; }
  
        for (i = 0; i < num; i+=1)
        {
           c = str[i];  
           a = &vecChar[c];

           if (c == '\n') { dx = cx; dy += addy; continue;}   //end of line
           if (c == 32) //space
           { 
             dx += (spacew)*xscale; 
             int k; float kx;
             kx = dx;
             for (k=i+1;k<num;k+=1)
             {
               c = str[k]; if (c == 32) { break; }
               kx += a->addx * xscale;
               if (kx >= x2) { dx = cx; dy += addy; break; } 
             }//nextk           
            continue; 
           }//endif2 
   
           if (a->valid <= 0) { dx += spacew*xscale;  continue; }  //invalid character is replaced with space


           ax = dx + (a->ox*xscale);           ay = dy + (a->oy*yscale); 
           aw = a->width*xscale;           ah = a->height*yscale;
             
            glBegin(GL_TRIANGLES); //for immediate mode its better to have lot of glbegins
             glTexCoord2f(a->u0, a->v1);             glVertex2f(ax, ay+ah);
             glTexCoord2f(a->u1, a->v1);             glVertex2f(ax+aw, ay+ah);
             glTexCoord2f(a->u0, a->v0);             glVertex2f(ax, ay);
             
             glTexCoord2f(a->u0, a->v0);             glVertex2f(ax, ay);             
             glTexCoord2f(a->u1, a->v1);             glVertex2f(ax+aw, ay+ah);             
             glTexCoord2f(a->u1, a->v0);             glVertex2f(ax+aw, ay);
           glEnd();
           
           //todo -- use triangle strip
           
           dx += a->addx *xscale;
           if (dx >= x2) { dx = cx; dy += addy; continue; } 
           
        }//nexti

   

    }//writestr
    
    
float 
xAdvFont::getCharAddx(char c, float cw)
{
  xChar * a;
  a = &vecChar[c];
  
  float t;
  t = cw / fontsize;


  return a->addx * t;
}//getaddx
   
void 
xAdvFont::drawChar(char c, float cx, float cy, float cw, float ch)
{
  xChar * a;
  a = &vecChar[c];

  if (cw < 0.01f) { cw = 0.01f; }
  if (ch < 0.01f) { ch = 0.01f; }

  float t; float yt;
  t = cw / fontsize;
  yt = ch / fontsize;
  //printf("drawchar  cw %0.2f chwidth %0.2f t %0.2f \n", cw, chwidth, t);

   if (c == '\n') {  return; }   //end of line
   if (c == 32) { return; } //space

   if (a->valid == 0) { return; }

   float ax, ay;
   float aw, ah;
   aw = a->width * t;
   ah = a->height * yt;
   ax = cx + (a->ox * t);          
   ay = cy + (a->oy * yt); 

   glBegin(GL_TRIANGLE_STRIP);
     glTexCoord2f(a->u0, a->v0);             glVertex2f(ax,    ay);
     glTexCoord2f(a->u0, a->v1);             glVertex2f(ax,    ay+ah);
     glTexCoord2f(a->u1, a->v0);             glVertex2f(ax+aw, ay);
     glTexCoord2f(a->u1, a->v1);             glVertex2f(ax+aw, ay+ah);
     
   glEnd();

/*
     glBegin(GL_TRIANGLES);
       glTexCoord2f(a->u0, a->v1);             glVertex3f(cx,    0, cy+ch);
       glTexCoord2f(a->u1, a->v1);             glVertex3f(cx+cw, 0, cy+ch);
       glTexCoord2f(a->u0, a->v0);             glVertex3f(cx,    0, cy);
       
       glTexCoord2f(a->u0, a->v0);             glVertex3f(cx,    0, cy);             
       glTexCoord2f(a->u1, a->v1);             glVertex3f(cx+cw, 0, cy+ch);             
       glTexCoord2f(a->u1, a->v0);             glVertex3f(cx+cw, 0, cy);
     glEnd();
     */
}//drawchar


   void 
   xAdvFont::writeStrXZ(float cx, float cy, std::string str, float size, int maxchar)
   {
      writeStr2XZ(cx, cy, str, size/fontsize, maxchar);
   }//writestr

   void
  xAdvFont::writeStr2XZ(float cx, float cz, std::string str, float scale, int maxchar)
    {
        float dx;       float dy;
        float ax;       float ay;        float aw;        float ah;
        unsigned char c;        int i;    int num;
        float addy;        xChar * a;
        float xscale, yscale;
        float x2;

        if (skipDraw) { return; }

        x2 = cx + boxw;

        xscale = scale; yscale = scale;
        //xscale = scale/1.78;
        xscale = scale*xaspect;

        if (alignMode == 1) { cx -= getWidth(str, xscale) * 0.5f;}
        else if (alignMode == 2) { cx -= getWidth(str, xscale); }

        addy = (ascent - descent + linegap) * yscale;
        dx = cx;      dy = cz + addy;
        num = (int) str.size();
        if (maxchar >= 0 && num > maxchar) { num = maxchar; }
  
        for (i = 0; i < num; i+=1)
        {
           c = str[i];  
           a = &vecChar[c];

           if (c == '\n') { dx = cx; dy += addy; continue;}   //end of line
           if (c == 32) //space
           { 
             dx += (spacew)*xscale; 
             int k; float kx;
             kx = dx;
             for (k=i+1;k<num;k+=1)
             {
               c = str[k]; if (c == 32) { break; }
               kx += a->addx * xscale;
               if (kx >= x2) { dx = cx; dy += addy; break; } 
             }//nextk           
            continue; 
           }//endif2 
   
           if (a->valid <= 0) { dx += spacew*xscale;  continue; }  //invalid character is replaced with space


           ax = dx + (a->ox*xscale);           ay = dy + (a->oy*yscale); 
           aw = a->width*xscale;           ah = a->height*yscale;
             
            glBegin(GL_TRIANGLES); //for immediate mode its better to have lot of glbegins
             glTexCoord2f(a->u0, a->v1);             glVertex3f(ax, 0,ay+ah);
             glTexCoord2f(a->u1, a->v1);             glVertex3f(ax+aw,0, ay+ah);
             glTexCoord2f(a->u0, a->v0);             glVertex3f(ax,0, ay);
             
             glTexCoord2f(a->u0, a->v0);             glVertex3f(ax, 0,ay);             
             glTexCoord2f(a->u1, a->v1);             glVertex3f(ax+aw,0, ay+ah);             
             glTexCoord2f(a->u1, a->v0);             glVertex3f(ax+aw,0, ay);
           glEnd();
           
           //todo -- use triangle strip
           
           dx += a->addx *xscale;
           if (dx >= x2) { dx = cx; dy += addy; continue; } 
           
        }//nexti

   

    }//writestrXZ
    

/*
float 
xAdvFont::getXcoordFromCharPos(std::string &str, int pos, float scale)
{
  float dx; 
  unsigned char c;
  int i; int num;
  xChar * a;
  

  num = (int) str.size();

  if (num > pos) { num = pos; }
  if (num <= 0) { return 0; }


  for (i = 0; i < num; i++)
  {
     c = str[i];
     if (c == '\n') { return -1; }   //end of line -- treated as not found
     if (c == 32) { dx += (chwidth)*scale; continue; } //space
   
     a = &vecChar[c];
     if (a->valid <= 0) { dx += chwidth*scale;  continue; }  //invalid character is replaced with space

     dx += a->addx *scale;
  }//nexti
  if (i >= (int) str.size()) { dx -= a->addx; dx += (chwidth / 2); }
  return dx;
}//getxfromcharpos
*/


//todo -- getting it in 2D would need to test aabb for all chars.. i guess?
/*
int
xAdvFont::getCharPos(std::string &str, float xcoord, float scale, unsigned char * ch, float * endx)
{
  float dx;  unsigned char c;  int i; int num;  xChar * a;
 
  num = (int) str.size();

  for (i = 0; i < num; i++)
  {
     c = str[i];
     if (c == '\n') { return -1; }   //end of line -- treated as not found
     if (c == 32) { dx += (chwidth/2)*scale; continue; } //space
   
     a = &vecChar[c];
     if (a->valid <= 0) { dx += chwidth*scale;  continue; }  //invalid character is replaced with space

     dx += a->addx *scale;

          if (dx > xcoord)
          {
            if (ch != 0) { (*ch) = c;}
            if (endx != 0) { (*endx) = dx - a->addx * scale; }
            return i; 
    
          }//endif

  }//nexti

   if (ch != 0) { (*ch) = 0;}
   if (endx != 0) { if (i == 0) {*endx = 0; } else { (*endx) = dx - a->addx * scale + (chwidth / 2); } }
  return -1;
}//getcharno
*/



    
float    
xAdvFont::getWidth(std::string &str, float scale)
    {
        float dx;       float dy;        unsigned char c;
        int i;    int num;        float addy;        float ret;
        xChar * a;

        addy = (ascent - descent + linegap) * scale;

        dx = 0;        dy = 0 + addy;

        num = (int) str.size();

        ret = 0;
  
        for (i = 0; i < num; i+=1)
        {
           c = str[i];
           if (c == '\n') { dx = 0; dy += addy; continue;}   //end of line
           if (c == 32) { dx += (spacew)*scale;   if (ret < dx) { ret = dx; } continue; } //space
         
           a = &vecChar[c];
           if (a->valid <= 0) { dx += spacew*scale;    if (ret < dx) { ret = dx; } continue; }  //invalid character is replaced with space

           dx += a->addx * scale;
           if (ret < dx) { ret = dx; }
        }//nexti

        return ret;
    }//getrect

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    