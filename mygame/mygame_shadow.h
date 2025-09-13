

#pragma once


xMdx4 shadMesh;

xDynSkin shadSkin; //using setSkin(14)

extern xDynSkin waterSkin;

void restoreViewport(void)
{
  if (waterDraw) { 
    waterSkin.bindFbo(); glViewport(0,0, waterSkin.width, waterSkin.height);
  }
  else 
  {   glViewport(0, 0,  xwin::xwinGetCanvasWidth(), xwin::xwinGetCanvasHeight()); }

}//restoreview

void genShadow(xActor * a, float srad, gamex::xVec3f p, gamex::xQuat q)
{
  //if (xDynSkin::fbo == 0) { return; }
  if (shadSkin.fbo == 0) { return; }
  shadSkin.bindFbo();
  
  glViewport(0,0, shadSkin.width, shadSkin.height);
  glClearColor(0, 0, 0, 0);
  glClear( GL_COLOR_BUFFER_BIT );  
  
  glMatrixMode(GL_PROJECTION); glPushMatrix();   glLoadIdentity();  
   glOrtho(srad,-srad, srad,-srad, -2048.0f, 2048.0f); 
  glMatrixMode(GL_MODELVIEW); glPushMatrix();   glLoadIdentity();

      gamex::xMat view;
      view.setView(&p, &q);
      glLoadMatrixf(view.m);
     
      a->shadRender();

  shadSkin.unbindFbo();
  restoreViewport();

  glMatrixMode(GL_PROJECTION); glPopMatrix();
  glMatrixMode(GL_MODELVIEW);  glPopMatrix();
}//genshadow

struct xShadow
{
  float cx,cy,cz;
  gamex::xVec3f vp;
  int actid;
  float rad;
  float srad;
  int spec;
  int obid;
  float alpha;
  float height;
  gamex::xQuat dir;
};//xshadow

#define MAX_SHADOW 64
xShadow vecShadow[MAX_SHADOW];
int shadIt = 0; //need to reset every frame

//todo -- should vecact be in xengine?
extern xActor * getAct(int id);

//todo -- use it to get lightmap color?
//todo -- also support simple shadows (without mesh rendered)

//todo -- make this work with movers 
// add mover ID to shadow


//this part to work well with movers .. should happen before drawing the shadow.. ?
//nah that doesnt matter because of the cutting part
//it seems it just doesnt get hit 
void addShad3(int aid, gamex::xVec3f p, gamex::xQuat dir,
              float rad, float srad, int spec, float alpha, float height)
{
gamex::xVec3f v0, v1; int obid;
  xActor * a; xColOb * worldOb;
  worldOb = &wob;
  obid = -1;

  //now it doesnt hit movers..
  //so it seems the shadow need to start a little higher 
  p.y += 8.0f;
  v0 = p; //- dir.getFront() * 8;
  v1 = p + dir.getFront() * 2048;
//  a = getActLineExt(&v0, &v1, rad, -1, -1, FR_MOVER, -1, 0);
  //todo -- noshadow flag .. ?
  a = getActLineExt(&v0, &v1, rad, aid, -1, FR_MOVER, -1, 0);
  if (a != 0) 
  { obid = a->id; worldOb = a->getColob(); if (worldOb == 0) {  return; } }
  if (worldOb->bHit == false) { return; }

  v1 = worldOb->colPos; 

 xShadow * xs;
  xs = &vecShadow[shadIt]; shadIt+=1; if (shadIt>=MAX_SHADOW) { shadIt = MAX_SHADOW-1; }
  xs->actid = aid;
  xs->obid = obid;



  if (spec == 3)
  {
    xs->cx = p.x;
    xs->cy = p.y;
    xs->cz = p.z;
    xs->height = xs->cy - v1.y + height;
  }
  else
  {
    

   v1.y += 16.0f; rad = 16.0f+5.0f; //ignore walls

   xs->cx = v1.x;
   xs->cy = v1.y;
   xs->cz = v1.z;
   xs->height = height;
  }//endif

  xs->vp = v1;
  xs->dir = dir;


  xs->rad = rad;
  xs->srad = srad;
  xs->spec = spec;
  xs->alpha = alpha;
  
}//addshad3



//for legacy shadows
//spec 0 for simple shadow
//spec 1 for advanced (only used by morphs so far)
void addShadow(int aid, float ax, float ay, float az, 
               float rad, float srad, int spec, float alpha, float height)
               //float rad = 8.0f, float srad = 256.0f, int spec=0, float alpha = 1.0f, float height = 1.0f)
{
  gamex::xVec3f p;
  gamex::xQuat dir;
  dir.lookAtXYZ(0.0f,0.0f,0.0f,   0.0f,-1.0f,0.0f);
  p.setValue(ax,ay,az);
  addShad3(aid, p, dir, rad, srad, spec, alpha, height);
}//addshadow




//todo -- shadows need extra care taken to
//start at the bottom of the char?
//.. but for certain slopes thats not desired..
//so .. figure out some magic with the normals i guess

void drawAllShadow(bool forceSimpShadow ) 
{
  int i; xShadow * xs; gamex::xVec3f v1;
  gamex::xVec3f nrm;
  xActor * a; 
  xColOb * worldOb;
  xColOb * ob;

  nrm.setValue(0, 1, 0);

   worldOb = &wob;

  for (i=0;i<shadIt;i+=1)
  {
    xs = &vecShadow[i];
    a = getAct(xs->actid);
    if (a == 0) { continue; }
  
    /*
    v1.setValue(xs->cx, xs->cy, xs->cz);
    setSkin(0);
    glColor4f(1,1,1,1);
     xDraw::drawCube3(v1.x, v1.y, v1.z, xs->srad,64,xs->srad);
*/

    gamex::xVec3f p;
    gamex::xQuat q;
    q.rotPitch(-1.57f);
    q = xs->dir;
    //q.rotPitch(0.6f);
    //q.rotYaw(0.6f);
      p = q.getFront() * -xs->srad;

    //if (xs->spec == 1 && forceSimpShadow == false)
    if (xs->spec >= 1 && forceSimpShadow == false) // && waterDraw== false)
    {
      glDisable(GL_BLEND);
      setSkin(0); glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
      genShadow(a, xs->srad, p, q);
      glEnable(GL_BLEND);
       
      setSkin(14);
    } else
    { setSkin(32);  }
    

 
    if (shadMesh.numFace<=0) { shadMesh.initEmpty(512); }
    shadMesh.drawFace=0;
    ob = worldOb;
    
    if (xs->obid > 0) //shadow on mover?
    { a = getAct(xs->obid); if (a==0){continue;}
      ob = a->getColob(); if (ob == 0){ continue; }
      //printf("%d obid %d \n ", gt, xs->obid);
    }//endif

    xFrust f;
    xCutMan xcut;
    gamex::xVec3f smin, smax;

    f.setOrtho(xs->srad, xs->srad, 1.0f,  xs->rad+xs->height);
     p.setValue(xs->cx, xs->cy, xs->cz);
      f.makeFrust2(p, q);
      f.getMinMax(&smin, &smax);

    xcut.setFrust(&f);
    nrm = q.getFront() *-1;

    //worldob to use slightly faster old method (without transforming anything)

    if (xs->obid > 0)
    { ob->getDecalAdv(&xcut, &shadMesh, nrm, -1, 0);  }
    else
    { ob->colMesh->rect.getDecalMesh(&xcut, smin, smax, &shadMesh, &nrm, -1, 0); }

   // ob->getDecal
    //only use for non worldob
   // ob->getDecalAdv(&xcut, &shadMesh, nrm, -1, 0);
  //  if (xs->obid > 0){ printf("drawface %d \n ", shadMesh.drawFace);}

  shadMesh.projectUv(xs->cx, xs->cy, xs->cz,
    q.getUpX(), q.getUpY(), q.getUpZ(),
    q.getSideX(), q.getSideY(), q.getSideZ(),
    xs->srad, xs->srad, shadMesh.drawFace*3);

        /*
        if (xs->obid > 0) //shadow on mover?
        { a = getAct(xs->obid); if (a==0){continue;}
          ob = a->getColob(); if (ob == 0){ continue; }
        }//endif


        v1.setValue(xs->cx, xs->cy, xs->cz);

        ob->getDecal(&shadMesh, &v1, xs->srad, xs->rad, &nrm, -1,  0); 
       // ob->getDecal(
      */

  //   glColor4f(1,1,1, xs->alpha * 0.55f);
   //  shadMesh.planeUvXZ(xs->cx,xs->cz, xs->srad, shadMesh.drawFace*3);
     

  //todo -- set the bottom pixels to fade in alpha (the one that get on stairs and such)
 
 // glDisable(GL_BLEND);
     //glColor4f(1,1,1, xs->alpha * 0.55f);
//     glColor4f(0.0f, 0.0f, 0.0f, xs->alpha * 0.55f);
     glColor4f(0.0f, 0.0f, 0.0f, xs->alpha);
     drawMesh(&shadMesh,0,0,0);
    // drawMeshColor(

  
     if (bDebug && isKeyDown(KEY_G))
     {
       glColor4f(1,1,1,1);
       glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); 
        setSkin(0); glColor3f(1,0,1);
         drawMesh(&shadMesh,0,1,0);
         f.debRender();
       glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
     }//endif
     
     
  }//nexti

  //shadIt = 0; //todo -- option to reset

}//drawshadow



