

#pragma once



//fastbull of enemies
//slower and has a visible mesh



class xSprBull : public xBull
{
public:


public:
  xSprBull(void);
  void update(void);
  void wallHitFx(void);
  void onKilled(void);
  void render(void);
};//xsprbull

REG_ACT_FOR_LOAD(xSprBull)

xSprBull::xSprBull(void)
{
  //3 - additive
  //2 - transparent
  //1 - decal
  //0 - solid

  decSkin = 52;

  //drawPass = 0; //solid gets antialias but not additive
  drawPass = 3;
 // drawPass = 2;

 // ma = 32.0f; //decal radius
}//ctor


//todo -- fastbull and sprbull to be the same

void 
xSprBull::onKilled(void)
{

    xPart * p;   int i; float ms;


  if (matter == MATTER_PLAYER)
  { 
    xChunk * xc;
    xc = addGlobChunkCustomSpark("spark", cx,cy,cz);
        xc->rgba[1]=0.13f;
        xc->rgba[2]=0.13f;
        xc->rgba[3]=0.95f;
        xc->grow = 1.0f;
        xc->fade = 0.03f;
        xc->size = 32.0f;
        xc->size *= scale;
        xc->ang = fxrand.getRand()*6.28f;
    

     return;
  }//endif

  if (matter == MATTER_CRUNK)
  {
    xChunk * xc;  
    xc = addCrunk(cx,cy,cz);
    xc->vel.x = fxrand.getRand2()*17;
    xc->vel.y = fxrand.getRand()*14+3.0f;
    xc->vel.z = fxrand.getRand2()*17;
     xc->spin = fxrand.getRand2()*0.3f;
  
  //  return;
  }//crunk



  if (matter == MATTER_FLESH)
  { 
    //bloodFx(cx+mx*8,cy+my*8,cz+mz*8);   
    makeBlood(getAct(targid), gamex::xVec3f( cx+nx*8,cy+ny*8,cz+nz*8 ) );
    return;   
  }

 xChunk * xc; 
      for (i=0;i<3;i+=1)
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

        /*
        xc->fade = 0.001f;
        xc->grow = 0.0f;
        xc->gy = -0.5f;
        xc->moveSpec = 1;
        */
      }//nexti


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
     
         xc->hp = 500.0f;
         xc->grow = xc->fade;
         xc->alpha = 0.58f;

        getLmapRgba(xc->pos, xc->rgba);
         xc->rgba[0] *= 0.57f;
         xc->rgba[1] *= 0.57f;
         xc->rgba[2] *= 0.57f;
         xc->rgba[3] = fxrand.getRand()*0.7f + 0.3f;
       
         //xc->fade = 0.001f + fxrand.getRand()*0.003f;
    
       // if (my < 0.0f) { xc->vel.y = -0.2f; }

    }//nexti

}//onkilled



void 
xSprBull::update(void)
{
  nx *= 0.8f;  ny *= 0.8f;  nz *= 0.8f;

  xBull::update();

}//update


void
xSprBull::wallHitFx(void)
{ 
  onKilled(); 

  if (matter == MATTER_FLESH) { return; }
  if (matter == MATTER_PLAYER) { return; }
 
  if (fxrand.getRand()<0.35f)
  {
    xChunk * xc;  
    int i;


    for (i=0;i<3;i+=1)
    {
      xc  = addGlobChunkShell(cx+nx*3,cy+ny*3,cz+nz*3);
        xc->vel.x = fxrand.getRand2()*7;
        xc->vel.z = fxrand.getRand2()*7;
        xc->vel.y = fxrand.getRand()*8+1;
        xc->curAnim = 4;
        xc->rgba[0] = 0.7f;
        xc->rgba[1] = 0.7f;
        xc->rgba[2] = 0.7f;
        if (inWater)
        { 
          xc->dec = 0.95f; 
          xc->gy = -0.03f;
          xc->animSpeed = 0.0f;
          xc->fade = 0.01f;
        }
        getLmapRgba(xc->pos, xc->rgba);
    }///nexti
  }//endif

}//wallhitfx

void 
xSprBull::render(void)
{

  xMdx4 * mesh;
  mesh = requestMesh("bullet");
  //printf("bullet skin %d \n", mesh->skin);
  setSkin(mesh->skin); glColor4f(1,1,1,0.15f);
  drawMesh(mesh,cx+nx,cy+ny,cz+nz, &ori, 1.0f);
  return;

  /*
  setSkin(0); glColor4f(1,1,1,1);
  drawLine5(cx,cy,cz,  cx+vx,cy+vy,cz+vz, 2.0f);
  return;
    */
 // addShadow(id, cx,cy,cz, 8.0f, 16.0f, 0, 1.0f); 
/*
  glColor4f(1,1,1,1);
  xSprite * xs;
  xs = getSpr("wspark3");
  drawCamSpr(xs, cx+mx,cy+my,cz+mz, xs->ow*2, 0.0f);
*/

}//render

