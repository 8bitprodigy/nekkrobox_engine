

#pragma once



void updateAspect(void)
{
   
  float ax;
  float  xaspect; float aspect; 
   aspect = float(xwin::xwinGetCanvasWidth())/float(xwin::xwinGetCanvasHeight());
   camAspect = aspect;
  // printf("camaspect %0.2f \n", camAspect);
   xaspect = 1.33f / aspect;
   //ax = (640.0f - (640.0f*xaspect))*0.5f;
   ax = ((480.0f * aspect) - 640.0f) / 2.0f;
   sleft = -ax;
   sright = 640.0f + ax;

   //camAspect = 320.0f / 200.0f;

   //todo -- make rocket night vision to
   //work on bigger fov

   if (sleft > 0.0f) { sleft = 0.0f; }
   if (sright <640.0f) { sright = 640.0f; }

   if (sleft < -300.0f) { sleft = -300.0f; }
   if (sright > 940.0f) { sright = 940.0f; }

   aspect = (sright - sleft) / 480.0f;
   camAspect = aspect;

   // printf("xaspect %0.2f  aspect %0.2f  sleft %0.2f sright %0.2f \n",xaspect,aspect,sleft,sright);

}//updateaspect


void setSaveMenu(void)
{
  if (bDemo) { return; }
  if (recMode > 0) { return; }
  if (menuMode > 0 && menuState == 1) { return; }
  if (menuMode == 0) { playSoundName("menutogg",1); }
  menuMode = 1;
  menuState = 3; 
}//setsavemenu

void setLoadMenu(void)
{
//  if (bDemo) { return; }
  if (recMode > 0) { return; }
  if (menuMode > 0 && menuState == 1) { return; }
  if (menuMode == 0) { playSoundName("menutogg",1); }
  menuMode = 1;
  menuState = 4; 
}//setloadmenu


void updateEsc(void)
{

  if (isKeyPress(KEY_F2))  { setSaveMenu(); }
  if (isKeyPress(KEY_F3))  { setLoadMenu(); }
  if (isKeyPress(KEY_F6))  { setSaveMenu(); }
  if (isKeyPress(KEY_F9))  { setLoadMenu(); }


  //window was resized
  if (xwin::dirtyWindow)
  {
    dirtyConfig = 0;
    xwin::dirtyWindow = false;
    //printf("dirtywindow .. \n");
    screenw = xwin::xwinGetCanvasWidth();
    screenh = xwin::xwinGetCanvasHeight();
    procLine("SAVECONFIG");
   // printf("dirtywindow .. x \n");
  }//endif

  //if (isKeyPress(KEY_ESC)) { gExit= true; } 

   if (isKeyPress(KEY_F5) && recMode > 0)
   { 
     if (recMode == 1)  //start record
     {  recMode = 2; 
        bDemo=false; 
        resetDemo(); 
        demoName = getNextDemoName(dataDir+"demo/demo");
        //procLine("SAVE demo");
        procLine("SAVE "+demoName);
        demoMapName="demo"; //is this still used?
        printf("*****\n demo record start \n *****\n"); 
     } 
     else if (recMode == 2) //stop record -- save demo
     { 
       recMode = 1; 
       //saveDemoFile("demo/demo.dmo");
       saveDemoFile(demoName+".dmo");
       printf("*****\n demo record stop \n *****\n");  
     } 
   }//endif
   
  //title screen   map not found    end of game
  //todo -- handle these some different way
  if ((bDemo||gameState == -10||gameState == -5||gameState == -9) 
    && mhold == 1 && menuMode != 1)
  {
    mhold = 3;
    playSoundName("menutogg",0.8f);
    menuState = 0; menuMode = 1;
    menuWait = 10;
  }//endif

   //pause on windows button press
   if (isKeyPress(KEY_LWIN)||
     isKeyPress(KEY_RWIN) ||isKeyPress(KEY_APPS))
   { menuMode = 1; }

  if (isKeyPress(KEY_ESC)) 
  { 
    if (optKeyPrompt > 0)    { optKeyPrompt = 0; return; }
    if (endPrompt > 0)       { endPrompt = 0;    return; }
    if (savePrompt > 0)      { savePrompt = 0;   return; }

     btnDown = -1;
     if (dirtyConfig !=0) { procLine("SAVECONFIG"); }  

     if (menuMode == 1 && (menuState == 3 || menuState == 4 || menuState == 1) ) 
      { menuState = 0;  return; }

    //if (bDemo && menuMode == 0) { menuMode = 1;}

    if (/*bDemo == false && */gameState != -10 && gameState != -11)
    { 
      menuMode = menuMode == 1? 0 : 1; playSoundName("menutogg",0.8f);
     //dont go back to load or save menu   

    }//endif 


 
  }//endif 



}//updateesc




void holdKeyCheck(void)
{
  if (gt < 30) { holdFire = 5000; }
  if (keyFire)     { holdFire += 1;  }      else { holdFire = 0; }
  if (keyAltFire)  { holdAltFire += 1;  }   else { holdAltFire = 0; }
  if (keySpecFire) { holdSpecFire += 1;  }  else { holdSpecFire = 0; }
  if (keyKick)     { holdKick += 1;  }      else { holdKick = 0; }
  if (keyBomb)     { holdBomb += 1;  }      else { holdBomb = 0; }
  if (keyJump)     { holdJump += 1;  }      else { holdJump = 0; }
  if (keyReload)   { holdReload += 1;  }    else { holdReload = 0; }

  if (keyUp)       { holdUp += 1;  }      else { holdUp = 0; }

  if (keyUse | keyFire)     { holdUse += 1;  }      else { holdUse = 0; }
}//holdkeycheck

void updateControl(void)
{


  if (btnDown == 1) { mup=0;  mhold=0; rhold=0; }
  if (mbutton <= 0) { btnDown = -1; }

  keyUp = false; keyDown = false;
  keyLeft =false; keyRight = false;
  keyJump = false; keyFire = false;
  keyAltFire = false;
  keyReload = false;
  keyCrouch = false;
  keyUse = false;
  keyKick = false;
  keyBomb = false;

  if (bDemo == false)
  if (conMode == 0 && menuMode == 0)
  {

    keyUp = isKeyDown(k_up)||isKeyDown(alt_k_up);
    keyDown = isKeyDown(k_down)||isKeyDown(alt_k_down);
    keyLeft = isKeyDown(k_left)||isKeyDown(alt_k_left);
    keyRight = isKeyDown(k_right)||isKeyDown(alt_k_right);

    keyJump = isKeyDown(k_jump) || isKeyDown(alt_k_jump) 
      || (m_action==M_JUMP && mbutton==1) 
      || (r_action==M_JUMP && rbutton==1)
      || (s_action==M_JUMP && sbutton==1);

    keyFire = isKeyDown(k_fire) || isKeyDown(alt_k_fire) 
      || (m_action==M_FIRE && mbutton==1) 
      || (r_action==M_FIRE && rbutton==1)
      || (s_action==M_FIRE && sbutton==1);

    keyAltFire = isKeyDown(k_altfire) ||  isKeyDown(alt_k_altfire) 
      || (m_action==M_ALTFIRE && mbutton==1)
      || (r_action==M_ALTFIRE && rbutton==1)
      || (s_action==M_ALTFIRE && sbutton==1);

    keySpecFire = isKeyDown(k_specfire) || isKeyDown(alt_k_specfire) 
      || (m_action==M_SPECFIRE && mbutton==1)
      || (r_action==M_SPECFIRE && rbutton==1)
      || (s_action==M_SPECFIRE && sbutton==1);


    keyCrouch = isKeyDown(k_crouch) || isKeyDown(alt_k_crouch);
    keyReload = isKeyDown(k_reload) || isKeyDown(alt_k_reload);
    keyUse = isKeyDown(k_use) || isKeyDown(alt_k_use) ;

    keyRun = isKeyDown(k_run) || isKeyDown(alt_k_run);

    keyKick = isKeyDown(k_kick) || isKeyDown(alt_k_kick) 
      || (m_action==M_KICK&&mbutton==1)|| (r_action==M_KICK&&rbutton==1);

    keyBomb = isKeyDown(k_bomb) || isKeyDown(alt_k_bomb)
      || (m_action==M_BOMB&&mbutton==1)|| (r_action==M_BOMB&&rbutton==1);

    keyRise = keyJump;
    keyDescend = keyCrouch;

    keyWup = xwin::isWheelUp();
    keyWdown = xwin::isWheelDown();
  }//endif


    // gameState -5 endgame  -9 no map
    if(conMode == 0 && menuMode == 0 && upGame == 1 
      && mouseLook == 1 && gameState > -5 && bDemo == false)
    {
      

        xwin::xwinShowCursor(false);  
        xwin::winWrap = true;
        xwin::wrapMouse(&mvx, &mvy);
        //well its working
        //just add a menu option for it i guess
        //and change mouse speed to aim speed
        if (xwin::isRawMouseEnabled())
        {
          mvx = -xwin::rawMouseX;
          mvy = -xwin::rawMouseY;
          xwin::rawMouseX = 0;
          xwin::rawMouseY = 0;
        }//endif


        aimWait +=1;
        if (aimWait < 3) { mvx=0.0f; mvy=0.0f;}
        float ax; float ay; if (wMouseSpeed<1){wMouseSpeed=1;} 
        ax = (float(wMouseSpeed) / 100.0f)*2; ay = ax; if (wMouseInvert==1){ay*=-1;}
       // printf("mvx mvy %0.2f %0.2f   %0.2f %0.2f \n", mvx, mvy, ax, ay);
        mvx*=ax; mvy*=ay;
    
    } 
    else 
    { 
      xwin::winWrap = false;
     mvx=0.0f; mvy=0.0f; 
     aimWait=0;/* xwin::xwinShowCursor(true); */
    }//endif 

    
    if (my < 0 && (bDemo || menuMode == 1 || conMode == 1))
    { xwin::xwinShowCursor(true); }
    else { xwin::xwinShowCursor(false); }
    
    //mx = xwin::getUnivMousex() * 640.0f;
    mx = (xwin::getUnivMousex() * (sright-sleft))+sleft;
    my = xwin::getUnivMousey() * 480.0f;




    mbutton = xwin::mDownLeft ? 1 : 0;
    rbutton = xwin::mDownRight ? 1 : 0;
    sbutton = xwin::mDownMid ? 1 : 0;
    //wmx = mx;
    //wmy = my;

    if (mbutton == 1) { mhold += 1; mup = 0; }
    else { mhold = 0; mup +=1; }
          
    if (rbutton == 1) { rhold += 1; }
    else { rhold = 0; }

    if (sbutton == 1) { shold += 1; }
    else { shold = 0; }

}//updatecontrol




//xWalker3 camWalk;
xWalk5 camWalk;

void oldCamUpdate(void)
{
  printf("oldCamUpdate %d \n", gt);

//  float vx, vz, vy;
  static float vx = 0.0f;
  static float vy = 0.0f;
  static float vz = 0.0f;

  float ms; ms = 16;  
  ms = 12.0f;
  ms = 0.5f;
  ms = 0.8f;
  gamex::xQuat walkOri;
  walkOri.rotYaw(camYaw);
  walkOri.rotPitch(camPitch);
  walkOri.normalise();
  //vx = 0; vz = 0; vy = 0;
  if (keyRun) { ms = 32.0f; }
  if (keyUp){    vx+= walkOri.getFrontX()*ms;  vz+=walkOri.getFrontZ()*ms; /*vy+=walkOri.getFrontY()*ms;*/  }
  if (keyDown){  vx-= walkOri.getFrontX()*ms;  vz-=walkOri.getFrontZ()*ms; /*vy-=walkOri.getFrontY()*ms;*/  }
  if (keyLeft){  vx-= walkOri.getSideX()*ms;   vz-=walkOri.getSideZ()*ms;  /*vy-=walkOri.getSideY()*ms; */  }
  if (keyRight){ vx+= walkOri.getSideX()*ms;   vz+=walkOri.getSideZ()*ms;  /*vy+=walkOri.getSideY()*ms; */  }
 // if (keyJump){   vy += ms; }
//  if (keyCrouch){ vy += -ms; }
    camYaw += mvx * 0.005f;
    camPitch += mvy *0.005f;
    if (camPitch <-1.5f) { camPitch = -1.5f; }
    if (camPitch > 1.5f) { camPitch = 1.5f; } 
    camOri.reset();
    camOri.rotYaw(camYaw);
    camOri.rotPitch(camPitch);
    camOri.normalise();

   // ms = 0.95f;
    //vx *= ms;   if (keyJump){ vy *= ms;  }
    //vz *= ms;

    gamex::xVec3f fallNorm;
    float ax,ay,az; float d;
    gamex::xVec3f gn;
    fallNorm.setValue(0.0f, -1.0f, 0.0f);
    gn = fallNorm; gn *= -1;
    d =  vx * gn.x + vy * gn.y + vz * gn.z;
    ax = vx - gn.x * d;    ay = vy - gn.y * d;    az = vz - gn.z * d;
    ms = 0.06f;
    vx -= ax * ms;    vy -= ay * ms;    vz -= az * ms;


    camWalk.standHeight = 128.0f;

    camWalk.vx = vx;    camWalk.vy = vy;  camWalk.vz = vz;
     xColOb * tempOb = 0;

     if (vy > -12) {vy-=0.31f; }
//     camWalk.fallNorm.setValue(0,-1,0);

    camWalk.vx = vx;    camWalk.vy = vy;  camWalk.vz = vz;
     camWalk.ob = &wob;
     camWalk.clampGround = true;

     //camWalk.update();
//      camWalk.slideMove();
      camWalk.update();


      if (gt < 4) { camWalk.pos = camPos;}

      //camPos = camWalk.nuPos;
      camPos = camWalk.pos;



     vx = camWalk.vx;
     vy = camWalk.vy;
     vz = camWalk.vz;

     camWalk.ori.rotYaw(mvx*0.005f);
     camWalk.ori.normalise();
     camWalk.updateDraw();
     camOri = camWalk.ori;
     camOri.rotPitch(camPitch);
     camOri.normalise();
     camPos = camWalk.drawPos;

     //dont clamp if crouched?
     //how to smooth it out?

     camWalk.holdCrouch = keyCrouch;
     static bool canJump = false;
     if (camWalk.onGround) { canJump = true; }
     //not good -- need to be in dir of gravity
     if (vy < 0.0f || vy > 1.0f) { canJump = false; }
     if (canJump && keyJump) { vy = 11; canJump = false; }


    static int reload = 0;
    if (keyFire && reload < gt)
    {
      reload = gt + 5;
      
      float ms;
      xActor * a;

      ms = 8;
      ms = 128;
      //ms = 32;

      a = new xBull();
       a->cx = camPos.x;       a->cy = camPos.y;       a->cz = camPos.z;
       a->vx = camOri.getFrontX()*ms;
       a->vy = camOri.getFrontY()*ms;
       a->vz = camOri.getFrontZ()*ms;
       a->cy -= 8;
       a->hp = 300;
        a->team = 1;
       a->dmg = 1;
        a->ori = camOri;
        a->ownerid = 1;
      addAct(a);

      int i;
      for (i=0;i<8;i+=1)
      { a->update(); if (a->dead){ break; }}

    }//endif

}//camupdate



void renderMenu(void)
{   
  
  mx = (xwin::getUnivMousex() * (sright-sleft))+sleft;
  my = xwin::getUnivMousey() * 480.0f;

  float ax;
   float  xaspect; float aspect; 
   aspect = float(xwin::xwinGetCanvasWidth())/float(xwin::xwinGetCanvasHeight());
   xaspect = 1.33f / aspect;
   ax = (640.0f - (640.0f*xaspect))*0.5f;
   sleft = -ax;
   sright = 640.0f + ax;

   if (sleft > 0.0f) { sleft = 0.0f; }
   if (sright <640.0f) { sright = 640.0f; }

 glDisable(GL_DEPTH_TEST);
  glMatrixMode(GL_PROJECTION);    glLoadIdentity();  
 // glOrtho(0,640,480,0,-1,1); 
  glOrtho(sleft,sright,480,0,-1,1); 

  glMatrixMode(GL_MODELVIEW);    glLoadIdentity();
  glDepthMask(GL_FALSE);
  glDisable(GL_DEPTH_TEST);
  glEnable(GL_TEXTURE_2D);
  glDisable(GL_CULL_FACE); //todo-- change order for sprite?
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  



  static int prevMenuMode = 0;
  //pause-resume door sounds hack
  if (bDemo) { prevMenuMode = menuMode; } 
  if (prevMenuMode != menuMode)
  {
    prevMenuMode = menuMode;
    if (menuMode == 1) { pauseAllSoundWithOwner(); }
    else { resumeAllSoundWithOwner(); }
  }//endif




  //if (bDebug && isKeyDown(KEY_J)&&conMode==0) { dispKeys = 10; }
  if (dispKeys > 0) { dispKeys -= 1;dispKeyHelp(); }

  glColor3f(0,0,0);
  setSkin(myFont.skinid);
  //myFont.writeStr(0,0, "Hello world", 16);
  //myFont.writeStr(0,0, makeStr("x:%0.2f \ny:%0.2f ", camx, camy) , 16);

  //todo -- check if hud visible
//  if (showHud == 1) { renderHud(); }
//  if (showHud == 1) { drawHud(); }

  if (bDebug && isKeyDown(KEY_M) && conMode==0)
  {
    setSkin(myFont.skinid); glColor4f(1,1,1,1);
    myFont.writeStr(0,64, makeStr("numAct: %d ", vecAct.size()) , 16);
  }



  if (gameState == -5)
  {
    gameFade -= 0.01f;
    if (gameFade<=0.0f){gameFade=0.0f; }


    ending.drawEnding();

   /*
    setSkin(0); glColor4f(0,0,0,1); 
     xDraw::fillRect(sleft-64,-64, sright-sleft+128,480+128); 
    
    glColor4f(1,1,1,1);
    setSkin(myFont.skinid);
    myFont.alignMode=1;
      myFont.writeStr(320,120, "THE END", 32);
    myFont.alignMode=0;
   */
  }//endif

  if (gameFade > 0.0f)
  {
    setSkin(0); glColor4f(0,0,0,gameFade); 
     xDraw::fillRect(sleft-64,-64, sright-sleft+128,480+128); 
  }//endif

  if (gameState == -9)
  {
    setSkin(0); glColor4f(0,0,0,1); 
     xDraw::fillRect(sleft-64,-64, sright-sleft+128,480+128); 
    
    glColor4f(1,1,1,1);
    setSkin(myFont.skinid);
    myFont.alignMode=1;
      myFont.writeStr(320,120, "MAP NOT FOUND", 32);
    myFont.alignMode=0;
  }//endif
 
  if (gameState == -10)
  {
    setSkin(0); glColor4f(0,0,0,1); 
     xDraw::fillRect(sleft-64,-64, sright-sleft+128,480+128); 
    
    glColor4f(1,1,1,1);
    setSkin(myFont.skinid);
    myFont.alignMode=1;
    if (bDebug){  myFont.writeStr(320,120, "TITLE SCREEN MODE", 32); }
    myFont.alignMode=0;
  }//endif


  if (saveScreenSlot > -1)
  {
    saveScreenShot(makeStr("save/slot%d.png",saveScreenSlot), true);
    saveScreenSlot = -1;
  }//endif



  if (recMode > 0)
  {
    setSkin(myFont.skinid);
    if (recMode==1){myFont.writeStr(16,32, "Demo record mode F5 to record", 8); }
    else if (recMode==2){myFont.writeStr(16,32, "Demo record mode F5 to stop", 8); }
  }//endif






 
  if (menuMode == 1)
  {
   //if (gameState == 0)
      {
       setSkin(0); glColor4f(0.0f,0.0f,0.0f, 0.35f);
       xDraw::fillRect(sleft-64,-64, sright-sleft+128,480+128); 
      }//endif2

     drawMenu();
   }//endif

  if ((bDemo || (menuMode == 1 || conMode == 1)) && my >= 0)
  { 
    glColor4f(1,1,1,1);
    drawSpr(getSpr(mbutton==1?"fingerdown":"fingerup"), mx+3, my+3);  
  }//endif

   if (conMode==1)
  { setSkin(0);
    glColor4f(0.0f,0.0f,0.0f,0.85f); 
      xDraw::fillRect(sleft,0,sright-sleft,32); 
    glColor4f(1,1,1,1);
   drawCon();
  }//endif

  
  static std::string lastScreen;
  static int shotDisp = 0;

  //if (menuState == 0) //this should have been menumode
  if (xwin::isKeyPress(KEY_F12)) 
  {
  
    pauseMusic();

    xwin::xwinMakeDir("screen");
    lastScreen = getNextScreenName("screen/screenshot_");
    saveScreenShot(lastScreen, false);
    shotDisp = 60;
    //setMessage("saved screen: " + lastScreen, 60);
    printf("saved screen %s \n", lastScreen.c_str());

    resumeMusic();
  }//endif

  if (shotDisp > 0)
  { shotDisp-=1;
    glColor4f(1.0f,1.0f,1.0f,0.5f);
    setSkin(myFont.skinid);
    myFont.writeStr(16,16, "Saved " + lastScreen, 8);   
  }//endif

}//rendermenu

