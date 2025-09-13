#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch

#include "../../gamex/oglExt.h"


#include "xVolMesh.h"

#include "xMdx4.h"


xVolMesh::xVolMesh(void)
{ numTri = 0; numEdge = 0; vecTri = 0; vecEdge = 0; }

xVolMesh::~xVolMesh(void) 
{ clear(); }

void 
xVolMesh::clear(void)
{
  if (vecTri != 0) { delete [] vecTri; vecTri = 0; }
  if (vecEdge != 0) { delete [] vecEdge; vecEdge = 0; }
}//clear

void
xVolMesh::loadFile(std::string fname)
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
xVolMesh::readMem(void * mem, int i)
{
  clear();

  char * ptr;
  ptr = (char *) mem;

  i += 8; //"EDGEDATA"
  memcpy(&numTri,  ptr+i, 4); i += 4;
  memcpy(&numEdge, ptr+i, 4); i += 4;
  vecTri = new xEdgeTri[numTri];
  vecEdge = new xEdge[numEdge];
  memcpy(vecTri, ptr+i, 16*numTri); i+= 16*numTri;
  memcpy(vecEdge, ptr+i, 16*numEdge); i+= 16*numEdge;

}//readmem


//seperate gen volume and send as mesh?

void 
xVolMesh::drawVolMesh(xMdx4 * m, float nx, float ny, float nz, float nd)
{
    xEdgeTri * et;    xEdge * e; 
    mVertx * p0; mVertx * p1; mVertx * p2;
    gamex::xVec3f e0, e1;
    gamex::xVec3f enorm; 
    gamex::xVec3f w0, w1, w2, w3;
    int i; float dot;


    enorm.setValue(nx,ny,nz); enorm.normalise();

    for (i=0;i<numTri;i+=1)
    {
      et = &vecTri[i];

       p0 = &m->vecVert[et->v0];
       p1 = &m->vecVert[et->v1];
       p2 = &m->vecVert[et->v2];
 
       e0 = p0->pos - p1->pos;
       e1 = p0->pos - p2->pos;

       //interesting tech from beefquake
       // no need to normalise to see if we face the light
       // dot with the  cross product is enough  
       // https://github.com/mczero80/KMQuake2/blob/87c984801eae94b82c1874558f4818d196ce1c87/renderer/r_alias_md2.c
       
       dot =  (enorm.x * ((e0.y * e1.z) - (e0.z * e1.y)))+
              (enorm.y * ((e0.z * e1.x) - (e0.x * e1.z)))+
              (enorm.z * ((e0.x * e1.y) - (e0.y * e1.x)));

       if (dot < 0) { et->face = 1; } else { et->face = -1; }

       
    }//nexti
  
    //enorm.setValue(0, -256, 0);
   // enorm *= 256;

    enorm *= nd;
   // if (isKeyDown(KEY_G)) { glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); }

    for (i=0;i<numEdge;i+=1)
    {
      e = &vecEdge[i];
      if (vecTri[e->f0].face + vecTri[e->f1].face != 0) { continue; }
    
      p0 = &m->vecVert[e->v0];
      p1 = &m->vecVert[e->v1];
 
      w0 = p0->pos;
      w1 = p1->pos;
      w2 = w0; w2 += enorm; //w2.y -= 256;
      w3 = w1; w3 += enorm; //w3.y -= 256;

      //problematic
      //it also matters which face is the front one

      if (vecTri[e->f0].face == -1)
      {
        glBegin(GL_TRIANGLE_STRIP);
          glColor3f(1,1,0); glVertex3f(w0.x, w0.y, w0.z);
          glColor3f(0,1,1); glVertex3f(w2.x, w2.y, w2.z);
          glColor3f(1,1,0); glVertex3f(w1.x, w1.y, w1.z);
          glColor3f(0,1,1); glVertex3f(w3.x, w3.y, w3.z);
        glEnd();
      }
      else
      {
        glBegin(GL_TRIANGLE_STRIP);
          glColor3f(1,1,0); glVertex3f(w0.x, w0.y, w0.z);
          glColor3f(1,1,0); glVertex3f(w1.x, w1.y, w1.z);
          glColor3f(0,1,1); glVertex3f(w2.x, w2.y, w2.z);
          glColor3f(0,1,1); glVertex3f(w3.x, w3.y, w3.z);
        glEnd();
      }


    }//nexti

    //still need to draw cap
    //(all backfacing and all frontfacing tris
    // backfacing to be moved by normal)
    //draw cap in previous step beforehand?
    //nah, what about multiple lights

    for (i=0;i<numTri;i+=1)
    {
      et = &vecTri[i];
       p0 = &m->vecVert[et->v0];
       p1 = &m->vecVert[et->v1];
       p2 = &m->vecVert[et->v2];
       if (et->face == 1)
       {
        glBegin(GL_TRIANGLES);
          glVertex3f(p0->pos.x, p0->pos.y, p0->pos.z);
          glVertex3f(p1->pos.x, p1->pos.y, p1->pos.z);
          glVertex3f(p2->pos.x, p2->pos.y, p2->pos.z);       
        glEnd();
       }
       else
       {
        glBegin(GL_TRIANGLES);
          glVertex3f(p0->pos.x+enorm.x, p0->pos.y+enorm.y, p0->pos.z+enorm.z);
          glVertex3f(p1->pos.x+enorm.x, p1->pos.y+enorm.y, p1->pos.z+enorm.z);
          glVertex3f(p2->pos.x+enorm.x, p2->pos.y+enorm.y, p2->pos.z+enorm.z);       
        glEnd();
       }//endif

    }//nexti


}//drawvol





void 
xVolMesh::drawVolVert(gamex::xVec3f * vec, float nx, float ny, float nz, float nd)
{
    xEdgeTri * et;    xEdge * e; 
    gamex::xVec3f * p0; gamex::xVec3f * p1; gamex::xVec3f * p2;
    gamex::xVec3f e0, e1;
    gamex::xVec3f enorm; 
    gamex::xVec3f w0, w1, w2, w3;
    int i; float dot;


    enorm.setValue(nx,ny,nz); enorm.normalise();

    for (i=0;i<numTri;i+=1)
    {
      et = &vecTri[i];

       p0 = &vec[et->v0];
       p1 = &vec[et->v1];
       p2 = &vec[et->v2];
 
       e0 = *p0 - *p1;
       e1 = *p0 - *p2;

       //interesting tech from beefquake
       // no need to normalise to see if we face the light
       // dot with the  cross product is enough  
       // https://github.com/mczero80/KMQuake2/blob/87c984801eae94b82c1874558f4818d196ce1c87/renderer/r_alias_md2.c
       
       dot =  (enorm.x * ((e0.y * e1.z) - (e0.z * e1.y)))+
              (enorm.y * ((e0.z * e1.x) - (e0.x * e1.z)))+
              (enorm.z * ((e0.x * e1.y) - (e0.y * e1.x)));

       if (dot < 0) { et->face = 1; } else { et->face = -1; }

       
    }//nexti
  
    //enorm.setValue(0, -256, 0);
   // enorm *= 256;

    enorm *= nd;
   // if (isKeyDown(KEY_G)) { glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); }

    for (i=0;i<numEdge;i+=1)
    {
      e = &vecEdge[i];
      if (vecTri[e->f0].face + vecTri[e->f1].face != 0) { continue; }
    
      w0 = vec[e->v0];
      w1 = vec[e->v1];
      w2 = w0; w2 += enorm; //w2.y -= 256;
      w3 = w1; w3 += enorm; //w3.y -= 256;

      //problematic
      //it also matters which face is the front one

      if (vecTri[e->f0].face == -1)
      {
        glBegin(GL_TRIANGLES);
          glColor3f(1,1,0); glVertex3f(w0.x, w0.y, w0.z);
          glColor3f(0,1,1); glVertex3f(w2.x, w2.y, w2.z);
          glColor3f(1,1,0); glVertex3f(w1.x, w1.y, w1.z);

          glColor3f(1,1,0); glVertex3f(w1.x, w1.y, w1.z);
          glColor3f(0,1,1); glVertex3f(w2.x, w2.y, w2.z);
          glColor3f(0,1,1); glVertex3f(w3.x, w3.y, w3.z);
        glEnd();

        /*
        glBegin(GL_TRIANGLE_STRIP);
          glColor3f(1,1,0); glVertex3f(w0.x, w0.y, w0.z);
          glColor3f(0,1,1); glVertex3f(w2.x, w2.y, w2.z);
          glColor3f(1,1,0); glVertex3f(w1.x, w1.y, w1.z);
          glColor3f(0,1,1); glVertex3f(w3.x, w3.y, w3.z);
        glEnd();
        */
      }
      else
      {
        /*
        glBegin(GL_TRIANGLE_STRIP);
          glColor3f(1,1,0); glVertex3f(w0.x, w0.y, w0.z);
          glColor3f(1,1,0); glVertex3f(w1.x, w1.y, w1.z);
          glColor3f(0,1,1); glVertex3f(w2.x, w2.y, w2.z);
          glColor3f(0,1,1); glVertex3f(w3.x, w3.y, w3.z);
        glEnd();
        */
      
        glBegin(GL_TRIANGLES);
          glColor3f(1,1,0); glVertex3f(w0.x, w0.y, w0.z);
          glColor3f(1,1,0); glVertex3f(w1.x, w1.y, w1.z);
          glColor3f(0,1,1); glVertex3f(w2.x, w2.y, w2.z);
 
          glColor3f(0,1,1); glVertex3f(w2.x, w2.y, w2.z);
          glColor3f(1,1,0); glVertex3f(w1.x, w1.y, w1.z);
          glColor3f(0,1,1); glVertex3f(w3.x, w3.y, w3.z);
       glEnd();
       
      }


    }//nexti

    //still need to draw cap
    //(all backfacing and all frontfacing tris
    // backfacing to be moved by normal)
    //draw cap in previous step beforehand?
    //nah, what about multiple lights

    for (i=0;i<numTri;i+=1)
    {
      et = &vecTri[i];
       p0 = &vec[et->v0];
       p1 = &vec[et->v1];
       p2 = &vec[et->v2];
       if (et->face == 1)
       {
        glBegin(GL_TRIANGLES);
          glVertex3f(p0->x, p0->y, p0->z);
          glVertex3f(p1->x, p1->y, p1->z);
          glVertex3f(p2->x, p2->y, p2->z);       
        glEnd();
       }
       else
       {
        glBegin(GL_TRIANGLES);
          glVertex3f(p0->x+enorm.x, p0->y+enorm.y, p0->z+enorm.z);
          glVertex3f(p1->x+enorm.x, p1->y+enorm.y, p1->z+enorm.z);
          glVertex3f(p2->x+enorm.x, p2->y+enorm.y, p2->z+enorm.z);       
        glEnd();
       }//endif

    }//nexti


}//drawvolvert



namespace edgeGen {
    
  //remember -- these max values are for generation only 
  #define MAXEDGETRI 4096
  xEdgeTri vecTri[MAXEDGETRI];
  int numTri = 0;

  #define MAXEDGE 16384
  xEdge vecEdge[MAXEDGE];
  int numEdge = 0;

  //saves an mdvolume data
  void saveEdgeData(std::string fname)
  {
    FILE * f;
    f = fopen(fname.c_str(), "wb");
      fprintf(f, "EDGEDATA"); //8 bytes no 0 at end
      fwrite(&numTri, 4, 1, f);
      fwrite(&numEdge, 4, 1, f);

      fwrite(vecTri, 16, numTri, f);
      fwrite(vecEdge, 16, numEdge, f);
    fclose(f);

  }//saveedgedata


  int findEdge(int v0, int v1)
  {
    int i; xEdge * e;
    for (i=0;i<numEdge;i+=1)
    {
       e = &vecEdge[i];
       if (e->v0 == v0 && e->v1 == v1) { return i; }
    }//nexti
    return -1;
  }//findedge

  int findVert(xMdx4 * m, float ax, float ay, float az)
  {
    int i; mVertx * v;
    for (i=0;i<m->numVert;i+=1)
    {
      v = &m->vecVert[i];
      //todo -- use epsilon
      if (v->pos.x != ax) { continue; }
      if (v->pos.y != ay) { continue; }
      if (v->pos.z != az) { continue; }
      return i;
    }//nexti
    return -1;
  }//findvertex


  void buildEdge(xMdx4 * m)
  {
    //need to have a specialised model
    //without the uv islands
    //and with edges where each edge knows which tris it belongs to

    int i; int num; int k;
    mVertx * mv;
    xEdgeTri * et;
    xEdge * e;

    numTri = m->numFace;
    if (numTri <= 0) { return; }
    //better yet to just return or something (only used for generating though)
    if (numTri > MAXEDGETRI) { numTri = MAXEDGETRI; }
    num = numTri * 3;
    k = 0;  
    for (i=0;i<num;i+=3)
    {
      et = &vecTri[k]; k+=1;
      mv = &m->vecVert[ m->vecIndex[i] ];
      et->v0 = findVert(m, mv->pos.x, mv->pos.y, mv->pos.z);
      mv = &m->vecVert[ m->vecIndex[i+1] ];
      et->v1 = findVert(m, mv->pos.x, mv->pos.y, mv->pos.z);
      mv = &m->vecVert[ m->vecIndex[i+2] ];
      et->v2 = findVert(m, mv->pos.x, mv->pos.y, mv->pos.z);
    }//nexti

    for (i=0;i<numTri;i+=1)
    {
      et = &vecTri[i];

      int e0;
      e0 = findEdge(et->v0, et->v1);
      if (e0 != -1)
      { e = &vecEdge[e0]; e->f1 = i; }
      else
      {
        e = &vecEdge[numEdge]; numEdge += 1;
        if (numEdge >= MAXEDGE){ numEdge = MAXEDGE - 1; }
  //      e->v0 = et->v0; e->v1 = et->v1;
        //need to swap
        e->v0 = et->v1; e->v1 = et->v0;
        e->f0 = i;
      }//endif

      e0 = findEdge(et->v1, et->v2);
      if (e0 != -1)
      { e = &vecEdge[e0]; e->f1 = i; }
      else
      {
        e = &vecEdge[numEdge]; numEdge += 1;
        if (numEdge >= MAXEDGE){ numEdge = MAXEDGE - 1; }
        e->v0 = et->v2; e->v1 = et->v1;
        e->f0 = i;
      }//endif

      e0 = findEdge(et->v2, et->v0);
      if (e0 != -1)
      { e = &vecEdge[e0]; e->f1 = i; }
      else
      {
        e = &vecEdge[numEdge]; numEdge += 1;
        if (numEdge >= MAXEDGE){ numEdge = MAXEDGE - 1; }
        e->v0 = et->v0; e->v1 = et->v2;
        e->f0 = i;
      }//endif
    
    }//nexti

    /*
      for (i=0;i<numEdge;i+=1)
      {
        e = &vecEdge[i];
        printf("edge %d  --- v0[%d]  v1[%d]  f0[%d] f1[%d] \n", i, e->v0, e->v1,  e->f0, e->f1);
      }//nexti

      //numedge supposed to be 12 as well ??
      //nah its not quads but tris
      //so 4 + 4 + 4 + 6 = 18 its correct
      printf(" tables  --  numface %d  numedge %d \n", numTri, numEdge);
    */

  }//buildedge


};//edgegen


void 
xVolMesh::genForMesh(xMdx4 * mesh)
{
  clear();

  edgeGen::buildEdge(mesh);

  if (edgeGen::numTri <= 0) { return; }

  numTri = edgeGen::numTri;
  numEdge = edgeGen::numEdge;

  vecTri = new xEdgeTri[numTri];
  vecEdge = new xEdge[numEdge];

  memcpy(vecTri, edgeGen::vecTri, 16*numTri);
  memcpy(vecEdge, edgeGen::vecEdge, 16*numEdge); 

}//genformesh




int 
xVolMesh::buildVolMesh(gamex::xVec3f * out, int maxVert, bool cap, float miny,  gamex::xVec3f * vec, float nx, float ny, float nz, float nd)
{
    xEdgeTri * et;    xEdge * e; 
    gamex::xVec3f * p0; gamex::xVec3f * p1; gamex::xVec3f * p2;
    gamex::xVec3f e0, e1;
    gamex::xVec3f enorm; 
    gamex::xVec3f enormAdd; 
    gamex::xVec3f w0, w1, w2, w3;
    int i; float dot;
    int numVert; numVert = 0;
    if (maxVert < (numTri*3)) {  return 0 ; }

    //probably need less (not all edges are used)
//    int vertNeed;
  //  vertNeed = (numTri*3 + numEdge * 6);
    //if (maxVert < vertNeed ) { printf("buildvolmesh: not enough vertices  %d / %d \n", maxVert, vertNeed); return;}

    enorm.setValue(nx,ny,nz); enorm.normalise();
    enormAdd = enorm;   enormAdd *= nd;


    for (i=0;i<numTri;i+=1)
    {
      et = &vecTri[i];

       p0 = &vec[et->v0];       p1 = &vec[et->v1];       p2 = &vec[et->v2];
       e0 = *p0 - *p1;       e1 = *p0 - *p2;

       //interesting tech from beefquake
       // no need to normalise to see if we face the light
       // dot with the  cross product is enough  
       // https://github.com/mczero80/KMQuake2/blob/87c984801eae94b82c1874558f4818d196ce1c87/renderer/r_alias_md2.c
       
       dot =  (enorm.x * ((e0.y * e1.z) - (e0.z * e1.y)))+
              (enorm.y * ((e0.z * e1.x) - (e0.x * e1.z)))+
              (enorm.z * ((e0.x * e1.y) - (e0.y * e1.x)));

       if (dot < 0) { et->face = 1; } else { et->face = -1; }

       // also need to clamp to plane

       //build cap here
       if (cap)
       {
         if (et->face == 1)
         {
           out[numVert].setValue(p0->x, p0->y, p0->z); numVert += 1;
           out[numVert].setValue(p1->x, p1->y, p1->z); numVert += 1;
           out[numVert].setValue(p2->x, p2->y, p2->z); numVert += 1;
         }
         else
         {
           w0.x = p0->y+enormAdd.y; if (w0.x < miny) { w0.x = miny; }
           w0.y = p1->y+enormAdd.y; if (w0.y < miny) { w0.y = miny; }
           w0.z = p2->y+enormAdd.y; if (w0.z < miny) { w0.z = miny; }

            out[numVert].setValue(p0->x+enormAdd.x, w0.x, p0->z+enormAdd.z); numVert += 1;
            out[numVert].setValue(p1->x+enormAdd.x, w0.y, p1->z+enormAdd.z); numVert += 1;
            out[numVert].setValue(p2->x+enormAdd.x, w0.z, p2->z+enormAdd.z); numVert += 1;       
         }//endif
       }//endifcap
         
    }//nexti
  
    for (i=0;i<numEdge;i+=1)
    {
      e = &vecEdge[i];
      if (vecTri[e->f0].face + vecTri[e->f1].face != 0) { continue; }

      if (numVert > maxVert - 6) { return numVert; }
    
        w0 = vec[e->v0];
        w1 = vec[e->v1];
        w2 = w0; w2 += enormAdd; 
        w3 = w1; w3 += enormAdd; 

        //of course this is just a quick hack
        //making sure it not goes through walls is way more complicated
          if (w2.y < miny) { w2.y = miny; }
          if (w3.y < miny) { w3.y = miny; }

      //problematic
      //it also matters which face is the front one

      if (vecTri[e->f0].face == -1)
      {
        out[numVert].setValue(w0.x, w0.y, w0.z); numVert += 1;
        out[numVert].setValue(w2.x, w2.y, w2.z); numVert += 1;
        out[numVert].setValue(w1.x, w1.y, w1.z); numVert += 1;

        out[numVert].setValue(w1.x, w1.y, w1.z); numVert += 1;
        out[numVert].setValue(w2.x, w2.y, w2.z); numVert += 1;
        out[numVert].setValue(w3.x, w3.y, w3.z); numVert += 1;
      }
      else
      {
        out[numVert].setValue(w0.x, w0.y, w0.z); numVert += 1;
        out[numVert].setValue(w1.x, w1.y, w1.z); numVert += 1;
        out[numVert].setValue(w2.x, w2.y, w2.z); numVert += 1;

        out[numVert].setValue(w2.x, w2.y, w2.z); numVert += 1;
        out[numVert].setValue(w1.x, w1.y, w1.z); numVert += 1;
        out[numVert].setValue(w3.x, w3.y, w3.z); numVert += 1;        
      }//endif

    }//nexti

    return numVert;

}//buildvolmesh











