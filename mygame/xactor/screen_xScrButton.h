

#pragma once



class xScrButton_delme : public xScreenAct
{
public:
  xScrButton_delme(void);
  void screenTest(int holdDown, bool draw, float rx, float ry);
  void trigTag(int tag);
};//xScrButton_delme

REG_ACT_FOR_LOAD(xScrButton_delme)

xScrButton_delme::xScrButton_delme(void)
{
  skin = 0;


    screen.screenw = 64;
    screen.screenh = 64;
    //rendersize
    nx = 64;
    ny = 64;
    na = 9000; //dont fade
    // wstr = "----";  //wstr is used for link
    // wname is used for function

    drawPass = 0;

}//ctor


void 
xScrButton_delme::trigTag(int tag)
{
  int i; int num; xActor * a;
  num = vecAct.size();
  for(i=0;i<num;i+=1)
  {
    a = vecAct[i];
    if (a==this){continue;}
    if (a->hasFlag(FR_TRIGABLE) == false) { continue; }
    if (a->wtag != tag) { continue; }
    a->gotUsed(id);
  }//nexti
}//trigtag


void 
xScrButton_delme::screenTest(int holdDown, bool draw, float rx, float ry) 
{
  bool down;
  down = (holdDown == 1);

  //bool over;
  //  over = (mx<rx||mx>=rx+rw||my<ry||my>=ry+rh)==false;

  int bover; bover = 0;
  //rx < 0  -> not on screen (-99 -99)

  //only sends it to non draw state..
   // printf("scrbutton holddown %d \n", holdDown);

   if (draw)
   {
     //setSkin(0);
     //if (rx<0){ glColor4f(0.5,0.5,0.5,1); }
     //else 
     { glColor4f(1,1,1,1); }
     //screen.drawRect(0,0,64,64);




     screen.drawSpr(getSpr(fireTime>=gt?"switchskindown":"switchskin"),32,32,2.0f);

    

   //  setSkin(0);
   //  if (ry > 128) { glColor4f(1,0,0,0.5f); screen.drawRect(0,128,192,128);}
   //  else if (ry>0){ glColor4f(0,0,1,0.5f); screen.drawRect(0,0,192,128); }

    
   }//endif

   if (down)
   { 
      playSound3Name("button", cx,cy,cz, 0.5f);
      printf("screen button pressed %d \n", id);
      fireTime = gt + 16;
      xActor * a;
      a = getAct(ownerid);
     // if (a!=0) { a->gotCmd("open"); }
      if (a!=0) { a->gotUsed(id); }

      trigTag(dtag);

     //if (ry>128)    { quickCmd("SENDTAG", wtag, "down"); }
    // else if (ry>0) { quickCmd("SENDTAG", wtag, "up"); }
   }//endif

   
}//screentest
 