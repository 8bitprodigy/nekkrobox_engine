

#pragma once


//game globals 
//save these
//there is only one of these 
//should be accessible anywhere
//anytime


gamex::xVec3f camPos;
gamex::xQuat camOri;
float camFov = 60.0f;
float camAspect = 1.33f;
float camNear = 1.0f;
float camFar = 16384.0f;
float sprMat[16] = {0}; //no need to save

int aimWait = 0;
float camPitch = 0.0f;
float camYaw = 0.0f;
//int skinLight = 16;
//int showSky = 1;
//int showEdge = 0;
int showGame = 1; 
 int nightView = 0;
 int showGun = 1; 
 int showHud = 1; 
 int showBone = 0;
 int mouseLook = 1;
bool waterDraw = false; //check if saved
bool warpDraw = false; //zoomed in warp
bool acidDraw = false; // is it need to be saved..?
float waterWarp = 0.0f;//check if saved
float waterRgba[4] = { 1.0f,1.0f,1.0f,1.0f }; //check if saved
int waveSkin = 25; //check if saved
int noiseSkin = 25; //check if saved
int upGame = 1; 

float fadeOut = 1.0f; 

int mapDone = 0;

bool bDemo = false; //no save(?)


std::string firstMap = "map1"; //map to load on game reset // no need to save
std::string mapName = "map_empty"; //map to load/loaded

std::string mapTitle = "title";  //title of the map
std::string mapBgm = "bgm00";    //background music 





//game values 
//should be saved

xRand mrand;
xRand fxrand;  //no need to be saved 
int gt = 0;
int gameState = 0;


int playerId = -1;


int gameOver = 0;

bool debThird = false;  //third person view

//check if saved
float gameFade = 0;
//int gunMenuVis = 0;
int waterMode = 0;
int dispKeys = 0;


gamex::xVec3f playerStart;
int focusId = -1; 
int ladderId = -1;
int focusHold = 0; //still holding key after use
int runMode = 0; //running (cannot fire or use while running)
int underAir = 0; //underwater air
int maxUnderAir = 500; //max frames under water till hurting starts

int camId = -1; 
int altZoom = 0;
float playerZoom = 0.0f;
float zoomFov = 50.0f; //todo -- reset at mapstart
int lastAlert = 0; //last sound from player

int quakeTime = 0; //amount of quake left
float quakePow = 0.0f; //0-1.0 current amount of quake

int painTime = 0;  //red flash on pain
float painAlpha = 0.0f;

int hpTime = 0;  //hp pickup fx
int armorTime = 0;  //armor pickup fx
int ammoTime = 0; //ammo pickup fx

int itemTime = 0;  //blue flash on item pickup
float itemAlpha = 0.0f;

int teleTime = 0; //teleport fx
float teleAlpha = 0.0f;


bool hasRedKey = false;

int msgTime = 0;
float msgAlpha = 0.0f;
std::string msgBig;

void showMsg(std::string msg)
{
  msgBig = msg;
  msgTime = 50;
}//showmsg

void drawMsgLabel(void)
{
  if (msgAlpha <= 0.0f) { return; }
  if (menuMode != 0) { return; }
  if (bDemo) { return; }

  float ax, ay;
  ax = 320; ay = 64;
  bigFont.alignMode = 1;
   setSkin(bigFont.skinid); 
    glColor4f(0,0,0,msgAlpha); bigFont.writeStr(ax+2,ay+2, msgBig, 16);
    glColor4f(1,1,1,msgAlpha); bigFont.writeStr(ax,ay, msgBig, 16);
  bigFont.alignMode = 0;
}//label

void updateMsg(void)
{
 if (msgTime > 0)
  {
    msgTime -= 1;
    msgAlpha += 0.25f;
    if (msgAlpha > 1.0f)
    { msgAlpha = 1.0f; }
  }
  else {
     msgAlpha -= 0.1f;
     if (msgAlpha<0.0f) 
     { msgAlpha = 0.0f;}
  }//endif
}//updatemsg


extern void setGameItem(xSaveInfo * xs);
extern void setGameGun(xSaveInfo * xs);
extern void setGlobChunk(xSaveInfo * xs);
extern void setEvent(xSaveInfo * xs);
//extern void setSay(xSaveInfo * xs);
//extern void saveLoadVal(xSaveInfo * xs);
//extern void setExtraAnimSkin(xSaveInfo * xs);

extern void resetHudGun(void);

//todo -- there should be a reset glob game start
//reset every map start
void resetGlobMapStart(void)
{
 playerZoom = 0.0f;
 zoomFov = 25.0f;
 lastAlert = 0;
 
 quakeTime = 0;
 quakePow = 0.0f;
  
 painTime = 0;
 painAlpha = 0.0f;

 itemTime = 0;
 itemAlpha = 0.0f;

 teleTime = 0;
 teleAlpha = 0.0f;

 hasRedKey = false;

 underAir = 0;
 maxUnderAir = 500;

 msgTime = 0;
 msgAlpha = 0.0f;

 resetGameGlobMapStart();
 resetAltSkin();

}//reset


//special -- loaded and saved first before all other globals 
void setMapName(xSaveInfo * xs) { xs->setStr("mapName", mapName); }

void setGlob(xSaveInfo * xs)
{
 
  //save chunk particles
  setGlobChunk(xs);

  //save ingame variables
  setGameGlob(xs);

  //save actor names
  xs->setMapInt("mapActName", &mapActName);


  //important globals

  xs->setInt("playerId", playerId);
  xs->setVec3f("playerStart", playerStart);
  
  xs->setIntAdv("focusId", focusId, -1);
  xs->setIntAdv("ladderId", ladderId, -1);
  xs->setIntAdv("focusHold", focusHold, -1);
  xs->setIntAdv("camId", camId, -1);
  xs->setInt("altZoom", altZoom);
   xs->setFloat("playerZoom", playerZoom);
   xs->setFloat("zoomFov", zoomFov);
  xs->setInt("lastAlert", lastAlert);
 
  xs->setInt("runMode", runMode);
  xs->setInt("underAir", underAir);
  xs->setInt("maxUnderAir", maxUnderAir);

  xs->setInt("gt", gt);
//  xs->setInt("curId", curId); //saved loaded in xsavegame.cpp
  xs->setInt("mrand_high", mrand.high);
  xs->setInt("mrand_low",  mrand.low);

  xs->setVec3f("camPos", camPos);
  xs->setQuat("camOri", camOri);
  xs->setFloat("camFov", camFov);
  xs->setFloat("camPitch", camPitch);
  xs->setFloat("camYaw", camYaw);
    xs->setInt("aimWait", aimWait);    //no need to save
    xs->setFloat("mvx", mvy);
    xs->setFloat("mvy", mvy);

  //mapname saved in seperate func
  //firstmap not saved
  xs->setStr("mapTitle", mapTitle);
  xs->setStr("mapBgm", mapBgm);


  xs->setInt("skinLight", skinLight);

    xs->setInt("showSky", showSky);
    xs->setInt("showGame", showGame);
    xs->setInt("nightView", nightView);
    xs->setInt("showGun", showGun);
    xs->setInt("showHud", showHud);

    xs->setInt("mouseLook", mouseLook);

    xs->setBool("waterDraw", waterDraw);
    xs->setBool("warpDraw", warpDraw);
    xs->setFloat("waterWarp", waterWarp);
    xs->setInt("waveSkin", waveSkin);
    xs->setFloat("waterRgba0", waterRgba[0]);
    xs->setFloat("waterRgba1", waterRgba[1]);
    xs->setFloat("waterRgba2", waterRgba[2]);
    xs->setFloat("waterRgba3", waterRgba[3]);

    xs->setInt("noiseSkin", waveSkin);


    xs->setInt("upGame", upGame);
    xs->setFloat("fadeOut", fadeOut);
    xs->setInt("mapDone", mapDone);

    xs->setInt("dispKeys", dispKeys);
    

  xs->setDecalList("decalList",  &decalList);
  xs->setDecalList("skelDecalList",  &skelDecalList);
  xs->setDecalList("stickyList", &stickyList);
  xs->setDecalList("gibList", &gibList);

  xs->setInt("fxrand_high", fxrand.high);
  xs->setInt("fxrand_low",  fxrand.low);



  xs->setInt("gameOver", gameOver);
  xs->setIntAdv("gameState", gameState, 0);
  xs->setFloat("gameFade", gameFade);


 

  xs->setInt("quakeTime", quakeTime);
  xs->setFloat("quakePow", quakePow);

  xs->setInt("painTime", painTime);
  xs->setFloat("painAlpha", painAlpha);

  xs->setInt("itemTime", painTime);
  xs->setFloat("itemAlpha", painAlpha);

  xs->setInt("hpTime", hpTime);
  xs->setInt("armorTime", armorTime);
  xs->setInt("ammoTime", ammoTime);

  
  xs->setInt("teleTime", teleTime);
  xs->setFloat("teleAlpha", teleAlpha);
  
  xs->setBool("hasRedKey", hasRedKey);

  xs->setInt("msgTime", msgTime);
  xs->setFloat("msgAlpha", msgAlpha);
  xs->setStr("msgBig", msgBig);


}//setglob










