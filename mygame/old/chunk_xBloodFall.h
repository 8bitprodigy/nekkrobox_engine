

#pragma once


//so using chunk improves a lot
//but i dont know why
//as particles are put together anyway
//in the rendering step


class xBloodFall : public xActor
{
public:
  xVecChunk vecChunk;
public:
  void setExtra(xSaveInfo * xs);
public:
  xBloodFall(void);
  void init(void);
  void update(void);
  void render(void);

};//xbloodfall

REG_ACT_FOR_LOAD(xBloodFall)

xBloodFall::xBloodFall(void)
{ 
 // visible = false;
  hp = 1.0f; crad=64.0f;
   ma = 1.0f;
   drawPass = 2;
   vecChunk.init(128);
}//ctor

void 
xBloodFall::setExtra(xSaveInfo * xs)
{
  xs->setVecChunk("vecChunk", &vecChunk);
  if (xs->isLoadMode())
  { vecChunk.loadFrame(getAnim("blood")); skin = vecChunk.skin; }
}//setextra


void
xBloodFall::init(void)
{
  
  vecChunk.loadFrame(getAnim("blood"));
  skin = vecChunk.skin;
}//init

void 
xBloodFall::render(void)
{
 //todo -- check visibility
if (isVisible(cx,cy,cz, 1024)==false) { return; }
//  setSkin(33);
//  setSkin(0);
  setSkin(skin);

    vecChunk.sortChunk();
    vecChunk.drawSortedChunk();
//    vecChunk.renderChunk();
/*
  if (bDebug && isKeyDown(KEY_G))
  {

  //  xActor::render();
    setSkin(0); // glColor3f(rgba[0],rgba[1],rgba[2]);
     glColor4f(1, 1, 1, 1);
    xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
  }//endif
*/
}//render

void 
xBloodFall::update(void)
{

  bool inWater;
   inWater = isWaterAt(cx,cy,cz);
   
//  printf("%d %d numchunk %d \n",gt,id, vecChunk.numChunk);
//  vecChunk.updatePart(-0.1f);
   vecChunk.updatePartAnim(inWater ? 0.0f : -0.1f);

  hp -= 0.01f;
  if (hp < 0.0f)
  { if (vecChunk.numChunk<=0.0f){ dead=true;}   return; } 


  float ms;
  ms = inWater ? 0.91f : 0.99f;
    vx*=ms;
    vy*=ms;
    vz*=ms;
//    vy -= 0.15f;
    vy -= inWater ? 0.0f: 0.3f;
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

        float d;
        d = sqrtf(vx*vx+vy*vy+vz*vz);
        if (d!=0.0f) {d=1.0f/d; vx*=d;vy*=d;vz*=d;}

        playSound3Name("splat",cx,cy,cz,0.18f);

          p = wpart.addPart(getAnim("blood"),cx,cy,cz,0,0,0);
            p->vx = vx*0.1f;
            p->vy = vy*0.1f;
            p->vz = vz*0.1f;
            p->rgba[0]=rgba[0];
            p->rgba[1]=rgba[1];
            p->rgba[2]=rgba[2];
            p->rgba[3]=0.95f;
            p->grow = 0.01f;
            p->fade = 0.01f;
            if (inWater){p->grow=0.03f; p->fade=0.02f; }
             p->scale = 0.3f;
            // p->scale = fxrand.getRand()*0.25f+0.1f;
             p->scale *= ma;
            p->ang = fxrand.getRand()*6.28f;
            p->animSpeed = 0.5f;
              p->rgba[0] *= rgbax[0];
              p->rgba[1] *= rgbax[1];
              p->rgba[2] *= rgbax[2];
          return;
      }//endif3
   }//endif


  {
  xChunk * a;
    a = vecChunk.addChunk();
    a->pos.setValue(cx,cy,cz);
    a->vel.setValue(fxrand.getRand2(), fxrand.getRand2(), fxrand.getRand2() );
     a->rgba[0]=rgba[0];
     a->rgba[1]=rgba[1];
     a->rgba[2]=rgba[2];
     a->rgba[3] = (hp+0.1f) * 0.45f;      //0.7
     a->fade = 0.003f;
     a->ang = fxrand.getRand()*6.28f;
     //a->size = 15.0f + fxrand.getRand()*15.0f;  
     a->size = 5.0f + fxrand.getRand()*13.0f;  
       a->size *= scale;
     a->rad = 12;
     a->grow = -0.01f;
     a->hp = 300.0f;
     a->curFrame = 0.0f;
     a->animSpeed = 0.1f;
     //a->fade = 0.01f;

     lineTestLmapRgb(cx,cy,cz,  cx, cy-2048, cz, this->rgbax);
     a->rgba[0] *= rgbax[0];
     a->rgba[1] *= rgbax[1];
     a->rgba[2] *= rgbax[2];

  }



    /*
//  if (fxrand.getRand()<0.5f) { return; }
//numpart goes surprisingly high.. 
  //  if ((gt+id)%4 == 0) { return; }
 // p = wpart.addPartSpr(getSpr("splash"),cx,cy,cz,0,0,0);
  p = wpart.addPart(getAnim("blood"),cx,cy,cz,0,0,0);
        p->scale = 0.13f + fxrand.getRand()*0.3f;
        p->gy = -0.1f;
        p->grow =-0.005f;
        p->rgba[0]=rgba[0];
        p->rgba[1]=rgba[1];
        p->rgba[2]=rgba[2];
        p->rgba[3]= (hp+0.1f) * 0.5f;     
       
        //how does this turn purple?
            // p->rgba[0] += fxrand.getRand2()*0.2f;
            // p->rgba[1] += fxrand.getRand2()*0.2f;
           //  p->rgba[2] += fxrand.getRand2()*0.2f;
        //p->fade =0.0155f;
        p->fade =0.0025f;
        p->ang = fxrand.getRand()*6.28f;
        p->vx = fxrand.getRand2()*1;
        p->vy = fxrand.getRand2()*1;
        p->vz = fxrand.getRand2()*1;
        p->animSpeed = 0.1f; //0.2f;
        p->scale *= ma;
        p->scale *= 0.7f;
        //p->scale = 0.1f;
*/
}//update


