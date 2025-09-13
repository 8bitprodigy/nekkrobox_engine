#pragma once


#include <string>

#include "openal/al.h"
#include "openal/alc.h"

#define XSOUND_H




class xSoundData
{
public:
  std::string name;
  unsigned int handle;

public:
  xSoundData(void);
  ~xSoundData(void);

  void clear(void);
  //ogg
  void loadFile(std::string fname);
  void loadMem(void * mem, int size);

  void loadWav(std::string fname);
  void loadMemWav(void * mem, int size);
};//xsnddata






class xSound
{
public:
  unsigned int handle;
  unsigned int buffer;
  int id;
  int owner;

  float vol; //base volume

public:
  //hacks for ambient
  int dataSlot;

  int uid;
  int active;

  float origVol;
  float mdist;

  bool paused;

public:
  xSound(void);
  ~xSound(void);

  void clear(void) ;
  void stop(void) ;
  void pause(void);
  void resume(void);

  //distance is fucked up -- 4096 full volume -- after that silence
  //for 2D sounds: set relative to true, ax,ay,az to 0.0f
  void play(float ax, float ay, float az, float gain = 1.0f, bool bRelative = false, bool bLoop = false, float dist = 8192.0f); //4096.0f); //8192.0f);

  //volume
  void setGain(float gain);

  void setPos(float ax, float ay, float az); //updates volume by distance
  //void updatePos(float ax, float ay, float az);

  void setSource(unsigned int buffid);

  bool isStopped(void);
  bool isPaused(void);
  bool isPlaying(void);


};//xsound





//windows supports max 256 sounds played at once
//we probably dont need that many


#define XSOUNDMAN_MAXSOUND 16

#define XSOUNDMAN_MAXAMBIENT 4

#define XSOUNDMAN_MAXDATA 512

class xSoundMan
{
public:

  ALCdevice* pDevice;
  ALCcontext* pContext;

  xSoundData vecData[XSOUNDMAN_MAXDATA];
  
  xSound vecSound[XSOUNDMAN_MAXSOUND];
  int it;  int curId;

  xSound vecAmb[XSOUNDMAN_MAXAMBIENT];
  
  float sndVol;
public:
  float cx,cy,cz; //internal listener pos

public:
  xSoundMan(void);
  ~xSoundMan(void) ;


  void init(void);
  void clear(void);



  void setSoundName(int slot , std::string name);
  std::string getSoundName(int slot);
  
  void loadSoundFile(int slot, std::string fname);
  void loadSoundMem(int slot,  void * mem, int size);

  void loadSoundWav(int slot, std::string fname);
  void loadSoundMemWav(int slot,  void * mem, int size);
  void playSound(int slot, float vol = 1.0f);
  void playSound3(int slot, int owner, float ax, float ay, float az, float vol = 1.0f, bool loop = false);
  
  
  void setListener(float ax, float ay, float az,  float nx, float ny, float nz);
 
  void xplaySound2(xSoundData * sd, float vol = 1.0f);
  void xplaySound3(xSoundData * sd, int owner, float ax, float ay, float az, float vol = 1.0f, bool loop = false);
 
public:

  //its all a mess but whatever
  //for now hacking ambient stuff in

    //  void startAmb(xSound * a, int slot, float ax, float ay, float az, float vol = 1.0f);

      //void feedAmb(int uid, int slot, float ax, float ay, float az);
      xSound * getAmb(int ambslot);
      int getAmbSlot(int ambslot);
      void setAmbSlot(int ambslot, int slot);
      void startAmb(int ambslot, bool twod, float vol, float maxd);
      void stopAmb(int ambslot);
      void pauseAmb(int ambslot);
      void resumeAmb(int ambslot);
      void setAmbVol(int ambslot, float vol);
      void setAmbPos(int ambslot, float ax, float ay, float az);

      //menu pause ambient: dont play but remember if its paused by other means
      // .. or just set volume to zero and restore it on unpause?



public:
  void setMasterVol(float vol = 1.0f);  
  void setMusicVol(float vol = 1.0f);
  void setSndVol(float vol = 1.0f);
  
  //need to call after changed sndvol
  void updateSndVol(void);


  void stopAllSound(void);

  bool stopSoundByOwner(int owner);
  void stopAllSoundWithOwner(void);

  void pauseAllSoundWithOwner(void);
  void resumeAllSoundWithOwner(void);


  void loadMusicFile(std::string fname);
  void setMusicMem(void * mem, int size); //handles freeing mem

  void playMusic(void);
  void resumeMusic(void);

  void updateMusic(void);

  void pauseMusic(void); 
  void stopMusic(void); 

  void closeMusic(void);

  
  //todo -- seek in music


  //TODO
  //void pauseAllSound(void) { }
  //void resumeAllSound(void) { }

  //void enableSound(void) { }
  //void muteSound(void) { }


};//classend
