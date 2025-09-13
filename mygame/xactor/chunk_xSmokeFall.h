

#pragma once



class xSmokeFall : public xActor
{
public:
  xSmokeFall(void);
  void update(void);

};//xSmokeFall

REG_ACT_FOR_LOAD(xSmokeFall)

xSmokeFall::xSmokeFall(void)
{ 
 // visible = false;
  hp = 1.0f; crad=64.0f;
   na = 1.0f;
   visible = false;
   gy = 0.38f;

   rgba[0] = 1.0f;
   rgba[1] = 1.0f;
   rgba[2] = 1.0f;

}//ctor



void 
xSmokeFall::update(void)
{

  int zp;
  zp = getZoneSpecAt(cx,cy,cz);

  if (zp >= 0 && zp < 3) {    hp -= 0.01f;  }
   hp -= 0.01f;  if (hp < 0.0f) {dead=true; return;}

  float ms;
//   ms = (zp>=0 && zp < 3) ? 0.95f : 0.995f;
   ms = 0.995f;
    vx*=ms;
    vy*=ms;
    vz*=ms;
//    vy -= 0.15f;
   // vy -= inWater ? 0.0f: gy;
    vy -= zp == 3 ? 0.0f : gy;
    cx+=vx;cy+=vy;cz+=vz;
  //   if (hp<=0.0f){dead=true;return;}
    xPart * p;
    xActor * a;


    if (ownerid> 0)
    { a = getAct(ownerid); 
      if (a==0){ ownerid =- 1; return;}
      cx = a->cx; cy=a->cy; cz=a->cz;
    }
    else 
    {

      wallhit = 0;
      bounceMove(this, crad, -1);

      if (wallhit > 0)
      {
        ms=0.5f;
        vx*=ms;
        vy*=ms;
        vz*=ms;
      }//endif3

   }//endif

    if ((gt+id*7)%2!=0) { return; }

 xChunk * xc;
   xc = addGlobChunkExplo(cx+nx,cy+ny,cz+nz);
    // xc->size = 16.0f + fxrand.getRand() * 32.0f;
   xc->size = 8.0f;
   xc->grow = 0.5f;
     xc->ang = fxrand.getRand()*6.28f;
    // xc->grow = -0.5f;
     xc->fade = 0.01f;
    // xc->rgba[3] = 2.0f;
     xc->vel = 0.0f;
   //  xc->rgba[3] = 0.35f;
   
     xc->alpha = hp > 1.0f ? 1.0f : hp;

     xc->vel.setValue(vx,vy,vz);
     xc->vel *= 0.5f;
       xc->vel.x += fxrand.getRand2()*0.75f;
       xc->vel.y += fxrand.getRand2()*0.75f;
       xc->vel.z += fxrand.getRand2()*0.75f;
     xc->animSpeed = 0.5f;

     xc->vel.y += 0.3f;

 /*
    if ((gt+id)%5==0)
    {
      xChunk * xc;
      xc = addGlobChunkSmoke(cx,cy,cz);
    }
    */

}//update


