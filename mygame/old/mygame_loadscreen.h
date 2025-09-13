

#pragma once

void drawLoadScreen(void)
{
  //drawMsgDialog("Loading.."); return;
 

  float  xaspect; float aspect; float ax; 
   aspect = float(xwin::xwinGetCanvasWidth())/float(xwin::xwinGetCanvasHeight());
   xaspect = 1.33f / aspect;
   ax = (640.0f - (640.0f*xaspect))*0.5f;
   sleft = -ax;
   sright = 640.0f + ax;
  glViewport(0, 0,  xwin::xwinGetCanvasWidth(), xwin::xwinGetCanvasHeight()); 
  glClearColor(0.5, 0.5, 0.5, 1);
   glDepthMask(GL_TRUE);
//   glClear( GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT); 
   
  glMatrixMode(GL_PROJECTION);    glLoadIdentity();  
    //glOrtho(0,640,480,0,-1,1);
    glOrtho(sleft,sright,480,0,-1,1); 
    glMatrixMode(GL_MODELVIEW);    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE); //todo-- change order for sprite?

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    setSkin(0);
     glColor4f(0,0,1,0.35f);
     xDraw::fillRect(sleft,0,sright-sleft,480);
  
     setSkin(myFont.skinid);
      glColor3f(1,1,1);
      myFont.alignMode=1;
      myFont.writeStr(320,240-32, "LOADING", 64);
      myFont.alignMode=0;

  glFlush(); 
  xwin::xwinSwapBuffer(); 
}//drawloadscreen