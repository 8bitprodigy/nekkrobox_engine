

#pragma once


void saveConfig(void)
{
  printf("Writing config... \n");
  dirtyConfig = 0;
  FILE * f;
  f = fopen("config.conf", "wt");
  if (f==0){return;}
   fprintf(f, "SETSCREEN %d %d %d \n", screenw, screenh, wFullScreen); 
   fprintf(f, "SETMUTE %d \n", wMute); 
   fprintf(f, "SETMASTER %d \n", wMasterVol); 
   fprintf(f, "SETMUSIC %d \n", wMusicVol); 
   fprintf(f, "SETSND %d \n", wSndVol); 
   fprintf(f, "SETMSPEED %d \n", wMouseSpeed); 
   fprintf(f, "SETMINVERT %d \n", wMouseInvert); 
  // fprintf(f, "SETREACH %d \n", wMapReach); 



  fprintf (f, "SETM_LEFT %d \n", m_action);
  fprintf (f, "SETM_RIGHT %d \n", r_action);
  fprintf (f, "SETM_MID %d \n", s_action);

   tdMapStrKey ::iterator it;
   for (it = mapKey.begin(); it!= mapKey.end(); it++)
   {
     fprintf(f, "SETK %s %d \n", it->first.c_str(), *it->second);
   }//nextit

  fclose(f);
}//saveconfig

void loadConfig(void)
{
  procFile("config.conf");
  //todo -- set volume
}//loadconfig

//todo -- use zip file
bool isFileExist(std::string fname)
{
  FILE * f;
  f = fopen(fname.c_str(), "rb");
  if (f==0)  {  return false;}
  fclose(f);
  return true;
}//isfileexist

bool isDataExist(std::string fname)
{
  if (wzip.isExist(fname)) { return true; }
  if (isFileExist(fname)) { return true; }
  return false;
}//isdataexist

extern bool bStats;


extern void restartMap(void);

//extern void ammoCheat(int n);
//extern void removeGuns(void);

void procCmd(std::string * vecArg, int numArg)
{ 
  int i;

  /*
  printf("got command: %s \n", vecArg[0].c_str() );
 
  for (i=1;i<numArg;i+=1)
  {
    printf("arg[%d]: [%s]  float:[%0.2f]  \n", i, vecArg[i].c_str(), atof(vecArg[i].c_str()) );
  }//nexti
  */
  
  if (vecArg[0] == "rem") { return;}  

  vecArg[0] = getUpper(vecArg[0]);
  if (vecArg[0] == "EXIT") { gExit = 1; return; }

  if (vecArg[0] == "RESET") { resetGame(); return; }
 //  if (vecArg[0] == "RESET") { mapName = startMapName; resetGame(); return; }

  if (vecArg[0] == "RESTART") { restartMap(); return; }

  if ((vecArg[0] == "SETSCREEN"|| vecArg[0] == "SCR" || vecArg[0] == "SETSCR" || vecArg[0] == "SCREEN")  && numArg >= 3)
  { 
    if (numArg == 4 && vecArg[3]=="1")
    { xwin::xwinSetFullScreen(); wFullScreen = 1; }
    else 
    {
      wFullScreen = 0;
      screenw = atoi(vecArg[1].c_str());
      screenh = atoi(vecArg[2].c_str());
      if (screenw<320){screenw=320;}
      if (screenh<240){screenh=240;}
      xwin::xwinSetWindowSize(screenw, screenh);
    }//endif
    return;
  }//setscreen 



  if (vecArg[0] == "DESTROY")
  {
    xActor * a; a = getActByName(vecArg[1]); 
    if (a==0){ printf("destroy -- act not found %s \n", vecArg[1].c_str() ); return;}
      a->kill();
    return;
  }//endif

  if (vecArg[0] == "SETWARP")
  {
    //SETWARP "warp01" "warp2"
    xActor * a; a = getActByName(vecArg[1]); 
    if (a==0){ printf("destroy -- act not found %s \n", vecArg[1].c_str() ); return;}
     a->wstr = vecArg[2];
    return;
  }//endif

  if (vecArg[0] == "SENDTAG")
  {
    xActor * a; int i; int num;
    num = vecAct.size();
    for (i=0;i<num;i+=1)
    { a = vecAct[i]; if (a->wtag==atoi(vecArg[1].c_str())) { a->gotCmd(vecArg[2]); } }
    return;
  }//endif

   if (vecArg[0] == "SETSKY")
   {  showSky = atoi(vecArg[1].c_str());  return;  }

   if (vecArg[0] == "SUICIDE" || vecArg[0] == "KILL")
   {
    xActor * a; a = getAct(playerId);
    if (a!=0) {  a->gotHit(999); return; }
     return;
   }//endif

   if (vecArg[0] == "PRINTCOORD")
   {
     xActor * a; a = getAct(playerId);
     if(a!=0) { FILE * f; f = fopen("pos.txt","wt"); fprintf(f, "SETCOORD %0.2f  %0.2f  %0.2f \n",a->pos.x,a->pos.y,a->pos.z); fclose(f);  }
     return;
   }//endif

   //todo -- make this name based
   if (vecArg[0] == "SETCOORD")
   {
     xActor * a; a = getAct(playerId);
     if (a!=0){ a->setPos(atof(vecArg[1].c_str()),atof(vecArg[2].c_str()),atof(vecArg[3].c_str())); } 
     return;
   }//endif

  if (vecArg[0] == "IDKFA" || vecArg[0] == "IDDQD")
  {
    gameSoundName("chutphone",0.5f);
    sendChutMsg("Nice try");
    return;
  }//endif
 
   if (vecArg[0] == "GUTHOOD" )    { ammoCheat(999); return; }

//   if (vecArg[0] == "1AMMO" )    { ammoCheat(1); return; }

 
   if (vecArg[0] == "BEE")
   {
    xActor * a; a = getAct(playerId);
    if (a!=0) { a->hp = 10000; return; }
     return;
   }//endif

   if (vecArg[0] == "HP")
   {
    xActor * a; a = getAct(playerId);
    if (a!=0 && a->hp>0.0f) { a->hp = atoi(vecArg[1].c_str()); if (a->hp<0.0f){a->hp=10;} return; }
    return;
   }//endif

   if (vecArg[0] == "RESPAWN")
   {
      xActor * a; int i; int num;
      num = vecAct.size();
      for(i=0;i<num;i+=1)
      { a = vecAct[i]; a->respawn(); }
   }//endif

   //move pathmover to frame
  if (vecArg[0] == "MFRAME")
   {
    xActor * a; a = getActByName(vecArg[1]); 
    if (a==0){ printf("MFRAME -- act not found %s \n", vecArg[1].c_str() ); return;}
    //a->gotCmd("open");
    a->startFrame = atof(vecArg[2].c_str());
    a->asleep = false;
    return;
   }//endif

   if (vecArg[0] == "OPEN")
   {
    xActor * a; a = getActByName(vecArg[1]); 
    if (a==0){ printf("OPEN -- act not found %s \n", vecArg[1].c_str() ); return;}
    a->gotCmd("open");
    return;
   }//endif

   if (vecArg[0] == "CLOSE")
   {
    xActor * a; a = getActByName(vecArg[1]); 
    if (a==0){ printf("OPEN -- act not found %s \n", vecArg[1].c_str() ); return;}
    a->gotCmd("close");
    return;
   }//endif

   if (vecArg[0] == "CMD")
   {
    xActor * a; a = getActByName(vecArg[1]); 
     if (a==0){ printf("CMD -- act not found %s \n", vecArg[1].c_str() ); return;}
     a->gotCmd(getLower(vecArg[2]));
    return;
   }//endif

   if (vecArg[0] == "SETAPOS")
   {
    xActor * a; a = getActByName(vecArg[1]); 
    xActor * b; b = getActByName(vecArg[2]); 
     if (a==0){ printf("SETAPOS -- act not found %s \n", vecArg[1].c_str() ); return;}
     if (b==0){ printf("SETAPOS -- act not found %s \n", vecArg[2].c_str() ); return;}
     a->setPos(b->cx, b->cy, b->cz);
     a->setOri(b->ori);
    return;
   }//endif


   //setmoverframe
  if (vecArg[0] == "SETFRAME")
  {
    //printf("setframe %s %s \n", vecArg[1].c_str(), vecArg[2].c_str() );
    xActor * a; a = getActByName(vecArg[1]); 
    if (a==0){ printf("SETFRAME -- act not found %s \n", vecArg[1].c_str() ); return;}
    float ax,ay,az; float qx,qy,qz,qw;
    ax = atof(vecArg[3].c_str());
    ay = atof(vecArg[4].c_str());
    az = atof(vecArg[5].c_str());
    qx = atof(vecArg[6].c_str());
    qy = atof(vecArg[7].c_str());
    qz = atof(vecArg[8].c_str());
    qw = atof(vecArg[9].c_str());
    a->setFrameExt(atoi(vecArg[2].c_str()), ax,ay,az, qx,qy,qz,qw);
  
    return;
  }//endif

  if (vecArg[0] == "SETLINK")
  {
    xActor * a; a = getActByName(vecArg[1]); 
    xActor * b; b = getActByName(vecArg[2]);
    if (a==0){ printf("SETLINK -- act 1 not found %s \n", vecArg[1].c_str() ); return;}
    if (b==0){ printf("SETLINK -- act 2 not found %s \n", vecArg[2].c_str() ); return;}
    //a->parentid = b->id;
      a->linkToActor(b);
    return;
  }//endif

  if (vecArg[0] == "SETMSKIN")
  {
    xMdx4 * m;
    m = vecMover.getMesh(vecArg[1]);
    if (m == 0) { printf("SETMSKIN -- mesh not found [%s] \n", vecArg[1].c_str() ); return; }
    m->setSkinExt( getSurfSkin(vecArg[2]), atoi(vecArg[3].c_str()),atoi(vecArg[4].c_str()),atoi(vecArg[5].c_str())); 

    /*
    // 0            1      2     3 4 5  
    //SETMSKIN "door02" "danger" 0 0 12 
    xActor * a; a = getActByName(vecArg[1]); 
    if (a==0){ printf("SETMSKIN -- act not found %s \n", vecArg[1].c_str() ); return;}
    a->setSkinExt( getSurfSkin(vecArg[2]), atoi(vecArg[3].c_str()),atoi(vecArg[4].c_str()),atoi(vecArg[5].c_str())); 
//    setSkinExt(int skinid, int mid, int start, int num);  
    */
    printf("setmskin call %s \n", vecArg[1].c_str() );
    return;
  }//endif

   if (vecArg[0] == "SETOBJANIM" || vecArg[0] == "SETANIM")
    {
      //setVal(vecArg[1], vecArg[2]);

      //void setObjAnim(std::string name,  float start, float end, float speed)
      setObjAnim(vecArg[1], 
        atof(vecArg[2].c_str()), atof(vecArg[3].c_str()), atof(vecArg[4].c_str()) );
      return; 
   
   }//setanim

   if (vecArg[0] == "SETDMGFACTOR")
   {
     xAnimObj * xa;
     xBone * xb;
      xa = getAnimObjByName(vecArg[1]);
      xb = xa->skel.getBone(atoi(vecArg[2].c_str()));
      float f;
      f = atof(vecArg[3].c_str());
      if (f<0.0f){ f = 0.0f; }
      xb->dmgFactor = f;
   
      return;
   }//endif

   if (vecArg[0] == "SETRIBID")
   {
     xAnimObj * xa;
      xa = getAnimObjByName(vecArg[1]);
      xa->ribId = atoi( vecArg[2].c_str() );   
     return;
   }//endif

   if (vecArg[0] == "SETHEADID")
   {
     xAnimObj * xa;
      xa = getAnimObjByName(vecArg[1]);
      xa->headId = atoi( vecArg[2].c_str() );   
     return;
   }//endif

   if (vecArg[0] == "SETMUZZLEID")
   {
     xAnimObj * xa; xBone * xb;
      xa = getAnimObjByName(vecArg[1]);
      xa->muzzleId = atoi( vecArg[2].c_str() );  
      xb =  xa->skel.getBone(xa->muzzleId);
       xb->scale = 0.0f;
       xb->flag = 0; //dont animate
     return;
   }//endif

   if (vecArg[0] == "SETMUZZLE2ID")
   {
     xAnimObj * xa; xBone * xb;
      xa = getAnimObjByName(vecArg[1]);
      xa->muzzle2Id = atoi( vecArg[2].c_str() );   
      xb =  xa->skel.getBone(xa->muzzle2Id);
       xb->scale = 0.0f;
       xb->flag = 0; //dont animate
     return;
   }//endif

   if (vecArg[0] == "SETMUZZLE3ID")
   {
     xAnimObj * xa; xBone * xb;
      xa = getAnimObjByName(vecArg[1]);
      xa->muzzle3Id = atoi( vecArg[2].c_str() );   
      xb =  xa->skel.getBone(xa->muzzle3Id);
       xb->scale = 0.0f;
       xb->flag = 0; //dont animate
     return;
   }//endif

   if (vecArg[0] == "SETMUZZLE4ID")
   {
     xAnimObj * xa; xBone * xb;
      xa = getAnimObjByName(vecArg[1]);
      xa->muzzle4Id = atoi( vecArg[2].c_str() );   
      xb =  xa->skel.getBone(xa->muzzle4Id);
       xb->scale = 0.0f;
       xb->flag = 0; //dont animate
     return;
   }//endif


   if (vecArg[0] == "SETGUNID")
   {
     xAnimObj * xa;
      xa = getAnimObjByName(vecArg[1]);
      xa->gunId = atoi( vecArg[2].c_str() );   
     return;
   }//endif

  if (vecArg[0] == "SETGUN2ID")
   {
     xAnimObj * xa;
      xa = getAnimObjByName(vecArg[1]);
      xa->gun2Id = atoi( vecArg[2].c_str() );   
     return;
   }//endif

  if (vecArg[0] == "SETGUN3ID")
   {
     xAnimObj * xa;
      xa = getAnimObjByName(vecArg[1]);
      xa->gun3Id = atoi( vecArg[2].c_str() );   
     return;
   }//endif

  if (vecArg[0] == "SETGUN4ID")
   {
     xAnimObj * xa;
      xa = getAnimObjByName(vecArg[1]);
      xa->gun4Id = atoi( vecArg[2].c_str() );   
     return;
   }//endif

   if (vecArg[0] == "SETSKELSPEC")
   {
     xAnimObj * xa;
     //xa = requestObj(vecArg[1]); //dont use here, its called from here
     xa = getAnimObjByName(vecArg[1]);
     xBone * xb;
     xb = xa->skel.getBone(atoi(vecArg[2].c_str()) );
     xb->spec = atoi(vecArg[3].c_str() );
      if (xb->spec < 0) { xb->scale = 0.0f; }
     return;
   }//endif

   if (vecArg[0] == "SETOBJEXTRA")
   {
     xAnimObj * xa;
     //xa = requestObj(vecArg[1]); //dont use here, its called from here
      xa = getAnimObjByName(vecArg[1]);
      xa->extra = atoi(vecArg[2].c_str() );
     return;
   }//endif

   if (vecArg[0] == "SETSKELMATTER")
   {
     xAnimObj * xa;
     xa = getAnimObjByName(vecArg[1]);
     xBone * xb;
      xb = xa->skel.getBone(atoi(vecArg[2].c_str()) );
      xb->matter = atoi(vecArg[3].c_str());
     return;
   }//endif

    if (vecArg[0] == "SHOWBONE")
    {   showBone = atoi(vecArg[1].c_str()); return; } 


   //spotlight from light.script
   if (vecArg[0] == "SPOT")
   {
    // SPOT  2544.22  331.947  0.0  229.0  44.0  30.0  1.0  1024.0 
     gamex::xVec3f p;
     gamex::xVec3f rgb;
     float rad;
     p.x = atof(vecArg[1].c_str());
       p.y = atof(vecArg[2].c_str());
       p.z = atof(vecArg[3].c_str());
       rgb.x = atof(vecArg[4].c_str()) * 0.0039215f; // div by 255.0f
       rgb.y = atof(vecArg[5].c_str()) * 0.0039215f;
       rgb.z = atof(vecArg[6].c_str()) * 0.0039215f;
       rgb *= atof(vecArg[7].c_str()); //intensity
       rad = atof(vecArg[8].c_str()); //radius
     wlight.addLight(p, rgb, rad);
     return;
   }//endif


  if (vecArg[0] == "PERMOBJ")
  {
    float scale = 1.0f;
    if (numArg >= 2) { scale = atof(vecArg[2].c_str() ); } 
    requestPermObj(vecArg[1], scale);
    return;
  }//endif

  if (vecArg[0] == "SHARESKIN")
  {
   // shareSkin("pistol", "dualpistol");
    shareSkin(vecArg[1], vecArg[2]);
    return;
  }//endif


  if (vecArg[0] == "END") 
  { 
    gameState = -25;
    return; 
  }//endif

  /*
  if (vecArg[0] == "ENDING") 
  { gameOver = 1000; bDemo = false; menuMode = 0; 
    return; 
  }//endif
*/

  if (vecArg[0] == "MAPTITLE")
  {
    mapTitle = vecArg[1];
    return;
  }//endif

  if (vecArg[0] == "SETBGM")
  {
    mapBgm = vecArg[1];
    return;
  }//endif
   
  
  if (vecArg[0] == "STATS")
  {
    bStats = !bStats;
    return;
  }//endif


  if (vecArg[0] == "PRINT" && numArg==2)
  { printf("subprint: %s\n", vecArg[1].c_str() ); return; }


  if (vecArg[0] == "RUN" && numArg==2)
  { runSub(vecArg[1]); return; }

  if (vecArg[0] == "SAVECONFIG") { saveConfig(); return; }
  if (vecArg[0] == "FULLSCREEN") {  xwin::xwinSetFullScreen(); wFullScreen = 1; return;}

  #ifdef XSOUND_H
    if (vecArg[0] == "SND" && numArg==2) 
    { 
      i = atoi(vecArg[1].c_str());
      sndMan.playSound(i);
      printf("sound %s \n", sndMan.getSoundName(i).c_str() );
      return; 
    }//endif
  #endif

  if (vecArg[0] == "SETMUTE" && numArg == 2) { wMute = atoi(vecArg[1].c_str()); return; }
  if (vecArg[0] == "SETMASTER" && numArg == 2) { wMasterVol = atoi(vecArg[1].c_str()); return; }
  if (vecArg[0] == "SETMUSIC" && numArg == 2) { wMusicVol = atoi(vecArg[1].c_str()); return; }
  if (vecArg[0] == "SETSND" && numArg == 2) { wSndVol = atoi(vecArg[1].c_str()); return; }

  if (vecArg[0] == "SETMOUSE" && numArg == 2) { wSndVol = atoi(vecArg[1].c_str()); return; }
  if (vecArg[0] == "SETSND" && numArg == 2) { wSndVol = atoi(vecArg[1].c_str()); return; }

  if (vecArg[0] == "SETMSPEED" && numArg == 2) { wMouseSpeed = atoi(vecArg[1].c_str()); return; }
  if (vecArg[0] == "SETMINVERT" && numArg == 2) { wMouseInvert = atoi(vecArg[1].c_str()); return; }
  if (vecArg[0] == "SETREACH" && numArg == 2) { wMapReach = atoi(vecArg[1].c_str()); if (wMapReach<0){wMapReach=0;} return; }


  if (vecArg[0] == "SETK")
  {
    if (numArg < 3) { return; }
     i =  atoi(vecArg[2].c_str());
      setMapKey(vecArg[1], i);  
    return;
  }//endif

  if (vecArg[0] == "SETM_LEFT"  ) {  m_action = atoi(vecArg[1].c_str()); return; }
  if (vecArg[0] == "SETM_RIGHT" ) {  r_action = atoi(vecArg[1].c_str()); return; }
  if (vecArg[0] == "SETM_MID"   ) {  s_action = atoi(vecArg[1].c_str()); return; }

   if (vecArg[0] == "RECMODE") //turn on keys for demo rec
   { recMode = 1; printf("*** \ndemo record mode enabled \n **** \n"); return; }


 if (vecArg[0] == "SAVE" && numArg == 2) 
  { 
    std::string str;
    str = "save/"+vecArg[1];
    xwin::xwinMakeDir("save"); //in case someone deletes the savedir

    if (vecArg[1].find("demo")!=-1)
    { str = vecArg[1]; xwin::xwinMakeDir("demo"); }

    drawMsgDialog("Saving..");
    saveGame(str+".sav"); 
    return;
  }//save

  if (vecArg[0] == "LOAD" && numArg == 2)
  { 
    std::string str;
    str = "save/"+vecArg[1];
    if ( isFileExist(str+".sav")==false){return;}
    drawLoadScreen();
    loadGame(str+".sav"); 
     menuMode = 0; menuState=0;
     bDemo = false;
  //   initMiniMap();
     startMus(mapBgm);
    return; 
  }//load

  if (vecArg[0] == "GS" || vecArg[0] == "GAMESTATE")
  { gameState = atoi(vecArg[1].c_str()); return; }


  if (vecArg[0] == "LD" || vecArg[0] == "LDEMO" || vecArg[0] == "LOADDEMO")
  {

    std::string str;
    str = dataDir+"demo/" + vecArg[1];
    resetDemo();
    if ( isDataExist(str+".sav")==false){return;}
    if ( isDataExist(str+".dmo")==false){return;}
    loadGame(str+".sav"); 
    loadDemo(str+".dmo");
 //   mapName = "demo";
    bDemo = true;
    demoFrame = 0;
    gameFade = 1.0f;   
   // gameState=0; 
  //  initMiniMap();
//    startMus("bgm00");
    return;
  }//ldemo

  if (vecArg[0] == "ENDMAP" || vecArg[0] == "WINMAP" )
  {
    //showGame = -1;
     mapDone = 1;
     upGame = 0;
    return;
  }//endmap 

  if (vecArg[0] == "NEXTMAP" || vecArg[0] == "NEXT" || vecArg[0] == "END")
  {
    restartMap();
    return;
  }//nextmap


  if (vecArg[0] == "WATER" )
  { waterDraw = !waterDraw; return; }

  if (vecArg[0] == "NOEXT" )
  { extOgl::extFbo = false; return; }


  if (vecArg[0] == "DEL_ALL_ENEMIES")
  {
    int i; int num; num = vecAct.size();
    xActor * a;
    for (i=0;i<num;i+=1)
    { a = vecAct[i]; if (a->team==5){ a->dead=true; } }
    return;
  }//endif

  if (vecArg[0] == "FIRSTMAP") {     firstMap = getLower(vecArg[1]);  return;  }

  if (vecArg[0] == "SETMAPNAME") {     mapName =  vecArg[1];  return;  }

  if (vecArg[0] == "SETCURGUN")
  {    nextGun = atoi(vecArg[1].c_str());
       gunWait = 3; selGun = nextGun;  curGun = -1; 
      return; 
  }//endif


 // if (vecArg[0] == "REMOVEGUN" || vecArg[0] == "NOGUN")  {  removeGuns();   return; }
 // if (vecArg[0] == "RESETITEM")  {  resetGameItems();   return; }


    if ((vecArg[0] == "GO"  || vecArg[0] == "LM" 
      || vecArg[0] == "MAP" || vecArg[0] == "GOMAP") 
      || vecArg[0] == "SETMAP" //&& numArg == 2
      ) 
    { 
      std::string str;
      //str = vecArg[1];
      str = getLower(vecArg[1]);
      
      //update -- place it in loadmap
      //if (str.find("map_") == -1 && isDataExist(dataDir+""+str+"/map.mdx4") == false)
      //{ str = "map_"+str; }

      //if (isDataExist(dataDir+""+str+"/map.mdx4") == false) { return;}
      //if (isFileExist(str+"/map.mdx4") == false) { return;}
        mapName = str;
        menuMode = 0; //gameState = -1;
        //gameState = -2;
        gameState = -3;
     return; 
    }//gomap

     if (vecArg[0] == "ENDGAME") { gameState = -5; return; }

    

     //if (vecArg[0] == "VIEW") { debThird = !debThird; return; }

     if (vecArg[0] == "TRIG" || vecArg[0] == "T" || vecArg[0] == "DT") 
     { 
       int dtag;
        dtag = atoi(vecArg[1].c_str() );
         sendTagMsg(dtag, playerId, "open");
       return; 
     }//endif


    //print all actors registered to be loaded (into txt)
    if (vecArg[0] == "DEBREG")
    {    debPrintRegLoadAct(); return; }

    //turn debug mode on  
    if (vecArg[0] == "DEBUG")
    {      bDebug = true; return; }

    //dump all animation data stored
    if (vecArg[0] == "DUMPANIM")
    {     debugDumpAnim(); return; }

}//proccmd


