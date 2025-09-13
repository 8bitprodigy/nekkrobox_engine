

#include "xWalker.h"



  xWalker::xWalker(void)
  {
    cubeRad=24;
    feetRad=16;
    standh = 64;
   // worldOb=0;
    maxz=minz=maxx=minx=maxy=miny=0.0f;   
    whit=0;
    groundSpec = 0; 
    lmu = 0.0f;
    lmv = 0.0f;
  }//xwalker

  //most expensive  and most reliable -- meant for used by player controlled things 
  
  //todo -- add crouching

  //check against all movers around before moving 
//      colob = worldOb;


  //so only set min max ceil and floor once?

 static float getMin(float ax, float ay) { return (ax<ay)?ax:ay;}
 static float getMax(float ax, float ay) { return (ax>ay)?ax:ay;}

#define MAXW 512.0f

  void
  xWalker::resetBox(void)
  {
    /*
    maxz=walkPos.z + cubeRad;    minz=walkPos.z - cubeRad;
    maxx=walkPos.x + cubeRad;    minx=walkPos.x - cubeRad;
    maxy=walkPos.y + cubeRad;    miny=walkPos.y - cubeRad;
*/


    maxz=walkPos.z + MAXW;    minz=walkPos.z - MAXW;
    maxx=walkPos.x + MAXW;    minx=walkPos.x - MAXW;
    maxy=walkPos.y + MAXW;    miny=walkPos.y - MAXW;

    groundh = miny - MAXW;

   // ceilh=maxy; floorh=miny;
    ceilh= walkPos.y + MAXW;
    floorh= walkPos.y - MAXW;

    //for new one 
    //for this game gravity vector is fixed
    gnx = 0.0f; gny = -1.0f; gnz = 0.0f;
    fdist = 256.0f; cdist = 256.0f;

   // if ((whit&15)==0){safePos = walkPos; /*printf("safepos %d \n", whit);*/ }
  //  else if ((whit&15)==15) { walkPos = safePos; printf("resetpos \n"); }

   // //cannot detect a safepos right
    //if (stuckc<=0){ if ((whit&(1|2|4|8)) ==0) { safePos = walkPos; } }
   // else { walkPos = safePos; printf("go safepos %0.2f %0.2f %0.2f \n", safePos.x, safePos.y, safePos.z); }

    whit = 0;
  }//resetbox





  void 
  xWalker::slideMove(xColOb * colob, bool noopt)
  {
    if (colob == 0) { return; }

    gamex::xVec3f temp;
    gamex::xVec3f pos;

    float mvx, mvz; float mvy;
    float cpUp, cpDown; 
         
    //walker2 
      //use sphere collision
      // pass vx vy vz to move 


    mvx = nuPos.x-walkPos.x; mvz = nuPos.z-walkPos.z;
    mvy = nuPos.y-walkPos.y;
  //    if (bCrouch) {crad=20;}

      float ms; ms = cubeRad;
        
      //int whit;
          lastWhit = 0;

      //not checking mvz, mvx : 
      //more expensive linetests but free push by movers (do it based on parameter?)
      //its still less expensive than the old extlinetest..

          if (noopt || mvz>0) 
          {
            pos=walkPos; pos.z+=256; 
            colob->lineTest(&walkPos, &pos, cubeRad, true,-1,true);
            if (colob->bHit) { maxz = getMin(maxz, colob->colPos.z-ms); }
          }//endif

          if (noopt || mvz<0) 
          {
            pos=walkPos; pos.z-=256; 
            colob->lineTest(&walkPos, &pos, cubeRad, true,-1,true);
            if (colob->bHit) { minz = getMax(minz, colob->colPos.z+ms); }
          }//endif


          if (noopt || mvx>0) 
          {
            pos=walkPos; pos.x+=256; 
            colob->lineTest(&walkPos, &pos, cubeRad, true,-1,true);
            if (colob->bHit) { maxx= getMin(maxx, colob->colPos.x-ms); }
          }//endif
          if (noopt || mvx<0) 
          {
            pos=walkPos; pos.x-=256; 
            colob->lineTest(&walkPos, &pos, cubeRad, true,-1,true);
            if (colob->bHit) { minx = getMax(minx, colob->colPos.x+ms); }
          }//endif


          //cpUp=maxy; cpDown=miny;
          cpUp = ceilh;
          cpDown = floorh;
     
          //up and down detector needs to be thinner
          ms=cubeRad;
          pos=walkPos; pos.y+=256;
          colob->lineTest(&walkPos, &pos,feetRad, true,-1,true);
          if (colob->bHit) { //maxy = getMin(maxy, colob->colPos.y - ms); 
           maxy = colob->colPos.y - ms; cpUp = colob->colPos.y; }

          ms=standh;
//           if(bCrouch) {ms=16;}
          pos=walkPos; pos.y-=256;
          colob->lineTest(&walkPos, &pos,feetRad, true,-1,true);
          if (colob->bHit) {// miny = getMax(miny, colob->colPos.y + ms); 
            miny =  colob->colPos.y + ms; cpDown = colob->colPos.y;
            lastWhit |= 1024;
              groundNorm = colob->lastNorm;
              groundSpec = colob->colMesh->lastTri->spec;
            if (checkLmap) { colob->colMesh->lastTri->getUv(colob->colPos, &lmu, &lmv); }
          }//endif
          
          if (noopt==false) { groundh = cpDown; }
       //   ceilh=cpUp; floorh=cpDown;
          //todo -- these fuck up with movers
  
           ceilh = getMin(ceilh, cpUp);
           floorh = getMax(floorh, cpDown);
       

         // cpUp-=16;
         // cpDown+=16;
          if (maxy<cpDown){maxy=cpDown;}
          if (miny>cpUp){miny=cpUp;}

        

          //stuckfix1
          if (minz > maxz) { minz = walkPos.z; maxz = walkPos.z; lastWhit|=128; }
          if (minx > maxx) { minx = walkPos.x; maxx = walkPos.x; lastWhit|=256; }
          if (miny > maxy) { miny = walkPos.y; maxy = walkPos.y; lastWhit|=512; }
/*
        if (noopt){ 
          printf("noopt minmax %0.2f %0.2f   %0.2f %0.2f   %0.2f %0.2f \n", minx,miny, minz,maxz, miny,maxy);
        }
        */

//          gamex::xVec3f tmp; tmp = pos;
          pos = nuPos;
          if (pos.z<minz) { pos.z=minz; lastWhit|=1; }
          if (pos.z>maxz) { pos.z=maxz; lastWhit|=2;}
          if (pos.x<minx) { pos.x=minx; lastWhit|=4;}
          if (pos.x>maxx) { pos.x=maxx; lastWhit|=8;}
          if (pos.y<miny) { pos.y=miny; lastWhit|=16;}
          if (pos.y>maxy) { pos.y=maxy; lastWhit|=32;}


          //hack -- for non moving store the ground height
          //and dont let movers push the walker below ground

          //todo -- this was to detect movers 
          // (collision against map is noopt false  and movers was noopt true)
          // but now its different so need to recheck for player
          if (noopt)
          {
            //printf(" pos.y  %0.2f   %0.2f %0.2f ", pos.y, miny, maxy);
            if (pos.y < (groundh+cubeRad+1))
            { pos.y = groundh+cubeRad+1; }
          }//endif


           colob->lineTest(&walkPos, &pos, cubeRad, true);
           if (colob->bHit) {
              //get stuck
                nuPos = walkPos;
                lastWhit |= 64;
                whit |= lastWhit;
              return;
           }//endif

            whit |= lastWhit;

           nuPos = pos;
    }//slidemove


    void 
    xWalker::doMove(void)
    {
      walkPos = nuPos;
      //pos;
      //nuPos = walkPos;
    }//domove
    
    

    //transform v by q
  static inline void transVec(gamex::xVec3f * v, gamex::xQuat * q)
  {
    float xx, yy, zz;  float xy, yz, xz;  float wx, wy, wz;  float tx, ty, tz;

    xx = q->x * q->x;  yy = q->y * q->y;  zz = q->z * q->z;
    xy = q->x * q->y;  xz = q->x * q->z;
    yz = q->y * q->z;
    wx = q->w * q->x;  wy = q->w * q->y;  wz = q->w * q->z;

    tx = v->x * (0.5f - yy - zz) + v->y * (xy - wz) + v->z * (xz + wy);
    ty = v->x * (xy + wz) + v->y * (0.5f - xx - zz) + v->z * (yz - wx);  
    tz = v->x * (xz - wy) + v->y * (yz + wx) + v->z * (0.5f - xx - yy);

	  v->x = tx * 2.0f;			v->y = ty * 2.0f;			v->z = tz * 2.0f; 
  }//transvec


  void 
  xWalker::moveByColob(xColOb * a)
  {
    if (a==0){return;}
    gamex::xVec3f end;  gamex::xQuat rot;
    end = nuPos - a->pos;
    rot = a->ori;    rot.invert();  
    //printf("movebycolob %0.2f %0.2f %0.2f \n", end.x, end.y,end.z);
     transVec(&end, &rot);
     transVec(&end, &a->nori);  
   // printf("movebycolob2 %0.2f %0.2f %0.2f \n", end.x, end.y,end.z);
    //todo calc change of yaw
     
    end += a->npos;
   /*
      if (end.z<minz) { end.z=minz; }
      if (end.z>maxz) { end.z=maxz; }
      if (end.x<minx) { end.x=minx; }
      if (end.x>maxx) { end.x=maxx; }
      if (end.y<miny) { end.y=miny; }
      if (end.y>maxy) { end.y=maxy; }
*/
      nuPos = end;

      //walkPos = end;
      //nuPos = walkPos;
   // printf("movebycolob3 %0.2f %0.2f %0.2f \n", walkPos.x, walkPos.y, walkPos.z);

    //todo -- check for minmax

    //if (extLineTest(&mpos, &end, r) == false) {   mpos = end; }
  }//movebycolob
