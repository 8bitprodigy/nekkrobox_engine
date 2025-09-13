#pragma warning (disable : 4786)
#pragma warning (disable : 4996)


#include <windows.h>
#include <Winuser.h>

#include <vector>
#include <math.h>

#include "xSound.h"



#pragma comment (lib, "gamex/openal/OpenAL32.lib")


#include "openal/stb_vorbis.h"


#define DR_WAV_IMPLEMENTATION
#include "openal/dr_wav.h"


xSoundData::xSoundData(void)
  { 
    handle = 0;  
    name = "none";
  }//ctor

xSoundData::~xSoundData(void)
  { 
   clear();
  }//dtor

void
xSoundData::clear(void)
  { 
    if (handle != 0) {    alDeleteBuffers(1, &handle); } handle = 0;

  }//clear




void 
xSoundData::loadFile(std::string fname) 
{
  FILE * f;  void * mem; int size;
  f = fopen(fname.c_str(), "rb");  if (f == 0) { return; }
  fseek(f, 0, SEEK_END);  size = ftell(f);
  fseek(f,0, SEEK_SET);
  mem = malloc(size); 
    fread(mem, size,1, f);
    loadMem(mem, size);
  free(mem);
  fclose(f);
}//loadfile



void 
xSoundData::loadWav(std::string fname) 
{
  FILE * f;  void * mem; int size;
  f = fopen(fname.c_str(), "rb");  if (f == 0) { return; }
  fseek(f, 0, SEEK_END);  size = ftell(f);
  fseek(f,0, SEEK_SET);
  mem = malloc(size); 
    fread(mem, size,1, f);
    loadMemWav(mem, size);
  free(mem);
  fclose(f);
}//loadfile

void 
xSoundData::loadMemWav(void * mem, int size)
{ 



  ALenum format;      ALsizei freq;
  unsigned int channels;
  unsigned int sampleRate;
  drwav_uint64 totalPCMFrameCount;
  int numshort; 
  short * data;

    data  = drwav_open_memory_and_read_pcm_frames_s16(mem,
      size,  &channels, &sampleRate, &totalPCMFrameCount);

    if (data == 0) 
    { printf("xSoundData: error opening wav file \n"); return; }

    alGenBuffers(1, &handle);
    if(alGetError() != AL_NO_ERROR) {  printf ("xSoundData: couldnt make buffer \n ");  return; }


    format = (channels == 2) ? AL_FORMAT_STEREO16 : AL_FORMAT_MONO16;
    freq = sampleRate;
    numshort = int(totalPCMFrameCount) * channels;

















      alBufferData(handle, format, data,  numshort * 2, freq);
 

    drwav_free(data);
}//loadmemwav

void 
xSoundData::loadMem(void * mem, int size)
{
  ALenum format;      ALsizei freq;
  stb_vorbis * oggfile;    stb_vorbis_info ogginfo;
  int numshort;    short * data;
  int err;

  clear();


  alGenBuffers(1, &handle);
    if(alGetError() != AL_NO_ERROR) {  printf ("xSoundData: couldnt make buffer \n ");  return; }

  
    //oggfile = stb_vorbis_open_filename((char *) fname.c_str() , 0, 0);
    oggfile = stb_vorbis_open_memory((unsigned char *)mem, size, &err, 0);

      if ( oggfile == 0 ) {  printf ("xSoundData: couldnt load ogg %d \n ", err);  clear();   return;  }

    ogginfo = stb_vorbis_get_info(oggfile);
      
      if (ogginfo.channels > 2) { printf ("xSoundData:  channel format not supported \n ");  clear();  return; } //crazy ass ogg files are not supported yet


    format = (ogginfo.channels == 2) ? AL_FORMAT_STEREO16 : AL_FORMAT_MONO16;
    //printf("sound data channels %d \n",ogginfo.channels );
    freq = ogginfo.sample_rate;
    numshort = stb_vorbis_stream_length_in_samples(oggfile) * (unsigned)ogginfo.channels;
 

    data = (short*) malloc(numshort*2); // new short[numshort];
    stb_vorbis_get_samples_short_interleaved(oggfile, ogginfo.channels, data, numshort);
    stb_vorbis_close(oggfile);

      alBufferData(handle, format, data,  numshort * 2, freq);
    free(data);
      //delete [] data;
  


    //printf("xSoundData: size: %d bytes  (%d k) (%0.2f m) \n", size, (size/1024), (((float)size/1024.0f)/1024.0f) );
}//loadmem





/*
void
xSoundData::loadFile(std::string fname) 
  {
     ALenum format;    ALsizei size;    ALsizei freq;
    stb_vorbis * oggfile;    stb_vorbis_info ogginfo;
    int numshort;    short * data;

    clear();


    alGenBuffers(1, &handle);
    if(alGetError() != AL_NO_ERROR) {  printf ("xSoundData: couldnt make buffer %s  \n ", fname.c_str());  return; }

  
    oggfile = stb_vorbis_open_filename((char *) fname.c_str() , 0, 0);

      if ( oggfile == 0 ) { printf ("xSoundData: couldnt load ogg %s \n ", fname.c_str() );    return;  }

    ogginfo = stb_vorbis_get_info(oggfile);
      
      if (ogginfo.channels > 2) { printf ("xSoundData:  channel format not supported %s \n ", fname.c_str() );   return; } //crazy ass ogg files are not supported yet


    format = (ogginfo.channels == 2) ? AL_FORMAT_STEREO16 : AL_FORMAT_MONO16;
    freq = ogginfo.sample_rate;
    numshort = stb_vorbis_stream_length_in_samples(oggfile) * (unsigned)ogginfo.channels;
    size = numshort * 2; // 2 == sizeof(short)


    data = new short[numshort];
    stb_vorbis_get_samples_short_interleaved(oggfile, ogginfo.channels, data, numshort);
    stb_vorbis_close(oggfile);

      alBufferData(handle, format, data, size, freq);
      delete [] data;


      printf("xSoundData: %s size: %d bytes  (%d k) (%0.2f m) \n", fname.c_str(), size, (size/1024), (((float)size/1024.0f)/1024.0f) );


  }//loadfile
*/










// the following db<->linear conversion functions come from Loki openAL linux driver
static const float logtab[] = {
   0.00f,    0.001f,   0.002f,   0.003f,   0.004f,
   0.005f,   0.01f,    0.011f,   0.012f,   0.013f,
   0.014f,   0.015f,   0.016f,   0.02f,    0.021f,
   0.022f,   0.023f,   0.024f,   0.025f,   0.03f,
   0.031f,   0.032f,   0.033f,   0.034f,   0.04f,
   0.041f,   0.042f,   0.043f,   0.044f,   0.05f,
   0.051f,   0.052f,   0.053f,   0.054f,   0.06f,
   0.061f,   0.062f,   0.063f,   0.064f,   0.07f,
   0.071f,   0.072f,   0.073f,   0.08f,    0.081f,
   0.082f,   0.083f,   0.084f,   0.09f,    0.091f,
   0.092f,   0.093f,   0.094f,   0.10f,    0.101f,
   0.102f,   0.103f,   0.11f,    0.111f,   0.112f,
   0.113f,   0.12f,    0.121f,   0.122f,   0.123f,
   0.124f,   0.13f,    0.131f,   0.132f,   0.14f,
   0.141f,   0.142f,   0.143f,   0.15f,    0.151f,
   0.152f,   0.16f,    0.161f,   0.162f,   0.17f,
   0.171f,   0.172f,   0.18f,    0.181f,   0.19f,
   0.191f,   0.192f,   0.20f,    0.201f,   0.21f,
   0.211f,   0.22f,    0.221f,   0.23f,    0.231f,
   0.24f,    0.25f,    0.251f,   0.26f,    0.27f,
   0.271f,   0.28f,    0.29f,    0.30f,    0.301f,
   0.31f,    0.32f,    0.33f,    0.34f,    0.35f,
   0.36f,    0.37f,    0.38f,    0.39f,    0.40f,
   0.41f,    0.43f,    0.50f,    0.60f,    0.65f,
   0.70f,    0.75f,    0.80f,    0.85f,    0.90f,
   0.95f,    0.97f,    0.99f };
const int logmax = sizeof logtab / sizeof *logtab;

float linearToDB(float value)
{
   if(value <= 0.f)
      return(0.f);
   if(value >= 1.f)
      return(1.f);
   return(logtab[(unsigned int)(logmax * value)]);
}




xSound::xSound(void) 
{ 
  handle = 0; 
  buffer = 0; 
  id = -1; 
  owner = -1;
  vol = 1.0f; 
  dataSlot = -1;
  uid = -1;
  active = 0;
  paused = false; 
  origVol = 0.0f;
  mdist = 8192.0f;
}//ctor

xSound::~xSound(void) { clear(); }

void 
xSound::clear(void) 
  {
    stop();
    if (handle != 0) {  if (alIsSource(handle)) { alDeleteSources(1, &handle); }   }    handle = 0;
    //dataSlot = -1;
  }//clear


void 
xSound::stop(void) 
  {
    if (handle == 0) { return; }
    paused = false;
    alSourceStop(handle);
  }//stop


void 
xSound::pause(void) 
  { 
    if (handle == 0) { return; }
    if (paused) { return; }
//    printf("xsound pause call %d \n", handle);
    paused = true;
    alSourcePause(handle);  
  }//pause

void 
xSound::resume(void) 
  { 
    if (handle == 0) { return; }
    if (paused == false) { return; }
    //printf("xsound resume \n");
    paused = false;
    alSourcePlay(handle);  
  }//pause

static float g_sndVol = 1.0f;
  
void 
xSound::setGain(float gain)
{
  if (handle == 0) { return; }
   alSourcef (handle, AL_GAIN,    linearToDB(g_sndVol * gain)   );
}//setgain




static float hearPos[3] = {0.0f, 0.0f, 0.0f};
inline static float getMag(float ax, float ay, float az)
{ return sqrtf(ax*ax+ay*ay+az*az); }

void 
xSound::setPos(float ax, float ay, float az)
{
  if (handle == 0) { return; }

  //alSource3f(handle, AL_POSITION, ax, ay, az);
  float t;
  float d;
  float dist;

  dist = mdist;

   d = getMag(ax-hearPos[0], ay-hearPos[1], az-hearPos[2]);
    if (d<1.0f) { d = 1.0f; }
    t = 1.0f - (d / dist);
    if (t < 0.01f) { t = 0.01f; }
    if (t > 1.0f) { t = 1.0f; }
  
    alSourcef (handle, AL_GAIN,     linearToDB( origVol * t )    );
 
    alSource3f(handle, AL_POSITION, ax, ay, az);


}//setpos

/*
void 
xSound::updatePos(float ax, float ay, float az)
{
    if (handle == 0) { return; }

    float t, d;
    d = getMag(ax-hearPos[0], ay-hearPos[1], az-hearPos[2]);
    if (d<1.0f) { d = 1.0f; }
    t = 1.0f - (d / dist);
    if (t < 0.01f) { t = 0.01f; }
    if (t > 1.0f) { t = 1.0f; }

    alSourcef (handle, AL_GAIN,     linearToDB( origVol * t )    );
    alSource3f(handle, AL_POSITION, ax, ay, az);

}//updatepos
*/



  //for 2D sounds: set relative to true, ax,ay,az to 0.0f
void 
xSound::play(float ax, float ay, float az, float gain, bool bRelative, bool bLoop, float dist) 
  {
    if (handle == 0) { return; }
    
    //2 solutions
    // 1. drop openal like a bad habit
    // 2. make own distance volume calculation 

    //it still refuses to work properly
    //after all we need to convert to linear gain
    //put its a step forward

    float t;
    float d;
    if (bRelative) { t = 1.0f; }
    else 
    {
      d = getMag(ax-hearPos[0], ay-hearPos[1], az-hearPos[2]);
      if (d<1.0f) { d = 1.0f; }
      t = 1.0f - (d / dist);
      if (t < 0.01f) { t = 0.01f; }
      if (t > 1.0f) { t = 1.0f; }
    }//endif 


      alSourcef (handle, AL_GAIN,     linearToDB( gain * t )    );
      alSourcef (handle, AL_PITCH,    1.0      );
      alSource3f(handle, AL_POSITION, ax, ay, az);
      alSource3f(handle, AL_VELOCITY, 0.0f, 0.0f, 0.0f);

      alSourcef (handle,  AL_ROLLOFF_FACTOR, 0.0f); //turn off openal distance 

  
      alSourcei (handle, AL_LOOPING,  bLoop ? AL_TRUE : AL_FALSE );
      alSourcei (handle, AL_SOURCE_RELATIVE,  bRelative ? AL_TRUE : AL_FALSE );
  

    alSourcePlay(handle);

    paused = false;
    origVol = gain;
    mdist = dist;

  }//play




void 
xSound::setSource(unsigned int buffid)
  {
    clear();
    int err;

    alGenSources(1, &handle);
    err =  alGetError();
    if( err != AL_NO_ERROR) { printf("xSound: setSource -- error  0x%08x \n", err);  return;}

    //printf("setSource %u %d \n", handle, alIsSource(handle) ? 1 : 0);

    buffer = buffid;
      alSourcei (handle, AL_BUFFER,   buffer   );

      err =  alGetError();
    if( err != AL_NO_ERROR) { printf("xSound: setSource -- error2  0x%08x \n", err);  return;}
 

  }//setSource



bool 
xSound::isStopped(void)
  {
  if (handle == 0) { return false; }

    int state;
    alGetSourcei(handle, AL_SOURCE_STATE, &state);
    return (state == AL_STOPPED);   

  }//ispaused


bool
xSound::isPaused(void)
  {
  if (handle == 0) { return false; }

    int state;
    alGetSourcei(handle, AL_SOURCE_STATE, &state);
    return (state == AL_PAUSED);    

  }//ispaused


bool 
xSound::isPlaying(void)
  {
    if (handle == 0) { return false; }

    int state;
    alGetSourcei(handle, AL_SOURCE_STATE, &state);
    return (state == AL_PLAYING);    
  }//isplaying















xSoundMan::xSoundMan(void) 
{ 
  pDevice = 0; 
  pContext = 0; 
  it = 0; curId = 1; sndVol = 1.0f; 
  cx = 0.0f;
  cy = 0.0f;
  cz = 0.0f;

}//ctor

xSoundMan::~xSoundMan(void) 
{ clear(); }


void 
xSoundMan::init(void)
  {

    pDevice = alcOpenDevice(0);
    if (pDevice == 0) { printf("xSoundMan: error: couldn't open device \n"); return; }

  
  
    pContext = alcCreateContext(pDevice, 0);
    alcMakeContextCurrent(pContext);
    if (pContext == 0)  { printf("xSoundMan: error: couldn't create context \n");  alcCloseDevice (pDevice);    return;   }

    if (!alcMakeContextCurrent (pContext))  {  printf("xSoundMan: error: couldn't set context \n");   alcDestroyContext (pContext);      alcCloseDevice (pDevice); return; }
 
    //alGetError();

    ALfloat ListenerPos[] = { 0.0, 0.0, 0.0 };
    ALfloat ListenerVel[] = { 0.0, 0.0, 0.0 };
    ALfloat ListenerOri[] = { 0.0, 0.0, -1.0,  0.0, 1.0, 0.0 };

    alListenerfv(AL_POSITION,    ListenerPos);
    alListenerfv(AL_VELOCITY,    ListenerVel);
    alListenerfv(AL_ORIENTATION, ListenerOri);

    alListenerf(AL_GAIN, 0.99f);

      // alDistanceModel(AL_LINEAR_DISTANCE);

    alDistanceModel(AL_LINEAR_DISTANCE_CLAMPED);
   //  alDistanceModel(AL_INVERSE_DISTANCE_CLAMPED);


  }//init


void 
xSoundMan::clear(void)
  {
    stopMusic();
    stopAllSound();
    //storeBuff.clear();

    alcMakeContextCurrent(0);
    if (pContext != 0) { alcDestroyContext(pContext); } pContext = 0;
    if (pDevice != 0) { alcCloseDevice(pDevice);  }  pDevice = 0;
  }//clear

  
void 
xSoundMan::setListener(float ax, float ay, float az,  float nx, float ny, float nz)
{
  ALfloat ListenerPos[] = { ax, ay, az };
  ALfloat ListenerOri[] = { nx, ny, nz,  0.0, 1.0, 0.0 };

  alListenerfv(AL_POSITION,    ListenerPos);
  alListenerfv(AL_ORIENTATION, ListenerOri);

  cx = ax;
  cy = ay;
  cz = az;

  hearPos[0] = ax;
  hearPos[1] = ay;
  hearPos[2] = az;

    
}//setlistener 

    
void 
xSoundMan::setSoundName(int slot , std::string name)
{
  if (slot < 0 || slot >= XSOUNDMAN_MAXDATA) { return; }
  xSoundData * a;   a = &(vecData[slot]);
  a->name = name;
}//setname

std::string 
xSoundMan::getSoundName(int slot)
{
 if (slot < 0 || slot >= XSOUNDMAN_MAXDATA) { return "none"; }
  xSoundData * a;   a = &(vecData[slot]);
  return a->name;
}//getname


  
void xSoundMan::loadSoundFile(int slot, std::string fname)
{
  if (slot < 0 || slot >= XSOUNDMAN_MAXDATA) { return; }
  xSoundData * a;   a = &(vecData[slot]);   a->loadFile(fname); 
}//loadfile

void xSoundMan::loadSoundMem(int slot,  void * mem, int size)
{
  if (slot < 0 || slot >= XSOUNDMAN_MAXDATA) { return; }
  xSoundData * a;   a = &(vecData[slot]);  a->loadMem(mem, size);
}//loadmem

void xSoundMan::loadSoundWav(int slot, std::string fname)
{
  if (slot < 0 || slot >= XSOUNDMAN_MAXDATA) { return; }
  xSoundData * a;   a = &(vecData[slot]);   a->loadWav(fname); 
}//loadfile

void xSoundMan::loadSoundMemWav(int slot,  void * mem, int size)
{
  if (slot < 0 || slot >= XSOUNDMAN_MAXDATA) { return; }
  xSoundData * a;   a = &(vecData[slot]);  a->loadMemWav(mem, size);
}//loadmem
void xSoundMan::playSound(int slot, float vol)
{
  if (slot < 0 || slot >= XSOUNDMAN_MAXDATA) { return; }
  xSoundData * a; a = &(vecData[slot]); 
  if (a->handle == 0) { return; }
  xplaySound2(a, vol);
}//playsound

 
void xSoundMan::playSound3(int slot, int owner, float ax, float ay, float az, float vol, bool loop)
{
  if (slot < 0 || slot >= XSOUNDMAN_MAXDATA) { return; }
  xSoundData * a; a = &(vecData[slot]); 
  if (a->handle == 0) { return; }

  xplaySound3(a, owner, ax,ay,az, vol, loop);
   // xplaySound2(a, vol);

}//playsound


  


void 
xSoundMan::updateSndVol(void)
{
  xSound * a;int i;  
    for (i = 0; i < XSOUNDMAN_MAXSOUND; i++) 
    { a = &(vecSound[i]);
     // if (a->isPlaying() == false)  {  continue;  } 
      a->setGain(a->vol * sndVol);
    }//nexti
}//sndvol


/*
void xSoundMan::startAmb(xSound * a, int slot, float ax, float ay, float az, float vol)
{
 xSoundData * sd;
  
  if (slot < 0 || slot >= XSOUNDMAN_MAXDATA) { return; }
  sd = 0; sd = &(vecData[slot]); 
  if (sd->handle == 0) { return; }
  if (a == 0) { return; }

    a->setSource(sd->handle);
    a->vol = vol;
    a->play(ax, ay, az,  vol * sndVol, false, true);

}//xplaysound
*/


xSound * 
xSoundMan::getAmb(int ambslot)
{
  if (ambslot<0 || ambslot >= XSOUNDMAN_MAXAMBIENT) { return &vecAmb[0]; }
  return &vecAmb[ambslot];
}//getamb


int 
xSoundMan::getAmbSlot(int ambslot)
{
  if (ambslot<0 || ambslot >= XSOUNDMAN_MAXAMBIENT) { return -1; }
  return vecAmb[ambslot].dataSlot;

}//return


void 
xSoundMan::setAmbSlot(int ambslot, int slot)
{
  xSoundData * sd;
  if (slot < 0 || slot >= XSOUNDMAN_MAXDATA) { return; }
  if (ambslot<0 || ambslot >= XSOUNDMAN_MAXAMBIENT) { return; }
   sd = 0; sd = &(vecData[slot]); 
  if (sd->handle == 0) { return; }

  printf("setambslot %d %d \n", ambslot, slot);
  
  stopAmb(ambslot);
  xSound * a;
  a = &vecAmb[ambslot];
  
  a->dataSlot = slot;

  a->setSource(sd->handle);


}//setambslot

void 
xSoundMan::startAmb(int ambslot, bool twod, float vol, float maxd)
{
  if (ambslot<0 || ambslot >= XSOUNDMAN_MAXAMBIENT) { return; }
 xSound * a;
  a = &vecAmb[ambslot];
//  a->play(0,0,0, 1.0f, twod, true,  maxd);
  a->play(0,0,0, vol, twod, true,  maxd);
}//startamb

void 
xSoundMan::stopAmb(int ambslot)
{
  if (ambslot<0 || ambslot >= XSOUNDMAN_MAXAMBIENT) { return; }
  xSound * a;
  a = &vecAmb[ambslot];
  a->stop();
}//stopamb


void 
xSoundMan::pauseAmb(int ambslot)
{
  if (ambslot<0 || ambslot >= XSOUNDMAN_MAXAMBIENT) { return; }
 // printf("pauseamb \n");
  xSound * a;
  a = &vecAmb[ambslot];
  a->pause();
}//pauseamb

void 
xSoundMan::resumeAmb(int ambslot)
{
  if (ambslot<0 || ambslot >= XSOUNDMAN_MAXAMBIENT) { return; }
  xSound * a;
 //   printf("resumeamb \n");
  a = &vecAmb[ambslot];
  a->resume();

}//resumeamb

void 
xSoundMan::setAmbVol(int ambslot, float vol)
{
  if (ambslot<0 || ambslot >= XSOUNDMAN_MAXAMBIENT) { return; }
  xSound * a;
  a = &vecAmb[ambslot];
  a->setGain(vol);
}//ambvol

void 
xSoundMan::setAmbPos(int ambslot, float ax, float ay, float az)
{
  if (ambslot<0 || ambslot >= XSOUNDMAN_MAXAMBIENT) { return; }
  xSound * a;

  a = &vecAmb[ambslot];

  a->setPos(ax,ay,az);

}//ambpos







void 
xSoundMan::xplaySound3(xSoundData * sd, int owner, float ax, float ay, float az, float vol, bool loop)
{
  //attempt to find a free soundchannel
    xSound * a;
    int i;  for (i = 0; i < XSOUNDMAN_MAXSOUND; i++) 
    { a = &(vecSound[it]);
      if (a->isPlaying() == false)  {  break;  }      
      it += 1; if (it >= XSOUNDMAN_MAXSOUND) { it = 0;}
    }//nexti

    a = &(vecSound[it]);
    it += 1; if (it >= XSOUNDMAN_MAXSOUND) { it = 0;}

    //printf("xplaysound3 %d  %d \n", sd->handle, it );

    curId += 1;    
    a->id = curId;
    a->setSource(sd->handle);
    a->vol = vol;
    a->play(ax, ay, az,  vol * sndVol, false, loop);

    a->owner = owner;

}//playsound3
  
  

void 
xSoundMan::xplaySound2(xSoundData * sd, float vol)
{

  //attempt to find a free soundchannel
    xSound * a;
    int i;  for (i = 0; i < XSOUNDMAN_MAXSOUND; i++) 
    { a = &(vecSound[it]);
      if (a->isPlaying() == false)  {  break;  }      
      it += 1; if (it >= XSOUNDMAN_MAXSOUND) { it = 0;}
    }//nexti
    a = &(vecSound[it]);
    it += 1; if (it >= XSOUNDMAN_MAXSOUND) { it = 0;}

    curId += 1;    
    a->id = curId;
    a->setSource(sd->handle);
    a->vol = vol;
    a->play(0,0,0,  vol * sndVol, true, false);

    //non 3D sounds need to use relative coords

     // printf("playing sound %s  %d  %d \n", wname.c_str(), a->id, it );


    return;
  }//playsound


void xSoundMan::pauseAllSoundWithOwner(void)
{
  int i;
 for (i = 0; i < XSOUNDMAN_MAXSOUND; i+=1)  
  {
    if (vecSound[i].owner  > 0)
    { vecSound[i].pause(); }
 }//nexti
}//pauseall

void xSoundMan::resumeAllSoundWithOwner(void)
{
  int i;
 for (i = 0; i < XSOUNDMAN_MAXSOUND; i+=1)  
  {
    if (vecSound[i].owner  > 0)
    { vecSound[i].resume(); }
 }//nexti

}//resumeall

void
xSoundMan::stopAllSound(void) 
  {
    //.. why am i clearing again.. ??
    int i;
    for (i = 0; i < XSOUNDMAN_MAXSOUND; i+=1)  
    {  vecSound[i].clear(); }
    it = 0;   curId = 0;
  }//stopall

void 
xSoundMan::stopAllSoundWithOwner(void)
{
  int i;
 for (i = 0; i < XSOUNDMAN_MAXSOUND; i+=1)  
  {
    if (vecSound[i].owner  > 0)
    { 
      vecSound[i].stop();
      vecSound[i].clear(); 
    }
   }//nexti
}//stopallowner

bool 
xSoundMan::stopSoundByOwner(int owner)
{
  bool ret;  int i; 
  ret = false;
  if (owner == -1) { return false; }
  for (i = 0; i < XSOUNDMAN_MAXSOUND; i+=1)  
  {
    if (vecSound[i].owner == owner)
    {
      vecSound[i].stop(); ret = true;
      vecSound[i].owner = -1;
    }
  }
  return ret;
}//stopsound


void 
xSoundMan::setMasterVol(float vol)
{
  if (vol >= 1.0f) { vol = 0.99f; }
  alListenerf(AL_GAIN, vol);
 // printf("mastervol %0.2f \n", vol);
}//setvol

void 
xSoundMan::setSndVol(float vol)
{
  sndVol = vol;  
  g_sndVol = vol;
  updateSndVol();
}//setsndvol









#define XMUSNUMBUFFER 3

bool musicProt = false;


//TODO -- allow more than one
class xSoundStream
{
public:
  std::string wname;

public:
    unsigned int que;
    unsigned int offset;
    stb_vorbis * oggfile;
    stb_vorbis_info ogginfo; 
    
    unsigned int numChan;
    unsigned int rate;
    unsigned int numSamp;
    unsigned int format;

    unsigned int handle; //sound handle
    ALuint vecBuffer[XMUSNUMBUFFER]; 
    ALuint curBuffer; 

    void * fileMem; //streamed from memory
    int memSize;
   
    int numShort; //aka filesize 
    short * buffer;
 
    float volume;
public:

  xSoundStream(void)
  {
    que = 0;    offset = 0;    oggfile = 0;
    numChan = 0;    rate = 0;    numSamp = 0;
    format = 0;    handle = 0;      buffer = 0;
    numShort = 0;

    fileMem = 0; memSize = 0;
    volume = 1.0f;
  }//ctor

  ~xSoundStream(void)
  {
    clear();
    
  }//dtor


  void clear(void)
  {
    stop();
    if (buffer != 0) { delete [] buffer; } buffer = 0;
    numShort = 0;
    if (fileMem != 0) { free(fileMem); } fileMem = 0;
    memSize = 0;
  }//clear



  void setMem(void * mem, int size)
  {
    clear();
      fileMem = mem;
      memSize = size;
      openMusic(fileMem, memSize);
  }//setmem


  void loadFile(std::string fname)
  {
    FILE * f;  void * mem; int size;
    f = fopen(fname.c_str(), "rb");  if (f == 0) { return; }
    fseek(f, 0, SEEK_END);  size = ftell(f);
    fseek(f,0, SEEK_SET);
    mem = malloc(size); 
      fread(mem, size, 1, f);
      setMem(mem, size);
    fclose(f);
  }//loadfile


/*
  void loadMusic(std::string fname) 
  {
    clear();


     oggfile = stb_vorbis_open_filename((char *) fname.c_str() , 0, 0);
       if ( oggfile == 0 ) { printf ("xSoundStream: couldnt load ogg %s \n ", fname.c_str() );  return;  }
*/


  

  void openMusic(void * mem, int size)
  {
    int err; int musOffset;

    musOffset = 0;
    if (musicProt) { musOffset = 69; } //ill probably forget about this //and indeed i did
     
    oggfile = stb_vorbis_open_memory((unsigned char *)mem+musOffset, size, &err, 0);
      if ( oggfile == 0 ) {  printf ("xSoundStream: couldnt load ogg %d \n ", err);  clear();   return;  }

     ogginfo = stb_vorbis_get_info(oggfile);
       if (ogginfo.channels > 2) { printf ("xSoundStream:  number of channels not supported \n "); clear(); return; }


     //todo -- only stereo seems to work??
        //update: nah relative was not set for music (also stereo ignores relative)

     numChan = ogginfo.channels;
     rate = ogginfo.sample_rate;
     numSamp = stb_vorbis_stream_length_in_samples(oggfile) * (unsigned int)ogginfo.channels;
     format =  (ogginfo.channels == 2) ? AL_FORMAT_STEREO16 : AL_FORMAT_MONO16;

     numShort = rate * numChan * 1; //1 -- number of seconds
     buffer = new short[numShort];
   
    
      int bufsize;
      bufsize = (rate * numChan * 2);
        printf("number of bytes in buffer:  %d   kb: %d \n ", bufsize, (bufsize / 1024)   );


  
       alGenBuffers(XMUSNUMBUFFER, vecBuffer);

      alGenSources(1, &handle);
      alSourcei(handle, AL_BUFFER, 0);

      int k;
      int i;
        for (i = 0; i < XMUSNUMBUFFER;)
        {
          k = stb_vorbis_get_samples_short_interleaved(oggfile, numChan, &buffer[0], numShort);

          k *= numChan;
          que += k;


          if (k > 0) { alBufferData(vecBuffer[i++], format, &buffer[0], (ALsizei)(k * 2), rate); }
        
          if (k < numShort) { break; }
        }//nexti


        if (i > 0)      {  alSourceQueueBuffers(handle, i, vecBuffer);    alSourcePlay(handle);   }
        if (que >= numSamp)    {   que = 0;   stb_vorbis_seek_start(oggfile);   }
  }//playmusic



  void stop(void) 
  {
    if (alIsSource(handle) == false) { return; } 

    alSourceStop(handle);
    alSourcei(handle, AL_BUFFER, 0);
    alDeleteBuffers(XMUSNUMBUFFER, vecBuffer);
    
    stb_vorbis_close(oggfile);

    alSourcei(handle, AL_BUFFER, 0);
    alDeleteSources(1, &handle);

    handle = 0;
  }//stop



  void pause(void)
  {
    if (alIsSource(handle) == false) { return; } 
    alSourcePause(handle); 
  }//pause

  void resume(void)
  {
   if (alIsSource(handle) == false) { return; } 
   alSourcePlay(handle); 
   setVol(volume);
  }//resume


  
  
  
  void setVol(float vol = 1.0f)
  {
    volume = vol;
    if (alIsSource(handle) == false) { return; } 
      alSourcef (handle, AL_GAIN,  linearToDB(vol) );
      alSourcei (handle, AL_SOURCE_RELATIVE, AL_TRUE);
  }//setvol


  void update(void) 
  {
 
    if (alIsSource(handle) == false) { return; } 

    int state;    int samples;
    ALint bytes, bits;
    int k;


    alGetSourcei(handle, AL_SOURCE_STATE, &state);

    if (state == AL_PLAYING && que < numSamp)
    {

      alGetSourcei(handle, AL_BUFFERS_PROCESSED, &k);

      while (k > 0)
      {
        k -= 1;

        alSourceUnqueueBuffers(handle, 1, &curBuffer);


        alGetBufferi(curBuffer, AL_SIZE, &bytes);
        alGetBufferi(curBuffer, AL_BITS, &bits);

        offset += (bytes * 8) / bits;

        samples = stb_vorbis_get_samples_short_interleaved(oggfile, numChan, &buffer[0], numShort);

        samples *= numChan;
        que += samples;


        if (samples > 0)
        {
          alBufferData(curBuffer, format, &buffer[0], (ALsizei)(samples * 2), rate);
          alSourceQueueBuffers(handle, 1, &curBuffer);
        }
        

        if (samples < numShort) { break; }
    
       }//wend


      if (que >= numSamp) { que = 0;  stb_vorbis_seek_start(oggfile); printf(" replaying music \n");    }
      if (offset >= numSamp) { offset -= numSamp; }


    }//endif

  }//update




};//xmusic




//there can be only one
static xSoundStream myMusic;



void xSoundMan::loadMusicFile(std::string fname) { myMusic.loadFile(fname); myMusic.pause();  }
void xSoundMan::setMusicMem(void * mem, int size) { myMusic.setMem(mem, size); myMusic.pause();  }
void xSoundMan::playMusic(void){  myMusic.resume();}
void xSoundMan::updateMusic(void) { myMusic.update();  }
void xSoundMan::stopMusic(void) {  myMusic.stop(); }
void xSoundMan::closeMusic(void) {  myMusic.clear(); }

void xSoundMan::pauseMusic(void) {  myMusic.pause();}
void xSoundMan::resumeMusic(void){  myMusic.resume();}

void xSoundMan::setMusicVol(float vol) { myMusic.setVol(vol * 0.80f); }



