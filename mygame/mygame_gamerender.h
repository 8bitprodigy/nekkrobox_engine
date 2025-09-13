

#pragma once


void renderWorld(void)
{
  int i;

  //hack -- dont render game at ending (and not demo found)
  if (gameState == -5 || gameState == -11) { showGame = false; }
  else { showGame = true; }

//RENDER
 // float camAspect;
  // camAspect = float(xwin::xwinGetCanvasWidth())/float(xwin::xwinGetCanvasHeight());
   glViewport(0, 0,  xwin::xwinGetCanvasWidth(), xwin::xwinGetCanvasHeight()); 

   // clear main buffer
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glDepthMask(GL_TRUE);
    glClear( GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);  

   waterDraw = waterWarp > 0.0f;
   bool nightDraw; nightDraw = nightView == 1;
   if (extOgl::extFbo == false) { waterDraw = false; nightDraw = false; warpDraw = false; }
   if (nightDraw) { waterSkin.bindFbo(); glViewport(0,0, NIGHTW, NIGHTH);}
   else if (waterDraw || warpDraw) { waterSkin.bindFbo(); glViewport(0,0, waterSkin.width, waterSkin.height); }
  

   //clear fbo
   if (extOgl::extFbo  && (nightDraw || waterDraw || warpDraw))
   {
     glDepthMask(GL_TRUE);
     glClear( GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
   }//endif


    if (showGame == 1)
    {

      //fog screws up blended sprites on some cards
      //acidDraw = true;
      //todo -- still need to fix for warps
      if (acidDraw) // && waterWarp >= 1.0f)
      {
        acidDraw=false;
        glFogi(GL_FOG_MODE, GL_LINEAR );        
        glFogfv(GL_FOG_COLOR, waterRgba);           
        glFogf(GL_FOG_DENSITY, 0.01f);             
        glHint(GL_FOG_HINT, GL_DONT_CARE);       
        glFogf(GL_FOG_START, 1.0f);            
        glFogf(GL_FOG_END, 1024.0f);           
        glEnable(GL_FOG);                  
      }//endif3



             gamex::xMat tmp; gamex::xVec3f zero;
             glMatrixMode(GL_PROJECTION);    glLoadIdentity();  
          //    tmp.setPerspective(camFov, camAspect, 1.0f, 8192.0f);
          //    tmp.setPerspective(camFov, camAspect, 1.0f, 16384.0f);
            float fov; float asp;
            fov = camFov;
            asp = camAspect;
            if (waterWarp>0.0f) { asp += sinf(float(gt)*0.025f)*0.025f*waterWarp; } 
            if (waterWarp>0.0f) { fov += sinf(float(gt)*0.025f)*-1.5f*waterWarp; } 
            if (teleAlpha > 0.0f) { fov += teleAlpha * 15.0f; }
            //fov -= playerZoom * 60.0f; if (fov<10.0f){fov=10.0f;}
            if (altZoom == 1) { fov -= playerZoom * zoomFov; if (fov<3.0f){fov=3.0f;} }
            else  { fov -= playerZoom * 38.0f; if (fov<3.0f){fov=3.0f;} }
              tmp.setPerspective(fov, asp, camNear, camFar); 
              flareProj.copyMat(&tmp);
               glLoadMatrixf(tmp.m);

             glMatrixMode(GL_MODELVIEW);    glLoadIdentity();



             gamex::xVec3f pos; gamex::xQuat ori;

             pos = camPos;
             ori = camOri;

             if (gameOver > 0) { ori.rotRoll(0.3f); }
 
             tmp.setView(&pos, &ori);
             flareView.copyMat(&tmp);


             glLoadMatrixf(tmp.m);

              wfrust.setPersp(camFov, camAspect, camNear, camFar);
              wfrust.makeFrust2(pos, ori);

              buildVisOver(pos.x, pos.y, pos.z);

              ori.setMatrix(sprMat);

            //draw vis zones
            if (bDebug && isKeyDown(KEY_M) && conMode==0)
            {
              glClear(GL_COLOR_BUFFER_BIT);
              pos.y += 8192.0f;
              ori.reset();
              ori.rotPitch(-1.57f);
              tmp.setView(&pos, &ori);
              glLoadMatrixf(tmp.m);
              setSkin(0);
              wfrust.debRender();
              glColor4f(1,1,1,1);
              glEnable(GL_DEPTH_TEST);
              int i; xVis * a;
              for (i=0;i<numOver;i+=1)
              { a = vecOver[i]; xDraw::drawCube(a->cx,a->cy,a->cz,a->cw,a->ch,a->cd); }
              glColor4f(1,0,0,1);
              for (i=0;i<numVis;i+=1)
              { a= &vecVis[i];  xDraw::drawCube(a->cx,a->cy,a->cz,a->cw,a->ch,a->cd);}
             }//endif


             if (hasMultiSamp) {glEnable(GL_MULTISAMPLE_ARB);}
             glEnable(GL_CULL_FACE);
             glDisable(GL_BLEND);  
             glDepthMask(GL_TRUE);
             glEnable(GL_DEPTH_TEST);
             glDepthFunc(GL_LESS);

//todo -- replace all color3f with color4f 

              glEnable(GL_TEXTURE_2D);

             
             // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
             // glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
              
              showSky = 0; //its set to 1 in drawmap if we are in an open zone 
     
              //light is left on from the gun.. but how??
              disableLight();
              glDisable(GL_COLOR_MATERIAL);
              setSkin(8); glColor4f(1,1,1,1);
              drawMap();
 

              if (bDebug  && (isKeyDown(KEY_G)  || numOver <= 0) )
              { glDisable(GL_DEPTH_TEST);
                setSkin(0); glColor3f(0,0,0);
                 glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                  drawMesh(&wmap,0,0,0, 0, 1.0f);
                 glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                 glColor3f(0.1,0.2, 1.0);
                 glLineWidth(3);
                 int n; char nx,ny,nz; gamex::xVec3f v0, n0;
                 xMdx4 * m;

                 /*
                 m = &wmap;
                 for (i=0;i<m->numVert;i+=1)
                 {
                     n = m->vecVert[i].rgba;
                     v0 = m->vecVert[i].pos;
                      nx = n & 0xFF;
                      ny = (n>>8) & 0xFF;
                      nz = (n>>16) & 0xFF;  

                      n0.x = float(nx) / 127.0f;
                      n0.y = float(ny) / 127.0f;
                      n0.z = float(nz) / 127.0f;
                    // if (i<10){printf("%x %0.2f %0.2f %0.2f \n", n, n0.x,n0.y,n0.z); }
                     glBegin(GL_LINES);
                      glVertex3f(v0.x, v0.y, v0.z);
                      glVertex3f(v0.x+n0.x*32, v0.y+n0.y*32, v0.z+n0.z*32);
                     glEnd();
                 }//nexti
                 */
                 glLineWidth(1);

                 xVis * xv;
                 setSkin(0); glColor3f(0,1,0);
                 for (i=0;i<numOver;i+=1)
                 {
                   xv = vecOver[i];
                   xDraw::drawCube(xv->cx, xv->cy, xv->cz, xv->cw, xv->ch, xv->cd);
                 }
                 glColor3f(1,0,0);
                 for (i=0;i<numSurf;i+=1)
                 {
                   xSurf * xs;
                   xs = &vecSurf[i];
                  if (isSurfOverVis(xs)==false) 
                  { xDraw::drawCube2(xs->min.x, xs->min.y, xs->min.z, xs->max.x, xs->max.y, xs->max.z); }
                 }//nexti
               }//endifdbugdraw


              if (bDebug && mouseLook != 1)
              {
                 setSkin(0); glColor3f(0,0,0);
                 xDraw::fillCube3(wmx,wmy,wmz, 4,4,4);
              }//endif

              resetSolidMesh();

              resetActBatch();
              resetSprBatch();
              resetWaterBatch();
              resetBeamBatch();
                    

                {
                  int i; int num; xActor * a;
                  num = vecAct.size();
                  for (i=0;i<num;i+=1)
                  { a = vecAct[i];
                    if (a->dead){ continue; }
                    if (a->visible==false){continue;}
                    if (a->drawPass == DP_SOLID) { addSolidBatch(a); continue; } //0
                    if (a->drawPass == DP_DECAL) { addDecalBatch(a); continue; } // 1

                    if (a->drawPass == DP_BLEND) { addBlendBatch(a); continue; } //2
                    if (a->drawPass == DP_ADD) { addAddBatch(a); continue; } //3 
                    
                    if (a->drawPass == DP_WATER) { addWaterBatch(a); continue; } //6

                    if (a->drawPass == DP_LIGHTDECAL) { addLightDecalBatch(a); continue; } //7
                  }//nexti                            
                 }

                  disableLight();
                glDepthFunc(GL_LEQUAL);


                if (nightView > 0)
                {

                  nightView = 2;
                  glLineWidth(5.0f);

                  setSkin(0); glColor4f(0,0,1,1);
                  glDepthMask(GL_FALSE);
                  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                    renderSolidBatch();
                     renderSolidMesh(); 
                  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                  glDepthMask(GL_TRUE); 
                  glLineWidth(1.0f);
                  nightView = 1;
                }//endif


                //reset skins 
                setSkin(-1);
                   //render solid actors first
                     renderSolidBatch();
                   //render solid attachments
                     renderSolidMesh(); 

         
       
              if ((bDebug && (isKeyDown(KEY_G) || isKeyDown(KEY_H))))
              {
                 glColor4f(1,1,1,1); setSkin(0);
                 debRenderAct(&vecAct);
              }//endif

              if ((bDebug && (isKeyDown(KEY_G) || isKeyDown(KEY_V)) )==false)
              if (showSky == 1)
              {
                drawSkyPlane(SKIN_CLOUDSKY, gt, camPos);
                /*
                  glDepthMask(GL_FALSE);
                  glDepthFunc(GL_LEQUAL);
                  glDepthRange(1.0, 1.0);
                    glColor3f(1,1,1);
                    glPushMatrix();
                     glTranslatef(camPos.x, camPos.y,camPos.z);
                       drawSkyBox(SKIN_SKYBOX0, -32.0f, 32.0f);
                    glPopMatrix();
                 glDepthRange(0, 1);
                 glDepthFunc(GL_LESS);
                 */
              }//endif
                  
             // glDepthFunc(GL_LESS);
             glDepthFunc(GL_LEQUAL);


              //shadows not visible on potato?
              //update:: shadows still had shadow compare enabled                
             glEnable(GL_ALPHA_TEST);
             //alpha testing also eliminates subtle alpha
             //so 0.1f is too high
//                  glAlphaFunc(GL_GREATER, 0.1f);
                  glAlphaFunc(GL_GREATER, 0.001f);
                        

                  glEnable(GL_BLEND); 
                      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                  renderSolidChunk();
    
          
                //todo -- shadows are too small and too much alpha
                  if (bDebug&&isKeyDown(KEY_G)){ glDisable(GL_BLEND); }
                  
                //   glDisable(GL_DEPTH_TEST);
                 //  glDepthFunc(GL_LEQUAL);
                    glDepthMask(GL_FALSE);
                    glEnable(GL_DEPTH_TEST);
                    //glDisable(GL_CULL_FACE);
                    glEnable(GL_CULL_FACE);



                      
                      //blending and zfighting is still tricky
                      //also blended and shadows (?)
                 glEnable(GL_POLYGON_OFFSET_FILL);
                        glPolygonOffset(-1.0f, -8.0f);  
                         glDepthFunc(GL_LEQUAL);
                      
                      glDisable(GL_CULL_FACE);
                            drawSemiMap();
                      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                      glEnable(GL_CULL_FACE);

           //  if (hasMultiSamp) { glDisable(GL_MULTISAMPLE_ARB); }     

             //todo -- lights should use multisamp
             //but bullethole and other decals shouldnt 
              //update: it doesnt improve anything to disable them
              //and on some door edges its better to have them 

                           glEnable(GL_DEPTH_TEST);
                             renderDecalBatch();
                    
            // if (hasMultiSamp) { glEnable(GL_MULTISAMPLE_ARB); }     
                             renderLightDecalBatch();
            if (hasMultiSamp) { glDisable(GL_MULTISAMPLE_ARB); }     
                           //decals always drawn before
                           //only special case is if they are on glass (?)
                           

                             drawAllShadow(false); //forceSimpShadow);
                             shadIt = 0; //reset shadow
                           
                            //draw whatever is in focus
                             xActor * a;
                               a = getAct(focusId);
                               if (a!=0)
                               {
                                 glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                                 setSkin(0); glColor4f(0.5f,0.5f,0.5f, 0.10f);
                                 a->focusRender();
                                 //printf("focusrender %d \n", drawFocusId);
                               }
                                // focusId = -1;
             
          //no speedup
           //  glDisable(GL_ALPHA_TEST);
                  if (wireChunkDraw > 0)
                  { glDisable(GL_DEPTH_TEST);  }
                    //blood is sometimes drawn weird
                    //like behind shadows and stuff
                     //cull face is disabled at this point (or should be?)

                glDisable(GL_POLYGON_OFFSET_FILL);    
                       glDepthFunc(GL_LESS);
      
                   glDisable(GL_ALPHA_TEST);
                     if (hasMultiSamp) { glEnable(GL_MULTISAMPLE_ARB); }     
                      glDisable(GL_CULL_FACE);
                      glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                        renderWaterBatch();
                      glEnable(GL_CULL_FACE);
                    if (hasMultiSamp) { glDisable(GL_MULTISAMPLE_ARB); }     
                    glEnable(GL_ALPHA_TEST);
                     
                     glBlendFunc(GL_SRC_ALPHA, GL_ONE);
                         renderSprBatch(sprMat);
                         setSkin(-1);

                   //actors to be one sided or its weird
                   //.. but glasses need to be 2 sided.. 
                    glEnable(GL_CULL_FACE);
                    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
                      if (hasMultiSamp) { glEnable(GL_MULTISAMPLE_ARB); }   
                      //rename these to render_blend_actor or something
                        renderBlendBatch();
                        //todo .. why there is no rendersolidblend yet

                     //make globs two sided
                      glDisable(GL_CULL_FACE);
                      if (hasMultiSamp) { glDisable(GL_MULTISAMPLE_ARB); }     
                        renderGlobChunk();

                     glEnable(GL_CULL_FACE);
                     glBlendFunc(GL_SRC_ALPHA, GL_ONE);
                      if (hasMultiSamp) { glEnable(GL_MULTISAMPLE_ARB); }     
                       renderAddBatch();
                     glDisable(GL_CULL_FACE);
                       renderSolidAdd();
                      if (hasMultiSamp) { glDisable(GL_MULTISAMPLE_ARB); }     

                       renderBeamBatch();
                       renderAddChunk();

                    glEnable(GL_CULL_FACE);
                    glDisable(GL_BLEND); glDepthMask(GL_TRUE);
                    glEnable(GL_CULL_FACE);
                    glDisable(GL_ALPHA_TEST);
                    glDisable(GL_FOG); 



                    if (showBone == 1)
                    {
                      xActor * a;
                      gamex::xVec3f v0, v1;
                      float t; t = 1.0f;
                      float r;
                      r = 8.0f;
                      v0 = camPos;
                      v1 = camPos;
                      v1 += camOri.getFront()*1024.0f;
                      //a = getActLineExt(&v0, &v1, 1.0f, playerId, -1, FR_SHOOTABLE, -1, &t);
                      a = getActLineExt(&v0, &v1, r, playerId, -1, FR_SHOOTABLE, -1, &t);

                     // printf("%d %0.2f \n",gt,t);

                      glColor4f(0,0,1,1);
                        v0 += (v1-v0)*t;
                        setSkin(0);
                        if (a!=0) { glColor4f(1,0,0,1); }
                        xDraw::fillCube3(v0.x,v0.y,v0.z, r,r,r);

                    }//endif





           if (showGun == 1)
           { drawGameGun(); }
    }//endifshowgame


    if (waterDraw||warpDraw) { waterSkin.unbindFbo(); }
    if (nightDraw) { waterSkin.unbindFbo(); }
   disableLight();   

  glViewport(0, 0,  xwin::xwinGetCanvasWidth(), xwin::xwinGetCanvasHeight()); 

 glDisable(GL_DEPTH_TEST);
  glMatrixMode(GL_PROJECTION);    glLoadIdentity();  
 // glOrtho(0,640,480,0,-1,1); 
  glOrtho(sleft,sright,480,0,-1,1); 


  glMatrixMode(GL_MODELVIEW);    glLoadIdentity();
  glDepthMask(GL_FALSE);
  glDisable(GL_DEPTH_TEST);
  glEnable(GL_TEXTURE_2D);
  glDisable(GL_CULL_FACE); //todo-- change order for sprite?
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


  if (extOgl::extFbo == false) 
  {
    if (nightDraw==false && waterWarp > 0.0f)
    {
      setSkin(0);   glColor4f(0.0f, 0.0f, 1.0f, 0.25f*waterWarp);
      xDraw::fillRect(sleft,0,sright-sleft,480,0,0,3,3);
    }  
  }//endif

  if (extOgl::extFbo)
  {
    if (nightDraw)
    {
      glDisable(GL_BLEND);
       setSkin(WATERSKIN);
       //setting it red looks nice
       //but it also removes the enemy rendering
       //.. render enemies with a seperate color somehow .. ?
       //glColor4f(1,0,0,1);
       glColor4f(1,1,1,1); 
       //its hard to notice if its nearest
       
       xDraw::fillRect(sleft,0,sright-sleft,480, 0, float(NIGHTH)/waterSkin.height, float(NIGHTW)/waterSkin.width, 0.0f );
    glEnable(GL_BLEND);

    //recolor effect is seperate (moved to game_hud.h)
    /*
      glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_SRC_COLOR);
       // glBlendFunc(GL_ONE_MINUS_DST_COLOR, GL_ZERO);
       setSkin(0); glColor4f(1,0,0,0.35f);
       xDraw::fillRect(sleft,0,sright-sleft,480);
         glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
      */
    }
    else if (warpDraw)
    {
      xMdx4 * m;
      xMdx4 * rm;
      static xMdx4 wm;
      m = requestMesh("warpmesh");
      rm = requestMesh("warprect");
      if (wm.numFace == 0)      { wm.copyMesh(m); }  

       float t; t = waterWarp; if (t>1.0f){t = 1.0f;}
     
       float rc,gc,bc;
        rc = 1.0f + (waterRgba[0] - 1.0f)*t;
        gc = 1.0f + (waterRgba[1] - 1.0f)*t;
        bc = 1.0f + (waterRgba[2] - 1.0f)*t;



      if (playerZoom < 0.99f || waterDraw)
      {
        int i; int num; float t;
        num = m->numVert;
        t = playerZoom;
        t *= 1.5f; if (t>1.0f){t=1.0f;}
        //t = (sinf(float(gt*0.1f) ) + 1.0f)*0.5f;
        gamex::xVec3f p; float d;
        d = (sright-sleft) / 640.0f;

        for (i=0;i<num;i+=1)
        {
          p = rm->vecVert[i].pos;
          p.x *= d;
          wm.vecVert[i].pos = p + (m->vecVert[i].pos - p) * t; 
        }//nexti

        if (waterDraw)
        {
          float u;
          u = waterWarp;
          t = float(gt*0.01f)*3.0f;
          d = float(gt*0.03f)*3.0f;
          for (i=0;i<num;i+=1)
          {
            wm.vecVert[i].pos.x += cosf(d)*2.5f*u; d+=0.08f;
            wm.vecVert[i].pos.y += sinf(t)*0.75f*u; t+=0.83f;
          }//nexti
        
        }//endif7

        m = &wm;
      }//endif5

      //todo -- animate for waterdraw somehow .. ?
      glDisable(GL_BLEND);      
      setSkin(WATERSKIN);
      glColor4f(1,1,1,playerZoom);
      if (waterDraw) { glColor4f(rc,gc,bc, 1.0f); }
      //mesh ended up 61.4 radius -- and i cant be bothered to fix it
      //so fix scaling here // slightly smaller as its used for the zoom scope
        drawMesh(m, 320.0f, 240.0f, 0, 0, (240.0f / 61.4f) *0.98f + (crossHairScale*0.1f) );
            setSkin(0); glColor4f(1,1,1,1);
            if (bDebug && isKeyDown(KEY_G))
            {
             glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
               drawMesh(m, 320.0f, 240.0f, 0, 0, (240.0f / 61.4f) *0.98f );
             glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            }//endif
      glEnable(GL_BLEND);
      
    
    }
    else  if (waterDraw)
      { 
       glDisable(GL_BLEND);
       //captureScreen(WATERSKIN);
       //glClear(GL_COLOR_BUFFER_BIT);
       setSkin(WATERSKIN);
       float t;
       t = waterWarp; if (t>1.0f){t = 1.0f;}
       //printf("%d waterwarp %0.2f \n",gt, t);
     
       float rc,gc,bc;
       rc = 1.0f + (waterRgba[0] - 1.0f)*t;
       gc = 1.0f + (waterRgba[1] - 1.0f)*t;
       bc = 1.0f + (waterRgba[2] - 1.0f)*t;

       glColor4f( rc, gc , bc ,   1.0f);

       float ripStr = 0.25f;
       float ripTime  = float(gt)*2.0f;

       if (teleAlpha > 0.001f)
       {
         //ripStr *= (1.0f + teleAlpha);
         ripStr *= teleAlpha * 8.0f; 
        // ripTime *= teleAlpha * 3.0f; 
       }//endif

        xRipple::update(ripTime, 5.0f*t*ripStr, 7.0f*t*ripStr); 
        glPushMatrix();
          glTranslatef(sleft, 0.0f, 0.0f);
          glScalef((sright-sleft) / 512.0f, 1.0f, 1.0f);
          //glScalef(0.5f, 0.5f, 1.0f);
          xRipple::render();
          if (bDebug && isKeyDown(KEY_G))
          {
            setSkin(0); glColor4f(1,1,1,1);
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            xRipple::render();
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
          }//endif
        glPopMatrix();
        glEnable(GL_BLEND);
      }//endif
    }//endiffbo

    //todo -- underwater water 
  // needs to read z from the waterbuffer
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE);
  if (nightView > 0) { resetFlare(); } 
   drawAllFlare(); 


  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
   drawGameHud();

   drawMsgLabel();


  /*
  //shadow debug
  setSkin(0); glColor4f(0.5,0.5,0.5,1);
  xDraw::fillRect(0,0,128,128);
  setSkin(14); glColor4f(0,0,0,1);
  xDraw::fillRect(0,0,128,128);
  */


  handGameOver();

  if (bDebug && isKeyDown(KEY_K))
  {
    xSprite * xs;
    xs = getSpr("blood");
    setSkin(xs->skin);
    glColor4f(1,1,1,1);
    xDraw::fillRect(0,0,256,256);
  }//endif


}//renderworld

