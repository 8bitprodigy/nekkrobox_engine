
#pragma once


//#undef MMNOTIMER
//#undef WIN32_LEAN_AND_MEAN

// https://docs.microsoft.com/en-us/cpp/porting/modifying-winver-and-win32-winnt?view=msvc-160
//XP
#define _WIN32_WINNT 0x0501
//need to include before opengl
#include <windows.h>
#include <winuser.h>
#pragma comment (lib, "winmm.lib")
//#include <GL/glut.h>   
//#include "glext.h"


#include "ogl/gl.h"
//#include "ogl/glu.h"
#include "ogl/glext.h"
#include "ogl/wglext.h"

#pragma comment (lib, "gamex/ogl/opengl32.lib")
//#pragma comment (lib, "gamex/ogl/glu32.lib")
 


