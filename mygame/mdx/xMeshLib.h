
#pragma once 

#include "xMdx4.h"


void drawMesh(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori=0, gamex::xVec3f scale=1.0f,  gamex::xVec3f * altVert=0, gamex::xVec3f * altNorm = 0);

void drawMeshColor(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori=0, gamex::xVec3f scale=1.0f,  gamex::xVec3f * altVert=0);


void drawMeshFlat(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori=0, gamex::xVec3f scale=1.0f,  gamex::xVec3f * altVert=0);

void drawMeshRot(xMdx4 * mesh,   float ax, float ay, float az, float * rot, gamex::xVec3f scale);

void drawMeshWave(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori=0, float scaley=1.0f,
              gamex::xVec3f * altVert=0, gamex::xVec3f * altNorm=0, gamex::xQuat * altCol=0);

void drawMeshPart(xMdx4 * mesh, int startf, int numf,   float ax, float ay, float az,
              gamex::xQuat * ori=0, gamex::xVec3f scale=1.0f,  gamex::xVec3f * altVert=0, gamex::xVec3f * altNorm = 0);

//hack for glass mover    draws color and normal
void drawMeshGlass(xMdx4 * mesh,   float ax, float ay, float az,
              gamex::xQuat * ori,  gamex::xVec3f scale);

