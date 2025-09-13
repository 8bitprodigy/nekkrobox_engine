
#pragma once

//wdhe18_skyplane

// skin id   gt    campos
static void drawSkyPlane(int skin, int xt, gamex::xVec3f cp)
{
glDepthRange(1.0f,1.0f);
glDepthFunc(GL_LEQUAL);
  glDepthMask(GL_FALSE);

  glMatrixMode(GL_MODELVIEW);    
  glPushMatrix();
  glTranslatef(cp.x, cp.y, cp.z);

  glMatrixMode(GL_TEXTURE);    
  glLoadIdentity();
   glScalef(92, 92, 1);
   glTranslatef(float(xt)*0.00001f, 0.0f, 0.0f);

    setSkin(95);
//    glColor4f(1,1,1,1);
    glColor4f(0,1,0,1);

    float ms;
    ms = 2048.0f;
 
   // xDraw::drawPlaneXZ(-3,-ms,-ms,ms,ms);


    xDraw::drawPlaneXZSky(16,-ms,-ms,ms,ms);
  
  glEnable(GL_BLEND);
   glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    glColor4f(0,1,1,0.55f);
   glTranslatef(0.5f, 0.35f, 0.0f);
    xDraw::drawPlaneXZSky(3,-ms,-ms,ms,ms);

  glDisable(GL_BLEND);

  glMatrixMode(GL_MODELVIEW);    
  glPopMatrix();
  glMatrixMode(GL_TEXTURE);  
  glLoadIdentity();
  glMatrixMode(GL_MODELVIEW);    
glDepthRange(0.0f,1.0f);

}//drawsky




