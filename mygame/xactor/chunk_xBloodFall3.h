

#pragma once


//same as bloodfall but bounces 

class xBloodFall3 : public xActor
{
public:
  xBloodFall3(void);
  void update(void);

 void onPush(float ax, float ay, float az);
};//xBloodFall3

REG_ACT_FOR_LOAD(xBloodFall3)

xBloodFall3::xBloodFall3(void)
{ 
 // visible = false;
  
  hp = 1.0f; crad=64.0f;
  hp = 3.0f;
   na = 1.0f;
   visible = false;
//   gy = 0.3f;
//   gy = 0.5f;
   gy = 0.38f;
  // drawPass = 2;
  // vecChunk.init(128);
}//ctor

void 
xBloodFall3::onPush(float ax, float ay, float az)
{
  cx = ax; 
  cy = ay; 
  cz = az;

 // printf("bloodfall onpush %d %d %0.2f %0.2f %0.2f \n",gt,id,ax,ay,az);
}//onpush


void 
xBloodFall3::update(void)
{

  bool inWater;
   inWater = isWaterAt(cx,cy,cz);
   

   hp -= 0.01f;  if (hp < 0.0f) {dead=true; return;}


  float ms;
  ms = inWater ? 0.91f : 0.99f;
    vx*=ms;
    vy*=ms;
    vz*=ms;
//    vy -= 0.15f;
    vy -= inWater ? 0.0f: gy;
    cx+=vx;cy+=vy;cz+=vz;

    xPart * p;
    xActor * a;

    //is it the particles make it slow..?


    if (ownerid> 0)
    { a = getAct(ownerid); 
      if (a==0){ ownerid =- 1; return;}
      cx = a->cx; cy=a->cy; cz=a->cz;
    }
    else 
    {
      wallhit = 0;
      a = gibMove(this, crad, -1);
      if (wallhit>0)
        {vx*=0.8f; vy*=0.8f; vz*=0.8f; }
    }

//need to be moved by boxmover
    pos.setValue(cx,cy,cz);
    putInGrid(); 


    /*
  {
  xChunk * a;
    a = addGlobChunkAnimBlood(cx,cy,cz);
    a->pos.setValue(cx,cy,cz);
    a->vel.setValue(fxrand.getRand2(), fxrand.getRand2(), fxrand.getRand2() );
     a->rgba[0]=rgba[0];
     a->rgba[1]=rgba[1];
     a->rgba[2]=rgba[2];
     a->fade = 0.0f;
     a->rgba[3] = rgba[3]; //1.0f; //looks better non transparent
     a->gy = -0.05f;

     a->ang = fxrand.getRand()*6.28f;
     a->size = 3.0f + fxrand.getRand()*13.0f;  
     a->size *= 2.0f;
       a->size *= scale;
     a->rad = 12; //24; //12;
     a->grow = -0.01f;
     a->hp = 300.0f;
     a->curFrame = 0.0f;
     a->animSpeed = 0.24f + fxrand.getRand() * 0.3f;

     lineTestLmapRgb(cx,cy,cz,  cx, cy-2048, cz, this->rgbax);
     a->rgba[0] *= rgbax[0];
     a->rgba[1] *= rgbax[1];
     a->rgba[2] *= rgbax[2];

  }
*/
  xChunk * xc;
     xc  = addGlobChunkShell(pos.x,pos.y,pos.z);
        xc->vel.x = fxrand.getRand2()*5;
        xc->vel.z = fxrand.getRand2()*5;
        xc->vel.y = fxrand.getRand();
        xc->curAnim = 3;
        getLmapRgba(xc->pos, xc->rgba);
        xc->rgba[0]*=rgba[0];
        xc->rgba[1]*=rgba[1];
        xc->rgba[2]*=rgba[2];

        xc->rgba[3] = rgba[3];

        xc->curFrame = fxrand.getRand()*3;
        xc->animSpeed =0.0f;
        //xc->fade = 0.01f;
        xc->hp = 500;
        xc->grow = -0.05f;
        xc->fade = 0.005f + fxrand.getRand()*0.03f;
        xc->size = 9.0f + fxrand.getRand()*25.0f ;
//        xc->size *= fxrand.getRand()+1.0f;
        xc->rad = xc->size*0.5f;

    
}//update


