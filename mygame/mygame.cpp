
#pragma warning (disable : 4786)
#pragma warning (disable : 4996) //deprecated 
#pragma warning (disable : 4244) //integer conversion 
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch
 
#include <string>
#include <vector>
#include <map>

#include "../gamex/pugixml/pugixml.hpp"
#include "../gamex/oglExt.h"
#include "../gamex/xWin.h"
#include "../gamex/xKey.h"
#include "../gamex/xDraw.h"
#include "../gamex/xMath.h"
#include "../gamex/xSegmentBox.h"
#include "../gamex/xRand.h"
#include "../gamex/xSkin.h"
#include "../gamex/xAdvFont.h"
#include "../gamex/xImage.h"
#include "spr/xSprite.h"
#include "spr/xPart.h"
#include "spr/xScreen.h"

#include "defines.h"

extern int conMode;

bool isKeyDown(int k)  { return xwin::isKeyDown(k) && conMode == 0; }
bool isKeyPress(int k) { return xwin::isKeyPress(k) && conMode == 0; }

 #include "../gamex/xSound.h"

#include "xDemo.h"
#include "../gamex/zip/xCompData.h"

#include "actor/xActLib.h"


#include "mdx/xLumpBox.h"
#include "mdx/xColOb.h"
#include "mdx/xColMdx.h"
#include "mdx/xColMesh.h"
#include "mdx/xMeshLib.h"
#include "mdx/xSkel.h"
#include "mdx/xVecMdx4.h"
#include "mdx/xAnimMesh.h"
#include "mdx/xDynMesh.h"

//#include "mdx/xWalker3.h"

#include "map/xRaw.h"
#include "map/xPath.h"

#include "xDynSkin.h"



#include "fx/xActBatch.h"
#include "fx/xSolidMesh.h"
#include "fx/xWaterBatch.h"
#include "fx/xBeamBatch.h"
#include "fx/xSprBatch.h" //additive sprite
#include "fx/xSkyBox.h"
#include "fx/xSkyPlane.h"
#include "fx/xRipple.h"


#include "fx/xDecalList.h"


#include "../gamex/zip/xZipLib.h"
#include "fx/xCubeSkin.h"

#include "mygame_sound.h"

#include "save/xSaveGame.h"
#include "save/xSaveSlot.h"


#include "xRat.h"
//#include "xLineBox.h"


#include "xScript.h"
#include "xSubScript.h"
#include "xConsole.h"


#include "xKeyConfig.h"
#include "xMenu.h"

#include "map/xMap.h"

#include "xWalk5.h"

#include "xDepthTest.h"
#include "fx/xFlare.h"
#include "fx/xChunk.h"

#include "xGlobChunk.h"



extern bool bDebug;
extern bool bRelease; //no icon found in dir
extern int gExit;  //set to 1 to exit app
extern bool hasMultiSamp; //antialias support
extern std::string cmdLine;


void initGame(void); 
void pauseGame(void) { menuMode = 1; }
void resumeGame(void) {}
void updateGame(void);



#include "mygame_filelist.h"
#include "mygame_objanim.h"
#include "mygame_vecmesh.h"
#include "mygame_drawhelp.h"


extern void loadConfig(void);
extern void saveScreenShot(std::string fname, bool mini);
extern std::string getNextScreenName(std::string fname);
extern bool isDataExist(std::string fname);

extern xDynSkin shadSkin;
extern xRand mrand;
extern int gt;
extern std::map <std::string, int> mapActName; 



#include "mygame_initgame.h"



void addHudMsg(std::string str){  printf("%d hudmsg: %s \n", gt,  str.c_str() ); }

/*
void addDebugPart(float ax, float ay, float az, float cr)
{
  xPart * p;
  p = wpart.addPartSpr(0, ax,ay,az, 0,0,0, 100.0f);
  p->rgba[0] = cr;
}//adddebug
*/


extern void startChromeDraw(void);
extern void endChromeDraw(void);
extern void drawCamSpr(xSprite * spr, float ax, float ay, float az, float r, float ang);

extern int curGun;

extern bool seeCast(float ax, float ay, float az, float bx, float by, float bz);
extern bool rayCast(float ax, float ay, float az, float bx, float by, float bz);


#include "save/xSaveCreateact.h"

#include "wactor/wactor_xDecal.h"
#include "wactor/wactor_xDecalMover.h"
#include "wactor\wactor_xSkelDecal.h"
#include "wactor\wactor_xObjDecal.h"
#include "wactor\wactor_xLight.h"

#include "wactor/wactor_xSticky.h"

#include "mygame_linetest.h"



#include "mygame_dispkeys.h"

#include "mygame_shadow.h"

//xgame interface
#include "xgame/xgame_interface.h"

#include "mygame_sysglob.h"

#include "mygame_setglob.h"
#include "mygame_proccmd.h"
#include "mygame_draw.h"
#include "mygame_linkactor.h"
#include "mygame_loadactor.h"
#include "mygame_resetgame.h"

//xgame other
#include "xgame/xgame_other.h"






extern void disableLight(void);

extern void startSphereMap(void);
extern void endSphereMap(void);
///////////////////////////////////////////


#include "mygame_demo.h"
#include "mygame_control.h"
#include "mygame_gameupdate.h"
#include "mygame_gamerender.h"


///////////////////////////////////////////

static int statUpdate = 0;
static int statRender = 0;
static int statSwap = 0;
static int frameTime = 0;
static int hiSkip = 0;
static int statSkip = 0;

bool bStats = false;
///////////////////////////////////////////

void updateGame(void) 
{
//  xActor * a; 
  int num; int i; float ax,ay,az;

 // if (menuMode == 0 && gameState == -1) { gameState = 0; resetGame(); }

//debug // nah, not cause of slow render
 //hasMultiSamp = false;

  // static bool bFirstRun = true;
  // if (bFirstRun)  { bFirstRun = false; if (bDebug) { resetGame(); } }

   setListener(camPos.x, camPos.y, camPos.z, camOri.getFrontX(), camOri.getFrontY(), camOri.getFrontZ() );
   updateMusic();
   updateFeedAmb();
   updateSound();

  if (gameState != 0)
  {
    // 0 in game
    // -5 ending 

    //-9  map not found

    //debug ending
    if (gameState == -12)
    { upGame = 0; showGame = 0; }

    //demo not found
    if (gameState == -11)
   { upGame = 0; showGame = 0; bDemo = true; }
   //todo -- go to demo mode .. ?
   if (gameState == -10)
   { 
      startMus("industrialchasm");
     upGame = 0;
     showGame = 0;
     bDemo = false; 
     gameState = -6;
   }//endif3
 
   //resetgame
   if (menuMode == 0 && gameState == -1)
   { gameState = 0; resetGame(); bDemo = false; } 
   //next level
   else if (menuMode == 0 && gameState == -2) 
   { gameState = 0; loadGameMap(); saveMapStartItem(); } 
   //restart level
   else if (menuMode == 0 && gameState == -7)
   { gameState = 0; loadGameMap(); /*loadMapStartItem();*/ } 

   //next level with fade out
   if (gameState == -3) { gameFade += 0.03f; if (gameFade>=1.0f) { gameState = -2; } } 

   //restart level with fade out (after game over)
   if (gameState == -8) { gameFade += 0.06f;  if (gameFade>=1.0f) { loadMapStartItem(); gameState = -7; } } 

   //end game after fade out (-5 ending)
   if (gameState == -25) 
   {
     gameFade += 0.007f;  
     if (gameFade>=1.0f) 
     {
       ending.reset();
       startMus("youknowwhatimean");
       gameState = -5; 
     } 
   }//endif

   //start demo
   if (gameState == -6)   {  nextDemo();   }

  } else if (gameFade > 0.0f) { gameFade -= 0.01f;  }


  if ((isKeyDown(KEY_G)||isKeyDown(KEY_J)) && bDebug)   { debugView = true; }
  else { debugView = false; }

  updateAspect();
  updateEsc();
  updateControl();


  
  
///////////////////////////////////////////////////////
  frameTime += 1;

  int t;
  t = statUpdate + statRender + statSwap;
  if (frameTime < 15) { hiSkip = 0; }
  if (t > hiSkip) { hiSkip = t; }
  if (t < hiSkip) { hiSkip -= 1; if (hiSkip<=t) {hiSkip=t;}}
  if (menuMode >= 1) { frameTime = 0; }

  t = 0;
  t = (hiSkip + 1) / 16;

  if (t == 3) { t = 4; }
  if (t == 2) { t = 3; }
  if (t == 1) { t = 2; }
  if (t > 4)  { t = 4; }

  //reset skip after map load
  if (gt < 5) { hiSkip = 0; t = 2;  }

  statSkip = t;

  int beginSwap = 0;

 if ((menuMode == 1 || t == 0 || (frameTime % t == 0)) )
  {

    t = xwin::xwinGetTime();
    renderWorld();
    renderMenu();
    glFlush();

    statRender = xwin::xwinGetTime() - t;

          if (bStats || (bDebug && isKeyDown(KEY_H)))
          {
            float ax, ay;
            ax = 320; ay = 16;
            drawLabel(ax, ay, 12, makeStr("skip %d  hiskip %d", statSkip, hiSkip ) ); ay += 12;
            drawLabel(ax, ay, 12, makeStr("update %d ", statUpdate ) ); ay += 12;
            drawLabel(ax, ay, 12, makeStr("render %d ", statRender ) ); ay += 12;
            drawLabel(ax, ay, 12, makeStr("swap %d ",   statSwap ) ); ay += 12;

          }//endif3

          beginSwap = 1;
 }//endif
///////////////////////////////////////////////////////





  t = xwin::xwinGetTime();
   updateWorld();
  statUpdate = xwin::xwinGetTime() - t;


 ///glFinish(); // glFlush(); 
  if (beginSwap >= 1)
  {
   t = xwin::xwinGetTime();
      xwin::xwinSwapBuffer(); 
   statSwap = xwin::xwinGetTime() - t;
  }//endif

   //if (bDebug && isKeyDown(KEY_J)){Sleep(100); }


}//updategame



