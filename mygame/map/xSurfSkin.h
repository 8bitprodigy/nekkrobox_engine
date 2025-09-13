

#pragma once

//-1 no mimpmap - nearest
//0 no mipmap - linear
//1 trilinear
//2 bilinear
//3 nearest 

//#define SURF_FILTER 1
//#define SURF_FILTER 3
static int surfFilter = 1;

//todo -- save all loaded skins with name on savegame ?


//make sure  xSkin.h #define MAXSKIN 16384
#define SURFSKINSTART 4096
#define MAXSURFSKIN 8192

static int numSurfSkin = 0;
static int lastSurfMap = -1;

typedef std::map <std::string, int> tdMapStrInt;
typedef std::map <int, std::string> tdStrMapInt;

static tdMapStrInt mapSurfSkin;
static tdStrMapInt mapSkinId;

void clearSurfSkin(void)
{
  numSurfSkin = 0;
  mapSurfSkin.clear();
  mapSkinId.clear();
}//clearsurfskin

//extern bool isFileExist(std::string fname);
extern bool isDataExist(std::string fname);
//extern std::string mapName;

extern std::string mapDir;
extern std::string dataDir;




void checkSurfDir(std::string name, std::string &fname)
{

  //map dir is searched first before calling this part

  if (isDataExist(fname)) { return; } fname = dataDir+"mapskin/"+name+".png"; 
  if (isDataExist(fname)) { return; } fname = dataDir+"meshdeco/"+name+".png"; 
  if (isDataExist(fname)) { return; } fname = dataDir+"mesh/"+name+".png"; 
  if (isDataExist(fname)) { return; } fname = dataDir+"wanim/"+name+".png"; 
  if (isDataExist(fname)) { return; } fname = fname = dataDir+""+name+".png";

}//checkdir


int getSurfSkinAdv(std::string name, int filter)
{
  int i; int num;

 // if (name=="none") {name="testskin";}
  i = mapSurfSkin[name];
  if (i == 0)
  {
    if (numSurfSkin >= MAXSURFSKIN) { return 0; }
    i = numSurfSkin+SURFSKINSTART; numSurfSkin+=1;
    std::string fname;
    fname= mapDir+"/"+name+".png"; //search in map folder first

    //go through all possible dirs 
      checkSurfDir(name, fname);

    if (isDataExist(fname) == false) { return 0; }

    setVecSkin(i, loadSkin(fname, false, filter));


    mapSurfSkin[name] = i;
    mapSkinId[i] = name;

    printf("mapskin [%s] [%d]  [%s] \n", name.c_str(), i, fname.c_str());
  }//endif

  return i;    
}//getsurfskinadv

/*
int getSurfSkinAdv(std::string name, int filter)
{ return getSurfSkinAdvNull(name, filter, false); }
*/

std::string getSurfSkinName(int i)
{
  std::string str;
  str = mapSkinId[i];
  return str;
}//getsurfskinname

int getSurfSkinId(std::string  name)
{
  return mapSurfSkin[name];
}//getsurfid


int getSurfSkinNull(std::string name)
{
  int i;
  //i = mapSurfSkin[name]; //  getSurfSkinAdv(name, surfFilter);
  i = getSurfSkinAdv(name, surfFilter);
  //if (i == 0) { i = getSurfSkinAdv("compmess", 1);}
  return i;
}//getsurfskin


int getSurfSkin(std::string name)
{
  int i;
  i = getSurfSkinAdv(name, surfFilter);
  if (i == 0) { i = getSurfSkinAdv("notfound", 1);}
  return i;
}//getsurfskin

