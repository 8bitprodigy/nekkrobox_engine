

#pragma once



class xVendor : public xScreenAct
{
public:
  int pushidx;
public:
  xVendor(void);
  void init(void);
  void screenTest(int holdDown, bool draw, float rx, float ry);
public:
  bool drawButton(int idx, bool draw, bool down, float rx, float ry, 
    float ax, float ay, float aw, float ah);


};//xVendor

REG_ACT_FOR_LOAD(xVendor)

xVendor::xVendor(void)
{
  skin = 0;

  pushidx = -1;

}//ctor

void 
xVendor::init(void)
{
  xScreenAct::init();

  setScreenSize(192.0f, 256.0f);

   na = 9000; //dont fade
  
}//init



bool
xVendor::drawButton(int idx, bool draw, bool down, float rx, float ry, float ax, float ay, float aw, float ah)
{
  bool over;
  over = (rx<ax||rx>ax+aw||ry<ay||ry>ay+ah) == false;

  if (draw)
  {
    //todo -- soft edged rectangle skin
    setSkin(0);
    
    if (over) { glColor4f(0.63f,0.63f,0.63f,1.0f); }
    else { glColor4f(0.38f, 0.38f, 0.38f, 1.0f); }

    screen.drawRect(ax,ay,aw, ah);

     
    //todo -- align in center
    setSkin(myFont.skinid); glColor4f(1,1,1,1);
      screen.writeStr(&myFont, ax+8,ay+ah*0.25f, "button", 16.0f); 
    

  }//endif

  if (over && down) { pushidx = idx; return true;}

  return false;
}//drawbutton


void 
xVendor::screenTest(int holdDown, bool draw, float rx, float ry) 
{
  bool down;
  down = (holdDown == 1);

  //bool over;
  //  over = (mx<rx||mx>=rx+rw||my<ry||my>=ry+rh)==false;

  pushidx = -1;
  int bover; bover = 0;
  //rx < 0  -> not on screen (-99 -99)
  

 

   if (draw)
   {
     setSkin(89);
     glColor4f(1,1,1,1);
//     screen.drawRect(0,0,192,256);
     screen.drawRect(0,0,screen.screenw,screen.screenh);
     //setSkin(0);
     //if (ry > 128) { glColor4f(1,0,0.3,0.5f); screen.drawRect(0,128,192,128);}
    // else if (ry>0){ glColor4f(0,0.3,1,0.5f); screen.drawRect(0,0,192,128); }

   }//endif

   float ax,ay;
    ax=32;
     ay=32;
   drawButton(30, draw, down, rx,ry,  ax,ay,96,32); ay+=32+8;
   drawButton(31, draw, down, rx,ry,  ax,ay,96,32); ay+=32+8;
   drawButton(32, draw, down, rx,ry,  ax,ay,96,32); ay+=32+8;

   if (pushidx > -1)
   { printf("%d vendor push %d \n",gt,pushidx); }
   if (pushidx > -1)
   {
    xActor * m;
    m = getActByName(wname+"_goal");
    printf("%d pushid30 [%s] act %d \n", gt, wname.c_str(), m);
    if (m!=0)
    {
      //xChunk * xc;
     // xc = addGlobChunkBubble(m->cx,m->cy,m->cz);

      xActor * a;
      a = new xCan();
       a->cx = m->cx;
       a->cy = m->cy;
       a->cz = m->cz;
       a->pos = m->pos;
       a->ori = m->ori;
       a->vy= 3.0f;
       a->vx = a->ori.getFrontX()*3.0f;
       a->vz = a->ori.getFrontZ()*3.0f;
       a->dmg = 20.0f;
       if (pushidx == 30) { a->rgba[0] = 0.0f; }
       if (pushidx == 31) { a->rgba[1] = 0.0f; }
       if (pushidx == 32) { a->rgba[2] = 0.0f; }
      addAct(a);
    }//endif3
   
   }//endif



   if (draw)
   {
     float ax,ay;

     /*
     ax = 8.0f; ay = 8.0f;
     setSkin(myFont.skinid); glColor4f(1,1,1,1);
  
      screen.writeStr(&myFont, ax,ay, "credits", 16.0f); ay += 16.0f;
    
     ay = 64.0f;
      screen.writeStr(&myFont, ax,ay, "ammo", 16.0f); ay += 32.0f;
      screen.writeStr(&myFont, ax,ay, "shell", 16.0f); ay += 32.0f;
      screen.writeStr(&myFont, ax,ay, "rockets", 16.0f); ay += 32.0f;
    */


   }//endif
  
   
   if (down)
   { 
     /*
     playSound3Name("coin", cx,cy,cz, 0.5f);
     //if (ry > 128)   { procLine(makeStr("SENDTAG \"%s\" open",wtag.c_str())); }
     //else if (ry > 0) { procLine(makeStr("SENDTAG \"%s\" close",wtag.c_str())); }
     if (ry>128)    { quickCmd("SENDTAG", wtag, "soda"); }
     else if (ry>0) { quickCmd("SENDTAG", wtag, "ammo");   }
````*/
   }//endif

   
}//screentest
 