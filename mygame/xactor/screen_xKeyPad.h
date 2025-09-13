

#pragma once



class xKeyPad : public xScreenAct
{
public:
  std::string entCode;

public:
  void setExtra(xSaveInfo * xs);
public:
  xKeyPad(void);
  void init(void);
  void checkCode(void);
  void screenTest(int holdDown, bool draw, float rx, float ry);
};//xKeyPad

REG_ACT_FOR_LOAD(xKeyPad)

xKeyPad::xKeyPad(void)
{
  skin = 0;

  scrw = 192 / 8;
  scrh = 256 / 8;

  na = 9000; //dont fade
  // wstr = "----";  //wstr is used for link
  // wname is used for function
  entCode = "";

}//ctor

void 
xKeyPad::init(void)
{
  xScreenAct::init();
  setScreenSize(192, 256);
}//init


void 
xKeyPad::checkCode(void)
{
  printf("Entered code %s \n", entCode.c_str() );
  //runSub(wname+"_code");
  runSub(wname+"_code_"+entCode);
  /*
   func "screen03_code_1234" 
    PRINT "Entered code 1234"
   endfunc 
  */
}//checkcode

void 
xKeyPad::setExtra(xSaveInfo * xs) 
{
  xScreenAct::setExtra(xs);
  xs->setStr("entCode", entCode);

}//setextra

void 
xKeyPad::screenTest(int holdDown, bool draw, float rx, float ry) 
{
  bool down;
  down = holdDown == 1;
  /*
  if (draw)
  {    
    glColor4f(1,1,1,0.5f); setSkin(0);
    screen.drawRect(0,0, 640, 480);
     glColor4f(1,1,1,1);
   // screen.drawSprRot(getSprite("bubble"), rx, ry, float(gt)*0.1f, 0.5f);
  }
*/

      if (down) { printf("keypad down %0.2f %0.2f \n",rx,ry); }

       float kx,ky,kw,kh; bool over;     
       int k, i;
       std::string str;
   
       const static char padChar[12] = {'1','2','3', '4','5', '6',  '7','8', '9', '*','0','#'};
       if (draw) {  setSkin(0); }
       
       k =0;
       //kx = 256; ky= 128+32;
       kx=18; ky =48;
       kw=48; kh =48;

       if (draw)
       {
        // setSkin(0);
        // glColor4f(1,1,1, 0.3f);
        // screen.drawRect(screen.cminx, screen.cminy, screen.cmaxx-screen.cminx, screen.cmaxy-screen.cminy);
        // glColor4f(1,1,1,1);
        // screen.drawSpr(getSpr("keypadbg"), 96, 128, 1);
         //todo -- drawsprrect

         setSkin(0);
         //glColor4f(1,1,1,1);
         glColor4f(0,0,0,1);
         screen.drawRect(0,0,192,256);
         setSkin(0);

       }

       for (i=0;i<12;i+=1)
       {
   
         over = (rx < kx || ry < ky || rx > kx + kw || ry > ky + kh) == false;
 
         if (draw)
         {
           setSkin(0);
           glColor4f(1,1,1,0.75f);
           screen.drawRect(kx,ky, kw,kh);
           setSkin(myFont.skinid); glColor3f(1,1,1);
            str = padChar[i];
             screen.writeStr(&myFont, kx+10,ky+4, str, 32.0f);
           setSkin(0);
         }
          
         if (over && draw) 
         {    
           //todo -- check if use key is held
           glColor4f(0,0.5,0,0.45f); 
           //if (lastHeld >= gt) { glColor4f(0.5 ,0.1,0,0.45f); }           
           screen.drawRect(kx,ky, kw,kh);          
         }//endif

         if (over && down)
         {
           printf("overdown %d \n", i);
           if (i==11) { entCode = ""; } 
           else if (i==9) {  checkCode(); /*entCode = "";*/ } //use
           else if (entCode.size()<4)
           {
             entCode += padChar[i];  //if (keyPadStr.size()>4) { keyPadStr = ""; }
             if (entCode.size() == 4) { checkCode(); }
           }
           else if (entCode.size()>=4) {  entCode=""; }
         }//endif

         kx+=52; k+=1;
         if (k>=3){ k= 0; kx=18; ky+=52;}
       }//nexti

       if (draw)
       {
        setSkin(myFont.skinid); glColor3f(1,1,1);
         //hudFont.writeStr(256, 128, entCode, 16);
          myFont.alignMode=2;
             screen.writeStr(&myFont, 0+128+32,0+4+6, entCode, 32.0f);
           myFont.alignMode =0;
       }//endif

   
}//screentest
 