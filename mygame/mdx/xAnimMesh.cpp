#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch

#include "../../gamex/oglExt.h"

#include "xAnimMesh.h"



 
xAnimObj::xAnimObj(void)
{
  muzzleId = -3;
  muzzle2Id = -3;
  muzzle3Id = -3;
  muzzle4Id = -3;
  headId = -3;
  ribId = -3;
  gunId = -3;
  gun2Id = -3;
  gun3Id = -3;
  gun4Id = -3;
  perm = false;
  extra = 0;
}//ctor 

void 
xAnimObj::clear(void)
{
  mesh.clear();
  skel.clear();
  anim.clear();
  obj.clear();

  muzzleId = -3;
  muzzle2Id = -3;
  muzzle3Id = -3;
  muzzle4Id = -3;
  headId = -3;
  ribId = -3;
  gunId = -3;
  gun2Id = -3;
  gun3Id = -3;
  gun4Id = -3;
  perm = false;
  extra = 0;
}//clear



xAnimMesh::xAnimMesh(void)
{
  vecSub = 0;
  numSub = 0;
}//ctor
  
void 
xAnimMesh::clear(void)
{
  if (vecSub != 0) { delete [] vecSub; vecSub = 0;}
  numSub = 0;
}//clear

xSubMesh * 
xAnimMesh::getSub(int i)
{
  if (i<0||i>= numSub){return 0;}
   return &vecSub[i];
}//getsub


void 
xAnimMesh::loadFile(std::string fname)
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

        loadMem(data);
         
    free(data);
}//loadfile
  
void 
xAnimMesh::loadMem(char * data)
{
 clear();
  
   int i;
  char * ptr;
  ptr = (char *) data;

  i = 0;

  //HEADER
    memcpy(&numSub, ptr+i, 4); i += 4;
    
    vecSub = new xSubMesh[numSub];
    memcpy(vecSub, ptr+i, 8*numSub);

    //beep am i doing
    //just hide the bone
    /*
    int k;
    for (k=0;k<numSub;k+=1)
    {
      memcpy(&(vecSub[k].startFace), ptr+i, 4); i+=4;
      memcpy(&(vecSub[k].numFace),   ptr+i, 4); i+=4;
     // vecSub[k].visible = true;
    }//nextk
*/

}//loadmem


void drawAnimPart(xAnimObj * obj, int part, gamex::xVec3f p, gamex::xQuat q, float scale)
{
 float m[16];  
  xBone * xb;
  xSubMesh * xs;
  xMdx4 * mesh;
  int i;    

  if (part < 0 || obj->obj.numSub <= part) { return; }

  mesh = &(obj->mesh);
 
  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_NORMAL_ARRAY);

     glNormalPointer(GL_BYTE, 32, &(mesh->vecVert[0].rgba)); 
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x)); 


      xs = &(obj->obj.vecSub[part]);
      
      glPushMatrix();
      
        q.setMatrix(m);
        glTranslatef(p.x, p.y, p.z);
        glMultMatrixf(m);
          glScalef(scale, scale, scale);
        
        glDrawElements(GL_TRIANGLES, xs->numFace*3, GL_UNSIGNED_INT,  mesh->vecIndex+(xs->startFace*3));

       glPopMatrix();

  glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
}//drawanimpart


void drawAnimObj(xAnimObj * obj, float frame, gamex::xVec3f p, gamex::xQuat q, int skipFlag)
{
   obj->anim.applyFrame2(frame, &obj->skel);
   obj->skel.pos = p;
   obj->skel.ori = q;
   obj->skel.update();

   drawMeshSkel(&obj->obj,&obj->skel, &obj->mesh, skipFlag);
 
}//drawobj



void drawAnimObjBlend(xAnimObj * obj, float frame, gamex::xVec3f p, gamex::xQuat q, int skipFlag, float bframe, float t)
{
   obj->anim.applyFrame2(frame, &obj->skel);
   obj->anim.blendFrame(bframe, &obj->skel, t);
   obj->skel.pos = p;
   obj->skel.ori = q;
   obj->skel.update();

   drawMeshSkel(&obj->obj,&obj->skel, &obj->mesh, skipFlag);
 
}//drawobjblend

/*
//defeated enemy draw -- skip gun hack
void drawAnimObjStiff(xAnimObj * obj, float frame, gamex::xVec3f p, gamex::xQuat q)
{
   obj->anim.applyFrame2(frame, &obj->skel);
   obj->skel.pos = p;
   obj->skel.ori = q;
   obj->skel.update();

   drawMeshSkel(&obj->obj,&obj->skel, &obj->mesh, true);
 
}//drawobj
*/


void drawMeshSub(xAnimMesh * amesh, xSkel * skel, xMdx4 * mesh , int sub)
{
  float m[16];   xBone * xb;  xSubMesh * xs;  int i;    

  i = sub;

  if (skel == 0 || amesh == 0) { return; }
  if (skel->numBone != amesh->numSub) { return; }
 
  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_NORMAL_ARRAY);
 
     glNormalPointer(GL_BYTE, 32, &(mesh->vecVert[0].rgba)); 
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x)); 
 
      xb = skel->getBone(i);
      if (xb->wscale.x<=0.0f){ return ;}

      xs = amesh->getSub(i);
      
      glPushMatrix();
      
        xb->wori.setMatrix(m);
        glTranslatef(xb->wpos.x, xb->wpos.y, xb->wpos.z);
        glMultMatrixf(m);
        glScalef(xb->wscale.x,xb->wscale.y,xb->wscale.z);
        
        glDrawElements(GL_TRIANGLES, xs->numFace*3, GL_UNSIGNED_INT,  mesh->vecIndex+(xs->startFace*3));

      glPopMatrix();

  glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
}//drawmeshsub



void drawMeshSkel(xAnimMesh * amesh, xSkel * skel, xMdx4 * mesh, int skipFlag )
{
  float m[16];  
  xBone * xb;
  xSubMesh * xs;
  int i;    

  if (skel == 0 || amesh == 0) { return; }
  if (skel->numBone != amesh->numSub) { return; }
 
  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_NORMAL_ARRAY);

 
     glNormalPointer(GL_BYTE, 32, &(mesh->vecVert[0].rgba)); 
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x)); 


 
     for (i=0;i<amesh->numSub;i+=1)
     {
      xb = &skel->vecBone[i];
      if (xb->wscale.x<=0.0f){continue;}
      if (xb->spec == -1) { continue; } //hidden
      if  (  ((1<<i)&skipFlag) > 0) { continue; } 
      //if (xb->spec == 1 && skipGun) { continue; } //gun 
      xs = &amesh->vecSub[i];
      
      glPushMatrix();
      
        xb->wori.setMatrix(m);
        glTranslatef(xb->wpos.x, xb->wpos.y, xb->wpos.z);
        glMultMatrixf(m);
        glScalef(xb->wscale.x,xb->wscale.y,xb->wscale.z);
        
        glDrawElements(GL_TRIANGLES, xs->numFace*3, GL_UNSIGNED_INT,  mesh->vecIndex+(xs->startFace*3));

       glPopMatrix();
     }//nexti

  glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
}//drawmesh

/*
//approx 24kb
#define MAXTEMPVERT 2048
static gamex::xVec3f tempVert[MAXTEMPVERT];
*/

void drawMeshSkelNorm(xAnimMesh * amesh, xSkel * skel, xMdx4 * mesh, int skipFlag, float factor )
{
  float m[16];  
  xBone * xb;
  xSubMesh * xs;
  int i;    

/*
  int num;
  num = mesh->numVert;
  gamex::xVec3f nrm;
  if (num > MAXTEMPVERT) { num  = MAXTEMPVERT; }
  for (i=0;i<num;i+=1)
  {
    intToNorm(  mesh->vecVert[i].rgba, nrm );
    tempVert[i] = mesh->vecVert[i].pos ;//+ nrm * factor;
//    tempVert[i].y += 5.0f;
    tempVert[i] += nrm*5.0f;
  }//nexti
*/

  if (skel == 0 || amesh == 0) { return; }
  if (skel->numBone != amesh->numSub) { return; }
 
  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_NORMAL_ARRAY);

 
     glNormalPointer(GL_BYTE, 32, &(mesh->vecVert[0].rgba)); 
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x)); 

   //  glVertexPointer(3, GL_FLOAT, 0, tempVert); 

 
     for (i=0;i<amesh->numSub;i+=1)
     {
      xb = &skel->vecBone[i];
      if (xb->wscale.x<=0.0f){continue;}
      if (xb->spec == -1) { continue; } //hidden
      if  (  ((1<<i)&skipFlag) > 0) { continue; } 
      //if (xb->spec == 1 && skipGun) { continue; } //gun 
      xs = &amesh->vecSub[i];
      
      glPushMatrix();      
        xb->wori.setMatrix(m);
        glTranslatef(xb->wpos.x, xb->wpos.y, xb->wpos.z);
        glMultMatrixf(m);
        glScalef(xb->wscale.x,xb->wscale.y,xb->wscale.z);

      glTranslatef(0,factor, factor);
        
        glDrawElements(GL_TRIANGLES, xs->numFace*3, GL_UNSIGNED_INT,  mesh->vecIndex+(xs->startFace*3));

       glPopMatrix();
     }//nexti

  glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
}//drawmesh

