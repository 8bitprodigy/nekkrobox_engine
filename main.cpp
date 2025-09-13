#pragma warning (disable : 4786)
#pragma warning (disable : 4996)

#include <math.h>
#include <stdio.h>
#include <string>

#include "gamex/xWin.h"
#include "gamex/oglExt.h"
#include "gamex/oglFsaa.h"



std::string cmdLine;

bool bRelease = false;
bool bDebug = true; //false;
int gExit = 0;



bool hasMultiSamp = false;

extern void initGame(void); 
extern void pauseGame(void);
extern void resumeGame(void); 
extern void updateGame(void);





static void exitGame(void) { gExit = 1; }
static void init(void) { initGame(); }
static void pause(void) { pauseGame(); }
static void resume(void) { resumeGame(); }
static void update(void) { updateGame(); }


#define DEBUG

#pragma comment(linker, "/subsystem:windows /ENTRY:mainCRTStartup")
int main(int argc, char**argv)
//int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine,int nCmdShow)
{
cmdLine = "nope"; 
if (argc > 1)
{
 cmdLine = argv[1]; 
 if (cmdLine.find("\"")!=-1)
 { cmdLine = cmdLine.substr(0,cmdLine.size()-1); }
}//endif

//cmdLine = lpCmdLine;

//making debug easier (but in a weird way)
//console only starts if there is an icon
//(making release easier)
FILE * f; f = fopen("debug.script", "rb");
  if (f == 0) { bDebug = false; bRelease = true; }
  else { fclose(f); bDebug = true; }


#ifdef DEBUG 
  if (bDebug)
  {
		if(AllocConsole())
		{
			freopen("CONOUT$", "wt", stdout);
			SetConsoleTitle("Debug Console");
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED);
			printf("Console is on \n");
		}//endif2
  }//endif
#endif

printf("* argc  %d argv[1] %s \n", argc,argv[1]);

  //trick needed to get sleep() to work properly on win
  //http://msdn.microsoft.com/en-us/library/windows/desktop/dd757624(v=vs.85).aspx
  timeBeginPeriod( 1 );


  //todo -- set screen size from config
	xwin::xwinInit(640, 480);

  //init antialiased window if supported
    extFsaa::checkFsaaSupport(&(xwin::gHwnd));
    if (extFsaa::format2x > 0 || extFsaa::format4x > 0)
    {
      xwin::xwinKillContext();    xwin::xwinKillWindow();
      xwin::xwinInit(640, 480, extFsaa::format4x > 0 ? extFsaa::format4x : extFsaa::format2x);
      printf("antialiasing supported %d %d \n", extFsaa::format2x, extFsaa::format4x);
      glDisable(GL_MULTISAMPLE_ARB); //turn off by default
      hasMultiSamp = true; //yay its supported
    }//endif
 
  
  //LOAD EXTENSIONS
   extOgl::getOglExtensions();

   xwin::xwinSetWindowSize(640, 480);



  //it's actually hard to find a video card nowadays that doesn't support these
  //but better safe than sorry
  //todo -- use msgbox
   //todo -- 2D games dont need these
  //  if (extOgl::extVbo == false) { printf("Error: VBO not supported \n"); return 1; }
  //  if (extOgl::extMultiTex == false) { printf("Error: MultiTexture not supported \n"); return 1; }
   //warning window if no multitexture

   //eliminate tearing in fullscreen:
   //enable vsync 
   // todo (make this toggleable? there is no performance benefit disabling it.. 
   // only need to add to options if on someones video card it goes bananas)
 

   //if (extOgl::extSwapInterval) { wglSwapIntervalEXT(1); }


	xwin::xwinSetWinTitle("Nekkrobox ");
  xwin::xwinRegRawMouse();

  unsigned int diff = 0;
  unsigned int startTime = 0;
  int state = 0;
  int ptime = 0;

  init();

  bool bRunGame; bRunGame = true;

	while (bRunGame)
	{
    if (gExit) { bRunGame = false; }

    startTime =  xwin::xwinGetTime();

		xwin::xwinUpdate(); //process win messages

		if (xwin::xwinIsMini() == false) 
		{
      if (state != 0)  { resume();  state = 0; ptime=0; }
			update();
		}
		else  //windows minimized -> dont update 
		{ 
      if (state == 0) { state = 1; pause(); }
      ptime+=1; if (ptime<2) { update(); } //give time for the pause screen to render
			xwin::xwinShowCursor(true);  
		}//endif

  
  	diff = xwin::xwinGetTime() - startTime ;

		if (diff < 0)  {diff = 0; }
		if (diff < 16) { Sleep(16 - diff); } ///limit to ~ 60fps


	
	}//wend

#ifdef DEBUG 
 FreeConsole();
#endif

	return 0;
}//main 




