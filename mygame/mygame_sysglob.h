

#pragma once




//system values -- dont save 


int mbutton = 0;
int mhold = 0;
int mup = 0;

int rbutton = 0;
int rhold = 0;

int sbutton = 0;
int shold = 0;

float mx = 0.0f;
float my = 0.0f;

float wmx = 0.0f;
float wmy = 0.0f;
float wmz = 0.0f;

float mvx = 0.0f; 
float mvy = 0.0f;

int dirtyConfig = 0;

int menuMode = 0;

int uiOver =  -1;
int btnOver = -1;
int btnPush = -1;
int btnDown = -1;
int btnDisable = -1; //only for menu

int recMode = 0; //dont save
int saveScreenSlot = -1; //save screenshot for save
int saveSlotLoaded = -1; //last save slot mouse was over

float sleft = 0.0f;
float sright = 640.0f;
int wMute = 0; 
int wMasterVol = 100;
int wMusicVol = 100; 
int wSndVol = 100;
int wFullScreen = 0;
int wMouseSpeed = 50;
int wMouseInvert = 0;
//int wMouseAim = 1;
int screenw = 640;
int screenh = 480;

int wMapReach = 0;  //only save in config 

int holdFire = 0;
int holdJump = 0;
int holdUp = 0;
int holdAltFire = 0;
int holdSpecFire = 0;
int holdUse = 0;
int holdKick = 0;
int holdBomb = 0;
int holdReload = 0;

bool debugView = false;
bool mapLoaded = false; //helper for load screen thread

