


#include <stdio.h> //used for debugging
#include <math.h>



#include "xWin.h"
#include "xKey.h"



namespace xwin
{
  HWND  gHwnd;
  //static WNDCLASS  gWinClass;
  //static HWND  gHwnd; //this is our window
  static HDC   gDeviceContext;
  static HGLRC gRenderContext;
  static HGLRC gSharedRenderContext;


  bool mouseOut = true;

  bool winWrap = false;
    
  static int centx = 0;
  static int centy = 0;


  void xwinSleep(int msec)
  {
    if (msec < 0) { return;}
    Sleep(msec);
  }//xwinsleep



    unsigned int xwinGetTime(void)
    {
     return timeGetTime();
      //blitz3d uses timegettime so good enough for me
      //also dont use gettick as its os dependent what it returns

    }//getgametime





  static int winWidth = 640;
  static int winHeight = 480;

  static int canvasWidth = 640;
  static int canvasHeight = 480;

  static int desktopWidth = 640;
  static int desktopHeight = 480;

  //window (not canvas)
  static int minWidth = 336; //640 + 16;
  static int minHeight =  278; // 480 + 38;

  int xwinGetWinWidth(void) { return winWidth; }
  int xwinGetWinHeight(void) { return winHeight; }

  int xwinGetCanvasWidth(void) { return canvasWidth; }
  int xwinGetCanvasHeight(void) { return canvasHeight; }

  int xwinGetDesktopWidth(void) { return desktopWidth; }
  int xwinGetDesktopHeight(void) { return desktopHeight; }


  bool dirtyWindow = false;
  extern int keyTime;
  extern  void calcWrapRect(void);
  extern void calcWrapCenter(void);

  static void windowResized(int w, int h)
  {
    printf("Resizewindow %d  %d \n", w, h);

    //WM_SIZE is also fired if we ourselves
    //resize the window
    //including at the very start
    if (keyTime < 3) 
    {
      printf("resize too early %d \n", keyTime);
      return; 
    }//endif


    canvasWidth = w;   
    canvasHeight = h;

    dirtyWindow = true;

    printf("resize wrap %d \n", winWrap?1:0);
    calcWrapCenter();
      glViewport(0, 0,  w,h); 
      glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
      glClear(GL_COLOR_BUFFER_BIT);
      glFinish();
      xwinSwapBuffer(); 
      //Sleep(1);
    }//rewin


  static bool bCursor = true;
  void xwinShowCursor(bool enable)
  {
    //http://msdn.microsoft.com/en-us/library/windows/desktop/ms648396%28v=vs.85%29.aspx
    //once again, microsoft did
    //just what the fuck

    //show cursor true adds 1 to visible

    if (enable == bCursor) { return; }
    bCursor = enable;
    ShowCursor(bCursor);
  }//xwinshowcursor

  bool mDownLeft = false;  
  bool mDownRight = false;
  bool mDownMid = false;

  int mClickLeft = 0;  
  int mClickRight = 0;
  int mClickMid = 0;
  
  int mPressLeft = 0;  
  int mPressRight = 0;
  int mPressMid = 0;

  int rawMouseX = 0;
  int rawMouseY = 0;
  static int mousex = 0;  static int mousey = 0;
  static int pmousex = 0;  static int pmousey = 0;
  static int mxv = 0;  static int myv = 0;

  static int mWheelUp =  1;
  static int mWheelDown = -1;

  //skipframe click hack for imgui
  static int mClickLeft2 = 0; int drawTime = 1;

  static bool vecKey[512] = {false};
  static int vecPress[512] = {0};
  static int keyTime = 1;

  static int anyKeyTime = 0;

  //lastkey is a hack in itself, only used for binding keys
  static int lastKey = 0;
  static int lastKeyTime = 0;
  int getLastKey(void) { return (lastKeyTime == drawTime) ? lastKey : 0; }

  int getMousex(void) { return mousex; }
  int getMousey(void) { return mousey; }

  float getUnivMousex(void) {  return  (float)mousex/(float)canvasWidth  ; }
  float getUnivMousey(void) {  return  (float)mousey/(float)canvasHeight ; }

  void setMouseCursorUniv(float ux, float uy)
  {
    mousex = (int)(ux*canvasWidth);
    mousey = (int)(uy*canvasHeight);
    setMouseCursorPos(mousex , mousey );
  }//setcursoruniv

  void setMouseCursorPos(int ax, int ay)
  {
    if (xwinIsMini()) { return; }
     // SetCursorPos(x, y);

    
    int x;    int y;
    int dx;   int dy;
    POINT mcoord;

    GetCursorPos(&mcoord);
    dx = mcoord.x;    dy = mcoord.y;
    ScreenToClient(gHwnd, &mcoord); //Map to window coordinates
    
    x = mcoord.x;    y = mcoord.y;
    dx -= x;    dy -= y;
     
    SetCursorPos(dx+ax, dy+ay);

  }//setmousepos

  
  void resetInput(void) 
  {
    printf("resetinput \n"); //keyTime = 1; 
    memset(vecKey,0, 512);   memset(vecPress,0,512*4);
    mDownLeft = false;    mDownRight = false;
    mPressLeft = 0; mPressRight = 0;
    mClickLeft = 0; mClickRight = 0;
    lastKeyTime = 0; lastKey = 0;
    mClickLeft2 = 0; //drawTime = 1;
    //mxv = 0.0f; myv = 0.0f; //mouse speed
    //reset prev mouse pos (used to calc mousespeed)
    pmousex = mousex;    pmousey = mousey;
    anyKeyTime = 0;
    rawMouseX = 0;
    rawMouseY = 0;
  }//resetinput

  void centerMouse(void)
  {
     if (xwinIsMini()) { return; }
 
    int x;    int y;
    int dx;   int dy;
    POINT mcoord;

    GetCursorPos(&mcoord);
    dx = mcoord.x;    dy = mcoord.y;
    ScreenToClient(gHwnd, &mcoord); //Map to window coordinates
    
    x = mcoord.x;    y = mcoord.y;
    dx -= x;    dy -= y;
     
    SetCursorPos(dx+int(canvasWidth*0.5f), dy+int(canvasHeight*0.5f));

  }//centermouse


  void wrapMouse(float * mxs, float * mys)
  {
    if (centx==0||centy==0){return;}

    POINT mp;
    GetCursorPos(&mp);

    float mvx, mvy;
      mvx = (float) (centx - mp.x );
      mvy = (float) (centy - mp.y );

     // printf("hardwrap %d %d   %d %d \n",mousex,mousey,centx,centy);
     // printf("mvx mvy %0.2f %0.2f \n",mvx,mvy);

      SetCursorPos( centx, centy );

    float ms; ms = 1.0f;
      *mxs = mvx * ms;
      *mys = mvy * ms;
  }//wrapmouse

  void wrapMousePos(int minx, int miny, int maxx, int maxy, float * xspeed, float * yspeed)
  {
     if (xwinIsMini()) { return; }

    int x;    int y;
    int dx;   int dy;

    POINT mcoord;
    GetCursorPos(&mcoord);

    
    dx = mcoord.x;    dy = mcoord.y;
   
     ScreenToClient(gHwnd, &mcoord); //Map to window coordinates
    
    
    x = mcoord.x;    y = mcoord.y;
    dx -= x;    dy -= y;
    
    mxv = pmousex - x;
    myv = pmousey - y;
    //printf("mxv myv  %d %d  \n ", mxv, myv );
    if (xspeed > 0) { *xspeed = (float) mxv; }
    if (yspeed > 0) { *yspeed = (float) myv; }

      bool b;
     //printf(" mousex mousey %d %d \n", mousex, mousey);
      b = false;
     if (x < minx) { x += (maxx-minx); b = true;}
     else if (x > maxx) { x -= (maxx-minx);b = true; }
     if (y < miny) { y += (maxy-miny); b = true;}
     else if (y > maxy) { y -= (maxy-miny);  b = true;}

      if (b) {  SetCursorPos(x+dx, y+dy); }
      
      pmousex = x;
      pmousey = y;

  }//limitmouse

  void restoreClip(void)
  {
     
    winWrap = false;



    RECT r;
      r.left = 0;
      r.top = 0;
      r.bottom = desktopHeight;
      r.right = desktopWidth;
      //ClipCursor(&r);
      ClipCursor(0);
      SetCapture(0);
     

  }//restoreclip

  void calcWrapCenter(void)
  {
    RECT r;	
    GetWindowRect( gHwnd, &r );

    r.left += 8;
    r.right -= 8;
    r.top += 32;
    r.bottom -= 8;

      centx = ( r.right + r.left ) / 2;
	    centy = ( r.top + r.bottom ) / 2;
    //  printf("windows capture center %d  %d \n ", centx, centy);

  }//calcenter


 
  void calcWrapRect(void)
  {

    RECT r;	
    GetWindowRect( gHwnd, &r );

    r.left += 8;
    r.right -= 8;
    r.top += 32;
    r.bottom -= 8;

      centx = ( r.right + r.left ) / 2;
	    centy = ( r.top + r.bottom ) / 2;

     // printf("calcWrapRect capture center %d  %d \n ", centx, centy);

	    SetCapture( gHwnd );
	    ClipCursor( &r );

  }//wraprect
 
  static bool prevWrap = false;


  static void mouseMove(WPARAM wParam, LPARAM lParam)
  {
    mousex = (short)LOWORD(lParam);
    mousey = (short)HIWORD(lParam);
 // a large amount of hacks 
    // to keep the mouse in the window

  

    if (centx == 0) { prevWrap = !winWrap; }
    if (winWrap == prevWrap) { return; }
    prevWrap = winWrap;

    if (winWrap == false) 
    {
      RECT r;
      r.left = 0;
      r.top = 0;
      r.bottom = desktopHeight;
      r.right = desktopWidth;
      //ClipCursor(&r);
      ClipCursor(0);
      SetCapture(0);
      return; 
    }//endif

  calcWrapRect();
  }//mouseMove
  
  bool isMouseClick(void) { return mClickLeft == keyTime; }
  bool isMousePress(void) { return mPressLeft == keyTime; }

  bool isWheelUp(void)   { return mWheelUp == keyTime;   }
  bool isWheelDown(void) { return mWheelDown == keyTime; }

  //bool isMouseClick2(void) { return mClickLeft2 == drawTime; }


  static void (*kdFunc)(int key) = 0;
  static void (*kuFunc)(int key) = 0;

  void setKeyDownFunc(void (*func)(int key) ) { kdFunc = func; }
  void setKeyUpFunc(void (*func)(int key) ) { kuFunc = func; }


  static void (*mdFunc)(int btn, int mx, int my) = 0;
  static void (*muFunc)(int btn, int mx, int my) = 0;

  void setMouseDownFunc(void (*func)(int btn, int mx, int my)) { mdFunc = func; }
  void setMouseUpFunc(void (*func)(int btn, int mx, int my))  {  muFunc = func; }

  static void mouseDown(int btn, int mx, int my)
  {
    if (btn == 0) { mDownLeft = true; mPressLeft = keyTime;  }
    else if (btn == 1) { mDownRight = true; mPressRight = keyTime; }
    else if (btn == 2) { mDownMid = true; mPressMid = keyTime;  }
    if (mdFunc) { mdFunc(btn, mx, my); }
  }//mdown

  static void mouseUp(int btn, int mx, int my)
  {
    if (btn == 0) { mDownLeft = false; mClickLeft = keyTime; mClickLeft2 = drawTime; }
    else if (btn == 1) { mDownRight = false; mClickRight = keyTime;  }
    else if (btn == 2) { mDownMid = false; mClickMid = keyTime;  }
    if (muFunc) { mdFunc(btn, mx, my); }  
  }//mup





  bool isKeyDown(int key)
  {
    if (key < 0 || key >= 512) { return false; }
    return vecKey[key];
  }//iskdown

  bool isKeyPress(int key)
  {
    if (key < 0 || key >= 512) { return false; }
    return (vecPress[key] == keyTime);
  }//iskpress


  //static int anyKeyTime = 0;
  extern bool anyKeyPressed(void)
  { return (anyKeyTime == drawTime); }

  static void keyDown(WPARAM wParam, LPARAM lParam)
  {
    if (kdFunc != 0) {  kdFunc((int)wParam);}
    int k; k = (int)wParam;
    if (k < 0 || k > 512) { return; }
    //printf("kdown %d %d \n", k, keyTime);
    //flag 30   if set it was previously held
    if ( (lParam & (1<<30)) == 0)  //started pressing now
    { anyKeyTime = drawTime;   /*printf("new key %d \n", keyTime);*/   }

    vecKey[k] = true;
    vecPress[k] = keyTime;
    lastKey = k; lastKeyTime = drawTime;
  }//kdown

  static void keyUp(WPARAM wParam, LPARAM lParam)
  {
    if (kuFunc != 0) { kuFunc((int)wParam); }
    int k; k = (int)wParam;
    if (k < 0 || k > 512) { return; }
    vecKey[k] = false;
  }//kup



  static bool bFullScreen = false;

  bool xwinIsFullScreen(void) { return bFullScreen; }


  //source
  //http://cppkid.wordpress.com/2009/01/07/how-to-get-the-screen-resolution-in-pixels/
  // Get the horizontal and vertical screen sizes in pixel
  static void GetDesktopResolution(int& horizontal, int& vertical)
  {
    RECT desktop;
    // Get a handle to the desktop window
    const HWND hDesktop = GetDesktopWindow();
    // Get the size of screen to the variable desktop
    GetWindowRect(hDesktop, &desktop);
    // The top left corner will have coordinates (0,0)
    // and the bottom right corner will have coordinates
    // (horizontal, vertical)
    horizontal = desktop.right;
    vertical = desktop.bottom;
  }//getdesktop



  int centerx = 0;
  int centery = 0;

  void setWinPos(int rx, int ry)
  {
    centerx = rx;
    centery = ry;

  }//setcenter


  //http://msdn.microsoft.com/en-us/library/windows/desktop/ms633591%28v=vs.85%29.aspx

  //center -- place window on center of screen (ignores x and y)
  //caption -- set true to windowed mode, false for fullscreen mode
  static void placeWindow(HWND &hWnd, int x, int y, int w, int h, bool center = false, bool caption = true)
  {
    DWORD    dwsEx;    DWORD    dws;    RECT    WindowRect;        

    WindowRect.left=(long)0;          WindowRect.right=(long)w;
    WindowRect.top=(long)0;          WindowRect.bottom=(long)h;
    canvasWidth = w;    canvasHeight = h;

    int screenw;    int screenh;    int pw;    int ph;

    screenw = 640;    screenh = 480;
    pw = 0;    ph = 0;

    if (center)
    {
      GetDesktopResolution(screenw, screenh);
      pw = (screenw / 2) - (w / 2);      ph = (screenh / 2) - (h /2);
      x = pw;      y = ph;
      RECT rect;
      GetWindowRect(hWnd, &rect);
      int ax, ay;
     // ax = (rect.left + rect.right);
      //ay = (rect.top + rect.bottom);

      //todo -- make these as parameters
      //(clean up this mess one day)
      if (centerx != 0)
      {
        x = centerx;
        y = centery;
        centerx = 0;
        centery = 0;
      }

      ax = w / 2;
      ay = h / 2;

      //make sure window fits screen
      if (x > screenw - ax) { x = screenw-ax; }
      if (x < 0) { x = 0; }

      if (y > screenh - ay) { y = screenh-ay; }
      if (y < 0) { y = 0; }
    }//endif

    if (caption)
    {
      //windowed
      dws = WS_OVERLAPPEDWINDOW;
      dws |= WS_CAPTION;
      //dws &= ~WS_THICKFRAME;
      //dws &= ~WS_MAXIMIZEBOX;
      dwsEx = WS_EX_APPWINDOW;// | WS_EX_WINDOWEDGE;

      AdjustWindowRectEx(&WindowRect, dws, FALSE, dwsEx);

      dws = GetWindowLong(hWnd, GWL_STYLE);
      dws |= WS_CAPTION;
      dws |= WS_THICKFRAME;
      //dws &= ~WS_THICKFRAME;
      SetWindowLong(hWnd, GWL_STYLE, dws);
    }
    else
    {
      //fullscreen
      dws = WS_POPUP;
      dws &= ~WS_CAPTION;  
      dws &= ~WS_THICKFRAME;
      dwsEx = WS_EX_APPWINDOW; 

      AdjustWindowRectEx(&WindowRect, dws, FALSE, dwsEx);


      dws = GetWindowLong(hWnd, GWL_STYLE);
      dws &= ~WS_CAPTION;  
      dws &= ~WS_THICKFRAME;
      SetWindowLong(hWnd, GWL_STYLE, dws);

    }//endif


    //  SetWindowLong(hWnd, GWL_EXSTYLE, dwsEx);

    w = abs(WindowRect.right) + abs( WindowRect.left);
    h =  abs(WindowRect.bottom) + abs( WindowRect.top);

    printf("placeWindow %d %d \n", w, h);
    if (w < 320) { w = 320; }
    if (h < 240) { h = 240; }

    SetWindowPos(hWnd, 0, x, y,       w,       h,      0);


    //clear window after resize
    glViewport(0, 0,  w,h); 
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glFinish();
    xwinSwapBuffer(); 

  }//placewindow


   void xwinGetWinPos(int & rx, int & ry)
   {
      RECT rect;
      GetWindowRect(gHwnd, &rect);
      int ax, ay;
      ax = rect.left;
      ay = rect.top;
      //ax = (rect.left + rect.right) / 2;
      //ay = (rect.top + rect.bottom) / 2;

      rx = ax;
      ry = ay;

   }//getwincenter
  //http://stackoverflow.com/questions/1400654/how-do-i-put-my-opengl-app-into-fullscreen-mode
  // http://www.gamedev.net/topic/536958-win32-api-fullscreen-mode/

  static void setFullScreen(HWND &hWnd, int w = 640, int h = 480)
  {

    if (bFullScreen)
    { 
      if ( w == canvasWidth && h == canvasHeight) { return; } //already on this resolution
    }//endif

      placeWindow(hWnd,0,0,w,h,false,false);
      bFullScreen = true;

      //turns out there is no real safe way to use DEVMODE
      //but the windowed fake fullscreen seems good

    /*
        DEVMODE dm;  
        EnumDisplaySettings(0, 0, &dm); //get current
        dm.dmSize=sizeof(dm);
        dm.dmPelsWidth  = w  ;
        dm.dmPelsHeight = h  ;
        dm.dmBitsPerPel = 32;  
        dm.dmFields=DM_BITSPERPEL|DM_PELSWIDTH|DM_PELSHEIGHT;

        //http://msdn.microsoft.com/en-us/library/dd183411%28v=vs.85%29.aspx

        if ( ChangeDisplaySettings(&dm  ,CDS_FULLSCREEN) != DISP_CHANGE_SUCCESSFUL ) { return; }  else
        {

          placeWindow(hWnd,0,0,w,h,false,false);
          bFullScreen = true;
        }//endif

    */

  }//setfull

  
  
  static void resetScreen(void)
  {
    /*
    if (bFullScreen) 
    {
      ChangeDisplaySettings(NULL, CDS_FULLSCREEN);
    }//endif
*/
  }//resetscreen

#ifndef WM_MOUSEWHEEL
  #define WM_MOUSEWHEEL                   0x020A
#endif

  //so this is actually setting it fullscreen.. seriously what the fuck
  static void setWindow(HWND &hWnd, int w = 640, int h = 480)
  {
/*
    if (bFullScreen) 
    {
      // SetWindowPos(hWnd, 0, 13, 13, winWidth, winHeight, 0);

      //todo -- do a CDS_TEST and see if it possible
      if ( ChangeDisplaySettings(NULL, CDS_FULLSCREEN) != DISP_CHANGE_SUCCESSFUL) { xwinExit(); }
      placeWindow(hWnd,0,0,w,h,true, true);
    }
    else
    {
      if ( w == canvasWidth && h == canvasHeight) { return; } 

      placeWindow(hWnd,0,0,w,h,true, true);
    }//endif
    */

        if (w > desktopWidth) { w = desktopWidth; }
        if (h > desktopHeight) { h = desktopHeight; }

       // printf("setwindow %d %d \n",w,h);
     // if ( w == canvasWidth && h == canvasHeight) { return; } 

      placeWindow(hWnd,0,0,w,h,true, true);
  
      /*
      glViewport(0, 0,  w,h); 
      glClearColor(0,0,0, 1);
        glClear(GL_COLOR_BUFFER_BIT);  
        xwin::xwinSwapBuffer();
*/

    bFullScreen = false;


  }//setwin



  //POINT nMouseCoordinates;

  static bool bMinimized = false;
  bool xwinIsMini(void) { return bMinimized;}

  LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
  {
    switch (msg)
    {
    case WM_ACTIVATE: 
      if ( (LOWORD(wParam) == WA_INACTIVE) || HIWORD(wParam) )
      {
        //minimized
        bMinimized = true;
        printf("INACTIVE \n");
        resetInput();
        //in case used alt tab or winbutton minimize
        if (bFullScreen) { ShowWindow(hWnd, SW_MINIMIZE); }
      }
      else
      {
        //no longer minimized
        bMinimized = false;
        printf("active \n");
      }//endif
      break;

    case WM_SYSCOMMAND: break;
    case WM_DESTROY:    break;  //already everything destroyed at this point
    case WM_CLOSE:  xwinExit();  break;

    case WM_PAINT:   break; //only called on window resize
    case WM_ERASEBKGND: return TRUE; break;

    //disable the beep sound windows makes by default
    case WM_MENUCHAR:
      return MNC_CLOSE << 16;
    break;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN: 
        keyDown(wParam, lParam);
        wParam = 0; lParam = 0;
       break;

    case WM_KEYUP:
    case WM_SYSKEYUP: 
        keyUp(wParam, lParam);
        wParam = 0; lParam = 0;
      break;

    case WM_MOUSEWHEEL:
      {
      
      //up neg   down plus
       // printf("mweel %d \n", HIWORD(wParam)-32768 );

        int i;
        i = HIWORD(wParam)-32768;

        if (i < 0) { mWheelUp = keyTime; }
        if (i > 0) { mWheelDown = keyTime; }
      }
      break;

    case WM_NCMOUSEMOVE: //top area of window
      //assume out of window if is y <= 0
      mousey = -16;     
    break;

    case WM_MOUSEMOVE:
      POINT nMouseCoordinates;
        if (GetCursorPos(&nMouseCoordinates)) // Get mouse coords for GUI
        { ScreenToClient(hWnd, &nMouseCoordinates); } //Map to window coordinates
        mouseMove(wParam, lParam);
        mouseOut = false;
      break;

    case WM_RBUTTONDOWN:      mouseDown(1, mousex, mousey); SetCapture(hWnd); break;
    case WM_RBUTTONUP:        mouseUp(1, mousex, mousey); ReleaseCapture(); break;

    case WM_LBUTTONDOWN:      mouseDown(0, mousex, mousey); SetCapture(hWnd); break;
    case WM_LBUTTONUP:        mouseUp(0, mousex, mousey); ReleaseCapture(); break;

    case WM_MBUTTONDOWN:      mouseDown(2, mousex, mousey); SetCapture(hWnd); break;
    case WM_MBUTTONUP:        mouseUp(2, mousex, mousey); ReleaseCapture(); break;

      case WM_INPUT: 
      {
          UINT dwSize = sizeof(RAWINPUT);
          static BYTE lpb[sizeof(RAWINPUT)];

          GetRawInputData((HRAWINPUT)lParam, RID_INPUT, lpb, &dwSize, sizeof(RAWINPUTHEADER));

          RAWINPUT* raw = (RAWINPUT*)lpb;

          if (raw->header.dwType == RIM_TYPEMOUSE) 
          {
              int xPosRelative = raw->data.mouse.lLastX;
              int yPosRelative = raw->data.mouse.lLastY;
              //printf("raw mouse [%d] [%d] \n", xPosRelative, yPosRelative );

              rawMouseX += xPosRelative;
              rawMouseY += yPosRelative;
          } 
          break;
      }


    //case WM_ACTIVATEAPP: break;

    //sticky keys: Macrohards solutions is directly editing 
      //your system values for disable
      //so if the game crashes things get interesting
     //https://msdn.microsoft.com/en-us/library/windows/desktop/ee416808%28v=vs.85%29.aspx
    // for now we just assume this is not the very first game
    // some poor sod decided to install

    //return minimum size of window allowed
      case WM_GETMINMAXINFO:
        {
          //warning
          //this is minimum window not 
          //minimum canvas
          LPMINMAXINFO lpMMI = (LPMINMAXINFO)lParam;
          lpMMI->ptMinTrackSize.x = minWidth;
          lpMMI->ptMinTrackSize.y = minHeight;
        }
      break;

      case WM_MOVE:
        calcWrapCenter();
        dirtyWindow = true;
      break;
    case WM_SIZE:   
      //don't allow resize
      //it seem to fuck things up (?)
      //printf("WM_SIZE %d %d ", LOWORD(lParam), HIWORD(lParam));
      windowResized( LOWORD(lParam), HIWORD(lParam) );
      break;
    };//swend



    return DefWindowProc(hWnd, msg, wParam, lParam);
  }//windowproce


  //how old is my winuser.h?
#define WS_EX_COMPOSITED 0x02000000L


  //http://forums.codeguru.com/showthread.php?t=283606
  static bool makeWindow(HWND &hWnd, int ww_=640, int wh_=480)
  {


    //  HWND hWnd;
    DWORD dwExWindowStyle;
    DWORD dwWindowStyle;
    WNDCLASS wcWindowClass;


    wcWindowClass.style         = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wcWindowClass.lpfnWndProc   = WndProc;
    wcWindowClass.cbClsExtra    = 0;
    wcWindowClass.cbWndExtra    = 0;
    wcWindowClass.hInstance     = GetModuleHandle(NULL);
    wcWindowClass.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    wcWindowClass.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wcWindowClass.hbrBackground =  (HBRUSH)GetStockObject(BLACK_BRUSH); //NULL;
    wcWindowClass.lpszMenuName  = NULL;
    wcWindowClass.lpszClassName = "xwinWindow";

    try {    RegisterClass(&wcWindowClass); }
    catch (...) { return false; }

    dwExWindowStyle = WS_EX_APPWINDOW | WS_EX_TOPMOST; // | WS_EX_COMPOSITED; // | WS_EX_WINDOWEDGE;
    dwWindowStyle = WS_OVERLAPPEDWINDOW; //| WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
   // dwWindowStyle &= ~WS_THICKFRAME;
   // dwWindowStyle &= ~WS_MAXIMIZEBOX;

    //todo -- get rid of maximise button (?)
    //or make it do something else (?)
    RECT    WindowRect;      
    WindowRect.left=(long)0;      
    WindowRect.right=(long)ww_; //640;  
    WindowRect.top=(long)0;      
    WindowRect.bottom=(long)wh_;//480;


    ///CENTER WINDOW
    int screenw;    int screenh;    int pw;    int ph;
    screenw = ww_;     screenh = wh_;     pw = 0;    ph = 0;

    GetDesktopResolution(screenw, screenh);
    pw = (screenw / 2) - (ww_ / 2);    ph = (screenh / 2) - (wh_/2);


    //printf("screenwidht  %d %d  --  %d %d \n ", screenw, screenh, pw, ph);
    //
    //  WindowRect.left += pw;
    //  WindowRect.right += pw;
    //



    canvasWidth = ww_;    canvasHeight = wh_;

    AdjustWindowRectEx(&WindowRect, dwWindowStyle, FALSE, dwExWindowStyle );

    printf("windowrect %d %d %d %d \n", WindowRect.left, WindowRect.right, WindowRect.top, WindowRect.bottom  );

    hWnd = CreateWindowEx(
      dwExWindowStyle, 
      "xwinWindow", 
      "", 
      dwWindowStyle,
      pw, ph, 
      abs(WindowRect.right) + abs( WindowRect.left), 
      abs(WindowRect.bottom) + abs( WindowRect.top), 
      HWND_DESKTOP, NULL, GetModuleHandle(NULL), NULL);

    // HWND_DESKTOP  is 0 so NULL is perfectly fine

    ShowWindow(hWnd, SW_SHOW);
    SetForegroundWindow(hWnd);
    SetFocus(hWnd);

    return true;
  }//makewindow






  static bool setupOpenGL(HDC &hDeviceContext, HGLRC &hRenderContext, HGLRC &hSharedContext, int pixformat = 0) 
  {
    PIXELFORMATDESCRIPTOR pfd;

    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR); // Set the size of the structure
    pfd.nVersion = 1; //always 1
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER; 
    pfd.iPixelType = PFD_TYPE_RGBA; //only 32bit is supported by xwin
    pfd.cColorBits = 24; //exclude 8 for alpha for 32bit -- so 24 is correct 
    pfd.cDepthBits = 24; 
    pfd.dwLayerMask = PFD_MAIN_PLANE; 
    pfd.cAccumBits = 0;
    pfd.cStencilBits = 8;

    if ( pixformat == 0)
    {
      pixformat = ChoosePixelFormat(hDeviceContext, &pfd);
      if (pixformat == FALSE) {  return false;  }
    }//endif
      
    if (SetPixelFormat(hDeviceContext, pixformat, &pfd) == FALSE) {    return false;  }

    //hRC

    //HGLRC 
    hRenderContext = wglCreateContext( hDeviceContext );
    hSharedContext = wglCreateContext( hDeviceContext );

     //make shared context for threads doing background work
      BOOL success = wglShareLists(hRenderContext, hSharedContext);
      if (success == false)
      { wglDeleteContext(hSharedContext);  hSharedContext = NULL; }
      else { printf("shared context enabled \n"); }

    wglMakeCurrent( hDeviceContext, hRenderContext );


    //set gl hints
    //http://www.opengl.org/sdk/docs/man/xhtml/glHint.xml

    //  glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_FASTEST);

/*
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);  
    glFinish();
    SwapBuffers(hDeviceContext);
*/
    return true; //success

  }  //setopengl
  ////////////////////////////////////////////

/*

  static float dx = 0;

  void debugDraw(void)
  {

    dx += 0.1f;
    if (dx >= 1) { dx= -1;}

    //Viewport(0,0,200,200);
    glClearColor(1.0,1.0,1.0,0);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);   

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 640.0f/480.0f, 0.1, 300);
    gluLookAt(1,0,5, 0,0,0, 0,1,0);
    // glOrtho(1,-1,-1,1, -1,1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glPointSize(3);

    glColor3f(0,0,0);
    glBegin(GL_POINTS);
    glVertex3f(dx, 0, 0);
    glEnd();

    glFlush();


    xwinSwapBuffer();
  }//debdraw

*/

  void xwinSetSharedContext(void)
  {
    if (gSharedRenderContext == NULL) { return; }
    wglMakeCurrent(gDeviceContext, gSharedRenderContext);
  }//setshared

  void xwinSetMainContext(void)
  {
    if (gRenderContext == NULL) { return; }
    wglMakeCurrent(gDeviceContext, gRenderContext);
  }//setshared



  static POINT getWinCenter(void)
  {
    POINT pt;
    pt.x = winWidth / 2;
    pt.y = winHeight / 2;
    ClientToScreen(gHwnd, &pt);
    //pt.x += winWidth / 2;
    //pt.y += winHeight / 2;
    return pt;
  }//getcneter



  void xwinKillWindow(void)
  {
    if (!gHwnd) { return; }
    //deleteWindow(gHwnd);
    xwinShowCursor(true);

    DestroyWindow(gHwnd);

    HINSTANCE  hInstance;
    hInstance  = GetModuleHandle(NULL);
    UnregisterClass("xwinWindow",hInstance);

  }//killwin

  void xwinKillContext()
  {  

    if (gDeviceContext) 
    {
      ReleaseDC(gHwnd, gDeviceContext);
      gDeviceContext=NULL;
    }//endif

    wglMakeCurrent(NULL, NULL);
    wglDeleteContext(gRenderContext);
    wglDeleteContext(gSharedRenderContext);

    gDeviceContext=NULL; 
    gSharedRenderContext=NULL; 


  }//killcont




  void xwinExit(void)
  {
    printf("xwinExit \n");

    xwinShowCursor(true);
    resetScreen();

    xwinKillContext();
    xwinKillWindow();


    //  PostQuitMessage (0);

    exit(0);
  }//exit



  void xwinUpdate(void)
  {
    //peek messages

    //prob .. only should update/render when there is no message received
    //otherwise we end up processing them one by one in 60 fps
    //other idea.. try to process a crazy amount of messages at once
    //i want to avoid making a seperate thread for this
    // (lets just hope no one will press 4096 keys at once or something)

    //http://msdn.microsoft.com/en-us/library/windows/desktop/ms644943%28v=vs.85%29.aspx

    MSG  msg; 
    int i;
 
    //note -- need to be updated on drawing (not handled by xwin)
    keyTime += 1; //for keypress 
    drawTime = keyTime;
 
    for (i = 0; i < 4096; i++)
    {
      if (PeekMessage(&msg, gHwnd, 0, 0, PM_REMOVE))
      {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
      }
      else 
      {return;}
    }//nexti

   
  }//update



  void xwinSwapBuffer(void)
  {
    
    if (gDeviceContext == NULL)  { return; }
    SwapBuffers(gDeviceContext);
  }//swapbuffer


  void xwinError(const char * msg)
  {
    MessageBox(NULL, "Error",  msg , MB_ICONERROR);
  }//xwinerror



  void xwinSetWinTitle(const char * title)
  {
    SetWindowText(gHwnd, (LPCSTR) title);
  }//setwintitle




  int xwinInit(int w, int h, int pformat)
  {

    GetDesktopResolution(desktopWidth, desktopHeight);

    //todo -- get rid of old window first

    //setup window
    if ( makeWindow(gHwnd, w, h) == false) 
    { xwinError("Couldn't create window"); return 0;}

    gDeviceContext = GetDC(gHwnd);

    if ( setupOpenGL(gDeviceContext, gRenderContext, gSharedRenderContext, pformat) == false)
    { xwinError("Couldn't init OpenGL"); xwinKillWindow(); return 0;}

    return 1;
  }//init


  
  void xwinSetFullScreen(void)
  {
    int screenw;        int screenh;
     GetDesktopResolution(screenw, screenh);
     setFullScreen(gHwnd, screenw, screenh);
    Sleep(50);
  }//setfull

  void xwinSetWindowSize(int wx, int wy)
  {
      ShowWindow(gHwnd, SW_RESTORE);
      setWindow(gHwnd,wx, wy);
    Sleep(10);
  }//setwindow


  void xwinMakeDir(const char * dirName)
   {
     CreateDirectoryA( dirName , NULL);
   }
 #ifndef HID_USAGE_PAGE_GENERIC
    #define HID_USAGE_PAGE_GENERIC         ((USHORT) 0x01)
    #endif
    #ifndef HID_USAGE_GENERIC_MOUSE
    #define HID_USAGE_GENERIC_MOUSE        ((USHORT) 0x02)
    #endif


 static bool rawMouseOk = false;

  bool isRawMouseEnabled(void)
  {
    return rawMouseOk;
  }//rawenabled

  void xwinRegRawMouse(void)
  {
 
    RAWINPUTDEVICE Rid[1];
    Rid[0].usUsagePage = HID_USAGE_PAGE_GENERIC; 
    Rid[0].usUsage = HID_USAGE_GENERIC_MOUSE; 
    Rid[0].dwFlags = RIDEV_INPUTSINK;   
    Rid[0].hwndTarget = gHwnd;
    if (RegisterRawInputDevices(Rid, 1, sizeof(Rid[0])))
    {
      printf("raw mouse ok \n");
      rawMouseOk = true;
    }

  }//regrawmouse

};//xwin//namespaceend
