

#pragma once


//so using chunk improves a lot
//but i dont know why
//as particles are put together anyway
//in the rendering step


class xBloodFall : public xActor
{
public:
  xBloodFall(void);
  void update(void);

 void onPush(float ax, float ay, float az);
};//xbloodfall

REG_ACT_FOR_LOAD(xBloodFall)

xBloodFall::xBloodFall(void)
{ 
 // visible = false;
  
  hp = 1.0f; crad=64.0f;
   na = 1.0f;
   visible = false;
//   gy = 0.3f;
//   gy = 0.5f;
   gy = 0.38f;
  // drawPass = 2;
  // vecChunk.init(128);
}//ctor

void 
xBloodFall::onPush(float ax, float ay, float az)
{
  cx = ax; 
  cy = ay; 
  cz = az;

 // printf("bloodfall onpush %d %d %0.2f %0.2f %0.2f \n",gt,id,ax,ay,az);
}//onpush


void 
xBloodFall::update(void)
{

  bool inWater;
   inWater = isWaterAt(cx,cy,cz);
   
//  printf("%d %d numchunk %d \n",gt,id, vecChunk.numChunk);
//  vecChunk.updatePart(-0.1f);
//   vecChunk.updatePartAnim(inWater ? 0.0f : -0.1f);

   hp -= 0.01f;  if (hp < 0.0f) {dead=true; return;}
 // if (hp < 0.0f)
 // { if (vecChunk.numChunk<=0.0f){ dead=true;}   return; } 


  float ms;
  ms = 0.99f;
    vx*=ms;
    vy*=ms;
    vz*=ms;
    vy -= gy;
    if (inWater){ vy*=0.91f; }
//    vy -= 0.15f;
//    vy -= inWater ? 0.0f: gy;
    cx+=vx;cy+=vy;cz+=vz;


  //   if (hp<=0.0f){dead=true;return;}
    xPart * p;
    xActor * a;

    //is it the particles make it slow..?
    //seems so 
    // but is it because their number
    // or the fillrate 
    // or both .. ?
      // try making blood particles with the new
      // chunk based particles instead?
   
//    return;

    if (ownerid> 0)
    { a = getAct(ownerid); 
      if (a==0){ ownerid =- 1; return;}
      cx = a->cx; cy=a->cy; cz=a->cz;
    }
    else 
    {
     a = gibMove(this, crad, 20);
  

      if (a!=0) //splat on wall
      { 
       
        a->rgba[0] = rgba[0]*0.85; 
        a->rgba[1] =rgba[1]*0.85;
        a->rgba[2] =rgba[2]*0.85;
        a->rgba[3] = mrand.getRand()*0.5f + 0.5f;
        hp = -1.0f;
   

          return;
      }//endif3

   }//endif

//need to be moved by boxmover
    pos.setValue(cx,cy,cz);
    putInGrid(); 

  {
  xChunk * a;
    //a = vecChunk.addChunk();
//    a= bloodChunk.addChunk(); //globchunk
//    a = globChunk.addChunk(); 
  //  a = addGlobChunkBlood(cx,cy,cz);
    a = addGlobChunkAnimBlood(cx,cy,cz);
    a->pos.setValue(cx,cy,cz);
    a->vel.setValue(fxrand.getRand2(), fxrand.getRand2(), fxrand.getRand2() );
     a->rgba[0]=rgba[0];
     a->rgba[1]=rgba[1];
     a->rgba[2]=rgba[2];
//     a->rgba[3] = ((hp>0.8f?0.8f:hp)+0.1f) * 0.45f;      //0.7
  //   a->fade = 0.003f;
    
     a->fade = 0.0f;
     a->rgba[3] = rgba[3]; //1.0f; //looks better non transparent
     a->gy = -0.05f;

     a->ang = fxrand.getRand()*6.28f;
     //a->size = 15.0f + fxrand.getRand()*15.0f;  
     a->size = 3.0f + fxrand.getRand()*13.0f;  
     a->size *= 2.0f;
       a->size *= scale;
     a->rad = 12; //24; //12;
     a->grow = -0.01f;
     a->hp = 300.0f;
     a->curFrame = 0.0f;
     //a->animSpeed = 0.1f;
     //a->animSpeed = 0.05f + fxrand.getRand() * 0.1f;
     a->animSpeed = 0.24f + fxrand.getRand() * 0.3f;
     //a->fade = 0.01f;

     if (inWater)
     {
        a->alpha = 0.25f;
        a->grow = -0.1f;
        a->size *= 2.0f;
        a->fade = 0.01f;
        a->animSpeed = 0.0f;
        a->curFrame += fxrand.getRand()*5.0f;
     }

     lineTestLmapRgb(cx,cy,cz,  cx, cy-2048, cz, this->rgbax);
     a->rgba[0] *= rgbax[0];
     a->rgba[1] *= rgbax[1];
     a->rgba[2] *= rgbax[2];

  }


    
}//update


