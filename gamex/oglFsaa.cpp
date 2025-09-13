
#pragma warning (disable : 4786)

#include <string>
#include "oglFsaa.h"


//   glEnable(GL_MULTISAMPLE_ARB);	
//   glDisable(GL_MULTISAMPLE_ARB);

//http://nehe.gamedev.net/tutorial/fullscreen_antialiasing/16008/
#define WGL_SAMPLE_BUFFERS_ARB  0x2041
#define WGL_SAMPLES_ARB     0x2042

namespace extFsaa {

  int format2x = 0;
  int format4x = 0;

  void checkFsaaSupport(HWND * hwnd)
  {
   std::string strExt; strExt = (char const *) glGetString( GL_EXTENSIONS );
   bool hasMulti;  hasMulti = strExt.find_first_of("WGL_ARB_multisample") != std::string::npos;
   //printf("hasmulti %d \n", hasMulti ? 1 : 0);
   if (hasMulti == false) { return; }
   
   PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB = (PFNWGLCHOOSEPIXELFORMATARBPROC)wglGetProcAddress("wglChoosePixelFormatARB");
   printf("choosepixel %p \n", wglChoosePixelFormatARB);
   if (wglChoosePixelFormatARB == 0) { return; }
   
   HDC hDC = GetDC(*hwnd);

    int    pixelFormat;  int    valid;  UINT  numFormats;
    float  fAttributes[] = {0,0};
    int iAttributes[] =
    {
      WGL_DRAW_TO_WINDOW_ARB,GL_TRUE,
      WGL_SUPPORT_OPENGL_ARB,GL_TRUE,
      WGL_ACCELERATION_ARB,WGL_FULL_ACCELERATION_ARB,
      WGL_COLOR_BITS_ARB,24,
      WGL_ALPHA_BITS_ARB,8,
      WGL_DEPTH_BITS_ARB,24,
      WGL_STENCIL_BITS_ARB,0,
      WGL_DOUBLE_BUFFER_ARB,GL_TRUE,
      WGL_SAMPLE_BUFFERS_ARB,GL_TRUE,
      WGL_SAMPLES_ARB,4,
      0,0
    };
   
    valid = wglChoosePixelFormatARB(hDC,iAttributes,fAttributes, 1, &pixelFormat, &numFormats);
    if (valid && numFormats >= 1)  { format4x = pixelFormat; } 
   
    iAttributes[19] = 2;
    valid = wglChoosePixelFormatARB(hDC,iAttributes,fAttributes, 1, &pixelFormat, &numFormats);
    if (valid && numFormats >= 1)  { format2x = pixelFormat; } 
   
  }//checkfsaa

};//extfsaa


//from w20
/*
static void checkMulti(void)
{
 //PROC wglGetExtString = wglGetProcAddress("wglGetExtensionsStringARB");
 std::string strExt;
 strExt = (char const *) glGetString( GL_EXTENSIONS );
 bool hasMulti; 
 hasMulti = strExt.find_first_of("WGL_ARB_multisample") != std::string::npos;
 printf("hasmulti %d \n", hasMulti ? 1 : 0);
 if (hasMulti == false) { return; }

 PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB = (PFNWGLCHOOSEPIXELFORMATARBPROC)wglGetProcAddress("wglChoosePixelFormatARB");
 printf("choosepixel %p \n", wglChoosePixelFormatARB);
 if (wglChoosePixelFormatARB == 0) { return; }

 HDC hDC = GetDC(xwin::gHwnd);

  int    pixelFormat;
  int    valid;
  UINT  numFormats;
  float  fAttributes[] = {0,0};
  int iAttributes[] =
  {
    WGL_DRAW_TO_WINDOW_ARB,GL_TRUE,
    WGL_SUPPORT_OPENGL_ARB,GL_TRUE,
    WGL_ACCELERATION_ARB,WGL_FULL_ACCELERATION_ARB,
    WGL_COLOR_BITS_ARB,24,
    WGL_ALPHA_BITS_ARB,8,
    WGL_DEPTH_BITS_ARB,24,
    WGL_STENCIL_BITS_ARB,0,
    WGL_DOUBLE_BUFFER_ARB,GL_TRUE,
    WGL_SAMPLE_BUFFERS_ARB,GL_TRUE,
    WGL_SAMPLES_ARB,4,
    0,0
  };
  // Our Pixel Format With 4 Samples Failed, Test For 2 Samples
  //iAttributes[19] = 2;

  valid = wglChoosePixelFormatARB(hDC,iAttributes,fAttributes, 1, &pixelFormat,&numFormats);
 
  // If We Returned True, And Our Format Count Is Greater Than 1
  if (valid && numFormats >= 1)
  {
    printf("multisample 4x supported \n");
    //arbMultisampleSupported = true;
    //arbMultisampleFormat = pixelFormat;  
    //return arbMultisampleSupported; 
    
    //int arbMultisampleFormat = pixelFormat;
    xwin::xwinKillContext();
    xwin::xwinKillWindow();
    xwin::xwinInit(640, 480, pixelFormat);
  }
  
}//checkmulti
*/


