

#pragma once


void  grenadeTrailFxAdv(gamex::xVec3f p, gamex::xVec3f rgb, float r)
{
 xChunk * xc;
   xc = addGlobChunkCustomSpark("exspark", p.x,p.y,p.z);
   xc->size = r;
   xc->grow = -0.5f;
   xc->fade = 0.013f;
   xc->vel = 0.0f;
   xc->rgba[0] = rgb.x;
   xc->rgba[1] = rgb.y;
   xc->rgba[2] = rgb.z;
   xc->rgba[3] = 0.35f;
   xc->alpha = 0.25f;

}//grenadetrailadv


void  grenadeTrailFx(gamex::xVec3f p)
{
  grenadeTrailFxAdv(p, gamex::xVec3f(0.95,0.25,0.25), 32.0f);

}//grenadetrail

void rocketTrailFx(gamex::xVec3f p)
{

 xChunk * xc;
   xc = addGlobChunkExplo(p.x,p.y,p.z);
   xc->size = 16.0f;
   xc->ang = fxrand.getRand()*6.28f;
   xc->grow = -0.5f;
   xc->fade = 0.01f;
   xc->vel = 0.0f;
   xc->rgba[3] = 0.35f;
   xc->vel.x = fxrand.getRand2()*0.35f;
   xc->vel.y = fxrand.getRand2()*0.35f;
   xc->vel.z = fxrand.getRand2()*0.35f;
   xc->animSpeed = 0.5f;

}//trailfx


void rocketExploFx(gamex::xVec3f p, gamex::xVec3f norm)
{
 xActor * a;
  int i;
  float ms;
  xChunk * xc;
 // gamex::xVec3f n;
 // n.setValue(mx,my,mz);


     for (i=0;i<9;i+=1)
      {
         xc = addGlobChunkExplo(p.x,p.y,p.z);
        //xc  = addGlobChunkCustomSpark("spark", cx,cy,cz);
        ms = 3.0f;
        xc->vel.x = norm.x+fxrand.getRand2() * ms;
        xc->vel.y = norm.y+fxrand.getRand2() * ms;
        xc->vel.z = norm.z+fxrand.getRand2() * ms;
        xc->pos += norm*32.0f;
        xc->pos += xc->vel * 32.0f;
        xc->pos.x += fxrand.getRand2() * 8.0f;
        xc->pos.y += fxrand.getRand2() * 8.0f;
        xc->pos.z += fxrand.getRand2() * 8.0f;
        xc->size = 64.0f + fxrand.getRand()*64.0f;
       // xc->length = 13.0f + fxrand.getRand()*8.0f;
        xc->ang = fxrand.getRand2()*6.28f;
        xc->rgba[3] = 0.5f + fxrand.getRand() * 0.25f;

       // xc->animSpeed = 1.0f;
        xc->animSpeed = 0.15 + fxrand.getRand()*0.5f;

        xc->dec = 1.0f;
        //xc->hp = 15.0f;

        //xc->moveSpec = 2;

      }//nexti



     for (i=0;i<11;i+=1)
      {
         xc = addGlobChunkSmoke(p.x,p.y,p.z);
        //xc  = addGlobChunkCustomSpark("spark", cx,cy,cz);
        ms = 1.0f;
        xc->vel.x = norm.x+fxrand.getRand2() * ms;
        xc->vel.y = norm.y+fxrand.getRand2() * ms;
        xc->vel.z = norm.z+fxrand.getRand2() * ms;
        xc->pos += norm*32.0f;
        xc->pos += xc->vel * 128.0f;
        xc->pos.x += fxrand.getRand2() * 8.0f;
        xc->pos.y += fxrand.getRand2() * 8.0f;
        xc->pos.z += fxrand.getRand2() * 8.0f;
        xc->vel.y += 0.5f;
        xc->size = 64.0f + fxrand.getRand()*64.0f;
       // xc->length = 13.0f + fxrand.getRand()*8.0f;
        xc->ang = fxrand.getRand2()*6.28f;
        xc->spin = fxrand.getRand2()*0.013f;
        xc->hp = 500;
        xc->grow = 1.0f;
        xc->fade = 0.005f + fxrand.getRand2()*0.0015f;
        xc->rgba[0] = 0.25f;
        xc->rgba[1] = 0.25f;
        xc->rgba[2] = 0.25f;

       // xc->rgba[3] = 1.05f;

        xc->dec = 1.0f;
        //xc->hp = 15.0f;

        //xc->moveSpec = 2;

      }//nexti


       for (i=0;i<19;i+=1)
      {
        xc  = addGlobChunkSpark(p.x,p.y,p.z);
       // xc = addGlobChunkCustomSpark("flame6",p.x,p.y,p.z);
        //xc->spec = 1;
        ms = 16.0f;
        xc->vel.x = norm.x+fxrand.getRand2() * ms;
        xc->vel.y = norm.y+fxrand.getRand2() * ms+8.0f;
        xc->vel.z = norm.z+fxrand.getRand2() * ms;
        xc->fade = 0.035f + fxrand.getRand()*0.025f;
        xc->grow = -0.5f;
        xc->pos += norm*32.0f;
        xc->pos.x += fxrand.getRand2() * 8.0f;
        xc->pos.y += fxrand.getRand2() * 8.0f;
        xc->pos.z += fxrand.getRand2() * 8.0f;
        xc->pos += xc->vel*5.0f;
        xc->size = 3.0f + fxrand.getRand()*2.0f;
        xc->length = 5.0f + fxrand.getRand()*3.0f;

        xc->adot = -1.65f;
    
        xc->spec = 1;

        xc->rgba[3] = fxrand.getRand() * 0.5f + 0.5f;

        xc->dec = 1.0f;
        //xc->spec = 2;
        xc->moveSpec = 2;
        xc->fade = 0.008f + fxrand.getRand2()*0.005f;
        xc->grow = 0.0f;
        xc->gy = -0.5f;
        xc->gy = -0.3f;

      }//nexti

     /*
      for (i=0;i<31;i+=1)
      {
        xc  = addGlobChunkSpark(cx,cy,cz);
        //xc = addGlobChunkCustomSpark("ftestfx",cx,cy,cz);
        //xc->spec = 1;
        ms = 32.0f;
        xc->vel.x = mx+fxrand.getRand2() * ms;
        xc->vel.y = my+fxrand.getRand2() * ms+8.0f;
        xc->vel.z = mz+fxrand.getRand2() * ms;
        xc->fade = 0.05f;
        xc->grow = -0.5f;
        xc->pos += n*32.0f;
        xc->pos.x += fxrand.getRand2() * 8.0f;
        xc->pos.y += fxrand.getRand2() * 8.0f;
        xc->pos.z += fxrand.getRand2() * 8.0f;
        xc->size = 6.0f + fxrand.getRand()*8.0f;
        xc->length = 13.0f + fxrand.getRand()*8.0f;

        xc->dec = 1.0f;
        xc->spec = 2;
        xc->moveSpec = 2;
        xc->fade = 0.008f;
        xc->grow = 0.0f;
        xc->gy = -0.5f;
        xc->gy = -0.3f;

      }//nexti
      */


      //works ok but looks stupid

xActor * b;
  for (i=0;i<7;i+=1)
  {
    a = new xSmokeFall();
    a->wstr ="scrap";
     a->cx=p.x;
     a->cy=p.y;
     a->cz=p.z;
     a->cx+=norm.x*8.0f;
     a->cy+=norm.y*8.0f;
     a->cz+=norm.z*8.0f;
     a->gy = 0.08;
     a->vy= mrand.getRand()*7;
     a->vx = mrand.getRand2()*13;
     a->vz = mrand.getRand2()*13;
     a->hp = 1.0f + mrand.getRand()*3.0f;
     a->hp *= 0.5f;
     a->ori.rotYaw(mrand.getRand()*6.28f);
     a->scale = 0.5f + mrand.getRand()*0.7f;
    addAct(a);
    int k;
    for (k=0;k<11;k+=1)
    { a->update(); if (a->dead){break;} }



    /*
    b = new xTrail();
     b->rgba[0] = 1.0f;
     b->rgba[1] = 1.0f;
     b->rgba[2] = 1.0f;
     b->ownerid = a->id;
    addAct(b);
    */
  }//nexti


 /*
  a = new xLongSparkChunk();
//  a = new xSparkChunk();
   a->cx=cx+mx*8;
   a->cy=cy+my*8; 
   a->cz=cz+mz*8;
   a->cmd = 32+32;
   a->vy=15;
   a->my=8;
   a->mx=23;
   a->mz=23;
   a->rgba[0] = 1.0f;
   a->rgba[1] = 0.93f;
   a->rgba[2] = 0.63f;
  //  a->drawPass = 0;
  addAct(a);

*/
/*
 xPart * p; int i;


float ms; 
ms =7;

  // for (i=0;i<8;i+=1)
//for (i=0;i<2;i+=1)
  {
   // p = wpart.addPartSpr(getSpr("spark"),cx,cy,cz,0,1,0);
    p = wpart.addPart(getAnim("explo"),cx,cy,cz,0,0,0);
      p->cx += mx*64;
      p->cy += my*64;
      p->cz += mz*64;
      p->vx = mx *0.1f;
      p->vy = my *0.1f;
      p->vz = mz *0.1f;
      p->vy+=1.5f;
      p->fade = 0.01f;
      p->scale = 2.1f;
      p->blend = 1;
      p->grow = 0.03f;
      p->rgba[3] = 1.5f;
      //p->rgba[0] += fxrand.getRand()*-0.3f;
     // p->rgba[1] += fxrand.getRand()*-0.3f;
     // p->rgba[2] += fxrand.getRand()*-0.3f;

    p->hp = 300;//+fxrand.getRand()*150;
  }//nexti

*/


}//explofx


