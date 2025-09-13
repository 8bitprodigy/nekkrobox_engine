

#pragma once


extern xSurf * getSurf(int i);

bool justLineTest(float ax, float ay, float az,  float bx, float by, float bz)
{
 gamex::xVec3f v0, v1; 
 v0.setValue(ax, ay, az);   v1.setValue(bx, by, bz);
  wob.lineTest(&v0, &v1, 2.0f, true); 
 return wob.bHit;
}//justtest

gamex::xVec3f lmapPos;
unsigned int lineTestLmapRgb(float ax, float ay, float az,  float bx, float by, float bz,  float * rgba) 
{
  //no lmap loaded -- everythings white 
  if (rawLmap.mw <= 1)
  { 
    if (rgba!=0){ rgba[0]=1.0f; rgba[1]=1.0f; rgba[2]=1.0f; } 
   return 0xFFffFFfe;
  }//endif

 gamex::xVec3f v0, v1; float u, v;  unsigned int ret;
  v0.setValue(ax, ay, az);   v1.setValue(bx, by, bz);

  wob.lineTest(&v0, &v1, 2.0f, false); //true); 

  if (wob.bHit == false) { return 1; }
  if (wob.colMesh->lastTri == 0) { return 0;  }
 
 //to get lmap id from xs
  xSurf *  xs; xs =  getSurf(wob.colMesh->lastTri->grpid);
  if (xs == 0) { return 2; } 

  //return surf rgba instead?
  if (xs->unlit) 
  { 
    if (rgba!=0) 
    {
      rgba[0] = xs->rgba[0];
      rgba[1] = xs->rgba[1];
      rgba[2] = xs->rgba[2];
    }
   // if (rgba!=0){ rgba[0]=1.0f; rgba[1]=1.0f; rgba[2]=1.0f;     } 
    return 0xFFffFFfe; 
  }//endf
  
  //note -- no need to test for null if there was a line hit
  wob.colMesh->lastTri->getUv(wob.colPos, &u, &v);
  lmapPos = wob.colPos;

  int tx, ty;
  tx = int(  rawLmap.mw*u);
  ty = int(  rawLmap.mh*v);
  if (tx<0){return 2;} if (tx >= rawLmap.mw) { return 2; }
  if (ty<0){return 2;} if (ty >= rawLmap.mh) { return 2; } 

 // if (tx<0){tx=0;} if (tx >= rawLmap.mw) { tx = rawLmap.mw-1; }
 // if (ty<0){ty=0;} if (ty >= rawLmap.mh) { ty = rawLmap.mh-1;} 
  ret = rawLmap.getPixel32(tx, ty ,  0xFFffFFff);

  if (rgba != 0)
  {
   //float i; i = 1/255.0f;
   //1/255 = 0.0039215686274509803921568627451;


     rgba[0] =  (float)((ret >> 24) & 0xFF) * 0.0039215686f;
     rgba[1] =  (float)((ret >> 16) & 0xFF) * 0.0039215686f;
     rgba[2] =  (float)((ret >> 8) & 0xFF) * 0.0039215686f;

     //  if (xs->lightAnim) { printf("%d lightanim [%0.2f][%0.2f][%0.2f]\n",gt,xs->rgba[0],xs->rgba[1],xs->rgba[2]); }
     rgba[0] *= xs->rgba[0];
     rgba[1] *= xs->rgba[1];
     rgba[2] *= xs->rgba[2];

   //debug
    //if (gt < 2)
   // { printf("lmap tx %d ty %d  -- [%0.2f][%0.2f][%0.2f]\n",tx,ty, rgba[0], rgba[1],rgba[2]); }


  }//endif

  return ret;
}//getlmaprgb





void getLmapRgba(gamex::xVec3f pos, float * rgba)
{
    unsigned int uc;    unsigned int bc; 
    float upy, dny; float dt; float ut;
    float temp[4] = {1.0f, 1.0f, 1.0f, 1.0f}; 
    float tempb[4]  = {1.0f, 1.0f, 1.0f, 1.0f}; 

    uc = lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y-4096.0f, pos.z, temp);
    dny = lmapPos.y;

    //rgba[0] = temp[0];    rgba[1] = temp[1];    rgba[2] = temp[2];    return;

    bc = lineTestLmapRgb(pos.x, pos.y, pos.z, pos.x, pos.y+4096.0f, pos.z, tempb);
    upy = lmapPos.y;
  
   // rgba[0] = tempb[0];    rgba[1] = tempb[1];    rgba[2] = tempb[2];    return;


    dt = (upy - dny); if (dt==0.0f){dt=0.1f;}
    dt = (pos.y-dny) / dt;
    if (dt > 1.0f) { dt = 1.0f; }
    if (dt < 0.0f) { dt = 0.0f; }
    if (uc<3||bc<3){ dt = 0.5f; }
    ut = 1.0f - dt;

  
    //printf("%d dt %0.2f  \n", gt ,dt );
    
    temp[0] = (ut) * temp[0] + (dt) * tempb[0];
    temp[1] = (ut) * temp[1] + (dt) * tempb[1];
    temp[2] = (ut) * temp[2] + (dt) * tempb[2];

    temp[0] = temp[0] < 0.02f ? 0.02f : temp[0];
    temp[1] = temp[1] < 0.02f ? 0.02f : temp[1];
    temp[2] = temp[2] < 0.02f ? 0.02f : temp[2];

    rgba[0] = temp[0];
    rgba[1] = temp[1];
    rgba[2] = temp[2];



}//getlmaprgba

