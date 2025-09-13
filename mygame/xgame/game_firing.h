

#pragma once

#include "fire_shotgun.h"
#include "fire_rocket.h"
#include "fire_grenade.h"
#include "fire_revolver.h"


//only used during shooting, dont save
static float crossHairScale = 1.0f;


//internal to this header
void handZoom(void)
{


  //altfire modes .. some of them .. hacked in here 
        altZoom = 0;
        altZoom = 3;

        //-1 no zoom
        // 0 no zoom
        // 1 sniper zoom
        // 3 crosshair zoom
        // 7 night vision
/*
        if (curGun == machgunId) { altZoom = 7; }
        else if (curGun == blastergunId) { altZoom = 0; }
        else if (curGun == railgunId) { altZoom = 1; }
        else if (curGun == pipegunId) { altZoom = 0; }
        else if (curGun == grenadegunId) { altZoom = -1; }
        else if (curGun == rocketgunId) { altZoom = 3; }
        else if (curGun == 137) { altZoom = 0; }
        else if (curGun < 0) { altZoom = -1; }
    */    
        if (heldAct > -1) { altZoom = -1; }
        
        float softZoom = 0.5f;


      //  if ( altZoom == 1 && playerZoom > 0.1f && curGun == railgunId ) 
     //   { warpDraw = true; }   else { warpDraw = false; }

        if (keyAltFire && altZoom == 1 )
        { playerZoom +=0.05f; if (playerZoom > 1.0f) { playerZoom = 1.0f;} }
        else if (keyAltFire && altZoom == 3 )
        { playerZoom +=0.05f; if (playerZoom > softZoom) { playerZoom = softZoom; } }
        else if (keyAltFire && altZoom == 7 ) 
        {          
          playerZoom = 0.05f;      
          showGun = 0;   
          skinLight = 0;
          //skinLight = waveSkin;
          //skinLight = 26;
        }
        else if (keyAltFire == false && altZoom == 7 )
        {           
          playerZoom = 0.0f;
          skinLight = 16; //reset lightmap
        }
        else 
        {  playerZoom -=0.05f;
           if (playerZoom < 0.0f) { playerZoom = 0.0f;}
        }//endif

        //restore lightmap hack
        if (altZoom != 7) { skinLight = 16; } 
        nightView = skinLight != 16 ? 1 : 0;

  crossHairScale += (1.0f - crossHairScale) *0.1f;


}//handzoom


void reloadRevolver(void)
{
  gameSoundName("reload", 0.6f);

    hudUp = 1.0f;
    hudGunRoll = -6.28f;
    //todo -- add a better wait
    // useWait = 130;
    gunWait = 40;

  if (revChamb >= 6) { return; }
  if (revAmmo <= 0){ return; }

 

    //useWait = 60;
   // hudFirePitch = 1.0f;
    
    //no need for this im just lazy 
    int i;
    for (i=0;i<6;i+=1)
    { 
      if (revChamb>=6){break; }
      if (revAmmo <=0){break;}
      revAmmo -= 1; revChamb += 1;
    }//nexti

}//reloadrevolver



void handFireGun(void)
{

  //disabled for thirdperso return;

  xActor * m;
  m = getAct(playerId);
  if (m==0){return;}
  if (m->specType != ST_FPSMOVE) { return; }


  bool fireBullet;
  fireBullet = false;

  handZoom(); 

 // if (holdAltFire == 1 && grenadegunId) { wItem.grenadeMode = (wItem.grenadeMode == 1) ? 0 : 1; }

  if (keyAltFire && altZoom == 0) { fireBullet = true; }
  
  
  //player was defeated
  if (m->defeat) { playerZoom = 0.0f; return; }



  //hack for mapstart firing
  if (gt<10){ holdFire=3; holdReload =3; return;} 

  xActor * a;
  float ms;
  int i, k;

  gamex::xVec3f apos;
  gamex::xQuat aori;

  apos = m->pos;
  aori = m->ori;
  //todo -- apos need to be the smoothe walkpos
  //for now its hacked in with campos
  //apos = camPos;
  apos = m->getFirePos();

 
  handSelectGun();

/*
  //wait for shotgun reload before selecting
  if (selWait > 0) { selWait -= 1; }

  //need an extra variable to make selection smooth
   if (selGun != nextGun)
   if (selWait <= 0)
   if (gunWait <= 0)
   {
      k = selGun;
      printf("selgun %d curgun %d \n", selGun, curGun);
      if (k != curGun) { nextGun = k; gunWait = 33; playGunAnim("putaway"); } 
      else { nextGun = -1; gunWait = 33;  playGunAnim("putaway"); }
   }//endif


  if (holdKick == 1 && kickWait <= gt) { 
    holdKick=3;  
    handKick(m);
    if (focusId<=0){ playGunAnim("kickwait");  }
    return; 
  }//endif



  if (curGun != nextGun)
  { 
    gunWait -=1; 
    if (gunWait<=0) 
    { 
      nextGun=selGun;
      curGun = nextGun;
      selectHudGun(curGun); 
      playGunAnim("takeout"); 
      gunWait = 30; 
       //updateShelfIdx();
      if(gt>30) { hudGunTime = gt + 120; }
     return;
    } //endif3
  }//endif
 */


  if (m->reload > gt) { return; } //still firing

  nextGun = selGun;
  curGun = nextGun;

  if (gunWait > 0){ gunWait -=1; return;} //wait after selected


  if (runMode > 0) { return;}

  if (useWait > 0) { return;}

  //todo -- dont focus if zoomed in 
  if (focusId > 0) {return; }
  if (focusHold > 0) {return; }
  if (curGun < 0) { return; }

  if (keyFire) { fireBullet = true; }
  
  if (holdReload == 1)
  {
    holdReload = 3;
    reloadRevolver();
    return;
  }

  if (fireBullet == false) { return; }

/*
  //todo -- play empty gun sound
  if (hasGunAmmo(curGun) == false && (keyAltFire && altZoom > 0) )
  { 
    return; 
  }//endif

  if (hasGunAmmo(curGun) == false && (keyFire || (keyAltFire && altZoom == 0))  ) 
  { 
    nextBestGun(); 
    return; 
  }//endif
*/


  if (revChamb <= 0)
  {
    if (revAmmo <= 0) 
    {  
          gameSoundName("empty", 0.6f);
        hudFirePitch = -0.25f;     m->reload = gt + 25;
       return; 
    }
   
    reloadRevolver();

    return;
  }//endif

  revChamb -= 1;
    
  
  hudFirePitch = -0.50f;

    hudFront = -6;
    hudFireTime = gt + 6;
    m->reload = gt + 5;
    //lastAlert = gt + 30;  //alert enemies (checked in think needs at least 1 sec)

    //todo -- put these in all functions 
//    if (curGun != dualPistolgunId) { playGunAnim("fire"); }
    crossHairScale = 1.5f;

    
 //melee
 //dont alert enemies
 // if (curGun == pipegunId)    { gameFirePipe(m); return; }
   

    lastAlert = gt + 30;  //alert enemies (checked in think needs at least 1 sec)

    gameSoundName("revolver", 0.6f);


    //necrobox -- only 1 gun so far
    fireRevolver(m);
    return;


    if (curGun == 3) { fireGrenade(m); return; }
    if (curGun == 5) { fireRocket(m); return; }

    fireShotgun(m); 
    
    return; 

    /*
    xChunk * xc;
        xc = addGlobChunkExplo(m->cx,m->cy,m->cz);
         xc->size = 16.0f;
         xc->ang = fxrand.getRand()*6.28f;
         xc->grow = -0.5f;
         xc->fade = 0.01f;
         xc->vel = 0.0f;
         xc->rgba[3] = 0.35f;
         xc->vel = m->ori.getFront()*16;
         xc->animSpeed = 0.5f;
         m->reload = gt + 1;
         */

    /*
    if (curGun == shotgunId)        { gameFireShotgun(m); return; }
    if (curGun == 719)              { gameFireCrawTest(m); return; }
    if (curGun == railgunId)        { gameFireRailgun(m); return; }
    if (curGun == blastergunId)     { gameFireBlaster(m); return; }
    if (curGun == rocketgunId)      { gameFireRocket(m); return; }
    if (curGun == stickyId)         { gameFireSticky(m); return; }
    
    if (curGun == basegunId) { gameFireBaseGun(m); return; }

    if (curGun == 8) { gameFireGibTest(m); return; } 

    if (curGun == machgunId || curGun == pistolgunId || curGun == dualPistolgunId ) 
    { gameFireFastBull(m); return; }

    */
    

}//firebull












