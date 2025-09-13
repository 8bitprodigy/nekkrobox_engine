

#pragma once




void gameDrawSkybox(void)
{

  //44 - 49
  drawSkyBox(44, -32, 32);

}//drawsky






void skyCube(float x0, float  y0, float z0, float w, float h, float d )
{
  float  x1, y1, z1;  x1 = x0+w; y1=y0+h; z1=z0+d;
  
// glColor3f(1,1,1);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(1.0f, 1.0f);    glVertex3f(x0, y0, z0);    
    glTexCoord2f(0.0f, 1.0f);    glVertex3f(x1, y0, z0);   
    glTexCoord2f(1.0f, 0.0f);    glVertex3f(x0, y1, z0);   
    glTexCoord2f(0.0f, 0.0f);    glVertex3f(x1, y1, z0);    
  glEnd();

// glColor3f(1,1,0);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 1.0f);    glVertex3f(x0, y0, z1);    
    glTexCoord2f(0.0f, 0.0f);    glVertex3f(x0, y1, z1);    
    glTexCoord2f(1.0f, 1.0f);    glVertex3f(x1, y0, z1);    
    glTexCoord2f(1.0f, 0.0f);    glVertex3f(x1, y1, z1);    
  glEnd();

 //glColor3f(1,0,1);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f);    glVertex3f(x1, y0, z0);    
    glTexCoord2f(0.0f, 1.0f);    glVertex3f(x1, y0, z1);    
    glTexCoord2f(1.0f, 0.0f);    glVertex3f(x1, y1, z0);   
    glTexCoord2f(0.0f, 0.0f);    glVertex3f(x1, y1, z1);    
  glEnd(); 

 //glColor3f(0,1,1);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 1.0f);    glVertex3f(x0, y0, z0);    
    glTexCoord2f(0.0f, 0.0f);    glVertex3f(x0, y1, z0);  
    glTexCoord2f(1.0f, 1.0f);    glVertex3f(x0, y0, z1);  
    glTexCoord2f(1.0f, 0.0f);    glVertex3f(x0, y1, z1);   
  glEnd(); 

 //glColor3f(1,0,0);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f);    glVertex3f(x0, y0, z0);   
    glTexCoord2f(1.0f, 1.0f);    glVertex3f(x0, y0, z1);   
    glTexCoord2f(0.0f, 0.0f);    glVertex3f(x1, y0, z0);   
    glTexCoord2f(0.0f, 1.0f);    glVertex3f(x1, y0, z1);    
  glEnd();

 //glColor3f(0,0,1);
  glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f);   glVertex3f(x0, y1, z0);  //0  
    glTexCoord2f(0.0f, 1.0f);   glVertex3f(x1, y1, z0);  //1  
    glTexCoord2f(1.0f, 0.0f);   glVertex3f(x0, y1, z1);  //2     
     glTexCoord2f(0.0f, 0.0f);   glVertex3f(x1, y1, z1);  //3  
  glEnd();
 
}//skycube




//quake3 styled (sortof) thing
void gameDrawSkybox_old(void)
{
  //already done before this called:
  //(setting depthrange to far etc)
  //just draw a mesh and thats about it 
  /*
  glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);
    glDepthRange(1.0, 1.0);
      glColor3f(1,1,1);
      glPushMatrix();
       glTranslatef(camPos.x, camPos.y,camPos.z);
  */

  //of course it was exported rotated
  xMdx4 * m;
//  m = requestMesh("skysphere");
  m = requestMesh("skydome");
  if (m == 0) { return; }
  glColor4f(1,1,1,1);
 
  setSkin(0); glColor4f(0,0,0,1);
  skyCube(-4096,-1024,-4096,8192,2048,8192);

  //setSkin(m->skin);

  gamex::xQuat q;
 // q.rotPitch(1.57f);
  glMatrixMode(GL_TEXTURE);  
   glLoadIdentity();
//     glTranslatef(float(gt)*0.0027f,float(gt)*0.0015f,0);
     glTranslatef(float(gt)*0.00027f,float(gt)*0.00015f,0);
//     glScalef(2,2,2);
     glScalef(16,16,16);

    // glScalef(512,512,512);
  glMatrixMode(GL_MODELVIEW);    
  glPushMatrix();
 //  glScalef(13,2.6,13);
  //not much point of drawing a sphere really
//   glScalef(256,2.6,256);
//   glScalef(512,128,512);


  float h;
  h = 512;
  h = 32;

  gamex::xVec3f sc;
  sc.setValue(0.35,0.13,0.7);
    glColor4f(sc.x,sc.y,sc.z,1);
    // drawMesh(m, 0,0,0, &q);
   // xDraw::fillCube3(0,0,0, 4096,3,4096);
    //setSkin(19); 
    setSkin(26);
//    xDraw::drawPlaneXZSky(1024,-4096,-4096,4096,4096);
    xDraw::drawPlaneXZSky(h,-4096,-4096,4096,4096);
    gamex::xVec3f sb;
    sb = sc; sb*=0.5f;
    glColor4f(sb.x,sb.y,sb.z,1);
     xDraw::drawPlaneXZ(-h,-4096,-4096,4096,4096);

    glMatrixMode(GL_TEXTURE);  
     //glLoadIdentity();
       //glTranslatef(float(gt)*0.0018f,float(gt)*0.003f,0);
//       glScalef(0.5,0.5,0.5);
    glMatrixMode(GL_MODELVIEW); 
      glEnable(GL_BLEND); 
//       glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
       glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glColor4f(0.75,0.13,0.1,0.8f);
        xDraw::drawPlaneXZSky(h,-4096,-4096,4096,4096, 0,0,2,2);
        //drawMesh(m, 0,0,0, &q);
      glDisable(GL_BLEND); 

  glPopMatrix();


  glMatrixMode(GL_TEXTURE);  
   glLoadIdentity();
  glMatrixMode(GL_MODELVIEW);    

 glEnable(GL_BLEND); 
        glBlendFunc(GL_DST_COLOR, GL_ZERO);
       //glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        setSkin(19); glColor4f(1,1,1,1);
       xDraw::drawPlaneXZSky(h,-4096,-4096,4096,4096);
       xDraw::drawPlaneXZ(-h,-4096,-4096,4096,4096);

  glDisable(GL_BLEND); 


}//drawskybox


