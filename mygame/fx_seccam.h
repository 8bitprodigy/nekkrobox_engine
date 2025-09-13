

#pragma once

//securit camera explosion 

void secCamExplo(gamex::xVec3f p)
{
  xChunk * xc; int i;
  float ms;

  ms = 25.0f; //ms = 12.0f;
  
  xc = addGlobChunkExplo(p.x,p.y,p.z);

      for (i=0;i<16;i+=1)
      {
        xc  = addGlobChunkSpark(p.x,p.y,p.z);
        xc->vel.x = fxrand.getRand2() * ms;
        xc->vel.y = fxrand.getRand2() * ms;
        xc->vel.z = fxrand.getRand2() * ms;
        xc->fade = 0.01f;
        xc->grow = -0.15f;
        xc->pos.x += fxrand.getRand2() * 8.0f;
        xc->pos.y += fxrand.getRand2() * 8.0f;
        xc->pos.z += fxrand.getRand2() * 8.0f;
        xc->size = 3.0f + fxrand.getRand()*6.0f;
        xc->length = 8.0f + fxrand.getRand()*5.0f;

      }//nexti


  for (i=0;i<31;i+=1)
    {
      xc  = addGlobChunkSpark(p.x,p.y,p.z);
        xc->adot = -1.7f;
        xc->gy = -0.3f; 
        xc->spec = 0;
        xc->moveSpec = 1;
        xc->rad *= 0.5f;
        xc->size *= 0.5f;
        xc->dec = 0.99f;
        xc->vel.x = fxrand.getRand2()*17;
        xc->vel.z = fxrand.getRand2()*17;
        xc->vel.y = fxrand.getRand()*8+1;
        xc->vel *= 3.0f;
        xc->rgba[0] = 0.5f ;
        xc->rgba[1] = 0.5f ;
        xc->rgba[2] = 0.5f ;
        xc->hp = 500;
         xc->fade = 0.003f + fxrand.getRand()*0.009f; 
         //xc->fade = 0.01f;
     }//nexti
}//secexplo

