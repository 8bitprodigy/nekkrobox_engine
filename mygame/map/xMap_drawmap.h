

#pragma once




inline static bool isSurfOverVis(xSurf * xs)
{ return isOverVis(xs->min.x, xs->min.y, xs->min.z,   xs->max.x-xs->min.x,  xs->max.y-xs->min.y, xs->max.z-xs->min.z); }

//maximum semi transparent surface on screen
#define MAXSEMI 2048
xSurf * vecSemi[MAXSEMI];
int itSemi = 0;


//change texture matrix for animation
static void setAnimMat(xSurf * xs, int anim)
{
  glMatrixMode(GL_TEXTURE);  
     glLoadIdentity();

      //printf("%d anim %d \n", gt, prevAnim);
    if (anim > 0)
    {
      float d;
       d = float(gt)* (1.0f / 128.0f);

      if (anim == 3)
      {
        //glRotatef(sinf(float(gt)*0.063f)*0.3f,0.0f,0.0f, 1.0f);
        //swim
        glTranslatef(sinf(d)*xs->scrollx,cosf(d+0.78f)*xs->scrolly, 0.0f);
        //glRotatef(d,0.0f,0.0f, 1.0f);
      }        
      else if (anim == 5)
      {
        //rotate
        float d;
        d = float(gt)*xs->scrollx*-1.0f;
        glTranslatef(-0.5f,-0.5f, 0.0f);
        glRotatef(d, 0.0f, 0.0f, 1.0f);
        glTranslatef(-0.5f,-0.5f, 0.0f);
        //glRotatef(45, 0,0, 1);
        //glTranslatef(0.5f,0.5f, 0.0f);
        //d *= 3.1415f / 180.0f;
      //  glTranslatef(cosf(d)*-0.5, sinf(d)*-0.5, 0);
      }
      else if (anim == 6)
      {
        float d;
        d = float((gt/3)%4) * 90.0f;
       // glTranslatef(-0.5f,-0.5f, 0.0f);
        glRotatef(d, 0.0f, 0.0f, 1.0f);
       // glTranslatef(-0.5f,-0.5f, 0.0f);
       // glTranslatef(gt*0.1f, 0,0);
       // glTranslatef(gt*0.1f,0,0);
      }
      else if (anim == 1)
      {
        //scroll
       glTranslatef(d*xs->scrollx, d*xs->scrolly, 0.0f);
      }//endif3
    }//endif
      //if (prevAnim == 1) { glTranslatef(d,0,0); }
      //else if (prevAnim == 2) { glTranslatef(0,d,0); }
      //else if (prevAnim == 3) { glTranslatef(d,d,0); }
    glMatrixMode(GL_MODELVIEW);    
}//setanimmat


void drawMap(void)
{       


  glActiveTextureARB(GL_TEXTURE1);    glEnable(GL_TEXTURE_2D);    setSkin(skinLight); 
  glActiveTextureARB(GL_TEXTURE0);    glEnable(GL_TEXTURE_2D);    setSkin(8);  
   glClientActiveTextureARB(GL_TEXTURE1);  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
   glClientActiveTextureARB(GL_TEXTURE0);  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
   glEnableClientState(GL_VERTEX_ARRAY);
   glEnableClientState(GL_COLOR_ARRAY);
//   glEnableClientState(GL_NORMAL_ARRAY);

   bool bUseVbo;
      bUseVbo = wmap.hasVbo();
      xMdx4 * vmesh; xMdx4 * fmesh;
       vmesh = &wmap; fmesh = &wmap;

       if (bUseVbo)
       {
         glBindBufferARB(GL_ELEMENT_ARRAY_BUFFER_ARB, fmesh->indexBuf);
         glBindBufferARB(GL_ARRAY_BUFFER_ARB, vmesh->vertBuf);  
          glClientActiveTextureARB(GL_TEXTURE0);  glTexCoordPointer(2, GL_FLOAT, 32, ((char*)12));
          glClientActiveTextureARB(GL_TEXTURE1);  glTexCoordPointer(2, GL_FLOAT, 32, ((char*)12+8));
           //glNormalPointer(GL_BYTE, 32, ((char*)28));
          glColorPointer(4, GL_UNSIGNED_BYTE, 32, ((char*)28));  
          glVertexPointer(3, GL_FLOAT, 32, 0);   
       }
       else
       {
          glClientActiveTextureARB(GL_TEXTURE0);  glTexCoordPointer(2, GL_FLOAT, 32, &(vmesh->vecVert[0].u));
          glClientActiveTextureARB(GL_TEXTURE1);  glTexCoordPointer(2, GL_FLOAT, 32, &(vmesh->vecVert[0].u2));
           //glNormalPointer(GL_BYTE, 32, &(vmesh->vecVert[0].rgba));
           glColorPointer(4, GL_UNSIGNED_BYTE, 32, &(vmesh->vecVert[0].rgba) );     
           glVertexPointer(3, GL_FLOAT, 32, &(vmesh->vecVert[0].pos.x));  
       }//endif

       glDisable(GL_ALPHA_TEST); 
       glAlphaFunc(GL_GREATER, 0.001f);

       xSurf * xs; int numVis;
       bool prevUnlit; int i; 
       bool prevAlpha;
       int prevAnim;
       prevAnim = -1;
       prevUnlit = false;
       numVis = 0;
       itSemi = 0;
       prevAlpha = false;

     

       for (i=0;i<numSurf;i+=1)
       {
         xs = &vecSurf[i];


          if (xs->openSky)
          {
            if (isSurfOverVis(xs)==false) {  continue; }
            //if (wfrust.isBoxIn(&xs->min, &xs->max)==false){ continue; }
            //printf("%d open sky %d %s \n",gt,i, xs->skinName.c_str() );
            showSky = 1;
            continue;
          }//endif

          if (xs->visible==false) { continue; }
          if (isSurfOverVis(xs)==false) {  continue; }

  
          if (wfrust.isBoxIn(&xs->min, &xs->max)==false){ continue; }

          
          if (xs->semi)
          {
            vecSemi[itSemi] = xs;
            itSemi += 1; if (itSemi>=MAXSEMI) { itSemi = MAXSEMI - 1; }
            numVis += 1;
            continue;
          }//endif

          //only switch between animated and non animated skins
          //need to recalc matrix for each animated skin
          if(xs->animSkin!=prevAnim)
          {
            prevAnim = xs->animSkin > 0 ? 99 : 0;
            setAnimMat(xs, xs->animSkin);
          }//endif
          
          //draw them in seperate bucket .. ?
          if(xs->unlit!=prevUnlit)
          {
            prevUnlit = xs->unlit;
              glActiveTextureARB(GL_TEXTURE1); 

              //why doesnt setskin work here
              setSkin(-1);
              if (prevUnlit) {  setSkin(0); }
              else {  setSkin(skinLight);   }
              
              glActiveTextureARB(GL_TEXTURE0);
              //continue;
          }//endif
          
   
          //alpha mask
            //this is where it gets tricky
            //pure alpha test doesnt work with anti alias
            //so we use the alpha test to write into depth mask only
            //but we draw the surface blended
            //to get smooth edges
            //works well on some textures (e.g. grating)
            
              if (xs->alphaTest != prevAlpha)
              {
                prevAlpha = xs->alphaTest;
                if (prevAlpha) {  glEnable(GL_ALPHA_TEST);   glColorMask(false,false,false,false); }
                else { glDisable(GL_ALPHA_TEST);   glColorMask(true,true,true,true); }
                glAlphaFunc(GL_GREATER, 0.65f);
              }//endif

      
              if (xs->alphaTest)
              {
                vecSemi[itSemi] = xs;
                itSemi += 1; if (itSemi>=MAXSEMI) { itSemi = MAXSEMI - 1; }
                numVis += 1;
              }//endif

          if (xs->lightAnim)
          {
            glDisableClientState(GL_COLOR_ARRAY);
            xs->rgba[0] = ( (float(sinf(gt*0.035f))+1.0f)*0.5f)*0.63f + 0.37f;
            xs->rgba[1] = 0.0f;
            xs->rgba[2] = 0.0f;          
          }//endif
      
          setSkin(xs->skin); glColor4f(xs->rgba[0],xs->rgba[1],xs->rgba[2],1.0f);

          if (bUseVbo) { glDrawElements(GL_TRIANGLES, xs->num*3, GL_UNSIGNED_INT, (void*) ((xs->start * 3)*4)); }
          else { glDrawElements(GL_TRIANGLES, xs->num*3, GL_UNSIGNED_INT, fmesh->vecIndex + (xs->start*3)); }
          numVis += 1;


          if (xs->lightAnim) {      glEnableClientState(GL_COLOR_ARRAY); }

         // setSkin(0); glColor3f(0,1,0);
         // xDraw::drawCube2(xs->min.x, xs->min.y, xs->min.z, xs->max.x, xs->max.y, xs->max.z);
       }//nexti
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_ALPHA_TEST); 

//   if (bUseVbo) { glDrawElements(GL_TRIANGLES, xs->num*3, GL_UNSIGNED_INT, (void*) ((xs->start * 3)*4)); }
 //  else { glDrawElements(GL_TRIANGLES, xs->num*3, GL_UNSIGNED_INT, fmesh->vecIndex + (xs->start*3)); }
       /*
       if (bUseVbo) { glDrawElements(GL_TRIANGLES, wmap.numFace*3, GL_UNSIGNED_INT, 0); }
       else { glDrawElements(GL_TRIANGLES, wmap.numFace*3, GL_UNSIGNED_INT, wmap.vecIndex); }
*/
//   glDisableClientState(GL_NORMAL_ARRAY);
   glDisableClientState(GL_COLOR_ARRAY);
   glDisableClientState(GL_VERTEX_ARRAY);
   glClientActiveTextureARB(GL_TEXTURE1);      glDisableClientState(GL_TEXTURE_COORD_ARRAY);
   glClientActiveTextureARB(GL_TEXTURE0);      glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    glActiveTextureARB(GL_TEXTURE1);    glDisable(GL_TEXTURE_2D);    glBindTexture(GL_TEXTURE_2D, 0);  
    glActiveTextureARB(GL_TEXTURE0);    glEnable(GL_TEXTURE_2D);    glBindTexture(GL_TEXTURE_2D, 0); 
 
    glBindBufferARB(GL_ELEMENT_ARRAY_BUFFER_ARB, 0);
    glBindBufferARB(GL_ARRAY_BUFFER_ARB, 0); 

    //printf("surfaces visible %d \n", numVis);

  glMatrixMode(GL_TEXTURE);  glLoadIdentity(); glMatrixMode(GL_MODELVIEW);   
  
  glColorMask(true,true,true,true);
}//drawmap


void drawSemiMap(void)
{ 


  //update -- definetly looks better with lightmap (less out of place)
  glActiveTextureARB(GL_TEXTURE1);    glEnable(GL_TEXTURE_2D);    setSkin(skinLight); 
  glActiveTextureARB(GL_TEXTURE0);    glEnable(GL_TEXTURE_2D);   
   glClientActiveTextureARB(GL_TEXTURE1);  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
   glClientActiveTextureARB(GL_TEXTURE0);  glEnableClientState(GL_TEXTURE_COORD_ARRAY);
   glEnableClientState(GL_VERTEX_ARRAY);
   glEnableClientState(GL_COLOR_ARRAY);

   bool bUseVbo;
      bUseVbo = wmap.hasVbo();
       xMdx4 * vmesh; xMdx4 * fmesh;
       vmesh = &wmap; fmesh = &wmap;

       if (bUseVbo)
       { 
         glBindBufferARB(GL_ELEMENT_ARRAY_BUFFER_ARB, fmesh->indexBuf);
         glBindBufferARB(GL_ARRAY_BUFFER_ARB, vmesh->vertBuf);  
         glClientActiveTextureARB(GL_TEXTURE1);  glTexCoordPointer(2, GL_FLOAT, 32, ((char*)12+8));
         glClientActiveTextureARB(GL_TEXTURE0);  glTexCoordPointer(2, GL_FLOAT, 32, ((char*)12));
        // glTexCoordPointer(2, GL_FLOAT, 32, ((char*)12));
         glColorPointer(4, GL_UNSIGNED_BYTE, 32, ((char*)28));  
         glVertexPointer(3, GL_FLOAT, 32, 0);   
       }
       else
       {
           glClientActiveTextureARB(GL_TEXTURE1);  glTexCoordPointer(2, GL_FLOAT, 32, &(vmesh->vecVert[0].u2));
           glClientActiveTextureARB(GL_TEXTURE0);  glTexCoordPointer(2, GL_FLOAT, 32, &(vmesh->vecVert[0].u));
           glColorPointer(4, GL_UNSIGNED_BYTE, 32, &(vmesh->vecVert[0].rgba) );          
          // glTexCoordPointer(2, GL_FLOAT, 32, &(vmesh->vecVert[0].u));
           glVertexPointer(3, GL_FLOAT, 32, &(vmesh->vecVert[0].pos.x));   
       }//endif

      int prevAnim; 
      bool prevBlend;
      bool prevAdd;
      xSurf * xs; int i;
      prevAnim = -1;
      prevBlend = false;
      prevAdd = false;
      for (i=0;i<itSemi;i+=1)
      {
        xs = vecSemi[i];

        /*
        //nah
         if (xs->blend != prevBlend)
         {
            prevBlend = xs->blend;
            if (prevBlend == true) { glDisable(GL_DEPTH_TEST); }
            else { glEnable(GL_DEPTH_TEST); }
         }//endif
*/

        if (xs->additive != prevAdd)
        {
          prevAdd = xs->additive;
          if (prevAdd) { glBlendFunc(GL_SRC_ALPHA, GL_ONE); }
          else {  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); }
        }//endif

          //only switch between animated and non animated skins
          //need to recalc matrix for each animated skin
          if(xs->animSkin!=prevAnim)
          {
            prevAnim = xs->animSkin > 0 ? 99 : 0;
            setAnimMat(xs, xs->animSkin);
          }//endif

          //note -- transparent doesnt work with 
          // full black lightmaps 
          // there is transparency but its hard to see
          // and the glass looks transparent 
          // add more lights to make it look proper 

         setSkin(xs->skin); 
         glColor4f(xs->rgba[0],xs->rgba[1],xs->rgba[2], xs->rgba[3]);
          if (bUseVbo) { glDrawElements(GL_TRIANGLES, xs->num*3, GL_UNSIGNED_INT, (void*) ((xs->start * 3)*4)); }
          else { glDrawElements(GL_TRIANGLES, xs->num*3, GL_UNSIGNED_INT, fmesh->vecIndex + (xs->start*3)); }
      }//nexti

   glDisableClientState(GL_COLOR_ARRAY);
   glDisableClientState(GL_VERTEX_ARRAY);
   glClientActiveTextureARB(GL_TEXTURE1);      glDisableClientState(GL_TEXTURE_COORD_ARRAY);
   glClientActiveTextureARB(GL_TEXTURE0);      glDisableClientState(GL_TEXTURE_COORD_ARRAY);
   glActiveTextureARB(GL_TEXTURE1);    glDisable(GL_TEXTURE_2D);    glBindTexture(GL_TEXTURE_2D, 0);  
   glActiveTextureARB(GL_TEXTURE0);    glEnable(GL_TEXTURE_2D);    glBindTexture(GL_TEXTURE_2D, 0); 
   glEnable(GL_TEXTURE_2D); 
   glBindBufferARB(GL_ELEMENT_ARRAY_BUFFER_ARB, 0);
   glBindBufferARB(GL_ARRAY_BUFFER_ARB, 0); 

   glMatrixMode(GL_TEXTURE);  glLoadIdentity(); glMatrixMode(GL_MODELVIEW);
}//semimap
