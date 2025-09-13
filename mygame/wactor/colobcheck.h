

#pragma once

//wdhc97_colobvox
#define MAXROCK 512
gamex::xVec3f vecRock[MAXROCK];


//this function needs major cleanup
//but i cannot be bothered
//factor 1.0f or 0.5f 
static int getColobVox(float factor, xColOb * ob, float * size)
{
  gamex::xVec3f v0, v1;
  int i, k, w;  int mw, mh, md;
  float aw;  float awx;
  float iw;  float t;
  int nc;  bool hit;

  gamex::xVec3f pw;
  pw = ob->max - ob->min;
  float d;
  d = pw.x > pw.y ? pw.x : pw.y;
  d = d > pw.z ? d : pw.z;
  //printf("d %0.2f  [%0.2f] \n",d, d/8);

  //aw = d / 8.0f;
  aw = d / 3.0f; ///todo -- set 3.0f from param

  if (factor < 0.5f) { factor = 0.5f; }
  aw *= factor; //fix (check more)

  if (size!=0)
  { *size = aw; }


 // aw = 32.0f;
  awx = aw * 0.5f;
  iw = 1.0f / aw;
  //todo -- need the ob min max to be set for this to work
  mw = ((ob->max.x - ob->min.x) * iw) + 1;
  mh = ((ob->max.y - ob->min.y) * iw) + 1;
  md = ((ob->max.z - ob->min.z) * iw) + 1;

  //printf("mw mh md  %d %d %d \n",mw,mh,md);

  bool test;
  test = false;

  nc = 0;


  float ms;
  ms = 128.0f;
  ms = d;
 
  gamex::xVec3f vt[6];
  int v; int nv;

  vt[0].x = ms;
  vt[1].y = ms;
  vt[2].z = ms;
  vt[3].x = -ms;
  vt[4].y = -ms;
  vt[5].z = -ms;


  //hack for plank
  int num; bool thin;
  num = mw*mh*md;
  thin = false;
  if (mw == 1 && md == 1) { thin = true; }
  if (mw == 1 && mh == 1) { thin = true; }
  if (mh == 1 && md == 1) { thin = true; }
 
  
  for (w = 0;w<md;w+=1)
  {
    for (i=0;i<mh;i+=1)
    {
      for (k=0;k<mw;k+=1)
      {
        v0.x = ob->min.x + k*aw + awx;
        v0.y = ob->min.y + i*aw + awx;
        v0.z = ob->min.z + w*aw + awx;

        hit = true;
        nv = 0;
        for (v=0;v<6;v+=1)
        {
         v1 = v0;
         v1 += vt[v];
    
          t = ob->colMesh->lineTest(&v0, &v1, 1.0f, false, -1, false);
          if (t < 0.0f || t > 1.0f) { continue; }
          nv += 1;
          if (ob->colMesh->bBackHit == false) { hit = false; break; }
        }

        //one hit is not enough proof
        //need to test at least .. 3 times ?
        //also 0 means nothing was hit
        if (nv<3){hit=false;}
        //hack for planks 
        //(thin movers in general)
        if (num<8){hit=true;}
        if (thin) {hit=true;}


        //important
        //make sure bbackhit is reset
        if (hit)
        {
          vecRock[nc] = v0;
          nc+= 1;
          if (nc >= MAXROCK) { return nc; }
          
        }//endif


      }//nextk
    }//nexti
  }//nextw
  
 // if (gt < 3) {printf("%d numcube %d   tests[%d]\n",gt,nc, (mw*mh*md) ); }



  float * raw;
  gamex::xVec3f tr;
  raw = ob->transMat.m;
  for (i=0;i<nc;i+=1)
  {
    tr = vecRock[i];
  
    vecRock[i].x = raw[0] * tr.x + raw[4] * tr.y + raw[8] * tr.z + raw[12];
    vecRock[i].y = raw[1] * tr.x + raw[5] * tr.y + raw[9] * tr.z  + raw[13];
    vecRock[i].z = raw[2] * tr.x + raw[6] * tr.y + raw[10] * tr.z  + raw[14];

    tr = vecRock[i];
   //  xDraw::drawCube3(tr.x,tr.y,tr.z, awx,awx,awx); 

  }//nexti


  return nc;
}//colobcheck


