

#pragma once



//gamex::xVec3f getBloodColor(void) { return gamex::xVec3f(0,1,0); }

//static gamex::xVec3f bloodCol(0,1,0); //full green doesnt look good on lightmap
//static gamex::xVec3f bloodCol(0.23,0.7,0.3);
//static gamex::xVec3f bloodCol(0.73,0.1,0.3); //syrup
/*
static gamex::xVec3f bloodCol(0.33,0.8f,0.15f); 
void setBloodColor(float * rgba)
{ 
  rgba[0] = bloodCol.x; 
  rgba[1] = bloodCol.y; 
  rgba[2] = bloodCol.z; 
  rgba[0] += mrand.getRand()*0.3f; //make it more yellow
}//setbloodcolor

void multBloodColor(float * rgba)
{ 
  rgba[0] *= bloodCol.x + mrand.getRand()*0.3f; 
  rgba[1] *= bloodCol.y; 
  rgba[2] *= bloodCol.z; 
  //rgba[0] += mrand.getRand()*0.3f; //make it more yellow
}//setbloodcolor
*/

//green
//static gamex::xVec3f bloodColor(0.33,0.8f,0.15f); 
//red
static gamex::xVec3f bloodColor(0.90f,0.15f,0.15f); 

//rgba[4] to ret
void getBloodColor(xActor * aptr, float * rgba)
{
  if (aptr == 0) 
  {
      rgba[0] = bloodColor.x;
      rgba[1] = bloodColor.y;
      rgba[2] = bloodColor.z;

    return; 
  }

  rgba[0] = bloodColor.x;
  rgba[1] = bloodColor.y;
  rgba[2] = bloodColor.z;

  /*
  //random blood
  rgba[0] = fxrand.getRand2();
  rgba[1] = fxrand.getRand2();
  rgba[2] = fxrand.getRand2();
  */

  //LAB "blood"
//  rgba[0] = 0.0f;
 // rgba[1] = 0.0f;
  //rgba[2] = 0.0f;

}//getbloodcolor


xChunk * smallBloodFx(gamex::xVec3f p)
{

 xChunk * xc; 
 xc  = addGlobChunkShell(p.x,p.y,p.z);

        setChunkSpr(xc, getSpr("blood"));
        xc->curAnim = -1;
        getBloodColor(0, xc->rgba); 
        xc->curFrame = 0;
        xc->animSpeed = 0.0f;
        xc->hp = 500;
         xc->fade = 0.01f + fxrand.getRand()*0.01f;
        xc->size = 6  +  fxrand.getRand()*7;
        xc->rad = xc->size*0.5f;

          xc->vel = 0.0f;
          xc->moveSpec = 0;
          xc->gy = 0.0f;

         // xc->grow = xc->fade * 25.0f;

    return xc;
}//smallblood



void smallBloodSplash(xActor * aptr, gamex::xVec3f p)
{

  xChunk * xc;   float ms; int i;


      ms = 7;

      for (i=0;i<5;i+=1)
      {
        xc  = addGlobChunkShell(p.x,p.y,p.z);
  //      xc->curAnim = 3;
        setChunkSpr(xc, getSpr("blood"));
        xc->curAnim = -1;
        
        xc->vel.x = fxrand.getRand2()*ms;
        xc->vel.z = fxrand.getRand2()*ms;
        xc->vel.y = fxrand.getRand()*ms;
        xc->gy = -0.085f;

       
        getBloodColor(aptr, xc->rgba); 

        xc->curFrame = fxrand.getRand()*8;
        xc->animSpeed =0.0f;

        xc->hp = 500;

         xc->fade = 0.01f + fxrand.getRand()*0.01f;
         xc->grow = xc->fade;
        xc->size = 8.0f  +  fxrand.getRand()*19.0f;
        xc->rad = xc->size*0.5f;


          xc->pos += xc->vel*3.0f;
     
          xc->moveSpec = 0;
          xc->size *= 2.5f;
          xc->grow = 0.5f;
          xc->spin = fxrand.getRand2() * 0.10f;

          xc->size *= 0.25f;
          xc->vel *= 0.25f;
          xc->gy *= 0.15f;
         // xc->fade *= 2.0f;
          //xc->gy =0.0f;

          if (i == 0)
          { xc->vel = 0.0f; xc->size *= 2.0f; }
   
      }//nexti

}//smallbloodsplash



void bloodSplash(xActor * aptr, gamex::xVec3f p)
{

  xChunk * xc;   float ms; int i;


      ms = 7;

      for (i=0;i<7;i+=1)
      {
        xc  = addGlobChunkShell(p.x,p.y,p.z);
  //      xc->curAnim = 3;
        setChunkSpr(xc, getSpr("blood"));
        xc->curAnim = -1;
        
        xc->vel.x = fxrand.getRand2()*ms;
        xc->vel.z = fxrand.getRand2()*ms;
        xc->vel.y = fxrand.getRand()*ms;
        xc->gy = -0.085f;

       
        getBloodColor(aptr, xc->rgba); 

        xc->curFrame = fxrand.getRand()*8;
        xc->animSpeed =0.0f;

        xc->hp = 500;

         xc->fade = 0.01f + fxrand.getRand()*0.01f;
         xc->grow = xc->fade;
        xc->size = 8.0f  +  fxrand.getRand()*19.0f;
        xc->rad = xc->size*0.5f;


          xc->pos += xc->vel*3.0f;
     
          xc->moveSpec = 0;
          xc->size *= 2.5f;
          xc->grow = 0.5f;
          xc->spin = fxrand.getRand2() * 0.10f;
         // xc->fade *= 2.0f;
          //xc->gy =0.0f;

          if (i == 0)
          { xc->vel = 0.0f; xc->size *= 2.0f; }
   
      }//nexti

}//bloodsplash


void makeBlood(xActor * aptr, gamex::xVec3f p)
{
  xChunk * xc;   float ms; int i;


      ms = 3;

      for (i=0;i<5;i+=1)
      {
        xc  = addGlobChunkShell(p.x,p.y,p.z);
  //      xc->curAnim = 3;
        setChunkSpr(xc, getSpr("blood"));
        xc->curAnim = -1;
        
        xc->vel.x = fxrand.getRand2()*ms;
        xc->vel.z = fxrand.getRand2()*ms;
        xc->vel.y = fxrand.getRand()*7;

        getBloodColor(aptr, xc->rgba); 

        xc->curFrame = fxrand.getRand()*8;
        xc->animSpeed =0.0f;

        xc->hp = 500;

         xc->fade = 0.01f + fxrand.getRand()*0.01f;
         xc->grow = xc->fade;
        xc->size = 5.0f  +  fxrand.getRand()*3.0f;
        xc->rad = xc->size*0.5f;

        if (i>3)
        {
          xc->vel.y = fxrand.getRand2()*ms;
          xc->pos += xc->vel*3.0f;
          xc->vel = 0.0f;
          xc->moveSpec = 0;
          xc->size *= 2.5f;
          xc->grow = 0.5f;
          xc->fade *= 2.0f;
          xc->gy =0.0f;
          break;
        }
      }//nexti
}//makeblood


/*
void bloodFx3(int id, float ax, float ay, float az, float vx, float vy, float vz)
{
  xPart * p;   int i; 
  xActor * m;
  float kx,ky,kz;
  m = getAct(id);
  if (m!=0)
  { kx=m->vx+m->punchx; ky=m->vy+m->punchy; kz=m->vz+m->punchz; }
  else {kx=0;ky=0;kz=0;}

  xChunk * xc;
  //xc = addGlobChunkBlood(ax,ay,az);
  xc = addGlobChunkAnimBlood(ax,ay,az);
    getLmapRgba(xc->pos, xc->rgba);
    multBloodColor(xc->rgba);
    xc->ang = fxrand.getRand()*6.28f;
    xc->animSpeed = 0.25f;
    xc->grow = 0.03f;


     if (mrand.getRand()<0.75f)
     {
        xActor * a;
        a = new xBloodFall();
         a->cx=ax;a->cy=ay;a->cz=az;
         a->vx = mrand.getRand2()*6+kx;
         a->vz = mrand.getRand2()*6+kz;
         a->vy = mrand.getRand()*8+1;  
        // a->ma = 1.8f;
         a->ma = 1.0f;
         a->scale = 0.5f;

         setBloodColor(a->rgba);
       //  a->rgba[0]=0.78f+mrand.getRand2()*0.3f;
       //  a->rgba[1]=0.13f;
       //  a->rgba[2]=0.13f;
         a->crad = 32.0f + mrand.getRand()*32.0f;

        addAct(a);
     }//endif

//  xChunk * xc;
      float ms;
      ms = 5;
      for (i=0;i<3;i+=1)
      {
        xc  = addGlobChunkShell(ax,ay,az);
        xc->vel.x = fxrand.getRand2()*ms;
        xc->vel.z = fxrand.getRand2()*ms;
        xc->vel.y = fxrand.getRand()*7;
        xc->curAnim = 3;
        getLmapRgba(xc->pos, xc->rgba);
        xc->rgba[0] *= 0.6f;
        xc->rgba[1] *= 1.0f;
        xc->rgba[2] *= 0.0f;
        xc->curFrame = fxrand.getRand()*8;
        xc->animSpeed =0.0f;
        //xc->fade = 0.01f;
        xc->hp = 500;
        xc->fade = 0.003f + fxrand.getRand()*0.01f;
        xc->size = 5  +  fxrand.getRand()*6;
        xc->rad = xc->size*0.5f;
      }//nexti
}//fleshhit


void bloodFx(float ax, float ay, float az)
{ bloodFx3(0, ax,ay,az,0.0f,0.0f,0.0f); }
*/
