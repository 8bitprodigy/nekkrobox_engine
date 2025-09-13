

#pragma once

//revolver bullet for necrobox


class xRevBull : public xBull
{
public:
  xRevBull(void);
  void update(void);
  void wallHitFx(void);
  void onKilled(void);

  void render(void);
};//fastbull

REG_ACT_FOR_LOAD(xRevBull)

void
xRevBull::wallHitFx(void)
{
  onKilled(); 

  if (matter == MATTER_FLESH) { return; }
  //todo -- special for glass anim?
  if (matter == MATTER_GLASS) { return; } 
  if (matter == MATTER_WORLD) { return; }
  if (matter == MATTER_LAVA) { return; }
  if (invHit) { return; } //invincibe got hit  
  if (inWater) { return; }

  if (fxrand.getRand()<0.55f)
  {
    xChunk * xc;  
    int i;


    for (i=0;i<3;i+=1)
    {
      xc  = addGlobChunkShell(cx+nx*3,cy+ny*3,cz+nz*3);
        xc->vel.x = fxrand.getRand2()*7;
        xc->vel.z = fxrand.getRand2()*7;
        xc->vel.y = fxrand.getRand()*8+1;
        xc->vel *= 1.5f;
     
        xc->curAnim = 4;
        xc->rgba[0] = 0.7f;
        xc->rgba[1] = 0.7f;
        xc->rgba[2] = 0.7f;
        //xc->boxId = partId;
        xc->hp = 500;
         xc->fade = 0.003f + fxrand.getRand()*0.009f; 
         //xc->fade = 0.01f;

        if (inWater)
        { 
          xc->dec = 0.95f; 
          xc->gy = -0.03f;
          xc->animSpeed = 0.0f;
          xc->fade = 0.01f;
        }
        if (moverHit==0){getLmapRgba(xc->pos, xc->rgba);}
    }///nexti
  }//endif

}//wallhitfx

xRevBull::xRevBull(void)
{ 
  decSkin = 52;
  na = 13.0f;  
  na = 12.0f;
  visible = true;
  //visible = false;

}//ctor




void 
xRevBull::render(void)
{
  //just not visible
/*
    xMdx4 * mesh;
  mesh = requestMesh("bullet");
  //printf("bullet skin %d \n", mesh->skin);
  setSkin(mesh->skin); glColor4f(1,1,1,0.15f);
  drawMesh(mesh,cx+mx,cy+my,cz+mz, &ori, 1.0f);
  return;
  */
  //just doesnt want to work right
  /*
  setSkin(0); glColor4f(1,1,1,1);
  drawLine5(cx,cy,cz,cx-vx,cy-vy,cz-vz, 1);
  drawLine5(cx,cy,cz,cx+vx,cy+vy,cz+vz, 1);
*/
/*
  xMdx4 * mesh;
  mesh = requestMesh("bullet");
  //printf("bullet skin %d \n", mesh->skin);
  setSkin(mesh->skin); glColor4f(1,1,1,0.15f);
  drawMesh(mesh,cx+mx,cy+my,cz+mz, &ori, 1.0f);
  return;
  */
}//render







void 
xRevBull::update(void)
{
  xBull::update();


  //bullet trail for player
  //(needs to be different than monst because of camera persp)
  //uses a lot of particles (approx 200 per shotgun blast)
  //but looks nice
  //if (false)
  if (visible)
  {
    xChunk * xc;
    float t; float kx,ky,kz;
    //for (t=0;t<1.0f;t+=0.25f)
    t = 0.5f;
    {
      kx = cx + vx * t + nx;
      ky = cy + vy * t + ny;
      kz = cz + vz * t + nz;
      //xc = addGlobChunkBubble(kx,ky,kz);
      xc = addGlobChunkSpark(kx,ky,kz);
      xc->vel.setValue(vx,vy,vz);
      //xc->vel*=0.25f;
      //xc->vel *= 0.33f;
      xc->vel.normalise();

      //xc->length = 64.0f;
      xc->length = 128.0f;
      xc->length = 256.0f;
      
      //xc->fade *= 6.0f;
      xc->fade = 0.025f;
      //xc->alpha = 0.35f;
      xc->alpha = 0.25;
      xc->size = 16.0f;
    }//nextt

    nx *= 0.9f;
    ny *= 0.9f;
    nz *= 0.9f;
  }//endif


  if (inWater == -10){return;}

  if (dead){return;}
  if (inWater)
  {
    /*
    float ms; 
     xPart * p;
       p = wpart.addPartSpr(getSpr("bubble"),cx,cy,cz,
          fxrand.getRand2(),fxrand.getRand2(), fxrand.getRand2(), 400.0f);
          p->grow= -0.02f;
          p->fade = 0.01f + fxrand.getRand()*0.03f ;
          ms = 3.0f + 2.0f*fxrand.getRand();
          p->vx*=ms; p->vy*=ms; p->vz*=ms;
          */
  }//inwater
}//update


void 
xRevBull::onKilled(void)
{ 
  xPart * p;   int i; float ms;

   if (matter == MATTER_LAVA) 
   {
    for (i=0;i<3;i+=1)
    {
      
      xChunk * xc;
      float ms;
      ms = fxrand.getRand()*5.0f;
      ms *= 3.0f;
        xc = addGlobChunkSmoke(cx,cy,cz);
        xc->pos.x += nx*8; 
        xc->pos.y += ny*8; 
        xc->pos.z += nz*8;
        xc->vel.y =  0.13f + fxrand.getRand()*0.75f;;
        xc->vel.x += nx * 0.3f*ms; //add wall normal
        xc->vel.y += ny * 0.3f*ms;
        xc->vel.z += nz * 0.3f*ms;
        xc->dec = 0.98f;
        xc->gy  =-0.1f;
        xc->spec = 0; //fix

         xc->hp = 500.0f;
         xc->grow = xc->fade;
         xc->alpha = 0.58f;
         xc->boxId = partId;

         if (moverHit==0){getLmapRgba(xc->pos, xc->rgba);}

         xc->rgba[0] *= 0.57f;
         xc->rgba[1] *= 0.57f;
         xc->rgba[2] *= 0.57f;
         xc->rgba[3] = fxrand.getRand()*0.7f + 0.3f;
       
         //xc->fade = 0.001f + fxrand.getRand()*0.003f;
    
       // if (my < 0.0f) { xc->vel.y = -0.2f; }

    }//nexti
     return; 
   }//endif 


  //todo -- leave bigger holes on robots
  if (matter == MATTER_ROBOT)
  { 
    /*
    //great for shooting robots
    //fastest would be to have a single chunk
    //for all the same fx.. maybe later
   xActor * a;
    a = new xLongSparkChunk();
  //  a = new xSparkChunk();
     a->cx=cx; a->cy=cy; a->cz=cz;
     a->cmd = 16;
     a->vx = mx * 8;
     a->vy = my * 8;
     a->vz = mz * 8;
     a->vy=8;
//     a->my=6;     a->mx=8;     a->mz=8;
     a->my=9;
     a->mx=13;
     a->mz=13;
     a->rgba[0] = 1.0f;
     a->rgba[1] = 0.97f;
     a->rgba[2] = 0.83f;
     a->scale *= 0.75f;
    addAct(a);
    */

   // return;
  }//endif

  if (matter == MATTER_BARREL)
  {
     makeCrunk(getAct(targid), gamex::xVec3f(cx+nx*16,cy+ny*16,cz+nz*16) );
    
  }//endif

  if (matter == MATTER_FLESH)
  { 
    float ms; ms = 1.0f;
    xActor * a;

//    bloodFx3(targid, cx+mx*16,cy+my*16,cz+mz*16, 0,0,0); 
    makeBlood(getAct(targid), gamex::xVec3f(cx+nx*16,cy+ny*16,cz+nz*16) );


    //blood decal on wall behind target hit
        gamex::xVec3f v;
        v.setValue(vx,vy,vz);
        v.normalise();

        ms = 128.0f;

    //    a = addDecal(cx,cy,cz, cx+vx*ms,cy+vy*ms,cz+vz*ms, 64, dmg > 8.0f);
        a = addDecal(cx,cy,cz, cx+v.x*ms,cy+v.y*ms,cz+v.z*ms, 64, mrand.getRand() < 0.5f);
        if (a!= 0)
        {
          a->skin = 20;
          getBloodColor(getAct(targid), a->rgba);
          a->rgba[0] *= 0.5f;
          a->rgba[1] *= 0.5f;
          a->rgba[2] *= 0.5f;
          a->rgba[3] = mrand.getRand()*0.5f + 0.5f;

        }//endif
      
    //return;
  }//endif


xChunk * xc; 
      for (i=0;i<9;i+=1)
      {
        xc  = addGlobChunkSpark(cx,cy,cz);
        //xc = addGlobChunkCustomSpark("ftestfx",cx,cy,cz);
        //xc->spec = 1;
      
        ms = 5.0f; //ms = 12.0f;
        xc->vel.x = nx+fxrand.getRand2() * ms;
        xc->vel.y = ny+fxrand.getRand2() * ms;
        xc->vel.z = nz+fxrand.getRand2() * ms;
        xc->fade = 0.05f;
        xc->grow = -0.5f;
        xc->pos.x += fxrand.getRand2() * 8.0f;
        xc->pos.y += fxrand.getRand2() * 8.0f;
        xc->pos.z += fxrand.getRand2() * 8.0f;
        xc->size = 3.0f + fxrand.getRand()*6.0f;
        xc->length = 8.0f + fxrand.getRand()*5.0f;
        xc->boxId = partId;
  
        xc->spec = 0;
        xc->fade *= 0.50f;
        xc->size *= 2.0f;


      }//nexti



  if (matter == MATTER_FLESH) { return; }
  if (matter == MATTER_GLASS) { return; }
  if (matter == MATTER_WORLD) { return; } 
  if (invHit) { return; }

  if (inWater) { return; }

  if (false)
    for (i=0;i<3;i+=1)
    {
      
      float ms;
      ms = fxrand.getRand()*5.0f;
      ms *= 3.0f;
        xc = addGlobChunkSmoke(cx,cy,cz);
        xc->pos.x += nx*8; 
        xc->pos.y += ny*8; 
        xc->pos.z += nz*8;
        xc->vel.y =  0.13f + fxrand.getRand()*0.75f;;
        xc->vel.x += nx * 0.3f*ms; //add wall normal
        xc->vel.y += ny * 0.3f*ms;
        xc->vel.z += nz * 0.3f*ms;
        xc->dec = 0.97f;
        xc->spec = 0; //fix

         xc->hp = 500.0f;
         xc->grow = xc->fade;
         xc->alpha = 0.58f;
         xc->boxId = partId;

         if (moverHit==0){getLmapRgba(xc->pos, xc->rgba);}

         xc->rgba[0] *= 0.57f;
         xc->rgba[1] *= 0.57f;
         xc->rgba[2] *= 0.57f;
         xc->rgba[3] = fxrand.getRand()*0.7f + 0.3f;
       
         //xc->fade = 0.001f + fxrand.getRand()*0.003f;
    
       // if (my < 0.0f) { xc->vel.y = -0.2f; }

    }//nexti



}//onkilled



