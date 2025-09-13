

#pragma once


//todo -- kicking the wall to not alert enemies

class xPipeBull : public xBull
{
public:
  xPipeBull(void);
  void update(void);
  void render(void);
public:
  void wallHitFx(void);
  void onKilled(void);
public:
  virtual void onSplash(float ax, float ay, float az) {}

  bool handCol(xActor * a);

};//fastbull

REG_ACT_FOR_LOAD(xPipeBull)


xPipeBull::xPipeBull(void)
{
  decSkin = -1;
  skin = -1;
  flags |= FR_NODECAL;
  crad = 1.0f;
  specType = ST_PIPEHIT;
  //visible=true;
  //todo -- use standard wall blood decal
}//ctor


void
xPipeBull::wallHitFx(void)
{ onKilled(); }

void 
xPipeBull::render(void)
{
  //    glColor4f(1,1,1,1);  setSkin(0);
  //  xDraw::drawCube3(cx,cy,cz, xrad,yrad,zrad);
}//render

void 
xPipeBull::update(void)
{
  checkCol();
  xBull::update();
}//update


bool 
xPipeBull::handCol(xActor * a)
{
  if (a->specType != ST_BEAST) { return true; }

  //todo -- detect these with a different method
  if (a->wstr != "wasp")  { return true; }


  
    if (a->hp > 0.0f)
    {
      xChunk * xc;
      xc = addGlobChunkCustomSpark("spark",a->cx,a->cy,a->cz);
      xc->size = 128.0f;
      xc->grow = -8.0f;
      xc->fade = 0.1f;
      xc->spin = fxrand.getRand2()*0.1f;
      xc->ang = fxrand.getRand()*6.28f;
    }//endif


    matter = a->matter; //register hit

    a->advHit(a->hp+1.0f, ownerid, 999);
    float ms; ms = 15.0f; //punchx;
    a->gotImp(ori.getFrontX()*ms,
    ori.getFrontY()*ms,
    ori.getFrontZ()*ms);
    dead=true;

  return false;
}//handcol





void 
xPipeBull::onKilled(void)
{ 
  xPart * p;   int i; float ms;

  //kick hack -- no blood fx for kick
 // if (punchx > 1.0f) { matter = 0;}
 //  if (specType == ST_KICK) { matter = 0;}

   //kick to use buttons
   if (specType == ST_KICK) 
   {
     xActor * a;
     a = getAct(targid);
     if (a!=0)
     {
       if (a->hasFlag(FR_MOVER))
       {
          if (a->hasFlag(FR_USEABLE))
          { a->gotUsed(ownerid);  }
          else if (a->armor < 50) 
          {  a->gotCmd("kick"); }

       }//endif5
     } //endif3
   }//endif


  //hack -- no fx if no dmg
  if (dmg <= 0.0f){ return;}

  //printf("%d pipe %d matter %d \n",gt,id, matter);
  

  if (matter == MATTER_FLESH)
  if (specType != ST_KICK) 
  {

    /*
    xChunk * xc; 
      for (i=0;i<9;i+=1)
      {
        xc  = addGlobChunkSpark(cx,cy,cz);
      
        ms = 19.0f;
        xc->vel.x = mx+fxrand.getRand2() * ms;
        xc->vel.y = my+fxrand.getRand2() * ms;
        xc->vel.z = mz+fxrand.getRand2() * ms;
        xc->fade = 0.1f;
        xc->pos.x += fxrand.getRand2() * 8.0f;
        xc->pos.y += fxrand.getRand2() * 8.0f;
        xc->pos.z += fxrand.getRand2() * 8.0f;
        xc->size = 9.0f + fxrand.getRand()*6.0f;
      }//nexti
      */
  }//endif



  if (matter == MATTER_FLESH)
  if (specType != ST_KICK) 
  {
   
    //bloodFx(cx+mx*8,cy+my*8,cz+mz*8);   
    //bloodFx(cx,cy,cz);   
    nx = ori.getFrontX();
    ny = ori.getFrontY();
    nz = ori.getFrontZ();

      xActor * a;
        a = new xBloodFall();
         a->cx=cx+nx*8;
         a->cy=cy+ny*8;
         a->cz=cz+nz*8;
         a->vx = mrand.getRand2()*6;
         a->vz = mrand.getRand2()*6;
         a->vy = mrand.getRand()*8+1;  
         a->na = 1.0f;
         a->scale = 0.5f;

         getBloodColor(getAct(targid), a->rgba);
         a->crad = 32.0f + mrand.getRand()*32.0f;

        addAct(a);
    return; 
  }//endif
 



   //todo -- leave bigger holes on robots
  if (matter == MATTER_ROBOT)
  { 
    /*
    //great for shooting robots
   xActor * a;
    a = new xLongSparkChunk();
  //  a = new xSparkChunk();
     a->cx=cx; a->cy=cy; a->cz=cz;
     a->cmd = 16;
     a->vy=8;
     a->my=6;
     a->mx=8;
     a->mz=8;
     a->rgba[0] = 1.0f;
     a->rgba[1] = 0.93f;
     a->rgba[2] = 0.63f;
     a->scale *= 0.5f;
    addAct(a);
    */

    return;
  }//endif

//  printf("%d pipe normal %0.2f %0.2f %0.2f  matter %d \n",gt,mx,my,mz,matter);

if (matter != MATTER_FLESH && matter != MATTER_ROBOT)
{
  gamex::xVec3f mp;
  gamex::xVec3f nm;
  gamex::xQuat q;
  nm.setValue(nx,ny,nz);
  mp.setValue(cx,cy,cz);
  mp += nm*8.0f;
  
  q.lookAtXYZ(0,0,0,nx,ny,nz);
  q.rotPitch(1.57f);
  for (i=0;i<8;i+=1)
  {
    q.rotYaw(6.28f/8.0f);
   xChunk * xc;
    xc = addGlobChunkSmoke(mp.x, mp.y, mp.z);
    xc->vel = q.getFront()*0.85f;
    xc->vel += nm*0.5f;
    xc->pos += xc->vel*13.0f;
    xc->spec = fxrand.getRand2()*0.15f;
    xc->grow = fxrand.getRand()*0.3f;
    xc->fade = 0.015 + fxrand.getRand() * 0.01f;
    xc->alpha = 0.35f;

  }//nexti
}

  /*
    p = wpart.addPart(getAnim("smoke"),cx,cy,cz,0,0,0);
    p->cx += mx*8; p->cy += my*8; p->cz += mz*8;
    p->vy =  0.1f; //0.4f;
    p->animSpeed = 0;
    p->frame = fxrand.getRand() * 8+3;
    p->scale=0.75f; //+mrand.getRand2()*0.1f;
    p->ang = fxrand.getRand()*6.28f;
    p->grow = 0.01f;
    p->spin = 0.01f;
    p->rgba[0]=0.55f;
    p->rgba[1]=0.55f;
    p->rgba[2]=0.55f;
    p->rgba[3]=0.85f;
    p->fade=0.03f;
    */

}//onkilled




