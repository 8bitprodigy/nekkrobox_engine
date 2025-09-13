

#pragma once

extern void resetGun(void);
extern void loadGameMap(void);
extern void resetGameItems(void);
extern void saveMapStartItem(void);
extern void loadMapStartItem(void);

//todo -- this should be resetting the game itself
//instead of reseting for map 
void resetGame(void)
{
  //todo -- set start map 
  //mapname = whatever

 
  resetGameGlobGameStart();

  bDemo = false;
  gameFade = 1.0f;
  gameOver = 0;
  //gameState = 0;

  upGame = 1; 
  showGame = 1;


  camPos = 0;
  camOri.reset();
  camYaw = 0; camPitch = 0;
  

  //loadGameMap();
  gameState = -2;

}//resetgame


void nextMap(void)
{ 

  //handled in mygame gamestate
//  saveMapStartItem();

  gameState = -3; //fade out level


  if (mapName == "map1")  { mapName = "map2"; }
  else if (mapName == "map2")  { mapName = "map3"; }
  else if (mapName == "map3") { gameState = -5; }

}//nextmap


void restartMap(void)
{
  //restore starting guns?
  //.. nah let people save for themselves
//  restoreMapStartAmmo();
  //update:
  //after defeat
  //loadMapStartItem(); restartMap();
  //
  //for loading next level
  // mapName = "nextMapName";
  // restartMap();

  
  gameState = -8; 
  return;

    /*
  loadGameMap();
  loadMapStartItem();
 */
}//restartmap


extern void loadActor(xZone * xz);

//load actors on map load
void loadActors(void)
{
 

//  mgrid.init(wmap.min.x, wmap.min.z, wmap.max.x-wmap.min.x , wmap.max.z-wmap.min.z, 256, 256);
  //better
  mgrid.init(wmap.min.x, wmap.min.z, wmap.max.x-wmap.min.x , wmap.max.z-wmap.min.z, 512.0f, 512.0f);

//  resetLink();

  xActor * a; int num; int i;
  xZone * xz; 
    for (i=0;i<numZone;i+=1)
    {
      xz = getZone(i);
      xz->id = i;
      loadActor(xz);
    }//nexti

    if (playerId<=0)
    {
      createPlayerAt(0,128,0);
    }//endif

    //run script for mapstart
     // runSub("setMover");
      runSub("onmapstart");
 

//      mapStartLinkActor();

    //call mapstart (for things done after init)
    num = vecAct.size();
    for(i=0;i<num;i+=1)
    {
      a = vecAct[i];
      a->onMapStart();
    }//nexti


}//loadactors


void clearGame(void)
{

    clearAct(&vecAct);

    mrand.setSeed(1);

    gt = 0;
    curId = 1;
    showSky = 1;
    showGame = 1;
    upGame = 1;
    mapDone = 0;


    resetActName();
    playerId = 0;
    playerStart.setValue(0,0,0);

    decalList.reset();
    stickyList.reset();
    wpart.reset();

    resetGlobChunk();

    camFov = 60;
    waterWarp = 0;
    camPos = 0;
    camPos.y = 64.0f;
    camOri.reset();

//     resetHud();

    resetHudGun();

    resetGlobMapStart();

}//cleargame

//important -- save mapstartitems 
//into savegame

//savegame or map loaded
void afterGameLoad(void)
{

  startMus("lightsout");

  //load skin for all movers with multiple skin
   runScriptFile( mapDir+"/mover.script");
   runSub("setMover");


   initAnimSkin();

   //handled in mygame state change
 //  loadMapStartItem();


   onMapLoaded();

}//afterGameLoad

void loadGameMap(void)
{

//  saveMapStartAmmo();

  clearGame();
  loadMap();
   if (gameState == -9){ return; } //no map mode
  loadActors();

 

 // runSub("onmapstart"); //done by loadactors
  
  afterGameLoad();

}//loadgamemap

void loadGameMapWithoutActor(void)
{
  clearGame();
  loadMap();

}//loadwo




//todo
void noiseAlertXZ(float ax, float ay, float az, float r, int team, int maxAlert)
{}















