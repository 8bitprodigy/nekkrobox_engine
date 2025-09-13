/*
#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch
*/

#include "xChunk.h"

#include "../../gamex/oglExt.h"
#include "../../gamex/xDraw.h"

#include "../mdx/xDynMesh.h"
#include "../mdx/xColOb.h"
#include "../mdx/xMeshLib.h"
#include "../spr/xSprite.h"
#include "../actor/xActor.h"

extern xActor * getAct(int id);
extern void setSkin(int id);
extern int gt;
extern xColOb wob;

int wireChunkDraw = 0;


//tricky -- it needs to go through every iteration if there are alive ones?
//#define MAXCHUNK 1024
//#define MAXCHUNK 2048
//#define MAXCHUNK 8192
#define MAXCHUNK 4096

//32*4096 bytes for verts ~ 128kb + indices
static xDynMesh chunkMesh(MAXCHUNK*6+64, MAXCHUNK*4+64);

//extern xColOb wob;

extern gamex::xQuat camOri;


extern xActor * getActLineExt(gamex::xVec3f * v0, gamex::xVec3f * v1,
 float rad,  int notId, int alsoNotId , int hasFlag, int noTeam,  float * rt);

extern gamex::xVec3f quickTest(float ax, float ay, float az, float bx, float by, float bz);
extern bool wallTest(float ax, float ay, float az, float bx, float by, float bz, float r);


static bool chunkMove(xChunk * a, float rad, float dp)
{
  gamex::xVec3f pn;  gamex::xVec3f p0, p1;
  float dot; float rt;
  xColOb * worldOb; worldOb = &wob;

  p0 = a->pos;
  p1 = a->pos; p1+= a->vel; 


//todo -- need to check if the world or the mover got hit first

  wob.lineTest(&p0, &p1, rad, true, -1, false);

  //todo -- this will be the real speed test
  
  xActor * b; 
  b = getActLineExt(&p0, &p1, rad, -1, -1, FR_MOVER, -1,  &rt);
  if (b != 0) { if (b->hasFlag(FR_MOVER) && b->hasFlag(FR_SHOOTABLE)==false) { b = 0; } }
  if (b != 0) { if(rt<wob.t){ worldOb = b->getColob();  } if (worldOb == 0) { worldOb = &wob;  } }

  //make sure they dont get too close to world
  //todo -- it ignores movers
  if (a->moveSpec == 1 && worldOb->bHit == false)
  {

   // if (worldOb->closeMove(&a->pos, a->rad, -dp, 0, 0, &a->vel.x,  &a->vel.y,  &a->vel.z))
   // { a->vel*=0.91f; a->animSpeed = 0.0f; }

    if (a->vel.y <= 0.0f &&  wallTest(p0.x, p0.y,p0.z,  p0.x,p0.y-a->rad,p0.z, 3.0f) )
    {
      //todo -- use adot to bounce back
      if (abs(a->vel.y)<0.3f) { a->vel.y = 0.0f;    }
      else { a->vel.y *= -0.5f; }
      a->animSpeed *= 0.5f;
      a->spin *= 0.5f;
       a->vel *= 0.91f; 
    }//endif3

  }//endif


  if (worldOb->bHit)
  {

    dot = a->vel.x * worldOb->lastNorm.x +  
          a->vel.y * worldOb->lastNorm.y + 
          a->vel.z * worldOb->lastNorm.z;
    //dot *= -2.0f;
    dot *= dp;
    a->vel.x += (worldOb->lastNorm.x * dot);
    a->vel.y += (worldOb->lastNorm.y * dot);
    a->vel.z += (worldOb->lastNorm.z * dot);    

    //a->vel *= 0.95f;
    if (a->moveSpec == 1) { a->vel *= 0.5f; } //todo -- set this based on movespec?

    if (worldOb->lastNorm.y > 0.5f && a->pos.y+a->vel.y < worldOb->colPos.y + a->rad+1.0f)
    { a->vel.y = -a->gy*4; }
    //{ a->pos.y = worldOb->colPos.y + a->rad; }

   // printf("%d chunkmove hit %0.2f /n", gt, dot);

    return true;
  }//endif


  return false;
}//chunkmove


static xChunkAnim vecChunkAnim[MAXCHUNKANIM];

xChunkAnim * getChunkAnim(int i)
{
  if (i<0||i>=MAXCHUNKANIM) { return 0; }
  return &vecChunkAnim[i];
}//getchunkanim

void setChunkAnim(int i, xAnim * m)
{
  xChunkAnim * a;
  a = getChunkAnim(i); if (a==0) { return; }
  a->initFromAnim(m);
}//setchunkanim


 
xChunkAnim::xChunkAnim(void) { vecFrame = 0; numFrame = 0; }

xChunkAnim::~xChunkAnim(void) { clear(); }

void 
xChunkAnim::clear(void) { if (vecFrame != 0) { delete [] vecFrame; vecFrame = 0;  } numFrame = 0; }


void 
xChunkAnim::initFromAnim(xAnim * m)
{
  clear();
  int num;
  num = m->vecFrame.size();
  if (num <= 0) { return; }
  numFrame = num;
  vecFrame = new xChunkFrame[numFrame];
  int i; xSprite * a; xChunkFrame * xc;
  for (i=0;i<num;i+=1)
  {
    a = getAnimSpr(m, (float) i);
    if (a==0){continue;}
    xc = &vecFrame[i];
    xc->u0 = a->u0;
    xc->v0 = a->v0;
    xc->u1 = a->u1;
    xc->v1 = a->v1;
    //xc->ox = a->offx;
    //xc->oy = a->offy;
   // xc->ow = a->ow;
   // xc->oh = a->oh;
    xc->ox = (a->offx - a->ow*0.5f + (a->w*0.5f));
    xc->oy = (a->offy - a->oh*0.5f + (a->h*0.5f)) * -1.0f;
    xc->ox *= 0.5f;
    xc->oy *= 0.5f;
    xc->ow = (a->w / a->ow);
    xc->oh = (a->h / a->oh);

    //printf("offset %0.2f %0.2f   %0.2f %0.2f \n", xc->ox, xc->oy, a->ow, a->oh);
    //printf("%d frame %s \n", i, (getAnimFrame(m, (float) i)).c_str() );
  }//nexti
}//initfromanim






xVecChunk::xVecChunk(void)
{ vecChunk = 0; maxChunk = 0; it = 0; numChunk = 0; skin = 0;  numFrame = 0; }
xVecChunk::xVecChunk(int num)
{
 vecChunk = 0; maxChunk = 0; it = 0; numChunk = 0; skin = 0;  numFrame = 0;
 init(num);
}//ctor2

xVecChunk::~xVecChunk(void) { clear(); }
void xVecChunk::clear(void) 
{ if (vecChunk!=0) {delete [] vecChunk; vecChunk = 0;} }
void xVecChunk::init(int num)
{
  clear();  
  if(num<16){num=16;} 
  if (num> MAXCHUNK) { num = MAXCHUNK; }
  vecChunk = new xChunk[num]; maxChunk=num; it = 0; 
  memset(vecChunk, 0, sizeof(xChunk)*num);
  //printf("vecchunk init %d \n", sizeof(vecChunk)); //tricky -- only get ptr size
}//init

void 
xVecChunk::reset(void)
{
  if (vecChunk == 0) { return; }
  int i;
  for (i=0;i<maxChunk;i+=1)
  { vecChunk[i].hp = -1.0f; }
}//reset


xChunk * 
xVecChunk::addChunk(void)
{ 
  xChunk * a;
   a = &vecChunk[it];   
   a->vel = 0.0f;
   a->dec = 0.99f;
   a->hp = 100.0f;
   a->size = 16.0f;
    a->rad = 16.0f;
    a->ang = 0.0f;
    a->spin = 0.0f;
    a->fally = 0.0f;
    a->alpha = 1.0f;
    a->gy = 0.0f;
    a->adot = -2.0f;
    a->length = 16.0f;
   a->grow = 0.0f; 
   a->fade = 0.0f;
   a->antigrow = 0.0f;
    a->rgba[0] = 1.0f;    a->rgba[1] = 1.0f;
    a->rgba[2] = 1.0f;    a->rgba[3] = 1.0f;
     a->uv[0] = 0.0f;    a->uv[1] = 0.0f;
     a->uv[2] = 1.0f;    a->uv[3] = 0.0f;
     a->uv[4] = 0.0f;    a->uv[5] = 1.0f;
     a->uv[6] = 1.0f;    a->uv[7] = 1.0f;
     a->ox = 0.0f;     a->oy = 0.0f;

     a->boxId = -1;

     //todo -- this is but a quick hack to fix the starting frame
     if (numFrame > 0)
     {
       xChunkFrame * cf;
        cf = &vecFrame[0];
         a->uv[0] = cf->u1;    a->uv[1] = cf->v1;
         a->uv[2] = cf->u1;    a->uv[3] = cf->v0;
         a->uv[4] = cf->u0;    a->uv[5] = cf->v1;
         a->uv[6] = cf->u0;    a->uv[7] = cf->v0;
     }//endif

     a->spec = 0;
     a->moveSpec = 0;
     a->curAnim = -1;
     a->curFrame = 0.0f;
     a->animSpeed = 0.2f;
   it +=1; if (it>=maxChunk){it = 0; }

   //chunkAdded(a);
   chunkList.addChunk(a);

   return a;
}//addchunk

inline void setChunkSpr(xChunk * a, xSprite * xs)
{
  if (xs == 0) { return; }
   a->uv[0] = xs->u0;    a->uv[1] = xs->v1;
   a->uv[2] = xs->u1;    a->uv[3] = xs->v1;
   a->uv[4] = xs->u0;    a->uv[5] = xs->v0;
   a->uv[6] = xs->u1;    a->uv[7] = xs->v0;
   a->ox = (xs->offx - xs->ow*0.5f + (xs->w*0.5f));
   a->oy = (xs->offy - xs->oh*0.5f + (xs->h*0.5f)) * -1.0f;
   a->ox *= 0.5f;
   a->oy *= 0.5f;
   a->ow = xs->w / xs->ow;
   a->oh = xs->h / xs->oh;

}//setchunkspr


xChunk * 
xVecChunk::addChunkSpr(xSprite * xs)
{ 
  xChunk * a;
  a = addChunk();
  setChunkSpr(a,xs);
  /*
     a->uv[0] = xs->u0;    a->uv[1] = xs->v1;
     a->uv[2] = xs->u1;    a->uv[3] = xs->v1;
     a->uv[4] = xs->u0;    a->uv[5] = xs->v0;
     a->uv[6] = xs->u1;    a->uv[7] = xs->v0;
     a->ox = (xs->offx - xs->ow*0.5f + (xs->w*0.5f))*2.0f;
     a->oy = (xs->offy - xs->oh*0.5f + (xs->h*0.5f))*2.0f;
     a->ow = xs->w / xs->ow;
     a->oh = xs->h / xs->oh;
*/
   return a;
}//addchunkspr




//todo 
//there is a bug with the whole screen turning green
//and crashing

extern float sprMat[16]; //hax
extern gamex::xVec3f camPos;
extern gamex::xQuat camOri;

void 
xVecChunk::renderChunk(void)
{
  fakeSortChunk();
  drawSortedChunk();

  
}//renderchunk

void 
xVecChunk::updateChunk(float dp, float grav)
{
  numChunk = 0;
  int i; xChunk * a; xActor * b;
  for (i=0;i<maxChunk;i+=1)
  {
    a = &vecChunk[i];
    if (a->hp <= 0.0f) { continue; }
    a->grow += a->antigrow;
    a->size += a->grow; if (a->size<0.0f){a->hp=-1.0f; continue; }
    a->rgba[3] -= a->fade; if (a->rgba[3] < 0.0f){ a->hp=-1.0f; continue; }

    numChunk += 1;
    a->hp -=1;

    a->vel *= 0.99f;
    //a->vel.y -= 0.3f;
    a->vel.y += grav; 
    chunkMove(a, a->rad, dp);

    a->pos += a->vel;

    //used by trichunk

    //move by boxmover
    if (a->boxId > 0)
    {
      b = getAct(a->boxId);
      if (b == 0) { a->boxId = -1; continue; }
      //check if mover ?
      b->pushChunk(a->pos);
      //ST_BOXMOVER 1000
      if ((gt+i)%30 == 0 && b->specType == 1000)
      { if (b->isInside(a->pos.x,a->pos.y,a->pos.z)==false)
        { a->boxId = -1; continue;}  }
    }//endif
  }//nexti

}//updatechunk



void 
xVecChunk::loadFrame(xAnim * anim)
{
  if (anim == 0) { return; }
  xSprite * xs;
  xChunkFrame * cf;
  int i; int num;
  num = anim->vecFrame.size();

  if (num > MAXCHUNKFRAME) { num = MAXCHUNKFRAME; }
  if (num <= 0) { return; }

    xs = getSpr(anim->vecFrame[0]);
    if (xs ==0) { return; }
    skin = xs->skin;


  for (i=0;i<num;i+=1)
  {
    xs = getSpr(anim->vecFrame[i]);
    cf = &vecFrame[i];
     cf->u0 = xs->u0;
     cf->u1 = xs->u1;
     cf->v0 = xs->v0;
     cf->v1 = xs->v1;
  }//nexti

  numFrame = (float) num;

}//loadframe




void 
xVecChunk::updatePart(float grav)
{
  numChunk = 0;
  int i; xChunk * a;
  xActor * b;

  for (i=0;i<maxChunk;i+=1)
  {
    a = &vecChunk[i];
    if (a->hp <= 0.0f) { continue; }
    a->grow += a->antigrow;
    a->size += a->grow; if (a->size<0.0f){a->hp=-1.0f; continue; }
    a->rgba[3] -= a->fade; if (a->rgba[3] < 0.0f){ a->hp=-1.0f; continue; }

    numChunk += 1;
    a->hp -=1;

    a->vel *= 0.99f;
    a->vel.y += grav;
    a->pos += a->vel;

    //used by homing trail

    //move by boxmover
    if (a->boxId > 0)
    {
      b = getAct(a->boxId);
      if (b == 0) { a->boxId = -1; continue; }
      //check if mover ?
      b->pushChunk(a->pos);
      //ST_BOXMOVER 1000
      if ((gt+i)%30 == 0 && b->specType == 1000)
      { if (b->isInside(a->pos.x,a->pos.y,a->pos.z)==false)
        { a->boxId = -1; continue;}  }
    }//endif

  }//nexti

}//updatepart



//globchunk update
void 
xVecChunk::updatePartAnim(float grav)
{
  int k;
  int i; xChunk * a;
  xChunkAnim * xca;
  xActor * b;
  //xChunkFrame * cf;
  //xChunkAnim * ca;

  numChunk = 0;
  for (i=0;i<maxChunk;i+=1)
  {
    a = &vecChunk[i];
    if (a->hp <= 0.0f) { continue; }
    a->grow += a->antigrow;
    a->size += a->grow; if (a->size<0.0f){a->hp=-1.0f; continue; }
    a->rgba[3] -= a->fade; if (a->rgba[3] < 0.0f){ a->hp=-1.0f; continue; }

    numChunk += 1;
    a->hp -= 1.0f;


    if (a->spec == CSPEC_BEAM) { continue; } //beam

    a->vel *= a->dec; //0.99f;
    a->vel.y += grav; //backwards comp
    a->vel.y += a->gy;
    a->ang += a->spin;

    if (a->curAnim >= 0)
    {
      a->curFrame += a->animSpeed;
      //check if reached last frame?
       xca = &vecChunkAnim[a->curAnim];
       if (a->curFrame >= xca->numFrame)
       { if (a->spec==0){a->hp = -1.0f;  continue;} else{a->curFrame=0.0f;} }
    }//endif

    //if (a->spec == 5) 
    if (a->moveSpec > 0)
    {
      for (k=0;k<8;k+=1)
      { if( chunkMove(a, a->rad, a->adot)==false) {break;} }
    } 

    a->pos += a->vel;

    //watersplash
    if (a->spec == CSPEC_SPLASH && a->pos.y < a->fally)
    {
      a->pos.y = a->fally;
      a->spec = 3;
      a->vel = 0.0f;
      a->gy = 0.0f;
      a->grow = 0.06f;
      a->size *= 2.0f;
      a->alpha *= 0.5f;
    }//endif

    //move by boxmover
    if (a->boxId > 0)
    {
      b = getAct(a->boxId);
      if (b == 0) { a->boxId = -1; continue; }
      //check if mover ?
      b->pushChunk(a->pos);
      //ST_BOXMOVER 1000
      if ((gt+i)%30 == 0 && b->specType == 1000)
      { if (b->isInside(a->pos.x,a->pos.y,a->pos.z)==false)
        { a->boxId = -1; continue;}  }
    }//endif

  }//nexti

}//updatepart




void 
xVecChunk::updateSplatAnim(float grav)
{
  numChunk = 0;
  int i; xChunk * a;
  xChunkFrame * cf;
 

  for (i=0;i<maxChunk;i+=1)
  {
    a = &vecChunk[i];
    if (a->hp <= 0.0f) { continue; }
    a->size += a->grow; if (a->size<0.0f){a->hp=-1.0f; continue; }
    a->rgba[3] -= a->fade; if (a->rgba[3] < 0.0f){ a->hp=-1.0f; continue; }

    numChunk += 1;
    a->hp -= 1.0f;

    a->vel *= 0.99f;
    if (a->curFrame <= 0.0f) { a->vel.y += grav; }

    //todo -- add multiple anims ?
    if (chunkMove(a, a->rad, 1.0f))
    { a->vel = 0.0f; a->vel.y = 0.03f; a->curFrame += 1.0f; a->size*=2.0f; }

    a->pos += a->vel;

    if (a->curFrame <= 0.0f){ continue;}

    a->curFrame += a->animSpeed;
    if (a->curFrame >= numFrame) { a->hp = -1.0f; continue; }
    
    int f;
    f =int(floorf(a->curFrame));
    if (f<0){f=0;}
    if (f>= numFrame) { continue; }
    cf = &vecFrame[f];
     a->uv[0] = cf->u1;    a->uv[1] = cf->v1;
     a->uv[2] = cf->u1;    a->uv[3] = cf->v0;
     a->uv[4] = cf->u0;    a->uv[5] = cf->v1;
     a->uv[6] = cf->u0;    a->uv[7] = cf->v0;

  }//nexti

}//updatesplat


static xChunk * vecChunkPtr[MAXCHUNK];
static int numPtrChunk = 0;

static xChunk * tempVec[MAXCHUNK];

static int bucket[256];

static void radixSort(xChunk ** vec, int num)
  {
    int i;    int shift;    shift = 0;
    while (shift < 32)
    {      
      memset(bucket, 0, 1024);
      for (i = 0; i < num; i++) { bucket[(vec[i]->sortCode >> shift) & 0xFF]++; }
      for (i = 1; i < 256; i++) {  bucket[i] += bucket[i - 1];  }     
      for (i = num - 1; i >= 0; i--)   { tempVec[--bucket[(vec[i]->sortCode >> shift) & 0xFF]] = vec[i];   }
      for (i = 0; i < num; i++) {  vec[i] = tempVec[i]; }
      shift +=  8;     
    }//wend
  }//radixsort 
  



void 
xVecChunk::sortChunk(void)
{
  //with MAXCHUNK its ensured we dont have
  //more than we can put in the sortable array
  int i; int num; xChunk * a;
  float d;
  gamex::xVec3f cf; gamex::xVec3f cp;
  cf = camOri.getFront();
  cp = camPos;
  cp += cf * - 512.0f;
  num = 0;
  for (i=0;i<maxChunk;i+=1)
  {
    a = &vecChunk[i];
    if (a->hp <= 0.0f) { continue; }
//    d = cf.x * a->pos.x + cf.y * a->pos.y + cf.z * a->pos.z;
    d = cf.x * (a->pos.x-cp.x) + cf.y * (a->pos.y-cp.y) + cf.z * (a->pos.z-cp.z);
    //if (d<0.0f) { continue; }
    d += 1024;


    vecChunkPtr[num] = a;
    num+=1;
   
    a->sortCode = 0x00FFffFF -  (int(d) & 0x00FFffFF);
    //a->sortCode = int(d);
  }//nexti
  numPtrChunk = num;

  radixSort(vecChunkPtr, numPtrChunk);

}//sortchunk


void 
xVecChunk::fakeSortChunk(void)
{
  int i; 
  int num;
  xChunk * a;

  num = 0;
  for (i=0;i<maxChunk;i+=1)
  {
    a = &vecChunk[i];
    if (a->hp <= 0.0f) { continue; }
    vecChunkPtr[num] = a;
    num+=1;
  }//nexti
  numPtrChunk = num;
}//fakesortchunk

void 
xVecChunk::drawSortedChunk(void)
{
  //todo -- this is copy paste of drawchunk

  xChunkFrame * xcf;
  xChunkAnim * xca;

  mVertx v0,v1,v2,v3;
  int rgba;


  v0.u = 0; v0.v = 0;
  v1.u = 1; v1.v = 0;
  v2.u = 0; v2.v = 1;
  v3.u = 1; v3.v = 1;
  v0.rgba = chunkMesh.getCol(1,0.5,0.5,1);
  v1.rgba = v0.rgba;
  v2.rgba = v0.rgba;
  v3.rgba = v0.rgba;

    float raw0, raw1, raw4, raw5, raw8, raw9;
    float caxw, sayw, saxw, cayw;
    float * mat;
    mat = sprMat;
     raw0=mat[0];    raw1=mat[4];
     raw4=mat[1];    raw5=mat[5];
     raw8=mat[2];    raw9=mat[6];

  chunkMesh.reset();

  gamex::xVec3f w, wx, wb;
  gamex::xVec3f front;

  float ax,ay;
  int i; xChunk * a;
  float ca, sa;
  float rx,ry;
  gamex::xVec3f p;
    float d;

  front = camOri.getFront();

  for (i=0;i<numPtrChunk;i+=1)
  {
    //a = &vecChunk[i];
    a = vecChunkPtr[i];
    if (a->hp <= 0.0f) { continue; }
//    xDraw::fillCube3(a->pos.x, a->pos.y, a->pos.z, 8,8,8);




    if (a->spec == 13) //tri
    {
      
     rgba = chunkMesh.getCol(a->rgba[0], a->rgba[1], a->rgba[2], 
        (a->rgba[3] > 1.0f ? 1.0f - (a->rgba[3]-1.0f) : a->rgba[3]) * a->alpha );

      v0.pos = a->pos + a->vert[0];
      v1.pos = a->pos + a->vert[1];
      v2.pos = a->pos + a->vert[2];
      
      v0.rgba = rgba;      
      v1.rgba = rgba;    
      v2.rgba = rgba;   

      v0.u = a->uv[0];    v0.v = a->uv[1];
      v1.u = a->uv[2];    v1.v = a->uv[3];
      v2.u = a->uv[4];    v2.v = a->uv[5];

      chunkMesh.addTri(v0,v1,v2);
      
      //no need -- chunks are not culled
      //chunkMesh.addTri(v0,v2,v1);

      continue;
    }//endif


    if (a->curAnim >= 0)
    {
      int f;
      f = int(floorf(a->curFrame));
      if (f<0){f=0;}   
        //todo -- test if over 32
        xca = &vecChunkAnim[a->curAnim];
        if (a->curFrame >= xca->numFrame) {/*a->hp = -1.0f;*/ continue; }
          xcf = &xca->vecFrame[f];
           a->uv[0] = xcf->u0;    a->uv[1] = xcf->v1;
           a->uv[2] = xcf->u1;    a->uv[3] = xcf->v1;
           a->uv[4] = xcf->u0;    a->uv[5] = xcf->v0;
           a->uv[6] = xcf->u1;    a->uv[7] = xcf->v0;
           a->ox = xcf->ox;
           a->oy = xcf->oy;
           a->ow = xcf->ow;
           a->oh = xcf->oh;
    }//endif

      v0.u = a->uv[0];    v0.v = a->uv[1];
      v1.u = a->uv[2];    v1.v = a->uv[3];
      v2.u = a->uv[4];    v2.v = a->uv[5];
      v3.u = a->uv[6];    v3.v = a->uv[7];


  //    rgba = chunkMesh.getCol(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
      rgba = chunkMesh.getCol(a->rgba[0], a->rgba[1], a->rgba[2], 
        (a->rgba[3] > 1.0f ? 1.0f - (a->rgba[3]-1.0f) : a->rgba[3]) * a->alpha );
      v0.rgba = rgba;       v1.rgba = rgba;    
      v2.rgba = rgba;       v3.rgba = rgba;

  //todo -- is having so many ifs here a good idea
    if (a->spec == CSPEC_SPARK) //spark
    {

          wx.setCross(a->pos-camPos, a->vel);
          wx.normalise();
          wx *= a->size;
          wb = a->vel * a->length; // 16.0f;

          //todo -- make this 0.5f part optional
             v3.pos = (a->pos) + wx*0.5f;
             v1.pos = (a->pos) - wx*0.5f; 

             v2.pos = (a->pos+wb) + wx ;
             v0.pos = (a->pos+wb) - wx; 
    }
    else if (a->spec == CSPEC_OLDSPARK) //old wrong spark
    {

      //not correct but looks correct
      float d;
       w = a->vel;
        d = w.getMag();
        if (d==0.0f) {d=1.0f; }
        //w.normalise(); //is this needed ? (yes otherwise they get too long)
        w /= d;
        d*=a->size*0.35f; // 0.25f;
          wx.setCross(w, front);
          wx.normalise();
          wx *= a->size;
          wb = w * d; //a->length;
          //wb += a->pos;


          // 0 1 2 
          // 2 1 3  
               v0.pos = a->pos + wb;
               v2.pos = a->pos - wx; 
               
               v1.pos = a->pos + wx; 
               v3.pos = a->pos - wb;


    }
    else if (a->spec == CSPEC_FLAT)  //flat plane 
    {
     

      //todo -- add rotation
          v0.pos.x = a->pos.x - a->size;
		      v0.pos.y = a->pos.y;
		      v0.pos.z = a->pos.z - a->size;
    			 
          v1.pos.x = a->pos.x - a->size;
		      v1.pos.y = a->pos.y;
		      v1.pos.z = a->pos.z + a->size;
    		
          v2.pos.x = a->pos.x + a->size;
		      v2.pos.y = a->pos.y;
		      v2.pos.z = a->pos.z - a->size;
    			  			  
          v3.pos.x = a->pos.x + a->size;
		      v3.pos.y = a->pos.y;
		      v3.pos.z = a->pos.z + a->size;
    }
    else if (a->spec == CSPEC_BEAM) //beam
    {
    
          // 0 1 2 
          // 2 1 3 
      //once again the texture fucks up .. 
      //just not really works for some reason
//          wx.setCross(a->pos - camPos, front);          wx.normalise();          wx *= a->size;
          wx.setCross(a->pos - camPos, a->pos-a->vel);          wx.normalise();          wx *= a->size;
             v3.pos = a->pos + wx;
             v1.pos = a->pos - wx; 
             
         // wx.setCross(a->vel - camPos, front);          wx.normalise();          wx *= a->size;
             v2.pos = a->vel + wx; 
             v0.pos = a->vel - wx;
            // v3 = v0;


       
    
    }
    else
    {
    //  if (a->curFrame > 10)
     // { printf("%d %0.2f   ow %0.2f oh %0.2f \n", i, a->curFrame,  a->ow, a->oh); }


          //large smoke -- hide if too close
          if (a->spec == CSPEC_BIGSMOKE)
          {
                d = front.x * (a->pos.x - camPos.x) +
            front.y * (a->pos.y - camPos.y) +
            front.z * (a->pos.z - camPos.z);
              if (d < 256.0f) { continue; }
              //if (d < 512.0f) 
                float ms;
                ms = 384.0f;
              if (d < ms)
              {
                d -= 256.0f;
                d = (d / (ms - 256.0f)); 
                rgba = chunkMesh.getCol(a->rgba[0], a->rgba[1], a->rgba[2], 
                  d * ((a->rgba[3] > 1.0f ? 1.0f - (a->rgba[3]-1.0f) : a->rgba[3]) * a->alpha) );
                v0.rgba = rgba;       v1.rgba = rgba;           v2.rgba = rgba;       v3.rgba = rgba;  
              }//endif5
          }//endif3

         
         float cw,ch;
             cw =  a->size;
             ch =  a->size;
             cw *=  a->ow;  
             ch *=  a->oh;
          
             if (a->spec == CSPEC_BUBBLE)
             {
               float t;
               t = sinf((i+gt)*0.15f) * (cw*0.25f);
               cw += t;
               ch -= t;

             }//endif

         // printf("chunk %0.2f %0.2f \n", cw,ch);


         ca = cosf(a->ang);      sa = sinf(a->ang); 
          ax = ca * a->ox - sa * a->oy;
          ay = sa * a->ox + ca * a->oy;
         // printf("chunkax  %0.2f %0.2f   %0.2f %0.2f \n",ax,ay, a->ox,a->oy);

          p.x = a->pos.x + raw0*ax + raw1*ay; 
          p.y = a->pos.y + raw4*ax + raw5*ay;
          p.z = a->pos.z + raw8*ax + raw9*ay;


          caxw = ca*cw;        sayw = sa*ch;
          saxw = sa*cw;        cayw = ca*ch;
          
     //caxw = ca*cw;        sayw = sa*ch;
    // saxw = sa*cw;        cayw = ca*ch;  

          rx = -caxw+sayw;	ry = -saxw-cayw;
			      v0.pos.x = raw0*rx + raw1*ry + p.x;
			      v0.pos.y = raw4*rx + raw5*ry + p.y;
			      v0.pos.z = raw8*rx + raw9*ry + p.z;
      			 
	        rx = caxw +sayw;	ry = saxw-cayw;
			      v1.pos.x = raw0*rx + raw1*ry + p.x;
			      v1.pos.y = raw4*rx + raw5*ry + p.y;
			      v1.pos.z = raw8*rx + raw9*ry + p.z;
      		
	        rx = -caxw-sayw;	ry = -saxw+cayw;
			      v2.pos.x = raw0*rx + raw1*ry + p.x;
			      v2.pos.y = raw4*rx + raw5*ry + p.y;
			      v2.pos.z = raw8*rx + raw9*ry + p.z;
      			  			  
		      rx = caxw-sayw;		ry = saxw+cayw;
			      v3.pos.x = raw0*rx + raw1*ry + p.x;
			      v3.pos.y = raw4*rx + raw5*ry + p.y;
			      v3.pos.z = raw8*rx + raw9*ry + p.z; 
    }//endif
    

    //chunkMesh.addTri(v0,v1,v2);
    //chunkMesh.addTri(v2,v1,v3);
    chunkMesh.addQuad(v0, v1, v2, v3);

  }//nexti



  drawMeshColor(&chunkMesh.mesh,0,0,0, 0, 1.0f);

  if ( wireChunkDraw > 0)
  {
    
      setSkin(0); glColor4f(1,1,1,1);
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
      drawMesh(&chunkMesh.mesh,0,0,0, 0, 1.0f);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  }//endif

}//drawsortedchunk




void
xVecChunk::debRender(void)
{
  int i; xChunk * a;
  for (i=0;i<maxChunk;i+=1)
  {
    a = &vecChunk[i];
    if (a->hp <= 0.0f) { continue; }
    xDraw::drawCube3(a->pos.x, a->pos.y, a->pos.z, 3,3,3);
  }//nexti
}//debrender

void 
xVecChunk::renderTri(void)
{

  mVertx v0,v1,v2;
  int rgba;
  int i; xChunk * a;

  v0.u = 0; v0.v = 0;
  v1.u = 1; v1.v = 0;
  v2.u = 0; v2.v = 1;
  v0.rgba = chunkMesh.getCol(1,0.5,0.5,1);
  v1.rgba = v0.rgba;
  v2.rgba = v0.rgba;

  chunkMesh.reset();


  for (i=0;i<maxChunk;i+=1)
  {
    a = &vecChunk[i];
    if (a->hp <= 0.0f) { continue; }

    rgba = chunkMesh.getCol(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);

    v0.pos = a->pos + a->vert[0];
    v1.pos = a->pos + a->vert[1];
    v2.pos = a->pos + a->vert[2];
    
    v0.rgba = rgba;      
    v1.rgba = rgba;    
    v2.rgba = rgba;   

    v0.u = a->uv[0];    v0.v = a->uv[1];
    v1.u = a->uv[2];    v1.v = a->uv[3];
    v2.u = a->uv[4];    v2.v = a->uv[5];

    chunkMesh.addTri(v0,v1,v2);

  }//nexti 


  drawMeshColor(&chunkMesh.mesh,0,0,0, 0, 1.0f);
  

}//rendertri





void 
xVecChunk::renderChunkSpark(void)
{
  mVertx v0,v1,v2,v3;
  int rgba;


  v0.u = 0; v0.v = 0;
  v1.u = 1; v1.v = 0;
  v2.u = 0; v2.v = 1;
  v3.u = 1; v3.v = 1;
  v0.rgba = chunkMesh.getCol(1,0.5,0.5,1);
  v1.rgba = v0.rgba;
  v2.rgba = v0.rgba;
  v3.rgba = v0.rgba;

  /*
    float raw0, raw1, raw4, raw5, raw8, raw9;
    float * mat;
      
    
    mat = sprMat;
     raw0=mat[0];    raw1=mat[4];
     raw4=mat[1];    raw5=mat[5];
     raw8=mat[2];    raw9=mat[6];
*/
  chunkMesh.reset();

  float d;
  int i; xChunk * a;
  gamex::xVec3f w, wx;
  gamex::xVec3f wb;
  gamex::xVec3f front;
  
  front = camOri.getFront();
  


  for (i=0;i<maxChunk;i+=1)
  {
    a = &vecChunk[i];
    if (a->hp <= 0.0f) { continue; }

    w = a->vel;
    d = w.getMag();
    if (d==0.0f) {d=1.0f; }
//    w.normalise(); //is this needed ? (yes otherwise they get too long)
    w /= d;
    d*=a->size*0.35f; // 0.25f;
      wx.setCross(w, front);
      wx.normalise();
      wx *= a->size;
      wb = w * d; //a->length;
      //wb += a->pos;


      // 0 1 2 
      // 2 1 3
  
               v0.pos = a->pos + wb;
               v1.pos = a->pos - wx; 
               
               v2.pos = a->pos + wx; 
               v3.pos = a->pos - wb;

               //v3 = v1;

  
    
             rgba = chunkMesh.getCol(a->rgba[0], a->rgba[1], a->rgba[2], a->rgba[3]);
              v0.rgba = rgba;       v1.rgba = rgba;    
              v2.rgba = rgba;       v3.rgba = rgba;

              v0.u = a->uv[0];    v0.v = a->uv[1];
              v1.u = a->uv[2];    v1.v = a->uv[3];
              v2.u = a->uv[4];    v2.v = a->uv[5];
              v3.u = a->uv[6];    v3.v = a->uv[7];

        chunkMesh.addQuad(v0,v2,v1,v3);


       // xDraw::drawCube(a->pos.x, a->pos.y, a->pos.z, 5,5,5);
  }//nexti 

 // glDisable(GL_CULL_FACE);
  //setSkin(8); glColor4f(1,1,1,1);
//  setSkin(skin); glColor4f(1,1,1,1);
  drawMeshColor(&chunkMesh.mesh,0,0,0, 0, 1.0f);
  //drawMesh(&chunkMesh.mesh,0,0,0, 0, 1.0f);

  //printf("%d chunkmesh %d \n",gt, chunkMesh.mesh.drawFace);

/*
 // if ( (bDebug && isKeyDown(KEY_G)) == false) { return; }
  
  setSkin(0); glColor4f(0,0,1,1);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                 //drawMesh(m,0,0,0, 0, 1.0f);
   drawMesh(&chunkMesh.mesh,0,0,0, 0, 1.0f);
  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
*/

}//renderchunk







void 
xChunkList::reset(void)
{ it = 0; }

void 
xChunkList::addChunk(xChunk * a)
{ 
  vecChunk[it] = a;
  it += 1;
  if (it >= MAXCHUNKADDED) 
  { it = MAXCHUNKADDED - 1; }
}//addchunk

 xChunkList chunkList; 
