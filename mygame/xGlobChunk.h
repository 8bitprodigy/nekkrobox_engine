

#pragma once

//experiment -- solidly drawn chunks to be in a single drawcall

#include "fx/xChunk.h"

//todo -- replace solid with globchunk
//no longer needs seperate vechunk for world collision
// xVecChunk solidChunk(256); //bouncing particles
// int solidChunkSkin = 0;

 //todo -- confusing as there is already a class called globChunk
// xVecChunk globChunk(1024);
 xVecChunk globChunk(2048); //transparent particles
 int globChunkSkin = 0;

 xVecChunk addChunk(2048); //additive particles 


void resetGlobChunk(void);
void setGlobChunk(xSaveInfo * xs);
void updateGlobChunk(void);





void resetGlobChunk(void)
{
//  solidChunk.reset();
  globChunk.reset();
  addChunk.reset();

}//resetglobcunk



 void setGlobChunk(xSaveInfo * xs)
 {
  //xs->setVecChunk("gchunk_solidChunk", &solidChunk); 
  xs->setVecChunk("gchunk_globChunk", &globChunk); 
  xs->setVecChunk("gchunk_addChunk", &addChunk); 
 }//setglobchunk


 void updateGlobChunk(void)
 {
 
   //todo -- chunk bounce and collision to be part of chunk?
   //(then again all solids are expected to do it)
 // solidChunk.updateChunk(-2.0f, -0.3f);
  //solidChunk.updatePartAnim(0.0f);

  //todo -- calc gravity per chunk
   globChunk.updatePartAnim(0.0f);

   addChunk.updatePartAnim(0.0f);
 }//upglobchunk


 void renderAddChunk(void)
 {
   //todo -- for now uses the same texture as glob
   glColor4f(1,1,1,1);

   //todo -- update to use same rendering as sorted
    // these chunks dont need to be sorted
   //but that means having two rendering functions
   //because i refuse to believe inline function works
   // or that macros are a good idea for this 
   
   //rem -- color added in mesh 
    setSkin(globChunkSkin);
      //solidChunk.renderChunkSpark();
      addChunk.renderChunk();
}//renderglobchunk

   
 void renderGlobChunk(void)
 {
   if (globChunk.numFrame< 1.0f)
   {
    globChunk.loadFrame(getAnim("blood"));
    globChunkSkin = globChunk.skin;
   }//endif

   glColor4f(1,1,1,1);
    setSkin(globChunkSkin); 
   //  globChunk.renderChunk();
     globChunk.sortChunk();
     globChunk.drawSortedChunk();
 }//renderglobchunk

 void renderSolidChunk(void)
 {
   /*
   xSprite * xs;
   xs = getSpr("shell0");
   solidChunkSkin = xs->skin;
glColor4f(1,1,1,1);
   //rem -- color added in mesh 
    setSkin(solidChunkSkin);
      //solidChunk.renderChunkSpark();
      solidChunk.renderChunk();
      */
}//renderglobchunk

    







 extern xRand fxrand;


xChunk * addGlobChunkShell(float ax, float ay, float az)
{
  //todo -- clamp to surface
  xChunk * xc;
      xc = globChunk.addChunk();
        xc->pos.setValue(ax,ay,az);
        xc->curAnim = 5;
        xc->size = 16.0f;
//        xc->rad = 32.0f; // * 2.0f;
        xc->rad = 16.0f;
        xc->curFrame = fxrand.getRand()*10.0f;

        xc->ang = fxrand.getRand()*6.28f;

        xc->adot = -1.1f;
        xc->gy = -0.3f;
      //  xc->spec = 5;
        xc->moveSpec = 1;
        xc->dec = 0.99f;
        //xc->hp = 100 + fxrand.getRand()*100;

        xc->hp = 500;
        xc->fade = fxrand.getRand()*0.009f + 0.0025f;

        //xc->fade = 0.01f;

  return xc;
}//addglobshell

//scrap
//should have called it something else
xChunk * addCrunk(float ax, float ay, float az)
{
  xChunk * xc;
      xc = globChunk.addChunk();
        xc->pos.setValue(ax,ay,az);
        xc->curAnim = 4;
        xc->size = 32.0f;
        xc->rad = 16.0f;
        xc->curFrame = fxrand.getRand()*10.0f;

        xc->ang = fxrand.getRand()*6.28f;

        xc->adot = -1.3f; //1.1f;
        xc->gy = -0.3f;
        //xc->spec = 5;
         xc->moveSpec = 1;
     
       
        xc->hp = 300 + fxrand.getRand()*100;
       

        xc->rgba[0] = 0.7f;
        xc->rgba[1] = 0.75f;
        xc->rgba[2] = 1.0f;
   
  return xc;
}//addglobcrunk



xChunk * addShard(float ax, float ay, float az)
{
  xChunk * xc;
      xc = globChunk.addChunkSpr(getSpr("shard"));
        xc->pos.setValue(ax,ay,az);
        xc->size = 32.0f;
        xc->rad = 32.0f;
        xc->curFrame = fxrand.getRand()*10.0f;

        xc->ang = fxrand.getRand()*6.28f;

        xc->adot = -0.0f; //1.1f;
        xc->gy = -0.3f;
        //xc->spec = 5;
         xc->moveSpec = 1;
           xc->fade = fxrand.getRand()*0.003f + 0.001f;
         xc->spin = fxrand.getRand2()*0.04f;
         float s;
         s = 0.5f + fxrand.getRand()*0.5f;
         xc->size *= s;
         xc->rad *= s;


        xc->hp = 100 + fxrand.getRand()*100;

        xc->rgba[0] = 0.7f;
        xc->rgba[1] = 0.75f;
        xc->rgba[2] = 1.0f;
   
  return xc;
}//addglobshard



xChunk * addTriShard(float ax, float ay, float az)
{
  xChunk * xc;
      //xc = globChunk.addChunk();
      xc = globChunk.addChunkSpr(getSpr("glass"));

        xc->pos.setValue(ax,ay,az);
        xc->size = 32.0f;
        xc->rad = 32.0f;

        xc->spec = 13; //triangle

        float ms; ms = 64.0f;
        xc->vert[0].x = fxrand.getRand2() * ms;
        xc->vert[0].y = fxrand.getRand2() * ms;
        xc->vert[0].z = fxrand.getRand2() * ms;
        xc->vert[1].x = fxrand.getRand2() * ms;
        xc->vert[1].y = fxrand.getRand2() * ms;
        xc->vert[1].z = fxrand.getRand2() * ms;
        xc->vert[2].x = fxrand.getRand2() * ms;
        xc->vert[2].y = fxrand.getRand2() * ms;
        xc->vert[2].z = fxrand.getRand2() * ms;

        xc->alpha = 0.55f;
    
        xc->ang = fxrand.getRand()*6.28f;

        xc->adot = -1.5f; 
        xc->gy = -0.3f;
        //xc->spec = 5;
         xc->moveSpec = 1;
           xc->fade = fxrand.getRand()*0.005f + 0.005f;
         xc->spin = fxrand.getRand2()*0.04f;
         float s;
         s = 0.5f + fxrand.getRand()*0.5f;
         xc->size *= s;
         xc->rad *= s;


        xc->hp = 500;

        xc->rgba[0] = 1.0f;
        xc->rgba[1] = 1.0f;
        xc->rgba[2] = 1.0f;
        xc->rgba[3] = 1.0f;
   
  return xc;
}//addglobshard


xChunk * addGlobChunkFire(float ax, float ay, float az)
{
  xChunk * xc;
      xc = addChunk.addChunkSpr(getSpr("smoke0"));
        xc->pos.setValue(ax,ay,az);
        xc->vel.y = 0.1f;
        xc->ang = fxrand.getRand()*6.28f;
        xc->curAnim = 1;
        xc->fade = 0.01f;
        xc->size = 32.0f + fxrand.getRand()*32.0f;
        //xc->animSpeed += fxrand.getRand()*0.2f;
        xc->grow = 0.01f;
        xc->rgba[3] = 0.7f;
        xc->rgba[1] = 0.3f;
        xc->rgba[2] = 0.13f;
        xc->spin = fxrand.getRand()*0.05f;

        xc->animSpeed = 0.0f;
        xc->curFrame = fxrand.getRand() * 10.0f;

  return xc;
}//addglobsmoke

xChunk * addGlobChunkSpark(float ax, float ay, float az)
{
  xChunk * xc;
      xc = addChunk.addChunkSpr(getSpr("exspark"));
        xc->pos.setValue(ax,ay,az);
        xc->curAnim = -1;
        xc->spec = CSPEC_SPARK;
        xc->size = 16.0f;

  return xc;
}//addglobexspark


xChunk * addGlobChunkCustomSpark(std::string str, float ax, float ay, float az)
{
  xChunk * xc;
      xc = addChunk.addChunkSpr(getSpr(str));
        xc->pos.setValue(ax,ay,az);
        xc->curAnim = -1;
        xc->size = 16.0f;

  return xc;
}//addglobexspark

xChunk * addGlobChunkCustom(std::string str, float ax, float ay, float az)
{
  xChunk * xc;
      xc = globChunk.addChunkSpr(getSpr(str));
        xc->pos.setValue(ax,ay,az);
        xc->curAnim = -1;
        xc->size = 16.0f;

  return xc;
}//addglobcustom



xChunk * addGlobChunkBeam(std::string str, float ax, float ay, float az, float bx, float by, float bz)
{
  xChunk * xc;
      xc = addChunk.addChunkSpr(getSpr(str));
      //xc = globChunk.addChunkSpr(getSpr(str));
        xc->pos.setValue(ax,ay,az);
        xc->vel.setValue(bx,by,bz);
        xc->curAnim = -1;
        xc->size = 16.0f;
        xc->spec = 7;
        xc->hp = 1.0f;

  return xc;
}//addglobexspark


//bigsplash
xChunk * addGlobChunkSplash3(float ax, float ay, float az)
{
  xChunk * xc;
      xc = globChunk.addChunkSpr(getSpr("splash3"));
        xc->pos.setValue(ax,ay,az);
         xc->grow = -0.003f;
         xc->fade = 0.01f;
         xc->gy = -0.2f;
         xc->spec = 4;
         xc->fally = ay; 
         xc->size = 32.0f + fxrand.getRand()*64.0f;
         xc->hp = 200.0f;
        
         xc->vel.x = fxrand.getRand2()*1.8f;
         xc->vel.y = fxrand.getRand()*8.0f +1.5f;
         xc->vel.z = fxrand.getRand2()*1.8f;

  return xc;
}//addglobsplash3


xChunk * addGlobChunkBubble(float ax, float ay, float az)
{
  xChunk * xc;
      xc = globChunk.addChunkSpr(getSpr("bubble"));
        xc->pos.setValue(ax,ay,az);
        xc->curAnim = -1;
        xc->size = 12.0f + fxrand.getRand() * 12.0f;
        xc->grow = -0.03f;
        xc->fade = 0.01f;
     

  return xc;
}//addglobbubble



xChunk * addGlobChunkSplash(float ax, float ay, float az)
{
  xChunk * xc;
      xc = globChunk.addChunkSpr(getSpr("splash"));
        xc->pos.setValue(ax,ay,az);
         xc->grow= -0.003f;
         xc->fade = 0.01f;
         xc->gy = -0.2f;
         xc->spec = 4;
         xc->fally = ay; 
         xc->size = 8.0f;
         xc->hp = 200.0f;
  return xc;
}//addglobsplash



xChunk * addGlobChunkWater(float ax, float ay, float az)
{
  xChunk * xc;
//      xc = globChunk.addChunkSpr(getSpr("ripple3"));
      xc = globChunk.addChunkSpr(getSpr("splash3"));
        xc->pos.setValue(ax,ay,az);
         xc->grow= 0.11f + fxrand.getRand()*0.15f;
         xc->fade = 0.025f;
         xc->rgba[3] = 1.5f;
         xc->spec = 3;
         xc->vel.x = fxrand.getRand2();
         xc->vel.z = fxrand.getRand2();
         xc->ang = fxrand.getRand()*6.28f;
         xc->size = 48.0f + fxrand.getRand()*48.0f;
         xc->hp = 200.0f;
         xc->alpha = 0.45f;

         xc->rgba[0] = 0.71f;
         xc->rgba[1] = 0.71f;
         xc->rgba[2] = 0.95f;

  return xc;
}//addglobsplash






xChunk * addGlobChunkSmoke(float ax, float ay, float az)
{
  xChunk * xc;
      xc = globChunk.addChunkSpr(getSpr("smoke0"));
        xc->pos.setValue(ax,ay,az);
        xc->vel.y = 0.1f;
        xc->ang = fxrand.getRand()*6.28f;
        xc->curAnim = 1;
        xc->fade = 0.01f;
        xc->size = 32.0f + fxrand.getRand()*32.0f;
        //xc->animSpeed += fxrand.getRand()*0.2f;
        xc->grow = 0.01f;
        xc->rgba[3] = 0.7f;

        xc->spec = 100;

        xc->animSpeed = 0.0f;
        xc->curFrame = fxrand.getRand() * 10.0f;

  return xc;
}//addglobsmoke


xChunk * addGlobChunkSmokeAdd(float ax, float ay, float az)
{
  xChunk * xc;
      xc = addChunk.addChunkSpr(getSpr("smoke0"));
        xc->pos.setValue(ax,ay,az);
        xc->vel.y = 0.1f;
        xc->ang = fxrand.getRand()*6.28f;
        xc->curAnim = 1;
        xc->fade = 0.01f;
        xc->size = 32.0f + fxrand.getRand()*32.0f;
        //xc->animSpeed += fxrand.getRand()*0.2f;
        xc->grow = 0.01f;
        xc->rgba[3] = 0.7f;

        xc->animSpeed = 0.0f;
        xc->curFrame = fxrand.getRand() * 10.0f;

  return xc;
}//addglobsmokeadd



xChunk * addGlobChunkExplo(float ax, float ay, float az)
{
  xChunk * xc;
      xc = addChunk.addChunkSpr(getSpr("explo0"));
        xc->pos.setValue(ax,ay,az);
        xc->curAnim = 2;
        xc->fade = 0.01f;
        xc->size = 80.0f;   
        xc->vel.y = 1.0f;
        xc->grow = 0.02f;
        xc->animSpeed = 0.21f;
        xc->hp = 300.0f;

  return xc;
}//addglobsmoke


xChunk * addGlobChunkAnimBlood(float ax, float ay, float az)
{
  xChunk * a;
    a = globChunk.addChunk();
    //xc = testChunk.addChunkSpr(getSpr("blood5"));
      a->pos.x = ax;
      a->pos.y = ay;
      a->pos.z = az;
      a->curAnim = 3;


       a->fade = 0.003f;
       a->ang = fxrand.getRand()*6.28f;
       //a->size = 15.0f + fxrand.getRand()*15.0f;  
       a->size = 3.0f + fxrand.getRand()*13.0f;  
       a->size *= 2.0f;
       //a->size *= scale;
       a->rad = 12; 
       a->grow = -0.01f;
       a->hp = 300.0f;
       a->curFrame = 0.0f;
       a->animSpeed = 0.05f + fxrand.getRand() * 0.1f;

    return a;
}//addglobchunkanimblood


xChunk * addGlobChunkBlood(float ax, float ay, float az)
{
  xChunk * a;
//    a = globChunk.addChunk();
    a = globChunk.addChunkSpr(getSpr("dropfx"));
   // a = globChunk.addChunkSpr(getSpr("dotfx"));
    //xc = testChunk.addChunkSpr(getSpr("blood5"));
      a->pos.x = ax;
      a->pos.y = ay;
      a->pos.z = az;
    //  a->curAnim = 3;


       a->fade = 0.03f;
       a->ang = fxrand.getRand()*6.28f;
       //a->size = 15.0f + fxrand.getRand()*15.0f;  
       a->size = 5.0f + fxrand.getRand()*7.0f;  
       //a->size *= 2.0f;
       //a->size *= scale;
       a->rad = 12; 
      // a->grow = -0.15f;
       a->hp = 300.0f;
       //a->curFrame = 0.0f;
       //a->animSpeed = 0.05f + fxrand.getRand() * 0.1f;

    return a;
}//addglobchunkblood



