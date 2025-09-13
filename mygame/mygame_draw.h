

#pragma once




extern gamex::xVec3f camPos;

static void drawLine5(float ax, float ay, float az, 
               float bx, float by, float bz,
               float r, 
               float u0, float v0, float u1, float v1)
{
  gamex::xVec3f dir, wx, tang; gamex::xVec3f vecVert[4];
  gamex::xVec3f p0, p1;

  p0.setValue(ax,ay,az);
  p1.setValue(bx,by,bz);
  tang = p0 - p1;

   dir = p0 - camPos;
   wx.setCross(tang, dir); wx.normalise(); wx *= r;
    vecVert[0] = p0 + wx;  vecVert[2] = p0 - wx;  
      
   dir = p1 - camPos;
   wx.setCross(tang, dir); wx.normalise(); wx *= r;
    vecVert[1] = p1 + wx;   vecVert[3] = p1 - wx;  

 glBegin(GL_TRIANGLE_STRIP);
     glTexCoord2f(u0, v1); glVertex3fv(&vecVert[0].x);
     glTexCoord2f(u1, v1); glVertex3fv(&vecVert[1].x);
     glTexCoord2f(u0, v0); glVertex3fv(&vecVert[2].x);
     glTexCoord2f(u1, v0); glVertex3fv(&vecVert[3].x);
  glEnd();  

   
}//drawline5

static void drawLine5x(float ax, float ay, float az, 
               float bx, float by, float bz,
               float r, 
               float u0=0.0f, float v0=0.0f, float u1=1.0f, float v1=1.0f)
{
  gamex::xVec3f dir, wx, tang; gamex::xVec3f vecVert[4];
  gamex::xVec3f p0, p1;

  p0.setValue(ax,ay,az);
  p1.setValue(bx,by,bz);
  tang = p0 - p1;

   dir = p0 - camPos;
   wx.setCross(tang, dir); wx.normalise(); wx *= r;
    vecVert[0] = p0 + wx;  vecVert[2] = p0 - wx;  
      
   dir = p1 - camPos;
   wx.setCross(tang, dir); wx.normalise(); wx *= r;
    vecVert[1] = p1 + wx;   vecVert[3] = p1 - wx;  

 glBegin(GL_TRIANGLE_STRIP);
     glTexCoord2f(u0, v1); glVertex3fv(&vecVert[0].x);
     glTexCoord2f(u1, v1); glVertex3fv(&vecVert[1].x);
     glTexCoord2f(u0, v0); glVertex3fv(&vecVert[2].x);
     glTexCoord2f(u1, v0); glVertex3fv(&vecVert[3].x);
  glEnd();  

   

}//drawline5

void drawQuat(float ax, float ay, float az, gamex::xQuat q)
{
  float ms; ms = 64;
  setSkin(0); glColor3f(1,0,0);
  drawLine5x(ax,ay,az,ax+q.getFrontX()*ms,ay+q.getFrontY()*ms,az+q.getFrontZ()*ms, 4);
  setSkin(0); glColor3f(0,1,0);
  drawLine5x(ax,ay,az,ax+q.getUpX()*ms,ay+q.getUpY()*ms,az+q.getUpZ()*ms, 4);
  setSkin(0); glColor3f(0,0,1);
  drawLine5x(ax,ay,az,ax+q.getSideX()*ms,ay+q.getSideY()*ms,az+q.getSideZ()*ms, 4);

}//drawquat



void startSphereMap(void)
{
 glEnable(GL_TEXTURE_GEN_S); 
 glEnable(GL_TEXTURE_GEN_T);  
   glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_SPHERE_MAP);
   glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_SPHERE_MAP);
      
}//spheremap

void endSphereMap(void)
{
 glDisable(GL_TEXTURE_GEN_S); 
 glDisable(GL_TEXTURE_GEN_T);
}//endsphere


void startChromeDrawExt(xCubeSkin * cskin)
{
 static xCubeSkin * lastSkin = 0;
 if (lastSkin != cskin) 
 { glBindTexture(GL_TEXTURE_CUBE_MAP, cskin->handle); lastSkin = cskin; }
//  static bool firstDraw = true;
//  if (firstDraw) {  glBindTexture(GL_TEXTURE_CUBE_MAP, cubeSkin.handle); firstDraw =  false; }

 glEnable(GL_TEXTURE_GEN_S); glEnable(GL_TEXTURE_GEN_T);    glEnable(GL_TEXTURE_GEN_R);   
 glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_REFLECTION_MAP);
 glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_REFLECTION_MAP);
 glTexGeni(GL_R, GL_TEXTURE_GEN_MODE, GL_REFLECTION_MAP);
/*
 glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_SPHERE_MAP);
 glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_SPHERE_MAP);
 glTexGeni(GL_R, GL_TEXTURE_GEN_MODE, GL_SPHERE_MAP);
*/
  glDisable(GL_TEXTURE_2D); 
  glEnable(GL_TEXTURE_CUBE_MAP);

  //needs this extra step
   glMatrixMode(GL_TEXTURE);
        glLoadIdentity();  
        float m[16];
        camOri.setMatrix(m);
         glMultMatrixf(m);
   glMatrixMode(GL_MODELVIEW); 

}//chromedraw

void startChromeDraw(void)
{ startChromeDrawExt(&cubeSkin); }


void endChromeDraw(void)
{
 //glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
  glDisable(GL_TEXTURE_CUBE_MAP);     
  glEnable(GL_TEXTURE_2D); 
  glDisable(GL_TEXTURE_GEN_S); glDisable(GL_TEXTURE_GEN_T);  glDisable(GL_TEXTURE_GEN_R); 

  glMatrixMode(GL_TEXTURE);
        glLoadIdentity(); 
   glMatrixMode(GL_MODELVIEW); 
}//endchrome

/*
void drawSphere(float ax, float ay, float az, float r)
{
  xMdx4 * m;
  m = &vecMesh[1].mesh;
  drawMesh(m, ax,ay,az, 0, r/64.0f);
}//drawsphere

void drawSphereInv(float ax, float ay, float az, float r)
{
  xMdx4 * m;
  m = &vecMesh[1].mesh; //todo -- need an inv sphere mesh
  drawMesh(m, ax,ay,az, 0, r/64.0f);
}//drawsphere
*/


void drawCamSpr(xSprite * spr, float ax, float ay, float az, float r, float ang)
{
    setSkin(spr->skin); 
     glPushMatrix();
       glTranslatef(ax,ay,az);  
       glMultMatrixf(sprMat);
        glRotatef(ang*57.29f, 0,0, 1);
           glBegin(GL_TRIANGLE_STRIP); 
              glTexCoord2f(spr->u0, spr->v1);  glVertex3f(r, -r, 0);  //0
              glTexCoord2f(spr->u0, spr->v0);  glVertex3f(r, r, 0);   //2
              glTexCoord2f(spr->u1, spr->v1);  glVertex3f(-r, -r, 0); //1
              glTexCoord2f(spr->u1, spr->v0);  glVertex3f(-r, r, 0);  //3
           glEnd();
     glPopMatrix(); 

}//drawcamspr

void drawCamSprColumn(xSprite * spr, float ax, float ay, float az, float r, float ang)
{
  float ta; 
    ta = getAng(camPos.z-az, camPos.x-ax);
    ta = -ta - 1.57f;
    setSkin(spr->skin); 
     glPushMatrix();
       glTranslatef(ax,ay,az);  
       glRotatef(ta*57.29f, 0, 1, 0);
        glRotatef(ang*57.29f, 0,0, 1);
           glBegin(GL_TRIANGLE_STRIP); 
              glTexCoord2f(spr->u0, spr->v1);  glVertex3f(r, -r, 0);  //0
              glTexCoord2f(spr->u0, spr->v0);  glVertex3f(r, r, 0);   //2
              glTexCoord2f(spr->u1, spr->v1);  glVertex3f(-r, -r, 0); //1
              glTexCoord2f(spr->u1, spr->v0);  glVertex3f(-r, r, 0);  //3
           glEnd();
     glPopMatrix(); 
}//drawcamspr



 void enableLight(void)
 {
  //static bool firstCall = true;

  glEnable(GL_LIGHTING);

  glEnable(GL_LIGHT0);
   float light0_position[] = { 0.2f, 1.0f, 0.4f, 0.0f }; //set w for positional
    glLightfv(GL_LIGHT0, GL_POSITION, light0_position);

  //if (firstCall == false) {return; } firstCall = false;

   float light0_ambient[] = { 0.25, 0.25, 0.25, 1.0 };
  // float light0_ambient[] = { 0.0, 0.0, 0.0, 1.0 };
   //float light0_ambient[] = { 0.01f, 0.01f, 0.01f, 1.0 };
   float light0_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
//   float light0_specular[] = { 0.5, 0.5, 0.5, 1.0 };
  // float light0_specular[] = { 0.0, 0.0, 0.0, 1.0 };
 //  float light0_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    float light0_specular[] = { 0.3, 0.3, 0.3, 1.0 };
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 2.0);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 1.0);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.5);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light0_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light0_specular);
  float lmodel_ambient[] = { 0.2, 0.2, 0.2, 1.0 };
//  float lmodel_ambient[] = { 0.0, 0.0, 0.0, 1.0 };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, lmodel_ambient);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, light0_specular);
//    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 16.0f);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.5f);

 }//enablelight


 static int advNumLight = 0;

 void disableAdvLight(void)
 {
  glDisable(GL_LIGHTING);
   glDisable(GL_LIGHT0);
   glDisable(GL_LIGHT1);
   glDisable(GL_LIGHT2);
   glDisable(GL_LIGHT3);
 }//disableadv

 void enableAdvLight3(gamex::xVec3f pos, xLightData * xd);

 void enableAdvLight(gamex::xVec3f pos)
 {
  xLightData * xd;
  xd = 0;
  xd = wlight.getLightAt(pos.x, pos.z);
  if (xd == 0) { return; }
  enableAdvLight3(pos, xd);
 }//enableadvlight

 void enableAdvLight3(gamex::xVec3f pos, xLightData * xd)
 {
   if (xd == 0) { return; }

  glEnable(GL_LIGHTING);

  advNumLight = xd->numLight;

  float diffuse[] = { 1.0f, 1.0f, 1.0f, 1.0f };
  float lightpos[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
  float ambient[] = { 0.01f, 0.01f, 0.01f, 1.0f };
  //float specular[] = { 1.0, 1.0, 1.0, 1.0 };
  float specular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
  float exp = 64.0f; //0.0f - 128.0f 

  float lmodel_ambient[] = { 0.32f, 0.32f, 0.32f, 1.0f };

  glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 300.0f);

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, lmodel_ambient);

//this is a mess 
//and just refuses to work right
  int i; float d; int num;
  num = xd->numLight;
  //todo -- choose closest 4 ?
  if (num>4){num=4;}
  for (i=0;i<num;i+=1)
  {

   
    //it looks better without this test
    //(getting the base color from lightmap is enough)
    //d = wcol.lineTest(&pos, &xd->vpos[i], 1.0f, true, -1, false);
    //if (d<0.0f || d>1.0f){continue;}
    
    //need to calculate out strength manually .. ?
    d = (pos - xd->vpos[i]).getMag();
    d = 1.0f - (d / xd->vrad[i]);
    if (d<0.0f){d=0.0f;}
    if (d>1.0f){d=1.0f;}
    

    specular[0] = xd->vrgb[i].x * d;
    specular[1] = xd->vrgb[i].y * d;
    specular[2] = xd->vrgb[i].z * d;

    d = 1.0f;
  
    diffuse[0] = xd->vrgb[i].x * d;
    diffuse[1] = xd->vrgb[i].y * d;
    diffuse[2] = xd->vrgb[i].z * d;

   
    lightpos[0] = xd->vpos[i].x;
    lightpos[1] = xd->vpos[i].y;
    lightpos[2] = xd->vpos[i].z;

    /*
    specular[0] = diffuse[0];
    specular[1] = diffuse[1];
    specular[2] = diffuse[2];
*/
    /*
    ambient[0] = xd->vrgb[i].x;
    ambient[1] = xd->vrgb[i].y;
    ambient[2] = xd->vrgb[i].z;
    */
    
    glEnable(GL_LIGHT0+i);
     glLightfv(GL_LIGHT0+i, GL_POSITION, lightpos);
     glLightfv(GL_LIGHT0+i, GL_DIFFUSE, diffuse);
     glLightfv(GL_LIGHT0+i, GL_AMBIENT, ambient);
     glLightfv(GL_LIGHT0+i, GL_SPECULAR, specular);
      glLightf(GL_LIGHT0+i, GL_SPOT_EXPONENT, exp);

      glLightf(GL_LIGHT0+i, GL_CONSTANT_ATTENUATION, 1.0f);
      glLightf(GL_LIGHT0+i, GL_LINEAR_ATTENUATION, 0.00001f); //0.005f);
      glLightf(GL_LIGHT0+i, GL_QUADRATIC_ATTENUATION, 0.0f);
  }//nexti

  /*
  glEnable(GL_LIGHT0);
   float light0_position[] = { 0.2f, 1.0f, 0.4f, 0.0f }; //set w for positional
    glLightfv(GL_LIGHT0, GL_POSITION, light0_position);

    //adding ambient to light makes things visible in the dark
    //or is it the specular?
  // float light0_ambient[] = { 0.25, 0.25, 0.25, 1.0 };
   float light0_ambient[] = { 0.0, 0.0, 0.0, 1.0 };
   //float light0_ambient[] = { 0.01f, 0.01f, 0.01f, 1.0 };
   float light0_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
//   float light0_specular[] = { 0.5, 0.5, 0.5, 1.0 };
   float light0_specular[] = { 0.0, 0.0, 0.0, 1.0 };
 //  float light0_specular[] = { 1.0, 1.0, 1.0, 1.0 };
//   float light0_specular[] = { 0.3, 0.3, 0.3, 1.0 };
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 2.0);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 1.0);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.5);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light0_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light0_specular);
//  float lmodel_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
//  float lmodel_ambient[] = { 0.12f, 0.12f, 0.12f, 1.0f };
  float lmodel_ambient[] = { 0.32f, 0.32f, 0.32f, 1.0f };
//  float lmodel_ambient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
//  float lmodel_ambient[] = { 0.05f, 0.05f, 0.05f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, lmodel_ambient);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, light0_specular);
//    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 16.0f);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.5f);
*/
 }//enableadvlight3

 
 void enableBeastLight(void)
 {

  glEnable(GL_LIGHTING);

  glEnable(GL_LIGHT0);
   float light0_position[] = { 0.2f, 1.0f, 0.4f, 0.0f }; //set w for positional
    glLightfv(GL_LIGHT0, GL_POSITION, light0_position);

    //adding ambient to light makes things visible in the dark
    //or is it the specular?
  // float light0_ambient[] = { 0.25, 0.25, 0.25, 1.0 };
   float light0_ambient[] = { 0.0, 0.0, 0.0, 1.0 };
   //float light0_ambient[] = { 0.01f, 0.01f, 0.01f, 1.0 };
   float light0_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
//   float light0_specular[] = { 0.5, 0.5, 0.5, 1.0 };
   float light0_specular[] = { 0.0, 0.0, 0.0, 1.0 };
 //  float light0_specular[] = { 1.0, 1.0, 1.0, 1.0 };
//   float light0_specular[] = { 0.3, 0.3, 0.3, 1.0 };
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 2.0);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 1.0);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.5);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light0_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light0_specular);
//  float lmodel_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
//  float lmodel_ambient[] = { 0.12f, 0.12f, 0.12f, 1.0f };
  float lmodel_ambient[] = { 0.32f, 0.32f, 0.32f, 1.0f };
//  float lmodel_ambient[] = { 0.0f, 0.0f, 0.0f, 1.0f };
//  float lmodel_ambient[] = { 0.05f, 0.05f, 0.05f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, lmodel_ambient);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, light0_specular);
//    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 16.0f);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 0.5f);

 }//enablebeastlight




 //need a float rgba[4] to work
 void setLightDiffuse(float rc, float gc, float bc)
 {
  float rgbax[4] = { rc, gc, bc, 1.0f };
   glLightfv(GL_LIGHT0, GL_DIFFUSE, rgbax);
 }//setlightdiffuse

 void setLightSpec(float rc, float gc, float bc)
 {
   float rgbax[4] = { rc, gc, bc, 1.0f };
   glLightfv(GL_LIGHT0, GL_SPECULAR, rgbax);
   glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, rgbax);
 }//setlightdiffuse

 //todo -- gun to collect all nearest lights to player
 void enableLightGun(void)
 {
  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);
  gamex::xVec3f n;
  n.setValue(0.1f, 1.0f, 0.25f);
  n.normalise();
//   float light0_position[] = { 0.2, 1.0, 0.4, 0.0 }; //set w for positional
//   float light0_position[] = { 0.0, 1.0, 0.0, 0.0 }; //set w for positional
   float light0_position[] = { n.x, n.y, n.z, 0.0 }; //set w for positional
//   float light0_ambient[] = { 0.25, 0.25, 0.25, 1.0 };
//   float light0_ambient[] = { 0.0, 0.0, 0.0, 1.0 };
   float light0_ambient[] = { 0.31, 0.31, 0.31, 1.0 }; //looks better for skin
   float light0_diffuse[] = { 1.0, 1.0, 1.0, 1.0 };
//   float light0_specular[] = { 1.0, 1.0, 1.0, 1.0 };
   //float light0_specular[] = { 0.3, 0.3, 0.3, 1.0 };
 //  float light0_specular[] = { 0.0, 0.0, 0.0, 1.0 };
   //with shininess no guns can be fully black in the dark
   //it looks good on black weapons (pistols and such)
   float light0_specular[] = { 1.0, 1.0, 1.0, 1.0 };
    glLightfv(GL_LIGHT0, GL_POSITION, light0_position);
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 2.0);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, 1.0);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.5);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light0_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light0_specular);
//  float lmodel_ambient[] = { 0.1, 0.1, 0.1, 1.0 };
  float lmodel_ambient[] = { 0.0, 0.0, 0.0, 1.0 };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, lmodel_ambient);
   // glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, light0_specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 8.0f);
//    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 1.0f);
 }//enablight2


void disableLight(void)
 {
  glDisable(GL_LIGHTING);
 }//disableLight


void quadSprite(float ax, float ay, float az, float r, float ang)
{
 glPushMatrix();
   glTranslatef(ax, ay, az);  
   glMultMatrixf(sprMat);
    glRotatef((ang*57.29f), 0, 0, 1.0f);
       glBegin(GL_TRIANGLE_STRIP); 
          glTexCoord2f(0.0f, 0.0f);  glVertex3f(r, -r, 0);   //0
          glTexCoord2f(1.0f, 0.0f);  glVertex3f(r, r, 0);   //2
          glTexCoord2f(0.0f, 1.0f);  glVertex3f(-r, -r, 0); //1
          glTexCoord2f(1.0f, 1.0f);  glVertex3f(-r, r, 0); //3
       glEnd();
 glPopMatrix();
}//quadSprite




/*
unsigned char screenBuff[1024*1024*4];
static void captureScreen(int i)
{  
  //x setVecSkin(5,makeEmptySkin(1024,1024));
  glReadPixels(0,0, 640, 480, GL_RGBA, GL_UNSIGNED_BYTE, screenBuff);
  setSkin(i);
  glTexSubImage2D(GL_TEXTURE_2D, 0, 0,0, 640, 480, GL_RGBA, GL_UNSIGNED_BYTE, screenBuff);
}//dualpass
*/

