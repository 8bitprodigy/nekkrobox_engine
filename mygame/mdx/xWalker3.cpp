

  #include "xWalker3.h"


 xWalker3::xWalker3(void) 
  {
    vx=0;vy=0;vz=0;
    rad=24.0f; feetRad = 16.0f;
    fh =0.0f; ch =0.0f;
    whit = 0;
  }//ctor
  
  
  
  void 
  xWalker3::resetBox(void) 
  {
    fh = pos.y - 256.0f;
    ch = pos.y + 256.0f;
    whit = 0;
  }//resetbox
 
 
 
   void 
   xWalker3::slideMove(xColOb * colob, bool isMover)
   {
    
    colob->closeMoveAdv(&pos, rad, 1.0f, 0, 1,  &vx, &vy, &vz);

    if (isMover == false) { return; }
    
    gamex::xVec3f v0, v1;
    float mag;    float nx,ny,nz;
    gamex::xVec3f ca;    

    //check if inside colob
      v1 = pos; v1.x -= 256;
      colob->lineTest(&pos, &v1, 4, false, -1);
      if (colob->bHit && colob->bBack) {  return; } 

      
      if (colob->getClosest(&nuPos, rad))
      {
          ca = colob->colPos;
             nx = ca.x - nuPos.x;
             ny = ca.y - nuPos.y;
             nz = ca.z - nuPos.z;
             mag = sqrtf(nx*nx + ny*ny + nz*nz);
             if (mag==0.0f) {mag=0.00001f;} 
             nx /= mag;
             ny /= mag;
             nz /= mag;
              nuPos.x = ca.x - nx * rad;
              nuPos.y = ca.y - ny * rad;
              nuPos.z = ca.z - nz * rad;
      }//endif


      gamex::xVec3f p0, p1, pc; 
        p0 = pos;
         p1 = p0;  pc = p0;

          p1.y -= 256.0f;
          pc.y += 256.0f;

       colob->lineTest(&p0, &p1, feetRad, true, -1);
           if (colob->bHit) 
           {
             p1 = colob->colPos;
             if (p1.y>fh) 
              {             
                fh=p1.y;
                whit |= 16;
                groundNorm = colob->lastNorm;
               }//endif2

           }//endif

        colob->lineTest(&p0, &pc, feetRad, true, -1);
           if (colob->bHit) { pc = colob->colPos; if (pc.y<ch) {ch=pc.y;} }


        
   }//slideMove
   
  
   
   void 
   xWalker3::doMove(xColOb * colob)
   {
      float dot;
          //todo -- this should be done with last hit 
           if ((whit&16)>0) 
           {
                  dot = groundNorm.x * vx +
                        groundNorm.y * vy +
                        groundNorm.z * vz;
       
              if (dot < 0.0f)
              {
                vx -= groundNorm.x * dot;
                vy -= groundNorm.y * dot;
                vz -= groundNorm.z * dot;
              }//endif2
           }//endif
   
   
   /*
        //apply mover coord
          if (p1.y < movf) { p1.y = movf; }
        //  if (pc.y < movc) { pc.y =  movc; }
 //printf("mover2 f[%0.2f] c[%0.2f]  [%0.2f ][%0.2f] \n", movf, movc, p1.y, pc.y);
 
      pc.y -= rad;

      //check if on ground?
      float gh; gh = (cy-p1.y);
    //  printf("onground: [%0.2f]  p1[%0.2f] pc[%0.2f] \n", gh, p1.y, pc.y);
      float h; h = 80.0f;
      if (isKeyDown(KEY_C)) { h = rad+8.0f; vy-=1.0f;  }
      ay =  p1.y + h;
      //ay =  p1.y + 80.0f;
      if (ay > pc.y) { ay = pc.y; }
      //todo -- test against floor again?
  
      //stick to floor if not started falling yet
      //(smooth out in display only)
      if (cy > ay && (cy-ay)<120 && vy<=0.0f && vy>-0.5f) { cy =ay;}

      //limit fall down to floor
      if (cy < ay) { cy += (ay-cy)*0.25f; cy=ay; if (vy<0){vy=0;}  }
*/

    //velocity is not changed..
    //only test if mover push would result is in the world

    
      colob->lineTest(&pos, &nuPos, rad, true, -1);
      if (colob->bHit == false) { pos = nuPos; }
      
      nuPos.x = pos.x + vx; 
      nuPos.y = pos.y + vy; 
      nuPos.z = pos.z + vz; 
      
      colob->lineTest(&pos, &nuPos, rad, true, -1);
      if (colob->bHit == false) { pos = nuPos; }
        
   }//doMove
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    