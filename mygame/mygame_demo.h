

#pragma once

void recFrame(void)
{
  //demo record
  if (recMode == 2)
  {
    xActor * a; 
    a = getAct(playerId);
    if (a!=0) { saveDemoFrame(demoFrame, getKeyFlag(), 
      selGun, a->pos.x,a->pos.y,a->pos.z, mvx, mvy);  }
    else if (a == 0) { saveDemoFrame(demoFrame, getKeyFlag(),
      selGun, camPos.x,camPos.y,camPos.z, mvx, mvy);  } 
    demoFrame += 1;
  }//endif
}//recframe

void playFrame(void)
{
  if (bDemo == false) {return; }
          
    xDemoFrame * xd;
    xd = getDemoFrame(demoFrame);
    demoFrame += 1;
    if (demoFrame >= numDemoFrame && numDemoFrame > 60)
    { gameState = -6; return; }
    setKeyFlag(xd->keyFlag);
    //nextGun = xd->nextGun;
    selGun = xd->selGun;
    xActor * a;
    a = getAct(playerId);
    if (a!=0)
    {
      a->setPosDemo(xd->cx,xd->cy,xd->cz);
      mvx = xd->pitch;
      mvy = xd->yaw;
    }//endif
      
}//playframe



static std::string demoName;
std::string getNextDemoName(std::string fname)
{
  static std::string lastFname;
  static int lastCount = 0;
  int i;
  FILE * f;
  std::string ret;
  char buf[32];

  if (lastFname != fname)
  { lastFname = fname; lastCount = 0; }
  else { lastCount += 1; }

  //this seems excessive but fopen is actually fast
  for (i=lastCount;i<8096;i+=1)
  {
    sprintf(buf, "%d", i);
    ret = fname + buf;
    f = fopen( (ret+".dmo").c_str(), "rb");
    if (f == 0) { return ret; }
    fclose(f);   
    lastCount = i;
  }//nexti

  return fname;
}//getnextdemofile


void nextDemo(void)
{
 static std::string lastDemo = "demo";
 static int lastid = -1;
 std::string str;

 gameState = 0;
    
 int i;
 for (i=0;i<99;i+=1)
 {
 
   str = makeStr("demo%d", lastid);
   lastid += 1; if (lastid >= 99) {lastid=0;}
   
   printf("dataexist [%s] \n", (dataDir+"demo/"+str+".dmo").c_str() );
   if (isDataExist(dataDir+"demo/"+str+".dmo")) { break; }   
 }//nexti

 if (i>=99){ str="demo"; gameState = -11; return;  }

 //todo -- ldemo to work with absolute path .. ?

    
  procLine("LDEMO "+str); 
  if (numDemoFrame<60){gameState=-10;}  

}//nextdemo
