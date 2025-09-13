
#pragma once 


xAdvFont conFont;
int conMode = 0;
int conx = 0;
std::string conCmd = "";

std::string bakCmd = "bak";
std::string prevCmd = "prev";

void procCon(void) 
{
  printf("console cmd [%s] \n", conCmd.c_str() );

  prevCmd = conCmd;

  procLine(conCmd);
}//proccon

/*
  void procCmd(std::string * vecArg, int num)
  {
    int i;
  
    printf("got command: %s \n", vecArg[0].c_str() );
      for (i=1;i<num;i+=1)
      {
        printf("arg[%d]: [%s]  float:[%0.2f]  \n", i, vecArg[i].c_str(), atof(vecArg[i].c_str()) );
      }//nexti
     
    return;
  }//procmd
*/

void conKey(int k)
{
  if (k == 27) { conMode = 0; return;  }
  if (k == 192) { conMode = conMode == 1 ? 0 : 1; return; }
  //printf("onkey %d \n", k);
  if (conMode != 1) { return; }
  if (k == 13) { procCon(); conx = 0; conCmd = ""; return; }
//  if (k == 8) { if (conCmd.size()>0) { conCmd.erase(conCmd.size()-1); } return; }
  if (k == 8 || k == 46) 
  { 
    if (conCmd.size()<=0) { return; }
    int ex; ex = conx-1;
    if (k==46){ ex=conx; }
    if (ex<0){ex=0;}
    conCmd.erase(ex, 1); 
    if (k==8){conx -= 1; if (conx<0){ conx=0; }}
    return;
  }//endif
  if (k == 37) { conx -= 1; if (conx<0){ conx=0; }  return; }
  if (k == 39) { conx += 1; if (conx>(int)conCmd.size()){ conx=conCmd.size();}  return; }
  if (k == 38) { if (conCmd != prevCmd) { bakCmd = conCmd; conCmd = prevCmd;  conx=conCmd.size(); } return; }
  if (k == 40) { if (conCmd == prevCmd) { conCmd = bakCmd; } conx=conCmd.size();  return; }
  if (k < 32)  { return; }
  if (k > 255) { return; }
  if (k == 32) { k = (int) ' '; }
  else if (k == 188) { k = (int) ','; }
  else if (k == 189) { k = (int) '-'; }
  else if (k == 190) { k = (int) '.'; }
  else if (k == 219) { k = (int) '['; }
  else if (k == 221) { k = (int) ']'; }
  else if (k == 222) { k = (int) '"'; }
  else if ( (k>=KEY_0 && k<= KEY_Z)==false) { k = (int)'_'; }

  std::string str; str = (char) k;

  if (conx > (int) conCmd.size()) { conx = conCmd.size(); }

  conCmd.insert(conx, str);
  conx += 1;
}//conkey



extern int gt;
extern float sleft;

void drawCon(void)
{
  static int congt = 0;
  congt += 1;

  if (conMode == 1)
  {
   // setSkin(0);
   // glColor4f(1,1,1, 0.5);
   // xDraw::fillRect(0,0,640,480);

    //glColor3f(0,0,0);
    setSkin(conFont.skinid);
  //  myFont.writeStr(0,0, "Hello world", 16);
    //myFont.writeStr(0,0, makeStr("x:%0.2f \ny:%0.2f ", camx, camy) , 16);
    float ax, ay;
    ax=16;ay=8;
    ax = sleft+16;
    conFont.writeStr(ax-16,ay, ">", 16);
    conFont.writeStr(ax,ay, conCmd, 16);
  //  if ((gt&16)==0) { myFont.writeStr(ax+conCmd.size()*myFont.spacew,ay, "_", 16); }
    if ((congt&16)==0) { conFont.writeStr(ax+conx*conFont.spacew,ay, "_", 16); }
  }//endif
}//drawcon

/*
extern int playerId;
extern xActor * getAct(int id);
extern int gameState;
extern std::string mapDir;
extern bool bDemo;
extern bool decalEnabled;
extern bool shadEnabled; 
extern void playSound(int i, float vol);
extern void cheatAllGun(void);
extern void cheatNoGun(void);
extern int wCrosshair;

void procCmd(std::string * vecArg, int num)
{
  int i;
  xActor * a;
  float tmp;

  conMode = 0;


//  if (vecArg[0] == "EXIT") { conMode = 0; return; }
  if (vecArg[0] == "EXIT") 
  { gameState = 99; return; }

  if (vecArg[0] == "MAP") { 
     mapDir = vecArg[1];
     gameState = bDemo ? -2 : 1;
    return; 
  }//endif

  if (vecArg[0] == "DECAL") {  decalEnabled = vecArg[1] == "1";  return; }
  if (vecArg[0] == "SHADOW") { shadEnabled = vecArg[1] == "1";   return; }
  if (vecArg[0] == "CHAIR") {  wCrosshair = (vecArg[1] == "1") ? 1 : 0;  return; }


  if (vecArg[0] == "HP") 
  {
    a = getAct(playerId);
    if (a==0){return;}
    tmp = atof(vecArg[1].c_str());
    if (tmp<=0.0f){tmp=999.0f;}
    a->hp = tmp;
    return;
  }//endif

  if (vecArg[0] == "ALLGUN") { cheatAllGun();  return; }
  if (vecArg[0] == "NOGUN") { cheatNoGun();  return; }
 


 if (vecArg[0] == "SND") { 
     playSound(atoi(vecArg[1].c_str()), 1.0f);
     conMode = 1;
     return; 
  }//endif




  return;
}//procmd
*/
