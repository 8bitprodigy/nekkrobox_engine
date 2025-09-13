/*
#pragma warning (disable : 4786)
#pragma warning (disable : 4244)
*/
#pragma warning (disable : 4996) //deprecated

#include <math.h>
#include <map>

#include "../../gamex/pugixml/pugixml.hpp"

#include "../../gamex/xSkin.h"
#include "../../gamex/xDraw.h"


#include "xSprite.h"



//note -- defined in mygame.cpp for now
extern unsigned int loadSkin(std::string fname, bool clamp = true, int mip = 1);
extern void loadXml(pugi::xml_document * doc, std::string fname);





typedef std::map  <std::string, xSprite *> tdMapSpr;
static tdMapSpr mapSpr;
static xSprite vecSpr[MAXSPR];
static int spr_it = 0; 


static xSprite notFound; //dont return 0
xSprite::xSprite(void)
{ skin=0;u0=0;v0=0;u1=1;v1=1; w=32;h=32;offx=0;offy=0;ow=32;oh=32; }


xSprite * getSpr(std::string wname)
{ xSprite * a; a = mapSpr[wname]; return a == 0 ? &notFound : a; }

xSprite * getSprNull(std::string wname)
{ xSprite * a; a = mapSpr[wname]; return a; }

xSprite * getSprite(std::string wname)
{ xSprite * a; a = mapSpr[wname]; return a == 0 ? &notFound : a; }

//{ return mapSpr[wname]; }

extern void setVecSkin(int id, int handle);

//add xms 
void addSprite(std::string fname, std::string skinname, int skinid, int filter)
{

  pugi::xml_document xms;
  pugi::xml_node tex;
  pugi::xml_node img;
  float imgw, imgh;
  float ax,ay,aw,ah;
  float ox,oy;
  float ow,oh;
  xSprite * a;
  std::string wname;

  loadXml(&xms, fname);

  tex = xms.child("texture");	 if (tex.empty() ) { printf("Invalid xms [%s] \n", fname); return; } 
  
  imgw = (float) tex.attribute("width").as_float(128.0f);
  imgh = (float) tex.attribute("height").as_float(128.0f);

   setVecSkin(skinid, loadSkin(skinname, true, filter) );

  for (img = tex.child("image"); img; img = img.next_sibling("image")) 
   {
      a = &(vecSpr[spr_it]); 
    
      a->skin = skinid;
     
      ax = img.attribute("x").as_float(0.0f);
      ay = img.attribute("y").as_float(0.0f);
      aw = img.attribute("width").as_float(16.0f);
      ah = img.attribute("height").as_float(16.0f);
      ox = img.attribute("offx").as_float(0.0f);
      oy = img.attribute("offy").as_float(0.0f);
      ow = img.attribute("ow").as_float(aw);
      oh = img.attribute("oh").as_float(ah);
     

      wname = img.attribute("name").as_string("0");
      if (wname == "0") { continue; }

      a->u0 = (ax) / imgw;
      a->v0 = (ay) / imgh;
      a->u1 = (ax + aw) / imgw;
      a->v1 = (ay + ah) / imgh;
      a->w = aw;
      a->h = ah;
      a->offx = ox;
      a->offy = oy;
      a->ow = ow;
      a->oh = oh;
      
      mapSpr[wname] = a;
      a->name = wname; //new
      
      spr_it +=1; if (spr_it >= MAXSPR) { spr_it = MAXSPR-1; return; }
   }//nextimg
   
}//addSprite


xSprite * makeSpr(std::string wname)
{
 xSprite * a;
  a = &(vecSpr[spr_it]);  
  spr_it +=1; if (spr_it >= MAXSPR) { spr_it = MAXSPR-1; ; }
   mapSpr[wname] = a;
   a->name = wname; 

 return a;
}//makesprt




void addSingleSprite(std::string wname, std::string fname, int skinid, int filter, float aw, float ah)
{
  setVecSkin(skinid, loadSkin(fname, true, filter) );

  xSprite * a;
    a = &(vecSpr[spr_it]); 
    a->skin = skinid;
    a->u0=0;   a->v0=0;
    a->u1=1;   a->v1=1;
    //a->w=64;   a->h=64;
    a->w=aw;   a->h=ah;
    a->ow=aw; a->oh=ah;
    mapSpr[wname] = a;
    a->name = wname; 
  spr_it +=1; if (spr_it >= MAXSPR) { spr_it = MAXSPR-1; return; }

}//addsingle








//xAnim * setAnim(std::string wname, std::string wframe, float speed, float rep)
//xAnim * setAnimx(std::string wname, std::string wframea, int numFrame, int startFrame, float speed, float rep)

//add xma
void addAnim(std::string fname)
{
 pugi::xml_document xma;  pugi::xml_node root;  pugi::xml_node img;
 std::string wname; std::string wframe; float speed; float rep;
 int num;

  loadXml(&xma, fname);
//  if  (!(xma.load_file(fname.c_str(), 0) ))	{		printf("Couldn't load xma [%s] \n", fname);	return;	}

  root = xma.child("vecanim");	 if (root.empty() ) { printf("Invalid xma [%s] \n", fname); return; } 
  
  //todo -- log errors
  
  // <anim name="climb" frame="tmclimb1,tmclimb2" />
   for (img = root.child("anim"); img; img = img.next_sibling("anim")) 
   {
  
      wname = img.attribute("name").as_string("0");
      if (wname == "0") { continue; }
       
      wframe = img.attribute("frame").as_string("0");
      if (wframe == "0") { continue; }
      
      rep = img.attribute("repframe").as_float(0.0f);
      speed = img.attribute("speed").as_float(0.2f);

      setAnim(wname, wframe, speed, rep);
      
   }//nextimg

   
  //quick anim (anim name is same as frame name)
  // <qanim name="spiro"  num="4" speed="0.2" />
   for (img = root.child("qanim"); img; img = img.next_sibling("qanim")) 
   {
     wname = img.attribute("name").as_string("0");
      if (wname == "0") { continue; }
      
     num = img.attribute("num").as_int(0);
       if (num==0){ continue; } //change to 1 instead?
  
      rep = img.attribute("repframe").as_float(0.0f);
      speed = img.attribute("speed").as_float(0.2f);

        setAnimx(wname, wname, num, 0, speed, rep);
  }//nextqanim

}//addanim





extern void setSkin(int id);

void drawSpr(xSprite * xs, float ax, float ay)
{
  if (xs == 0) { return; }
  setSkin(xs->skin);
  float ox,oy;
  ox = xs->offx - xs->ow*0.5f;
  oy = xs->offy - xs->oh*0.5f; 
  //xDraw::drawSprite(ax+ox,ay+oy,xs->w,xs->h, 0.0f, xs->u0, xs->v0, xs->u1, xs->v1); 
  xDraw::fillRect(ax+ox,ay+oy,  xs->w,xs->h,   xs->u0, xs->v0,   xs->u1, xs->v1);
}//drawspr

void drawSprAdv(xSprite * xs, float ax, float ay, float ang, float sx, float sy)
{
  if (xs == 0) { return; }
  setSkin(xs->skin);
  /*
  float ox, oy;
  ox = xs->offx*0.5f*sx; oy = xs->offy*0.5f*sy;
  ax += cosf(ang) * ox - sinf(ang) * oy;
  ay += sinf(ang) * ox + cosf(ang) * oy;  
  */
  /*
  //working (without rotation)
  ax += xs->offx - xs->ow*0.5f + (xs->w*0.5f);
  ay += xs->offy - xs->oh*0.5f + (xs->h*0.5f);
*/
 
  /*
  //working (rotation and pos) (no scale)
  float ox, oy;
  ox = xs->offx - xs->ow*0.5f + (xs->w*0.5f);
  oy = xs->offy - xs->oh*0.5f + (xs->h*0.5f);
  ax += cosf(ang) * ox - sinf(ang) * oy;
  ay += sinf(ang) * ox + cosf(ang) * oy;  
*/
  float ox, oy;
  ox = xs->offx - xs->ow*0.5f + (xs->w*0.5f);
  oy = xs->offy - xs->oh*0.5f + (xs->h*0.5f);
  ax += cosf(ang) * ox - sinf(ang) * oy;
  ay += sinf(ang) * ox + cosf(ang) * oy;  

  xDraw::drawSprite(ax,ay,xs->w*sx,xs->h*sy, ang, xs->u0, xs->v0, xs->u1, xs->v1); 
}//drawspr

//prob -- this needs offset to be 0,0 (or original offset to be stored somehow)
void drawSprSize(xSprite * xs, float ax, float ay, float ang, float aw, float ah)
{
  if (xs == 0) { return; }
 // setSkin(xs->skin);
  //todo -- scale
 // xDraw::drawSprite(ax,ay,aw,ah, ang, xs->u0, xs->v0, xs->u1, xs->v1); 
  float sx, sy;
  sx = aw / xs->ow;
  sy = ah / xs->oh;
  drawSprAdv(xs, ax,ay, ang, sx, sy);
}//drawspr

void drawCamSprRect(float * mat, xSprite * xs, float ax, float ay, float az, float aw, float ah, float ang)
{
  if (xs == 0) { return; }
  setSkin(xs->skin);
  xDraw::camSprite(mat, ax,ay,az, aw,ah, ang,  xs->u0, xs->v0, xs->u1, xs->v1);  
}//drawcamsprrect

/*
#include "../../gamex/oglExt.h"
void drawCamSprRect(float * mat, xSprite * xs, float ax, float ay, float az, float aw, float ah, float ang)
{
  if (xs == 0) { return; }
  setSkin(xs->skin);
  xDraw::camSprite(mat, ax,ay,az, aw,ah, ang,  xs->u0, xs->v0, xs->u1, xs->v1);  

  setSkin(0);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  xDraw::camSprite(mat, ax,ay,az, aw,ah, ang,  xs->u0, xs->v0, xs->u1, xs->v1);  
 glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

}//drawcamsprrect
*/

void drawSprDepth(xSprite * xs, float ax, float ay, float az, float ang, float sx, float sy)
{
  /*
  if (xs == 0) { return; }
  setSkin(xs->skin);
  float ox, oy;
  ox = xs->offx - xs->ow*0.5f + (xs->w*0.5f);
  oy = xs->offy - xs->oh*0.5f + (xs->h*0.5f);
  ax += cosf(ang) * ox - sinf(ang) * oy;
  ay += sinf(ang) * ox + cosf(ang) * oy;  
  xDraw::drawSpriteDepth(ax,ay,  az, xs->w*sx, xs->h*sy,ang, xs->u0, xs->v0, xs->u1, xs->v1); 
  */
}//drawspr

//prob -- this needs offset to be 0,0 
void drawSprRect(xSprite * xs, float ax, float ay, float aw, float ah)
{
  if (xs == 0) { return; }
  setSkin(xs->skin);
  xDraw::fillRect(ax,ay,aw,ah, xs->u0, xs->v0, xs->u1, xs->v1); 
}//drawrect



void drawImage(xSprite * xs, float ax, float ay)
{
  if (xs == 0) { return; }
  setSkin(xs->skin);
  xDraw::fillRect(ax+xs->offx,ay+xs->offy,  xs->w,xs->h,   xs->u0, xs->v0,   xs->u1, xs->v1); 
}//drawspr


void drawTiledPattern(xSprite * xs, int sx, int sy, int aw, int ah)
{
  if (xs == 0) { return; }
  setSkin(xs->skin);


  int startx;  int tx, ty;
  int iw, ih;
  iw = (int)xs->w; ih = (int)xs->h;
  startx =  -(sx % iw)  - iw;
  tx = startx;
  ty =  -(sy % ih) - ih;

  while (ty < ah)
  { while (tx < aw)
    { 
      xDraw::fillRect((float)tx, (float)ty, xs->w, xs->h,
       xs->u0,  xs->v0, xs->u1, xs->v1);
      tx += iw;
    }//wendx
    tx = startx;  ty += ih;
  }//wendy

  // xDraw::fillRect(0,0, xs->w,xs->h,   xs->u0,xs->u1, xs->v0,xs->v1);
}//drawtiled




void drawTiledXAxis(xSprite * xs, int sx, int sy, int aw, int ah)
{
  if (xs == 0) { return; }
  setSkin(xs->skin);


  int startx;  int tx, ty;
  int iw, ih;
  iw = (int)xs->w; ih = (int)xs->h;
  startx =  -(sx % iw)  - iw;
  tx = startx;
 // ty =  -(sy % ih) - ih;
  ty = sy;

 // while (ty < ah)
  { while (tx < aw)
    { 
      xDraw::fillRect((float)tx, (float)ty, xs->w, xs->h,
       xs->u0,  xs->v0, xs->u1, xs->v1);
      tx += iw;
    }//wendx
    tx = startx;  ty += ih;
  }//wendy

  // xDraw::fillRect(0,0, xs->w,xs->h,   xs->u0,xs->u1, xs->v0,xs->v1);
}//drawtiled





#define MAXANIM 2048


typedef std::map <std::string, int> tdMapAnim;

static xAnim vecAnim[MAXANIM];
static int numAnim = 0;
static tdMapAnim mapAnim;

//xAnim * getAnim2(int i) { if (i<0||i>MAXANIM){i=0;} return &(vecAnim[i]); }

xAnim::xAnim(void) { speed =0.2f; repframe = 0.0f; name = "none"; }

//need to return anim[0] if 
// no anim exist
// or wrong index given
xAnim * getAnim2(int i) 
{
  if (i<0||i>=numAnim)
  {
    xAnim * a;
    a = &vecAnim[0];
    if(a->name=="none"){a->name="zero"; setAnimFrame(a, "missing,missing,missing"); }
    return a;
  }//endif
  return &(vecAnim[i]); 
}//getanim2

xAnim * getAnim(std::string wname) { return getAnim2(mapAnim[wname]); }
int getAnimSlot(std::string wname) { return mapAnim[wname]; }



xSprite * getAnimSpr(xAnim * a, float curFrame)
{
 return getSprite(getAnimFrame(a, curFrame));

}//getanimspr




bool updateAnim(xAnim * a, float * curFrame, float sp)
{  if (a==0||curFrame==0) { return true; }
   *curFrame += a->speed * sp;
   if (*curFrame > a->vecFrame.size())
   { *curFrame = a->repframe;  return true; }
  return false;
}//upanim

std::string getAnimFrame(xAnim * a, float curFrame)
{
  size_t f; f = (size_t) floorf(curFrame);
  if (f < 0 || f >= a->vecFrame.size()) { f = 0; }
 // printf("getframe %d %d \n", f, a->vecFrame.size() );
 // return "catman0";
  return a->vecFrame[f];  
}//getanimframe

//e.g. "walk0,walk1,walk2,walk3"
void setAnimFrame(xAnim * a, std::string strFrame)
{
  std::string tmp;  size_t f, i, num, e;
 
  a->vecFrame.clear();
  num = strFrame.length();
      
  for (i = 0; i < num; i += 1)
  {
    if (strFrame[i] == ' ') { continue; }
    f = strFrame.find(',', i);   
    if (f == -1) { f = num; } 
    tmp = strFrame.substr(i, f - i);
       e = tmp.find(' ', 0);
       tmp = tmp.substr(0, e);
    a->vecFrame.push_back(tmp);
    i = f;             
  }//nexti 
}//setframes


xAnim * setAnim(std::string wname, std::string wframe, float speed, float rep)
{
 xAnim * a; int i;
  i = getAnimSlot(wname);
  if (i > 0) {  a= &(vecAnim[i]); }
  else 
  {
   a = &(vecAnim[numAnim]);  mapAnim[wname] = numAnim; 
   numAnim+=1; if (numAnim >= MAXANIM) { numAnim-=1;}
  }//endif
   a->speed = speed;
   a->repframe = rep;
   a->name = wname; //new
   setAnimFrame(a, wframe);
  return a; 
}//addanim

static std::string getStr(int i)
{ char buff[32]; sprintf(buff,"%d",i); return buff; }

//todo -- what happens if wframe ends with ,
xAnim * setAnimx(std::string wname, std::string wframea, int numFrame, int startFrame, float speed, float rep)
{
  std::string wframe;  int i;
  wframe = "";
  for (i=startFrame;i<numFrame;i+=1)
  {
    if (i!= startFrame) { wframe += ","; }
    wframe += wframea + getStr(i);  
  }//nexti
  
  return setAnim(wname, wframe, speed, rep);
}//setanim






























