

#pragma once




void teleFx(gamex::xVec3f p)
{
  xChunk * xc;   float ms; int i;

  for (i=0;i<16;i+=1)
    {
      xc  = addGlobChunkSpark(p.x,p.y,p.z);
        xc->adot = -1.7f;
        xc->gy = -0.3f; 
        xc->spec = 0;
        xc->moveSpec = 1;
        xc->dec = 0.99f;
        xc->vel.x = fxrand.getRand2()*3;
        xc->vel.z = fxrand.getRand2()*3;
        xc->vel.y = fxrand.getRand()*3+1;
        xc->vel *= 3.0f;
        xc->hp = 500;
         xc->fade = 0.003f + fxrand.getRand()*0.009f; 
     }//nexti

}//telefx

