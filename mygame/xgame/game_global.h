

#pragma once





int curGun = 0;
int nextGun = 0;
int selGun = 0; //new!
int nextGunAfterFire = -1;
extern int gunWait;


int revAmmo = 0;
int revChamb = 0;

struct xMapStart
{
  int curGun;

  int revAmmo;
  int revChamb;

};//xmapstart

xMapStart startItem;


void ammoCheat(int ammo)
{
  revAmmo = ammo;
}//ammocheat


void setMapStart(xSaveInfo * xs)
{
  xs->setInt("start_curGun", startItem.curGun);
  xs->setInt("start_revAmmo", startItem.revAmmo);
  xs->setInt("start_revChamb", startItem.revChamb);
}//endif

void saveMapStartItem(void) 
{
  startItem.curGun = curGun;

  startItem.revAmmo = revAmmo;
  startItem.revChamb = revChamb;

}//savemapstart

void loadMapStartItem(void) 
{
  printf("** loading map start items ** \n");
  curGun = startItem.curGun;
  nextGun = curGun;
  selGun = curGun;
  nextGunAfterFire = -1;

  revAmmo = startItem.revAmmo;
  revChamb = startItem.revChamb;



}//loadmapstart

struct xChutMsg
{
 std::string curMsg;
 int curChar;
 float msgx;
 float msgy;
 int showMsg;
 int cut;
 int cutMode;
 gamex::xVec3f msgRgb;
 float alpha;

 xChutMsg(void);
 void reset(void);
};//chutmsg

xChutMsg::xChutMsg(void) { reset(); }

void 
xChutMsg::reset(void)
{
 curMsg = "reset";
 curChar = 0;
 msgx = 16;
 msgy = 16;
 showMsg = -1;
 cut = 0;
 cutMode = 0;
 msgRgb = 1.0f;
 alpha = 0.0f;

}//reset

xChutMsg chutMsg;
int curChutMsg = 0;

void setChutMsg(xSaveInfo * xs)
{
  xs->setStr("chutMsg.curMsg", chutMsg.curMsg);
  xs->setInt("chutMsg.curChar", chutMsg.curChar);
  xs->setFloat("chutMsg.msgx", chutMsg.msgx);
  xs->setFloat("chutMsg.msgy", chutMsg.msgy);
  xs->setInt("chutMsg.showMsg", chutMsg.showMsg);
  xs->setInt("chutMsg.cut", chutMsg.cut);
  xs->setInt("chutMsg.cutMode", chutMsg.cutMode);
  xs->setVec3f("chutMsg.msgRgb", chutMsg.msgRgb);
  xs->setFloat("chutMsg.alpha", chutMsg.alpha);

  xs->setInt("curChutMsg", curChutMsg);
}//setchutmsg


void updateChutMsg(void)
{
   if (chutMsg.showMsg > 0) { chutMsg.showMsg -= 1; }
   if (gt%3==0) { chutMsg.curChar += 1; }

   if (chutMsg.showMsg > 0) 
   {
     chutMsg.alpha += 0.01f;
     if (chutMsg.alpha > 1.0f) {chutMsg.alpha =  1.0f; }
   }
   else if (chutMsg.alpha > 0.0f && chutMsg.curChar >= chutMsg.curMsg.size() )
   {
     chutMsg.alpha -= 0.01f;
     if (chutMsg.alpha <= 0.0f) {chutMsg.alpha =  0.0f; }
   }//endif


   /*
   chutMsg.showMsg = 30;
   chutMsg.msgx = 320;
   chutMsg.msgy = 160;
   chutMsg.curMsg = "MESSAGE FROM CHUTULU";
   */
}//updatechutmsg

void resetChutMsg(void)
{
  chutMsg.alpha = 0.0f;
  chutMsg.showMsg = 0;
  chutMsg.curChar = 0;

}//resetmsg

void sendChutMsg(std::string msg)
{

  chutMsg.msgRgb.setValue(0.3f, 1.0f, 0.0f);
   chutMsg.curChar = 0;
   chutMsg.showMsg = 230;
   chutMsg.msgx = 320;
   chutMsg.msgy = 160;
  chutMsg.curMsg = "\"" + msg + "\"";
}//sendchutmsg


void nextChutMsg(void)
{
  

  curChutMsg += 1;
  if (curChutMsg >= 6) { curChutMsg = 1; }

  if (curChutMsg == 1) { sendChutMsg("Is your icebox running?"); return; }
  else if (curChutMsg == 2) { sendChutMsg("Can you hear me now?"); return; }
  else if (curChutMsg == 3) { sendChutMsg("Is Mr Wall there?"); return;  }
  else if (curChutMsg == 4) { sendChutMsg("May I speak to Mr Hugh Jass?"); return;  }
  else if (curChutMsg == 5) { sendChutMsg("Do you have Prince Albert in a can?"); return; }
  else if (curChutMsg == 6) { sendChutMsg("I'm looking for Conflict-amphibians"); return; }
  else if (curChutMsg == 7) { sendChutMsg("Roy, come and get this goddamn cat!"); return; }

  

}//nextchutmsg



int gunWait = 0;  //wait between changing guns
int selWait = 0; //prevent selecting new gun for x frames
int kickWait = 0;  //wait between kicks
int prevFocusId = -1; //previously in focus
int useWait = 0; //wait after use //check if saved

int heldAct = -1; //actor held by player
gamex::xVec3f heldPos; //position at actor is held

int boredTime = 0; //extra animation of gun after some time passed
int lastDoorClose = 0; //wait x frames between new door clouse sound (no need to save just reset)
int lastDoorOpen = 0; //same but for open


int hudGunTime = 0;
float hudGunAmount = 0.0f;


//save/load values 
void setGameGlob(xSaveInfo * xs)
{
  setGameItem(xs);
  setGameGun(xs);   //variables for drawing guns 
  setMapStart(xs);  //restore guns at start of map
  setChutMsg(xs);

  xs->setInt("hudGunTime",  hudGunTime);
  xs->setFloat("hudGunAmount", hudGunAmount);
 
  xs->setInt("curGun", curGun);
  xs->setInt("nextGun", nextGun);
  xs->setInt("selGun", selGun);
  xs->setInt("nextGunAfterFire", nextGunAfterFire);
  xs->setInt("gunWait", gunWait);
  xs->setInt("selWait", selWait);

  xs->setInt("boredTime", boredTime);

  xs->setInt("kickWait", kickWait);
  xs->setInt("prevFocusId", prevFocusId);
  xs->setInt("useWait", useWait);

  xs->setInt("heldAct", heldAct);
  xs->setVec3f("heldPos", heldPos);

  xs->setInt("revAmmo", revAmmo);
  xs->setInt("revChamb", revChamb);

}//setglob



//set on start of game
void resetGameGlobGameStart(void)
{
  curGun = 0;
  nextGun = 0;
  selGun = 0; //new!
  nextGunAfterFire = -1;

  curChutMsg = 0;

 revAmmo = 6;
 revChamb = 6;

}//gamestart


//set on start of new map 
void resetGameGlobMapStart(void)
{

 
 boredTime = 0;
 lastDoorClose = 0;
 lastDoorOpen = 0;

 gunWait = 0;
 kickWait = 0;
 useWait = 0;
 hudGunTime = 0;
 hudGunAmount = 0.0f;


  resetHudGun();

  resetChutMsg();
  curChutMsg = 0;

}//mapstartglob


void updateGameGlob(void)
{
  updateChutMsg();

}//updateglob

