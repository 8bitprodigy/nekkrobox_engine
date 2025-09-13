

#pragma once


extern std::string getKeyName(std::string str);
extern void initKeyName(void);
//extern int numKey;
extern bool keyInit;

/*
 addKey(&k_up,     &alt_k_up,     "Run Forward");
    addKey(&k_down,   &alt_k_down,   "Run Backward");
    addKey(&k_left,   &alt_k_left,   "Strafe Left");
    addKey(&k_right,  &alt_k_right,  "Strafe Right");
    addKey(&k_jump,   &alt_k_jump,   "Jump");
//    addKey(&k_run,    &alt_k_run,    "Walk");
    addKey(&k_run,    &alt_k_run,    "Thrusters");
    addKey(&k_crouch, &alt_k_crouch, "Crouch");

    addKey(&k_use, &alt_k_use, "Use");

    addKey(&k_fire, &alt_k_fire, "Fire");
    addKey(&k_altfire, &alt_k_altfire, "Alt Fire");
    */

static void dispKeyHelp(void)
{

  if (keyInit == false)  {  initKeyName(); }

    setSkin(0);
    glColor4f(0,0,0,0.85f);
    xDraw::fillRect(0,0, 320,256);

    glColor4f(1,1,1,1);
    setSkin(myFont.skinid);
    float ax, ay; 
    ax = 16; ay = 16;
    //todo -- this game mouse to fire no matter what
    myFont.writeStr(ax,ay, "Aim and fire with mouse", 16); ay+=24;
    myFont.writeStr(ax,ay, "Forward: "+getKeyName("Run Forward"), 16); ay+=24;
    myFont.writeStr(ax,ay, "Backward: "+getKeyName("Run Backward"), 16); ay+=24;
    myFont.writeStr(ax,ay, "Left: "+getKeyName("Strafe Left"), 16); ay+=24;
    myFont.writeStr(ax,ay, "Right: "+getKeyName("Strafe Right"), 16); ay+=24;
    myFont.writeStr(ax,ay, "Up: "+getKeyName("Jump"), 16); ay+=24;
    myFont.writeStr(ax,ay, "Down: "+getKeyName("Crouch"), 16); ay+=24;
    myFont.writeStr(ax,ay, "Thrusters: "+getKeyName("Thrusters"), 16); ay+=24;

    
}//dispkeyhelp

