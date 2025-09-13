

#pragma once



void makeCrunk(xActor * aptr, gamex::xVec3f p)
{
  xChunk * xc;   float ms; int i;


      ms = 3;

      int num;
      num = fxrand.getRand() * 3;

      for (i=0;i<num;i+=1)
      {
        xc = addCrunk(p.x,p.y,p.z);
        xc->vel.x = fxrand.getRand2()*ms;
        xc->vel.z = fxrand.getRand2()*ms;
        xc->vel.y = fxrand.getRand()*+7+3;

        xc->size = 10.0f + fxrand.getRand()*8;
        xc->rad = xc->size * 0.5f;

        xc->fade = 0.01f + fxrand.getRand()*0.01f;

        xc->rgba[0] = 0.30f;
        xc->rgba[1] = 0.30f;
        xc->rgba[2] = 0.30f;

      }//nexti
}//makecrunk