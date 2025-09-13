
#pragma once

#include "xGLCommon.h"	

namespace xwin
{

  extern   HWND  gHwnd;

  extern bool winWrap;  //keep mouse in window
  //mouse buttons 
  extern bool mDownLeft;
  extern bool mDownRight;
  extern bool mDownMid;

  extern int rawMouseX;
  extern int rawMouseY;
  extern bool isRawMouseEnabled(void);
  extern bool mouseOut;
  extern bool isMousePress(void); //1x mousedown
  extern bool isMouseClick(void); //1x mouseup

  extern bool isWheelUp(void);
  extern bool isWheelDown(void);

   // extern bool isMouseClick2(void); //1x mouseup (imgui hack)
   // extern int drawTime;

  extern bool isKeyDown(int key);
  extern bool isKeyPress(int key);

  extern int getLastKey(void);

  extern bool anyKeyPressed(void);

  extern void setKeyDownFunc(void (*func)(int key) );
  extern void setKeyUpFunc(void (*func)(int key) );

  extern void setMouseDownFunc(void (*func)(int btn, int mx, int my));
  extern void setMouseUpFunc(void (*func)(int btn, int mx, int my));

  extern void resetInput(void); 


  extern int xwinInit(int w=640, int h=480, int pformat=0 );
  extern void xwinUpdate(void); //process messages (keyboard, mouse, window close etc)

  extern void xwinSleep(int msec);
  extern unsigned int xwinGetTime(void);





  extern void debugDraw(void); //do something in opengl
  extern void xwinSwapBuffer(void);  //swap opengl buffer



  extern void xwinExit(void);  //destroy window and opengl context
  extern void xwinError(const char * msg); //make error message box with msg

	extern void xwinKillWindow(void);
  extern void xwinKillContext(void);


  extern bool xwinIsMini(void); //rename to isactive or something
  extern bool xwinIsFullScreen(void);




  extern void xwinShowCursor(bool enable);

  extern int getMousex(void); //gets actual window mouse coordinate 
  extern int getMousey(void);

  extern float getUnivMousex(void); //gets mouse coordinate in percentage between (0.0f - 1.0f)
  extern float getUnivMousey(void);

  
  extern void setMouseCursorPos(int ax, int ay);
  extern void setMouseCursorUniv(float ux, float uy);

  //used for mouselook (call every frame, get mouse speed in xspeed and yspeed)
  extern void wrapMousePos(int minx, int miny, int maxx, int maxy, float * xspeed=0, float * yspeed=0);
  
  extern void centerMouse(void);

  extern void wrapMouse(float * mxs, float * mys);
  extern void xwinSetWinTitle(const char * title);

  //window was resized
  extern bool dirtyWindow;

  extern int xwinGetWinWidth(void); 
  extern int xwinGetWinHeight(void); 

  extern int xwinGetCanvasWidth(void); 
  extern int xwinGetCanvasHeight(void);

  extern int xwinGetDesktopWidth(void);
	extern int xwinGetDesktopHeight(void);

  extern void xwinSetFullScreen(void);
  extern void xwinSetWindowSize(int wx, int wy);

  extern void xwinMakeDir(const char * dirName);


  extern void xwinSetSharedContext(void);
  extern void xwinSetMainContext(void);
 
  extern void xwinRegRawMouse(void);


};//xwin




