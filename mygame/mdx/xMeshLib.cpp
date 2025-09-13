#pragma warning (disable : 4786)
#pragma warning (disable : 4996)
#pragma warning (disable : 4244)
#pragma warning (disable : 4101) //unref
#pragma warning (disable : 4305) //truncate
#pragma warning (disable : 4018) //signed unsigned mismatch

#include "../../gamex/oglExt.h"

#include "xMeshLib.h"


void drawMesh(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori,  gamex::xVec3f scale,  gamex::xVec3f * altVert, gamex::xVec3f * altNorm)
{
  float m[16];

  if (mesh == 0) { return; }
 
  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_NORMAL_ARRAY);

  glPushMatrix();
    glTranslatef(ax,ay,az);
    if (ori != 0) {  ori->setMatrix(m); glMultMatrixf(m); }
      glScalef(scale.x, scale.y, scale.z);  

     if (altNorm != 0)
     { glNormalPointer(GL_FLOAT, 0, altNorm); }
     else { glNormalPointer(GL_BYTE, 32, &(mesh->vecVert[0].rgba)); }
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     if(altVert != 0)
     { glVertexPointer(3, GL_FLOAT, 0, altVert); }
     else { glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x)); }

     glDrawElements(GL_TRIANGLES, mesh->drawFace*3, GL_UNSIGNED_INT, mesh->vecIndex);

  glPopMatrix();
  glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
}//drawmesh


void drawMeshColor(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori, gamex::xVec3f scale,  gamex::xVec3f * altVert)
{
  float m[16];
   
  if (mesh == 0) { return; }


  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  //glEnableClientState(GL_NORMAL_ARRAY);
  glEnableClientState(GL_COLOR_ARRAY);

  glPushMatrix();
    glTranslatef(ax,ay,az);
    if (ori != 0) {  ori->setMatrix(m); glMultMatrixf(m); }
      glScalef(scale.x, scale.y, scale.z);  

     glColorPointer(4, GL_UNSIGNED_BYTE, 32, &(mesh->vecVert[0].rgba) );  
     //glNormalPointer(GL_BYTE, 32, &(mesh->vecVert[0].rgba) );  
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     if(altVert != 0)
     { glVertexPointer(3, GL_FLOAT, 0, altVert); }
     else { glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x)); }

   
     glDrawElements(GL_TRIANGLES, mesh->drawFace*3, GL_UNSIGNED_INT, mesh->vecIndex);
  glPopMatrix();

  glDisableClientState(GL_COLOR_ARRAY);
  //glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
}//drawmesh


void drawMeshFlat(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori, gamex::xVec3f scale,  gamex::xVec3f * altVert)
{
  float m[16];

  if (mesh == 0) { return; }

  glEnableClientState(GL_VERTEX_ARRAY);

  glPushMatrix();
    glTranslatef(ax,ay,az);
    if (ori != 0) {  ori->setMatrix(m); glMultMatrixf(m); }
      glScalef(scale.x, scale.y, scale.z);  

     if(altVert != 0)
     { glVertexPointer(3, GL_FLOAT, 0, altVert); }
     else { glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x)); }

     glDrawElements(GL_TRIANGLES, mesh->drawFace*3, GL_UNSIGNED_INT, mesh->vecIndex);

  glPopMatrix();
  glDisableClientState(GL_VERTEX_ARRAY);

}//drawmeshflat



void drawMeshRot(xMdx4 * mesh,   float ax, float ay, float az, float * rot, gamex::xVec3f scale)
{

  if (mesh == 0) { return; }

  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_NORMAL_ARRAY);

  glPushMatrix();
    glTranslatef(ax,ay,az);
     glMultMatrixf(rot); 
      glScalef(scale.x, scale.y, scale.z);  

     glNormalPointer(GL_BYTE, 32, &(mesh->vecVert[0].rgba));  
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x)); 

     glDrawElements(GL_TRIANGLES, mesh->drawFace*3, GL_UNSIGNED_INT, mesh->vecIndex);

  glPopMatrix();
  glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
}//drawmesh


//sf in this case is only y height
void drawMeshWave(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori, float scaley,
              gamex::xVec3f * altVert, gamex::xVec3f * altNorm, gamex::xQuat * altCol)
{
  float m[16];

  if (mesh == 0) { return; }
 
  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_NORMAL_ARRAY);
  glEnableClientState(GL_COLOR_ARRAY);

  glPushMatrix();
    glTranslatef(ax,ay,az);
    if (ori != 0) {  ori->setMatrix(m); glMultMatrixf(m); }
      //glScalef(scale.x, scale.y, scale.z);  
      glScalef(1.0f, scaley, 1.0f);

     if (altCol != 0)
     {       glColorPointer(4, GL_FLOAT, 0, altCol);       }
     else {  glColorPointer(4, GL_UNSIGNED_BYTE, 32, &(mesh->vecVert[0].rgba) );   }

     if (altNorm != 0)
     { glNormalPointer(GL_FLOAT, 0, altNorm); }
     else { glNormalPointer(GL_BYTE, 32, &(mesh->vecVert[0].rgba)); }
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     if(altVert != 0)
     { glVertexPointer(3, GL_FLOAT, 0, altVert); }
     else { glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x)); }

     glDrawElements(GL_TRIANGLES, mesh->drawFace*3, GL_UNSIGNED_INT, mesh->vecIndex);

  glPopMatrix();
  glDisableClientState(GL_COLOR_ARRAY);
  glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
}//drawmesh





void drawMeshPart(xMdx4 * mesh, int startf, int numf,   float ax, float ay, float az,
              gamex::xQuat * ori, gamex::xVec3f scale,  gamex::xVec3f * altVert, gamex::xVec3f * altNorm)
{
  float m[16];

  if (mesh == 0) { return; }
 
  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_NORMAL_ARRAY);

  glPushMatrix();
    glTranslatef(ax,ay,az);
    if (ori != 0) {  ori->setMatrix(m); glMultMatrixf(m); }
      glScalef(scale.x, scale.y, scale.z);  

     if (altNorm != 0)
     { glNormalPointer(GL_FLOAT, 0, altNorm); }
     else { glNormalPointer(GL_BYTE, 32, &(mesh->vecVert[0].rgba)); }
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     if(altVert != 0)
     { glVertexPointer(3, GL_FLOAT, 0, altVert); }
     else { glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x)); }

//     glDrawElements(GL_TRIANGLES, mesh->drawFace*3, GL_UNSIGNED_INT, mesh->vecIndex);
     glDrawElements(GL_TRIANGLES, numf*3, GL_UNSIGNED_INT, mesh->vecIndex+(startf*3));

  glPopMatrix();
  glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
}//drawmeshpart



void drawMeshGlass(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori,  gamex::xVec3f scale)
{
  float m[16];

  if (mesh == 0) { return; }
 
  glEnableClientState(GL_VERTEX_ARRAY);
  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
  glEnableClientState(GL_COLOR_ARRAY);
  glEnableClientState(GL_NORMAL_ARRAY);

  glPushMatrix();
    glTranslatef(ax,ay,az);
    if (ori != 0) {  ori->setMatrix(m); glMultMatrixf(m); }
      glScalef(scale.x, scale.y, scale.z);  

     glNormalPointer(GL_BYTE, 32, &(mesh->vecVert[0].v2)); 
     glTexCoordPointer(2, GL_FLOAT, 32, &(mesh->vecVert[0].u));
     glColorPointer(4, GL_UNSIGNED_BYTE, 32, &(mesh->vecVert[0].rgba) );  
     glVertexPointer(3, GL_FLOAT, 32, &(mesh->vecVert[0].pos.x));

     glDrawElements(GL_TRIANGLES, mesh->drawFace*3, GL_UNSIGNED_INT, mesh->vecIndex);

  glPopMatrix();
  glDisableClientState(GL_NORMAL_ARRAY);
  glDisableClientState(GL_COLOR_ARRAY);
  glDisableClientState(GL_TEXTURE_COORD_ARRAY);
  glDisableClientState(GL_VERTEX_ARRAY);
}//drawmesh