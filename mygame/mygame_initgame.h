

#pragma once

#include "out.png.h"
#include "out.xfnt.h"


extern std::string firstMap;

std::string dataDir = "data/";


//maybe cache the not doing anything state?

///max decals total 512
xDecalList decalList(256);  //wall decals
xDecalList skelDecalList(128);  // skeleton decals
xDecalList stickyList(64);  //mover decals
xDecalList gibList(64);     //bodies, gibs


xCubeSkin cubeSkin;  //chrome
xCubeSkin cubeShot;  //shotgun
xCubeSkin glassCube; //glass


xDynSkin waterSkin;

//nightview render size
//#define NIGHTW 320
//#define NIGHTH 240
//#define NIGHTW 160
//#define NIGHTH 100
#define NIGHTW 256
#define NIGHTH 224


xAdvFont myFont;
xAdvFont numFont;
xAdvFont bigFont;

xFrust wfrust;


xMdx4 muzzMesh;





void shareSkin(std::string mesha, std::string meshb)
{
  xMdx4 * a;
  xMdx4 * b;
  a = getMeshByName(mesha);
  b = getMeshByName(meshb);
  if (a==0 || b == 0){return;}
  b->skin = a->skin;
}//shareskin




void loadSkyBox(int start, std::string baseName)
{
  std::string vecName[6];
    vecName[0] = baseName + "_up";
    vecName[1] = baseName + "_dn";
    vecName[2] = baseName + "_rt";
    vecName[3] = baseName + "_lt";
    vecName[4] = baseName + "_bk";
    vecName[5] = baseName + "_ft";


  std::string skyDir;
  skyDir = mapDir;
  if (isDataExist(skyDir+"/"+vecName[0]+".png")==false)
  { skyDir = dataDir+"sky"; }


  int i;
  for (i=0;i<6;i+=1)
  {
    std::string str;
    str = skyDir+"/"+vecName[i]+".png";
    setVecSkin(start+i, loadSkin(str,true,0));  
  }//nexti
}//loadskybox

void loadSky(void)
{
  //44 - 49 skybox 
  loadSkyBox(44, "sky");
}//loadsky




#ifndef XZIP_H
 unsigned int loadSkin(std::string fname, bool clamp=true, int mip=1)
 { return loadSkinFile(fname, clamp, mip); }
#endif
#ifndef XZIP_H
void loadXml(pugi::xml_document * doc, std::string fname)
{ doc->load_file(fname.c_str()); }
#endif


//#define ADDSPRFILTER -1
//#define ADDSPRFILTER 2
//#define ADDSPRFILTER 1

int sprit = 256;
void addSpr(std::string name, int mip)
{ 
  if (isDataExist(dataDir+name+".xms"))
  { addSprite(dataDir+name+".xms", dataDir+name+".png", sprit, mip); sprit += 1;  }
  else { addSprite(""+name+".xms", ""+name+".png", sprit, mip); sprit += 1;  }
}//addspr

void addSprImg(std::string name, float aw, float ah, int mip)
{ 
  if (isDataExist(dataDir+name+".png"))
  { addSingleSprite(name, dataDir+name+".png", sprit, mip, aw, ah); sprit += 1;  }
  else { addSingleSprite(name, ""+name+".png", sprit, mip, aw, ah); sprit += 1;  }
}//addsprimg

void addSprImg(std::string name, float aw, float ah)
{ 
  addSprImg(name,aw,ah,2);
}//addsprimg

#include "spr/loadAtlas.h"




void initGame(void) 
{
 
//  wzip.setFile("data.zip");
 // wzip.setFile("data.dat");
  wzip.addZip("data.dat");
  //todo -- make these directory dependent
  //.. based on command line?
  //or a selector if a data1 is found?

  wzip.addZip("data1.dat");
  wzip.addZip("data2.dat");
  wzip.addZip("data3.dat");
  wzip.addZip("data4.dat");
  wzip.addZip("data5.dat");
  wzip.addZip("data7.dat");
  wzip.addZip("data8.dat");
  wzip.addZip("data9.dat");


  xwin::xwinSetWinTitle("Nekkrobox ");
 


  //check defines.h for reserved skin id

  //default white texture
  unsigned char blank[4] = {0xFF,0xFF,0xFF,0xFF};
  setVecSkin(0,  makeSkin(blank, 1,1, true,1));
 

  //console font
//  setVecSkin(2, loadSkin("out.png",true,0));
 // loadFont(&myFont, "out.xfnt");
  setVecSkin(SKIN_CONFONT, loadSkinMem(vecData_outpng,numByte_outpng, true, 0));
  myFont.skinid = SKIN_CONFONT;
  pugi::xml_document xd;
  xd.load_buffer(vecData_outxfnt, numByte_outxfnt);
  myFont.loadMem(&xd);



  conMode = 1;
  //loadFont(&conFont, "data/out.xfnt");
  conFont.loadMem(&xd);
  conFont.skinid = SKIN_CONFONT;
  xwin::setKeyDownFunc(conKey);
  conMode = 0;

  clearScreen();
  drawLoadScreen();

  
    setVecSkin(SKIN_BIGFONT, loadSkin(dataDir+"font/bigfont.png",true,2));
    loadFont(&bigFont, dataDir+"font/bigfont.xfnt");
    bigFont.skinid = SKIN_BIGFONT;

/*
//  setVecSkin(3, loadSkin(dataDir+"numfontx.png",true,0));  
  setVecSkin(3, loadSkin(dataDir+"glob/lcdfontx.png",true,0));  
  numFont.skinid = 3;
  numFont.initAnsi(256,256, 64,64,64, 44, false,  48 ); //44 
*/

  if (extOgl::extFbo) 
  {
    //using an fbo was faster than copypixels
    waterSkin.width=1024; waterSkin.height=1024;
    waterSkin.init();
    //rename to rippleskin?
    setVecSkin(WATERSKIN, waterSkin.handle);

  }//endif


  //WAVESKIN
  //note -- this might clash with surfskin (starts at 2048)
  //new water id WSKINSTART (7000)
  int i;
  for (i=0;i<WSKINNUM;i+=1)
  { setVecSkin(i+WSKINSTART, loadSkin(makeStr((dataDir+"wanim/wskin%d.png").c_str(),i),false,1) ); }

  for (i=0;i<WNOISENUM;i+=1)
  { setVecSkin(i+WNOISESTART, loadSkin(makeStr((dataDir+"wanim/wnoise%d.png").c_str(),i),false,1) ); }



  //5 is reserved for water screen


  //14 is shadow 
  if (extOgl::extFbo)
  {
   //at this size its nearly identical to volume mesh
   //which is faster is beyond me
   shadSkin.width = 512; shadSkin.height = 512;
   shadSkin.initColOnly();
   //14 is reserved for dynamic shadow skin
   setVecSkin(SKIN_DYNSHADOW, shadSkin.handle);
  }

  //15 is freee
//  setVecSkin(15, loadSkin(dataDir+"glob/btnskin.png",true,1));  

  //16 is reserved for lightmap
  //17 is reserved for alt-lightmap

  //phong -- only used additive -- but needs alpha for alphatest (faster)
  //would using a smaller texture (128x128 or something)
  //improve fillrate?

  //19 light phong texture
  setVecSkin(SKIN_LIGHTPHONG, loadSkin(dataDir+"glob/phong.png",true,2));  

  //20 is reserved for blood decal
  setVecSkin(SKIN_BLOODSPLAT, loadSkin(dataDir+"glob/bloodsplat.png",true,2));  

  //21 is reserved for grenade decal
  setVecSkin(SKIN_CRATER, loadSkin(dataDir+"glob/crater.png",true,2));  

  //22 is free ?

  //23 is reserved for cracked glass decal
  setVecSkin(SKIN_GLASSCRACK, loadSkin(dataDir+"glob/crack.png",true,2));  


  //24 is reserved for bullet decal
  setVecSkin(SKIN_DECAL, loadSkin(dataDir+"glob/decal.png",true,2));  
 
  //25 is waveskin

  //26 is cloud smoke
  setVecSkin(SKIN_CLOUD, loadSkin(dataDir+"glob/cloud.png",false,2));  



  setVecSkin(SKIN_CROSSHAIR, loadSkin(dataDir+"glob/crosshair.png",true,0));
//  setVecSkin(30, loadSkin(dataDir+"glob/snipeview.png",true,0));
  setVecSkin(SKIN_SNIPEVIEW, loadSkin(dataDir+"glob/snipeview3.png",true,0));
  setVecSkin(SKIN_NIGHTVIEW, loadSkin(dataDir+"glob/nightview.png",true,0));

  //32 is reserved for simple shadow skin
  setVecSkin(SKIN_SHADOW, loadSkin(dataDir+"glob/shad.png",true,2));  
  setVecSkin(SKIN_SPARK, loadSkin(dataDir+"glob/spark.png",true,2));  

  //43 skymesh
  setVecSkin(SKIN_SKYMESH, loadSkin(dataDir+"glob/skymesh.png",true,0));  
  //44 - 49 skybox 
  loadSkyBox(SKIN_SKYBOX0, "sky");

  cubeSkin.loadCubeSkin("chrome");
  cubeShot.loadCubeSkin("shotg");
  glassCube.loadCubeSkin("sky");
//  glassCube.loadCubeSkin("test");


  setVecSkin(SKIN_OUTLINE, loadSkin(dataDir+"glob/outline.png",false,2));  

  //fleshhit decal
  //no mipmap as it turns them into green triangles from far ?
  setVecSkin(SKIN_FLESHHIT, loadSkin(dataDir+"glob/fleshdec.png",true,2));  
  setVecSkin(SKIN_BULLETHOLE, loadSkin(dataDir+"glob/hole.png",true,2));  


  setVecSkin(SKIN_SMUDGE, loadSkin(dataDir+"glob/smudge.png",true,2));  



  //wing animation (insect, roach)
  setVecSkin(SKIN_ROACHWING0, loadSkin(dataDir+"glob/wing0.png",false,2));  
  setVecSkin(SKIN_ROACHWING1, loadSkin(dataDir+"glob/wing1.png",false,2));  
  setVecSkin(SKIN_ROACHWING2, loadSkin(dataDir+"glob/wing2.png",false,2));  
 // setVecSkin(58, loadSkin(dataDir+"glob/wing3.png",false,1));  

  //meh
  //setVecSkin(53, loadSkin(dataDir+"glob/outline_gun.png",true,2));  


  setVecSkin(SKIN_MOVEROUTLINE, loadSkin(dataDir+"glob/moverout.png",true,2));  
  setVecSkin(SKIN_EXPLO, loadSkin(dataDir+"glob/explo.png",true,2));  
  setVecSkin(SKIN_BLOODDROP, loadSkin(dataDir+"glob/blooddrop.png",true,2));  


  setVecSkin(SKIN_SMOKETRAIL, loadSkin(dataDir+"glob/smoketrail.png",false,2));  
  //setVecSkin(84, loadSkin(dataDir+"glob/laserskin.png",false,2));  
  setVecSkin(SKIN_LASERGLOW, loadSkin(dataDir+"glob/laserglow.png",false,2));  
//  setVecSkin(84, loadSkin(dataDir+"glob/laserglow.png",false,1));  


  setVecSkin(SKIN_SPHEREMAP, loadSkin(dataDir+"glob/spheremap3.png",true,1));  
  setVecSkin(SKIN_ICESPHERE, loadSkin(dataDir+"glob/icesphere.png",true,1));  
  setVecSkin(SKIN_ARROW, loadSkin(dataDir+"glob/arrow.png",false,2));  

  setVecSkin(SKIN_OUTLINENIGHT, loadSkin(dataDir+"glob/outline_night.png",true,2));  
  setVecSkin(SKIN_FTEST, loadSkin(dataDir+"glob/ftest.png",false,1));  

  setVecSkin(SKIN_GIBSKIN, loadSkin(dataDir+"glob/gibskin.png",false,1));  

  setVecSkin(SKIN_MUZZLE, loadSkin(dataDir+"glob/muzzle.png",true,1));  
    loadMesh(&muzzMesh, dataDir+"glob/muzzle.mdx4");
    muzzMesh.skin = SKIN_MUZZLE;

  setVecSkin(SKIN_ICE, loadSkin(dataDir+"glob/ice.png",false,1));  
  setVecSkin(SKIN_ZOOMFX, loadSkin(dataDir+"glob/zoomfx.png",true,1));  

  setVecSkin(SKIN_REDALERT, loadSkin(dataDir+"glob/alertlight.png",true,1));  

  setVecSkin(SKIN_CLOUDSKY, loadSkin(dataDir+"glob/clouds.png",false,1));  

  setVecSkin(SKIN_TITLE, loadSkin(dataDir+"logo.png",false,0));  
  setVecSkin(SKIN_TITLEBACK, loadSkin(dataDir+"titlescreen.png",false,0));  


//-1 no mimpmap - nearest
//0 no mipmap - linear
//1 trilinear
//2 bilinear
//3 nearest 


  //256 is start of sprites 

///////////////////////////////////////////////
 
 
 //sprite filter
  int sf;
  sf = 2; //bilinear


  //todo -- auto add anim

  //might as well always load them with loadatlas
  //.. maybe later

  //todo -- weird things happen when we ran out of space
  //and there is no warning?
  //todo -- all atlas to be 1024 for release
  //chunk atlas sprite
    atlas_border = 3; 
    if (bRelease)  { addSpr("spr3", sf); }
    else  { loadAtlas("spr3", sf,1024); }

  //muzzle sprites
    atlas_border = 1;
    if (bRelease)  { addSpr("spr8", sf); }
    else  { loadAtlas("spr8", sf,1024); }

    addAnim(dataDir+"spranim/flame.xma");
    addAnim(dataDir+"spranim/blood.xma");
    addAnim(dataDir+"spranim/exploskin.xma");
    addAnim(dataDir+"spranim/spr5.xma");
    addAnim(dataDir+"spranim/fireexplo.xma");



    setChunkAnim(ANM_FLAME, getAnim("flame"));
    setChunkAnim(ANM_SMOKE, getAnim("smoke"));
    setChunkAnim(ANM_EXPLO, getAnim("explo"));
    setChunkAnim(ANM_BLOOD, getAnim("blood"));
    setChunkAnim(ANM_CRUNK, getAnim("crunk"));
    setChunkAnim(ANM_SHELL, getAnim("shell"));
    setChunkAnim(ANM_FEXPLO, getAnim("fireexplo"));
    setChunkAnim(ANM_SPLAT,  getAnim("splat"));

  addSprImg("fingerup",64,64);
  addSprImg("fingerdown",64,64);
  addSprImg("arrow",64,64);

  addSprImg("switchskin",32,32);
  addSprImg("switchskindown",32,32);

//  addSprImg("zoomfx",256,256);
  addSpr("endspr", 0);
  addSpr("gramo", 0);
  addSpr("biterend", 0);

  //addSprImg("title",512,512);
  


  addSprImg("useicon",64,64);
  addSprImg("grabicon0",64,64);
  addSprImg("grabicon1",64,64);

  addSprImg("vatorbtn_up",64,64);
  addSprImg("vatorbtn_down",64,64);

  //todo -- custom sprites that are only loaded
  //for a single map ?
  //.. and set global sprites to be protected ..?
  //aka single map sprites dont get to overrwrite
  //other sprites ?




//todo 
//load warp from glob 
//as its only used to render

  //preload freq used meshes
  //these are engine meshes
  //and not part of the precache script 
 //   requestPermObj("sphere", 1.0f); //load to mesh[1]
 //   requestPermObj("warpmesh", 1.0f); 
 //   requestPermObj("warprect", 1.0f); 
 //   requestPermObj("muzmesh", 1.0f);


 // procFile("data/precache.script");

///////////////////////////////////////////////////

  initKeyName();
  loadConfig();
   updateKeyName();
  loadSaveSlot();
  initSnd();

  ///  all in data/sound loaded 
   loadAllSound();
  

//checks if 
// start_debug.txt
// is in the folder
// if not it starts in release mode 

//extra hack -- load any map dir
//meant for editor only
   //update -- editor only saves preview map
   //for playing
 //  mapHack = cmdLine;
 //  printf("cmdline is [%s] \n", cmdLine.c_str() );
 //  printf("mapHack is [%s] \n", mapHack.c_str() );

  if (bRelease)
  {
    /*
    procLine("SETMAPNAME map_largeroom");
    procLine("SETMARKER none");

   //   mapName = "map_bigmap";
  //    destMark = "none";
    
    gameState = -10;

    menuMode = 1;  
    //bDebug = false
    
    bDemo = true;
    */
  }
  else
  {
   procFile("debug.script");
   gameState  = -1;
   menuMode = 0;
   bDebug = true;
  }//endif
 
  mapName = firstMap;
  
  if (bRelease)
  { 
    menuMode = 1; 
    gameState = -10; 
    firstMap = "big";
    mapName = firstMap;
 
  }//endif

  if (cmdLine != "nope")
  {
    firstMap = cmdLine;
    mapName = firstMap;
    gameState  = -1;
    menuMode = 0;
    bDebug = true;
  }



/*
    menuMode = 1; 
    gameState = -10; 
    firstMap = "big";
    mapName = firstMap;
*/
/*
  menuMode = 1;  
  menuState = 1;
    optSel = 3;
*/

}//initgame


