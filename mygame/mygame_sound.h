

#pragma once

#include "../gamex/stb/dirent.h"

extern std::string dataDir;

static int lastSoundPlay[512] = {0};
extern bool bDebug;
extern int wMute; 
extern int wMasterVol;
extern int wMusicVol; 
extern int wSndVol;

extern int gt;
extern bool bDemo;
extern int menuMode;


#ifndef XSOUND_H

  void initSnd(void) {}

  void pauseMusic(void) { }
  void resumeMusic(void) { }

  void playSound(int i, float vol)  { if (bDebug) { printf("nosound %d \n", i); } }
//  void playSound3(int i, int owner, float ax, float ay, float az, float vol) {}
  void playSound3(int i, int owner, float ax, float ay, float az, float vol, bool loop = false)  {}
  void setListener(float ax, float ay, float az,  float nx, float ny, float nz) {}
  void loadSound(int slot, std::string fname) {}
  void loadWav(int slot, std::string fname) {}
  void loadAllSound(void) {}

  void updateMusic(void) {}
  void playMus(std::string fname) {}
  void stopMus(void) {}

  void startAmb(int slot, int i, float vol, float maxd) {}
  void feedAmb(int uid, int snd, float ax, float ay, float az, float vol, float maxd, int dur) {}
  void stopAmb(int slot) {}
  void setAmbVol(int slot, float vol) {}

  bool stopSoundOwner(int owner) { return false; }
  void playSound3Owner(std::string name, int owner, float ax, float ay, float az, float vol, bool loop = false) {}

  void stopAllSoundWithOwner(void) {}
  void pauseAllSoundWithOwner(void) {}
  void resumeAllSoundWithOwner(void) {}

#endif



#ifdef XSOUND_H


extern  xSoundMan sndMan;

  void pauseMusic(void) { sndMan.pauseMusic(); }
  void resumeMusic(void) { sndMan.resumeMusic(); }

  // 0.0f  - 100.0f
  void setMasterVol(float v) { sndMan.setMasterVol(v); }
  void setMusicVol(float v)  { sndMan.setMusicVol(v);  }
  void setSndVol(float v)    { sndMan.setSndVol(v);    }

  void initSnd(void)
  {
    sndMan.init();
    
    sndMan.setMasterVol((float)wMasterVol/100.0f);
    sndMan.setMusicVol((float)wMusicVol/100.0f);
    sndMan.setSndVol((float)wSndVol/100.0f);
    if (wMute != 0 ){ sndMan.setMasterVol(0.0f); }  
  }//initsnd


  
  void setListener(float ax, float ay, float az,  float nx, float ny, float nz)
  {
    sndMan.setListener(ax,ay,az,  nx,ny, nz);
  }//setlistener

  void playSound(int i, float vol) 
  { if (i==0){return; }
    //if (bDebug) { printf("playsound %d \n", i); } 
    if (bDemo && menuMode!=0) { vol *= 0.5f; }
   sndMan.playSound(i, vol);
  }//playsound

  void playSound3(int i, int owner, float ax, float ay, float az, float vol, bool loop = false) 
  { 
    if (i==0) { return; } 
    /*
    //limit so the same sound cannot played within
    // x frames 
    //(store a last played gt for every sound)
    if (gameState == -1) { return; }
    if (getMagx3(ax-camx,ay-camy,az-camz)>768){ return;}
    */

    if(i<0 || i > 512) { return;}
    if (lastSoundPlay[i] + 5 > gt  && (lastSoundPlay[i] <= gt) ) { return; }
    lastSoundPlay[i] = gt;
    
     if (bDemo && menuMode!=0) { vol *= 0.5f; }

    sndMan.playSound3(i, owner, ax,ay,az, vol, loop);
  } //playsound3

  void stopAllSoundWithOwner(void)   {     sndMan.stopAllSoundWithOwner();  }

  void pauseAllSoundWithOwner(void) {  sndMan.pauseAllSoundWithOwner(); }
  void resumeAllSoundWithOwner(void) { sndMan.resumeAllSoundWithOwner(); }
  bool stopSoundOwner(int owner)  {    return sndMan.stopSoundByOwner(owner+1);  }
    
  void startAmb(int slot, int i, float vol, float maxd)
  { 
  //  printf("getambslot %d \n", sndMan.getAmbSlot(slot));
    if (sndMan.getAmbSlot(slot) == i) { return; }
    sndMan.setAmbSlot(slot, i ); 
     if (bDemo && menuMode!=0) { vol *= 0.5f; }
    sndMan.startAmb(slot, false, vol, maxd);
  //  printf("getambslot %d \n", sndMan.getAmbSlot(slot));
  }//startamb

  void setAmbPos(int slot, float ax, float ay, float az)
  { sndMan.setAmbPos(slot, ax,ay,az); }

  void stopAmb(int slot)
  { sndMan.stopAmb(slot); }

  void pauseAmb(int slot)
  { sndMan.pauseAmb(slot); }

  void resumeAmb(int slot)
  { sndMan.resumeAmb(slot); }

  void setAmbVol(int slot, float vol)
  { sndMan.setAmbVol(slot, vol); }

  //todo -- use a counter going back instead?
  //need to call at start of map
  void resetFeedAmb(void)
  {
   xSound * xs; int i;
    for (i=0;i<4;i+=1)
    {
      xs = sndMan.getAmb(i);
      xs->active = -1;
      stopAmb(i);
    }//nexti
  }//resetfeedamb


  //todo -- update volume for all sounds played
  //store the owner of the sound with actorid 
  //(need to rethink sounds again)


  extern int menuMode;

  //update long (or looping?) sounds
  //door opening, roach flight etc
  void updateSound(void)
  {
    xSound * xs; int i;
    int num; xActor * a;
    num = XSOUNDMAN_MAXSOUND;

    for (i=0;i<num;i+=1)
    {
      xs = &sndMan.vecSound[i];
      if (xs->owner <= 0) { continue; }

      //is it ok to check this every frame?
      if (xs->paused==false && xs->isPlaying()==false) { xs->owner=-1; continue; }
      
      //todo -- in this game not all of them are tied to poly 
        a = getAct(xs->owner);
        if (a==0) { xs->stop(); continue; }

      //hack
      //pause if menu is open
       if (xs->paused && menuMode == 0) { xs->resume(); }
       else if (menuMode == 1 && xs->paused==false){ xs->pause(); }

       //update volume
        xs->setPos(a->cx, a->cy, a->cz);

    }//nexti  
  }//updatesound

  //need to call every frame
  void updateFeedAmb(void)
  {
    xSound * xs; int i;
    for (i=0;i<4;i+=1)
    {
      xs = sndMan.getAmb(i);
      if (xs->active <= 0)
      { 
        if (xs->active>-10) 
        {
          pauseAmb(i); 
          xs->active=-999; 
          printf("%d feedamb pause %d  -- uid: %d \n",gt, i, xs->uid); 
        } //endif3
      }
      else { xs->active -= 1; }
    }//nexti  
  }//updatefeedamb

  void feedAmb(int uid, int snd, float ax, float ay, float az, float vol, float maxd, int dur)
  {
    //printf("feedamb %d %d \n", uid, snd);
    int i; xSound * xs;
    for (i=0;i<4;i+=1)
    {
      xs = sndMan.getAmb(i);
      if (xs->uid == uid)
      {
        if (xs->active > 0)
        { 
          xs->active = dur; //3
          sndMan.setAmbPos(i,ax,ay,az); 
          return;
        }  
        else
        {
          printf("%d cont amb %d  -- uid  %d   snd %d \n",  gt, i, uid, snd);
          xs->active = dur; //3
          //startAmb(i, snd);
          //holdon -- isnt ambient supposed to use manual positioning since waterfall?
          //anyway it should .. as its the positioning that makes it unhearable
          sndMan.startAmb(i, true, vol, maxd); //false, vol, maxd);
          sndMan.setAmbPos(i,ax,ay,az); 
          return;
        }
      }//endif
    }//nexti  
    for (i=0;i<4;i+=1)
    {
      xs = sndMan.getAmb(i);
      if (xs->active <= 0)
      { 
        xs->active = dur; ///3;  
        xs->uid = uid;
        //startAmb(i, snd); 
          sndMan.setAmbSlot(i, snd ); 
          sndMan.startAmb(i, false, vol, maxd);
        sndMan.setAmbPos(i,ax,ay,az); 
        return; 
      }//endif  
    }//nexti
  
    //no free slots left
    //(todo -- check which one is the closest?)
  }//feedamb


  void updateMusic(void)
  {
    static bool onPause = false;
    sndMan.updateMusic();
    if (xwin::xwinIsMini()) { if (onPause==false){  sndMan.pauseMusic(); onPause = true; } }
    else if (onPause) { sndMan.resumeMusic(); onPause = false; }     
  }//updatemusic

  static std::vector <std::string> vecSoundFileList;

  void buildSoundFileList(std::string dname)
  { 
    tdMapData mapFileList;
    DIR * dir; struct dirent *ent;
    std::string dirname;
    std::string fname;
    std::string str;
    //dirname = dataDir+"sound";
    //dirname = dataDir+""+dname;
    dirname = dname;
    dir = opendir (dirname.c_str());
    if (dir == 0) {	printf("Couldn't open directory [%s] \n)", dirname.c_str()); }
    if (dir != 0)
    {
      while ((ent = readdir(dir)) != NULL)
      {
        fname = ent->d_name;
        if (fname.find(".ogg") == -1 )
        {
          if (fname.find(".wav") == -1 )
          continue; 
        }//endif
        //printf("sound found: [%s]\n",fname.c_str());
        mapFileList[fname] = 1;
      }//wend
    }//endif
    tdMapData ::iterator it;
    //dname += "/";

    int i;
    //go through all data packages
    for (i=0; i < wzip.numZip; i+= 1)
    {
      xZip & wz = wzip.vecZip[i];

      for (it = wz.vecData.begin(); it != wz.vecData.end();it++)
      {
        str = it->first;
        if (str.find(".ogg")==-1 && str.find(".wav")==-1) { continue; }
        //int k; k = str.find("sound/");
        int k; k = str.find_last_of("/");
        // if (k == -1) { continue; }
        str = str.substr(k+1);
        mapFileList[str] = 1;
        printf("zipped sound found: [%s]\n",str.c_str());
      }//nextit

    }//nexti

    for (it = mapFileList.begin(); it != mapFileList.end();it++)
    {
      str = it->first.substr(0,it->first.size()-4); //remove .ogg
      //printf("stringlist add: [%s] \n", str.c_str());
      vecSoundFileList.push_back(str);
    }//nextit  
  }//buildsoundlist


  extern void addSound(std::string name);
  void loadAllSound(void)
  {
    buildSoundFileList(dataDir+"");
    buildSoundFileList(dataDir+"sound");
    buildSoundFileList(dataDir+"testsound");
    //buildSoundFileList(dataDir+"sound_test");
    //buildSoundFileList("d:/max2/testsound");

     int num; int i;
    num = vecSoundFileList.size();
    for (i=0;i<num;i+=1)
    { addSound(vecSoundFileList[i]); }
  
  }//loadallsound

#endif




extern bool isDataExist(std::string fname);

typedef std::map <std::string, int> tdMapSnd;
static tdMapSnd mapSnd;
static int nextSlot = 1;


extern void loadSound(int slot, std::string fname);

void addSound(std::string name)
{
  std::string fname;
  fname = name+".ogg";
  if (isDataExist(fname) == false) { fname = dataDir+""+name+".ogg"; }
  if (isDataExist(fname) == false) { fname = dataDir+"sound/"+name+".ogg"; }
  if (isDataExist(fname) == false) { fname = dataDir+"testsound/"+name+".ogg"; }
  if (isDataExist(fname)) {   loadSound(nextSlot, fname); }
  else
  {
    fname = name+".wav";
    if (isDataExist(fname) == false) { fname = dataDir+""+name+".wav"; }
    if (isDataExist(fname) == false) { fname = dataDir+"sound/"+name+".wav"; }
    if (isDataExist(fname) == false) { fname = dataDir+"testsound/"+name+".wav"; }
    if (isDataExist(fname)) {   loadWav(nextSlot, fname); }
  }//endif

  mapSnd[name] = nextSlot;
  nextSlot += 1; if (nextSlot >= 512) { nextSlot = 512 - 1; }
}//addsound

int getSound(std::string name)
{ return mapSnd[name]; }

void playSoundName(std::string name, float vol)
{ 
  //printf("getsound %s \n", name.c_str());
  int i;
  i = getSound(name);
  if (i<=0){return;}
  playSound(i, vol); 
}//playname

//warning! all sounds meant to be played in 3D has to be mono!
void playSound3Name(std::string name, float ax, float ay, float az, float vol)
{ 
  //printf("getsound %s \n", name.c_str());
  int i;
  i = getSound(name);
  if (i<=0)
  {
    printf("playsound3name: sound not found: [%s] \n", name.c_str() );
  }
  if (i<=0){return;}
  playSound3(i, -1, ax,ay,az, vol); 
}//playname

void gameSoundName(std::string name, float vol)
{
  if (bDemo) { return; }
  playSoundName(name, vol);
}//gamesound3name

void gameSound3Name(std::string name, float ax, float ay, float az, float vol)
{
  if (bDemo) { return; }
  playSound3Name(name, ax,ay,az, vol);
}//gamesound3name

void playSound3Owner(std::string name, int owner, float ax, float ay, float az, float vol, bool loop = false)
{ 
  //printf("getsound %s \n", name.c_str());
  int i;
  i = getSound(name);
  if (i<=0){return;}
  playSound3(i, owner+1, ax,ay,az, vol, loop); 
}//playname

void gameSound3Owner(std::string name, int owner, float ax, float ay, float az, float vol, bool loop = false)
{ 
  playSound3Owner(name, owner, ax,ay,az, vol);
}//playname



void startAmbName(int slot, std::string name, float vol, float maxd)
{  
  startAmb(slot,  getSound(name), vol, maxd);
}//startamb

//dur -- duration in frames
void feedAmbName(std::string name, int uid, float ax, float ay, float az, float vol, float maxd, int dur)
{
  feedAmb(uid, getSound(name), ax,ay,az, vol, maxd, dur);
}//feedambname



extern bool bDemo;

static std::string prevMus = "none";
static std::string demoMus = "demo";
void startMus(std::string str)
{
  //if (bDemo) { str = demoMus; }
  printf("%d start music [%s] \n",gt, str.c_str() );

  if (str == prevMus) { return; }
  prevMus = str;
  if (isDataExist(dataDir+"bgm/"+str+".ogg"))
  {  playMus(dataDir+"bgm/"+str+".ogg"); }
  else 
  {  playMus(dataDir+"bgm/"+str+".bgm"); }
}//startmus

#ifdef XSOUND_H
void stopMus(void) 
{
  prevMus = "none";
  sndMan.stopMusic();
}//stopmus
#endif





