

#pragma once 


//wdg62
typedef xActor*(*actFuncPtr)(void);
std::map <std::string, actFuncPtr> mapActFact;

int regLoadAct(std::string name, actFuncPtr a)
{
  //printf has no effect here -- its used before console is opened
  //but according to debug its working
  //printf("****\nregload  \"%s\" %p \n*****\n", name.c_str(), a);
  mapActFact[name] = a;
  return 1;
}//regmake

#define REGACT(x) xActor * make_##x(void) { return new x(); } int reg_##x(regLoadAct(#x,make_##x));
#define REG_ACT_FOR_LOAD(x) xActor * make_##x(void) { return new x(); } int reg_##x(regLoadAct(#x,make_##x));

//todo -- list registered actors
void debPrintRegLoadAct(void)
{
  FILE * f;
  f = fopen("deb_loadact.txt", "wt");
  fprintf(f, "numreg:%d\n-----------\n", mapActFact.size() );
  //saving to file because there might be a lot of them 
  std::map <std::string, actFuncPtr> ::iterator it;
  for (it = mapActFact.begin(); it != mapActFact.end(); it++)
  {    fprintf(f, "%s\n", it->first.c_str() );  }
  fprintf(f,"-------------\n");
  fclose(f);
  printf("******** \nwrote deb_loadact.txt \n *** \n");
}//debprintreg

//create empty objects for loading 
 
  // actors now can register themselves in their .h file
//e.g. REG_ACT_FOR_LOAD(xNuke)

//todo -- make it work with something that has .h and .cpp file for multi include


//same as makeact but only for classnames
xActor * createAct(std::string type)
{

  xActor * a; a = 0;

  actFuncPtr makeFunc;

  makeFunc = mapActFact[type];
  if (makeFunc == 0)
  { printf("no createact for [%s] \n", type.c_str()); return 0; }

  a = makeFunc();

  if (a==0){printf("no createact for [%s] \n", type.c_str());}


  return a;
}//createact





/*
//create empty objects for loading 

//same as makeact but only for classnames
xActor * createAct(std::string type)
{

  xActor * a; a = 0;
  //xActor
  if (type == "xBull")  { a = new xBull(); }
  else if (type == "xDecal")  { a = new xDecal(); }
  else if (type == "xSticky") { a = new xSticky(); }
  else if (type == "xDecalMover") { a = new xDecalMover(); }
  else if (type == "xDeco") { a = new xDeco(); }
  else if (type == "xSphereExplo") { a = new xSphereExplo(); }
  else if (type == "xCommonDeco") { a = new xCommonDeco(); }
  else if (type == "xSkelDecal") { a = new xSkelDecal(); }
  else if (type == "xLight") { a = new xLight(); }
  else if (type == "xMover") { a = new xMover(); }
  else if (type == "xTrig") { a = new xTrig(); }
  else if (type == "xMoveDoor") { a = new xMoveDoor(); }
  else if (type == "xMoveRotate") { a = new xMoveRotate(); }
//  else if (type == "xMonster") { a = new xMonster(); }
  else if (type == "xShard") { a = new xShard(); }
  else if (type == "xHat") { a = new xHat(); }
  else if (type == "xPuppetSkel") { a = new xPuppetSkel(); }
  else if (type == "xBlood") { a = new xBlood(); }
//  else if (type == "xGun") { a = new xGun(); }
  else if (type == "xItem") { a = new xItem(); }
  else if (type == "xGib") { a = new xGib(); }
  else if (type == "xGrenade") { a = new xGrenade(); }
  else if (type == "xTripMine") { a = new xTripMine(); }
  else if (type == "xPlasma") { a = new xPlasma(); }
  else if (type == "xRocket") { a = new xRocket(); }
  else if (type == "xPlayer") { a = new xPlayer(); }
  else if (type == "xSwitch") { a = new xSwitch(); }
  else if (type == "xLadder") { a = new xLadder(); }
  else if (type == "xWaterPlane") { a = new xWaterPlane(); }
  else if (type == "xWarp") { a = new xWarp(); }
  else if (type == "xCaustic") { a = new xCaustic(); }
  else if (type == "xScreenAct") { a = new xScreenAct(); }
  else if (type == "xSphere") { a = new xSphere(); }
  else if (type == "xBounceTest") { a = new xBounceTest(); }
  else if (type == "xFlyTest") { a = new xFlyTest(); }
  else if (type == "xRaptorTest") { a = new xRaptorTest(); }
  else if (type == "xCrate") { a = new xCrate(); }
  else if (type == "xExit") { a = new xExit(); }
  else if (type == "xDebris") { a = new xDebris(); }
  else if (type == "xScrap") { a = new xScrap(); }
  else if (type == "xMonitor") { a = new xMonitor(); }
  else if (type == "xCan") { a = new xCan(); }
  else if (type == "xMarker") { a = new xMarker(); }

  

  if (a==0){printf("no createact for [%s] \n", type.c_str());}


  return a;
}//createact

*/


