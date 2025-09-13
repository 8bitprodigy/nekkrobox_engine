
#pragma once


static void drawSkyBox(int startSkin, float n = -32.0f, float p = 32.0f)
{

//this version is for single texture skyboxes
//you can find all over google

//todo -- are textures loaded in opengl orientation?

  //minimal black seam could only be got rid of by trickery
  p-=0.5f;

//UP
 setSkin(startSkin);
    glBegin(GL_TRIANGLE_STRIP);
      glTexCoord2f(1.0f, 0.0f);    glVertex3f(n,  p,  n);
      glTexCoord2f(0.0f, 0.0f);    glVertex3f(p,  p,  n);
      glTexCoord2f(1.0f, 1.0f);    glVertex3f(n,  p,  p);
      glTexCoord2f(0.0f, 1.0f);    glVertex3f(p,  p,  p);   
    glEnd();
  p+=0.5f;

//DOWN
 setSkin(startSkin+1);
    glBegin(GL_TRIANGLE_STRIP);
       glTexCoord2f(0.0f, 1.0f);    glVertex3f(p,  n,  n);
       glTexCoord2f(1.0f, 1.0f);    glVertex3f(n,  n,  n);
       glTexCoord2f(0.0f, 0.0f);    glVertex3f(p,  n,  p);   
       glTexCoord2f(1.0f, 0.0f);    glVertex3f(n,  n,  p);
    glEnd();

//RIGHT
 setSkin(startSkin+2);
    glBegin(GL_TRIANGLE_STRIP);
     glTexCoord2f(1.0f, 1.0f);     glVertex3f(n,   n,  n);
     glTexCoord2f(1.0f, 0.0f);     glVertex3f(n,   p,  n);
     glTexCoord2f(0.0f, 1.0f);     glVertex3f(n,   n,  p);
     glTexCoord2f(0.0f, 0.0f);     glVertex3f(n,   p,  p);   
    glEnd();

//LEFT
 setSkin(startSkin+3);
    glBegin(GL_TRIANGLE_STRIP);
     glTexCoord2f(0.0f, 0.0f);    glVertex3f(p,   p, n);
     glTexCoord2f(0.0f, 1.0f);    glVertex3f(p,   n, n);
     glTexCoord2f(1.0f, 0.0f);    glVertex3f(p,   p, p);   
     glTexCoord2f(1.0f, 1.0f);    glVertex3f(p,   n, p);
    glEnd();

//BACK
setSkin(startSkin+4);
    glBegin(GL_TRIANGLE_STRIP);
     glTexCoord2f(0.0f, 1.0f);     glVertex3f(n, n,   n);
     glTexCoord2f(1.0f, 1.0f);     glVertex3f(p, n,   n);
     glTexCoord2f(0.0f, 0.0f);     glVertex3f(n, p,   n);
     glTexCoord2f(1.0f, 0.0f);     glVertex3f(p, p,   n);   
    glEnd();

//FRONT
 setSkin(startSkin+5);
    glBegin(GL_TRIANGLE_STRIP);
      glTexCoord2f(0.0f, 1.0f);      glVertex3f(p, n,   p);
      glTexCoord2f(1.0f, 1.0f);      glVertex3f(n, n,   p);
      glTexCoord2f(0.0f, 0.0f);      glVertex3f(p, p,   p);   
      glTexCoord2f(1.0f, 0.0f);      glVertex3f(n, p,   p);
    glEnd();

}//drawsky







static void cheapSkyBox(float n = -32.0f, float p = 32.0f)
{

//this version is for single texture skyboxes
//you can find all over google

//todo -- are textures loaded in opengl orientation?

  //minimal black seam could only be got rid of by trickery
  p-=0.5f;

  setSkin(0);
  gamex::xVec3f tc;
  gamex::xVec3f bc;
  tc.setValue(0.5f,0.5f,1.0f);
  bc.setValue(0.1f,0.1f,0.1f);

//UP
    glBegin(GL_TRIANGLE_STRIP);
     glColor4f(tc.x,tc.y,tc.z, 1.0f);
      glTexCoord2f(1.0f, 0.0f);    glVertex3f(n,  p,  n);
      glTexCoord2f(0.0f, 0.0f);    glVertex3f(p,  p,  n);
      glTexCoord2f(1.0f, 1.0f);    glVertex3f(n,  p,  p);
      glTexCoord2f(0.0f, 1.0f);    glVertex3f(p,  p,  p);   
    glEnd();
  p+=0.5f;

//DOWN
    glBegin(GL_TRIANGLE_STRIP);
     glColor4f(bc.x,bc.y,bc.z, 1.0f);
       glTexCoord2f(0.0f, 1.0f);    glVertex3f(p,  n,  n);
       glTexCoord2f(1.0f, 1.0f);    glVertex3f(n,  n,  n);
       glTexCoord2f(0.0f, 0.0f);    glVertex3f(p,  n,  p);   
       glTexCoord2f(1.0f, 0.0f);    glVertex3f(n,  n,  p);
    glEnd();

//RIGHT
    glBegin(GL_TRIANGLE_STRIP);
     glColor4f(bc.x,bc.y,bc.z, 1.0f);
     glTexCoord2f(1.0f, 1.0f);     glVertex3f(n,   n,  n);
     glColor4f(tc.x,tc.y,tc.z, 1.0f);
     glTexCoord2f(1.0f, 0.0f);     glVertex3f(n,   p,  n);
     glColor4f(bc.x,bc.y,bc.z, 1.0f);
     glTexCoord2f(0.0f, 1.0f);     glVertex3f(n,   n,  p);
     glColor4f(tc.x,tc.y,tc.z, 1.0f);
     glTexCoord2f(0.0f, 0.0f);     glVertex3f(n,   p,  p);   
    glEnd();

//LEFT
    glBegin(GL_TRIANGLE_STRIP);
     glColor4f(tc.x,tc.y,tc.z, 1.0f);
     glTexCoord2f(0.0f, 0.0f);    glVertex3f(p,   p, n);
     glColor4f(bc.x,bc.y,bc.z, 1.0f);
     glTexCoord2f(0.0f, 1.0f);    glVertex3f(p,   n, n);
     glColor4f(tc.x,tc.y,tc.z, 1.0f);
     glTexCoord2f(1.0f, 0.0f);    glVertex3f(p,   p, p);   
     glColor4f(bc.x,bc.y,bc.z, 1.0f);
     glTexCoord2f(1.0f, 1.0f);    glVertex3f(p,   n, p);
    glEnd();

//BACK
    glBegin(GL_TRIANGLE_STRIP);
     glColor4f(bc.x,bc.y,bc.z, 1.0f);
     glTexCoord2f(0.0f, 1.0f);     glVertex3f(n, n,   n);
     glColor4f(bc.x,bc.y,bc.z, 1.0f);
     glTexCoord2f(1.0f, 1.0f);     glVertex3f(p, n,   n);
     glColor4f(tc.x,tc.y,tc.z, 1.0f);
     glTexCoord2f(0.0f, 0.0f);     glVertex3f(n, p,   n);
     glColor4f(tc.x,tc.y,tc.z, 1.0f);
     glTexCoord2f(1.0f, 0.0f);     glVertex3f(p, p,   n);   
    glEnd();

//FRONT
    glBegin(GL_TRIANGLE_STRIP);
     glColor4f(bc.x,bc.y,bc.z, 1.0f);
      glTexCoord2f(0.0f, 1.0f);      glVertex3f(p, n,   p);
     glColor4f(bc.x,bc.y,bc.z, 1.0f);
      glTexCoord2f(1.0f, 1.0f);      glVertex3f(n, n,   p);
     glColor4f(tc.x,tc.y,tc.z, 1.0f);
      glTexCoord2f(0.0f, 0.0f);      glVertex3f(p, p,   p);   
     glColor4f(tc.x,tc.y,tc.z, 1.0f);
      glTexCoord2f(1.0f, 0.0f);      glVertex3f(n, p,   p);
    glEnd();

}//cheapsky


