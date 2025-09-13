#pragma warning (disable : 4996) //vc2010 no longer likes fopen
#pragma warning (disable : 4786)


#include "xMdx4.h"

#include "../../gamex/xGLCommon.h"
#include "../../gamex/oglExt.h"

#include "xLumpBox.h"
#include "xColMesh.h"

xMdx4::xMdx4(void)
  {
    numFace = 0;    numVert = 0;
    drawFace = 0;     
        
    vecIndex = 0;    vecVert = 0;
    
    indexBuf = 0;    vertBuf = 0;
 
    rad = 8.0f;

    lastFrame = -1.0f;

    skin = 0;
    mbox = 0;
    cmesh = 0;
    wcmesh = 0;

    skel = 0;
    anim = 0;
    aobj = 0;

    numSkin = 0;
    
  }//ctor
  
xMdx4::~xMdx4(void) 
  {
    clear();
  }//dtor



void 
xMdx4::clear(void)
  {
    if (vecIndex != 0) { delete [] vecIndex; vecIndex = 0; } 
    if (vecVert != 0) { delete [] vecVert;  vecVert = 0; } 
    numFace = 0;
    numVert = 0;
    drawFace = 0;
    
    clearVbo();

    if (wcmesh == cmesh) { wcmesh = 0; }
    
    if (mbox != 0) { delete mbox;  mbox = 0; } 
    if (cmesh != 0) { delete cmesh; cmesh = 0; } 
    if (wcmesh != 0) { delete wcmesh;   wcmesh = 0; }

    numSkin = 0;
  }//clear





int 
xMdx4::readMem(void * mem, int i)
{
  clear();
  
  char * ptr;
  ptr = (char *) mem;

  //HEADER
    memcpy(&numFace, ptr+i, 4); i += 4;
    memcpy(&numVert, ptr+i, 4); i += 4;
    memcpy(&rad, ptr+i, 4); i += 4;
    memcpy(&min, ptr+i, 12); i += 12;
    memcpy(&max, ptr+i, 12); i += 12;
    memcpy(&off, ptr+i, 12); i += 12;
 
    //important
      drawFace = numFace;

    //reserved -- 32 bytes
    i += 32;
    //memcpy(&id, ptr+i, 4); i+=4;
    //i += 28;

  //DATA

  //update - in mdx4 all indexes are int (4byte)
  //vertex format is different

    int num; num = numFace * 3;
    vecIndex = new int[num];
      memcpy(vecIndex, ptr+i, num*4); i+= num*4;
             
    vecVert = new mVertx[numVert];
     memcpy(vecVert, ptr+i, 32*numVert); i+=32*numVert;

  return i;
}//readmem

void 
xMdx4::saveFile(std::string fname)
{
  FILE * f;
  f = fopen(fname.c_str(), "wb");
   writeFile(f);
  fclose(f);
}//savefile

void 
xMdx4::writeFile(FILE * file)
{
//todo -- new version with int as index 
 //HEADER
    fwrite(&numFace, 4, 1, file);
    fwrite(&numVert, 4, 1, file);

    fwrite(&rad, 4, 1, file);

    fwrite(&min, 12, 1, file);
    fwrite(&max, 12, 1, file);
    fwrite(&off, 12, 1, file);

    //reserved -- 32 bytes
    int temp[8] = {0};    
    fwrite(temp, 32, 1, file);

  //DATA
    fwrite(vecIndex, numFace*3, 4, file);
    fwrite(vecVert, 32, numVert, file);

}//writefile


//note -- mdx4 no longer has a header id
void 
xMdx4::loadFile(std::string fname)
  {
    char * data;  FILE * f; int size;

      f = fopen(fname.c_str(), "rb");
      if (f == 0) { return; }
      fseek(f, 0, SEEK_END);
      size = ftell(f);
      fseek(f, 0, SEEK_SET);
      data = (char*) malloc(size);
      fread(data, size, 1, f);
      fclose(f);

        readMem(data, 0);
         
    free(data);
  }//loadfile

  
  

void 
xMdx4::calcMinMax(int maxv)
{
  int i, num;  gamex::xVec3f * p;
  min = 999999999.0f;  max = -999999999.0f;
  num = numVert;
  if (maxv>0 && num > maxv) { num = maxv;}
  for (i = 0; i < num; i+=1)
  {
    p = &(vecVert[i].pos);
    if (p->x < min.x) { min.x = p->x; }    if (p->x > max.x) { max.x = p->x; }
    if (p->y < min.y) { min.y = p->y; }    if (p->y > max.y) { max.y = p->y; }
    if (p->z < min.z) { min.z = p->z; }    if (p->z > max.z) { max.z = p->z; }
  }//nexti

}//calcminmax





void
xMdx4::copyMesh(xMdx4 * mesh)
{
  // if (mesh == this) { } //throw a warning maybe (for now lets assume this wont happen)

  clear();

  //other mesh is empty? -> we are done
  if (mesh->numFace <= 0) { return; }

  numFace = mesh->numFace;
  numVert = mesh->numVert;

  drawFace = mesh->drawFace;
       
  int numIndex;
  numIndex = numFace * 3;
  vecIndex = new int[numIndex];  
  vecVert = new mVertx[numVert];

  memcpy(&(vecIndex[0]),&(mesh->vecIndex[0]), numIndex * 4);
  memcpy(&(vecVert[0]),&(mesh->vecVert[0]), numVert * 32);  


  rad = mesh->rad;

  min = mesh->min;
  max = mesh->max;
  off = mesh->off;

}//copymesh


void 
xMdx4::moveMesh(float mx, float my, float mz)
{
  int i, num;
  gamex::xVec3f m;
  m.setValue(mx,my,mz);

  num = numVert;
  for (i = 0; i < num; i++) { vecVert[i].pos += m; }
}//movemesh


void 
xMdx4::uniScale(float s)  { scaleMesh(s, s, s); }


void 
xMdx4::scaleMesh(float sx, float sy, float sz)
{
  int i, num;
  gamex::xVec3f s;
  s.setValue(sx,sy,sz);

  num = numVert;
  for (i = 0; i < num; i++) { vecVert[i].pos *= s; }

}//scalemesh


void 
xMdx4::transMesh(float * mat)
{
 int i, num;
 float ax, ay, az;
 num = numVert;

  for (i = 0; i < num; i+=1) 
  { 
    ax = vecVert[i].pos.x;
    ay = vecVert[i].pos.y;
    az = vecVert[i].pos.z;
    vecVert[i].pos.x = ax * mat[0] + ay * mat[4] + az * mat[8] + mat[12];
    vecVert[i].pos.y = ax * mat[1] + ay * mat[5] + az * mat[9] + mat[13];
    vecVert[i].pos.z = ax * mat[2] + ay * mat[6] + az * mat[10] + mat[14];
  }
}//transmesh


void 
xMdx4::flipMesh(void)
{
  int i, num; int f;
  num = numFace*3;
  for(i=0;i<num;i+=3)
  {
    f =vecIndex[i+1];
    vecIndex[i+1]=vecIndex[i+2];
    vecIndex[i+2]=f;
  }//nexti

}//flipmesh



int 
xMdx4::getByteSize(void)
{
  int ret;
  ret = (numFace*3*4) + numVert * sizeof(mVertx);
  ret += sizeof(xMdx4); // ~120 bytes
  return ret;
}//getsize

void
xMdx4::scaleUV(float sx, float sy)
{
 int i, num;
 num = numVert;
  for (i = 0; i < num; i++)
  { vecVert[i].u *= sx; vecVert[i].v *= sy;  }
}//scaleuv

void
xMdx4::moveUV(float mx, float my)
{
 int i, num;
 num = numVert;
 for (i = 0; i < num; i++)
 { vecVert[i].u += mx; vecVert[i].v += my;  }

}//scaleuv


void 
xMdx4::render(bool bColor)
{
  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  if (bColor) { glEnableClientState(GL_COLOR_ARRAY); }

  if (bColor) { glColorPointer(4, GL_UNSIGNED_BYTE, 32, &(vecVert[0].rgba) ); }
    
  
   glTexCoordPointer(2, GL_FLOAT, 32, &(vecVert[0].u));

   //vertex should be last
     glVertexPointer(3, GL_FLOAT, 32, &(vecVert[0].pos.x));   

   glDrawElements(GL_TRIANGLES, drawFace*3, GL_UNSIGNED_INT, vecIndex); 

  if (bColor) { glDisableClientState(GL_COLOR_ARRAY); }
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);

}//render
  

void 
xMdx4::initEmpty2(int numf, int numv)
{
 clear();

  numFace = numf;  drawFace = numf;
  numVert = numv;

  vecIndex = new int[numFace * 3];
  vecVert = new mVertx[numVert];
  memset(vecVert, 0, 32 * numVert);
}//initempty2

void 
xMdx4::decalClean(int numf, int numv)
{
  int * vi; mVertx * vv;
  if (vecVert == 0) { return; }
  if (vecIndex == 0) { return; }  
  if (numf <= 0 || numv <= 0) { clear(); return;}
  vv = new mVertx[numv];
  vi = new int[numf * 3];
  memcpy(vv, vecVert, 32 * numv);
  memcpy(vi, vecIndex, numf * 3 * 4);
  clear();
  vecVert = vv;
  vecIndex = vi;
  drawFace = numf;
  numFace = numf;
  numVert = numv;
}//decalclean


void 
xMdx4::initEmpty(int num)
{
  clear();

  numFace = num;  drawFace = 0;
  numVert = num * 3;

  vecIndex = new int[numFace * 3];
  vecVert = new mVertx[numVert];

  int i;  int numind;
  numind = numFace * 3;
  for (i = 0; i < numind; i+=1)  {    vecIndex[i] = i;  }
  memset(vecVert, 0, 32 * numVert);
}//initempty



void 
xMdx4::planeUvXZ(float cx, float cz, float rad, int maxv)
{
  if (maxv<0) {maxv=numVert;}
  int i; float u,v; float ax,az;
  float irad; irad = 1.0f/rad;
  for (i=0;i<maxv;i+=1)
  {
   ax = vecVert[i].pos.x;
   az = vecVert[i].pos.z;
   u = (cx-ax)*irad;
   v = (cz-az)*irad;
   vecVert[i].u = (u*0.5f)+0.5f;
   vecVert[i].v = (v*0.5f)+0.5f;
  }//nexti
}//planeuvxz


void 
xMdx4::planarUvXZ(gamex::xVec3f smin, gamex::xVec3f smax, int maxv)
{
  int i;  float w, d, h;  float rx, rz; // float ax, ay, az;

  w = smax.x - smin.x;
  h = smax.y - smin.y;
  d = smax.z - smin.z;

  if (maxv > numVert) { maxv = numVert; }

    //idea from
   // http://devmaster.net/posts/21409/uvw-unwrap-algorithms

  for (i = 0; i < maxv; i+=1)
  {
   
    rx = vecVert[i].pos.x - smin.x;  
    rz = vecVert[i].pos.z - smin.z; 
    vecVert[i].u = (rx) / w;
    vecVert[i].v = (rz) / d;
  // printf("%0.2f %0.2f \n", vecVert[i].u, vecVert[i].v);

  }//nexti

}//planaruv


void 
xMdx4::projectUv(float cx,float cy,float cz, 
   float ux, float uy, float uz,  float sx, float sy, float sz,  
   float urad, float srad, int maxv)
{

 float ax, ay, az; float u, v; int i;
 for (i = 0; i < maxv; i+=1)
 {
   ax = vecVert[i].pos.x;
   ay = vecVert[i].pos.y;
   az = vecVert[i].pos.z;
  
   v = ux *(cx-ax) +  uy *(cy-ay)  + uz*(cz-az);
   u = sx *(cx-ax) +  sy *(cy-ay)  + sz*(cz-az);
   v /= urad;   u /= srad;

     u *= 0.5f;   v *= 0.5f;
     u += 0.5f;   v += 0.5f;

   vecVert[i].u = u;
   vecVert[i].v = v;
 }//nexti
}//projectuv


void 
xMdx4::perspUv(float * m, int maxv, gamex::xVec3f cp)
{
  //transform all vertices by matrix m[16]
  //usually for frustum projection
 mVertx * a; gamex::xVec3f p; int i;
 float u, v, w; float z;
 for (i = 0; i < maxv; i+= 1)
 {
   a = &vecVert[i];
   p = a->pos;

    u = m[0] * p.x + m[4] * p.y + m[8] * p.z + m[12]; 
    v = m[1] * p.x + m[5] * p.y + m[9] * p.z + m[13];   
    z = m[2] * p.x + m[6] * p.y + m[10] * p.z + m[14];
    w = m[3] * p.x + m[7] * p.y + m[11] * p.z+ m[15];

    p -= cp;
    w = p.getMag();

    a->u = (u / w) ;    a->v = (v / w) ; 
    a->u *= 0.5f;     a->v *= -0.5f; 
    a->u += 0.5f; a->v += 0.5f;

 }//nexti

}//perspuv


inline static float fastAbs(float i) { return i < 0.0f ? -i : i; }

//http://www.whisqu.se/per/docs/graphics8.htm
void 
xMdx4::fakePhongUv(float cx, float cy, float cz, float rad, int maxv, gamex::xVec3f * vcrgb, float va)
{
 gamex::xVec3f ab, ac, norm; gamex::xVec3f vlight;
 gamex::xVec3f ta, bt; gamex::xVec3f w;
 int i; int k; int c; float u, v; float t;
 float irad;  irad = 1.0f / rad;

  if (vcrgb == 0) { return; } //todo -- error

  //todo -- clamp color (?)
  if (vcrgb->x>1.0f) { vcrgb->x = 1.0f; } else if (vcrgb->x < 0.0f) { vcrgb->x = 0.0f; }
  if (vcrgb->y>1.0f) { vcrgb->y = 1.0f; } else if (vcrgb->y < 0.0f) { vcrgb->y = 0.0f; }
  if (vcrgb->z>1.0f) { vcrgb->z = 1.0f; } else if (vcrgb->z < 0.0f) { vcrgb->z = 0.0f; }

  c = int(vcrgb->z * 0xFF) << 16;
  c |= int(vcrgb->y * 0xFF) << 8;
  c |= int(vcrgb->x * 0xFF);


 vlight.setValue(cx,cy,cz);
 
 for (i = 0; i < maxv; i+= 3)
 {
  ab = vecVert[i].pos - vecVert[i+1].pos;
  ac = vecVert[i].pos - vecVert[i+2].pos; 
  norm.setCross(ab, ac); norm.normalise();
  ta = (ab-ac); ta.normalise();
  bt.setCross(ta, norm); bt.normalise();


    //todo  T B N
   // N is face normal
   // T  is ab-ac normalised (u)
   // B is  T cross N        (v)
   //dot product it to the  vertexpos-light

  for (k=0;k<3;k+=1)
  {
  
    w = vlight - vecVert[i+k].pos;  

    //distance doesnt seem to be a factor (?)
    //so now its the same as the cube mapping
   
    u = (((w.x * ta.x)+(w.y*ta.y)+(w.z*ta.z))/rad )*0.5f+ 0.5f;
    v = (((w.x * bt.x)+(w.y*bt.y)+(w.z*bt.z))/rad )*0.5f + 0.5f;

    vecVert[i+k].u = u;    vecVert[i+k].v = v;

    int a;  a = 128;
     t = ((w.x * norm.x) + (w.y * norm.y) + (w.z * norm.z)) / rad;

      if (t > 1.0f) { t = 1.0f; }
      if (t < 0.0f) { t = 0.0f; }
       t = 1.0f - t;
       t *= va;
 
     a = int(t * 0xFF);
    vecVert[i+k].rgba = c | ( a<< 24);

  }//nextk
 }//nexti

}//fakePhongUv



void 
xMdx4::initPlaneXZ(float scale, float u0, float v0, float u1, float v1)
{
  clear();

    float neg;    float pos;

    neg = -0.5f * scale;    pos = 0.5f * scale;

    numFace = 2; drawFace = numFace;
    numVert = 4;


    vecIndex = new int[numFace * 3];
    vecVert = new mVertx[numVert];

    vecIndex[0] = 1;    vecIndex[1] = 0;    vecIndex[2] = 2;
    vecIndex[3] = 1;    vecIndex[4] = 2;    vecIndex[5] = 3;

    int i;    i = 0;
    vecVert[i].pos.setValue(neg, 0.0f, neg);  
    vecVert[i].u = u1;    vecVert[i].v = v0;
    vecVert[i].rgba=0xFFffFFff; i+=1;

    vecVert[i].pos.setValue(pos, 0.0f, neg);   
    vecVert[i].u = u0;    vecVert[i].v = v0; 
    vecVert[i].rgba=0xFFffFFff; i+=1;
  
    vecVert[i].pos.setValue(neg, 0.0f, pos);   
    vecVert[i].u = u1;    vecVert[i].v = v1; 
    vecVert[i].rgba=0xFFffFFff; i+=1;
    
    vecVert[i].pos.setValue(pos, 0.0f, pos);  
    vecVert[i].u = u0;    vecVert[i].v = v1;
    vecVert[i].rgba=0xFFffFFff; i+=1;



}//initplanexy

 
void 
xMdx4::getAvgRgba(float * out)
{
  float temp[4] = {0.0f, 0.0f, 0.0f, 0.0f}; 
  float ret[4] = {0.0f, 0.0f, 0.0f, 0.0f}; 

  int i;
  for (i=0;i<numVert;i+=1)
  {
    rgbaToFloat(vecVert[i].rgba, temp);
    ret[0] += temp[0];
    ret[1] += temp[1];
    ret[2] += temp[2];
    ret[3] += temp[3];
  }//nexti

  if (out == 0) { return; }

  float n; n = 1.0f / float(numVert);
  for (i=0;i<4;i+=1)
  { out[i] = ret[i] * n; }

}//getavgrgba



void 
xMdx4::calcNormal(void)
{
  if (numFace<=0 || numVert <=0) { return; }
  
  gamex::xVec3f * nvert;
  gamex::xVec3f e0, e1;
  gamex::xVec3f norm;
  int num; int i;
  char rn[4];
  
  nvert = new gamex::xVec3f[ numVert ];
  num = numFace * 3; //todo -- use drawface
  for (i=0;i<num;i+=3)
  {
     e0 =   vecVert [ vecIndex[i+1] ].pos - vecVert [ vecIndex[i] ].pos;
     e1 =   vecVert [ vecIndex[i+2] ].pos - vecVert [ vecIndex[i] ].pos;
    
    norm.setCross(e0, e1);
    nvert[ vecIndex[i] ] += norm;
    nvert[ vecIndex[i+1] ] += norm;
    nvert[ vecIndex[i+2] ] += norm;
         
  }//nexti
  
  for (i=0;i<numVert;i+=1)
  {
    nvert[i].normalise();
    rn[0] = (char) ( nvert[i].x * 127 );    
    rn[1] = (char) ( nvert[i].y * 127 );    
    rn[2] = (char) ( nvert[i].z * 127 );    
 
    //store the normal in v2 
    //so glass movers can have vertex colors
    //vecVert[i].rgba = (rn[0]) | (rn[1]<<8) | (rn[2]<<16) ; 

    //or i could just use union
    // so many choices
    int * n;
    n = (int *) &vecVert[i].v2;
    *n = (rn[0]) | (rn[1]<<8) | (rn[2]<<16) ; 
    
    //int n;
   // n =  (rn[0]) | (rn[1]<<8) | (rn[2]<<16) ; 
   // memcpy(&vecVert[i].v2, &n, 4);
 
  }//nexti
  
  delete [] nvert;  
}//calcnormal


//vertices to use only one tris normal
//proper would be a tri using 3 unique vertex
//todo -- this doesnt work right and so disabled
/*
void 
xMdx4::calcNormalFlat(void)
{
  if (numFace<=0 || numVert <=0) { return; }
  
  gamex::xVec3f * nvert;
  gamex::xVec3f e0, e1;
  gamex::xVec3f norm;
  int num; int i;
  char rn[4];
  
  nvert = new gamex::xVec3f[ numVert ];
  num = numFace * 3; //todo -- use drawface
  for (i=0;i<num;i+=3)
  {
     e0 =   vecVert [ vecIndex[i+1] ].pos - vecVert [ vecIndex[i] ].pos;
     e1 =   vecVert [ vecIndex[i+2] ].pos - vecVert [ vecIndex[i] ].pos;
    
    norm.setCross(e0, e1);
    nvert[ vecIndex[i] ] = norm;
    nvert[ vecIndex[i+1] ] = norm;
    nvert[ vecIndex[i+2] ] = norm;
         
  }//nexti
  
  for (i=0;i<numVert;i+=1)
  {
    nvert[i].normalise();
    rn[0] = (char) ( nvert[i].x * 127 );    
    rn[1] = (char) ( nvert[i].y * 127 );    
    rn[2] = (char) ( nvert[i].z * 127 );    
 
    vecVert[i].rgba = (rn[0]) | (rn[1]<<8) | (rn[2]<<16) ; 
 
  }//nexti
  
  delete [] nvert;  
}//calcnormalflat
*/

void 
xMdx4::initPlaneXY(float scale, float u0, float v0, float u1, float v1)
{
  clear();

    float neg;    float pos;

    neg = -0.5f * scale;    pos = 0.5f * scale;

    numFace = 2; drawFace = numFace;
    numVert = 4;


    vecIndex = new int[numFace * 3];
    vecVert = new mVertx[numVert];

    vecIndex[0] = 0;    vecIndex[1] = 1;    vecIndex[2] = 2;
    vecIndex[3] = 2;    vecIndex[4] = 1;    vecIndex[5] = 3;

    int i;    i = 0;
    vecVert[i].pos.setValue(neg, neg, 0.0f);    vecVert[i].u = u0;    vecVert[i].v = v1; i+=1;
    vecVert[i].pos.setValue(pos, neg, 0.0f);    vecVert[i].u = u1;    vecVert[i].v = v1; i+=1;
    vecVert[i].pos.setValue(neg, pos, 0.0f);    vecVert[i].u = u0;    vecVert[i].v = v0; i+=1;
    vecVert[i].pos.setValue(pos, pos, 0.0f);    vecVert[i].u = u1;    vecVert[i].v = v0; i+=1;

}//initplanexz






static int vecFace_cube[] =  
     {  1, 0, 2, 1, 2, 3,
        1 + 4, 2 + 4, 0 + 4,  1 + 4, 3 + 4, 2 + 4,
        1 + 8, 2 + 8, 0 + 8,  1 + 8, 3 + 8, 2 + 8,
        1 + 12, 0 + 12, 2 + 12,  1 + 12, 2 + 12, 3 + 12,
        1 + 16, 2 + 16, 0 + 16,  1 + 16, 3 + 16, 2 + 16,
        1 + 20, 0 + 20, 2 + 20,  1 + 20, 2 + 20, 3 + 20};


void 
xMdx4::initBox(float scale)
{
    clear();

    float neg;
    float pos;

    neg = -0.5f * scale;
    pos = 0.5f * scale;

    numFace = 12;  
    numVert = 24;

    drawFace = numFace;

    vecIndex = new int[numFace * 3];
    vecVert = new mVertx[numVert];
    
    memcpy(vecIndex, vecFace_cube, 12*3*4);
    
/*
//template
    vecVert[i].pos.setValue(neg, neg, neg);    vecVert[i].u = 0.0f;    vecVert[i].v = 0.0f; i+=1;
    vecVert[i].pos.setValue(neg, neg, neg);    vecVert[i].u = 0.0f;    vecVert[i].v = 0.0f; i+=1;
    vecVert[i].pos.setValue(neg, neg, neg);    vecVert[i].u = 0.0f;    vecVert[i].v = 0.0f; i+=1;
    vecVert[i].pos.setValue(neg, neg, neg);    vecVert[i].u = 0.0f;    vecVert[i].v = 0.0f; i+=1;
 */


    int i;
    i = 0;
    vecVert[i].pos.setValue(neg, neg, neg);    vecVert[i].u = 1.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(pos, neg, neg);    vecVert[i].u = 0.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(neg, pos, neg);    vecVert[i].u = 1.0f;    vecVert[i].v = 0.0f; i+=1;
    vecVert[i].pos.setValue(pos, pos, neg);    vecVert[i].u = 0.0f;    vecVert[i].v = 0.0f; i+=1;
 
    vecVert[i].pos.setValue(neg, neg, pos);    vecVert[i].u = 0.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(pos, neg, pos);    vecVert[i].u = 1.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(neg, pos, pos);    vecVert[i].u = 0.0f;    vecVert[i].v = 0.0f; i+=1;
    vecVert[i].pos.setValue(pos, pos, pos);    vecVert[i].u = 1.0f;    vecVert[i].v = 0.0f; i+=1;

    vecVert[i].pos.setValue(pos, neg, neg);    vecVert[i].u = 1.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(pos, pos, neg);    vecVert[i].u = 1.0f;    vecVert[i].v = 0.0f; i+=1;
    vecVert[i].pos.setValue(pos, neg, pos);    vecVert[i].u = 0.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(pos, pos, pos);    vecVert[i].u = 0.0f;    vecVert[i].v = 0.0f; i+=1;
 
    vecVert[i].pos.setValue(neg, neg, neg);    vecVert[i].u = 0.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(neg, pos, neg);    vecVert[i].u = 0.0f;    vecVert[i].v = 0.0f; i+=1;
    vecVert[i].pos.setValue(neg, neg, pos);    vecVert[i].u = 1.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(neg, pos, pos);    vecVert[i].u = 1.0f;    vecVert[i].v = 0.0f; i+=1;

    vecVert[i].pos.setValue(neg, neg, neg);    vecVert[i].u = 1.0f;    vecVert[i].v = 0.0f; i+=1;
    vecVert[i].pos.setValue(pos, neg, neg);    vecVert[i].u = 0.0f;    vecVert[i].v = 0.0f; i+=1;
    vecVert[i].pos.setValue(neg, neg, pos);    vecVert[i].u = 1.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(pos, neg, pos);    vecVert[i].u = 0.0f;    vecVert[i].v = 1.0f; i+=1;

    vecVert[i].pos.setValue(neg, pos, neg);    vecVert[i].u = 1.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(pos, pos, neg);    vecVert[i].u = 0.0f;    vecVert[i].v = 1.0f; i+=1;
    vecVert[i].pos.setValue(neg, pos, pos);    vecVert[i].u = 1.0f;    vecVert[i].v = 0.0f; i+=1;
    vecVert[i].pos.setValue(pos, pos, pos);    vecVert[i].u = 0.0f;    vecVert[i].v = 0.0f; i+=1;


}//initbox






static int vecIndex_cylinder[] = {6,5,4,4,3,2,2,1,0,4,2,0,6,4,0,7,6,0,0,1,9,9,8,0,1,2,10,10,9,1,
2,3,11,11,10,2,3,4,12,12,11,3,4,5,13,13,12,4,5,6,14,14,13,5,6,7,15,15,14,6,7,0,8,
8,15,7,8,9,10,10,11,12,12,13,14,10,12,14,8,10,14,15,8,14}; 

static float vecVert_cylinder[] = {0.5f,-0.5f,0.0f,0.35f,-0.5f,-0.35f,-0.01f,-0.5f,-0.5f,-0.36f,-0.5f,-0.35f,-0.5f,-0.5f,0.01f,
-0.36f,-0.5f,0.36f,0.0f,-0.5f,0.5f,0.35f,-0.5f,0.36f,0.5f,0.5f,0.0f,0.35f,0.5f,-0.35f,-0.01f,0.5f,-0.5f,
-0.36f,0.5f,-0.35f,-0.5f,0.5f,0.01f,-0.36f,0.5f,0.36f,0.0f,0.5f,0.5f,0.35f,0.5f,0.36f};

//numface 28  numuv 16  numvert 16 

void
xMdx4::initCylinder(float r, float h)
{
  clear();
 
   numFace = 28;  
   numVert = 16;

   drawFace = numFace;

    vecIndex = new int[numFace * 3];
    vecVert = new mVertx[numVert];
    
    memcpy(vecIndex, vecIndex_cylinder, numFace * 3 * 4);
    
    int i; mVertx * v;
    int k; float * vec;
    vec = vecVert_cylinder;
    for (i=0;i<numVert;i+=1)
    {
      k = i * 3;
      v = &vecVert[i];
      v->pos.setValue(vec[k]*r,vec[k+1]*h, vec[k+2]*r); 
      v->u=0; v->v=0;
      v->rgba = 0;      
    }//nexti
    
}//initcylinder


bool 
xMdx4::hasVbo(void)
{ return indexBuf != 0; }





void 
xMdx4::clearVbo(void)
{
  if (indexBuf == 0) { return; }

  glDeleteBuffersARB(1, &indexBuf);
  glDeleteBuffersARB(1, &vertBuf);
  
  indexBuf = 0;
  vertBuf = 0;

}//clear




void 
xMdx4::makeVbo(void)
{
  clearVbo();

  //http://www.songho.ca/opengl/gl_vbo.html
  //http://nehe.gamedev.net/tutorial/vertex_buffer_objects/22002/
  //http://www.opengl.org/wiki/Vertex_Specification_Best_Practices
  //http://onesadcookie.com/svn/Kiloplane/naive_vbo_renderer.c
  //http://www.opengl.org/sdk/docs/man/xhtml/glBufferData.xml

  glGenBuffersARB(1, &indexBuf);
   glBindBufferARB(GL_ELEMENT_ARRAY_BUFFER_ARB, indexBuf);
   glBufferDataARB(GL_ELEMENT_ARRAY_BUFFER_ARB, numFace*3*4, vecIndex, GL_STATIC_DRAW_ARB);

  glGenBuffersARB(1, &vertBuf);
   glBindBufferARB(GL_ARRAY_BUFFER_ARB, vertBuf);
   glBufferDataARB(GL_ARRAY_BUFFER_ARB, numVert*32, vecVert, GL_DYNAMIC_DRAW); 

   glBindBufferARB(GL_ELEMENT_ARRAY_BUFFER_ARB, 0);
   glBindBufferARB(GL_ARRAY_BUFFER_ARB, 0);
}//makevbo

void 
xMdx4::renderVbo(void)
{ 
  if (indexBuf == 0) { render(false); return;  }


  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_COLOR_ARRAY);
   glBindBufferARB(GL_ELEMENT_ARRAY_BUFFER_ARB, indexBuf);
   glBindBufferARB(GL_ARRAY_BUFFER_ARB, vertBuf);  

      glColorPointer(4, GL_UNSIGNED_BYTE, 32, (char*)28 ); 
       glTexCoordPointer(2, GL_FLOAT, 32, (char*)12);
         glVertexPointer(3, GL_FLOAT, 32, 0);   

    glBindBufferARB(GL_ARRAY_BUFFER_ARB, 0); 
    glBindBufferARB(GL_ELEMENT_ARRAY_BUFFER_ARB, 0);
  glDisableClientState(GL_COLOR_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);

}//rendervbo



void 
xMdx4::updateVboVertex(void)
{
  if (vertBuf == 0) { return; }

   glBindBufferARB(GL_ARRAY_BUFFER_ARB, vertBuf);
   //glBufferDataARB(GL_ARRAY_BUFFER_ARB, numVert*32, vecVert, GL_DYNAMIC_DRAW); 

   //for update need to use sub so it doesnt reallocate it
   //http://www.opengl.org/sdk/docs/man/xhtml/glBufferSubData.xml
   glBufferSubDataARB(GL_ARRAY_BUFFER_ARB, 0, numVert*32, vecVert);

}//update



int normToInt(gamex::xVec3f &in)
{
  return ((int(in.x*127.0f)&0xFF)) | 
    ((int(in.y*127.0f)&0xFF) << 8) | 
    ((int(in.z*127.0f)&0xFF) << 16);
}//normtoint

void intToNorm(int rgba, gamex::xVec3f &out)
{
  //1.0f / 127.0f;
  //0,00787401574803149606299212598425
  out.x = float(rgba & 0xFF);
  out.y = float((rgba>>8) & 0xFF);
  out.z = float((rgba>>16) & 0xFF);
  out.x *= 0.007874015748031f;
  out.y *= 0.007874015748031f;
  out.z *= 0.007874015748031f;
}//inttonorm

void rgbaToFloat(int rgba, float * out)
{

  //1.0f / 255.0f
  //0,0039215686274509803921568627451
  out[0] = float((rgba)&0xFF) * 0.003921568627456f;
  out[1] = float((rgba>>8)&0xFF) * 0.003921568627456f;
  out[2] = float((rgba>>16)&0xFF) * 0.003921568627456f;
  out[3] = float((rgba>>24)&0xFF) * 0.003921568627456f;
}//rgbatofloat


//need an rgba[4] as input
unsigned int floatToRgba(float * rgba)
{
  return ((int(rgba[0]*255.0f)&0xFF)) | 
    ((int(rgba[1]*255.0f)&0xFF) << 8) | 
    ((int(rgba[2]*255.0f)&0xFF) << 16) | 
    ((int(rgba[3]*255.0f)&0xFF) << 24);
}//getcol


void
xMdx4::setSkinExt(int skinid, int mid, int start, int num) 
{
  if (numSkin >= MAXMDXSURF) { return;}
  int i; i = numSkin; numSkin += 1; 
  vecSkin[i].skin = skinid;
  vecSkin[i].start = start;
  vecSkin[i].num = num;
}//setskinext  


