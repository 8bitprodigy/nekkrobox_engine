

#pragma once



class xLiftUd : public xScreenAct
{
public:
  xLiftUd(void);
  void screenTest(int holdDown, bool draw, float rx, float ry);
};//xLiftUd

REG_ACT_FOR_LOAD(xLiftUd)

xLiftUd::xLiftUd(void)
{
  skin = 0;

    screen.screenw = 192;
    screen.screenh = 256;
    nx = 19.2;
    ny = 25.6;
    na = 9000; //dont fade
    // wstr = "----";  //wstr is used for link
    // wname is used for function

}//ctor



void 
xLiftUd::screenTest(int holdDown, bool draw, float rx, float ry) 
{
  bool down;
  down = (holdDown == 1);

  //bool over;
  //  over = (mx<rx||mx>=rx+rw||my<ry||my>=ry+rh)==false;

  int bover; bover = 0;
  //rx < 0  -> not on screen (-99 -99)
  
   if (draw)
   {
     setSkin(0);
     glColor4f(1,1,1,1);
     screen.drawRect(0,0,192,256);
     setSkin(0);
     if (ry > 128) { glColor4f(1,0,0,0.5f); screen.drawRect(0,128,192,128);}
     else if (ry>0){ glColor4f(0,0,1,0.5f); screen.drawRect(0,0,192,128); }

    
   }//endif

   if (down)
   { 
      playSound3Name("button", cx,cy,cz, 0.5f);
     //if (ry > 128)   { procLine(makeStr("SENDTAG \"%s\" open",wtag.c_str())); }
     //else if (ry > 0) { procLine(makeStr("SENDTAG \"%s\" close",wtag.c_str())); }
 //    if (ry>128)    { quickCmd("SENDTAG", wtag, "down"); }
//     else if (ry>0) { quickCmd("SENDTAG", wtag, "up"); }
   }//endif

   
}//screentest
 