//#pragma warning (disable : 4786)
#pragma warning (disable : 4996) //we dont care that fopen is considered deprecated (probably the new fopen is unsafe shit anyway)
//#pragma warning (disable : 4101)


#include "xSkel.h"

#include "../../gamex/xGLCommon.h"


xBone::xBone(void) 
  { 
    scale = 1.0f;
    parent = 0;    id = 0; 
    depth = 0;    spec = 0;

    wscale = 1.0f;

    hp = 25.0f;
    //hp = 5.0f;
   // hp = 1.0f;
    //hp = 15.0f;

    dmgFactor = 1.0f;

    dmgTime = 0;

    matter = -1; //default is dont care (use actors matter)

    flag = 1; //default flag
    
  }//ctorbone


xSkel::xSkel(void) 
{ 
  scale = 1.0f; 
  vecBone = 0;   vecVert = 0; 
  numBone = 0;   numVert = 0;  
  bRigid = false;
  bCopied = false;

  rad = 128.0f;

}//ctorskel


xSkel::~xSkel(void) { clear(); }

void 
xSkel::clear(void)
  { 
   if (vecBone != 0) { delete [] vecBone; } vecBone = 0; numBone = 0;
   if (bCopied == false) { if (vecVert != 0) { delete [] vecVert; }  }  
   vecVert = 0; numVert = 0; 
   bCopied = false;

   //need to reset these before calculating skin
   pos = 0.0f; ori.reset();   scale = 1.0f;
  }//clear



void 
xSkel::update(void)
  {
    int i; 
    xBone * a;    xBone * p;    float * mat;
    gamex::xMat * pmat;    gamex::xQuat * pori;
//    float pscale;
    gamex::xVec3f pscale;
    gamex::xMat tempMat;

    min = pos - rad;
    max = pos + rad;
    
    mat = baseMat.m;
    ori.setMatrix(mat);
      
        mat[12] = pos.x;      mat[13] = pos.y;       mat[14] = pos.z;

        mat[0] *= scale.x;    mat[1] *= scale.x;     mat[2] *= scale.x;        
        mat[4] *= scale.y;    mat[5] *= scale.y;     mat[6] *= scale.y;
        mat[8] *= scale.z;    mat[9] *= scale.z;     mat[10]*= scale.z;

        /*
        mat[0] *= scale;    mat[1] *= scale;     mat[2]  *= scale;        
        mat[4] *= scale;    mat[5] *= scale;     mat[6]  *= scale;
        mat[8] *= scale;    mat[9] *= scale;     mat[10] *=scale;
          */

      for (i = 0; i < numBone; i+=1)
      {
        a = &vecBone[i];
        
        if (a->depth <= 0)  //no parent bone: use root as parent
        {     pmat = &baseMat;  pscale = scale;     pori = &ori;  }
        else
        {  p = &vecBone[a->parent];     pmat = &p->transMat;   pori = &p->wori; pscale = p->wscale;  }
        
          mat = tempMat.m; 
          a->ori.setMatrix(mat);
          mat[12] = a->pos.x;            mat[13] = a->pos.y;            mat[14] = a->pos.z;

          mat[0] *= a->scale.x;          mat[1] *= a->scale.x;          mat[2] *= a->scale.x;  
          mat[4] *= a->scale.y;          mat[5] *= a->scale.y;          mat[6] *= a->scale.y;    
          mat[8] *= a->scale.z;          mat[9] *= a->scale.z;          mat[10] *= a->scale.z;

          //option for invisible bones? (use 0 for scale?)

          /*
          mat[0] *= a->scale;          mat[1] *= a->scale;          mat[2]  *= a->scale;  
          mat[4] *= a->scale;          mat[5] *= a->scale;          mat[6]  *= a->scale;    
          mat[8] *= a->scale;          mat[9] *= a->scale;          mat[10] *= a->scale;
          */

          gamex::xMat::multMatrix(pmat, &tempMat,  &(a->transMat));
         
          //ori and position for attachments
          a->wori = *pori;
          a->wori.mul(a->ori);
          a->wori.normalise();
          a->wpos.setValue(a->transMat.m[12], a->transMat.m[13], a->transMat.m[14]);

          //a->wscale = a->scale * pscale;

          a->wscale.x = a->scale.x * pscale.x; 
          a->wscale.y = a->scale.y * pscale.y; 
          a->wscale.z = a->scale.z * pscale.z; 
          
          //matrix for vertices
          gamex::xMat::multMatrix(&(a->transMat), &(a->skinMat), &(a->vertMat));      

          //calc aabb
          if (min.x > a->wpos.x) { min.x = a->wpos.x; }        
          if (min.y > a->wpos.y) { min.y = a->wpos.y; }        
          if (min.z > a->wpos.z) { min.z = a->wpos.z; }        
          if (max.x < a->wpos.x) { max.x = a->wpos.x; }        
          if (max.y < a->wpos.y) { max.y = a->wpos.y; }        
          if (max.z < a->wpos.z) { max.z = a->wpos.z; }  
      }//nexti

      //todo -- dont use fixed
      min -= 8.0f;
      max += 8.0f;

  }//update


static xBone fakeBone;

xBone * 
xSkel::getBone(int i)
{
  if(i<0||i>=numBone) { return &fakeBone; }
  return &vecBone[i];
}//getbone

void 
xSkel::setBoneFlag(int num, int * vec, int flag)
{
  int i; xBone * a;
  for (i=0;i<num;i+=1)
  {
    a = getBone(vec[i]);
    a->flag = flag;
  }//nexti

}//setboneflag


/*
void 
xSkel::applyScale(float scale)
{
  int i; xBone * a;
  for (i=0;i<numBone;i+=1)
  {
    a = &vecBone[i];
    a->pos.x *= scale;
    a->pos.y *= scale;
    a->pos.z *= scale;
  }//nexti

  xSkVert * xs;
  for (i=0;i<numVert;i+=1)
  {
    xs = &vecVert[i];
    xs->pos.x /= scale;
    xs->pos.y /= scale;
    xs->pos.z /= scale; 
  }//nexti
}//applyscale
*/

void 
xSkel::applySkinMesh(xMdx4 * mesh, int numv)
  {
    int i; int k; float wt;
    xSkVert * a;    xBone * b;    float * mat;
    float rx, ry, rz;      mVertx * vec;    gamex::xVec3f * vp;
    
    vec = mesh->vecVert;
    if (numv>numVert){numv=numVert;} //error but whatever


    //todo -- add rigid opt here as well


      for (i = 0; i < numv; i+=1)
      {
        a = &(vecVert[i]);        
        vp = &(vec[i].pos);

        rx = a->pos.x;   ry = a->pos.y;    rz = a->pos.z;     

        if (a->numbone == 1)
        {
          b = &(vecBone[a->bone[0]]);
          mat = b->vertMat.m;

          vp->x = mat[0] * rx + mat[4] * ry + mat[8] * rz + mat[12];  
          vp->y = mat[1] * rx + mat[5] * ry + mat[9] * rz + mat[13];  
          vp->z = mat[2] * rx + mat[6] * ry + mat[10] * rz + mat[14];  
        }
        else
        {
          //untested
          //max 4 bone per vertex, weights add up to 1.0 (normalised)
          vp->x = 0.0f; vp->y = 0.0f; vp->z = 0.0f;
          for (k=0;k<a->numbone;k+=1)
          {
            b = &(vecBone[a->bone[k]]);
            wt =  a->weight[k];
            mat = b->vertMat.m;
            vp->x += (mat[0] * rx + mat[4] * ry + mat[8] * rz + mat[12]) * wt;  
            vp->y += (mat[1] * rx + mat[5] * ry + mat[9] * rz + mat[13]) * wt;  
            vp->z += (mat[2] * rx + mat[6] * ry + mat[10] * rz + mat[14]) * wt; 
          }//nextk
        }//endif

      }//nexti    
  }//applyskinmesh


void xSkel::applySkin(gamex::xVec3f * vec, int num)
  {
    int i; int k; float wt;
    xSkVert * a;    xBone * b;    float * mat;
    float rx, ry, rz;     gamex::xVec3f * vp;        

    //if (num>0 && numVert > num) { num = numVert; } //nah this precaution removes LOD from the picture
    if (num>numVert){num=numVert;} //num is just max vert stored

    //is it better to store all bone matrices locally?
    //no1 problem is the number of bones
    //as creating a vector with new will use the heap



   //todo -- there might be lod added later .. ?
   // but thats just giving this a smaller num to work with 
    if (bRigid)
    {
      for (i = 0; i < num; i+=1)
      {
        a = &(vecVert[i]);       
        vp = &(vec[i]);

         rx = a->pos.x;   ry = a->pos.y;    rz = a->pos.z;     

         mat = (vecBone[a->bone[0]]).vertMat.m;

         vp->x = mat[0] * rx + mat[4] * ry + mat[8] * rz + mat[12];  
         vp->y = mat[1] * rx + mat[5] * ry + mat[9] * rz + mat[13];  
         vp->z = mat[2] * rx + mat[6] * ry + mat[10] * rz + mat[14]; 
      }//nexti

      return;
    }//endif



      for (i = 0; i < num; i+=1)
      {
        a = &(vecVert[i]);       
        vp = &(vec[i]);

        rx = a->pos.x;   ry = a->pos.y;    rz = a->pos.z;     
        
          //max 4 bone per vertex, weights add up to 1.0 (normalised)
          vp->x = 0.0f; vp->y = 0.0f; vp->z = 0.0f;
          for (k=0;k<a->numbone;k+=1)
          {
            b = &(vecBone[a->bone[k]]);
            wt =  a->weight[k];
            mat = b->vertMat.m;
            vp->x += (mat[0] * rx + mat[4] * ry + mat[8] * rz + mat[12]) * wt;  
            vp->y += (mat[1] * rx + mat[5] * ry + mat[9] * rz + mat[13]) * wt;  
            vp->z += (mat[2] * rx + mat[6] * ry + mat[10] * rz + mat[14]) * wt; 
          }//nextk

      }//nexti          
  }//applyskin


void 
xSkel::convertToRigid(void)
{
  //for now assume that the first weight is the highest ..? 
   // nah they be exported all over the place
  int i; xSkVert * a;
  for (i=0;i<numVert;i+=1)
  {
    a = &vecVert[i];
    //for now assuming numbone is 2
    //printf("weights [%0.2f][%0.2f]\n", a->weight[0], a->weight[1]);
    if (a->weight[0] < a->weight[1])
    { a->weight[0] = a->weight[1]; a->bone[0] = a->bone[1]; }

    a->numbone = 1;  
  }//nexti
  bRigid = true;

}//torigid


void 
xSkel::applyNorm( gamex::xVec3f * vec, int num)
{ 
  xSkVert * a;    xBone * b; int i;
  int k; float wt;
  float rx, ry, rz;  
//  gamex::xVec3f * vn;
  gamex::xVec3f * vo;  float * mat;
  
  //if (num>0 && numVert > num) { num = numVert; }
  if (num>numVert){num=numVert;} //num is just max vert stored

  if (bRigid)
  {
    for (i=0;i<num;i+=1)
    {
      a = &(vecVert[i]);     
      vo = (&vec[i]);

      rx = a->norm.x;   ry = a->norm.y;    rz = a->norm.z;     
      b = &(vecBone[a->bone[0]]); 
        mat = b->vertMat.m;

        vo->x = mat[0] * rx + mat[4] * ry + mat[8] * rz ;  
        vo->y = mat[1] * rx + mat[5] * ry + mat[9] * rz ;  
        vo->z = mat[2] * rx + mat[6] * ry + mat[10] * rz ;  
    }//nexti
    return;  
  }//endif



  for (i=0;i<num;i+=1)
  {
    a = &(vecVert[i]);     
    vo = (&vec[i]);

    rx = a->norm.x;   ry = a->norm.y;    rz = a->norm.z;     


      //max 4 bone per vertex, weights add up to 1.0 (normalised)
      vo->x = 0.0f; vo->y = 0.0f; vo->z = 0.0f;
      for (k=0;k<a->numbone;k+=1)
      {
        b = &(vecBone[a->bone[k]]);
        wt =  a->weight[k];
        mat = b->vertMat.m;
        vo->x += (mat[0] * rx + mat[4] * ry + mat[8] * rz) * wt;  
        vo->y += (mat[1] * rx + mat[5] * ry + mat[9] * rz) * wt;  
        vo->z += (mat[2] * rx + mat[6] * ry + mat[10] * rz) * wt; 
      }//nextk

  }//nexti 
 
}//applynorm









void xSkel::applySkinWobbly(gamex::xVec3f * vec, int num)
  {
    int i; int k; float wt;
    xSkVert * a;    xBone * b;    float * mat;
    float rx, ry, rz;     gamex::xVec3f * vp;        

    //if (num>0 && numVert > num) { num = numVert; } //nah this precaution removes LOD from the picture
    if (num>numVert){num=numVert;} //num is just max vert stored

   //todo -- there might be lod added later .. ?
   // but thats just giving this a smaller num to work with 
    if (bRigid)
    {
      for (i = 0; i < num; i+=1)
      {
        a = &(vecVert[i]);       
        vp = &(vec[i]);

         rx = a->pos.x;   ry = a->pos.y;    rz = a->pos.z;     

         b = &(vecBone[a->bone[0]]);
         mat = b->vertMat.m;

         vp->x = floorf((mat[0] * rx + mat[4] * ry + mat[8] * rz + mat[12]) * 4.0f) *0.25f;  
         vp->y = floorf((mat[1] * rx + mat[5] * ry + mat[9] * rz + mat[13]) * 4.0f) *0.25f;  
         vp->z = floorf((mat[2] * rx + mat[6] * ry + mat[10] * rz + mat[14]) * 4.0f) *0.25f; 
      }//nexti

      return;
    }//endif



      for (i = 0; i < num; i+=1)
      {
        a = &(vecVert[i]);       
        vp = &(vec[i]);

        rx = a->pos.x;   ry = a->pos.y;    rz = a->pos.z;     
        
          //max 4 bone per vertex, weights add up to 1.0 (normalised)
          vp->x = 0.0f; vp->y = 0.0f; vp->z = 0.0f;
          for (k=0;k<a->numbone;k+=1)
          {
            b = &(vecBone[a->bone[k]]);
            wt =  a->weight[k];
            mat = b->vertMat.m;
            vp->x += (mat[0] * rx + mat[4] * ry + mat[8] * rz + mat[12]) * wt;  
            vp->y += (mat[1] * rx + mat[5] * ry + mat[9] * rz + mat[13]) * wt;  
            vp->z += (mat[2] * rx + mat[6] * ry + mat[10] * rz + mat[14]) * wt; 
          }//nextk

          vp->x = floorf(vp->x);
          vp->y = floorf(vp->y);
          vp->z = floorf(vp->z);

      }//nexti          
  }//applyskin






/*
void 
xSkel::applyNorm(gamex::xVec3f * vecNorm, gamex::xVec3f * vecOut, int num)
{ 
  xSkVert * a;    xBone * b; int i;
  gamex::xVec3f * vn; gamex::xVec3f * vo;  float * mat;
  if (num>numVert){num=numVert;} //num is just max vert stored
  for (i=0;i<num;i+=1)
  {
    a = &(vecVert[i]);     b = &(vecBone[a->bone[0]]);
    vn = (&vecNorm[i]);    vo = (&vecOut[i]);
    mat = b->vertMat.m;
    
    vo->x = mat[0] * vn->x + mat[4] * vn->y + mat[8] * vn->z;
    vo->y = mat[1] * vn->x + mat[5] * vn->y + mat[9] * vn->z;
    vo->z = mat[2] * vn->x + mat[6] * vn->y + mat[10] * vn->z;
  }//nexti 
 
}//applynorm
*/
 
/*
void 
xSkel::calcMinMax(void)
{
  
  //need to calc without worldpos, worldori
  xBone * a;  int i;
  min = 999999.0f;
  max = -999999.0f;

  for (i = 0; i < numBone; i+=1)
  {
    a = &vecBone[i];
    if (min.x > a->wpos.x) { min.x = a->wpos.x; }        
    if (min.y > a->wpos.y) { min.y = a->wpos.y; }        
    if (min.z > a->wpos.z) { min.z = a->wpos.z; }        
    if (max.x < a->wpos.x) { max.x = a->wpos.x; }        
    if (max.y < a->wpos.y) { max.y = a->wpos.y; }        
    if (max.z < a->wpos.z) { max.z = a->wpos.z; }        
  }//nexti

  min -= 4;
  max += 4;


   int i; 
    xBone * a;    xBone * p;    float * mat;
    gamex::xMat * pmat;    gamex::xQuat * pori;
    gamex::xMat tempMat;
    gamex::xMat bmat;
    gamex::xQuat bori;

    min = 999999.0f;
    max = -999999.0f;

    mat = bmat.m;
        mat[0] *= scale.x;    mat[1] *= scale.x;     mat[2] *= scale.x;        
        mat[4] *= scale.y;    mat[5] *= scale.y;     mat[6] *= scale.y;
        mat[8] *= scale.z;    mat[9] *= scale.z;     mat[10] *=scale.z;
             
      for (i = 0; i < numBone; i+=1)
      {
        a = &vecBone[i];
        
        if (a->depth <= 0)  //no parent bone: use root as parent
        {   pmat = &bmat;   pori = &bori;    }
        else
        {  p = &vecBone[a->parent];     pmat = &p->transMat;   pori = &p->wori;  }
        
          mat = tempMat.m; 
          a->ori.setMatrix(mat);
          mat[12] = a->pos.x;            mat[13] = a->pos.y;            mat[14] = a->pos.z;
          mat[0] *= a->scale.x;          mat[1] *= a->scale.x;          mat[2] *= a->scale.x;  
          mat[4] *= a->scale.y;          mat[5] *= a->scale.y;          mat[6] *= a->scale.y;    
          mat[8] *= a->scale.z;          mat[9] *= a->scale.z;          mat[10] *= a->scale.z;

          gamex::xMat::multMatrix(pmat, &tempMat,  &(a->transMat));
         
          //ori and position for attachments
          a->wori = *pori;
          a->wori.mul(a->ori);
          a->wori.normalise();
          a->wpos.setValue(a->transMat.m[12], a->transMat.m[13], a->transMat.m[14]);

          if (min.x > a->wpos.x) { min.x = a->wpos.x; }        
          if (min.y > a->wpos.y) { min.y = a->wpos.y; }        
          if (min.z > a->wpos.z) { min.z = a->wpos.z; }        
          if (max.x < a->wpos.x) { max.x = a->wpos.x; }        
          if (max.y < a->wpos.y) { max.y = a->wpos.y; }        
          if (max.z < a->wpos.z) { max.z = a->wpos.z; }  
/*
          float r;
          r = 8.0f;

      
          if (min.x > a->wpos.x-r) { min.x = a->wpos.x-r; }        
          if (min.y > a->wpos.y-r) { min.y = a->wpos.y-r; }        
          if (min.z > a->wpos.z-r) { min.z = a->wpos.z-r; }        
          if (max.x < a->wpos.x+r) { max.x = a->wpos.x+r; }        
          if (max.y < a->wpos.y+r) { max.y = a->wpos.y+r; }        
          if (max.z < a->wpos.z+r) { max.z = a->wpos.z+r; } 

          //matrix for vertices
        //  gamex::xMat::multMatrix(&(a->transMat), &(a->skinMat), &(a->vertMat));       
      }//nexti

     //// min += pos;
     // max += pos;

      //all bones have same radius
      min -= 2.0f;
      max += 2.0f;

}//calcmin
*/


// memory friendly copy: only store the pointer to vecVert, indicate this skeleton is not the sole owner (so it doesnt get cleared)
//of course if you attempt to use the copied one after it was deleted you will crash as that will be not intended use
//(optional) for now as in the age of 2 giga rams minimum its not something to worry about (about 50kb extra per character)

void 
xSkel::copySkel(xSkel * skel, bool deepCopy)
  {
    clear();

    pos = skel->pos;    ori = skel->ori;    scale = skel->scale;
    //baseMat = skel->baseMat; //autogen, no need for copy

    numBone = skel->numBone;
    vecBone = new xBone[numBone];
    //we dont store any pointers in them so we can do this safely
    memcpy(vecBone, skel->vecBone, numBone*sizeof(xBone));
   

    numVert = skel->numVert;
    
    if (deepCopy)
    {  vecVert = new xSkVert[numVert];
      memcpy(vecVert, skel->vecVert, numVert*sizeof(xSkVert));
    } else  {  vecVert = skel->vecVert;   bCopied = true; }

    bRigid = skel->bRigid;
  }//getcopy



void 
xSkel::readMem(void * mem, int i, int memsize)
{
  char * ptr;
  ptr = (char *) mem;

  int k;
  xBone * a;
    
  clear(); //get rid of old data

    i += 12; //skip identifier
    memcpy(&numBone, ptr+i, 4); i += 4;
    memcpy(&numVert, ptr+i, 4); i += 4;
    i += 16; //skip reserved (16 bytes)
  
    vecBone = new xBone[numBone];
    vecVert = new xSkVert[numVert];
    
    //SKIN POSE
      for (k = 0; k < numBone; k+=1)
      {
        a = &vecBone[k];
        memcpy(&a->id, ptr+i, 4); i+=4; 
        memcpy(&a->parent, ptr+i, 4); i+=4; 
        memcpy(&a->depth, ptr+i, 4); i+=4; 
        memcpy(&a->pos, ptr+i, 12); i+=12; 
        memcpy(&a->ori, ptr+i, 16); i+=16; 
       // printf("bone %d -  %d %d %d \n", k, a->id, a->parent, a->depth);
        i += 12; //skip scale
        memcpy(&a->min, ptr+i, 12); i+=12; 
        memcpy(&a->max, ptr+i, 12); i+=12; 
        //min max fix
        float t; 
        if (a->max.x < a->min.x) { t= a->max.x; a->max.x =a->min.x; a->min.x=t; }
        if (a->max.y < a->min.y) { t= a->max.y; a->max.y =a->min.y; a->min.y=t; }
        if (a->max.z < a->min.z) { t= a->max.z; a->max.z =a->min.z; a->min.z=t; }
        //a->skinPos = a->pos;
       // a->skinOri = a->ori;

        a->scale = 1.0f;     
      }//nexti

     i += 8; //skip 8 bytes "SKINPAR"+0

    //VERTEX WEIGHTS
      memcpy(vecVert, ptr+i, sizeof(xSkVert)*numVert); i+=  sizeof(xSkVert)*numVert;
    
    //GENERATE SKIN POSE
    //note: if the skeleton is not valid we are gonna crash here

      //important -- reset skeleton pos before calculating
      pos = 0.0f; ori.reset();   scale = 1.0f;
      update();

      for (k = 0; k < numBone; k+=1)
      {
        a = &vecBone[k];
        a->makeSkinMat(a->wpos, a->wori);

        a->skinPos = a->wpos;
        a->skinOri = a->wori;
      }//nexti2

      bRigid = true;
      for (k=0;k<numVert;k+=1)
      {
        if (vecVert[k].numbone > 1){ bRigid = false; break;}
      }//nextk

     // printf("xskel rigid ? %d \n", (bRigid?1:0));

}//readmemv2


void 
xSkel::applyScale(float s)
{
  xBone * a;
  int k; int i;
  for (k = 0; k < numBone; k+=1)
  {
    a = &vecBone[k];
    a->pos *= s;
    a->wpos *= s;
    a->min *= s;
    a->max *= s;
  }//nextk

  for (i=0;i<numVert;i+=1)
  {
    vecVert[i].pos *= s;
  }

      //reset before calculating skinmat
      pos = 0.0f; ori.reset();   scale = 1.0f;
      update();

      for (k = 0; k < numBone; k+=1)
      {
        a = &vecBone[k];
        a->makeSkinMat(a->wpos, a->wori);

        a->skinPos = a->wpos;
        a->skinOri = a->wori;
      }//nexti2

}//applyscale



void
xSkel::loadFile(std::string fname)
  {
    //use readmemv2 for all
    //no fileid
    //store bone aabb size (?)
        
    char * data;  FILE * f; int size;

      f = fopen(fname.c_str(), "rb");
      if (f == 0) { return; }
      fseek(f, 0, SEEK_END);
      size = ftell(f);
      fseek(f, 0, SEEK_SET);
      data = (char*) malloc(size);
      fread(data, size, 1, f);
      fclose(f);


       readMem(data, 0, size);
     //   readMem(data, 12, size); //skip offset inside readmem instead

    free(data);

    /*
    std::string fid;
    char fileid[13];

    FILE * file;
      file = fopen(fname.c_str(), "rb");
      if (file == 0) { printf("File not found: %s \n",fname.c_str());  return; } //todo -- error message
      
      //FILEID
        fread(fileid, 12, 1, file);
        fileid[12] = 0; //fix for old format
        fid = fileid;
        
        //v1 is no longer supported (i dont even know where the exporter is anymore)
        if (fid == "SKELBINF0001") {  }
        else if (fid == "SKELBINF002") { readSkelV2(file); }
        else { printf("xskel: invalid header %s \n", fid.c_str());  fclose(file); return; }

      fclose(file);
      */
  }//loadskel
  
  /*
void
xSkel::readSkelV2(FILE * file)
  {
    int i;    xBone * a;

    clear(); //get rid of old data
    
    fread(&numBone, 4,1, file);
    fread(&numVert, 4,1, file);
    fseek ( file , 16 , SEEK_CUR); //skip reserved (16 bytes)

    //printf("Readskelv2 %d %d \n", numBone, numVert);

    vecBone = new xBone[numBone];
    vecVert = new xSkVert[numVert];
    
    //SKIN POSE
      for (i = 0; i < numBone; i++)
      {
        a = &vecBone[i];
        fread(&a->id, 4, 1, file);
        fread(&a->parent, 4, 1, file);    
        fread(&a->depth, 4, 1, file);
        fread(&a->pos, 12, 1, file);
        fread(&a->ori, 16, 1, file);  
        fseek(file , 12 , SEEK_CUR); //skip scale
        a->scale = 1.0f;
        
      }//nexti


     fseek ( file , 8 , SEEK_CUR); //skip 8 bytes "SKINPAR"+0

    //VERTEX WEIGHTS
      fread(vecVert, numVert, sizeof(xSkVert), file);
    
    //GENERATE SKIN POSE
    //note: if the skeleton is not valid we are gonna crash here

      update(); //set bone matrices       
      for (i = 0; i < numBone; i++)
      { a = &vecBone[i]; a->makeSkinMat(a->wpos, a->wori); }
  }//readskelv2
*/


xBoneAnim::xBoneAnim(void) 
{
  numBone = 0; 
  numFrame = 0; 
  vecFrame = 0; 
  //flagLock = 0;
  //revLock = 0xFFffFFff;
  animFlag = 0xFFffFFff;
}//ctor

void 
xBoneAnim::resetLock(void)
{
  //flagLock = 0;
  //revLock = 0xFFffFFff;
  animFlag = 0xFFffFFff;
}//resetlock


xBoneAnim::~xBoneAnim(void)
{ clear(); } 

void 
xBoneAnim::clear(void)
  {
    if (vecFrame != 0) { delete [] vecFrame; } vecFrame = 0;
    numBone = 0; numFrame = 0;
  }//clear

/*
void 
xBoneAnim::applyScale(float s)
{
  int num; int i; xBoneFrame * a;

  num = numFrame * numBone;
  for (i=0;i<num;i+=1)
  {
    a = &vecFrame[i];
    a->pos.x *= s;
    a->pos.y *= s;
    a->pos.z *= s;
  }//nexti

}//applyscale
*/

void 
xBoneAnim::applyFrame(int frame, xSkel * skel)
  {
//   if (frame < 0 || frame >= numFrame) { printf("Warning: Frame out of range %d \n", frame); return; }
   if (frame < 0 || frame >= numFrame) { return; }
//   if (skel->numBone < numBone) { return; } //skel not init 
    if (skel->numBone < numBone) { printf("applyframe -- skel numbone mismatch %d %d \n",skel->numBone, numBone); return; }

    int k, i;      xBone * a;    xBoneFrame * f;    xBone * vec;
    vec = skel->vecBone;    k = frame * numBone;

      for (i = 0; i < numBone; i+=1)
      { 
        //if (i<32&& ((1<<i)&flagLock)!=0){ continue;}
        a = &(vec[i]); 
        if ((a->flag & animFlag)==0){continue; }
        f = &(vecFrame[k + i]);
        a->pos = f->pos;        
        a->ori = f->ori;
        a->scale = f->scale;
      }//nexti
  }//applyframe


  


void 
xBoneAnim::applyFrame2(float frame, xSkel * skel)
  {
//    if (frame < 0 || frame >= numFrame) { printf("applyframe2 -- frame out of range %0.2f \n", frame); return; }
    if (frame < 0 || frame >= numFrame) {  return; }
    if (skel->numBone < numBone) { printf("applyframe2 -- skel numbone mismatch %d %d \n",skel->numBone, numBone); return; }

    float u;    int sf, nf;     int k, i, w;  
    xBone * a;    xBoneFrame * f;    xBoneFrame * f2;    xBone * vec;

    //startframe nextframe
    sf = (int) floor(frame);
    u = frame - sf;
    //if (u == 0.0f) { applyFrame(sf, skel); return; }
    nf = sf + 1;
    if (nf >= numFrame) {nf -= numFrame; } //assuming animation loops 

    vec = skel->vecBone;
      
      k = sf * numBone;      w = nf * numBone; 
      
      for (i = 0; i < numBone; i+=1)
      {

      //  if (i<32&& ((1<<i)&flagLock)!=0){ continue;}
        a = &(vec[i]);       
        if ((a->flag & animFlag)==0){continue; }

        f = &(vecFrame[k + i]);
        f2 = &(vecFrame[w + i]);
     
        //a->pos = f.pos + (f2.pos - f.pos) * u;
        a->pos.x = f->pos.x + (f2->pos.x - f->pos.x) * u;
        a->pos.y = f->pos.y + (f2->pos.y - f->pos.y) * u;
        a->pos.z = f->pos.z + (f2->pos.z - f->pos.z) * u;

        a->scale.x = f->scale.x + (f2->scale.x - f->scale.x) * u;
        a->scale.y = f->scale.y + (f2->scale.y - f->scale.y) * u;
        a->scale.z = f->scale.z + (f2->scale.z - f->scale.z) * u;
        


        //a.ori.nlerp(f.ori, f2.ori, u);
        a->ori.nlerp(f->ori, f2->ori, u);
      }//nexti
  }//applyframe2


void 
xBoneAnim::blendFrame(float frame, xSkel * skel, float t)
{
    if (frame < 0 || frame >= numFrame) { printf("Warning: Frame out of range %0.2f \n", frame); return; }
    
    float u;    int sf, nf;     int k, i, w;  
    xBone * a;    xBoneFrame * f;    xBoneFrame * f2;    xBone * vec;

    //startframe nextframe
    sf = (int) floor(frame);
    u = frame - sf;
    //if (u == 0.0f) { applyFrame(sf, skel); return; }
    nf = sf + 1;
    if (nf >= numFrame) {nf -= numFrame; } //assuming animation loops 

    vec = skel->vecBone;
      
      k = sf * numBone;      w = nf * numBone; 
      
      float ax,ay,az;
      gamex::xQuat xo;

      for (i = 0; i < numBone; i+=1)
      {
        //yet new flag lock (for 32+ bones)
        //individual flag for each bone

     //   if (i<32&& ((1<<i)&flagLock)!=0){ continue;}
        //flaglock now works in reverse -- only move flagged 
     //   if (((1<<i)&revLock)==0){ continue;}
        a = &(vec[i]);       
 
        if ((a->flag & animFlag)==0){continue; }

        f = &(vecFrame[k + i]);
        f2 = &(vecFrame[w + i]);
     
        ax = f->pos.x + (f2->pos.x - f->pos.x) * u;
        ay = f->pos.y + (f2->pos.y - f->pos.y) * u;
        az = f->pos.z + (f2->pos.z - f->pos.z) * u;

        a->pos.x += (ax-a->pos.x)*t;
        a->pos.y += (ay-a->pos.y)*t;
        a->pos.z += (az-a->pos.z)*t;

        xo.nlerp(f->ori, f2->ori, u);
        a->ori.nlerp(a->ori, xo, t);
      }//nexti

}//blendframe



void 
xBoneAnim::loadMem(void * mem, int i, int memsize)
{
  readMem(mem, i, memsize);
}//loadmem

void 
xBoneAnim::readMem(void * mem, int i, int memsize)
{
  int num;
  char * ptr;
  ptr = (char *) mem;

    clear();

    i += 12;  //skip identifier (for now)
    memcpy(&numBone, ptr+i, 4); i += 4;
    memcpy(&numFrame, ptr+i, 4); i += 4;
    
    i += 16; //skip reserved
    
    num = numBone * numFrame;

    vecFrame = new xBoneFrame[num];
    memcpy(vecFrame, ptr+i, sizeof(xBoneFrame) * num); i += sizeof(xBoneFrame) * num;

}//readmem

void 
xBoneAnim::applyScale(float s)
{
  int i; int num; xBoneFrame * f; 
   num = numBone * numFrame;
  for (i=0;i<num;i+=1)
  {
    f = &vecFrame[i];
    f->pos *= s;
   // f->scale *= s;
  }//nexti

}//applyscale


void 
xBoneAnim::loadFile(std::string fname)
  {
    FILE * file;
      file = fopen(fname.c_str(), "rb");
      if (file == 0) { printf("File not found: %s \n",fname.c_str());  return; } //todo -- error message
      readAnim(file);
    fclose(file);
  }//loadanim

void 
xBoneAnim::readAnim(FILE * file)
  {
    int num;

    clear();

    fseek(file , 12 , SEEK_CUR); //skip identifier (for now)
    fread(&numBone, 4, 1, file);
    fread(&numFrame, 4, 1, file);
    fseek(file , 16 , SEEK_CUR); //skip reserved

    num = numBone * numFrame;

    vecFrame = new xBoneFrame[num];
    fread(vecFrame, sizeof(xBoneFrame), num, file);
 
  }//readanim
  
  
void 
xBone::getLocalPos(float ax, float ay, float az, gamex::xVec3f * ret)
{
  if (ret == 0){ return;}
//  if (wscale <= 0) { return; }
  if (wscale.x <= 0.0f || wscale.y <= 0.0f || wscale.z <= 0.0f) { return; }

  float * raw;   float rx, ry, rz;
//  float invscale;

  raw = transMat.m;
  rx = ax - raw[12];  ry = ay - raw[13];  rz = az - raw[14];

  ax = raw[0] * rx + raw[1] * ry + raw[2] * rz;
  ay = raw[4] * rx + raw[5] * ry + raw[6] * rz;
  az = raw[8] * rx + raw[9] * ry + raw[10] * rz;

 //  invscale = 1.0f / (wscale);  
//   ax *= invscale;     ay *= invscale;      az *= invscale;
  //no idea if this is any good
   ax /= wscale.x;
   ay /= wscale.y;
   az /= wscale.z;

   ret->x = ax;    ret->y = ay;    ret->z = az;

}//getlocal

void 
xBone::makeSkinMat(gamex::xVec3f &p, gamex::xQuat &o)
  {

    //reference
    //https://github.com/openfl/openfl-native/blob/master/flash/geom/Matrix3D.hx
        
    float * raw;    float d;    
      raw = skinMat.m;      o.setMatrix(raw);
      raw[12] = p.x;      raw[13] = p.y;      raw[14] = p.z;
   
      //determinant      
      d = -1 * ((raw[0] * raw[5] - raw[4] * raw[1]) * (raw[10] * raw[15] - raw[14] * raw[11])
      - (raw[0] * raw[9] - raw[8] * raw[1]) * (raw[6] * raw[15] - raw[14] * raw[7])
      + (raw[0] * raw[13] - raw[12] * raw[1]) * (raw[6] * raw[11] - raw[10] * raw[7])
      + (raw[4] * raw[9] - raw[8] * raw[5]) * (raw[2] * raw[15] - raw[14] * raw[3])
      - (raw[4] * raw[13] - raw[12] * raw[5]) * (raw[2] * raw[11] - raw[10] * raw[3])
      + (raw[8] * raw[13] - raw[12] * raw[9]) * (raw[2] * raw[7] - raw[6] * raw[3]));
      
      //is it invertible -- in theory this is not supposed to happen because the way we made the matrix
      if (((fabs(d)) > 0.00000000001f) == false) { printf("warning -- determinant problem [%f] [%f] \n", d, abs(d) ); return; }
      
      //invert the matrix
      d = -1 / d;
      float m11 = raw[0]; float m21 = raw[4]; float m31 = raw[8]; float m41 = raw[12];
      float m12 = raw[1]; float m22 = raw[5]; float m32 = raw[9]; float m42 = raw[13];
      float m13 = raw[2]; float m23 = raw[6]; float m33 = raw[10]; float m43 = raw[14];
      float m14 = raw[3]; float m24 = raw[7]; float m34 = raw[11]; float m44 = raw[15];

      raw[0] = d * (m22 * (m33 * m44 - m43 * m34) - m32 * (m23 * m44 - m43 * m24) + m42 * (m23 * m34 - m33 * m24));
      raw[1] = -d * (m12 * (m33 * m44 - m43 * m34) - m32 * (m13 * m44 - m43 * m14) + m42 * (m13 * m34 - m33 * m14));
      raw[2] = d * (m12 * (m23 * m44 - m43 * m24) - m22 * (m13 * m44 - m43 * m14) + m42 * (m13 * m24 - m23 * m14));
      raw[3] = -d * (m12 * (m23 * m34 - m33 * m24) - m22 * (m13 * m34 - m33 * m14) + m32 * (m13 * m24 - m23 * m14));
      raw[4] = -d * (m21 * (m33 * m44 - m43 * m34) - m31 * (m23 * m44 - m43 * m24) + m41 * (m23 * m34 - m33 * m24));
      raw[5] = d * (m11 * (m33 * m44 - m43 * m34) - m31 * (m13 * m44 - m43 * m14) + m41 * (m13 * m34 - m33 * m14));
      raw[6] = -d * (m11 * (m23 * m44 - m43 * m24) - m21 * (m13 * m44 - m43 * m14) + m41 * (m13 * m24 - m23 * m14));
      raw[7] = d * (m11 * (m23 * m34 - m33 * m24) - m21 * (m13 * m34 - m33 * m14) + m31 * (m13 * m24 - m23 * m14));
      raw[8] = d * (m21 * (m32 * m44 - m42 * m34) - m31 * (m22 * m44 - m42 * m24) + m41 * (m22 * m34 - m32 * m24));
      raw[9] = -d * (m11 * (m32 * m44 - m42 * m34) - m31 * (m12 * m44 - m42 * m14) + m41 * (m12 * m34 - m32 * m14));
      raw[10] = d * (m11 * (m22 * m44 - m42 * m24) - m21 * (m12 * m44 - m42 * m14) + m41 * (m12 * m24 - m22 * m14));
      raw[11] = -d * (m11 * (m22 * m34 - m32 * m24) - m21 * (m12 * m34 - m32 * m14) + m31 * (m12 * m24 - m22 * m14));
      raw[12] = -d * (m21 * (m32 * m43 - m42 * m33) - m31 * (m22 * m43 - m42 * m23) + m41 * (m22 * m33 - m32 * m23));
      raw[13] = d * (m11 * (m32 * m43 - m42 * m33) - m31 * (m12 * m43 - m42 * m13) + m41 * (m12 * m33 - m32 * m13));
      raw[14] = -d * (m11 * (m22 * m43 - m42 * m23) - m21 * (m12 * m43 - m42 * m13) + m41 * (m12 * m23 - m22 * m13));
      raw[15] = d * (m11 * (m22 * m33 - m32 * m23) - m21 * (m12 * m33 - m32 * m13) + m31 * (m12 * m23 - m22 * m13)); 

  }//makeskinmat

//todo -- include this in the engine as well 
 void 
 xSkel::saveFile(std::string fname)
 {

           //todo -- waht changed? 002 -> 004
   char skelid[] = "SKELBINF004"; //12bytes
   char skinid[] = "SKINPAR";   //8bytes
   int reserve[] = {0,0,0,0}; //16 bytes
   FILE * file;
   int i;
   xBone * a;
   
    file = fopen(fname.c_str(), "wb");
    if (file == 0) { printf("error: cannot open file for writing: %s \n", fname.c_str() ); return; }
  
   fwrite(skelid, 1, 12, file);
   fwrite(&numBone, 1, 4, file);
   fwrite(&numVert, 1, 4, file);
   fwrite(reserve, 4, 4, file); //16 bytes reserved

 
  //SKIN POSE
    for (i = 0; i < numBone; i++)
    {
      a = &vecBone[i];
      fwrite(&a->id, 4, 1, file);
      fwrite(&a->parent, 4, 1, file);    
      fwrite(&a->depth, 4, 1, file);
      fwrite(&a->pos, 12, 1, file);
      fwrite(&a->ori, 16, 1, file);  
      fwrite(&a->scale,12, 1, file); //scale in this format is always  3float (1,1,1)      

      //new in 4 -- min max 
      fwrite(&a->min, 12, 1, file);
      fwrite(&a->max, 12, 1, file);
    }//nexti

  //VERTEX WEIGHTS
    fwrite(skinid, 1, 8, file); //8 bytes "SKINPAR"+0

    fwrite(vecVert, numVert, sizeof(xSkVert), file);

   fclose(file);

 }//saveskel

void 
xSkel::debBone(int i)
{ 
/*
  xBone * a;
  float m[16];

  //todo -- error if i is out of range
  if (i < 0) { return; }  if (i >= numBone) { return; }

  a = &vecBone[i];
  if (a->colMesh == 0) { return; }

  glPushMatrix();
    glTranslatef(a->wpos.x, a->wpos.y, a->wpos.z);
      a->ori.setMatrix(m);  glMultMatrixf(m);
    //todo -- scale (?)
          //   glScalef(a->scale.x, a->scale.y, a->scale.z);
        a->colMesh->render();
      //drawCube(a->cmin.x, a->cmin.y,a->cmin.z,a->cmax.x-a->cmin.x,a->cmax.y-a->cmin.y,a->cmax.z-a->cmin.z);  
        //fillCube(a->cmin.x, a->cmin.y, a->cmin.z, a->cmax.x, a->cmax.y, a->cmax.z);
  glPopMatrix();
  */
}//debbone



//need to rewrite this one
void 
xSkel::debRender(void)
  {
  
    int i;    xBone * a;   // xBone * p;  float m[16];
  /*  
        for (i = 0; i < numBone; i++)
        {
          a = &vecBone[i];
          
          if (a->colMesh)
          {
            glPushMatrix();
              glTranslatef(a->wpos.x, a->wpos.y, a->wpos.z);
                a->ori.setMatrix(m);  glMultMatrixf(m);
                a->colMesh->render();
              //todo -- scale (?)
                   //   glScalef(a->scale.x, a->scale.y, a->scale.z);
                  //drawCube(a->cmin.x, a->cmin.y,a->cmin.z,a->cmax.x-a->cmin.x,a->cmax.y-a->cmin.y,a->cmax.z-a->cmin.z);  
            glPopMatrix();
          }
          //draw connection to parent
          if (a->depth == 0) { continue; }
          p = &vecBone[a->parent];
          glBegin(GL_LINES);
           glVertex3f(a->wpos.x, a->wpos.y, a->wpos.z);
           glVertex3f(p->wpos.x, p->wpos.y, p->wpos.z);
          glEnd();

        }//nexti
*/




          glPointSize(8);
          glBegin(GL_POINTS);
            for (i = 0; i < numBone; i++)
            {
              a = &vecBone[i];
              //glVertex3f(a->pos.x, a->pos.y, a->pos.z);
              glVertex3f(a->wpos.x, a->wpos.y, a->wpos.z);

            }//nexti
          glEnd();



    /*
           for (i = 0; i < numBone; i+=1)
            {
              a = &vecBone[i];
              glPushMatrix();
                glMultMatrixf(a->transMat.m);
                drawCube2(a->bmin.x, a->bmin.y, a->bmin.z, a->bmax.x, a->bmax.y, a->bmax.z);
              glPopMatrix();
            }//nexti
    */

    
       glPointSize(4);
          glColor3f(1,0,0);
        glBegin(GL_POINTS);

          for (i = 0; i < numVert; i++)
          {
            glVertex3f( vecVert[i].pos.x,vecVert[i].pos.y,vecVert[i].pos.z);
          }//nexti
         glEnd();

    

  // glPointSize(1);
  }//render




