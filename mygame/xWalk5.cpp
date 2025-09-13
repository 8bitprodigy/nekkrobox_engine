#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch
#pragma warning (disable : 4482) //nonstandard extension (pugi enum)

#include "xWalk5.h"

#include "actor/xActLib.h"
#include "mdx/xColOb.h"

//todo -- move gathercolob to own cpp?
#define MAXOB 32

static xColOb * vecOb[MAXOB];
static int numOb = 0;

extern xColOb wob;
extern xMultiGrid mgrid;

int gatherColob(float ax, float ay, float az, float r)
{
  //todo -- use mgrid
  int i; int num; xActor * a;        xColOb * ob;
  xMultiGrid * m; int k;
  xCell * c;  xCell ** vcell;

  m = &mgrid;
  num = m->rectQuery(ax-r, az-r, r*2, r*2);

   numOb = 0;
   vecOb[0] = &wob; numOb = 1;
   //num = vecAct.size();
    // for(i=0;i<num;i+=1)
    // {
        //a = vecAct[i];

  vcell = m->vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
        if (a->hasFlag(FR_MOVER)==false){continue;}
        ob = a->getWalkColob();
        if (ob==0){continue;}

        if (ax+r < a->cx - a->xrad) { continue; }
        if (ax-r > a->cx + a->xrad) { continue; }
        if (ay+r < a->cy - a->yrad) { continue; }
        if (ay-r > a->cy + a->yrad) { continue; }
        if (az+r < a->cz - a->zrad) { continue; }
        if (az-r > a->cz + a->zrad) { continue; }


        vecOb[numOb] = ob;
        numOb += 1;
        if(numOb >= MAXOB) { return numOb; }
    }//nextk
  }//nexti

  return numOb;
}//gathercolob




int gatherColobExt(float ax, float ay, float az, float r, int noFlag)
{
  //todo -- use mgrid
  int i; int num; xActor * a;        xColOb * ob;
  xMultiGrid * m; int k;
  xCell * c;  xCell ** vcell;

  m = &mgrid;
  num = m->rectQuery(ax-r, az-r, r*2, r*2);

   numOb = 0;
   vecOb[0] = &wob; numOb = 1;
   //num = vecAct.size();
    // for(i=0;i<num;i+=1)
    // {
        //a = vecAct[i];

  vcell = m->vecCell;
  for (i=0;i<num;i+=1)
  {
    c = vcell[i];
    for (k=0;k<c->numObj;k+=1)
    {
      a = c->vecObj[k];
        if (a->hasFlag(FR_MOVER)==false){continue;}
        if (a->hasFlag(noFlag)) { continue; }
        ob = a->getWalkColob();
        if (ob==0){continue;}

        if (ax+r < a->cx - a->xrad) { continue; }
        if (ax-r > a->cx + a->xrad) { continue; }
        if (ay+r < a->cy - a->yrad) { continue; }
        if (ay-r > a->cy + a->yrad) { continue; }
        if (az+r < a->cz - a->zrad) { continue; }
        if (az-r > a->cz + a->zrad) { continue; }


        vecOb[numOb] = ob;
        numOb += 1;
        if(numOb >= MAXOB) { return numOb; }
    }//nextk
  }//nexti

  return numOb;
}//gathercolobExt


bool inVecTest(gamex::xVec3f & v)
{ 
 int i; xColOb * ob; xColOb * ret; float u; 
  u = 999.0f; ret = 0;
  for (i=0;i<numOb;i+=1)
  {
    ob = vecOb[i];
    if (ob->isInside(v)) { return true; }
  }//nexti
  return false;
}//invectest


xColOb * lineVecTest(gamex::xVec3f * start, gamex::xVec3f * end, float rad,
                 bool bIgnoreBack, int specIgnore, bool normHack, int ignoreid)
{
  int i; xColOb * ob; xColOb * ret; float u; 
  u = 999.0f; ret = 0;
  for (i=0;i<numOb;i+=1)
  {
    ob = vecOb[i];
    if (ob->ownerid == ignoreid) { continue; }
    ob->lineTest(start, end, rad, bIgnoreBack, specIgnore, normHack);
    if (ob->bHit==false){continue;}
    if (ob->t > u) { continue; }
    u = ob->t;
    ret = ob;
  }//nexti
  return ret;
}//linevectest



//move this somewhere else?
static gamex::xQuat quatToVec(gamex::xVec3f v1, gamex::xVec3f v2)
{
  float m;  gamex::xQuat q;  gamex::xVec3f w; 
  m = 2.0f + 2.0f * gamex::xVec3f::dot(&v1, &v2);
  m = sqrtf(m<0.0f?-m:m);
  if (m == 0.0f) { return q; }
  w.setCross(v1, v2);
 // printf("m %0.2f qtv %0.2f %0.2f %0.2f  \n", m, w.x, w.y, w.z);
  if (m <= 0.01f)
  { 
    if (  (v1.x < 0.0f ? -v1.x:v1.x) > (v1.z < 0.0f ? -v1.z:v1.z) )
    { w.setValue(-v1.y, v1.x, 0.0f); }  else { w.setValue(0.0f, -v1.z, v1.y); }
    q.w = 0.0f;  q.x = w.x;  q.y = w.y;  q.z = w.z;  
    q.normalise();
    return q;
  }//endif

  w *=  1.0f / m ;
  q.w = 0.5f * m;  q.x = w.x;  q.y = w.y;  q.z = w.z;
  //rem  rq->premul(q);
  return q;
}//quattovec

extern int gt;

extern bool isKeyDown(int k);


bool 
xWalk5::hasGroundFlag(int f)
{ return (groundSpec & f) > 0; } 



//drawupdate
void 
xWalk5::updateDraw(void)
{
   float d;  
   gamex::xVec3f up;
   gamex::xQuat q, tq;


   up = ori.getUp();
   //todo -- disabled for now
     drawOri = ori;

    d = up.x * (drawPos.x-pos.x) + up.y*(drawPos.y-pos.y) + up.z * (drawPos.z-pos.z);
    if (d > 128.0f ) { d = 128.0f; } //hack
 
    //printf("%d  updraw d0 %0.2f \n",gt, d);

    drawPos = pos;    
    float ms;

    //printf("%d slopevalue %0.2f \n",gt,slopeValue);

    if (onGround) { d *= 0.90f;   } else { d *= 0.8f;  }
    
    if (slopeValue < 0.9f) { d  *= 0.90f; }

    //too fast -- also breaks when slope is stair
    //if (slopeValue < 0.9f) { d *= 0.5f; } //smooth stairs but not slopes

    if (onSlide+1 > gt) { d *= 0.1f;   } //special -- camera goes out of map in very steep slopes

    //bizarre shenanigans:
    //we want the stairs to be smoothed as slopes
    //but dont smoothing landing 
    //but smooth if you are crouching down midflight
   
      if (this->holdCrouch<=0)
      if (canJump == false)
      if ( groundTime < 6) { d *= 0.3f; } 

     //but dont smooth it if just landed and crouching
      if (groundTime > 0 && groundTime < 10 && isCrouch()){ d = 0.0f; }

    drawPos.x += up.x * d;
    drawPos.y += up.y * d;
    drawPos.z += up.z * d;

}//updraw


bool xWalk5::isCrouch(void)
{ return (holdCrouch > 0) ||  height < standHeight; }


void xWalk5::warpPos(float ax, float ay, float az)
{
  pos.setValue(ax,ay,az);
  drawPos = pos;
}//warp



xWalk5::xWalk5(void)
{

  ob = 0;
  lastHitOb = 0;

  maxMove = 8;
  vx = 0.0f;  vy = 0.0f;  vz = 0.0f;
  holdCrouch = 0;
  onGround = false; 
  wallHit = false;
  canJump = false;
   useVator = false;
   useDoor = false;
   smashDeco = false;
  onMoverId = -1; 

  adot = 1.0f;
  
  //default values for human
  rad = 32.0f; 
  feetRad = 24.0f; // 16.0f;
  standHeight = 128.0f + 16.0f; // 80.0f;
  crouchHeight = 32.0f;

  base_standHeight = standHeight;
  base_crouchHeight = crouchHeight;
  base_rad = rad;
  base_feetRad = feetRad;


  height = 80.0f;
  clampGround = true;
  autoCrouch = false;

  onSlide = 0;
  slideTime = 0;

  maxy = 999.0f;
  miny = 999.0f;

  groundTime = 0;
  
  fallCount = 0;

  groundSpec = 0;

  ownerid = -99; //def for colob -13

  ymode = 0;

  ceilmode = 0;

  slideSpeed = 5.0f;

  slopeValue = 0.0f;

  groundPosY = 0.0f;

  clampExtra = 0.0f;

}//ctor 


//extern xColOb wob;


extern float getMag3(float ax, float ay, float az);
extern int gt;

extern void addDebugPart(float ax, float ay, float az, float cr);


xColOb *
xWalk5::ceilTest(float h)
{
 //optional test for jumping
 //meant to be called after update
 //so gathercolob data is still fresh
  gamex::xVec3f v0, v1;
   v0 = pos; v1 = pos;
    v1.y += h;
   ob = lineVecTest(&v0, &v1, feetRad, true, -1, false, ownerid);
   if (ob != 0 && ob->bHit) 
   { return ob; }
  return 0;
}//ceiltest

//walkmove
void xWalk5::update(void)
{
//  if (ob == 0) { return; }


  gamex::xVec3f v0, v1; float h; float r;
  float uph;
 // uph = standHeight; 
  uph = standHeight + this->rad;  //standheight is just the center of the ball

  //gather all collidable things nearby
  //note: self is (assumed) to be not a mover
    gatherColob(pos.x, pos.y, pos.z, uph * 3.0f );
   // printf("numcolob %d \n", numOb);

  //hack -- if not crouched previously
  //get to crouch height faster 
  //(hopefully not breaking anything)
    
  if (holdCrouch > 0 && height > crouchHeight)
  { h = standHeight - crouchHeight;

    pos.y += -1.0f * h;
  }//endif
  

   if (holdCrouch > 0)
   { 
     holdCrouch -= 1;
       //dont return to standing if there is not enough space
      if ((maxy-miny)<=standHeight) { holdCrouch = 5; }
  
   }//endif

  if (holdCrouch > 0) { height = crouchHeight; } 
  else { height = standHeight; } 
  
  h = height;

  r = feetRad;
  v0 = pos; v1 = pos;
  miny = 1024.0f; maxy = 1024.0f; 

  onGround = false;

  float cast;
  cast = uph * 3.0f;



  //check if falling or going up
  float fdot;
//  fdot = fallNorm.x * vx + fallNorm.y * vy + fallNorm.z * vz;
  fdot = -1.0f * vy;
  if (vy < -0.5f) { canJump = false; }

  gamex::xVec3f groundPos;
  groundPos = pos;

  onMoverId = -1;
  groundSpec = 0;

//  v1 += fallNorm * cast; 
  v0.y -= rad; //start cast from bottom of sphere
  v1.y += -1.0f * cast;

  ob = lineVecTest(&v0, &v1, r, true, -1, false, ownerid);

  // printf("%d ob test %d  %d \n",gt ,ob, (ob!=0?(ob->bHit?1:0):-1) );
   if (ob != 0 && ob->bHit) 
   { 
     groundPos = ob->colPos;

     //was planned for the multidir grav -- but that was cut
     // miny = getMag3(pos.x-ob->colPos.x, pos.y-ob->colPos.y, pos.z-ob->colPos.z) ;
    
     miny = pos.y-ob->colPos.y;
     groundPosY = groundPos.y;

     //printf("ground spec %d \n", ob->lastSpec);

     //printf("miny %0.2f /  %0.2f   fdot %0.2f \n", miny, uph, fdot);
    //need to be larger than uph 
     //hack for colob seems to be no longer needed
   //  if (miny <= uph+1.0f+(ob->ownerid > 0 ? 16.0f : 0.0f))
     if (miny <= uph+1.0f)
     { 
       onGround = true; 
       onMoverId = ob->ownerid; 
       groundSpec = ob->lastSpec;
       if(ob->ownerid > 0 && ownerid > 0)
       { xActor * a;  a = getAct(ob->ownerid); if (a!=0) { a->onStandAdv(ownerid); }  }
     }//endif
     if (fdot < 0.0f) { onGround = false; } // fdot > 1.0f  going down
    // if (miny <= h + 1.0f && fdot > 0.0f ) {  canJump = true; }
     //printf("ground norm %0.2f   -- miny %0.2f   h %0.2f \n", ob->lastNorm.y, miny, h);
     if (miny <= h + 1.0f )
     {
       float ax, ay, az; float dot;  

        if (vy<0.0f)
        {
          vy = 0.0f;
          canJump = true;
        }//endif

        //todo -- how to detect if there are two slopes
        //on the ground and its ok to walk without sliding
        // aka \/  shape

        //project fall vector onto the triangle normal 
   //     dot = (fallNorm.x)*ob->lastNorm.x +
//              (fallNorm.y)*ob->lastNorm.y +
     //         (fallNorm.z)*ob->lastNorm.z;

        dot = -1.0f * ob->lastNorm.y;


        slopeValue = ob->lastNorm.y;
        slopeNorm = ob->lastNorm;

        if ( (groundSpec & SF_STICKY) > 0)
        { dot = -1.0f; }


        //printf("%d dot %0.3f \n",gt,dot);
          //if (dot > -0.53f)
        //todo -- check if the triangle has slide special
        //(or the mover has slide special)
        //TODO -- set a seperate groundflag for this instead?
        if (dot > -0.63f)  { canJump = false; }
        //if ((groundSpec & SF_SLIDE)>0 && dot < -0.23f) { dot = -0.23f; }
        
       

        //>-0.95f
        //argh
        //make sure flat planes are not labelled as sliding
        if ((groundSpec & SF_SLIDE)>0 && dot < -0.23f && dot > -0.99f)
        {
          dot = -0.23f; 
          if ((groundSpec & SF_HARDSLIDE)>0 && slideTime>=30) { canJump = false; }
        }//endif
        //if ((groundSpec & SF_SLIDE)>0 && dot < -0.53f) { dot = -0.53f; }
        
        //argh .. they need to add velocity
        //and you should lose control only after a time

  
          if (dot > -0.63f)
          {
            gamex::xVec3f v2;
            // v2 = fallNorm * slideSpeed;//9.5f; //slide speed
             v2.y = -1.0f * slideSpeed;
              dot = v2.x * wob.lastNorm.x + 
                    v2.y * wob.lastNorm.y + 
                    v2.z * wob.lastNorm.z; 
             
              v2.x -= wob.lastNorm.x * dot;
              v2.y -= wob.lastNorm.y * dot;
              v2.z -= wob.lastNorm.z * dot;
   
              float d;
              d = float(slideTime) * 0.01f;
              if (d>1.0f){d=1.0f;}

              //d= 1.0f; //debug
              v2 *= d;
        
              onSlide = gt+5;

              {  vx += v2.x; vy += v2.y; vz += v2.z; }
        }//endif

     }//endif
   }//endif

   float topny;
   topny = 0.0f;

   //maxy at current pos 
   if (true) //   if (onGround)
   {
     //dont start test at ground or we might ground
     //but still use the distance check with the ground
     //v0 = groundPos;
     v0 = pos;
     v1 = v0;
     //v1 += fallNorm * -cast; //-1024.0f;
     v1.y += -1.0f * -cast;
     //ob->lineTest(&v0, &v1, r, true, -1, false); 
     ob = lineVecTest(&v0, &v1, r, true, -1, false, -1);
     if (ob != 0 && ob->bHit)  { 

       //im not sure if maxy is calculated correctly
       //seems to be leftover from the old multi dir gravity
       maxy = getMag3(groundPos.x-ob->colPos.x, 
         groundPos.y-ob->colPos.y, groundPos.z-ob->colPos.z) ;

       //get the normal y of the triangle above us
       topny = ob->lastNorm.y;

      if (pos.y  + rad +vy > ob->colPos.y - 1.0f && vy > 0.0f) { vy = 0.0f; }

        //hack -- prevent door from closing
        //update: but only if can use doors
       //if (onGround) 
       if (ob->ownerid > 0 && useDoor) 
       {
         //printf("%d  %d  maxy %0.2f \n", gt,ob->ownerid, maxy);
         //todo -- also check if actor is below

          xActor * a;
            a = getAct(ob->ownerid);
            if (a!=0) {
              if (a->specType == 1100) //ST_LIFT
              {  if (maxy+8.0f < standHeight)
                  {  a->wallhit = gt+25; }
              }
              else
              { a->wallhit = gt+30;  }
            
            }
    
       }//endif3door
     }//endif2obhit
   }//endif

   //clampGround = false; //debug

 //  printf("%d crouchtest  maxy %0.2f miny %0.2f  uph %0.2f \n",gt, maxy,miny, uph);


   if (clampGround && autoCrouch)
   { 
     if (topny < -0.83f)
     {
       //this is tricky 
       //192 is too much to crouch
       //and ends up crouching in doorways
       //printf("autocrouch %0.2f %0.2f  r %0.2f \n", maxy, uph, r);
       if (maxy <= uph-r)
       {  
         h = crouchHeight; 
         height = h;
         holdCrouch=16; 
        //  printf("holdcrouch %0.2f %0.2f \n", maxy, uph);
       }//endif3
     }//endif2   
   }//endif

  //test against walls
    float py;
    int i; int k;
    bool retMove;
 
      wallHit = false;
      lastHitOb = 0;
      for (k=0;k<maxMove;k+=1)
      {
        retMove = false;
        for (i=0;i<numOb;i+=1)
        {
          ob = vecOb[i];
          if (ob->ownerid == ownerid){continue;}

          if (ob->bDeskHack && (canJump==false || groundTime < 5) ) { continue; }

           if ( move() )  { retMove = true; }
        }//nexti
        if (retMove==false) { break; }
      }//nextk

      //cannot resolve collision
       //update -- not neccesary
       //and breaks sliding
        //if (k>=maxMove) { vx = 0; vz = 0; }

      //if (k > 0) { printf("%d  maxmove %d - %d \n", gt, k, maxMove); }


    nuPos.x = pos.x+vx;    nuPos.y = pos.y+vy;   nuPos.z = pos.z+vz;

  /*
    //prevents ceil test?
    //nah sphere test seem to fail upward

    //stuckcheck
    for (i=0;i<numOb;i+=1)
    {
      ob = vecOb[i];
      if (ob->bDeskHack) { continue; }
      ob->lineTest(&pos, &nuPos, 4.0f, true, -1, false);
      //ob->lineTest(&pos, &nuPos, feetRad, true, -1, false);
     // ob->lineTest(&pos, &nuPos, rad , true, -1, false); //gets stuck
      if (ob->bHit == true) {
        nuPos = pos; 
        vx+= ob->lastNorm.x;   vy+= ob->lastNorm.y;    vz+= ob->lastNorm.z; //stuckfix 
        break;
      }//endif
    }//nexti
   */


  pos = nuPos;



  //hack -- clamp needs to be 1 frame late
  //dont happen on same frame as landing frame
  
  //if (prevOnGround==false){onGround=false;}
  if (onGround) { groundTime += 1; }
  else { groundTime = 0; }

  //so need to do this after all collision tested
  //and check on all colobs

  if (clampGround) //groundTime>6 && clampGround)
  { 
      v0 = pos; v1 = pos;
      //v1 += fallNorm * (h*1.5f);
      v1.y += -1.0f * (h*1.5f - clampExtra);
       
      ob = lineVecTest(&v0, &v1, 1.0f, true, -1, false, ownerid);

       if (ob != 0 && ob->bHit) {  
         
//         nuPos = ob->colPos + (fallNorm) * -h; 
         nuPos = ob->colPos;
         nuPos.y += -1.0f *-h;

         if ((pos.y > nuPos.y && groundTime > 6)  || pos.y < nuPos.y)
         {

           //make it smoother if we are not on ground yet
           if ((pos.y < nuPos.y && groundTime < 6))
           { nuPos.y += (pos.y-nuPos.y)*0.75f; }

         //need to retest if we hit the ceiling
          for (i=0;i<numOb;i+=1)
          {
            ob = vecOb[i];
            //ob->lineTest(&pos, &nuPos, 4.0f, true, -1, false);
            ob->lineTest(&pos, &nuPos, feetRad, true, -1, false);
            if (ob->bHit == true) {  nuPos = pos; break;  }
          }//nexti

           pos = nuPos; 
         }//endif5

       }//endif3
  }//endif


}//update

extern int gt;

bool xWalk5::move(void)
{
  float r;   int i; 
  bool ret;
  
  ret = false;

  r  = rad;

  //add extra radius for wallcheck when standing
  //to prevent climb up on sleep slopes
  //todo -- set this from parameter
  if (isCrouch()==false) { r += rad * 0.5f; }


  if (ob->closeMoveAdv(&pos, r, adot, ymode, ceilmode, &vx, &vy, &vz))
  {
    ret = true;
    //only works for wob.. ??
    //printf("setting lasthitob %d \n", gt);
    lastHitOb = ob;

    if (useDoor && ob->ownerid > 0)
    {  
      xActor * a; a = getAct(ob->ownerid); 

        if (a!=0) { 
          
          //what was this used for.. ?
          //ob->colPos = pos;

          a->onBumpAdv(ownerid);

          if (smashDeco)
          { a->onSmash(); } 
        }//endif2
    }//endif

    wallHit = true;

   //for (i=0;i<maxMove;i+=1)
   //{ if (ob->closeMoveAdv(&pos, r, adot,  ymode,  ceilmode, &vx, &vy, &vz)==false){break;} }

   // { if (ob->closeMove(&pos, r, 1.0f, &vx, &vy, &vz)==false){break;} }

  }//endif

  return ret;
}//update


/*
void xWalk5::slideMove(void)
{
 if (ob==0){ return; }
 float r;
  r = rad;

  wallHit = false;
 if (ob->closeMove(&pos, r, 1.0f, &vx, &vy, &vz))
  {
    int i;
    for (i=0;i<maxMove;i+=1)
    { if (ob->closeMove(&pos, r, 1.0f, &vx, &vy, &vz)==false){break;} }

  //  if (i>1) { printf(" %d  -- i %d \n", gt, i); } 

    wallHit = true;
  }//endif

   nuPos.x = pos.x+vx; 
   nuPos.y = pos.y+vy;
   nuPos.z = pos.z+vz;

  r = 4.0f;
  //r=rad;
  ob->lineTest(&pos, &nuPos, r, true, -1, false);

  //dont do this?
  if (ob->bHit == true) { nuPos = pos; }

}//slidemove
*/

/*
void xWalk5::bounceMove(void)
{
  if (ob==0){ return; }
  float r;
  r = rad;

 // int i;
 // for (i=0;i<maxMove;i+=1)
  {   if (ob->closeMove(&pos, r, 2.0f, &vx, &vy, &vz)) { wallHit = true; } }

   nuPos.x = pos.x+vx;    nuPos.y = pos.y+vy;   nuPos.z = pos.z+vz;

  // r = 4.0f;
 // ob->lineTest(&pos, &nuPos, r, true, -1, false);   if (ob->bHit == true) { nuPos = pos; }

  pos = nuPos; 

}//bouncemove
*/



void 
xWalk5::fall(float ms) //fall on fallNorm dir
{
  vy -= ms;
//  vx += fallNorm.x * ms;
//  vy += fallNorm.y * ms;
 // vz += fallNorm.z * ms;
}//fall  

void 
xWalk5::decel(float ms) //decelrate on fallNorm plane
{
  ms = 1.0f - ms;
  vx *= ms;
  vz *= ms;

  /*
   gamex::xVec3f gn; float d; float ax,ay,az;
    gn = fallNorm; gn *= -1;
    d =  vx * gn.x + vy * gn.y + vz * gn.z;
    ax = vx - gn.x * d;    ay = vy - gn.y * d;    az = vz - gn.z * d;
   // ms = 0.06f;
    vx -= ax * ms;    vy -= ay * ms;    vz -= az * ms;
*/
}//decel

/*
  #include "../gamex/oglExt.h"
#include "../gamex/xDraw.h"
#include "../gamex/xSkin.h"


extern gamex::xVec3f camPos;

extern void drawLine5(float ax, float ay, float az, 
               float bx, float by, float bz,
               float r, 
               float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f);

*/


static float getMagx3(float ax, float ay, float az)
{ 
  if(ax<0){ax=-ax;} if (ay<0){ay=-ay;} if (az<0){az=-az;} 
  return (ax > ay ? (ax>az?ax:az) : (ay>az?ay:az));
}//getmagx3




static float getMagSqr(float ax, float ay, float az)
{ return (ax*ax+ay*ay+az*az); }

void 
xWalk5::limitSpeed(void)
{
 float ms;
 float d;
 //printf("limitspeed %0.2f \n", rad);
  ms = rad - 2.0f;
 // ms = rad * 0.5f - 2.0f;
 // d = getMag3(vx,vy,vz);
  d = getMagSqr(vx,vy,vz);
//  if (d > ms)  {  vx/=d; vy/=d; vz/=d; vx*=ms; vy*=ms; vz*=ms; }
  if (d > (ms*ms))
  {
    d = sqrtf(d);
    d = 1.0f / d;
    ms *= d;
    vx *= ms;
    vy *= ms;
    vz *= ms;
    

  }//endif

}//limitspeed

void xWalk5::ballMove(void)
{
  float r;   int i; r  = rad;

  if (ob->closeMove(&pos, r, adot,  &vx, &vy, &vz))
  {
    wallHit = true;
    //printf("ob last spec %d \n", ob->lastSpec);
    if ((ob->lastSpec & SF_SKYBULL) > 0)  
    { 
      skyHit = true; 
    }

    onMoverId = ob->ownerid;
    for (i=0;i<maxMove;i+=1)
    { 
     if (ob->closeMove(&pos, r, adot,  &vx, &vy, &vz)==false){break;} }
     
     groundSpec |= ob->lastSpec;
     if (ob->lastNorm.y > 0.5f)
     { 
       onGround = true;  
       if(ob->ownerid > 0 && ownerid > 0)
       { xActor * a;  a = getAct(ob->ownerid); if (a!=0) { a->onStandAdv(ownerid); }  }
     }//endif3

     //if (ob->colPos.y < pos.y) { onGround = true; }
     if (useDoor && ob->ownerid > 0)
     {  xActor * a; a = getAct(ob->ownerid);  if (a!=0) { a->onBumpAdv(ownerid); } }
  }//endif
}//ballmove

void xWalk5::ballUpdate(void)
{
  gamex::xVec3f v0, v1; float h; float r;
  float uph;
  uph = standHeight; 

  //gather all collidable things nearby
  //note: self is (assumed) to be not a mover
    gatherColob(pos.x, pos.y, pos.z, uph * 3.0f );

    onMoverId = -3;

  onGround = false;
  wallHit = false;
  skyHit = false;
  groundSpec = 0;

    int i;
    for (i=0;i<numOb;i+=1)
    {
      ob = vecOb[i];
      if (ob->ownerid == ownerid) { continue; }
      //move();
      ballMove();

       ///   if (vy<0.0f && ob != &wob) {printf("ob lastnorm %0.3f %0.3f %0.3f\n ", ob->lastNorm.x, ob->lastNorm.y, ob->lastNorm.z);}

    }//nexti
    nuPos.x = pos.x+vx;    nuPos.y = pos.y+vy;   nuPos.z = pos.z+vz;

    //todo -- make this optional
    for (i=0;i<numOb;i+=1)
    {
      ob = vecOb[i];
      if (ob->ownerid == ownerid) { continue; }
      ob->lineTest(&pos, &nuPos, 4.0f, true, SF_NOBUL, false);
     // ob->lineTest(&pos, &nuPos, rad , true, -1, false); //gets stuck
      if (ob->bHit == true) {
        nuPos = pos;
          if (ob->lastNorm.y > 0.5f) 
          { 
            onGround = true;   

          }//endif3
             groundSpec |= ob->lastSpec;
            
         vx+= ob->lastNorm.x;   vy+= ob->lastNorm.y;    vz+= ob->lastNorm.z; //stuckfix 
         wallHit = true;  
         //printf("ob last spec %d \n", ob->lastSpec);
         if ((ob->lastSpec & SF_SKYBULL) > 0)  
         {  skyHit = true;  }
        break;
      }//endif
    }//nexti


  pos = nuPos;


}//xwalk5





  
void 
xWalk5::setScale(float s)
{
  standHeight = base_standHeight * s;
  crouchHeight = base_crouchHeight * s;
  rad = base_rad * s;
  feetRad = base_feetRad * s;

}//setscale



void 
xWalk5::setSize(float crad, float frad,  float sheight, float cheight)
{
  base_standHeight = sheight;
  base_crouchHeight = cheight;
  base_rad = crad;
  base_feetRad = frad;

  standHeight = sheight;
  crouchHeight = cheight;
  rad = crad;
  feetRad = frad;

}//setsize



bool 
xWalk5::edgeTest(float ang)
{
  gamex::xVec3f v0, v1;

    v0 = pos;
    v1 = v0;

    v1.x += cosf(ang) * (rad+64);
    v1.z += sinf(ang) * (rad+64);
    v1.y -= standHeight+80;
    wob.lineTest(&v0, &v1, 1.0f, true, -1, false);
    if (wob.bHit == false)
    {
      xColOb * ob;
      gatherColob(v0.x,v0.y,v0.z, standHeight+80);
      ob = lineVecTest(&v0,&v1,1,true,-1,false,-1);
      if (ob==0)
      {
        return true;
        /*
         walk.fallCount = gt + 5;
         vx = 0; vz = 0;
         ang += 1.57f + 0.5f;
         bumpTime = gt + 50;
         */
      }//endif3
    }//endif
    return false;
}//edgetest

