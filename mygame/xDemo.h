

#pragma once

#include <string>

#define XDEMO_H

//32bytes per frame ?
struct xDemoFrame
{
  int keyFlag;
  int selGun; //which gun player has switched to 
  float cx,cy,cz;
  float pitch, yaw;
  float dmx, dmy;  //reserved for mouse coords
};//xdemoframe

//roughly 4minutes max per demo (around 512kb max?)
#define MAXDEMOFRAME 16384

extern std::string demoMapName; 
extern int demoFrame;
extern int numDemoFrame;
extern xDemoFrame vecDemo[MAXDEMOFRAME];

extern void resetDemo(void); //reset for record
extern void saveDemoFrame(int i, int kf, int sg, float ax, float ay, float az, float pa, float ya);
extern xDemoFrame * getDemoFrame(int i);
extern void saveDemoFile(std::string fname);
extern void loadDemoMem(void * mem, int i);
extern void loadDemoFile(std::string fname);








