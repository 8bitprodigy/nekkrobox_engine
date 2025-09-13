

#pragma once


extern void drawDebugHud(void);
extern void drawGunNumber(void);
extern void drawFocusHud(void);
extern void drawAmmoHud(void);
extern void drawZoomHud(void);
extern void drawHpHud(void);
extern void drawPainHud(void);
extern void drawPickFxHud(void);
extern void drawTeleHud(void);
extern void drawKeyHud(void);
extern void drawChutMsg(void);

void drawGameHud(void)
{

 drawTeleHud();
 drawPainHud();
 drawPickFxHud();
 drawZoomHud();
 drawFocusHud();
 drawChutMsg();

 if (bDemo) { return; }

 drawKeyHud();
 drawHpHud();
 drawAmmoHud();
 drawGunNumber();

 drawDebugHud();

}//handgamehud


void drawTeleHud(void)
{
 // if (teleTime > 0) { teleTime -= 1; }
  //else { return; }

  if (teleTime > 0) { teleTime -= 1; teleAlpha = 1.0f;  waterWarp = 1.0f; }
  else { teleAlpha -= 0.015f; }
  if (teleAlpha > 1.0f) { teleAlpha = 1.0f; }
  if (teleAlpha <= 0.0f) { teleAlpha = 0.0f; return; }

  float a;
  a = teleAlpha;
  a *= 0.5f;

 glBlendFunc(GL_SRC_ALPHA, GL_ONE);
 //glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_DST_COLOR);
// glBlendFunc(GL_ONE_MINUS_SRC_COLOR, GL_ONE_MINUS_DST_COLOR);

 setSkin(SKIN_LIGHTPHONG);
  glColor4f(0.1f, 0.7f, 1.0f,  a);
  xDraw::drawSprite(320,480, 2048*a,2048*a, 0.5f);

   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

}//telehud

void drawPainHud(void)
{
 // if (painTime > 0) { painTime -= 1; }
 // else { return; }

  if (painTime > 0) { painTime -= 1; painAlpha += 0.3f; }
  else { painAlpha -= 0.1f; }
  if (painAlpha > 1.0f) { painAlpha = 1.0f; }
  if (painAlpha <= 0.0f) { painAlpha = 0.0f; return; }

  float a;
  a = painAlpha;
  a *= 0.5f;

  setSkin(SKIN_BLOODSPLAT);
  glColor4f(1.0f, 0.1f, 0.1f, a);
  xDraw::drawSprite(320,480, 2048,2048, 0.5f);
}//drawpain



void drawPickFxHud(void)
{

  if (itemTime > 0) { itemTime -= 1; itemAlpha += 0.3f; }
  else { itemAlpha -= 0.1f; }
  if (itemAlpha > 1.0f) { itemAlpha = 1.0f; }
  if (itemAlpha <= 0.0f) { itemAlpha = 0.0f; return; }

  float a;
  a = itemAlpha;
  a *= 0.075f;
 glBlendFunc(GL_SRC_ALPHA, GL_ONE);
  setSkin(SKIN_SPARK);
  glColor4f(0.1f, 0.1f, 0.95f, a);
  xDraw::drawSprite(320,480, 2048,1024, 0.5f);  
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}//drawpickfx


void drawHudNumber(int ax, int ay, int num, int size, gamex::xVec3f rgb)
{
  setSkin(bigFont.skinid);
 // bigFont.alignMode = 1; //center
  glColor4f(0,0,0,0.75f);
   bigFont.writeStr(ax+2,ay+2, makeStr("%d", num), size, -1); 
   glColor4f(rgb.x,rgb.y,rgb.z,0.75f);
   bigFont.writeStr(ax,ay, makeStr("%d", num), size, -1); 
 // bigFont.alignMode = 0;
}//drawhudnumber


void drawKeyHud(void)
{
 if (hasRedKey)
 {
    drawLabel(sleft+16,16, 16, "has red key");
 }

}//drawkeyhud


void drawHpHud(void)
{

int hp; int armor;
  xActor * a;
  a = getAct(playerId);
  hp = 0; armor = 0;
  if (a!=0){ hp = a->hp; armor = a->armor; }

  float ax, ay;
  ax = sleft + 90+15; ay = 480-40-13;
  if (hpTime > 0) 
  { hpTime -= 1; ax+=fxrand.getRand2()*5; ay+=fxrand.getRand2()*5; }

  drawHudNumber(ax, ay, hp, 39, gamex::xVec3f(0.95,0.1,0.1) );


  if (underAir > 0 && maxUnderAir > 0)
  {
    float ax, ay;
    ax = 16;
    ay = 16;

    float t; 
    t = underAir > maxUnderAir ? maxUnderAir : underAir;
    t = float(maxUnderAir - t) / float(maxUnderAir);

    setSkin(0);
    setSkin(SKIN_CLOUDSKY);
    glColor4f(0,0,0,1);
    xDraw::fillRect(ax+2, ay+2, 300, 16);
    glColor4f(0,0,1,1);
    xDraw::fillRect(ax,ay, 300 * t, 16); 

  }//underair

/*
  if (armor > 0)
  { 

    ax = sleft + 90; ay = 480-80;
    if (armorTime > 0) 
    { armorTime -= 1; ax+=fxrand.getRand2()*5; ay+=fxrand.getRand2()*5; }
    drawHudNumber(ax, ay, armor, 16, gamex::xVec3f(1,1,1) ); 
  }
*/

  //128x128 sprite
  glColor4f(1,1,1,0.75f);
  drawSprAdv(getSpr("heart"), sleft+32+16, 480-32-5, 0.0f, 0.5f, 0.5f);

  //128x150 sprite
  glColor4f(1,1,1,0.75f);
  drawSprAdv(getSpr("loveman"), 320, 480-32-5, hp<=0?3.1415f:0.0f, 0.5f, 0.5f);


}//drawhphud


void drawGunNumber(void)
{

  /*
  if (hudGunTime > gt)  { hudGunAmount += 0.27f; if (hudGunAmount>1.0f){ hudGunAmount = 1.0f; } } 
  else { hudGunAmount -= 0.03f; if (hudGunAmount<0.0f){hudGunAmount = 0.0f; } }


  float ax, ay;
//  ax = sleft + 160.0f;
  ax = 80.0f;
  ay = 16.0f;

  ay -= 80.0f;
  ay += 80.0f * hudGunAmount;
  //printf("%d hg amount %0.2f \n",gt, hudGunAmount );

  setSkin(myFont.skinid);

   xShelf * xa;
   int i; int k; int curShelf;
   curShelf = getCurShelf();

   for (i=1;i<10;i+=1)
   {
     

     glColor4f(0,0,0,0.8f);
     myFont.writeStr(ax+i*45.0f+3, ay+3, makeStr("%d",i), 32.0f);
     if (i == curShelf) { glColor4f(1,1,1,1); }
     else if ( canSelectShelf(i)==false) { glColor4f(0,0,0, 1); }
     else { glColor4f(0.5,0.5,0.5, 1); }
     myFont.writeStr(ax+i*45.0f, ay, makeStr("%d",i), 32.0f);
     

     if (i == curShelf && hudGunAmount > 0.3f)
     {
      xa = getShelf(i);
      if (xa == 0){continue;}
      int wg;

      
      int wk;
      wk = 0;
      for (k=0;k<xa->numId;k+=1)
      {
        wg = xa->vecId[k];
        if (canSelectGun(wg)==false){ continue; }
        if (wg == selGun){ glColor4f(1,1,1,1); }
        else {  glColor4f(0.5,0.5,0.5, 1);  }
        myFont.writeStr(ax+i*45.0f, ay+48.0f+wk*32.0f, 
          makeStr("%d", wg), 16.0f);
        wk += 1;
      }//nextk

     }//endif
   }//nexti
*/
}//drawgunnumber





void drawZoomHud(void)
{

  /*
   if (wItem.powerSpeed > 0)
   {

     float t;
     t = 1.0f;
     //xActor * a;     a = getAct(playerId);
     //if (a!=0) { t = getMag(a->vx,a->vz) / 18.0f; }

     if (wItem.powerSpeed < 100)
     { float u; u = float(wItem.powerSpeed)*0.01f; t *= u; }

     if (t > 1.0f) { t = 1.0f; }
     if (t < 0.0f) { t = 0.0f; }

     float s;
     s = ((sinf(float(gt) * 0.05f)*0.3f) + 1.0f)*0.5f;
     glMatrixMode(GL_TEXTURE);  
      glLoadIdentity();
      glTranslatef(0.5f,0.5f, 0.0f); 
       glRotatef(float(gt), 0.0f, 0.0f, 1.0f);
        glScalef(s,s, 1.0f);
      glTranslatef(-0.5f, -0.5f, 0.0f);
     glMatrixMode(GL_MODELVIEW);   

       setSkin(93);
       glColor4f(1,1,1,t);
       xDraw::fillRect(sleft,0,sright-sleft,480,0,0,1,1);
 //     xDraw::drawSprite(320,240,640,480, 0.0f);

    //  return;
  
    glMatrixMode(GL_TEXTURE);  
     glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);   

   }//endif
   */

   //  warpDraw = false;

   if (altZoom == 7 && playerZoom > 0.01f )
   {

     //nightvision for rocket launcher
     //update -- for machine gun
 
     setSkin(noiseSkin);   glColor4f(1,0.2,0.2,0.05f);
     glBlendFunc(GL_SRC_ALPHA, GL_SRC_COLOR);
       xDraw::fillRect(sleft,0,sright-sleft,480,0,0,3,3); 
     glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

     setSkin(0);
      glColor4f(1,1, 0, 0.05f);
      int i;
      for (i=-320;i<(640+320);i+=64)
      {      xDraw::drawLine(i,0,i,480,1);  }
      for (i=-16;i<480;i+=64)
      {      xDraw::drawLine(sleft,i,sright,i,1);  }

      
      float ms;
      ms = crossHairScale * 32.0f;
      glColor4f(1,1, 0, 0.5f);
      xDraw::drawLine(320,240-ms,320,240+ms,1);
      xDraw::drawLine(320-ms,240,320+ms,240,1);
      xDraw::drawLine(320,240-ms,320,240+ms,2);
      xDraw::drawLine(320-ms,240,320+ms,240,2);


      glColor4f(0,0,0, 0.05f);
      float ay;
      ay = (gt % 480);
      xDraw::fillRect(sleft,ay, sright-sleft,7);
      xDraw::fillRect(sleft,ay-1, sright-sleft,7+2);
      xDraw::fillRect(sleft,ay-2, sright-sleft,7+4);
      xDraw::fillRect(sleft,ay-3, sright-sleft,7+6);

      //seems to get rid of the hp view with overlap nice
      //need a rectangle shaped view for this one
      setSkin(31); glColor4f(1,1,1,1);
  //    xDraw::drawSprite(320,240,640,480);
       xDraw::drawSprite(320,240,1280,480, 0.0f, -0.75,0,1.75,1);

       return;
   }//endif
  
   if (focusId <= 0)
   {
     if (altZoom == 1 && playerZoom > 0.5f)
     {
       //snipeview
            
       //warpDraw = true;

  //    xSprite * xs;
  //    xs = getSpr("chair");
      glColor4f(1.0f, 1.0f, 1.0f, playerZoom);
      //glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
      //setSkin(29);
      // xDraw::drawSprite(320,240, 32*crossHairScale,32*crossHairScale);

      float aw;
      aw = 32 * crossHairScale;

      setSkin(30);
  //    xDraw::drawSprite(320,240,640,480);
      xDraw::drawSprite(320,240,1280+aw,480+aw, 0.0f, -0.75,0,1.75,1);
     }
     else if (altZoom == 3 && playerZoom > 0.25f)
     {

      glColor4f(1.0f, 1.0f, 1.0f, playerZoom);
      setSkin(29);
      xDraw::drawSprite(320,240, 32*crossHairScale,32*crossHairScale);

     }//endif3
     
   }//endif




}//drawzoomhud


void drawFocusHud(void)
{

  if (heldAct > -1) { return; }

  if (menuMode == 0)
  if (focusId > 0)
   {
     /*
    glColor4f(1.0f, 1.0f, 1.0f, 0.5f);
     setSkin(29);
      xDraw::drawSprite(320,240, 32.0f, 32.0f);
  */
     xActor * a;
     a = getAct(focusId);
     if (a!=0)
     {
      glColor4f(1.0f, 1.0f, 1.0f, 0.5f);

      if (a->specType == ST_ITEM || a->hasFlag(FR_HELDABLE))
      { drawSpr(getSpr( ((gt&8)==0)?"grabicon0":"grabicon1"), 320,240); }
      else if (a->specType == ST_SCREEN)
      {
        setSkin(0);
        xDraw::drawSprite(320,240,5,5, 0);
      }
      else if (a->specType != ST_LADDER)
      {

        if (a->specType == ST_DOOR_RED &&  hasRedKey == false)
        {
          bigFont.alignMode = 1;
              setSkin(bigFont.skinid); 
               glColor4f(0,0,0,1);
                bigFont.writeStr(320+2,240+2, "FIND RED KEY", 16);
               glColor4f(1,1,1,1);
                bigFont.writeStr(320,240, "FIND RED KEY", 16);
          bigFont.alignMode = 0;
        }
        else
        {
    

           // drawSpr(getSpr("useicon"), 320,240); 
          bigFont.alignMode = 1;
              setSkin(bigFont.skinid); 
               glColor4f(0,0,0,1);
                bigFont.writeStr(320+2,240+2, "USE", 16);
               glColor4f(1,1,1,1);
                bigFont.writeStr(320,240, "USE", 16);
                //myFont.writeStr(320,240, makeStr("Focus %d",a->id), 16);
          bigFont.alignMode = 0;
        }//endif7

      }//endif5

     }//endif3
   }//endif

}//drawfocushud


//also health and armor
void drawAmmoHud(void)
{
  setSkin(bigFont.skinid);
  bigFont.alignMode = 2;
  glColor4f(1,1,0,0.75f);

  float ax, ay;
  ax = sright-16; ay = 480-44;

  if (ammoTime > 0) 
  { ammoTime -= 1; ax+=fxrand.getRand2()*5; ay+=fxrand.getRand2()*5; }

   bigFont.writeStr(ax, ay, makeStr("%d/%d",revChamb,revAmmo), 32);


  bigFont.alignMode = 0;

  /*
 {
  float hp; float armor;
  xActor * a;
  a = getAct(playerId);
  hp = 0.0f; armor = 0.0f;
  if (a!=0){ hp = a->hp; armor = a->armor; }

  setSkin(myFont.skinid);
  glColor4f(0,1,0,1);
   myFont.writeStr(sleft+16,480-32, makeStr("%d",int(hp)), 32);
  glColor4f(1,1,1,1);
   myFont.writeStr(sleft+16,480-64, makeStr("%d",int(armor)), 32);

   int ammo;
   ammo = int(getGunAmmo(curGun));
     if (ammo != INFAMMO)
     {
      glColor4f(1,1,1,1);
      myFont.alignMode = 2;
       myFont.writeStr(sright-16,480-32, makeStr("%d",int(ammo)), 32);
      myFont.alignMode = 0;
     }
 }
 */
}//drawammohud




void drawChutMsg(void)
{
float ax, ay;
  float aw, ah;
  int i; int num;
  float dx, dy;
  char c;
  gamex::xVec3f rgb;

 // if (chutMsg.showMsg < 0) { return; }
  if (chutMsg.alpha <= 0.0f) { return; }

  rgb = chutMsg.msgRgb;

  ax = chutMsg.msgx; 
  ay = chutMsg.msgy;

  aw = 20;
  ah = 20;

  num = chutMsg.curMsg.size();

  //if (num >= chutMsg.curChar && chutMsg.showMsg <= 0) { return; }

  if (num > chutMsg.curChar) { num = chutMsg.curChar; }
 
  glBlendFunc(GL_SRC_ALPHA, GL_ONE);

  setSkin(bigFont.skinid);


  //calc text width the hard way
  float xw;
  xw = 0.0f;
   for (i=0;i<num;i+=1)
   {
     c = chutMsg.curMsg[i];
     xw += bigFont.getCharAddx(c, aw);
   }

   ax -= xw * 0.5f;
  //ax -= num * aw * 0.5f;

  ah *= chutMsg.alpha;

   for (i=0;i<num;i+=1)
   {
     c = chutMsg.curMsg[i];

     dx = ax;
     dy = ay + sinf( float(i*2+gt)*0.1f ) * 5;

     glColor4f(0,1,1, 0.3f*chutMsg.alpha);
      bigFont.drawChar(c, dx+2, dy+2, aw,ah);

     glColor4f(rgb.x, rgb.y, rgb.z, 0.5f * chutMsg.alpha);
     bigFont.drawChar(c, dx, dy, aw,ah);

  //maybe i just need a different font..
  //one that is actually monospaced ... >:|
//     ax += aw;
     ax += bigFont.getCharAddx(c, aw);
   }//nexti

   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

}//drawchutmsg




void drawDebugHud(void)
{
  if (bDebug == false) { return; }
  
/*
  glColor4f(1,1,1, 1);
  setSkin(myFont.skinid);

    myFont.writeStr(sleft+16,8, "DEBUGHUD", 16);

    myFont.writeStr(sleft+16,16+16, makeStr("curGun: %d",curGun), 16);
*/
  if (bDebug && (isKeyDown(KEY_H) == false)) { return; }





  glColor4f(0.5,0.5,0.5, 1);
  setSkin(myFont.skinid);
   myFont.writeStr(sleft+16,16, "HUD", 16);
   myFont.writeStr(sleft+16,16+16, makeStr("curGun: %d",curGun), 16);

//   myFont.writeStr(sleft+16,8, "1_gun 2_grenade 6_rocket  8_bullet 9_shotgun", 8);

  // myFont.writeStr(sleft+16,64, makeStr("Keys: R[%d] G[%d] B[%d] ",
  //   wItem.keyRed,wItem.keyGreen,wItem.keyBlue ), 8);

   glColor4f(1,1,1,1);
   myFont.writeStr(sleft+16,80-8, makeStr("Numact %d  \n",vecAct.size()), 8);

//   myFont.writeStr(sleft+16,100, makeStr("Numbatch %d  swap %d  \n",getNumBatch(), getNumBatchStateChange() ), 16);
  
   int numBeast;
   numBeast = 0;
   {
    int i; int num; xActor * a;
    num = vecAct.size();
    for(i=0;i<num;i+=1)
    {
      a = vecAct[i];
      if (a->specType == ST_BEAST)
      { numBeast += 1; }
    }//nexti
   }
   myFont.writeStr(sleft+16+96,80-8, makeStr("Numbeast %d  \n",numBeast), 8);
   myFont.writeStr(sleft+16+192,80-8, makeStr("Numpart %d  \n", wpart.numPart), 8);

   myFont.writeStr(sleft+16,128+16, makeStr("numchunk(glob) %d  \n", globChunk.numChunk), 8);
//   myFont.writeStr(sleft+16,128+16+16, makeStr("numchunk(solid) %d  \n", solidChunk.numChunk), 8);
   myFont.writeStr(sleft+16,128+16+16, makeStr("numchunk(add) %d  \n", addChunk.numChunk), 8);

   {
     xActor * a;
     a = getAct(playerId);
     if (a!=0)
     {     myFont.writeStr(sleft+16,80, makeStr("Coord X:%-5d Y:%-5d Z:%-5d  \n", int(a->pos.x), int(a->pos.y), int(a->pos.z) ), 8);   }
   }

   /*
 float ax; ax = 16;
 
  glColor4f(0,0,0, 1);
  myFont.writeStr(sleft+16+ax,8, "1_pipe"); ax+= 64;
  myFont.writeStr(sleft+16+ax,8, "2_shotgun"); ax+= 64;
  myFont.writeStr(sleft+16+ax,8, "3_machgun"); ax+= 64;
  myFont.writeStr(sleft+16+ax,8, "4_rocket"); ax+= 64;
*/

   /*
  // int k;
   int i; int k;
   for (i=1;i<10;i+=1)
   {
     
     //printf("getgunid %d %d  %d \n", k, curGun, getGunId(i) );
     //k = curGun - (curGun / 10) * 10; //only check last part of id
   //  if (curGun == i) { glColor4f(1,1,1,1); }
     k = getGunId(i);
//     if (curGun == k) { glColor4f(1,1,1,1); }
     if (selGun == k) { glColor4f(1,1,1,1); }
     else if ( canSelectGun(k)==false) { glColor4f(0,0,0, 1); }
     else { glColor4f(0.5,0.5,0.5, 1); }
     myFont.writeStr(sleft+i*24+160, 16, makeStr("%d",i), 16);
   }//nexti
   */

   /*
float ax,ay;
 ax = sleft+16; ay = 240; //480-16;
 glColor4f(0,0,0, 1);
   if (wItem.gunShotgun==true) { glColor4f(1,1,1,1); }
   myFont.writeStr(ax,ay, makeStr("Shells: %d", wItem.ammoShell), 16); ay-=16;

 glColor4f(0,0,0, 1);
   if (wItem.gunMach==true) { glColor4f(1,1,1,1); }
   myFont.writeStr(ax,ay, makeStr("Bull: %d", wItem.ammoBull), 16); ay-=16;

 glColor4f(0,0,0, 1);
   if (wItem.gunRocket==true) { glColor4f(1,1,1,1); }
   myFont.writeStr(ax,ay, makeStr("Rocket: %d", wItem.ammoRocket), 16); ay-=16;

 glColor4f(0,0,0, 1);
  if (wItem.gunGrenade==true) { glColor4f(1,1,1,1); }
   myFont.writeStr(ax,ay, makeStr("Grenade: %d [%d]", wItem.ammoGrenade, wItem.grenadeMode), 16); ay-=16;

*/
 {
  float hp; float armor;
  xActor * a;
  a = getAct(playerId);
  hp = 0.0f; armor = 0.0f;
  if (a!=0){ hp = a->hp; armor = a->armor; }

   myFont.writeStr(sleft+16,16+32, makeStr("health: %d",int(hp)), 16);

   myFont.writeStr(sleft+16+160,16+32, makeStr("armor: %d",int(armor)), 16);

   myFont.writeStr(sleft+16,89, makeStr("Mapname: %s   ",mapName.c_str()) );
 }

 
//  myFont.writeStr(sleft+16,300, makeStr("invis: %d",int(wItem.powerInvis)), 16);


}//debughud