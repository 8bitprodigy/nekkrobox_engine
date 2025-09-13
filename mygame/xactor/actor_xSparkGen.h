

#pragma once




class xSparkGen : public xActor
{
public:
public:
  xSparkGen(void);
  void init(void);
  void think(void);

};//xSparkGen

REG_ACT_FOR_LOAD(xSparkGen)



xSparkGen::xSparkGen(void)
{

  
}//ctor


void
xSparkGen::init(void)
 {

 
   pos.setValue(cx,cy,cz);


 }//init


void xSparkGen::think(void)
{
    if (isVisible(cx,cy,cz, yrad)==false) { return; }

    reload += mrand.getRand() * 3;
    if (reload < 13) { return; }

     reload = 0;

    xChunk * xc;
    int i;
    float ms;
    gamex::xQuat q;

    ms = 3.0f;
    

     for (i=0;i<19;i+=1)
      {
       xc  = addGlobChunkSpark(cx,cy,cz);

       q = ori;
        q.rotPitch(fxrand.getRand2()*1.5f);
        q.rotYaw(fxrand.getRand2()*1.5f);
 
        xc->vel = q.getFront() * (3.0f + fxrand.getRand()*5.0f);

        xc->vel.x += fxrand.getRand2() * ms;
        xc->vel.y += fxrand.getRand2() * ms;
        xc->vel.z += fxrand.getRand2() * ms;
  
        xc->fade = 0.015f + fxrand.getRand() * 0.035f;

        xc->size = 3.0f + fxrand.getRand()*2.0f;
        xc->length = 5.0f + fxrand.getRand()*3.0f;

        xc->spec = 1;

        xc->adot = 2.0f;

        //xc->moveSpec = 2;
 
        xc->gy = -0.20f;

      }//nexti
  
}//think 




