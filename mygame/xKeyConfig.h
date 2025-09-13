

#pragma once

//key default config

  int k_up = KEY_W;           int alt_k_up = KEY_UP;
  int k_down = KEY_S;         int alt_k_down = KEY_DOWN;
  int k_left = KEY_A;         int alt_k_left = KEY_LEFT;
  int k_right = KEY_D;        int alt_k_right = KEY_RIGHT;
  int k_jump = KEY_R;         int alt_k_jump = KEY_SPACE;
  int k_fire = 0;             int alt_k_fire = 0;
  int k_altfire = 0;          int alt_k_altfire = 0;
  int k_specfire = 0;         int alt_k_specfire = 0;

  int k_reload = KEY_Q;       int alt_k_reload = 0;
  int k_crouch = KEY_F;       int alt_k_crouch = KEY_C;
  int k_use = KEY_E;          int alt_k_use = 0;

  int k_run = KEY_SHIFT;      int alt_k_run = 0;

  //new
  int k_kick = KEY_Q;         int alt_k_kick = 0;

  int k_bomb = 0;             int alt_k_bomb = 0; 
  int k_map = KEY_TAB;        int alt_k_map = 0; 

  int k_mzoomin = 189;        int alt_k_mzoomin = 109; 
  int k_mzoomout = 187;       int alt_k_mzoomout = 107; 


  int k_gun0 = KEY_0;         int alt_k_gun0 = 0;
  int k_gun1 = KEY_1;         int alt_k_gun1 = 0;
  int k_gun2 = KEY_2;         int alt_k_gun2 = 0;
  int k_gun3 = KEY_3;         int alt_k_gun3 = 0;
  int k_gun4 = KEY_4;         int alt_k_gun4 = 0;
  int k_gun5 = KEY_5;         int alt_k_gun5 = 0;
  int k_gun6 = KEY_6;         int alt_k_gun6 = 0;
  int k_gun7 = KEY_7;         int alt_k_gun7 = 0;
  int k_gun8 = KEY_8;         int alt_k_gun8 = 0;
  int k_gun9 = KEY_9;         int alt_k_gun9 = 0;

  //jump and crouch
  //int k_rise = KEY_R;         int alt_k_rise = 0;
 // int k_descend = KEY_F;      int alt_k_descend = 0;

  #define M_NONE
  #define M_FIRE 1 
  #define M_ALTFIRE 2 
  #define M_JUMP 3 

  #define M_KICK 4 
  #define M_BOMB 5 

  #define M_SPECFIRE 7 

  int m_action = M_FIRE;
  int r_action = M_ALTFIRE;  //M_JUMP; 
  int s_action = M_SPECFIRE;
  
  /*
  int m_fire = 1; //mouse fire
  int m_altfire = 0;
  int m_jump = 0;

  int r_fire = 0;
  int r_jump = 0;
  int r_altfire = 1;
*/


  bool keyUp = false;
  bool keyDown = false;
  bool keyLeft = false;
  bool keyRight = false; 
  bool keyJump = false; 
  bool keyFire = false;

  bool keyAltFire = false;
   bool keySpecFire = false; //add to demo config etc

  bool keyReload = false;
  bool keyCrouch = false;
  bool keyUse = false;

  bool keyRun = false; //or keywalk

  bool keyRise = false;
  bool keyDescend = false;

  bool keyKick = false;
  bool keyBomb = false;

  //mouse wheel up down
  bool keyWup = false;
  bool keyWdown = false;

//  bool keyTurnLeft = false;
//  bool keyTurnRight = false; 
  
//  bool keyStrafe = false;


int getKeyFlag(void)
{
  int ret;
  ret = 0;

  if (keyUp)        { ret |=  1; } // 1<<0
  if (keyDown)      { ret |=  2; }  //1<<1
  if (keyLeft)      { ret |= (1<<3); }
  if (keyRight)     { ret |= (1<<4); }
  if (keyJump)      { ret |= (1<<5); }
  if (keyFire)      { ret |= (1<<6); }
  if (keyAltFire)   { ret |= (1<<7); }
  if (keyReload)    { ret |= (1<<8); }
  if (keyCrouch)    { ret |= (1<<9); }
  if (keyUse)       { ret |= (1<<10); }
  if (keyRun)       { ret |= (1<<11); }
  if (keyRise)      { ret |= (1<<12); }
  if (keyDescend)   { ret |= (1<<13); }
//  if (keyTurnLeft)  { ret |= (1<<14); }
//  if (keyTurnRight) { ret |= (1<<15); }
//  if (keyStrafe)    { ret |= (1<<16); }
  if (keyKick)      { ret |= (1<<17); }
  if (keyBomb)      { ret |= (1<<18); }
  if (keySpecFire)  { ret |= (1<<19); }

  if (keyWup)       { ret |= (1<<20); }
  if (keyWdown)     { ret |= (1<<21); }



  return ret;
}//getkeyflag

void setKeyFlag(int f)
{
  keyUp          = (f &  1)>0 ; // 1<<0
  keyDown        = (f &  2)>0 ;  //1<<1
  keyLeft        = (f & (1<<3))>0 ;
  keyRight       = (f & (1<<4))>0 ;
  keyJump        = (f & (1<<5))>0 ;
  keyFire        = (f & (1<<6))>0 ;
  keyAltFire     = (f & (1<<7))>0 ;
  keyReload      = (f & (1<<8))>0 ;
  keyCrouch      = (f & (1<<9))>0 ;
  keyUse         = (f & (1<<10))>0 ;
  keyRun         = (f & (1<<11))>0 ;
  keyRise        = (f & (1<<12))>0 ;
  keyDescend     = (f & (1<<13))>0 ;
 // keyTurnLeft    = (f & (1<<14))>0 ;
 // keyTurnRight   = (f & (1<<15))>0 ;
 // keyStrafe      = (f & (1<<16))>0 ;
  keyKick        = (f & (1<<17))>0 ;
  keyBomb        = (f & (1<<18))>0 ;
  keySpecFire    = (f & (1<<19))>0 ;

  keyWup    = (f & (1<<20))>0 ;
  keyWdown    = (f & (1<<21))>0 ;
}//setkeyflag



 
static std::string getNumStr(int i)
{ char buff[32]; sprintf(buff,"%d",i); return buff; }

static std::string getVirtKeyName(int vkey)
{
    TCHAR lpszName[256];

//    if (vkey <=0) { return "n/a"; }
    if (vkey <=0) { return "-"; }

    if (vkey == KEY_UP)    { return "Up";    }
    if (vkey == KEY_DOWN)  { return "Down";  }
    if (vkey == KEY_LEFT)  { return "Left";  }
    if (vkey == KEY_RIGHT) { return "Right"; }

   //  vkey <<= 16;
   //  vkey |= 0x1 << 25;  // <- don't care
    // vkey |= 0x1 << 24;
      //if (!asc) sc |= 0x1 << 24; // <- extended bit
// GetKeyNameText((MapVirtualKey(structdll->vkCode, 0)<<16), buffer, 50);
//    16-23	Scan code.
    vkey = MapVirtualKeyA(vkey, 0); // MAPVK_VK_TO_VSC);
    vkey <<=16;
    if(!GetKeyNameTextA(vkey, lpszName, sizeof(lpszName)))
    {
        //maybe? Or throw std::systemerror(GetLastError(), std::system_category())
        return getNumStr(vkey); //std::string("???");
    }
    return std::string(lpszName);
}//getkey



struct xKeyInfo
{
  int * key; int * alt;
  std::string wname;
  std::string kname;
  std::string akname;

  std::string cname;
  std::string acname;

  xKeyInfo(void);
};//xkeyinfo

xKeyInfo::xKeyInfo(void)
{ key = 0; alt = 0; wname = "undefined"; }

typedef std::map <std::string, int *> tdMapStrKey;

static tdMapStrKey mapKey;

void setMapKey(std::string str, int k)
{
  int * key;
  key = mapKey[str];
  if (key == 0){ return; }
  *key = k;
}//mapkey



#define MAXKEYINFO 64


////////////////////////////////////////


struct xKeyGroup
{
  xKeyInfo vecInfo[MAXKEYINFO];
  int numKey;

  xKeyGroup(void);
  void addKey(std::string wn,  int * k, int * ak, 
    std::string cn, std::string acn);

  std::string getKeyName(std::string str);

  void updateKeyNames(void);

};//xkeygroup

////////////////////////////////////////


xKeyGroup::xKeyGroup(void)
{ numKey = 0; }

void 
xKeyGroup::addKey(std::string wn, int * k, int * ak, 
                   std::string cn, std::string acn)
{ 
  xKeyInfo * a; a = &vecInfo[numKey]; numKey+=1; 
   if (numKey>=MAXKEYINFO) { numKey=MAXKEYINFO-1;}
   a->key = k; a->alt = ak; a->wname = wn;
   a->kname = getVirtKeyName(*k);
   a->akname = getVirtKeyName(*ak);

   a->cname = cn;
   a->acname = acn;

   mapKey[cn] = k;
   mapKey[acn] = ak;
}//addkey

std::string 
xKeyGroup::getKeyName(std::string str)
{
  int i; xKeyInfo * a;
  for (i=0;i<numKey;i+=1)
  {
    a = &vecInfo[i];
    if (a->wname != str) { continue; }
    if (a->key == 0)
    {
      if (a->alt == 0)
      { return "[unassigned]"; }
      return a->akname;
    }//endif
    return a->kname;
  }//nexti
  return "unknown";
  //return "unassigned";
}//getkeyname

void
xKeyGroup::updateKeyNames(void)
{
  int i;
  xKeyInfo * a;
  for (i=0;i<numKey;i+=1)
  {
   a = &vecInfo[i];
   if (a->key == 0 || a->alt == 0) { return; }
   a->kname = getVirtKeyName(*a->key);
   a->akname = getVirtKeyName(*a->alt);
  }//nexti

}//updatenames




static xKeyGroup moveKey;
static xKeyGroup gunKey;

void updateKeyName(void)
{ 
  moveKey.updateKeyNames();
  gunKey.updateKeyNames();

}//updatekeyname


std::string getKeyName(std::string str)
{
  return moveKey.getKeyName(str);
}//getkeyname

static bool keyInit = false;

//call this in initgame
void initKeyName(void)
{
  keyInit = true;

  //reset keys
  moveKey.numKey = 0;
  gunKey.numKey = 0;
  mapKey.clear();

    moveKey.addKey("Run Forward"     ,&k_up,       &alt_k_up,       "k_up",       "alt_k_up"       );
    moveKey.addKey("Run Backward"    ,&k_down,     &alt_k_down,     "k_down",     "alt_k_down"     );   
    moveKey.addKey("Strafe Left"     ,&k_left,     &alt_k_left,     "k_left",     "alt_k_left"     );    
    moveKey.addKey("Strafe Right"    ,&k_right,    &alt_k_right,    "k_right",    "alt_k_right"    );    
    moveKey.addKey("Jump"            ,&k_jump,     &alt_k_jump,     "k_jump",     "alt_k_jump"     );    
    moveKey.addKey("Run"             ,&k_run,      &alt_k_run,      "k_run",      "alt_k_run"      );    
    moveKey.addKey("Crouch"          ,&k_crouch,   &alt_k_crouch,   "k_crouch",   "alt_k_crouch"   );    
    moveKey.addKey("Use"             ,&k_use,      &alt_k_use,      "k_use",      "alt_k_use"      );    
  //  moveKey.addKey("Kick"            ,&k_kick,     &alt_k_kick,     "k_kick",     "alt_k_kick"     );    
    moveKey.addKey("Fire"            ,&k_fire,     &alt_k_fire,     "k_fire",     "alt_k_fire"     );    
    moveKey.addKey("Alt Fire"        ,&k_altfire,  &alt_k_altfire,  "k_altfire",  "alt_k_altfire"  );   
  //  moveKey.addKey("Map"             ,&k_map,      &alt_k_map,      "k_map",      "alt_k_map"      );    
  //  moveKey.addKey("Zoom in"         ,&k_mzoomin,  &alt_k_mzoomin,      "k_mzoomin",      "alt_k_mzoomin"   );    
  //  moveKey.addKey("Zoom out"        ,&k_mzoomout, &alt_k_mzoomout,     "k_mzoomout",     "alt_k_mzoomout"  );    

    //moveKey.addKey("Spec Fire"       ,&k_specfire, &alt_k_specfire, "k_specfire", "alt_k_specfire" );  
    moveKey.addKey("Reload"          ,&k_reload,   &alt_k_reload,   "k_reload",   "alt_k_reload"   );   
   // moveKey.addKey("Kick"            ,&k_kick,     &alt_k_kick,     "k_kick",     "alt_k_kick"     );  
   // moveKey.addKey("TNT"             ,&k_bomb,     &alt_k_bomb,     "k_bomb",     "alt_k_bomb"     );  
    
  
    //need to make space for 
    // grenade
    // reload

    //addKey(&k_jump, &alt_k_jump, "Rise");
    //addKey(&k_crouch, &alt_k_crouch, "Descend");
   
    gunKey.addKey("Gun 0", &k_gun0,     &alt_k_gun0,     "k_gun0",     "alt_k_gun0");
    gunKey.addKey("Gun 1", &k_gun1,     &alt_k_gun1,     "k_gun1",     "alt_k_gun1");
    gunKey.addKey("Gun 2", &k_gun2,     &alt_k_gun2,     "k_gun2",     "alt_k_gun2");
    gunKey.addKey("Gun 3", &k_gun3,     &alt_k_gun3,     "k_gun3",     "alt_k_gun3");
    gunKey.addKey("Gun 4", &k_gun4,     &alt_k_gun4,     "k_gun4",     "alt_k_gun4");
    gunKey.addKey("Gun 5", &k_gun5,     &alt_k_gun5,     "k_gun5",     "alt_k_gun5");
    gunKey.addKey("Gun 6", &k_gun6,     &alt_k_gun6,     "k_gun6",     "alt_k_gun6");
    gunKey.addKey("Gun 7", &k_gun7,     &alt_k_gun7,     "k_gun7",     "alt_k_gun7");
    gunKey.addKey("Gun 8", &k_gun8,     &alt_k_gun8,     "k_gun8",     "alt_k_gun8");
    gunKey.addKey("Gun 9", &k_gun9,     &alt_k_gun9,     "k_gun9",     "alt_k_gun9");

}//initkeyname
