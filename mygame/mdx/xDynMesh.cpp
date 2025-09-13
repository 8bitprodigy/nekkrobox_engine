#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch


#include "xDynMesh.h"



xDynMesh::xDynMesh(void)
{ maxIndex = 0; maxVert = 0; itFace = 0; itVert = 0; }
xDynMesh::xDynMesh(int ntri)
{
 maxIndex = 0; maxVert = 0; itFace = 0; itVert = 0; 
 initTri(ntri);
}//ctor2

xDynMesh::xDynMesh(int nf, int nv)
{
 maxIndex = 0; maxVert = 0; itFace = 0; itVert = 0; 
 init(nf,nv);
}//ctor2

void 
xDynMesh::clear(void)
{ mesh.clear(); maxIndex = 0; maxVert = 0;  itFace = 0; itVert = 0;}


void 
xDynMesh::addVert(mVertx & v0)
{
  //mesh.vecIndex[itFace] = itFace; itFace += 1;
  mesh.vecVert[itVert] = v0; itVert += 1;

}//addvert


void
xDynMesh::addMesh(xMdx4 * m, float ax, float ay, float az)
{
  if (itFace+m->numFace >= maxIndex || itVert+m->numVert >= maxVert) { return; }
  
  int i;int num;
  num = m->numFace * 3;
  for (i=0;i<num;i+=1)
  { mesh.vecIndex[itFace] = m->vecIndex[i] + itVert; itFace += 1; }

  mVertx  * a;
  num = m->numVert;
  for (i=0;i<num;i+=1)
  { 
    a = &mesh.vecVert[itVert];
    mesh.vecVert[itVert] = m->vecVert[i]; 
     a->pos.x += ax; 
     a->pos.y += ay; 
     a->pos.z += az; 

     //todo -- set uv and rgb .. ?

    itVert += 1;
    
  }//nexti

  mesh.drawFace += m->numFace;

}//addmesh



void
xDynMesh::addQuad(mVertx & v0, mVertx & v1, mVertx & v2, mVertx & v3 )
{
  if (itFace+6 >= maxIndex || itVert+4 >= maxVert) { return; }
  mesh.vecIndex[itFace]   = itVert;
  mesh.vecIndex[itFace+1] = itVert+1;
  mesh.vecIndex[itFace+2] = itVert+2;
  mesh.vecIndex[itFace+3] = itVert+2;
  mesh.vecIndex[itFace+4] = itVert+1;
  mesh.vecIndex[itFace+5] = itVert+3;

  mesh.vecVert[itVert] = v0;
  mesh.vecVert[itVert+1] = v1;
  mesh.vecVert[itVert+2] = v2;
  mesh.vecVert[itVert+3] = v3;

  itFace += 6;
  itVert += 4;
  mesh.drawFace += 2;
}//addquad



void
xDynMesh::addTri(mVertx & v0, mVertx & v1, mVertx & v2)
{
  if (itFace >= maxIndex || itVert >= maxVert) { return; }
  mesh.vecIndex[itFace]   = itVert;
  mesh.vecIndex[itFace+1] = itVert+1;
  mesh.vecIndex[itFace+2] = itVert+2;

  mesh.vecVert[itVert] = v0;
  mesh.vecVert[itVert+1] = v1;
  mesh.vecVert[itVert+2] = v2;

  itFace += 3;
  itVert += 3;
  mesh.drawFace += 1;
}//addquad

void 
xDynMesh::reset(void)
{ itFace = 0; itVert = 0; mesh.drawFace = 0; }


void
xDynMesh::initTri(int ntri)
{
  mesh.initEmpty(ntri);
  maxIndex = (mesh.numFace*3) - 3;
  maxVert = mesh.numVert -  3;
  mesh.drawFace = 0;
}//inittri


void 
xDynMesh::init(int nf, int nv)
{
  mesh.initEmpty2(nf, nv);
  maxIndex = (nf*3) - 3;
  maxVert = nv - 3;
  mesh.drawFace = 0;
}//init

void 
xDynMesh::setMesh(xMdx4 & m)
{
  int nf;
  nf = itFace / 3;
  if (m.numFace<nf || m.numVert < itVert)
  {
    m.initEmpty2(nf, itVert);
  }

  m.drawFace = nf;

   memcpy(m.vecIndex, mesh.vecIndex,  itFace*sizeof(int)); //4
   memcpy(m.vecVert,  mesh.vecVert,  itVert*sizeof(mVertx)); //32
     

}//setmesh



unsigned int 
xDynMesh::getCol(float rc, float gc, float bc, float ac)
{
  //correct alpha or invisible for too big
  if (ac > 1.0f) { ac = 1.0f; }  if (ac < 0.0f) { ac = 0.0f; }

  //ABGR
  unsigned int ret;
  ret = 0;
  ret |= (int(rc*255)&0xFF); // << 16;
  ret |= (int(gc*255)&0xFF) << 8;
  ret |= (int(bc*255)&0xFF) << 16; 
  ret |= (int(ac*255)&0xFF) << 24; 
  return ret;
}//getcol



void
xDynMesh::addMeshBlock(xMdx4 * m, float ax, float ay, float az, float u0, float v0, float uw, float vw)
{
  if (itFace+m->numFace >= maxIndex || itVert+m->numVert >= maxVert) { return; }
  
  int i;int num;
  num = m->numFace * 3;
  for (i=0;i<num;i+=1)
  { mesh.vecIndex[itFace] = m->vecIndex[i] + itVert; itFace += 1; }

  mVertx  * a;
  num = m->numVert;
  for (i=0;i<num;i+=1)
  { 
    a = &mesh.vecVert[itVert];
    mesh.vecVert[itVert] = m->vecVert[i]; 
     a->pos.x += ax; 
     a->pos.y += ay; 
     a->pos.z += az; 

     a->u = u0 + a->u * uw;
     a->v = v0 + a->v * vw;

     a->rgba = 0xFFffFFff;

     //todo -- set uv and rgb .. ?

    itVert += 1;
    
  }//nexti

  mesh.drawFace += m->numFace;

}//addmesh