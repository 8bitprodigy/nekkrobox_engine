

#pragma once


class xTestScreen : public xScreenAct
{
public:
public:
  void setExtra(xSaveInfo * xs);
public:
  xTestScreen(void);
  void init(void);
  void screenTest(int holdDown, bool draw, float rx, float ry);
};//xLiftUd

REG_ACT_FOR_LOAD(xTestScreen)

void 
xTestScreen::setExtra(xSaveInfo * xs) 
{
  xScreenAct::setExtra(xs);

}//setextra

xTestScreen::xTestScreen(void)
{
 skin = 0;

 

}//xtestscreen
 
  
void 
xTestScreen::init(void)
{
  xScreenAct::init();

  setScreenSize(640.0f, 480.0f);

    na = 9000; //dont fade

  putInGrid();
}//init


void 
xTestScreen::screenTest(int holdDown, bool draw, float rx, float ry)
{

   bool down;
    down = holdDown == 1;
    // if (down) { printf("screentest down %d  %d \n",gt, id ); }
    if (draw == false) { return; }
    if (draw) {     if (hasMultiSamp) {glEnable(GL_MULTISAMPLE_ARB);}  }
    if (draw)
    {
      setSkin(0);
      glColor4f(1,1,1,1.0f);
      screen.drawRect(0,0, 640, 480);
    }//endif

    if (draw)
    {
      glColor4f(1,1,1,1);
      screen.drawSprRot(getSprite("bubble"), rx, ry, float(gt)*0.1f, lastHeld>=gt?2:1.0f);

    }//endif

    if (draw)
    {
      int tx, ty;
      tx = floorf(rx/64);
      ty = floorf(ry/64);
      setSkin(0); glColor4f(0,0,1,0.5f);
      screen.drawRect(tx*64,ty*64,64,64);
    
    }//endif

     if (draw)
       {
        setSkin(myFont.skinid); glColor4f(0,0,0,1);
          myFont.alignMode=1;
            screen.writeStr(&myFont,320,32, makeStr("x:%-4d y:%-4d", int(rx),int(ry)), 32.0f);
         myFont.alignMode =0;
       }//endif
    if (draw) {     if (hasMultiSamp) {glDisable(GL_MULTISAMPLE_ARB);}  }

}//screentest




