#pragma warning (disable : 4786)



#include "xLumpBox.h"


xLumpBox::xLumpBox(void) { vecTri = 0; numTri = 0;}
xLumpBox::~xLumpBox(void) { clear();}

void 
xLumpBox::clear(void)
{ if (vecTri != 0) { delete[] vecTri; } vecTri = 0; }


xLumpMesh::xLumpMesh(void) { vecBox = 0; numBox = 0; }
xLumpMesh::~xLumpMesh(void) { clear(); }

void 
xLumpMesh::clear(void) { if (vecBox !=0) { delete [] vecBox; } vecBox=0; }



namespace xLumpGen
{

    
  struct xBox
  {
    gamex::xVec3f min, max;
    int tri;
  };//xbox

  typedef std::vector <int> tdVecInt;

  struct xLump
  {
    gamex::xVec3f min, max;
    tdVecInt vecTri;
  };//xlump

  typedef std::vector <xLump *> tdVecLump;

  struct xLumpMake
  {
    xBox * vecBox;
    int numBox;
    tdVecLump vecLump;
  
    xLumpMake(void);
    ~xLumpMake(void);

    void clear(void);

    void clearBox(void);
    void clearLump(void);

    void genBox(xMdx4 * mesh, gamex::xVec3f * altVert);
    void fillLump(xLumpMesh * m);
    void genLump(float maxSize, int maxTri);

  };//xlumpmake

  xLumpMake::xLumpMake(void) { vecBox = 0; numBox = 0; }
  xLumpMake::~xLumpMake(void) { clear(); }
 
  void 
  xLumpMake::clear(void) { clearBox(); clearLump(); }

  inline static float mathMin3(float ax, float ay, float az) {  ax = (ax < ay) ? ax : ay;  return (ax < az) ? ax : az;  }
  inline static float mathMax3(float ax, float ay, float az) {  ax = (ax > ay) ? ax : ay;  return (ax > az) ? ax : az;  }

  

  void 
  xLumpMake::clearBox(void)
  {   if (vecBox != 0){ delete [] vecBox; }  vecBox = 0; }


  void 
  xLumpMake::genBox(xMdx4 * mesh, gamex::xVec3f * altVert)
  {
    int i;  int k; xBox * a;
    gamex::xVec3f *va,*vb,*vc;

    clearBox();

    numBox = mesh->numFace;
    if (numBox <= 0) { return ; }

    vecBox = new xBox[numBox];
    
    for (i=0;i<numBox;i+=1)
    {
      a = &vecBox[i];
      a->tri = i;
      k = i * 3;

      if (altVert == 0)
      {
        va = &(mesh->vecVert[ mesh->vecIndex[k] ].pos);
        vb = &(mesh->vecVert[ mesh->vecIndex[k+1] ].pos);
        vc = &(mesh->vecVert[ mesh->vecIndex[k+2] ].pos);
      }
      else
      {
        va = &(altVert[ mesh->vecIndex[k] ]);
        vb = &(altVert[ mesh->vecIndex[k+1] ]);
        vc = &(altVert[ mesh->vecIndex[k+2] ]);
      }
        
      a->min.x = mathMin3(va->x, vb->x, vc->x);
      a->min.y = mathMin3(va->y, vb->y, vc->y);   
      a->min.z = mathMin3(va->z, vb->z, vc->z);
      a->max.x = mathMax3(va->x, vb->x, vc->x);  
      a->max.y = mathMax3(va->y, vb->y, vc->y);    
      a->max.z = mathMax3(va->z, vb->z, vc->z);
    
    }//nexti

  }//genbox


  void 
  xLumpMake::clearLump(void)
  {
    int i; int num; num=vecLump.size();
    for(i=0;i<num;i+=1)
    { delete vecLump[i];} 
    vecLump.clear();
  }//clearlump

  //do genbox first
  void 
  xLumpMake::genLump(float maxSize, int maxTri)
  {
    int i; int k; xLump * a;
    xBox * box;
    a = 0;

    //maxSize = 96
    //maxTri = 8;

    //maybe should short them somehow first?

    for (i=0;i<numBox;i+=1)
    {
      box = &vecBox[i];
      if (box->tri < 0) { continue; }

      a = new xLump();
      vecLump.push_back(a);
       a->min = box->min;
       a->max = box->max;
      // a->min -= 16;
      // a->max += 16;
       a->vecTri.push_back(box->tri);
       box->tri = -1;
      for (k=i+1;k<numBox;k+=1)
      {
        box = &vecBox[k];
        if (box->tri < 0) { continue; }

        if (box->min.x > a->max.x) { continue; }
        if (box->min.y > a->max.y) { continue; }
        if (box->min.z > a->max.z) { continue; }
        if (box->max.x < a->min.x) { continue; }
        if (box->max.y < a->min.y) { continue; }
        if (box->max.z < a->min.z) { continue; }

        //check if result min max would be too big?
        //improves it a lot .. 
        // i guess it could be a parameter or something

        gamex::xVec3f bmin, bmax;
           bmax.x = box->max.x > a->max.x ? box->max.x : a->max.x;
           bmax.y = box->max.y > a->max.y ? box->max.y : a->max.y;
           bmax.z = box->max.z > a->max.z ? box->max.z : a->max.z;
           bmin.x = box->min.x < a->min.x ? box->min.x : a->min.x;
           bmin.y = box->min.y < a->min.y ? box->min.y : a->min.y;
           bmin.z = box->min.z < a->min.z ? box->min.z : a->min.z;
           if ((bmax.x-bmin.x) > maxSize) { continue; }
           if ((bmax.y-bmin.y) > maxSize) { continue; }
           if ((bmax.z-bmin.z) > maxSize) { continue; }

       // printf("added box %d to lump \n", k);
           a->vecTri.push_back(box->tri);
           box->tri = -1;

           a->max.x = box->max.x > a->max.x ? box->max.x : a->max.x;
           a->max.y = box->max.y > a->max.y ? box->max.y : a->max.y;
           a->max.z = box->max.z > a->max.z ? box->max.z : a->max.z;
           a->min.x = box->min.x < a->min.x ? box->min.x : a->min.x;
           a->min.y = box->min.y < a->min.y ? box->min.y : a->min.y;
           a->min.z = box->min.z < a->min.z ? box->min.z : a->min.z;
         
         //if (a->vecTri.size() > 16) { break; }
         //  if (a->vecTri.size() > 8) { break; }
           if ((int) a->vecTri.size() > maxTri) { break; }
           
      }//nextk  
    }//nexti

    //printf("numbox %d \n ", numBox);
   // printf("lumps generated: %d \n", vecLump.size() );
  }//makelump


  void 
  xLumpMake::fillLump(xLumpMesh * m)
  {
    int i; int num; xLump * a;
    xLumpBox * xb; 
      num = vecLump.size();

    m->clear();
    m->vecBox = new xLumpBox[num];
    m->numBox = num;

    for (i=0;i<num;i+=1)
    {
      a = vecLump[i];
      xb = &m->vecBox[i];
      xb->numTri = a->vecTri.size();
      xb->vecTri = new int[xb->numTri];
        int k; 
        for (k=0;k<xb->numTri;k+=1)
        {
          xb->vecTri[k] = a->vecTri[k];
        }//nextk
      xb->min = a->min;
      xb->max = a->max;
    }//nexti

  }//fillump


};//lumpgen


static xLumpGen::xLumpMake lumpMaker;

extern void genLumpMesh(xLumpMesh * m, xMdx4 * mesh, gamex::xVec3f * altVert)
{
  lumpMaker.genBox(mesh, altVert);
  lumpMaker.genLump(32.0f, 64);
  lumpMaker.fillLump(m);
  lumpMaker.clear();

};//genlump


