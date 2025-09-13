
#pragma once 

//////////////////////////////////////

#include "../ver.h"

//////////////////////////////////////

#define SAVEENABLED
extern int gExit;

static bool confGunTab = false;
static bool confAltFire = true;
static bool confAltJump = true; 
static bool confAltSpec = false; //true; 
static bool confMidMouse = false; //use mid mouse button

//todo -- options -- save config on ESC

extern int mbutton;
extern int mhold;
extern int mup;
extern float mx;
extern float my;
extern int menuMode;
extern int gameState;
extern int btnOver ;
extern int btnPush ;
//extern int playerTeam;

extern int dirtyConfig;

extern void resetGame(void);

extern int btnDisable;
extern int btnDown;
extern int uiOver;

extern int wMute; 
extern int wMasterVol;
extern int wMusicVol; 
extern int wSndVol;

extern int wMouseSpeed;
//extern int wMouseAim; //always on
extern int wMouseInvert;

extern int wMapReach;

extern bool bDemo;

extern std::string mapName;

extern int saveScreenSlot;
extern int saveSlotLoaded;

//extern int wKeyScroll;
//extern int wRatScroll;
//extern int wMapReach;

extern float sleft;
extern float sright;

extern bool mapLoaded;

extern xAdvFont myFont;
extern xAdvFont bigFont;

extern void startDemo(void);

int menuState = 0;

int endPrompt = 0;

int savePrompt = 0;
int promptSlot = 0;

int mapSel = 0;
int selTeam = 1;

int menuWait = 0;

void resetMenu(void)
{
  menuState = 0;
}//resetmenu



void menuButtonSound(void)
{ playSoundName("button", 0.27f); }

//static float btnRgba[4] = {1.0f, 1.0f, 1.0f, 1.0f};
//static void setBtnRgba(float rc, float gc, float bc) { btnRgba[0] = rc;}
bool menuBtn(int id, float rx, float ry, float rw, float rh, std::string str, bool btnOn=false)
{
  bool over;
  over = (mx<rx||mx>=rx+rw||my<ry||my>=ry+rh)==false;
  if (btnDisable > 0) { over = false; }
  if (over) { uiOver= id; }
  if (btnDown > 0 && btnDown!=id){over=false;}
  if (over && mhold == 1) {  btnDown = id; }
  if (btnDown == id){rx+=2;ry+=2;}
  glColor4f(0,0,0,1);
//  setSkin(15); //xDraw::fillRect(rx-2,ry-2, rw+4,rh+4);
  setSkin(0);
//  xDraw::roundRectLine(rx,ry, rw,rh, 8); 
  xDraw::roundRectFill(rx-2,ry-2, rw+4,rh+4, 4); 

  if (btnOn)
  { if (over)  { btnOver = id; glColor4f(0.5f,0.5f,0.9f,1.0f); } else { glColor4f(0.2f,0.2f,0.7f,1.0f); } }
  else
  { if (over)  { btnOver = id; glColor4f(0.5f,0.5f,0.5f,1.0f); } else { glColor4f(0.2f,0.2f,0.2f,1.0f); } }

 setSkin(0); //setSkin(15); //xDraw::fillRect(rx,ry, rw,rh); 
  xDraw::roundRectFill(rx,ry, rw,rh, 4); 

  if (over && mup == 1){
    mup =3; btnPush=id; 
      if(str.find("Back")!=-1 || str.find("No")!=-1)
      {playSoundName("menuback", 0.75f);   }
      else { playSoundName("menubutton", 0.75f);  }
   return true;
  }//endif
  setSkin(myFont.skinid);
  myFont.alignMode = 1;
  glColor4f(0,0,0,1);
  myFont.writeStr(rx+rw*0.5f+2,ry+rh*0.5f-8+2, str, 16);
  glColor4f(1,1,1,1);
  myFont.writeStr(rx+rw*0.5f,ry+rh*0.5f-8, str, 16);
  myFont.alignMode = 0;
  
  return false;
}//microbtn

void drawLabel(float ax, float ay, float size, std::string str)
{
  setSkin(myFont.skinid); 
  glColor4f(0,0,0,1); myFont.writeStr(ax+2,ay+2, str, size);
  glColor4f(1,1,1,1); myFont.writeStr(ax,ay, str, size);

}//label



 float slideRgb[4] = {0.0f, 1.0f, 0.0f, 1.0f};

 void drawSlider(int id,  float ax, float ay, float aw, float ah, int * value)
  {
    //bool sover;
  //  sover = (sx < ax || sy < ay || sx > ax + aw || sy > ay + ah) == false;

    bool over; float kx;   float t;  t = 0.0f; 
    over = (mx < ax || my < ay || mx > ax + aw || my > ay + ah) == false;
//    if (btnDisabled>0){over=false;}
    if (value != 0) { t = (float) *value; t /= 100.0f; }
    if (over) { btnOver = id; } 
    if (mbutton > 0 && btnDown < 0 && over) { btnDown = id; btnPush = id;  }
    if (btnDown == id && mbutton <= 0)  { btnDown = -1;  }
    if (btnDown == id)
    { kx = mx - ax;      if (kx < 0.0f) { kx = 0.0f; }
      if (kx > aw) { kx = aw; }
      t = kx / aw; if (value != 0) { *value = (int) ( t * 100.0f ); }
    }//endif      
//      if (sover && isKeyPress(KEY_LEFT)) 
   //   { t -=0.1; if (t<0.0f){t=0.0f;}  if (value != 0) { *value = (int) ( t * 100.0f ); }  }
   //   if (sover && isKeyPress(KEY_RIGHT)) 
   //   { t +=0.1; if (t>1.0f){t=1.0f;}  if (value != 0) { *value = (int) ( t * 100.0f ); }  }

//    if (nodraw > 0) { return; } //frame skipped
 
    setSkin(0); 
     glColor4f(0.0, 0.0, 0.0, 0.5f);
        xDraw::fillRect(ax+4, ay+4, aw, ah);

    glColor4f(0,0,0,1);
    xDraw::fillRect(ax,ay,aw,ah);
//    glColor3f(slideRgb[0],slideRgb[1],slideRgb[2]);
    float xt; xt = t < 0.25f? 0.25f:t; 
    glColor4f(slideRgb[0]*xt,slideRgb[1]*xt,slideRgb[2]*xt, 1.0f);
    xDraw::fillRect(ax,ay,aw*t,ah);
    glColor4f(slideRgb[0]*0.35f,slideRgb[1]*0.35f,slideRgb[2]*0.35f, 1.0f);
    xDraw::drawOutRect(ax,ay,aw,ah,2);
    if ((over && btnDown <= 0) ||  btnDown == id)
    {
      kx = mx - ax;      if (kx < 0.0f) { kx = 0.0f; }
      if (kx > aw) { kx = aw; }
      t = kx / aw;
      glColor4f(0,0,0,0.5f);     
      xDraw::fillRect(ax+aw*t+2, ay, 2,ah);
      glColor4f(slideRgb[0]*0.35f,slideRgb[1]*0.35f,slideRgb[2]*0.35f,1);
      xDraw::fillRect(ax+aw*t, ay, 2,ah);
    }//endif

  }//drawslider



 int drawPrompt(std::string msg, std::string syes, std::string sno)
 {
   float ax, ay;

   btnPush = -1;
   btnDisable = 0;

     setSkin(0);
     glColor4f(0.0f,0.0f,0.0f,0.65f);
     xDraw::fillRect(sleft,0,sright-sleft,480);

     //glColor3f(0,0,0);
     //xDraw::fillRect(320-196-4,240-64-4,384+8,128+8);

    glColor4f(0.7,0.7,0.7,1);
    xDraw::roundRectFill(320-196-2,240-64-2,384+4,128+4,4);

     glColor4f(0.35,0.35,0.35, 1);
     xDraw::roundRectFill(320-196,240-64,384,128,4);


     //glColor4f(0.35,0.35,0.35, 1);
     //xDraw::fillRect(320-196,240-64,384,128);

     glColor4f(0.7,0.7,0.7,1);
     //xDraw::drawOutRect(320-196,240-64,384,128,3);

     setSkin(myFont.skinid);
      myFont.alignMode=1;
      glColor4f(0,0,0,1);
      myFont.writeStr(320+2,240-32+2, msg, 16);
      glColor4f(1,1,1,1);
      myFont.writeStr(320,240-32, msg, 16);
      myFont.alignMode=0;

    
      float aw;
      aw = ((float)syes.size())*12+16;
      if (aw < 80) { aw = 80; }
   // ax = 320-128; ay =240+64-40;    menuBtn(601, ax, ay, 80,32, syes); ;
   // ax = 320+128-80;    menuBtn(600, ax, ay, 80,32, sno); ;
    ax = 320-128-(aw-80)*0.5f; ay =240+64-40;    menuBtn(601, ax, ay, aw,32, syes); ;
   // aw = sno.size()*12+16;
  //  ax = 320+128-aw+48;    menuBtn(600, ax, ay, aw,32, sno); ;
    ax = 320+128-80;    menuBtn(600, ax, ay, 80,32, sno); ;

    if (btnPush==600) { return 0; }
    if (btnPush==601) { return 1; }
 
    return -1;
 }//drawprompt

extern void drawMsgDialog(std::string msg);

void clearScreen(void)
{  
  glViewport(0, 0,  xwin::xwinGetCanvasWidth(), xwin::xwinGetCanvasHeight()); 
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glDepthMask(GL_TRUE);
  glClear( GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);  

}//clearscreen


void drawMapLoadScreenGfx(void)
{
  std::string str;
  str = "Loading.. ";

     float  xaspect; float aspect; float ax; 
   aspect = float(xwin::xwinGetCanvasWidth())/float(xwin::xwinGetCanvasHeight());
   xaspect = 1.33f / aspect;
   ax = (640.0f - (640.0f*xaspect))*0.5f;
   sleft = -ax;
   sright = 640.0f + ax;
  glViewport(0, 0,  xwin::xwinGetCanvasWidth(), xwin::xwinGetCanvasHeight()); 


  glMatrixMode(GL_PROJECTION);    glLoadIdentity();  
    //glOrtho(0,640,480,0,-1,1);
    glOrtho(sleft,sright,480,0,-1,1); 
    glMatrixMode(GL_MODELVIEW);    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE); //todo-- change order for sprite?
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    setSkin(0);
     glColor4f(0,0,0,0.65);
     xDraw::fillRect(sleft,0,sright-sleft,480);

     setSkin(bigFont.skinid);
      bigFont.alignMode=1;
      glColor3f(0,0,0);
      bigFont.writeStr(320+2,240-12+2, str, 24);
      glColor3f(1,1,1);
      bigFont.writeStr(320,240-12, str, 24);
      bigFont.alignMode=0;

  glFlush(); 
  xwin::xwinSwapBuffer(); 
}//drawmaploadscreengfx


//make map loading screen optional
//only draw it if loading takes longer than a second or so
DWORD WINAPI mapLoadThread(LPVOID lpParameter)
{
 Sleep(500);
 //Sleep(20); //debug

 if (mapLoaded) { return 0; }
 if (gameState == -9) { return 0; }
 
 xwin::xwinSetSharedContext();
  drawMapLoadScreenGfx();

 return 0;
}//loadthread

void drawMapLoadScreen(void)
{
  mapLoaded = false;

  DWORD myThreadID;
  HANDLE myHandle;
  myHandle = CreateThread(0, 0, mapLoadThread, 0, 0, &myThreadID);

}//drawmap

//call after map loaded
//to early exit loading screen thread
//(and restore context)
void onMapLoaded(void)
{
  xwin::xwinSetMainContext();
  mapLoaded = true;
}//onload


void drawLoadScreen(void)
{

   drawMsgDialog("Loading.."); return;

  float  xaspect; float aspect; float ax; 
   aspect = float(xwin::xwinGetCanvasWidth())/float(xwin::xwinGetCanvasHeight());
   xaspect = 1.33f / aspect;
   ax = (640.0f - (640.0f*xaspect))*0.5f;
   sleft = -ax;
   sright = 640.0f + ax;
  glViewport(0, 0,  xwin::xwinGetCanvasWidth(), xwin::xwinGetCanvasHeight()); 

 
  glMatrixMode(GL_PROJECTION);    glLoadIdentity();  
    //glOrtho(0,640,480,0,-1,1);
    glOrtho(sleft,sright,480,0,-1,1); 
    glMatrixMode(GL_MODELVIEW);    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE); //todo-- change order for sprite?
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    setSkin(0);
     glColor4f(0,0,0,0.85);
     xDraw::fillRect(sleft,0,sright-sleft,480);
  
     setSkin(myFont.skinid);
      glColor4f(1,1,1,0.25f);
      myFont.alignMode=1;
      myFont.writeStr(320,240-32, "LOADING", 64);
      myFont.alignMode=0;

  glFlush(); 
  xwin::xwinSwapBuffer(); 
}//drawloadscreen


void drawMsgDialog(std::string msg)
{

   float  xaspect; float aspect; float ax; 
   aspect = float(xwin::xwinGetCanvasWidth())/float(xwin::xwinGetCanvasHeight());
   xaspect = 1.33f / aspect;
   ax = (640.0f - (640.0f*xaspect))*0.5f;
   sleft = -ax;
   sright = 640.0f + ax;
  glViewport(0, 0,  xwin::xwinGetCanvasWidth(), xwin::xwinGetCanvasHeight()); 


  glMatrixMode(GL_PROJECTION);    glLoadIdentity();  
    //glOrtho(0,640,480,0,-1,1);
    glOrtho(sleft,sright,480,0,-1,1); 
    glMatrixMode(GL_MODELVIEW);    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE); //todo-- change order for sprite?
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    setSkin(0);
     glColor4f(0,0,0,0.65);
     xDraw::fillRect(sleft,0,sright-sleft,480);

     //glColor3f(0,0,0);
     //xDraw::fillRect(320-196-4,240-64-4,384+8,128+8);
     glColor4f(0.57,0.57,0.57,1);
    xDraw::roundRectFill(320-196-2,240-64-2,384+4,128+4,4);


     glColor4f(0.25,0.25,0.25, 1);
     xDraw::roundRectFill(320-196,240-64,384,128,4);

//     glColor4f(0.57,0.57,0.57,1);
//     xDraw::drawOutRect(320-196,240-64,384,128,3);

     setSkin(myFont.skinid);
      myFont.alignMode=1;
      glColor3f(0,0,0);
      myFont.writeStr(320+2,240-12+2, msg, 24);
      glColor3f(1,1,1);
      myFont.writeStr(320,240-12, msg, 24);
      myFont.alignMode=0;

  glFlush(); 
  xwin::xwinSwapBuffer(); 
}//drawsavecreen

#ifdef SAVEENABLED

void drawSaveGame(void)
{
  float ax, ay;
  float drawShot;
  drawShot = -1000;
  btnOver = -1;
  btnPush = -1;
  ax = 32; ay = 32;
 
  ax=32; ay=480-40;
  menuBtn(100, ax, ay, 128,32, "Back");
  if (btnPush==100){ menuState = 0;  }

  setSkin(myFont.skinid);
  glColor4f(1,1,1,1);
  myFont.alignMode=1;
  myFont.writeStr(320,64, menuState==3?"SAVE":"LOAD", 32);
  myFont.alignMode=0;

  ax = 320-256;
  ay = 128;

  if (savePrompt > 0)  { btnDisable = 1; }
  
  int i;
  for (i=0;i<MAXSAVESLOT;i+=1)
  { 
    menuBtn(500+i, ax, ay, 512,24, saveName[i]); ay+=32;

    if (getSlotFree(i) == false && btnOver == 500+i)
    {
      drawShot = ay - 120-24;
      //printf("drawshot %0.2f \n", drawShot);
      if (saveSlotLoaded != i)
      {
        setVecSkin(12,  loadSkin(makeStr("save/slot%d.png",i),true,0));
        saveSlotLoaded = i;
      }//endif2
    }//endif
   if (savePrompt == 0 &&  btnPush == 500+i)
   { 
     if (menuState == 3)
     {
      if ( getSlotFree(i) == false)
      { savePrompt = 1; promptSlot = i; }
      else
      {
        printf("saving slot %d \n", i);
        procLine("SAVE "+makeStr("slot%d",i) );
        saveScreenSlot = i;
        //refresh
        saveSlotLoaded = -1;
        loadSaveSlot();
      }//endif
     }
     else  if (  getSlotFree(i) == false )
     {
       if (gameState >= 0)
       { savePrompt = 2; promptSlot = i; }
       else
       {
        printf("loading slot %d \n", i);
        procLine("LOAD "+makeStr("slot%d",i) );
       }//endif2
     }//endif

   }//endif
  }//nexti

  if (drawShot > -128)
  {
    setSkin(0); glColor4f(0,0,0,0.5f);
    xDraw::fillRect(320+8,drawShot+8,160,120);
    setSkin(0); glColor4f(0,0,0,1);
    xDraw::fillRect(320-2,drawShot-2,160+4,120+4);
    if (getSlotFree(saveSlotLoaded)==false)
    { setSkin(12); glColor4f(1,1,1,1); }
    else { setSkin(0); glColor4f(0,0,0,1); }
    xDraw::fillRect(320,drawShot,160,120);
  }//endif
  if (savePrompt > 0)
  {
    i = drawPrompt(savePrompt==1?"Overwrite previous save?":"End current game?","Yes","No");
    if (i == 0) { savePrompt = 0; }
    if (i == 1) 
    { 
      if(savePrompt== 1) {
        
        procLine("SAVE "+makeStr("slot%d",promptSlot) ); 
        saveScreenSlot = promptSlot;
         //refresh
        saveSlotLoaded = -1;
        loadSaveSlot();
      }
      else { procLine("LOAD "+makeStr("slot%d",promptSlot) ); }
       savePrompt = 0; 
    }//endif2  
  }//endif


}//drawsave

#endif 



static int optSel = 0;
static int optKeyMode = 0;
static int optKeyPrompt = 0;

void optScreen(void)
{ 
  
  setSkin(0); glColor4f(0,0,0,0.5); xDraw::roundRectFill(192,32,400,400,4); 

  float ax, ay;
  ax = 32; ay =32;
  ax = 256; ay = 64;

  menuBtn(230, ax, ay, 256,32, "Fullscreen");ay+=32;
  ay+=32;

  drawLabel(ax,ay, 16, "Windowed:"); ay+=32;
  menuBtn(210, ax, ay, 256,24, "640x480");  ay+=32;
  menuBtn(220, ax, ay, 256,24, "800x600");  ay+=32;
  menuBtn(225, ax, ay, 256,24, "1024x768"); ay+=32; ay+=32;
 
  //smallest screen is 640x480 and smaller ones bug out
  //todo make smallest 320x240
   menuBtn(226, ax, ay, 256,24, "720x405");  ay+=32;
  menuBtn(227, ax, ay, 256,24, "960x540");  ay+=32;
  menuBtn(228, ax, ay, 256,24, "1280x720"); ay+=32; ay+=32;

  if (btnPush==210) { procLine("SETSCREEN 640 480"); dirtyConfig = 1;  }
  if (btnPush==220) { procLine("SETSCREEN 800 600"); dirtyConfig = 1;  }
  if (btnPush==225) { procLine("SETSCREEN 1024 768"); dirtyConfig = 1;  }
  if (btnPush==226) { procLine("SETSCREEN 720 405"); dirtyConfig = 1;  }
  if (btnPush==227) { procLine("SETSCREEN 960 540"); dirtyConfig = 1;  }
  if (btnPush==228) { procLine("SETSCREEN 1280 720"); dirtyConfig = 1;  }
  if (btnPush==230) { procLine("FULLSCREEN");        dirtyConfig = 1;  }

}//optscreen


void optSound(void)
{
  float ax, ay;
   setSkin(0); glColor4f(0,0,0,0.5); xDraw::roundRectFill(192,32,400,400,4); 


  slideRgb[2] = 0.15f; 
    if (wMute == 1)
    { slideRgb[0] = 1.0f; slideRgb[1] = 0.0f; }
    else { slideRgb[0] = 0.0f; slideRgb[1] = 1.0f; }
    
    ax = 256+80; ay = 128-32;
    glColor3f(1,1,1); drawLabel(ax-96,ay,16, "Master"); 
    drawLabel(ax+180+16,ay, 16, makeStr( "%d%%", wMasterVol));
    drawSlider(500, ax,ay-4, 180, 24, &wMasterVol); ay+=64;
    glColor3f(1,1,1); drawLabel(ax-96,ay,16, "Music"); 
    drawLabel(ax+180+16,ay, 16, makeStr( "%d%%", wMusicVol));
    drawSlider(510, ax,ay-4, 180, 24, &wMusicVol); ay+=64;
    glColor3f(1,1,1); drawLabel(ax-96,ay,16, "Sound"); 
    drawLabel(ax+180+16,ay-4, 16, makeStr("%d%%", wSndVol));
    drawSlider(520, ax,ay, 180, 24, &wSndVol);ay+=64;
//    btnSpr = getSprite("button2");
    //menuBtn(530, ax,ay, 128, 32, (wMute>0?"Disabled":"Enabled"));ay+=64;
    menuBtn(535, ax-64,ay, 128, 32, "Enabled", wMute==0);
    menuBtn(536, ax+70,ay, 128, 32, "Disabled", wMute==1);

  #ifdef XSOUND_H
    if (btnDown == 500)  {  if (wMute == 0) { sndMan.setMasterVol((float)wMasterVol/100.0f); } }
    if (btnDown == 510)  { if (wMute == 0) { sndMan.setMusicVol((float)wMusicVol/100.0f); } }

    if (btnPush == 500 || btnPush == 510 || 
      btnPush == 520 || ( btnPush >= 530 && btnPush < 550) )
    { 
      printf("setvol \n");
      //if (btnPush == 530) { wMute = wMute>0?0:1; dirtyConfig = 1;  }
      if (btnPush == 535) { wMute = 0; dirtyConfig = 1;  }
      if (btnPush == 536) { wMute = 1; dirtyConfig = 1;  }

      dirtyConfig = 1; 

     // wDirty = 1; 

      if (wMute == 0)
      {
        sndMan.setMasterVol((float)wMasterVol/100.0f);
        sndMan.setMusicVol((float)wMusicVol/100.0f);
        sndMan.setSndVol((float)wSndVol/100.0f);
      } else { sndMan.setMasterVol(0.0f); }  
      
    }//endif
  #endif
}//sound

void optMouse(void)
{ 
 

  setSkin(0); glColor4f(0,0,0,0.5); xDraw::roundRectFill(192,32,400,400,4); 

  float ax, ay;
    slideRgb[0] = 0.5f; slideRgb[1] = 0.5f;  slideRgb[2] = 0.85f; 

    ax = 256-32; ay = 64+8;
   // glColor3f(1,1,1); drawLabel(ax,ay-16,8, "Key scroll speed"); 
   // drawLabel(ax+128+16,ay, 8, makeStr( "%d%%", wKeyScroll));
   // drawSlider(610, ax,ay, 128, 16, &wKeyScroll); ay+=64;
    glColor3f(1,1,1); drawLabel(ax,ay-24,16, "Mouse speed"); 
    drawLabel(ax+256+8,ay+4, 24, makeStr("%d%%", wMouseSpeed*2));
    drawSlider(620, ax,ay, 256, 32, &wMouseSpeed);ay+=64;
  
    if (btnPush == 610 || btnPush == 620) { dirtyConfig = 1;  }

    ax = 256-32; ay = 128;
    drawLabel(ax,ay, 16, "Mouse aim"); ay+=32; ax += 8;
    //menuBtn(700, ax, ay, 80,24, "Off", wMouseAim==0); ax+=80+16; 
    menuBtn(710, ax, ay, 128,24, "Regular",  (wMouseInvert == 0)); ax+=128+16; 
    menuBtn(720, ax, ay, 128,24, "Inverted",  (wMouseInvert == 1));  
    //if (btnPush == 700) { wMouseAim = 0; wMouseInvert = 0;   dirtyConfig = 1; }
    if (btnPush == 710) {  wMouseInvert = 0;   dirtyConfig = 1; }
    if (btnPush == 720) {  wMouseInvert = 1;   dirtyConfig = 1; }

    float wy;
    wy = 128+80 + 48;


    ax = 256-32; ay = wy-32;
    drawLabel(ax, ay, 16, "Mouse buttons"); 

 
    ax = 256-48; 
    if (confMidMouse==false){ax+=64;}
    //if (confAltSpec==false) {wy+=24;}
    ay = wy;
    drawLabel(ax+24,ay, 16, "Left"); ay+=32; //ax += 8;
    menuBtn(300, ax, ay, 96,24, "None",m_action==0); ay+=32; 
    menuBtn(310, ax, ay, 96,24, "Fire",m_action==M_FIRE); ay+=32; 
    if (confAltFire) { menuBtn(320, ax, ay, 96,24, "AltFire",m_action==M_ALTFIRE); ay+=32; }
    if (confAltJump) { menuBtn(330, ax, ay, 96,24, "Jump",m_action==M_JUMP); }
    if (confAltSpec) { menuBtn(340, ax, ay, 96,24, "Spec",m_action==M_SPECFIRE); }
    if (btnPush == 300) { m_action = 0;          dirtyConfig = 1; }
    if (btnPush == 310) { m_action = M_FIRE;     dirtyConfig = 1; }
    if (btnPush == 320) { m_action = M_ALTFIRE;  dirtyConfig = 1; }
    if (btnPush == 330) { m_action = M_JUMP;     dirtyConfig = 1; }
    if (btnPush == 340) { m_action = M_SPECFIRE; dirtyConfig = 1; }


    ax += 128;
    ay = wy;
    drawLabel(ax+16,ay, 16, "Right"); ay+=32; //ax += 16;
    menuBtn(500, ax, ay, 96,24, "None", r_action==0); ay+=32; 
    menuBtn(510, ax, ay, 96,24, "Fire", r_action==M_FIRE); ay+=32; 
    if (confAltFire) { menuBtn(520, ax, ay, 96,24, "AltFire", r_action==M_ALTFIRE); ay+=32; }
    if (confAltJump) { menuBtn(530, ax, ay, 96,24, "Jump",r_action==M_JUMP);  }
    if (confAltSpec) { menuBtn(540, ax, ay, 96,24, "Spec",r_action==M_SPECFIRE); }
    if (btnPush == 500) { r_action = 0;    dirtyConfig = 1; }
    if (btnPush == 510) { r_action = M_FIRE;    dirtyConfig = 1;  }
    if (btnPush == 520) { r_action = M_ALTFIRE; dirtyConfig = 1;  }
    if (btnPush == 530) { r_action = M_JUMP;    dirtyConfig = 1;  }
    if (btnPush == 540) { r_action = M_SPECFIRE; dirtyConfig = 1; }

  if (confMidMouse)
  {
    ax += 128;
    ay = wy;
    drawLabel(ax+24,ay, 16, "Mid"); ay+=32; //ax += 16;
    menuBtn(900, ax, ay, 96,24, "None", s_action==0); ay+=32; 
    menuBtn(910, ax, ay, 96,24, "Fire", s_action==M_FIRE); ay+=32; 
    if (confAltFire) { menuBtn(920, ax, ay, 96,24, "AltFire", s_action==M_ALTFIRE); ay+=32; }
    if (confAltJump) { menuBtn(930, ax, ay, 96,24, "Jump",s_action==M_JUMP);  }
    if (confAltSpec) { menuBtn(940, ax, ay, 96,24, "Spec",s_action==M_SPECFIRE); }
    if (btnPush == 900) { s_action = 0;    dirtyConfig = 1; }
    if (btnPush == 910) { s_action = M_FIRE;    dirtyConfig = 1;  }
    if (btnPush == 920) { s_action = M_ALTFIRE; dirtyConfig = 1;  }
    if (btnPush == 930) { s_action = M_JUMP;    dirtyConfig = 1;  }
    if (btnPush == 940) { s_action = M_SPECFIRE; dirtyConfig = 1; }
  }//endif
}//mouse



//so for drawing these on screen..
//just return virtkeyname?
//for now just dont display them -- its in the options

void optKeys(void)
{
  if (moveKey.numKey == 0) { initKeyName(); }
 
  setSkin(0); glColor4f(0,0,0,0.5); xDraw::roundRectFill(192,32,400,400,4); 

  static std::string keyPromptMsg = "none";
  static xKeyInfo * keyToSet = 0;
  static xKeyInfo * altKeyToSet = 0;
   

  float ax, ay;
  xKeyInfo * a; int i;
  xKeyGroup * kg;

  ax = 204; ay = 45;
  
  if (confGunTab) 
  { 
     menuBtn(310, ax, ay, 128,24, "Movement",  optKeyMode==0); ax+=128+16; 
     menuBtn(320, ax, ay, 128,24, "Guns", optKeyMode==1); 
  }//endif

  if (btnPush == 310) { optKeyMode = 0; }
  if (btnPush == 320) { optKeyMode = 1; }

  ax = 204; ay = 90;
  kg = &moveKey;
  if (optKeyMode == 1) { kg = &gunKey; }
  for (i=0;i<kg->numKey;i+=1)
  {
    a = &(kg->vecInfo[i]);
    drawLabel( ax, ay, 16, a->wname); 

    /*
    menuBtn(700+i, ax+180, ay, 80,16, a->kname); 
    menuBtn(900+i, ax+180+96, ay, 80,16, a->akname);
    ay+=24;
*/
    menuBtn(700+i, ax+180, ay, 80,24, a->kname); 
    menuBtn(900+i, ax+180+96, ay, 80,24, a->akname);
    ay+=27;
  

    if (btnPush == 700+i) 
    { 
      optKeyPrompt = 1; keyToSet = a; altKeyToSet = 0;
      keyPromptMsg = makeStr("Press key for \n\n[%s] ", a->wname.c_str());
    }
    else if (btnPush == 900+i)
    { 
      optKeyPrompt = 1;  keyToSet = 0; altKeyToSet = a; 
      keyPromptMsg = makeStr("Press key for \n\nsecondary [%s]  ", a->wname.c_str());    
    }

  }//nexti

  if (optKeyPrompt == 1)
  {
   btnPush = -1;
   btnDisable = 0;

     setSkin(0);
     glColor4f(0,0,0,0.65);
     xDraw::fillRect(sleft,0,sright-sleft,480);
    
     glColor4f(0.7,0.7,0.7,1);
     xDraw::roundRectFill(320-196-2,240-64-2,384+4,128+4,4);

     glColor4f(0.35,0.35,0.35, 1);
     xDraw::roundRectFill(320-196,240-64,384,128,4);

     setSkin(myFont.skinid);
      myFont.alignMode=1;
      glColor3f(0,0,0);
      myFont.writeStr(320+2,240-32+2-16, keyPromptMsg, 16);
      glColor3f(1,1,1);
      myFont.writeStr(320,240-32-16, keyPromptMsg, 16);
      myFont.alignMode=0;

      ax = 320-40;   ay =240+64-40;  
      ax = 320 - 120;
      menuBtn(600, ax, ay, 80,32, "Cancel"); ax+=80+16+20;
      menuBtn(610, ax, ay, 80,32, "Unbind"); 

      bool unBind = false;
      if (btnPush==610) { unBind = true;  }

      if (btnPush==600) { optKeyPrompt = 0;  }
      else
      {
        int lastKey;
        lastKey = xwin::getLastKey();
        if (lastKey >0)
        {
          if (lastKey >= KEY_F1 && lastKey <= KEY_F24) { lastKey = 0; }
          if (lastKey == KEY_ESC) { lastKey = 0; }
          if (lastKey == KEY_LMENU) { lastKey = 0; }
          if (lastKey == KEY_RMENU) { lastKey = 0; }
          if (lastKey == KEY_NUMLOCK) { lastKey = 0; }
          if (lastKey == KEY_SCROLL) { lastKey = 0; }
         // if (lastKey == KEY_ALT) { lastKey = 0; }
       //   if (lastKey == KEY_MENU) { lastKey = 0; }
          if (lastKey == KEY_RWIN) { lastKey = 0; }
          if (lastKey == KEY_LWIN) { lastKey = 0; }
          if (lastKey == KEY_APPS) { lastKey = 0; }
          if (lastKey == KEY_SNAPSHOT) { lastKey = 0; }
          if (lastKey == KEY_PRINT) { lastKey = 0; }
          if (lastKey == KEY_SELECT) { lastKey = 0; }
          if (lastKey == KEY_PAUSE) { lastKey = 0; }
          if (lastKey == KEY_CAPITAL) { lastKey = 0; }
          if (lastKey == KEY_P) { lastKey = 0; }
          if (lastKey == KEY_RETURN) { lastKey = 0; }

          if (lastKey == KEY_DELETE) { lastKey = -1; }
          if (lastKey == KEY_BACK) { lastKey = -1; }
        
          if (lastKey > 256) { lastKey = 0; }
        }//endif3

        if ((lastKey > 0||unBind) && keyToSet != 0)
        {
          if (unBind) { lastKey = 0; }
          a = keyToSet;
          *a->key = lastKey;
          a->kname = getVirtKeyName(lastKey);
          optKeyPrompt = 0;
          dirtyConfig = 1;
        }//endif3

        if ((lastKey > 0||unBind) && altKeyToSet != 0)
        {
          if (unBind) { lastKey = 0; }
          a = altKeyToSet;
          *a->alt = lastKey;
           a->akname = getVirtKeyName(lastKey);
          optKeyPrompt = 0;
          dirtyConfig = 1;
        }//endif3

      }//endif2

  }//endif
}//keys


void drawOptions(void)
{
  float ax, ay;
  btnOver = -1;
  btnPush = -1;
  ax = 32; ay = 32;


  menuBtn(100, ax, ay, 128,32, "Back");
  if (btnPush==100)
  { 
    menuState = 0; 
    if (dirtyConfig !=0) { procLine("SAVECONFIG"); }
    return;
  }//endif

  if (optKeyPrompt == 1) { btnDisable = 1; }

  ax = 32; ay = 128;
  menuBtn(110, ax, ay, 128,32, "Screen", optSel==0); ay+=40;
  menuBtn(120, ax, ay, 128,32, "Sound", optSel==1);  ay+=40;
  menuBtn(130, ax, ay, 128,32, "Mouse", optSel==2);  ay+=40;
  menuBtn(140, ax, ay, 128,32, "Keys", optSel == 3);   ay+=40;

  if (btnPush==110) { optSel = 0;}
  if (btnPush==120) { optSel = 1;}
  if (btnPush==130) { optSel = 2;}
  if (btnPush==140) { optSel = 3;}

  if (optSel == 0)  {  optScreen();  }
  if (optSel == 1)  {  optSound();  }
  if (optSel == 2)  {  optMouse();  }
  if (optSel == 3)  {  optKeys();  }

  return;
 
  ax=32; ay=480-40;
  glColor3f(1,1,1);
  //drawLabel(128, 32-16, 32, "Sound");
  //drawLabel(128+64, 32+256-16, 32, "Resolution");
 // drawLabel(128+128+64, 32-16, 32, "Controls");


}//drawoptions



/*
static int campSel = -1;
static std::string mapSelName = "none";

extern void loadMissionSkin(std::string sname);

void onMapSel(int i)
{
  campSel = i;
  mapSelName= "X8";

  if (i<0 || i > 10) { return; }

  static std::string vecMap[9] =
  { 
   "DSERT", //0
   "RIVER", //1
   "ICE", //2
   "HOP", //3
   "FLIGHT", //4
   "SWAMP", //5
   "JUNGLE", //6
   "CENTER", //7
   "VULCAN"//8
  };//vecmap

  mapSelName = vecMap[i];
  loadMissionSkin(mapSelName);

}//onmapsel
*/

/*
void drawCamp(void)
{
  float ax, ay;
  btnOver = -1;
  btnPush = -1;
  ax = 32; ay = 32;

  ax=32; ay=480-40;
  menuBtn(100, ax, ay, 128,32, "Back");
  if (btnPush==100){ menuState = 0; }
  
  //drawLabel(128, 64, 32, "Campaign");
  if (campSel >= 0)
  {
    drawLabel(256+128, 128, 16, mapSelName);

  }//endif

  ax = 64; ay = 64;
  int i, k; int w;
  w = 0;
  for (i=0;i<9;i+=1)
  {
    if (wMapReach < w)
    {
      glColor3f(0,0,0); setSkin(0); xDraw::fillRect(ax,ay,128,24, 2);
      ay+=32;
      continue;
    }

    if (i== 8)
    {menuBtn(900+w, ax,ay,128,24, "Epilogue" ); }
    else {  menuBtn(900+w, ax,ay,128,24, makeStr("Mission %d",(w+1))); }

    if (campSel == w)
    { glColor3f(1,0,0); setSkin(0); xDraw::drawOutRect(ax,ay,128,24, 2);  }

      if (btnPush == 900+w)  { onMapSel(w);  }
    ay+=32; w += 1;
     //if (wMapReach < w) { i = 900; break; }
  }//nexti

  ax = 64+128+32;
  ay = 64;

 
    //myFont.boxw = 384;
  if (campSel >= 0)
  {
     setSkin(3); glColor3f(1,1,1);
    xDraw::fillRect(ax,ay, 384,256);
    glColor3f(0,0,0);
    setSkin(0);
    xDraw::drawOutRect(ax,ay,384,256, 2);

  //    std::string strMission;

    ay = 64+256+32;
    xDraw::fillRect(ax,ay, 384,64); ay+=4;
    ax+=4;
    ay+=4;

     setSkin(myFont.skinid);
      glColor3f(1,1,1);

    switch (campSel)
    {
      // myFont.writeStr(ax,ay,    "Mission description text and whatnot ", 12);
      case 0: 
         myFont.writeStr(ax,ay,    " ", 12);
         myFont.writeStr(ax,ay+12, "You start to search for your old ", 12);
         myFont.writeStr(ax,ay+24, "colleague in the desert ", 12);
      break;
      case 1: 
         myFont.writeStr(ax,ay, "Face off one on one against Yellow ", 12);
         myFont.writeStr(ax,ay+12, "provided you still remember how ", 12);
      break;
      case 2: 
         myFont.writeStr(ax,ay+0, "Contact with Blue was lost ", 12);
         myFont.writeStr(ax,ay+12, "also with the human settlement ", 12);
         myFont.writeStr(ax,ay+24, "might be a clue to what happened ", 12);
      break;
      case 3: 
         myFont.writeStr(ax,ay, "Surprise! Yellow followed  ", 12);
         myFont.writeStr(ax,ay+12, "you to the arctic! ", 12);
         myFont.writeStr(ax,ay+24, "Also Blue is back for revenge .. ", 12);
      break;
      case 4: 
         myFont.writeStr(ax,ay+0, "Give a visit to Green in the Jungle  ", 12);
         myFont.writeStr(ax,ay+12, "Try out our newly developed planes!", 12);
      break;
      case 5: 
         myFont.writeStr(ax,ay+0, "Green has retreated to the swamps", 12);
         myFont.writeStr(ax,ay+12, "Try and reason with him", 12);
         myFont.writeStr(ax,ay+24, "", 12);
         myFont.writeStr(ax,ay+36, "Or not.", 12);
      break;
      case 6: 
         myFont.writeStr(ax,ay+0, "Once again Yellow is back in business", 12);
         myFont.writeStr(ax,ay+12, "this time to settle a score with Green", 12);
         myFont.writeStr(ax,ay+24, "Too bad you are trapped in between ..", 12);
      break;
      case 7: 
         myFont.writeStr(ax,ay+0, "Your old buddies figured out where your", 12);
         myFont.writeStr(ax,ay+12, "core computer central is hidden", 12);
         myFont.writeStr(ax,ay+24, "It's deep underground but you better", 12);
         myFont.writeStr(ax,ay+36, "get them before they start drilling", 12);
      break;
      case 8: 
         myFont.writeStr(ax,ay+0,  "With their defeat everyone follows", 12);
         myFont.writeStr(ax,ay+12, "Yellow to a distant island ", 12);
         myFont.writeStr(ax,ay+24, "Enjoy your vacation and ", 12);
         myFont.writeStr(ax,ay+36, "thank you for playing Subpar Commander!", 12);
      break;



    };//swend

  }//endif




  std::string str;
  if (campSel >= 0)
  {

    ax = 64+128+32+384-128; ay = 480-40;
    menuBtn(910, ax, ay, 128,32, "Start");
    if (btnPush==910)
    {
      str = makeStr("LOADMAP %s", mapSelName.c_str() );
      procLine(str);
      //resetGame();
      //procLine("LOADMAP X8");

      mapNum = campSel + 1;
      menuMode = 0; menuState=0; 
      playerTeam = 1; // selTeam;
    }//endif
  }//endif

}//camp
*/

bool sprBtn(int id, float rx, float ry, float rw, float rh, std::string str, bool btnDis=false)
{
  bool over;
  over = (mx<rx||mx>=rx+rw||my<ry||my>=ry+rh)==false;
  if (btnDis) {  over = false;}
  if (btnDisable > 0) { over = false; }
  if (over) { uiOver= id; }
  if (btnDown > 0 && btnDown!=id){over=false;}
  if (over && mbutton == 1) {  btnDown = id; }
  if (btnDown == id){rx+=2;ry+=2;}
  glColor3f(0,0,0);
  setSkin(0); 
  xDraw::fillRect(rx-2,ry-2, rw+4,rh+4); 

  if (btnDis) { glColor4f(0.23f,0.23f, 0.36f,1.0f); }
  else { glColor4f(1,1,1,1); }
 
  drawSprRect(getSpr(str),rx,ry,rw,rh);

  if (over)  { btnOver = id; glColor4f(0.6f,0.6f,0.6f,0.25f); setSkin(0); xDraw::fillRect(rx,ry,rw,rh); }

  if (over && mup == 1){ mup =3; btnPush=id; return true;}
  
  return false;
}//sprBtn


void drawNewGame(void)
{
  float ax, ay;
  btnOver = -1;
  btnPush = -1;
  ax = 32; ay = 32;

  ax=32; ay=480-80;
  menuBtn(100, ax, ay, 128,32, "Back");
  if (btnPush==100){ menuState = 0; }
  

  int i; int k; int maps;
  k = 0; maps = -1;
  ax =120; ay = 64;
  for (i=0;i<15;i+=1)
  {
    //menuBtn(300+i, ax, ay, 64,64, "Start"); 
    sprBtn(300+i,ax,ay,64,64, makeStr("mapimage%02d",i), (wMapReach>=i)==false);
    ax+=80;
    k+=1; if (k>=5){ax=120;ay+=80;k=0;}
    if (btnPush==300+i) { maps = i;  }
  }//nexti

  if (maps >= 0)
  {
    menuMode = 0;
    gameState = -1;
    mapName = makeStr("map%02d",maps);
    menuState = 0;
    
  }//endif
  

}//drawnew


/*
void inGameMenu(void)
{
  if (gameState == -1) { return; }
  //if (menuMode == 1) { return; }

  //dont be available on defeat or victory
  if (menuState == 5) { return; }

  btnOver = -1;
  btnPush = -1;
  menuBtn(100, sright-64-4, 2, 64,16, "Pause");
  if (btnPush==100)
  { menuMode = menuMode == 0? 1: 0; }
}//ingamemenu
*/

void drawMenu(void)
{
  std::string str;
  float ax, ay;
  int i;

  static int startHack = 0;
  if (startHack < 30)
  { startHack += 1; mhold = 3; mup = 3; }
  
  if (menuWait > 0)
  { if (mbutton==0) { menuWait= 0; } mhold = 3; mup = 3;}
  
  btnOver = -1;
  btnPush = -1;


  if (gameState == -10 || gameState == -11)
  {
    static int xt = 0;
    
    xt += 1;
    if (isKeyDown(KEY_U) && bDebug) { xt += 8; }

    float ta; float tb;
    float tx; float ty;
    float t;
    ta = float(xt)*0.05f;
    tb = sinf(ta*0.13f);

    float sa, sb;
    t = sinf(ta*0.1f) * 0.1f;
    sa = 0.9f + t;
    sb = 0.9f + (0.1f - t);
    
    tx = tb * tb * 32;
    ty = sinf(ta*0.3f) * 16;

    glColor4f(1,1,1,1);
    setSkin(SKIN_TITLEBACK);
    xDraw::drawSprite(320+tx,240+ty, 1024*sa,1024*sb,(1.0f-tb)*0.15f);

    setSkin(SKIN_TITLE);
    glColor4f(0,0,0,0.60);
    xDraw::drawSprite(320+8, 90+8, 619, 174, tb*0.1f);
    glColor4f(1,1,1,1);
    xDraw::drawSprite(320, 90, 619, 174, tb*0.035f);
  }//endif 

  
  if (menuState == 1) { drawOptions(); return;  }
//  if (menuState == 2) { drawNewGame(); return;  }
 // if (menuState == 2) { drawCamp(); return;  }
#ifdef SAVEENABLED
  if (menuState == 3) { drawSaveGame(); return;  }
  if (menuState == 4) { drawSaveGame(); return;  }
#endif 
 // if (menuState == 5) { drawMatchEnd(); return;  }


   bool inGame;
  inGame = gameState == 0 && bDemo==false;
 
  glColor4f(1,1,1,1);


   
  if (inGame==false) 
  { 
   // drawSpr(getSpr("subparlogo"), 320, 128-32);    
//619 174
    
  //  glColor4f(1,1,1,1);  drawSpr(getSpr("title"), 320, 128);
   
/*  
  setSkin(13); glColor4f(1,1,1,1);
    xDraw::fillRect(320-256,240-256,512,512);
*/
    setSkin(myFont.skinid);
    glColor4f(1,1,1,1);
      myFont.writeStr(sleft+8,480-16, "Mutantleg 2020-23", 12);
  //  myFont.writeStr(sright-320+16,480-16, "Music Licensed from Arteria 3D", 12);
      myFont.alignMode = 2;
    myFont.writeStr(sright-32,480-16, makeStr("v1.03 Build %s", progVer), 12);
    myFont.alignMode = 0;
  }
  else 
  { 
    setSkin(myFont.skinid);
    myFont.alignMode=1;
    glColor4f(0,0,0,1);
     myFont.writeStr(320+2,64+2, "PAUSED", 48);
    glColor4f(1,1,1,1);
     myFont.writeStr(320,64, "PAUSED", 48);
    myFont.alignMode=0;
    
  }//endif

  if (endPrompt > 0) { btnDisable = 1; }

  ax=320-96; ay=128+64;
  if (inGame==false) { ay = 256; }
  if (inGame){ menuBtn(100, ax, ay, 192,32, "Back to game");  ay+=38; }
  else { menuBtn(90, ax, ay, 192,32, "New Game");   ay+=38;}
//  if (gameState<0){ menuBtn(95, ax, ay, 192,32, "Custom Game");   ay+=38;}
#ifdef SAVEENABLED  
    if (inGame) { menuBtn(103, ax, ay, 192,32, "Save Game");ay+=38; }
  menuBtn(106, ax, ay, 192,32, "Load Game");ay+=38;
#endif 
  menuBtn(110, ax, ay, 192,32, "Options");ay+=38;  
  if (inGame)
  { 
    str = "End Game";
  //  if (winState == 1) { str = "Defeat"; } 
 //   if (winState == 2) { str = "Victory"; } 
    menuBtn(120, ax, ay, 192,32, str); ay+=38;
  
  }
  else { menuBtn(130, ax, ay, 192,32, "Exit");ay+=38; }

  if (btnPush == 100) { menuMode = menuMode == 1? 0 : 1; }
  if (btnPush == 103) { menuState = 3; }
  if (btnPush == 106) { menuState = 4; }
  if (btnPush == 110) { menuState = 1; }
//  if (btnPush == 120 && winState == 1) { startDemo(); menuState = 2; gameState = -1;   }
//  else if (btnPush == 120 && winState == 2) {  startDemo(); menuState = 2; gameState = -1; }
  if (btnPush == 120) { /*gameState = -1;*/ endPrompt = 1;  }
  if (btnPush == 130) { gExit = true; }
  if (btnPush == 90) { /*menuState = 2; campSel = -1;*/ menuMode = 0; gameState=-1; }
  //if (btnPush == 90) { menuState = 2;  }
  
  if (endPrompt == 1)
  {
   i = drawPrompt("End current game?", "Yes", "No");
   if (i==0){ endPrompt = 0;}
   if (i==1){ endPrompt = 0;  /*startDemo(); */ menuState = 0; gameState = -10;  }
  }//endif


}//upmenu 


