

#pragma once

//update camera quake fx
void updateQuake(void);

void updateWorld(void)
{

   int numUpdate = 1;
    if (bDebug && conMode == 0 && isKeyDown(KEY_U))
    { numUpdate = 8; }

    //draw new chunk particles in wireframe (as well)
    wireChunkDraw = ( bDebug && isKeyDown(KEY_G) ) ? 1 : 0;
              
   //updategame
 
      if ((bDebug && isKeyDown(KEY_I))==false)
      if ((menuMode == 0 || bDemo) && upGame == 1 && gameState == 0)
      {

        int n;
        for (n=0;n<numUpdate;n+=1)
        {
          if (gameOver >= 999) { gameState = -5; return; }

          if ( bDebug && getAct(playerId) == 0) {  oldCamUpdate(); }
           //demoplayback
            playFrame();

          if (gt==1) { /*initMiniMap(); */  startMus(mapBgm); }

       
          int watSpec = 0;
          if (gt>3 && isWaterAt3(camPos.x, camPos.y-4.5f, camPos.z, waterRgba, &watSpec)) 
          { 
            if (watSpec != 3) //no gravity zone
            {
             feedAmbName("underloop", 99991, camPos.x,camPos.y,camPos.z,0.5f, 1024.0f, 3);
             waterWarp = 1.0f; if (waterRgba[1] > 0.95f) { acidDraw = true; } 
            }//endif3
          }
          else { waterWarp -= 0.03f; if (waterWarp <0.0f){waterWarp =0.0f; }}
          waveSkin = WSKINSTART + ((gt/6)%16);
          noiseSkin = WNOISESTART + ((gt/4)%8);
 
          //waveSkin = WSKINSTART; //debug
          //updateHudGun();
                    
          
          //nah you can only add in update or render this way
          //oh well its clearer if its in render
          //but its better if added in update
          //e.q. a laserbeam is added with damage
          //there doesnt need to be two parts to do it

          holdKeyCheck();

          updateAnimSkin();

          frameStartAct(&vecAct); //boxmover update
           chunkList.reset(); 

          //wpart.update();
            updateGlobChunk();
            thinkAct(&vecAct, gt, 30);
            updateAct(&vecAct);
          frameEndAct(&vecAct); //player pos update

            handFireGun();
            handPlayerFocus();
            updateGameGun();
//            updatePowerUp();
            updateQuake();

            updateMsg();
            updateGameGlob();

           gt += 1;

          recFrame();
        }//nextn
      }//endif


   


}//updateworld



void updateQuake(void)
{
  if (quakeTime > 0)
  { quakeTime -= 1;
    quakePow += 0.1f; 
    if (quakePow > 1.0f){quakePow=1.0f;} 
  }
  else 
  { 
    quakePow -= 0.1f; 
    if (quakePow < 0.0f) {quakePow=0.0f;}
  }//endif
  camOri.rotYaw(mrand.getRand2() * quakePow * 0.03f);
  float t = 11.0f;
  //camPos.x += mrand.getRand2() * quakePow * t;
  camPos.y += mrand.getRand2() * quakePow * t;
  //camPos.z += mrand.getRand2() * quakePow * t;
  //printf("%d quaketime [%d ] [%0.2f] \n",gt, quakeTime, quakePow);
}//updatequake


