

#pragma once

//note -- actually bosshoming
//original homing is in gunbox or cleanbox

//todo -- make these not hit eyes 

class xHomeTrail : public xTrail
{
public:
  void update(void);

};//railtrail

REG_ACT_FOR_LOAD(xHomeTrail)

void
xHomeTrail::update(void)
{
//todo -- detect if inside boxid ..?
//.. that is already should happen 
//with last added

  xActor * a;
    a = getAct(ownerid);
     vecChunk.updatePart(0.0f); 
     if (a==0 && vecChunk.numChunk <= 0) { dead = true;  return; }
     if (a==0){return;}

     float t;
     for (t=0;t<1.0f;t+=0.25f)
     {

      cx = a->cx; 
      cy = a->cy; 
      cz = a->cz;
      cx += a->vx * t;
      cy += a->vy * t;
      cz += a->vz * t;
      cx += a->vx*-1.5f;
      cy += a->vy*-1.5f;
      cz += a->vz*-1.5f;

      cx += a->nx; 
      cy += a->ny; 
      cz += a->nz;

      gamex::xQuat q;
      q = a->ori;
      //ang += 0.5f;
      ang += mrand.getRand2();
      q.rotRoll(ang);
      //q.rotRoll(fxrand.getRand()*6.28f);
      gamex::xVec3f p;
      p = q.getUp();

      xChunk * xc;
       xc = vecChunk.addChunk();
       xc->pos.setValue(cx,cy,cz);
       //xc->vel.setValue(a->vx,a->vy,a->vz);
       //xc->vel *=0.01f;
       //xc->pos += p * sinf(ang)*32.0f;
       //xc->vel = p*0.1f;
       xc->vel = p;
       xc->vel *= 1.0f + fxrand.getRand()*0.3f;
       xc->pos += p * 3.0f;
      // if (fxrand.getRand()<0.15f) {xc->vel *= 6.0f;}
       /*
       xc->vel.x = fxrand.getRand2();
       xc->vel.y = fxrand.getRand2();
       xc->vel.z = fxrand.getRand2();
       
*/
       xc->fade = 0.13f; // 1.0f/127.0f; //0.003f;
       xc->hp = 300.0f;
       xc->size = 16.0f;
       xc->grow = -0.5f;
       xc->uv[0] = nx; nx += 0.13f;
       xc->gy = 0.0f;

       xc->rgba[0] = rgba[0];
       xc->rgba[1] = rgba[1];
       xc->rgba[2] = rgba[2];
       xc->rgba[3] = a->rgba[3];
      xc->fade = 0.015f;

    
    }//nextt
reload+=1;
}//update


//bounce back from walls?

class xHoming : public xBull
{
public:
  float speed;
public:
  void setExtra(xSaveInfo * xs);
public:
 xHoming(void);
 void init(void);
 void update(void);
 void move(void);
 void render(void);
 void think(void);
 void onKilled(void);
 void wallHitFx(void);
};//xplasma

REG_ACT_FOR_LOAD(xHoming)

void 
xHoming::setExtra(xSaveInfo * xs)
{
  xBull::setExtra(xs);
  xs->setFloat("speed", speed);
}//setextra

xHoming::xHoming(void)
{
  rgba[1] = 0;

  flags |= FR_NODECAL;

  skin = 21;
  cmd = 2;
  na = 8.0f;
  na = 16.0f; //what is this used for .. ?
  
  drawPass = 0;
  drawPass = DP_ADD;

//  crad = 32.0f;
  crad = 3.0f; //using a large crad slows it down ..??

  rgba[0] = 0.31f;
  rgba[1] = 0.5f;
  rgba[2] = 1.0f;

  rgba[3] = 1.0f;
   
  //drawPass = 3;
//  drawPass = 2;

  //scale = 1.0f;
 // ma *= scale;
}//xplasma

void
xHoming::init(void)
{
  xBull::init();

  speed = getMag3(vx,vy,vz);

  
  mesh = requestMesh("spikebull");
  skin = mesh->skin;

  mori.lookAtXYZ(0,0,0, vx,vy,vz);
  ori = mori;
}//init



void 
xHoming::think(void)
{
 
 // printf("homing targid %d %d %d \n", gt, id, targid);
//  if (targid<=0)  {  targid = getTargXZCast(cx,cy,cz, 4096, id, team, 0); }
  if (targid<=0)  {  targid = getTargXZCast(cx,cy,cz, 1024, id, team, 0); }
  //{  targid = getTargXZ(cx,cy,cz, 2048, id, team); }

  xActor * a;
   a = getAct(targid);
  if (a!=0)
  if (a->hp > 0.0f)
  { gx = a->pos.x; gy = a->pos.y; gz = a->pos.z; mori.lookAtXYZ(cx,cy,cz, gx,gy,gz); }


}//think

void 
xHoming::update(void)
{
  int i;
  //for (i=0;i<3;i+=1)
  {move();} 
  
  grenadeTrailFxAdv(gamex::xVec3f(cx,cy,cz),
    gamex::xVec3f(rgba[0],rgba[1],rgba[2]), 64.0f);

  putInGrid();
}//update

void 
xHoming::move(void)
{

   xActor * a;



  a = getAct(targid);
  if (a!=0) {if (a->hp > 0.0f)
  { gx = a->pos.x; gy = a->pos.y; gz = a->pos.z; mori.lookAtXYZ(cx,cy,cz, gx,gy,gz); } }

  //for homing blaster
  if (targid<=0)
  {
    mori.rotYaw(mrand.getRand2()*0.1f);
    mori.rotPitch(mrand.getRand2()*0.1f);
  }

  if (hp<50)
  { rgba[3] -= 0.021f; if (rgba[3]<=0.0f){rgba[3]=0.0f;}}

//maybe these should be cans and survive wallhit?
  //slow turn and constant speed seem to be the best
//  ori.nlerp(ori, mori, 0.25f);
//  ori.nlerp(ori, mori, 0.15f);
  ori.nlerp(ori, mori, 0.05f);

  float ms; float d;
//  ms = 16.0f;
 // ms = 32.0f;
 // ms = 24.0f;
  ms = speed;
  vx = ori.getFrontX() * ms;
  vy = ori.getFrontY() * ms;
  vz = ori.getFrontZ() * ms;

 // vy -= 5.0f;

 gamex::xVec3f pn;  gamex::xVec3f p0, p1; float dot;
  xColOb * worldOb; worldOb = &wob;
  xActor * b;  float r; float rt;

  r = 1.0f;
  p0.setValue(cx,cy,cz);
  p1 = p0;
  p1.x += vx;
  p1.y += vy;
  p1.z += vz;

  wob.lineTest(&p0, &p1, r, true, -1, false);
  b = getActLineExt(&p0, &p1, r, -1, -1, FR_MOVER, -1,  &rt);
  if (b != 0) { if (b->hasFlag(FR_MOVER) && b->hasFlag(FR_SHOOTABLE)==false) { b = 0; } }
  if (b != 0) { worldOb = b->getColob();   if (worldOb == 0) { worldOb = &wob;  } }
  if (b != 0 && wob.t < rt) { if (wob.bHit) { worldOb = &wob; } }

    //sky hack
    if ( worldOb->bHit && (worldOb->lastSpec & SF_SKYBULL) > 0)
    { hp = 30; worldOb->bHit = false; }

  if (worldOb->bHit)
  {
    kill(); return;

    float dot; gamex::xVec3f nm;
    nm = worldOb->lastNorm;
    dot = vx * nm.x + vy*nm.y + vz*nm.z; 
    if (dot < 0.0f)
    {
     dot *= 2.0f;
     vx -= nm.x * dot;
     vy -= nm.y * dot;
     vz -= nm.z * dot;
     ori.reset();
     ori.lookAtXYZ(0,0,0, vx,vy,vz);
     ori.normalise();
     mori = ori;
     nm *= 16.0f;
     cx += nm.x;
     cy += nm.y;
     cz += nm.z;
     vx=0;vy=0;vz=0;

    }
  }//endif

 /*
  punchx = vx*-0.25f;
  punchy = vy*-0.25f;
  punchz = vz*-0.25f;
*/
  /*
  ms = 15;
  d = getMag3(vx,vy,vz);
  if (d > ms)  {  vx/=d; vy/=d; vz/=d; vx*=ms; vy*=ms; vz*=ms; }
*/
  xBull::update();
  if(dead){return;}
 // ang += 0.03f;
 // rgba[3] += 0.1f; if (rgba[3]>1.0f){rgba[3]=1.0f;}


  //a = getAct(puppetId);
 // if (a!=0){ a->update(); }
  
  /*
  //nah .. add in render
  gamex::xQuat tq;

  int i;
  for (i=0;i<8;i+=1)
  {
    tq = ori;
    tq.rotRoll(float(gt+id)*0.1f + ( i * (6.28f/8.0f) ) );
    tq.rotYaw(float(gt+id)*0.1f);

    xBeamBatch * xs;
       xs = addBeamBatch();
          xs->p0.setValue(cx,cy,cz);
          xs->p2 = xs->p0+ tq.getUp() * 128;
          xs->p1 = xs->p0 + (xs->p2-xs->p0)*0.5f;
          xs->seed = gt+id;
          xs->num = 7; //10;
          xs->rgba[0] = 0.0f;
          xs->rgba[1] = 0.0f;
          xs->rgba[2] = 1.0f;
          xs->rgba[3] = 1.0f;
  }//nexti
  */

}//update


void 
xHoming::wallHitFx(void)
{ onKilled(); }

extern void basicExplo(float ax, float ay, float az);
extern void smallExplo(float ax, float ay, float az);

void 
xHoming::onKilled(void)
{

  xChunk * xc;
  int i;

  for (i=0;i<3;i+=1)
  {
    xc = addGlobChunkCustomSpark("flame11",cx,cy,cz);
   // xc = addGlobChunkAnimBlood(cx,cy,cz);
    xc->vel.x = fxrand.getRand2()*3;
    xc->vel.y = fxrand.getRand2()*3;
    xc->vel.z = fxrand.getRand2()*3;
    xc->pos += xc->vel * 8.0f;
    xc->gy = 0.001f;
    xc->curAnim = 3;
    xc->size = 32.0f + fxrand.getRand()*16.0f;
    xc->ang = fxrand.getRand()*6.28f;
    xc->spin = fxrand.getRand2()*0.03f;
    xc->animSpeed = 0.5f;
    
    /*
    xc->rgba[0] = 0.3f;
    xc->rgba[1] = 0.5f;
    xc->rgba[2] = 1.0f;
    */
     xc->rgba[0] = rgba[0];
     xc->rgba[1] = rgba[1];
     xc->rgba[2] = rgba[2];
    xc->fade = 0.03f;
    xc->grow = -0.5f;
  }//nexti

}//onkilled


void 
xHoming::render(void)
{

  if (isVisible(cx,cy,cz, yrad)==false) { return; }



 // addShadow(id, cx,cy,cz, 8.0f, 32.0f, 0, rgba[3]); 

  setSkin(skin);
   glColor4f(rgba[0], rgba[1], rgba[2], rgba[3]);
    drawMesh(mesh, cx+nx,cy+ny,cz+nz, &ori, scale);


    return;
  


}//render
