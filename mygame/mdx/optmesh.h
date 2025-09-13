
namespace optMesh
{

//todo -- for now its fixed size
  int numVert = 0;
  mVertx vecVert[32768];

  //todo -- threshold?
  int getVert(mVertx * prev)
  {
    int i; mVertx * v;
    for (i=0; i<numVert; i+=1)
    {
      v = &vecVert[i];
      if (v->pos.x != prev->pos.x) { continue; }
      if (v->pos.y != prev->pos.y) { continue; }
      if (v->pos.z != prev->pos.z) { continue; }
      if (v->u != prev->u) { continue; }
      if (v->v != prev->v) { continue; }
      if (v->u2 != prev->u2) { continue; }
      if (v->v2 != prev->v2) { continue; }    
      if (v->rgba != prev->rgba) { continue; }
      //normal too?
      
      return i;
    }//nexti

    return -1;
  }//getVert

  //uses drawface as new number of faces
  void optMesh(xMdx4 * mesh)
  {
      //todo -- check if mesh has faces 
      if (mesh->vecVert == 0) { return; }
      
      int * vecFace;
      int num; int i; int k; mVertx * v;
      int p;
      
      //vecFace = mesh->vecIndex;
      numVert = 0;
      
      num = mesh->drawFace * 3;
      vecFace = new int[num];

      //num = mesh->numFace * 3;
      for (i = 0; i < num; i += 1)
      {
        k = mesh->vecIndex[i];
        v = &mesh->vecVert[k];
        p = getVert(v);
        if (p == -1) { vecVert[numVert] = *v; p = numVert; numVert +=1; }
        vecFace[i] = p;
      }//nexti
      
      delete [] mesh->vecVert;
      delete [] mesh->vecIndex;
      mesh->vecVert = new mVertx[numVert];
      mesh->numVert = numVert;
      memcpy(mesh->vecVert, vecVert, numVert*32 );
      mesh->vecIndex = vecFace;
      mesh->numFace = mesh->drawFace;
      
  }//optmesh

  void optMulti(xMdx4 * vec, int num)
  { int i;  for (i=0;i<num;i+=1) { optMesh(&vec[i]); } }

};//optmesh
    