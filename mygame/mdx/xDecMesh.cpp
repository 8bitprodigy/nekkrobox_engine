#pragma warning (disable : 4996) //vc2010 no longer likes fopen
#pragma warning (disable : 4786)

#include "xDecMesh.h"
#include <stdio.h>


xDecMesh::xDecMesh(void)
{
  vecVert = 0;
  numVert = 0;
  maxVert = 0;
  vecIndex = 0;
  numFace = 0;
  bRigid = false;
}//ctor

xDecMesh::~xDecMesh(void)
{
  clear(); 
}//dtor


void xDecMesh::clear(void)
{
  if (vecVert != 0) { delete [] vecVert; vecVert = 0; }
  if (vecIndex != 0) { delete [] vecIndex; vecIndex = 0; }
  numVert = 0;
  numFace = 0;
}//clear

void xDecMesh::init(void)
{
  clear();
  if (maxVert < 4) { maxVert = 4;}
  vecVert = new xDecVert[maxVert];
}//init



//reindex based on id 
void xDecMesh::optMesh(void)
{
  if (vecIndex != 0) { return; } //already optimised
  if (vecVert == 0) { return; } //no vertices
  int i; 
  int k;
  numFace = numVert / 3;
  vecIndex = new int[numVert];
  for (i=0;i<numVert;i+=1)
  {
    vecIndex[i] = i;
  }//nexti


  xDecVert * temp;
  temp = new xDecVert[numVert];
  int it; int rep;
  it = 0;

  //it seems correct ..
  //so how we lose triangles?

  xDecVert * a;
  for (i=0;i<numVert;i+=1)
  {
    a = &vecVert[ vecIndex[i] ];
    rep = -1;
    
    for (k=0;k<it;k+=1)
    {
      if (temp[k].id == a->id)
      { 
        rep = k; 
        //strange but same
        //printf("same id %d -- u[%0.2f][%0.2f]  v[%0.2f][%0.2f] \n", a->id, a->u, temp[k].u, a->v, temp[k].v );
        // printf("same id %d pos[%0.2f][%0.2f][%0.2f] apos[%0.2f][%0.2f][%0.2f] \n",
        // a->id, temp[k].pos.x, temp[k].pos.y, temp[k].pos.z,  a->pos.x, a->pos.y, a->pos.z);
        break;
      }
    }//nextk
    
    //rep = -1;
    if (rep == -1) 
    { 
      temp[it] = *a; 
      rep = it; 
      it += 1; 
    }//endif

    // printf("newindex %d -> %d \n", i, rep);
    vecIndex[i] = rep;
  
  }//nexti

  //printf("decmesh optimisation: %d -> %d \n", numVert, it);

  delete [] vecVert;
  numVert = it;
  vecVert = temp;

  /*
   vecVert = new xDecVert[numVert];
   memcpy(vecVert, temp,  numVert * sizeof(xDecVert) );
   delete [] temp;
*/

}//optmesh


