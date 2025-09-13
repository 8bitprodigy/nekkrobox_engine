

//render to texture (dynamic skin)

//todo -- clear on exit

struct xDynSkin
{
  unsigned int handle;
  unsigned int hdepth;
  unsigned int fbo;
  int width;
  int height;
  
  xDynSkin(void);

  void clear(void); 
  void init(void);
  void initColOnly(void);

  void bindFbo(void);
  void unbindFbo(void);
  
};//xdynskin  

xDynSkin::xDynSkin(void)
{
  handle = 0;
  hdepth = 0;
  fbo = 0;
  width = 128;
  height = 128;
}//ctor
  
  void xDynSkin::clear(void) 
  {
    if (handle != 0) { glDeleteTextures(1, &handle); handle = 0;  } 
    if (hdepth != 0) { glDeleteTextures(1, &hdepth); hdepth = 0;  }
    if (fbo !=0) { glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0); glDeleteFramebuffersEXT(1, &fbo); fbo=0; } 
  }//clear

  void xDynSkin::initColOnly(void)
  {
   clear();

   //init without the depth texture nonsense
    
    float clampColor[] = { 0.0f, 0.0f, 0.0f, 0.0f };

    glGenTextures(1, &handle);
	  glBindTexture(GL_TEXTURE_2D, handle);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL);	   
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
         glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
         glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
          glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, clampColor);
    glBindTexture(GL_TEXTURE_2D, 0);

     glGenFramebuffersEXT(1, &fbo);
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fbo);
     glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT0_EXT, GL_TEXTURE_2D, handle, 0);
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);

    if (glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT) != GL_FRAMEBUFFER_COMPLETE_EXT) { clear(); return; }

  }//colonly
  
  void xDynSkin::init(void)
  {
    clear();
    
    float clampColor[] = { 0.0f, 0.0f, 0.0f, 0.0f };


       
    glGenTextures(1, &handle);
	  glBindTexture(GL_TEXTURE_2D, handle);
      glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_BGRA, GL_UNSIGNED_BYTE, NULL);	   
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
         glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
         glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
          glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, clampColor);
    glBindTexture(GL_TEXTURE_2D, 0);


    //DEPTH TEXTURE
     glGenTextures(1, &hdepth);
	    glBindTexture(GL_TEXTURE_2D, hdepth);
         glTexParameteri(GL_TEXTURE_2D, GL_DEPTH_TEXTURE_MODE_ARB, GL_ALPHA);
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE_ARB, GL_COMPARE_R_TO_TEXTURE_ARB);
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_FUNC_ARB, GL_GEQUAL);
           glTexParameteri(GL_TEXTURE_2D, GL_DEPTH_TEXTURE_MODE_ARB, GL_INTENSITY);
         glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, clampColor);
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	       glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_BASE_LEVEL, 0);
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
         glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
          glTexImage2D(	GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, 0);
    glBindTexture(GL_TEXTURE_2D, 0);

      
    glGenFramebuffersEXT(1, &fbo);
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fbo);
     glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT0_EXT, GL_TEXTURE_2D, handle, 0);
     glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_DEPTH_ATTACHMENT_EXT,  GL_TEXTURE_2D, hdepth,  0);
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);

    if (glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT) != GL_FRAMEBUFFER_COMPLETE_EXT) { clear(); return; }

  }//reset
  
  void xDynSkin::bindFbo(void)
  { glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, fbo); }
  
  void xDynSkin::unbindFbo(void)
  { glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0); }
  
/*
  //todo -- is there any extra to not render depth?
  //or we should?
  void testFunc(float rb)
  {
    bindFbo();
      glViewport(0,0,width, height);
        glClearColor(0, 0, rb<0.5f?1:0.2f, 1);
          glClear( GL_COLOR_BUFFER_BIT );  
    unbindFbo();
  }//testfunct
  */
  
