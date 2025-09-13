

#pragma once

//todo -- the ladder triggers the hand animation somehow


//todo 
//use a hand icon to pick up stuff
//  hand mesh just doesnt seem to work right

extern void handPlayerItem(xActor * a);

extern void playUseAnim(std::string aname);

gamex::xVec3f focusPos; //dont save


xActor * getActLineFocus(gamex::xVec3f * v0, gamex::xVec3f * v1,
 float rad,  int notId, int alsoNotId, int hasFlag, int noTeam, xHitInfo * rh)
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
        if (a->id == notId) { continue; }
        if (a->id == alsoNotId) { continue; }
        if ((a->flags & hasFlag) == 0) { continue; }
        if (a->team == noTeam) { continue; }
         
         //check if rectangle of line overlaps AABB
        if (a->cx + a->xrad < x0) { continue; }      if (a->cx - a->xrad > x1) { continue; }
        if (a->cz + a->zrad < z0) { continue; }      if (a->cz - a->zrad > z1) { continue; }
  
        if (a->hasFlag(FR_MOVER) && a->hasFlag(FR_USEABLE)==false)
        { if (a->lineTest(v0->x, v0->y, v0->z,  v1->x, v1->y, v1->z, 1.0f, &xh) == false) { continue; } }
        else { if (a->lineTest(v0->x, v0->y, v0->z,  v1->x, v1->y, v1->z, rad, &xh) == false) { continue; } }
    
        if (t < xh.t) { continue; }

          t = xh.t;    ret = a;
          if (rh!=0){ *rh = xh; }
      }//nextk 
    }//nexti
    
    return ret;
 }//getactline 

xActor * getActLineFocusExt(gamex::xVec3f * v0, gamex::xVec3f * v1,
 float rad,  int notId, int alsoNotId , int hasFlag, int noTeam,  float * rt)
{
 xHitInfo xh; float t; xActor * a; xColOb * worldOb;
 //turned off for now (bug with shadows)
 xh.normHack = false; // (hasFlag & FR_MOVER) > 0; 
 worldOb = &wob; t = 999.0f; xh.t = 999.0f;
// worldOb->lineTest(v0, v1, rad, true, 16, xh.normHack ); 
// worldOb->lineTest(v0, v1, rad, true, -1, xh.normHack ); 
 worldOb->lineTest(v0, v1, 1.0f, true, -1, xh.normHack ); 
 if (worldOb->bHit) { t = worldOb->t;    }
 a = getActLineFocus(v0, v1, rad, notId, alsoNotId, hasFlag, noTeam, &xh);
 if (rt != 0) { *rt = (t>xh.t) ? xh.t : t; }
 if (a!=0 && (t>xh.t)) {  return a; } 
 return 0;
}//getactext


void heldItemUpdate(void)
{
  xActor * a;
   a = getAct(heldAct);
  if (a==0) { heldAct = -1; return; }

  gamex::xVec3f p;
  gamex::xVec3f v1;
  static xWalk5 itemWalk;
  float ms;
  int i;

  //todo -- make seperate heldpos for target pos

  itemWalk.clampGround = false;
  itemWalk.rad = 32.0f;
  itemWalk.standHeight  = itemWalk.rad;
  itemWalk.pos = heldPos;
  ms = 8.0f;
  itemWalk.vx = camOri.getFrontX() * ms;
  itemWalk.vy = camOri.getFrontY() * ms;
  itemWalk.vz = camOri.getFrontZ() * ms;

  int np;  np = 8;

  //more distance for large objects (barrel hack)
 
  if (a->crad > 32) { np = 15; }

  for (i=0;i<np;i+=1)
  {  itemWalk.update(); if (itemWalk.wallHit){break;} }

  p = itemWalk.pos;


  a->setPos(p.x,p.y,p.z);
  a->pos = p;
  a->cx = p.x;
  a->cy = p.y;
  a->cz = p.z;

  a->vx = 0; a->vy = 0; a->vz = 0;
  a->asleep = false;
  

  if (holdFire == 1 || holdUse == 1)
  {
    holdFire = 3;
    holdUse = 3;

    heldAct = -1;

    gamex::xVec3f v;
    v = camOri.getFront()*8;
  
    a->vx = v.x;
    a->vy = v.y;
    a->vz = v.z;

  }//endif

   // printf("%d heldact %d \n", gt, heldAct);

}//heldupdate



void handPlayerFocus(void)
{

 // return; //disabled for third person

  if (nightView > 0) {  focusId = -1; return; }
  if (kickWait > gt) { useWait=5; focusId = -1; heldAct = -1; return; }
  if (runMode > 0) {useWait=5; focusId = -1; heldAct = -1; return; }
  if (useWait > 0) { useWait -= 1; return; }
  if (heldAct > -1) { heldItemUpdate(); return; }

  //int prevFocusId;
  prevFocusId = focusId;

  //if (ladderId > 0) { prevFocusId = -1; }

  focusId = -1;




  //how the hand was hacked to be non visible again?
  //it just ignored any animation that wasnt kick


 // if (kickWait > gt) { return; } 

/*
  gamex::xVec3f p0,p1;
  gamex::xVec3f p;
  p0 = camPos;
  p1 = camPos + camOri.getFront() * 4096;

  //ignores movers
  p = quickTest(p0.x,p0.y,p0.z, p1.x,p1.y, p1.z);
  xPart *wp;
  wp = wpart.addPartSpr(0,p.x,p.y,p.z,0,0,0,3);
  */

  xActor * m;
  m = getAct(playerId);
  if (m==0){return;}
  if (m->defeat){ return;}

  float ms;  
  xActor * a;
  gamex::xVec3f v0, v1;



  gamex::xVec3f sp;
  sp = camPos;
  //sp = m->pos; //third person

    // ms = 128.0f + 64.0f;
//     ms = 256.0f; //long reach
//     ms = 128.0f; //should be this for screens
     ms = 180.0f;
     v0 = sp;
     v1 = sp + camOri.getFront() * ms;

     a = 0;         
     
     //need big radius to grab thin stuff
     // but small radius to distinct between items.. argh
     // movers seem to block useable ones too easily
     // .. so need a special where its only a mover and not useable
     // only use 1 for radius

     //a = getActLineExt(&v0, &v1, 1.0f, playerId, -1, FR_USEABLE, -1, 0);
//      a = getActLineExt(&v0, &v1, 16.0f, playerId, -1, FR_USEABLE, -1, 0);
//      a = getActLineExt(&v0, &v1, 16.0f, playerId, -1, FR_USEABLE | FR_MOVER, -1, 0);
     float rt;
      a = getActLineFocusExt(&v0, &v1, 16.0f, playerId, -1, FR_USEABLE | FR_MOVER, -1, &rt);

      //not useable but mover
      if (a != 0 && a->hasFlag(FR_USEABLE)==false) { a = 0; }

      //standing on this actor (eg. a barrel)
      if (a != 0 && a->id == m->onActorId) { a = 0; } 
      if (a != 0 && a->id == m->onMoverId) { a = 0; } 

     //dont detect if you keep shooting ?
     //(still let use button work in this case?)
     if (prevFocusId <= 0)
     if (curGun > 0 && holdUse > 3) { a = 0; } 
     //if (camId > 0) { a = 0; }
     if (a !=0)
     { 
       focusId = a->id;
       focusPos = v0 + (v1-v0) * rt;
      // printf("focusid %d gt%d \n", focusId, gt);
       if (prevFocusId < 0) { playUseAnim("takeout"); }

        if (kickWait > gt) { return; } 

        if (holdUse >= 1 && a->specType == ST_SCREEN)
        { a->advUsed(holdUse); } //screen 
        else
        if (holdUse == 1)
        { 
          if (a->hasFlag(FR_HELDABLE))
          {
            heldAct = a->id;
          }
          else
          {
            playUseAnim("use");
            useWait = 20;
             if (a->specType == ST_ITEM) { handGameItem(a);  }
             else { a->gotUsed(playerId); }
             holdFire = 1;        
          }//endif5
        }//endif3
     }//endif
  
     //needs to hide weapon on ladder
     //but its actually a "should hide weapon on ladder" thing
     // if (ladderId > 0) { focusId = ladderId;  }
     //pipe cannot be fully hidden on ladder
     //so lets just enable it all the time 
     //and you are climbing with half hand this time dunno
      if (ladderId > 0 ) { focusId = ladderId;  }

     //this hides the hand after use 
     if (focusId <= 0 && prevFocusId > 0)
     { 
      // printf("%d prevfocus focus %d  prev %d  ladder %d \n", gt, focusId, prevFocusId, ladderId ); 
      playUseAnim("putaway"); 
      useWait=20; 
     }//endif


     if (a!=0){focusHold+=1;}
     if (holdUse<=0 && a == 0)
     {
        focusHold = 0;
     }//endif

}//handfocus


/*
void handPlayerItem(xActor * a)
{
 xActor * m;
  m = getAct(playerId);
  if (m==0){return;}

   pickupFx(a->cx,a->cy,a->cz);
   a->dead=true;
   m->hp+=20;

  return;

}//handplayeritem
*/

