

#pragma once



void addBubble(float ax, float ay, float az)
{
  xChunk * xc;
  
  xc = addGlobChunkBubble(ax,ay,az);
  xc->vel.x = fxrand.getRand2();
  xc->vel.z = fxrand.getRand2();
  xc->vel.y = 0.5f;
  xc->spec = CSPEC_BUBBLE;

}//addbubble


void feetSplashFx(float ax, float ay, float az)
{
  xPart * p; int i;
  xChunk * xc;
  float alpha;
  alpha = 0.25f;

  if (getMag3(ax-camPos.x, ay-camPos.y,az-camPos.z)<64.0f)
  { return; }
  
   for (i=0;i<13;i+=1)
    {
      xc = addGlobChunkSplash(ax,ay,az);
      xc->vel.x = fxrand.getRand2()*3;
      xc->vel.y = fxrand.getRand()*3;
      xc->vel.z = fxrand.getRand2()*3;
      xc->alpha = alpha;
      xc->spin = fxrand.getRand()*0.2f;
      xc->size += fxrand.getRand2()*3.0f + 3;
      xc->vel *= 1.3f;

    }//nexti

}//waterfx




void bigSplashFx(float ax, float ay, float az)
{
  xPart * p; int i;
  xChunk * xc;
  float alpha;
  alpha = 0.25f;

  if (getMag3(ax-camPos.x, ay-camPos.y,az-camPos.z)<64.0f)
  { return; }
  
   for (i=0;i<31;i+=1)
    {
      xc = addGlobChunkSplash(ax,ay,az);
      xc->vel.x = fxrand.getRand2()*3;
      xc->vel.y = fxrand.getRand()*8;
      xc->vel.z = fxrand.getRand2()*3;
      xc->alpha = alpha;
      xc->spin = fxrand.getRand()*0.2f;
      xc->size += fxrand.getRand2()*3.0f + 3;
      xc->vel *= 1.3f;

    }//nexti

}//waterfx



//bullet water splash
void waterFx(float ax, float ay, float az)
{
  xPart * p; int i;
  xChunk * xc;
  float alpha;
  alpha = 0.25f;

  if (getMag3(ax-camPos.x, ay-camPos.y,az-camPos.z)<64.0f)
  { return; }
  

   for (i=0;i<7;i+=1)
    {
      xc = addGlobChunkSplash(ax,ay,az);
      xc->vel.x = fxrand.getRand2();
      xc->vel.y = fxrand.getRand()*5+2;
      xc->vel.z = fxrand.getRand2();
      xc->alpha = alpha;
      xc->spin = fxrand.getRand()*0.2f;
      xc->size += fxrand.getRand2()*8.0f;
      xc->vel *= 1.3f;

      /*
        p = wpart.addPartSpr(getSpr("splash"), ax,ay,az,
          fxrand.getRand2(), fxrand.getRand()*5+2, fxrand.getRand2(), 200.0f);
        p->grow= -0.003f;
        p->fade = 0.01f;
        p->scale = 0.3f + fxrand.getRand()*0.2f;
        p->scale *= 0.5f; 
        p->gy = -0.2f;
         p->spec = 4;
         p->fally = ay; //a->cy+a->yrad;
         */
    }//nexti

   /*
    p = wpart.addPartSpr(getSpr("splash"), ax,ay+3.0f,az,
          0, 0, 0, 32.0f +fxrand.getRand()*10.0f);
        p->grow= 0.03f;
        p->fade = 0.06f;
        p->spec = 1; //flat plane 
        p->scale = 1.0f + fxrand.getRand2()*0.2f;
         p->scale *= 0.5f; 
*/
}//waterfx

