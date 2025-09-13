

#pragma once







static xActor * getActRail(gamex::xVec3f * v0, gamex::xVec3f * v1, float rad, xHitInfo * rh)
 {
   int i; int k; int num; xActor * a;  xColOb * ob;
   xMultiGrid * m;  xCell * c;  xCell ** vcell;
   float x0, x1; float z0, z1; xActor * ret;
   xHitInfo xh; float t;
   
  x0 = v0->x < v1->x ? v0->x : v1->x;     x1 = v0->x > v1->x ? v0->x : v1->x;     
  z0 = v0->z < v1->z ? v0->z : v1->z;     z1 = v0->z > v1->z ? v0->z : v1->z;   
  x0 -= rad; x1 += rad;  z0 -= rad; z1 += rad;
  
   m = &mgrid;
   num = m->rectQuery(x0, z0, x1-x0, z1-z0);
   
   ret = 0; t = 999;
   
   vcell = m->vecCell;
    for (i=0;i<num;i+=1)
    {
      c = vcell[i];
      for (k=0;k<c->numObj;k+=1)
      {
        a = c->vecObj[k];

        if (a->dead) { continue; }
        if ((a->flags & FR_SHOOTABLE) == 0){ continue;}
        if (((a->flags & FR_MOVER) == 0) ){ continue;}
        if (a->specType == ST_CHAIR){continue;}
         
         //check if rectangle of line overlaps AABB
        if (a->cx + a->xrad < x0) { continue; }      if (a->cx - a->xrad > x1) { continue; }
        if (a->cz + a->zrad < z0) { continue; }      if (a->cz - a->zrad > z1) { continue; }
  
        if (a->lineTest(v0->x, v0->y, v0->z,  v1->x, v1->y, v1->z, rad, &xh) == false) { continue; }
    
        if (t < xh.t) { continue; }
        if (a->getColob()==0){continue; }

          t = xh.t;    ret = a;
          if (rh!=0){ *rh = xh; }
      }//nextk 
    }//nexti
    
    return ret;
 }//getactline 


static xActor * getActLineRail(gamex::xVec3f * v0, gamex::xVec3f * v1, float rad, float * rt)
{
 xHitInfo xh; float t; xActor * a; xColOb * worldOb;
 //turned off for now (bug with shadows)
 xh.normHack = false; 
 worldOb = &wob; t = 999.0f; xh.t = 999.0f;
 worldOb->lineTest(v0, v1, rad, true, -1, xh.normHack ); 
 if (worldOb->bHit) { t = worldOb->t;    }
 a = getActRail(v0, v1, rad, &xh);
 //printf("getactrail %d  %0.2f \n",a, xh.t);
 if (rt != 0) { *rt = (t>xh.t) ? xh.t : t; }
 if (a!=0 && (t>xh.t)) {  return a; } 
 return 0;
}//getactextrail









//goes through everything but walls and movers 
//todo -- decal is very faint

class xRailBull : public xBull
{
public:
  float railt;
public:
  xRailBull(void);
  void init(void);
  void update(void);
  bool handCol(xActor * a);
  void partTrail(void);

};//fastbull

REG_ACT_FOR_LOAD(xRailBull)

//go through multiple enemies 
//returns the ones hit before the first wall or mover hit 

//first do a mover-wall test first 
//and only go through non-movers for hit test 

xRailBull::xRailBull(void)
{

  xrad=yrad=zrad=128+64;

  crad = 64.0f;

  dmg = 32.0f;
  railt = 999.0f;

  flags = 0;

  hp = 32.0f;
}//ctor

void 
xRailBull::init(void)
{
  xBull::init();

  ang = mrand.getRand()*6.28f;

  walkFrame = 0.0f;


}//init

void 
xRailBull::partTrail(void)
{

  //xChunk * xc; xc  = addGlobChunkBubble(cx+mx,cy+my,cz+mz);

    xChunk * xc;
    float t; float kx,ky,kz;
    gamex::xQuat q;
    gamex::xVec3f v;
    v.setValue(vx,vy,vz);
    v*=0.01f;
    
    if (walkFrame < 16.0f){walkFrame += 3.0f;}

    for (t=0;t<1.0f;t+=0.1f)
    {
      kx = cx + vx * t + nx;
      ky = cy + vy * t + ny;
      kz = cz + vz * t + nz;

 
      //xc = addGlobChunkBubble(kx,ky,kz);
     //xc = addGlobChunkSpark(kx,ky,kz);
      xc = addGlobChunkCustomSpark("ripple3",kx,ky,kz);
      //xc->vel.setValue(vx,vy,vz);
      //xc->vel *= 0.1f;
      //xc->fade *= 6.0f;
      xc->fade = 0.005f;
      xc->fade += fxrand.getRand()*0.005f;
      xc->rgba[3] = 0.5f;
      //xc->alpha = 0.35f;
      xc->alpha = 1.0;
      xc->grow = 0.3f;
      xc->spin = 0.01f;
      xc->spin = fxrand.getRand2()*0.1f;
      xc->ang = fxrand.getRand()*6.28f;
      //xc->size = 16.0f;
      xc->size = 8.0f + fxrand.getRand()*8.0f;
      xc->size = 3.0f;
      xc->grow = 1.0f+fxrand.getRand()*1.5f;
      xc->grow *= 0.135f;
       xc->rgba[0] = 0.0f;
       xc->rgba[1] = 1.0f;
       xc->rgba[2] = 1.0f;

       //.. sometimes it looks better
       //sometimes not
       //xc->boxId = 0; //ignore boxmover

      ang += 0.3f;

       q = ori;
       q.rotRoll(ang);

    }//nextt
}//trail


void 
xRailBull::update(void)
{


 

 if (reload > 0)
  {
    reload -=1;  
    vx=0;vy=0;vz=0;

    if (reload<=0){dead=true;}
    return;
  }//endif

  gamex::xVec3f pn;  gamex::xVec3f p0, p1; float dot;
  xColOb * worldOb; worldOb = &wob;
  xActor * b;  float r; float rt;

  r = 1.0f;
  p0.setValue(cx,cy,cz);
  p1 = p0;
  p1.x += vx;
  p1.y += vy;
  p1.z += vz;


  /*
  //debug
   putInGrid();
    partTrail();
    cx+=vx;  cy+=vy;  cz+=vz;
  return;
  */

  wob.lineTest(&p0, &p1, r, true, -1, false);



  //so this need to check for movers
  b = getActLineRail(&p0, &p1, r, &rt);

  if (b != 0) { worldOb = wob.t < rt ? &wob : b->getColob();   }
//  if (b != 0 && wob.t < rt) { if (wob.bHit) { worldOb = &wob;  } }
  if (worldOb == 0) { worldOb = &wob;  }

  //struck mover
  if (b!=0 && worldOb != &wob) { partId = b->id; }

  //why does it goes through movers??
  //end position still bugs out sometime.. argh
  bool bhit; 
  bhit = worldOb->bHit; //might get modified in checkcol
  if (bhit)
  {
    //printf("%d %d bhit %d \n",gt,id, ((worldOb == &wob) ? 1 : 0) );
  //  printf("%d lasthit %d %d \n",gt,id, worldOb);
   p0 = worldOb->colPos; 
   p0 += worldOb->lastNorm*8;
  }

  if (bhit)  { railt = worldOb->t; }
  else       { railt = 3000.0f;    }

    checkCol();

 
      //sky hack
    if ( bhit && (worldOb->lastSpec & SF_SKYBULL) > 0)
    { hp = 5; bhit = false; }
  


  if (bhit)
  {
    //printf("%d %d railgun wall hit %0.4f \n",gt,id, railt);

    pos = p0;

    //how does this end up on the ceiling ??
    //cx = worldOb->colPos.x;
   // cy = worldOb->colPos.y;
   // cz = worldOb->colPos.z;

    reload = 1;


    ///cx=pos.x;cy=pos.y;cz=pos.z;
    

    //addGlobChunkExplo(cx,cy,cz);
    //addGlobChunkExplo(pos.x,pos.y,pos.z);


      xChunk * xc;

        xc = addGlobChunkCustomSpark("nuspark", pos.x,pos.y,pos.z); 
        xc->grow = 1.0f;
        xc->fade = 0.1f;
        xc->size = 128.0f;
        xc->boxId = partId;


      int i;
      for (i=0;i<64;i+=1)
      {  
        xc = addGlobChunkCustomSpark("spark", pos.x,pos.y,pos.z);
        xc->vel.x = fxrand.getRand2()*16;
        xc->vel.z = fxrand.getRand2()*16;
        xc->vel.y = fxrand.getRand2()*16;
        xc->fade = 0.025f + fxrand.getRand()*0.03f;
        //xc->fade += 0.015f;
       // xc->spec = 5;
        xc->spec = 2;
        xc->hp = 600.0f;
        xc->dec = 0.99f;
        xc->rgba[0] = 0.0f;
        xc->rgba[1] = 1.0f;
        xc->rgba[2] = 1.0f;
        xc->adot = -1.1f;
        xc->boxId = partId;
        //xc->gy = -0.3f;
      }//nexti

    dead = true;
    return;
  }



  if (dead==false) { partTrail(); }

  cx+=vx;  cy+=vy;  cz+=vz;
  pos.setValue(cx,cy,cz);
   nx *= 0.75f;
   ny *= 0.75f;
   nz *= 0.75f;
 
   hp -= 1; if (hp<=0){dead=true;}

  //affected by boxmover
   putInGrid();
}//update 

/*
void 
xRailBull::onPush(float ax, float ay, float az)
{
  //boxmover push screws up position somehow
  //(probably because we dont set pos.. ?
  return;
}//onpush
*/

bool 
xRailBull::handCol(xActor * a)
{
  //this should hit chairs
  if (a->hasFlag(FR_SHOOTABLE) == false) { return true; }
  if (a->hasFlag(FR_MOVER) && (a->specType != ST_CHAIR) ) { return true; }
  if (a->team == team) { return true; }
  if (a->id == ownerid) { return true; }
  if (a->id == targid) { return true; } //still inside last hit

  xHitInfo xh;
  if (a->lineTest(cx,cy,cz, cx+vx,cy+vy,cz+vz, crad, &xh))
  {
    //hit wall before actor
    if (xh.t > railt) { return true; }

    printf("%d rail actor hit %0.2f -- %0.2f \n",gt, xh.t, railt);

    a->advHit(dmg, ownerid, xh.mesh);
    //onActHit(a, &xh);
    //dead = false;
    targid = a->id;
   
    //addGlobChunkExplo(cx+vx*xh.t, cy+vy*xh.t, cz+vz*xh.t);

  }//endif

  return true;
}//handcol




